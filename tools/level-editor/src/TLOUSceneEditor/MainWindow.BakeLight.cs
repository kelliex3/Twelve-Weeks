using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using System.Windows.Threading;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Unity;
using TLOUSceneEditor.Viewport;
using U = TLOUSceneEditor.Unity.UnityLook;

namespace TLOUSceneEditor;

/// <summary>Scene toolbar > Bake Light: every placed level prefab (a house from another map) gets the light of the place it stands in, and the level
/// around it gets its shade; where level objects were removed or moved (Geometry edit, Enable editing) the light and shadows are redone too (sdk/lightbake).
/// The result shows in the Game view.</summary>
public partial class MainWindow
{
	/// <summary>Level objects removed for good (an active whole-object Geometry edit), not the ones only hidden in the view.</summary>
	private IReadOnlyCollection<MapItem> RemovedLevelItems()
	{
		if (_viewport == null)
		{
			return Array.Empty<MapItem>();
		}
		HashSet<string> rec = _geoEdits.Where(e => e.Active && e.Kind == "instance").Select(e => e.Level + "|" + e.Record.ToLowerInvariant()).ToHashSet();
		return rec.Count == 0 ? Array.Empty<MapItem>() : _viewport.MapItems.Where(i => i.Hidden && rec.Contains(LevelOf(i) + "|0x" + i.RecordOffset.ToString("x"))).ToList();
	}

	private bool _bakingLight;
	private Button? _bakeBtn;
	private Border? _bakeBar, _bakeFill;
	private TextBlock? _bakeText;
	private double _bakePct;
	private string _bakeWhat = "";
	private DateTime _bakeStart;
	private DispatcherTimer? _bakeClock;

	private const double BakeBarWidth = 330;
	private const string IconBake = "M8,4.5 A3.5,3.5 0 1 1 7.99,4.5 Z M8,0.5 V2.5 M8,13.5 V15.5 M0.5,8 H2.5 M13.5,8 H15.5 M2.7,2.7 L4.1,4.1 M11.9,11.9 L13.3,13.3 M2.7,13.3 L4.1,11.9 M11.9,4.1 L13.3,2.7";

	private Button[] BuildBakeButton()
	{
		_bakeBtn = U.Btn(U.SceneButton, U.PathIcon(IconBake, 13, stroke: true), "Bake Light", "Gives every placed house from another map the light of the place it stands in, and the ground around it the house's shade. Shows in the Game view", () => _ = BakeLight());
		_bakeBtn.Height = 20;
		_bakeBtn.Margin = new Thickness(5, 0, 0, 0);
		Button? more = null;
		more = U.Btn(U.SceneButton, null, "", "Bake options", () => U.DropMenu(more!,
			("Hide the editor while baking (faster)", () =>
			{
				_settings.BakeHideEditor = !_settings.BakeHideEditor;
				_settings.Save();
			}, _settings.BakeHideEditor)), true);
		more.Height = 20;
		more.Margin = new Thickness(0, 0, 5, 0);
		return new[] { _bakeBtn, more };
	}

	private Window? _bakeWin;
	private Border? _bakeWinFill;
	private TextBlock? _bakeWinText;
	private WindowState _bakeState;
	private bool _bakeHidden;

