using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Numerics;
using System.Threading.Tasks;
using System.Windows.Threading;
using Egodystonic.TinyFFR;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>
/// Test hook: T2R_EDITOR_SELFTEST=leveldelete with T2R_EDITOR_QUIET=1, T2R_EDITOR_OPENMAP and T2R_EDITOR_PICKAT = "x,y,z;x,y,z" (points on small level
/// objects).  For each point: a ray from 6 m away must click the object there (not a big mesh around it), the selection draws its box,
/// Delete removes it (hidden + one "instance" edit), Ctrl+Z brings it back.  The geoedits file is written while it runs: the caller restores it.
/// logs\selftest-leveldelete.txt.
/// </summary>
public partial class MainWindow
{
	private bool MaybeRunLevelDeleteTest()
	{
		if (Environment.GetEnvironmentVariable("T2R_EDITOR_SELFTEST") != "leveldelete" || _viewport == null)
		{
			return false;
		}
		Vector3[] pts = (Environment.GetEnvironmentVariable("T2R_EDITOR_PICKAT") ?? "").Split(';', StringSplitOptions.RemoveEmptyEntries).Select(p => p.Split(',').Select(v => float.Parse(v, CultureInfo.InvariantCulture)).ToArray()).Select(a => new Vector3(a[0], a[1], a[2])).ToArray();
		List<string> rep = new List<string>();
		int fails = 0;
		bool started = false;
		void Check(bool ok, string what)
		{
			rep.Add((ok ? "ok   " : "FAIL ") + what);
			fails += ok ? 0 : 1;
		}
		async Task Run()
		{
			try
			{
				await Task.Delay(2000);
				foreach (Vector3 p in pts)
				{
					MapItem? want = _viewport!.MapItems.Where(i => i.Meshes.Count > 0 && i.RecordOffset >= 0 && !i.Hidden && (i.BoundsMax - i.BoundsMin).Length() < 12f).OrderBy(i => Vector3.DistanceSquared((i.BoundsMin + i.BoundsMax) * 0.5f, p)).FirstOrDefault();
					if (want == null)
					{
						Check(false, $"no small level object near {p}");
						continue;
					}
					Vector3 c = (want.BoundsMin + want.BoundsMax) * 0.5f;
					Vector3 eye = c + Vector3.Normalize(new Vector3(0.6f, 0.5f, 0.6f)) * 6f;
					_viewport.CameraController.PlaceAt(new Location(eye.X, eye.Y, eye.Z), c - eye);
					MapItem? hit = _viewport.RaycastMapItems(eye, Vector3.Normalize(c - eye), out float t, exactOnly: false, skipLocked: true);
					rep.Add($"     {p}: nearest {want.Name} ({LevelOf(want)} 0x{want.RecordOffset:x}, {(want.BoundsMax - want.BoundsMin).Length():0.0} m), click hit {hit?.Name ?? "nothing"} at {t:0.00} m, {_viewport.MapItems.Count} items");
					Check(hit != null && (hit.BoundsMax - hit.BoundsMin).Length() < 40f, "the click lands on an object, not a mesh of the whole level");
					MapItem it = hit != null && hit.RecordOffset >= 0 ? hit : want;
					_viewport.SelectMapItem(it);
					await Task.Delay(300);
					Check(_viewport.MapSelBoxLines >= 9, $"the selection draws a box ({_viewport.MapSelBoxLines} lines)");
					int before = _geoEdits.Count(e => e.Active && e.Kind == "instance");
					Delete_Click(this, null!);
					await Task.Delay(500);
					Check(it.Hidden, "Delete hides it");
					Check(_geoEdits.Count(e => e.Active && e.Kind == "instance") == before + 1, "Delete wrote one whole-instance removal");
					Check(_viewport.SelectedMapItems.Count == 0, "nothing stays selected");
					Undo_Click(this, null!);
					await Task.Delay(500);
					Check(!it.Hidden, "Ctrl+Z shows it again");
					Check(_geoEdits.Count(e => e.Active && e.Kind == "instance") == before, "Ctrl+Z takes the removal back");
				}
				// Geometry edit picks the face the viewport draws: find spots where the old two-sided pick took a hidden back face
				// (an inside shell lying on an outer wall) and check the new pick takes a drawn face there
				{
					int spots = 0, oldHidden = 0, newSeen = 0, rays = 0;
					string first = "";
					Random rnd = new Random(12);
					foreach (MapItem it in _viewport.MapItems.Where(i => !i.Hidden && i.Meshes.Count > 0 && (i.BoundsMax - i.BoundsMin).Length() < 20f).OrderBy(i => i.Name, StringComparer.Ordinal).Take(1500))
					{
						foreach (MeshData md in it.Meshes.Where(m => m.Material?.AlphaTested != true && !it.VegCard))
						{
							int nt = md.Indices.Count / 3;
							for (int k = 0; k < Math.Min(6, nt) && rays < 12000; k++)
							{
								int tri = rnd.Next(nt);
								int ia = md.Indices[3 * tri], ib = md.Indices[3 * tri + 1], ic = md.Indices[3 * tri + 2];
								if ((uint)ia >= (uint)md.Vertices.Count || (uint)ib >= (uint)md.Vertices.Count || (uint)ic >= (uint)md.Vertices.Count || ia == ib)
								{
									continue;
								}
								Vector3 a = Vector3.Transform(md.Vertices[ia], it.Transform), b = Vector3.Transform(md.Vertices[ib], it.Transform), cc = Vector3.Transform(md.Vertices[ic], it.Transform);
								Vector3 n = Vector3.Cross(b - a, cc - a);
								if (n.LengthSquared() < 1e-8f)
								{
									continue;
								}
								n = Vector3.Normalize(n) * (it.Transform.GetDeterminant() < 0f ? -1f : 1f);
								Vector3 ctr = (a + b + cc) / 3f, o = ctr + n * 3f, d = -n;
								rays++;
								var oldPick = _viewport.PickTriangleRay(o, d, visibleOnly: false);
								if (oldPick == null || _viewport.TriangleSeen(oldPick.Value.Item, oldPick.Value.Mesh, oldPick.Value.Tri, o, d))
								{
									continue;
								}
								oldHidden++;
								var newPick = _viewport.PickTriangleRay(o, d);
								bool seen = newPick != null && _viewport.TriangleSeen(newPick.Value.Item, newPick.Value.Mesh, newPick.Value.Tri, o, d);
								newSeen += seen ? 1 : 0;
								spots++;
								if (first.Length == 0)
								{
									first = $"{it.Name}/{md.Name}: old pick {oldPick.Value.Item.Name}/{oldPick.Value.Mesh.Name} #{oldPick.Value.Tri} (not drawn there), new pick {newPick?.Item.Name}/{newPick?.Mesh.Name} #{newPick?.Tri}";
								}
							}
						}
					}
					rep.Add($"     geometry edit pick: {rays} rays at drawn faces, old pick took a face not drawn there (back face / see-through) {oldHidden}x; e.g. {first}");
					Check(oldHidden == 0 || newSeen == spots, $"Geometry edit picks the drawn face, not a hidden layer on it ({newSeen} of {spots})");
				}
				// a child spawner is stored in its parent's space (window papers / drawer pickups stood near the world origin)
				Spawner par = SpawnerPresets.SimpleObject(new Vector3(10f, 0f, 0f), _ => _document.GenerateSpawnerName("selftest-parent-1"));
				par.RotationEuler = new Vector3(0f, 90f, 0f);
				Spawner kid = SpawnerPresets.SimpleObject(new Vector3(1f, 0.5f, 0f), _ => _document.GenerateSpawnerName("selftest-child-1"));
				kid.Parent = par;
				RunWithTicksSuspended(() => { _document.AddSpawner(par); _document.AddSpawner(kid); });
				await Task.Delay(500);
				Vector3 wantW = new Vector3(10f, 0.5f, -1f);
				Vector3? drawn = _viewport!.MarkerPosition(kid);
				Check(drawn is Vector3 d0 && Vector3.Distance(d0 - new Vector3(0f, d0.Y - 0.5f, 0f), wantW) < 0.05f && Vector3.Distance(SpawnerSpace.WorldPosition(kid), wantW) < 1e-3f, $"a child is drawn in its parent's space (drawn {drawn}, want {wantW})");
				par.Position += new Vector3(0f, 0f, 5f);
				_document.NotifyChanged(par);
				await Task.Delay(300);
				Check(_viewport.MarkerPosition(kid) is Vector3 d1 && MathF.Abs(d1.Z - (wantW.Z + 5f)) < 0.05f, $"the child follows its parent ({_viewport.MarkerPosition(kid)})");
				SpawnerSpace.SetParentKeepWorld(kid, null);
				Check(Vector3.Distance(kid.Position, wantW + new Vector3(0f, 0f, 5f)) < 1e-3f, $"unparenting keeps where it stands ({kid.Position})");
				RunWithTicksSuspended(() => _document.RemoveSpawners(new List<Spawner> { kid, par }));
				// grass painter: this map's grass in the list, a dab paints clumps drawn with the level mesh, one undo removes the stroke
				SetGrassMode(true);
				await Task.Delay(500);
				rep.Add($"     grass painter kinds: {string.Join(", ", LevelMeshArt.All().Select(k => k.Asset + " x" + k.Count).Take(8))}");
				Check(_gpList != null && _gpList.Items.Count > 0 && _gpList.SelectedItems.Count == 1, $"the painter lists this map's grass ({_gpList?.Items.Count ?? 0} kinds)");
				Vector3 dab = pts.Length > 0 ? pts[0] : Vector3.Zero;
				float? gy = _viewport.SurfaceBelow(dab.X, dab.Y + 3f, dab.Z, 3f, 10f, out _);
				int before0 = _document.Spawners.Count;
				_gpStroke = true;
				GpStampAt(new Vector3(dab.X, gy ?? dab.Y, dab.Z), false);
				int painted = _document.Spawners.Count - before0;
				GpEndStroke();
				for (int i = 0; i < 40 && _viewport.ArtGroupsLoading > 0; i++)
				{
					await Task.Delay(250);
				}
				Spawner? g0 = _document.Spawners.LastOrDefault(s => LevelMeshArt.IsArt(s.ArtGroup));
				Check(painted > 0 && g0 != null, $"a dab paints clumps ({painted}, ground {gy})");
				Check(g0 != null && _viewport.MarkerUsesArt(g0), "a clump draws with the level's own mesh");
				Undo_Click(this, null!);
				await Task.Delay(300);
				Check(_document.Spawners.Count == before0, $"one Ctrl+Z takes the stroke back ({_document.Spawners.Count - before0} left)");
				_gpWin?.Close();
				List<MapKit.Issue> issues = RunChecks();
				rep.Add($"     map check: {issues.Count(i => i.Level == MapKit.Severity.Error)} errors, {issues.Count(i => i.Level == MapKit.Severity.Warn)} warnings, collision loaded {_viewport!.CollisionDataLoaded}");
				Check(!_viewport.CollisionOnlyProbes, "the map check leaves the probes as they were");
			}
			catch (Exception ex)
			{
				Check(false, ex.ToString());
			}
			rep.Insert(0, fails == 0 ? "PASS" : $"FAIL {fails}");
			File.WriteAllLines(Path.Combine(AppPaths.LogDirectory, "selftest-leveldelete.txt"), rep);
			Log.Info("leveldelete test: done " + rep[0]);
			Environment.Exit(fails == 0 ? 0 : 1);
		}
		_viewport.MapGeometryCompleted += () =>
		{
			if (!started)
			{
				started = true;
				Dispatcher.BeginInvoke(DispatcherPriority.ApplicationIdle, (Action)(() => _ = Run()));
			}
		};
		return true;
	}
}
