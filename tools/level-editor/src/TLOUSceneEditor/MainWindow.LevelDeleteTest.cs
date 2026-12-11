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
				// an object split into two submeshes of the same name (Houses fence res_bow_house_fence_a: 656 + 304 triangles): a removal of the
				// second part redrew the first ("Remove triangles did nothing"), the lasso took one part only, removed faces stayed pickable
				await GeoPartsTest(rep, Check);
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
				HashSet<Spawner> had0 = _document.Spawners.ToHashSet();
				_gpStroke = true;
				GpStampAt(new Vector3(dab.X, gy ?? dab.Y, dab.Z), false);
				int painted = _document.Spawners.Count - before0;
				List<Spawner> new0 = _document.Spawners.Where(s => !had0.Contains(s)).ToList();
				Check(new0.Count > 0 && new Vector2(new0[0].Position.X - dab.X, new0[0].Position.Z - dab.Z).Length() < 0.01f, "the first clump of a dab sits under the cursor");
				Check(new0.All(s => s.Position.Y < (gy ?? dab.Y) + 0.61f), $"no clump above the cursor's ground (highest {(new0.Count > 0 ? new0.Max(s => s.Position.Y) - (gy ?? dab.Y) : 0):0.00} m up)");
				GpEndStroke();
				for (int i = 0; i < 40 && _viewport.ArtGroupsLoading > 0; i++)
				{
					await Task.Delay(250);
				}
				Spawner? g0 = _document.Spawners.LastOrDefault(s => LevelMeshArt.IsArt(s.ArtGroup));
				Check(painted > 0 && g0 != null, $"a dab paints clumps ({painted}, ground {gy})");
				Check(g0 != null && _viewport.MarkerUsesArt(g0), "a clump draws with the level's own mesh");
				if (g0 != null)
				{
					await GrassReopenTest(g0, Check);
				}
				Undo_Click(this, null!);
				await Task.Delay(300);
				Check(_document.Spawners.Count == before0, $"one Ctrl+Z takes the stroke back ({_document.Spawners.Count - before0} left)");
				_gpWin?.Close();
				List<MapKit.Issue> issues = RunChecks();
				rep.Add($"     map check: {issues.Count(i => i.Level == MapKit.Severity.Error)} errors, {issues.Count(i => i.Level == MapKit.Severity.Warn)} warnings, collision loaded {_viewport!.CollisionDataLoaded}");
				Check(!_viewport.CollisionOnlyProbes, "the map check leaves the probes as they were");
				PickRayTest(rep, Check);
				await ColGeoTest(rep, Check);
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

	/// <summary>self-test (leveldelete): Geometry edit on an object split into several submeshes of the same name.</summary>
	private async Task GeoPartsTest(List<string> rep, Action<bool, string> Check)
	{
		MapItem? it = _viewport!.MapItems.Where(i => !i.Hidden && i.Meshes.Any(m => m.Name.Contains("bow_house_fence_aShape_shader1")) && i.Meshes.Count(m => m.Name.Contains("bow_house_fence_aShape_shader1")) > 1).FirstOrDefault()
			?? _viewport.MapItems.FirstOrDefault(i => !i.Hidden && i.Meshes.GroupBy(m => m.Name).Any(g => g.Count() > 1 && g.All(m => m.FileOffset >= 0 && m.Indices.Count >= 30)));
		if (it == null)
		{
			Check(false, "an object split into two submeshes of the same name exists in this map");
			return;
		}
		string nm = it.Meshes.GroupBy(m => m.Name).First(g => g.Count() > 1).Key;
		List<MeshData> parts = it.Meshes.Where(m => m.Name == nm).ToList();
		rep.Add($"     parts test: {it.Name} ({LevelOf(it)}) / {nm}: {parts.Count} parts, {string.Join(" + ", parts.Select(m => $"{m.Indices.Count / 3} @0x{m.FileOffset:x}"))} triangles");
		SetGeoMode(true);
		await Task.Delay(500);
		// 1. saved removals of this object (the designer's Houses parts 1 + 2): each is drawn removed on ITS part
		List<GeoEditEntry> saved = _geoEdits.Where(e => e.Active && e.Kind == "tris" && e.Level == LevelOf(it) && e.Mesh == nm).ToList();
		foreach (GeoEditEntry e in saved)
		{
			MeshData? m = GeoMeshOf(it, e);
			HashSet<int>? gone = m == null ? null : _viewport.RemovedTris(it, m);
			Check(m != null && (e.SubOffset.Length == 0 || "0x" + m.FileOffset.ToString("x") == e.SubOffset) && gone != null && e.Tris.All(gone.Contains), $"saved removal {e.Name} ({e.Tris.Count} triangles, {e.SubOffset}) is drawn removed on its own part ({gone?.Count ?? 0} removed there)");
		}
		foreach (GeoEditEntry e in saved)
		{
			e.Active = false;
			ApplyOne(e, false);
		}
		await Task.Delay(300);
		Check(parts.All(m => (_viewport.RemovedTris(it, m)?.Count ?? 0) == 0), "with them off every part is drawn whole");
		// 2. a box drag over the object takes every part
		Vector3 lo = new Vector3(float.MaxValue), hi = new Vector3(float.MinValue);
		foreach (MeshData m in parts)
		{
			foreach (Vector3 v in m.Vertices)
			{
				Vector3 w = Vector3.Transform(v, it.Transform);
				lo = Vector3.Min(lo, w);
				hi = Vector3.Max(hi, w);
			}
		}
		Vector3 c = (lo + hi) * 0.5f;
		float r = MathF.Max(3f, (hi - lo).Length() * 1.2f);
		Vector3 eye = c + Vector3.Normalize(new Vector3(0.7f, 0.45f, 0.55f)) * r;
		_viewport.CameraController.PlaceAt(new Location(eye.X, eye.Y, eye.Z), c - eye);
		await Task.Delay(400);
		double x0 = double.MaxValue, y0 = double.MaxValue, x1 = double.MinValue, y1 = double.MinValue;
		int inView = 0, total = 0;
		foreach (MeshData m in parts)
		{
			foreach (Vector3 v in m.Vertices)
			{
				total++;
				if (_viewport.WorldToView(Vector3.Transform(v, it.Transform), out System.Windows.Point sp))
				{
					inView++;
					x0 = Math.Min(x0, sp.X); y0 = Math.Min(y0, sp.Y); x1 = Math.Max(x1, sp.X); y1 = Math.Max(y1, sp.Y);
				}
			}
		}
		_geoItem = it;
		_geoMesh = parts[0];
		_geoSel = new HashSet<int> { Enumerable.Range(0, parts[0].Indices.Count / 3).First(t => parts[0].Indices[3 * t] != parts[0].Indices[3 * t + 1]) };   // as a user does: click the fence, then drag around it
		_geoSelMore.Clear();
		bool wasLasso = _geoLasso;
		_geoLasso = false;
		_geoDown = new System.Windows.Point(x0 - 4, y0 - 4);
		GeoDragEnd(new System.Windows.Point(x1 + 4, y1 + 4), false, false);
		_geoLasso = wasLasso;
		int live = parts.Sum(m => Enumerable.Range(0, m.Indices.Count / 3).Count(t => m.Indices[3 * t] != m.Indices[3 * t + 1]));
		var sel = GeoSelParts();
		rep.Add($"     drag box ({x0:0},{y0:0})-({x1:0},{y1:0}), {inView} of {total} vertices in view: {sel.Count} parts, {sel.Sum(p => p.Tris.Count)} of {live} triangles; status: {_geoStatus?.Text}");
		Check(sel.Count == parts.Count && sel.Sum(p => p.Tris.Count) == live, $"a drag over the whole object selects every part ({sel.Sum(p => p.Tris.Count)} of {live} triangles in {sel.Count} of {parts.Count} parts)");
		// 3. Remove triangles: one entry per part (each with its submesh offset), each drawn removed on its part, one undo step
		int undo0 = _document.Undo.UndoCount;
		GeoRemove(false);
		await Task.Delay(300);
		List<GeoEditEntry> made = _geoEdits.Where(e => e.Active && e.Kind == "tris" && !saved.Contains(e) && e.Level == LevelOf(it) && e.Mesh == nm).ToList();
		Check(made.Count == parts.Count && made.Select(e => e.SubOffset).Distinct().Count() == parts.Count, $"Remove triangles wrote one entry per part ({made.Count}: {string.Join(", ", made.Select(e => e.SubOffset + " x" + e.Tris.Count))})");
		Check(parts.All(m => (_viewport.RemovedTris(it, m)?.Count ?? 0) == Enumerable.Range(0, m.Indices.Count / 3).Count(t => m.Indices[3 * t] != m.Indices[3 * t + 1])), "every part is drawn without its triangles");
		Check(_document.Undo.UndoCount == undo0 + 1, $"one undo step ({_document.Undo.UndoCount - undo0})");
		int collGone = made.Sum(e => _geoCollHidden.TryGetValue(e, out var ch) ? ch.Idx.Count : 0);
		Check(collGone >= 20, $"the cut takes the fence's collision out of the overlay too ({collGone} collision triangles; the build's coll_box takes the same)");
		List<GeoEditEntry> ivy = _geoEdits.Where(e => e.Active && e.Kind == "instance" && e.Collision == "none" && !saved.Contains(e)).ToList();
		List<MapItem> ivyItems = _viewport.MapItems.Where(i => ivy.Any(e => e.Level == LevelOf(i) && e.Record == "0x" + i.RecordOffset.ToString("x"))).ToList();
		rep.Add($"     ivy taken with the cut: {string.Join(", ", ivy.Select(e => e.Name + " " + e.Level + " " + e.Record))}");
		Check(ivy.Count > 0 && ivyItems.Count == ivy.Count && ivyItems.All(i => i.Hidden), $"the ivy hanging on the cut goes with it ({ivy.Count} card(s), {ivyItems.Count(i => i.Hidden)} hidden)");
		// a click on a removed face goes through it
		MeshData p1 = parts[parts.Count - 1];
		int tt = Enumerable.Range(0, p1.Indices.Count / 3).First(t => p1.Indices[3 * t] != p1.Indices[3 * t + 1]);
		Vector3 ta = Vector3.Transform(p1.Vertices[p1.Indices[3 * tt]], it.Transform), tb = Vector3.Transform(p1.Vertices[p1.Indices[3 * tt + 1]], it.Transform), tc = Vector3.Transform(p1.Vertices[p1.Indices[3 * tt + 2]], it.Transform);
		Vector3 tctr = (ta + tb + tc) / 3f, tn = Vector3.Normalize(Vector3.Cross(tb - ta, tc - ta));
		var pk = _viewport.PickTriangleRay(tctr + tn * 2f, -tn);
		Check(pk == null || !ReferenceEquals(pk.Value.Mesh, p1) || pk.Value.Tri != tt, "a click on a removed face does not take it");
		Undo_Click(this, null!);
		await Task.Delay(300);
		Check(!_geoEdits.Any(made.Contains) && parts.All(m => (_viewport.RemovedTris(it, m)?.Count ?? 0) == 0), "Ctrl+Z brings every part back");
		Check(ivyItems.All(i => !i.Hidden) && !_geoEdits.Any(ivy.Contains), "Ctrl+Z brings the ivy back too");
		Check(made.All(e => !_geoCollHidden.ContainsKey(e)), "Ctrl+Z brings the collision back");
		foreach (GeoEditEntry e in saved)
		{
			if (!_geoEdits.Contains(e))
			{
				_geoEdits.Add(e);
			}
			e.Active = true;
			ApplyOne(e, true);
		}
		SaveGeoEdits();
		SetGeoMode(false);
	}
}
