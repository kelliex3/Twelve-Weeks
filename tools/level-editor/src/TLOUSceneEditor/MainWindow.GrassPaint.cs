using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Unity;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>
/// Grass painter (Ctrl+Shift+B): paints copies of this level's own grass / plants / small junk onto the ground under the brush.  The palette lists
/// what the open map already uses (tan grass on one map, green on another), plus any small object picked in the scene.  Each clump is a
/// SimpleObject with art group "t2r-lv-&lt;asset&gt;" (Core/LevelMeshArt): drawn with the level's mesh, built as a visual-only prop.
/// Drag = paint, Ctrl + drag = erase, one undo step per stroke.
/// </summary>
public partial class MainWindow
{
	private bool _gpMode;
	private ToolPanel? _gpWin;
	private ListBox? _gpList;
	private Slider? _gpRadius, _gpDensity, _gpScaleMin, _gpScaleMax, _gpSink;
	private CheckBox? _gpYaw, _gpSlope;
	private TextBlock? _gpStatus;
	private bool _gpStroke, _gpPickNext;
	private Vector3? _gpLast;
	private readonly List<Spawner> _gpAdded = new List<Spawner>();
	private readonly List<Spawner> _gpRemoved = new List<Spawner>();
	private readonly Random _gpRnd = new Random();

	private sealed class GpRow
	{
		public LevelMeshArt.Source Src = null!;
		public override string ToString() => $"{Src.Asset}   ({Src.Count} in map, {Src.Height:0.0} m)";
	}

	private void SetGrassMode(bool on)
	{
		if (on == _gpMode || _viewport == null)
		{
			return;
		}
		if (on)
		{
			if (_geoMode)
			{
				_geoWin?.Close();
			}
			if (_colMode)
			{
				SetColMode(false);
			}
			SetEdgeMode(false);
			if (_pxMode)
			{
				_pxWin?.Close();
			}
			GpRegisterLevelMeshes();
			if (_gpWin == null || !_gpWin.IsLoaded)
			{
				BuildGrassWindow();
			}
			_gpMode = true;
			GpFillList();
			_gpWin!.Show();
			NoticeKit("Grass painter: pick one or more kinds in the list, then drag over the ground. Ctrl + drag erases. Each stroke is one Ctrl+Z. Esc leaves.");
		}
		else
		{
			_gpMode = false;
			GpEndStroke();
			_viewport.SetBrushRing(null, 0, false);
		}
		Dispatcher.BeginInvoke((Action)UpdateModeButtons);
	}

	/// <summary>Every grass / plant asset of the open map (one placement each) becomes paintable; painted clumps already in the scene get their mesh.</summary>
	private void GpRegisterLevelMeshes()
	{
		if (_viewport == null)
		{
			return;
		}
		foreach (IGrouping<string, MapItem> g in _viewport.MapItems.Where(i => i.RecordOffset >= 0 && i.Meshes.Count > 0 && (i.VegCard || ViewportHost.IsPlantName(i.BaseName)) && !GpNotGround(i.BaseName) && (i.BoundsMax - i.BoundsMin).Length() < 16f).GroupBy(i => i.BaseName, StringComparer.OrdinalIgnoreCase))
		{
			GpRegister(g.First(), g.Count());
		}
		GpRegisterPainted();
	}

