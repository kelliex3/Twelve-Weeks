using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>Collision edit did not match the level collision wireframe: a moved object's collision showed at its old spot in Collision edit
/// (the wireframe followed it), and a deleted object's collision was still there, so it looked like it had to be deleted by hand.
/// The build applies the Geometry edits first (moved objects take their collision along, deleted objects take theirs out) and the Collision
/// edits last, on that result. Collision edit used to start from the level before the Geometry edits, so it showed collision that no longer
/// exists in game and invited deleting it by hand. Now it starts from the same state the build hands to the collision stage.</summary>
public partial class MainWindow
{
	private sealed record ColGeoOp(bool Remove, Vector3 Lo, Vector3 Hi, Matrix4x4 World, float Margin, Matrix4x4 Delta, float[]? Box, string Name);

	private readonly Dictionary<string, (int Moved, int Removed, int Tris)> _colGeoNote = new Dictionary<string, (int, int, int)>(StringComparer.OrdinalIgnoreCase);

	/// <summary>UI thread: what the active Geometry edits of `level` do to its collision (moves first, then removals; same choice of triangles as the
	/// wireframe: the object's box, level_edit.py obb_of).</summary>
	private List<ColGeoOp> ColGeoOps(string level)
	{
		List<ColGeoOp> ops = new List<ColGeoOp>();
		if (_viewport == null)
		{
			return ops;
		}
		foreach (GeoEditEntry g in _geoEdits.Where(e => e.Active && string.Equals(e.Level, level, StringComparison.OrdinalIgnoreCase) && e.Collision != "none"))
		{
			MapItem? it = g.Kind is "transform" or "instance" ? _viewport.MapItems.FirstOrDefault(i => string.Equals(LevelOf(i), level, StringComparison.OrdinalIgnoreCase) && "0x" + i.RecordOffset.ToString("x") == g.Record) : null;
			if (g.Kind == "transform" && it != null)
			{
				var (lo, hi) = _viewport.MapItemLocalBounds(it);
				ops.Add(new ColGeoOp(false, lo, hi, it.BaseTransform, LxCollMargin, g.DeltaMatrix, null, g.Name));
			}
			else if (g.Kind == "instance" && it != null)
			{
				var (lo, hi) = _viewport.MapItemLocalBounds(it);
				ops.Add(new ColGeoOp(true, lo, hi, it.Transform, 0.05f, Matrix4x4.Identity, null, g.Name));
			}
			else if (g.Kind == "tris" && g.Box.Length >= 6)
			{
				ops.Add(new ColGeoOp(true, default, default, Matrix4x4.Identity, 0f, Matrix4x4.Identity, g.Collision == "overlap" ? g.Box : ColCutBox(g.Box), g.Name));
			}
		}
		return ops.OrderBy(o => o.Remove).ToList();
	}

	/// <summary>The collision box of a triangle cut, as tools/maps/geoedit.coll_box: the render box grown 15 cm sideways, 25 cm up, 3 cm down.</summary>
	private static float[] ColCutBox(float[] b) => new[] { b[0] - 0.15f, b[1] - 0.03f, b[2] - 0.15f, b[3] + 0.15f, b[4] + 0.25f, b[5] + 0.15f };

	/// <summary>Worker thread: the collision triangles after the Geometry edits. Returns the input arrays when there is nothing to do.</summary>
	private static (float[] Tris, int Count, int Moved, int Removed) ColApplyGeo(float[] t, int n, List<ColGeoOp> ops)
	{
		if (ops.Count == 0)
		{
			return (t, n, 0, 0);
		}
		float[] a = (float[])t.Clone();
		HashSet<int> claimed = new HashSet<int>();
		HashSet<int> gone = new HashSet<int>();
		int moved = 0;
		foreach (ColGeoOp op in ops)
		{
			if (!op.Remove)
			{
				List<int> idx = ViewportHost.TrisInsideBox(a, n, op.Lo, op.Hi, op.World, op.Margin, claimed);
				foreach (int i in idx)
				{
					claimed.Add(i);
					for (int v = 0; v < 3; v++)
					{
						int o = i * 9 + 3 * v;
						Vector3 p = Vector3.Transform(new Vector3(a[o], a[o + 1], a[o + 2]), op.Delta);
						a[o] = p.X;
						a[o + 1] = p.Y;
						a[o + 2] = p.Z;
					}
				}
				moved += idx.Count > 0 ? 1 : 0;
				continue;
			}
			List<int> rm = op.Box != null ? GeoEditStore.CollisionInside(a, n, op.Box) : ViewportHost.TrisInsideBox(a, n, op.Lo, op.Hi, op.World, op.Margin, gone);
			foreach (int i in rm)
			{
				gone.Add(i);
			}
		}
		if (gone.Count == 0)
		{
			return (a, n, moved, 0);
		}
		float[] outT = new float[(n - gone.Count) * 9];
		int k = 0;
		for (int i = 0; i < n; i++)
		{
			if (!gone.Contains(i))
			{
				Array.Copy(a, i * 9, outT, k * 9, 9);
				k++;
			}
		}
		return (outT, k, moved, gone.Count);
	}

	/// <summary>One line for the Collision edit notice: what the Geometry edits already did to the collision shown.</summary>
	private string ColGeoSummary()
	{
		int m = _colGeoNote.Values.Sum(v => v.Moved), r = _colGeoNote.Values.Sum(v => v.Removed);
		if (m == 0 && r == 0)
		{
			return "";
		}
		List<string> parts = new List<string>();
		if (m > 0)
		{
			parts.Add($"{m} moved object(s) show their collision at the new spot");
		}
		if (r > 0)
		{
			parts.Add($"{r:N0} collision triangle(s) of removed geometry are already gone");
		}
		return "Geometry edits are applied here like in the build: " + string.Join(", ", parts) + ". No need to delete that collision by hand.";
	}
}