	/// <summary>The editor goes to the taskbar and draws nothing, a small window shows the progress.</summary>
	private void HideForBake()
	{
		if (_bakeHidden || _viewport == null)
		{
			return;
		}
		_bakeHidden = true;
		_bakeState = WindowState;
		_viewport.StopGameView();   // the bake has started and does not need it any more
		_viewport.SuspendTicking();
		UpdateUnityToolbar();
		_bakeWinFill = new Border { Background = U.B(U.Focus), HorizontalAlignment = HorizontalAlignment.Left, Width = 0, CornerRadius = new CornerRadius(2) };
		_bakeWinText = new TextBlock { Foreground = Brushes.White, FontSize = 12, Margin = new Thickness(8, 0, 8, 0), VerticalAlignment = VerticalAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis };
		Grid g = new Grid { Width = BakeBarWidth, Height = 22 };
		g.Children.Add(new Border { Background = U.B(U.Field), CornerRadius = new CornerRadius(2) });
		g.Children.Add(_bakeWinFill);
		g.Children.Add(_bakeWinText);
		Button show = U.Btn(U.SceneButton, null, "Show editor", "Bring the editor back; the bake goes on", ShowAfterBake);
		Button stop = U.Btn(U.SceneButton, null, "Stop", "Stop the bake; the light from before stays", () => _viewport?.StopBake());
		show.Height = stop.Height = 22;
		show.Margin = stop.Margin = new Thickness(5, 0, 0, 0);
		StackPanel sp = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(8) };
		sp.Children.Add(g);
		sp.Children.Add(show);
		sp.Children.Add(stop);
		_bakeWin = new Window
		{
			Title = "Bake Light",
			WindowStyle = WindowStyle.None,
			ResizeMode = ResizeMode.NoResize,
			SizeToContent = SizeToContent.WidthAndHeight,
			ShowActivated = false,
			ShowInTaskbar = false,
			Topmost = true,
			Background = U.B(U.PanelBar),
			Foreground = U.B(U.Text),
			BorderBrush = U.B(U.Line),
			BorderThickness = new Thickness(1),
			Content = sp
		};
		_bakeWin.MouseLeftButtonDown += (_, _) => _bakeWin?.DragMove();
		_bakeWin.Loaded += (_, _) =>
		{
			if (_bakeWin != null)
			{
				_bakeWin.Left = SystemParameters.WorkArea.Right - _bakeWin.ActualWidth - 16;
				_bakeWin.Top = SystemParameters.WorkArea.Bottom - _bakeWin.ActualHeight - 16;
			}
		};
		_bakeWin.Show();
		WindowState = WindowState.Minimized;
		StateChanged += BakeStateChanged;
		DrawBakeBar();
	}

	private void BakeStateChanged(object? sender, EventArgs e)
	{
		if (_bakeHidden && WindowState != WindowState.Minimized)
		{
			ShowAfterBake();   // brought back from the taskbar
		}
	}

	private void ShowAfterBake()
	{
		if (!_bakeHidden)
		{
			return;
		}
		_bakeHidden = false;
		StateChanged -= BakeStateChanged;
		_bakeWin?.Close();
		_bakeWin = null;
		_bakeWinFill = null;
		_bakeWinText = null;
		_viewport?.ResumeTicking();
		if (WindowState == WindowState.Minimized)
		{
			WindowState = _bakeState == WindowState.Minimized ? WindowState.Normal : _bakeState;
		}
	}

	/// <summary>Progress of a running bake; stays in the scene toolbar whatever draw mode is on.</summary>
	private UIElement BuildBakeBar()
	{
		_bakeFill = new Border { Background = U.B(U.Focus), HorizontalAlignment = HorizontalAlignment.Left, Width = 0, CornerRadius = new CornerRadius(2) };
		_bakeText = new TextBlock { Foreground = Brushes.White, FontSize = 11.5, Margin = new Thickness(7, 0, 7, 0), VerticalAlignment = VerticalAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis };
		Grid g = new Grid { Width = BakeBarWidth, Height = 18 };
		g.Children.Add(new Border { Background = U.B(U.Field), CornerRadius = new CornerRadius(2) });
		g.Children.Add(_bakeFill);
		g.Children.Add(_bakeText);
		Button stop = U.Btn(U.SceneButton, null, "Stop", "Stop the bake; the light from before stays", () => _viewport?.StopBake());
		stop.Height = 18;
		stop.Margin = new Thickness(4, 0, 0, 0);
		StackPanel sp = new StackPanel { Orientation = Orientation.Horizontal, VerticalAlignment = VerticalAlignment.Center };
		sp.Children.Add(g);
		sp.Children.Add(stop);
		_bakeBar = new Border { Child = sp, Margin = new Thickness(10, 0, 4, 0), Visibility = Visibility.Collapsed };
		return _bakeBar;
	}

	private void BakeProgress(double percent, string what)
	{
		_bakePct = Math.Max(_bakePct, Math.Clamp(percent, 0, 100));
		_bakeWhat = what;
		DrawBakeBar();
	}

	private void DrawBakeBar()
	{
		if (_bakeBar == null || _bakeFill == null || _bakeText == null)
		{
			return;
		}
		TimeSpan t = DateTime.Now - _bakeStart;
		_bakeFill.Width = BakeBarWidth * _bakePct / 100.0;
		_bakeText.Text = $"{_bakePct:0} %   {(int)t.TotalMinutes}:{t.Seconds:00}   {_bakeWhat}";
		_bakeText.ToolTip = _bakeWhat;
		if (_bakeWinFill != null && _bakeWinText != null)
		{
			_bakeWinFill.Width = _bakeFill.Width;
			_bakeWinText.Text = _bakeText.Text;
		}
	}

	private void ShowBakeBar(bool on)
	{
		if (_bakeBar != null)
		{
			_bakeBar.Visibility = on ? Visibility.Visible : Visibility.Collapsed;
		}
		if (_bakeBtn != null)
		{
			_bakeBtn.IsEnabled = !on;
		}
		_bakeClock?.Stop();
		_bakeClock = null;
		if (on)
		{
			_bakePct = 0;
			_bakeWhat = "starting";
			_bakeStart = DateTime.Now;
			_bakeClock = new DispatcherTimer { Interval = TimeSpan.FromSeconds(1) };
			_bakeClock.Tick += (_, _) => DrawBakeBar();   // the clock shows it is alive
			_bakeClock.Start();
			DrawBakeBar();
		}
	}

	/// <summary>Writes into the bake job the digest of the map's geometry edit files as they are now (tools/maps/data/&lt;key&gt;-geoedits.json, -auto, -restore:
	/// for each that exists its name, a 0 byte, its bytes, a 0 byte; SHA-1, lower-case hex; no file = "").  The map build (tools/maps/editor_bake.py
	/// geoedits_digest) ships the bake's light only when the files it builds give the same digest.</summary>
	private void StampGeoEdits(string job, string? key)
	{
		if (job.Length == 0 || key == null || !System.IO.File.Exists(job))
		{
			return;
		}
		try
		{
			string? spec = GeoSpecPath();
			string dir = spec != null ? System.IO.Path.GetDirectoryName(spec) ?? "" : "";
			using System.IO.MemoryStream ms = new System.IO.MemoryStream();
			bool any = false;
			foreach (string s in new[] { "-geoedits.json", "-geoedits-auto.json", "-geoedits-restore.json" })
			{
				string f = System.IO.Path.Combine(dir, key + s);
				if (dir.Length == 0 || !System.IO.File.Exists(f))
				{
					continue;
				}
				any = true;
				ms.Write(System.Text.Encoding.UTF8.GetBytes(key + s));
				ms.WriteByte(0);
				ms.Write(System.IO.File.ReadAllBytes(f));
				ms.WriteByte(0);
			}
			Newtonsoft.Json.Linq.JObject o = Newtonsoft.Json.Linq.JObject.Parse(System.IO.File.ReadAllText(job));
			o["geoedits"] = any ? Convert.ToHexString(System.Security.Cryptography.SHA1.HashData(ms.ToArray())).ToLowerInvariant() : "";
			o["geoedits_key"] = key;
			System.IO.File.WriteAllText(job, o.ToString(Newtonsoft.Json.Formatting.Indented));
		}
		catch (Exception ex)
		{
			Log.Warn("bake light: the geometry edits digest was not written into the job: " + ex.Message);
		}
	}

	internal async Task<string> BakeLight()
	{
		if (_viewport == null || _bakingLight)
		{
			NoticeKit("A bake is running already.");
			return "busy";
		}
		IReadOnlyCollection<(string Art, Matrix4x4 World)> copies = _viewport.LevelPrefabCopies();
		if (copies.Count == 0 && _viewport.LevelEditSig().Length == 0)
		{
			// Bake Light only lights houses / objects cut out of a level with the Prefab editor and placed in this map
			List<string> ready = LevelPrefabs.ReadyNames();
			NoticeKit(ready.Count == 0
				? "Nothing to bake: no level object is removed or moved, and no house from another map is placed. Bake Light redoes the light where you removed or moved level objects (Geometry edit, Inspector > Enable editing), and lights houses you bring in: right-click a house > Save as Prefab..., wait until it says 'ready' (about 2 minutes), drag it from Project > Exported Prefabs into the scene, then Bake Light."
				: $"Nothing to bake: no level object is removed or moved, and no level prefab is placed in this map. Remove or move a level object, or drag a prefab ({string.Join(", ", ready.Take(3))}{(ready.Count > 3 ? ", ..." : "")}) from Project > Exported Prefabs into the scene, then Bake Light.");
			return "nothing to bake";
		}
		_bakingLight = true;
		ShowBakeBar(true);
		string? key = _sceneKey;
		string end;
		bool paused = false;
		try
		{
			if (!_viewport.GameViewOn)
			{
				ToggleGameView();
			}
			// the bake reads the map and the objects the way the Game view keeps them
			for (int i = 0; i < 4000 && _viewport.GameViewInstance is { Failed: false } g && (!g.Ready || GameView.ModelsWaiting > 0 || i < 8); i++)
			{
				BakeProgress(0, g.Ready ? "reading the objects" : "starting the Game view");
				await Task.Delay(300);
			}
			if (_viewport.GameViewInstance is not { Ready: true })
			{
				end = "the Game view could not start";
			}
			else
			{
				copies = _viewport.LevelPrefabCopies();
				Log.Phase($"bake light: {copies.Count} object(s) in {key}");
				string job = _viewport.BakeJob(copies) ?? "";
				StampGeoEdits(job, key);   // the map build takes this bake only for the geometry edits it was made for (tools/maps/editor_bake.py)
				Task<string> run = Task.Run(() => _viewport.BakeLight(job, (p, t) => Dispatcher.BeginInvoke(() => BakeProgress(p, t))));
				await Task.WhenAny(run, Task.Delay(1500));   // the job file is written, the bake has started
				if (!run.IsCompleted)
				{
					paused = true;   // both at once on the graphics card can make Windows reset it
					if (_settings.BakeHideEditor)
					{
						HideForBake();
					}
					else
					{
						_viewport.StopGameView();
						UpdateUnityToolbar();
						NoticeKit("The Game view is off while the light bakes; it comes back by itself.");
					}
				}
				end = await run;
			}
		}
		catch (Exception ex)
		{
			end = ex.Message;
		}
		finally
		{
			_bakingLight = false;
			ShowAfterBake();
			ShowBakeBar(false);
		}
		if (end.Length == 0)
		{
			Log.Info($"Bake light: done, {copies.Count} object(s), {(DateTime.Now - _bakeStart).TotalSeconds:0} s.");
			NoticeKit(copies.Count > 0 ? $"Light baked for {copies.Count} object(s) and the level around them." : "Light baked where level objects were removed or moved.");
		}
		else
		{
			NoticeKit(end == "stopped" ? "Bake stopped." : "Bake light did not work: " + end);
		}
		if (key == _sceneKey && (paused || (end.Length == 0 && _viewport.GameViewOn)))
		{
			if (_viewport.GameViewOn)
			{
				ToggleGameView();   // starts again with the new light
			}
			ToggleGameView();
		}
		return end;
	}
}