	/// <summary>Painted clumps already in the scene get their level mesh (MapGeometryCompleted runs GpRegisterLevelMeshes, MainWindow.Unity.cs;
	/// a paste runs this too). Clumps whose grass is not in this map (copied from another map) are said once: they stay grey boxes and are not built.</summary>
	private void GpRegisterPainted()
	{
		if (_viewport == null || _viewport.MapItems.Count == 0)
		{
			return;
		}
		List<string> missing = new List<string>();
		foreach (string art in _document.Spawners.Where(s => LevelMeshArt.IsArt(s.ArtGroup)).Select(s => s.ArtGroup).Distinct(StringComparer.OrdinalIgnoreCase).ToList())
		{
			if (LevelMeshArt.Get(art) == null)
			{
				MapItem? it = _viewport.MapItems.FirstOrDefault(i => i.RecordOffset >= 0 && i.Meshes.Count > 0 && string.Equals(LevelMeshArt.ArtOf(i.BaseName), art, StringComparison.OrdinalIgnoreCase));
				if (it != null)
				{
					GpRegister(it, _viewport.MapItems.Count(i => i.BaseName == it.BaseName));
				}
			}
			if (LevelMeshArt.Get(art) == null)
			{
				missing.Add(art);
				if (_viewport.ArtMeshReady(art))
				{
					_viewport.ReloadArt(art);   // still drawn with the mesh of the map it was painted in: show what this map really has
				}
				continue;
			}
			// Painted grass came back as grey boxes after reopening the map. The clumps' art was asked for before the level
			// geometry existed, came back empty and stayed cached as "no mesh" (placeholder cube). Now that the level is in, load it again.
			if (!_viewport.ArtMeshReady(art))
			{
				_viewport.ReloadArt(art);
			}
		}
		string said = string.Join("|", missing.OrderBy(x => x, StringComparer.OrdinalIgnoreCase));
		if (missing.Count > 0 && said != _gpMissingSaid)
		{
			int n = _document.Spawners.Count(s => missing.Contains(s.ArtGroup, StringComparer.OrdinalIgnoreCase));
			string kinds = string.Join(", ", missing.Take(4).Select(a => a.Substring(LevelMeshArt.Prefix.Length))) + (missing.Count > 4 ? $" +{missing.Count - 4} more" : "");
			Log.Warn($"{n} painted grass clump(s) use grass this map does not have ({kinds}). They were painted in another map and copied here: they show as grey boxes and are left out of the build. Delete them and paint this map's own grass (Grass painter).");
			NoticeKit($"{n} painted grass clump(s) come from another map ({kinds}): grey boxes, not built. Delete them and paint this map's own grass.");
		}
		_gpMissingSaid = said;
	}

	private string _gpMissingSaid = "";

	private LevelMeshArt.Source GpRegister(MapItem it, int count)
	{
		string art = LevelMeshArt.ArtOf(it.BaseName);
		LevelMeshArt.Source? had = LevelMeshArt.Get(art);
		if (had != null)
		{
			return had;
		}
		// the mesh in its own space (the placement's matrix takes it to the world); its height for the list
		float lo = float.MaxValue, hi = float.MinValue;
		foreach (MeshData m in it.Meshes)
		{
			foreach (Vector3 v in m.Vertices)
			{
				lo = MathF.Min(lo, v.Y);
				hi = MathF.Max(hi, v.Y);
			}
		}
		LevelMeshArt.Source s = new LevelMeshArt.Source { Art = art, Asset = it.BaseName, Level = LevelOf(it), Record = it.RecordOffset, Meshes = it.Meshes, Count = count, Height = hi > lo ? hi - lo : 0f, Item = it };
		LevelMeshArt.Register(s);
		_viewport?.ReloadArt(art);
		return s;
	}

	private void GpFillList()
	{
		if (_gpList == null)
		{
			return;
		}
		HashSet<string> sel = _gpList.SelectedItems.OfType<GpRow>().Select(r => r.Src.Art).ToHashSet(StringComparer.OrdinalIgnoreCase);
		_gpList.Items.Clear();
		foreach (LevelMeshArt.Source s in LevelMeshArt.All().OrderByDescending(s => s.Count).ThenBy(s => s.Asset))   // what the map uses most first
		{
			GpRow r = new GpRow { Src = s };
			_gpList.Items.Add(r);
			if (sel.Contains(s.Art))
			{
				_gpList.SelectedItems.Add(r);
			}
		}
		if (_gpList.SelectedItems.Count == 0 && _gpList.Items.Count > 0)
		{
			_gpList.SelectedItems.Add(_gpList.Items.OfType<GpRow>().OrderByDescending(r => r.Src.Count).First());   // the grass the map uses most
		}
		GpStatus();
	}

