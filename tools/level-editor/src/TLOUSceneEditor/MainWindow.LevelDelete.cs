using System.Collections.Generic;
using System.IO;
using System.Linq;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Editing;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>Delete key on selected level objects: each one becomes a whole-instance removal (render + its collision), the same edit as
/// Geometry edit "Remove whole instance".  One Ctrl+Z brings them all back.</summary>
public partial class MainWindow
{
	/// <summary>Removes the selected level objects; false = nothing was selected.</summary>
	private bool DeleteSelectedLevelItems()
	{
		if (_viewport == null || _sceneKey == null || _viewport.SelectedMapItems.Count == 0)
		{
			return false;
		}
		List<MapItem> items = _viewport.SelectedMapItems.ToList();
		List<GeoEditEntry> made = new List<GeoEditEntry>();
		int merged = 0;
		foreach (MapItem it in items)
		{
			if (it.RecordOffset < 0)
			{
				merged++;   // a mesh of the whole level in world space: only its triangles can go (Geometry edit)
				continue;
			}
			GeoEditEntry g = new GeoEditEntry
			{
				Level = LevelOf(it),
				Asset = it.BaseName,
				Collision = "inside",
				Kind = "instance",
				Record = "0x" + it.RecordOffset.ToString("x"),
				Name = it.Name + " (instance)",
				Box = new[] { it.BoundsMin.X, it.BoundsMin.Y, it.BoundsMin.Z, it.BoundsMax.X, it.BoundsMax.Y, it.BoundsMax.Z }
			};
			if (_geoEdits.Any(e => e.Active && e.Kind == "instance" && e.Id == g.Id) || made.Any(e => e.Id == g.Id))
			{
				continue;   // already removed (two copies of one record)
			}
			made.Add(g);
		}
		if (made.Count == 0)
		{
			NoticeKit(merged > 0 ? "This piece is part of a mesh that covers the whole level: open Geometry edit (Ctrl+Shift+G) and remove its triangles." : "Already removed.");
			return true;
		}
		_viewport.SelectMapItem(null);
		LevelDeleteCommand cmd = new LevelDeleteCommand(this, made);
		cmd.Apply();
		_document.Undo.Record(cmd);
		string what = made.Count == 1 ? made[0].Name : $"{made.Count} objects";
		NoticeKit($"Deleted {what} (render + its collision). Saved to {Path.GetFileName(GeoSpecPath() ?? "(not saved)")}. Ctrl+Z brings it back." + (merged > 0 ? $" {merged} piece(s) of whole-level meshes were left: remove their triangles in Geometry edit." : ""));
		return true;
	}

	private sealed class LevelDeleteCommand : IEditorCommand
	{
		private readonly MainWindow _w;
		private readonly List<GeoEditEntry> _g;
		private readonly List<GeoEditEntry> _replaced = new List<GeoEditEntry>();

		public string Description { get; }

		public LevelDeleteCommand(MainWindow w, List<GeoEditEntry> g)
		{
			_w = w;
			_g = g;
			Description = g.Count == 1 ? "Delete " + g[0].Name : $"Delete {g.Count} level objects";
		}

		public void Apply()
		{
			_replaced.Clear();
			foreach (GeoEditEntry g in _g)
			{
				// an older, restored entry of the same record would keep it "restored" in the build
				_replaced.AddRange(_w._geoEdits.Where(e => e.Kind == "instance" && e.Level == g.Level && e.Id == g.Id && !ReferenceEquals(e, g)));
				_w._geoEdits.RemoveAll(e => e.Kind == "instance" && e.Level == g.Level && e.Id == g.Id);
				_w._geoEdits.Add(g);
				g.Active = true;
				_w.ApplyOne(g, true);
			}
			_w.SaveGeoEdits();
			_w.RefreshGeoList();
			_w.GeoLiveEditsChanged();
		}

		public void Revert()
		{
			foreach (GeoEditEntry g in _g)
			{
				_w.ApplyOne(g, false);
				_w._geoEdits.Remove(g);
			}
			_w._geoEdits.AddRange(_replaced);
			_w.SaveGeoEdits();
			_w.RefreshGeoList();
			_w.GeoLiveEditsChanged();
		}
	}
}
