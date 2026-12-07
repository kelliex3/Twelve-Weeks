using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Threading.Tasks;
using Egodystonic.TinyFFR;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>Self-test (leveldelete): pick offset at display scaling, Collision edit vs the wireframe, grey painted-grass boxes.</summary>
public partial class MainWindow
{
	/// <summary>A click goes where the pointer is: a world point projected to the view (DIP) and cast back lands on itself.</summary>
	private void PickRayTest(List<string> rep, Action<bool, string> Check)
	{
		var k = _viewport!.SurfaceScale;
		rep.Add($"     pick rays: cursor DIP x {k.X:0.###} / {k.Y:0.###} = render surface");
		Vector3 cam = new Vector3(_viewport.Camera.Position.X, _viewport.Camera.Position.Y, _viewport.Camera.Position.Z);
		Vector3 fwd = Vector3.Normalize(new Vector3(_viewport.Camera.ViewDirection.X, _viewport.Camera.ViewDirection.Y, _viewport.Camera.ViewDirection.Z));
		Vector3 right = Vector3.Normalize(Vector3.Cross(fwd, Vector3.UnitY));
		Vector3 up = Vector3.Cross(right, fwd);
		double worst = 0;
		int n = 0;
		foreach (var (a, b) in new[] { (-0.5f, 0.3f), (0.6f, 0.35f), (0.55f, -0.3f), (-0.45f, -0.35f), (0f, 0f) })
		{
			Vector3 p = cam + fwd * 12f + right * (a * 12f) + up * (b * 7f);
			if (!_viewport.WorldToView(p, out System.Windows.Point q))
			{
				continue;
			}
			var (o, d) = _viewport.RayFromSurface((int)Math.Round(q.X), (int)Math.Round(q.Y));
			float miss = Vector3.Cross(p - o, d).Length();      // distance of p from the ray
			worst = Math.Max(worst, miss / MathF.Max(1f, (p - o).Length()));
			n++;
		}
		Check(n >= 4 && worst < 0.01, $"a click casts through the point under the pointer, corners included ({n} points, worst miss {worst * 100:0.00} cm per m)");
	}

	/// <summary>Collision edit shows what the build hands to the collision stage: a moved object's collision at the new spot, a deleted object's gone.</summary>
	private async Task ColGeoTest(List<string> rep, Action<bool, string> Check)
	{
		List<MapItem> cands = _viewport!.MapItems.Where(i => LxEditable(i) && !i.Hidden && !i.Moved && (i.BoundsMax - i.BoundsMin).Length() < 6f).ToList();
		List<(MapItem It, float[][] Tris)> pick = new List<(MapItem, float[][])>();
		foreach (MapItem it in cands)
		{
			int[]? idx = LxCollIdx(it);
			var ct = _viewport.CollisionOf(LevelOf(it));
			if (idx == null || !ct.HasValue || idx.Length < 4 || idx.Length > 400 || pick.Any(p => LevelOf(p.It) != LevelOf(it) || Vector3.Distance(p.It.BoundsMin, it.BoundsMin) < 8f))
			{
				continue;
			}
			pick.Add((it, idx.Select(i => ct.Value.Tris.Skip(i * 9).Take(9).ToArray()).ToArray()));
			if (pick.Count == 2)
			{
				break;
			}
		}
		if (pick.Count < 2)
		{
			Check(false, $"two small level objects with collision of their own in one level ({pick.Count} found of {cands.Count})");
			return;
		}
		var (mv, mvTris) = pick[0];
		var (del, delTris) = pick[1];
		Vector3 off = new Vector3(1.5f, 0f, 0f);
		rep.Add($"     collision edit test: move {mv.Name} ({mvTris.Length} tris) by {off}, delete {del.Name} ({delTris.Length} tris), level {LevelOf(mv)}");
		_viewport.SelectMapItem(mv);
		LxApplyDelta(Matrix4x4.CreateTranslation(off));
		_viewport.SelectMapItem(del);
		DeleteSelectedLevelItems();
		await Task.Delay(300);
		SetColMode(true);
		for (int i = 0; i < 480 && (_colLoading > 0 || _colLevels.Count == 0); i++)
		{
			await Task.Delay(250);
		}
		ColLevel? L = _colLevels.FirstOrDefault(l => string.Equals(l.Level, LevelOf(mv), StringComparison.OrdinalIgnoreCase));
		if (L == null)
		{
			Check(false, "Collision edit loaded the level");
		}
		else
		{
			float[] Shift(float[] t) => t.Select((v, j) => j % 3 == 0 ? v + off.X : v).ToArray();
			int atNew = mvTris.Count(t => ColFindTri(L, Shift(t)) >= 0), atOld = mvTris.Count(t => ColFindTri(L, t) >= 0), delLeft = delTris.Count(t => ColFindTri(L, t) >= 0);
			Check(atNew >= mvTris.Length * 0.9, $"Collision edit shows the moved object's collision at the new spot ({atNew} of {mvTris.Length})");
			Check(atOld <= mvTris.Length * 0.1, $"... and not at the old spot any more ({atOld} left)");
			Check(delLeft <= delTris.Length * 0.1, $"Collision edit no longer shows the deleted object's collision ({delLeft} of {delTris.Length} left)");
			Check(ColGeoSummary().Length > 0, "Collision edit says the geometry edits are already applied: " + ColGeoSummary());
		}
		SetColMode(false);
		await Task.Delay(300);
		Undo_Click(this, null!);
		Undo_Click(this, null!);
		await Task.Delay(300);
		Check(!mv.Moved && !del.Hidden, "two Ctrl+Z put both objects back");
	}

	/// <summary>Painted grass reopened before the level geometry: the clump art loads empty (grey cube), then takes the level mesh once the level is in.</summary>
	private async Task GrassReopenTest(Spawner g0, Action<bool, string> Check)
	{
		string art = g0.ArtGroup;
		LevelMeshArt.Source? had = LevelMeshArt.Get(art);
		LevelMeshArt.Clear();                       // as at map open: no level meshes registered yet
		_viewport!.ReloadArt(art);
		for (int i = 0; i < 40 && _viewport.ArtGroupsLoading > 0; i++)
		{
			await Task.Delay(250);
		}
		bool grey = !_viewport.MarkerUsesArt(g0);
		GpRegisterPainted();                        // what MapGeometryCompleted runs
		for (int i = 0; i < 40 && (_viewport.ArtGroupsLoading > 0 || !_viewport.MarkerUsesArt(g0)); i++)
		{
			await Task.Delay(250);
		}
		Check(grey && _viewport.MarkerUsesArt(g0), $"painted grass loaded before the level (grey box: {grey}) draws its mesh once the level is in");
		if (had != null && LevelMeshArt.Get(art) == null)
		{
			LevelMeshArt.Register(had);
		}
	}
}