	private void GpStatus()
	{
		if (_gpStatus != null)
		{
			int painted = _document.Spawners.Count(s => LevelMeshArt.IsArt(s.ArtGroup));
			_gpStatus.Text = _gpList?.Items.Count == 0 ? "This map has no grass or plants of its own: pick an object in the scene (button below)." : $"{painted} painted clump(s) in this scene. {(_gpList?.SelectedItems.Count ?? 0)} kind(s) chosen: each clump takes one of them at random.";
		}
	}

	private void BuildGrassWindow()
	{
		ToolPanel w = new ToolPanel(this, SceneView, "Grass painter") { ForwardKey = e => Window_PreviewKeyDown(this, e) };
		w.Hint = "Drag = paint, Ctrl + drag = erase, Ctrl+Z = undo a stroke. Esc leaves.";
		w.Closed += (_, _) => { _gpMode = false; GpEndStroke(); _viewport?.SetBrushRing(null, 0, false); UpdateModeButtons(); };
		_gpStatus = ToolUi.Note();
		_gpList = new ListBox { SelectionMode = SelectionMode.Extended, Height = 190, Margin = new Thickness(0, 0, 0, 4), ToolTip = "Grass, plants and picked objects of this map. Ctrl / Shift + click chooses several: each clump takes one at random." };
		_gpList.SelectionChanged += (_, _) => GpStatus();
		Slider SL(double min, double max, double val, string tip) => new Slider { Minimum = min, Maximum = max, Value = val, ToolTip = tip };
		_gpRadius = SL(0.3, 8, 1.5, "Brush radius (metres). [ and ] change it");
		_gpDensity = SL(0.2, 8, 2, "Clumps per square metre");
		_gpScaleMin = SL(0.4, 2, 0.8, "Smallest random size");
		_gpScaleMax = SL(0.4, 2, 1.25, "Largest random size");
		_gpSink = SL(0, 0.4, 0.05, "How far each clump sits in the ground (metres): hides the bottom edge of cards and bush stems");
		_gpYaw = new CheckBox { Content = "Random turn", IsChecked = true, Margin = new Thickness(0, 2, 8, 2) };
		_gpSlope = new CheckBox { Content = "Lean with the slope", IsChecked = false, Margin = new Thickness(0, 2, 8, 2), ToolTip = "Tilt each clump to the ground under it (off = upright, like the level's own grass)" };
		StackPanel kinds = new StackPanel();
		kinds.Children.Add(_gpList);
		kinds.Children.Add(ToolUi.Flow(
			ToolUi.Btn("Add picked object", "Click a small level object in the scene first (a bush, a can, a box of junk): it joins the list", GpAddPicked),
			ToolUi.Btn("Pick next click", "The next click on a level object adds it to the list", () => { _gpPickNext = true; NoticeKit("Grass painter: click a level object to add it to the list."); }),
			ToolUi.Btn("Refresh", "List this map's grass and plants again", () => { GpRegisterLevelMeshes(); GpFillList(); })));
		StackPanel brush = new StackPanel();
		brush.Children.Add(ToolUi.SliderRow("radius", _gpRadius, "0.0", "m"));
		brush.Children.Add(ToolUi.SliderRow("density", _gpDensity, "0.0", "/m²"));
		brush.Children.Add(ToolUi.SliderRow("size min", _gpScaleMin, "0.00", "x"));
		brush.Children.Add(ToolUi.SliderRow("size max", _gpScaleMax, "0.00", "x"));
		brush.Children.Add(ToolUi.SliderRow("sink", _gpSink, "0.00", "m"));
		brush.Children.Add(ToolUi.Flow(_gpYaw, _gpSlope));
		StackPanel top = new StackPanel();
		top.Children.Add(_gpStatus);
		top.Children.Add(ToolUi.Section("Kinds", "What gets painted: this map's own grass and plants, or objects you pick", kinds));
		top.Children.Add(ToolUi.Section("Brush", "Size and spread of the clumps", brush));
		top.Children.Add(ToolUi.Note("Painted clumps are visual only (players walk through them, like the level's grass). They show in the editor now; the map build turns each kind into a prop of its own."));
		w.Body = top;
		_gpWin = w;
	}

	private void GpAddPicked()
	{
		MapItem? it = _viewport?.SelectedMapItem;
		if (it == null || it.RecordOffset < 0 || it.Meshes.Count == 0)
		{
			NoticeKit("Select a level object in the scene first (a whole-level mesh cannot be used).");
			return;
		}
		if ((it.BoundsMax - it.BoundsMin).Length() > 16f)
		{
			NoticeKit($"{it.BaseName} is {(it.BoundsMax - it.BoundsMin).Length():0} m across: the painter takes small objects only.");
			return;
		}
		LevelMeshArt.Source s = GpRegister(it, _viewport!.MapItems.Count(i => i.BaseName == it.BaseName));
		GpFillList();
		GpRow? row = _gpList!.Items.OfType<GpRow>().FirstOrDefault(r => r.Src == s);
		if (row != null)
		{
			_gpList.SelectedItems.Clear();
			_gpList.SelectedItems.Add(row);
			_gpList.ScrollIntoView(row);
		}
		NoticeKit($"Grass painter: {it.BaseName} added.");
	}

	// ------------------------------------------------------------------ mouse

	private Vector3? GpGround(out Vector3 normal)
	{
		normal = Vector3.UnitY;
		if (_viewport == null)
		{
			return null;
		}
		var (x, y) = _viewport.CursorSurface;
		var hit = _viewport.PickSurface(x, y);
		if (hit == null)
		{
			return null;
		}
		normal = hit.Value.N;
		return hit.Value.P;
	}

	private bool GpMouseDown(MouseButtonEventArgs e)
	{
		if (!_gpMode || _viewport == null || Keyboard.Modifiers.HasFlag(ModifierKeys.Alt))
		{
			return false;
		}
		if (_gpPickNext)
		{
			_gpPickNext = false;
			_gpWasPicking = true;
			return false;   // this click selects the object as usual; its mouse up adds it to the list
		}
		_gpStroke = true;
		_gpAdded.Clear();
		_gpRemoved.Clear();
		_gpLast = null;
		GpStamp();
		e.Handled = true;
		return true;
	}

	private bool GpMouseMove(MouseEventArgs e)
	{
		if (!_gpMode || _viewport == null)
		{
			return false;
		}
		bool erase = Keyboard.Modifiers.HasFlag(ModifierKeys.Control);
		Vector3? at = GpGround(out _);
		_viewport.SetBrushRing(at, (float)(_gpRadius?.Value ?? 1.5), erase);
		if (_gpStroke && e.LeftButton == MouseButtonState.Pressed)
		{
			GpStamp();
			return true;
		}
		if (_gpStroke)
		{
			GpEndStroke();
		}
		return false;
	}

	private bool GpMouseUp(MouseButtonEventArgs e)
	{
		if (!_gpMode)
		{
			return false;
		}
		if (!_gpStroke)
		{
			if (_gpWasPicking)
			{
				_gpWasPicking = false;
				Dispatcher.BeginInvoke(System.Windows.Threading.DispatcherPriority.Background, (Action)GpAddPicked);   // after the click selected the object
			}
			return false;
		}
		GpEndStroke();
		e.Handled = true;
		return true;
	}

	private bool _gpWasPicking;

	private void GpEndStroke()
	{
		if (!_gpStroke)
		{
			return;
		}
		_gpStroke = false;
		if (_gpAdded.Count > 0 || _gpRemoved.Count > 0)
		{
			_document.RecordBatch(_gpAdded.ToList(), _gpRemoved.ToList(), _gpRemoved.Count > 0 && _gpAdded.Count == 0 ? $"Erase {_gpRemoved.Count} grass clump(s)" : $"Paint {_gpAdded.Count} grass clump(s)");
		}
		_gpAdded.Clear();
		_gpRemoved.Clear();
		GpStatus();
	}

	/// <summary>One dab of the brush at the cursor: scatter (or erase) clumps inside the ring.  A dab happens when the brush moved a third of its radius.</summary>
	private void GpStamp()
	{
		if (_viewport == null || _gpList == null)
		{
			return;
		}
		Vector3? at = GpGround(out _);
		if (at is not Vector3 c)
		{
			return;
		}
		float r = (float)_gpRadius!.Value;
		if (_gpLast is Vector3 l && Vector3.Distance(l, c) < r * 0.33f)
		{
			return;
		}
		_gpLast = c;
		GpStampAt(c, Keyboard.Modifiers.HasFlag(ModifierKeys.Control));
	}

	/// <summary>One dab at a ground point (paint or erase); the clumps join the current stroke.</summary>
	private void GpStampAt(Vector3 c, bool erase)
	{
		if (_viewport == null || _gpList == null)
		{
			return;
		}
		float r = (float)_gpRadius!.Value;
		if (erase)
		{
			List<Spawner> gone = _document.Spawners.Where(s => LevelMeshArt.IsArt(s.ArtGroup) && Vector2.Distance(new Vector2(s.Position.X, s.Position.Z), new Vector2(c.X, c.Z)) <= r && MathF.Abs(s.Position.Y - c.Y) < 3f).ToList();
			if (gone.Count > 0)
			{
				RunWithTicksSuspended(() =>
				{
					foreach (Spawner s in gone)
					{
						_document.RemoveSpawner(s, recordUndo: false);
					}
				});
				foreach (Spawner s in gone)
				{
					if (!_gpAdded.Remove(s))
					{
						_gpRemoved.Add(s);
					}
				}
			}
			return;
		}
		List<LevelMeshArt.Source> kinds = _gpList.SelectedItems.OfType<GpRow>().Select(x => x.Src).ToList();
		if (kinds.Count == 0)
		{
			NoticeKit("Grass painter: choose a kind in the list first.");
			_gpStroke = false;
			return;
		}
		float density = (float)_gpDensity!.Value;
		// a 2 m field patch took the same count as a single blade clump (one click = 3+ patches all over the ring): count and spacing follow the size of the chosen kinds
		float foot = kinds.Min(GpFootprint);
		float spacing = MathF.Max(0.75f / MathF.Sqrt(density), foot * 0.6f);
		int want = Math.Max(1, (int)MathF.Round(MathF.Min(density * MathF.PI * r * r * 0.35f, MathF.PI * r * r / MathF.Max(foot * foot, 0.01f) * 0.5f)));   // a dab fills part of the disc; overlapping dabs fill the rest
		List<Vector3> near = _document.Spawners.Where(s => LevelMeshArt.IsArt(s.ArtGroup) && Vector3.DistanceSquared(s.Position, c) < (r + 2f) * (r + 2f)).Select(s => s.Position).ToList();
		float smin = (float)Math.Min(_gpScaleMin!.Value, _gpScaleMax!.Value), smax = (float)Math.Max(_gpScaleMin.Value, _gpScaleMax.Value);
		float sink = (float)_gpSink!.Value;
		HashSet<string> names = new HashSet<string>(_document.Spawners.Select(s => s.SpawnerName));
		List<Spawner> add = new List<Spawner>();
		for (int tries = 0; tries < want * 4 && add.Count < want; tries++)
		{
			float a = (float)(_gpRnd.NextDouble() * Math.PI * 2), d = tries == 0 ? 0f : r * MathF.Sqrt((float)_gpRnd.NextDouble());   // the first clump of a dab goes where the cursor is
			float x = c.X + MathF.Cos(a) * d, z = c.Z + MathF.Sin(a) * d;
			// the ground near the cursor's height only: the old 4 m up / 4 m down window took the highest surface = porch roofs and railings over the ring
			float? y = _viewport.SurfaceBelow(x, c.Y, z, 0.6f, 1.5f, out _);
			if (y == null || GpNormal(x, y.Value, z).Y < 0.6f)   // no clumps on walls, railings or steep edges
			{
				continue;
			}
			Vector3 p = new Vector3(x, y.Value, z);
			if (near.Any(q => Vector3.DistanceSquared(q, p) < spacing * spacing))
			{
				continue;
			}
			near.Add(p);
			LevelMeshArt.Source k = kinds[_gpRnd.Next(kinds.Count)];
			float sc = smin + (float)_gpRnd.NextDouble() * (smax - smin);
			Quaternion q = _gpYaw!.IsChecked == true ? Quaternion.CreateFromAxisAngle(Vector3.UnitY, (float)(_gpRnd.NextDouble() * Math.PI * 2)) : Quaternion.Identity;
			if (_gpSlope!.IsChecked == true)
			{
				Vector3 n = GpNormal(x, y.Value, z);
				Vector3 axis = Vector3.Cross(Vector3.UnitY, n);
				if (axis.LengthSquared() > 1e-6f)
				{
					q = Quaternion.CreateFromAxisAngle(Vector3.Normalize(axis), MathF.Acos(Math.Clamp(Vector3.Dot(Vector3.UnitY, n), -1f, 1f))) * q;
				}
			}
			Spawner s = SpawnerPresets.SimpleObject(p - new Vector3(0f, sink * sc, 0f), _ => _document.GenerateSpawnerName("grass-" + GpSlug(k.Asset) + "-1", names));
			names.Add(s.SpawnerName);
			s.ArtGroup = k.Art;
			s.SpawnerProperties.Clear();   // no nav blocker: players and bots walk through grass
			s.RotationEuler = EulerMath.QuaternionToEulerDegrees(q);
			s.Scale = new Vector3(sc);
			s.SpawnerNotes = "Painted with the grass painter (visual only).";
			add.Add(s);
		}
		if (add.Count == 0)
		{
			return;
		}
		RunWithTicksSuspended(() =>
		{
			foreach (Spawner s in add)
			{
				_document.AddSpawner(s, recordUndo: false);
			}
		});
		_gpAdded.AddRange(add);
	}

	private readonly Dictionary<string, float> _gpFoot = new Dictionary<string, float>(StringComparer.OrdinalIgnoreCase);

	/// <summary>Width of one clump of a kind (m, the bigger side on the ground).</summary>
	private float GpFootprint(LevelMeshArt.Source k)
	{
		if (!_gpFoot.TryGetValue(k.Art, out float f))
		{
			float x0 = float.MaxValue, x1 = float.MinValue, z0 = float.MaxValue, z1 = float.MinValue;
			foreach (MeshData m in k.Meshes)
			{
				foreach (Vector3 v in m.Vertices)
				{
					x0 = MathF.Min(x0, v.X); x1 = MathF.Max(x1, v.X);
					z0 = MathF.Min(z0, v.Z); z1 = MathF.Max(z1, v.Z);
				}
			}
			_gpFoot[k.Art] = f = x1 > x0 ? MathF.Max(x1 - x0, z1 - z0) : 0.3f;
		}
		return f;
	}

	private Vector3 GpNormal(float x, float y, float z)
	{
		const float e = 0.25f;
		float hx = _viewport!.SurfaceBelow(x + e, y + 1f, z, 1f, 2f, out _) ?? y;
		float hz = _viewport.SurfaceBelow(x, y + 1f, z + e, 1f, 2f, out _) ?? y;
		return Vector3.Normalize(new Vector3(-(hx - y) / e, 1f, -(hz - y) / e));
	}

	/// <summary>Plant-named things that are not ground cover (ivy fences, car leaf springs, wall bushes, trees): left out of the automatic list (Add picked object still takes them).</summary>
	private static bool GpNotGround(string asset)
	{
		foreach (string t in asset.ToLowerInvariant().Split('-', '_', ' ', '.'))
		{
			if (t is "fence" or "wall" or "kit" or "sedan" or "wagon" or "car" or "truck" or "house" or "roof" or "door" or "window" or "tree" or "trees" or "broadleaf" or "conifer" or "pine" or "palm" or "trunk")
			{
				return true;
			}
		}
		return false;
	}

	private static string GpSlug(string s)
	{
		string t = new string(s.ToLowerInvariant().Select(ch => char.IsLetterOrDigit(ch) ? ch : '-').ToArray()).Trim('-');
		return t.Length > 24 ? t.Substring(0, 24).Trim('-') : t;
	}
}
