using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace TLOUSceneEditor.Core;

/// <summary>
/// Meshes of the open level used as objects (the grass painter): art group "t2r-lv-&lt;asset&gt;" = one placement of that asset in this map's levels.
/// The editor draws it with the level's own mesh and material; the map build turns each one used into a prop of its own (visual only, no collision).
/// </summary>
public static class LevelMeshArt
{
	public const string Prefix = "t2r-lv-";

	public sealed class Source
	{
		public string Art = "";
		public string Asset = "";
		public string Level = "";
		public long Record = -1;
		public List<MeshData> Meshes = new List<MeshData>();
		public int Count;              // placements of it in the open map
		public float Height;           // m, of one placement
		public object? Item;           // the level placement (MapItem) it was read from: the Game view draws its pieces with the level's own shader
	}

	private static readonly Dictionary<string, Source> _byArt = new Dictionary<string, Source>(StringComparer.OrdinalIgnoreCase);
	private static readonly object Lock = new object();

	public static bool IsArt(string? art) => art != null && art.StartsWith(Prefix, StringComparison.OrdinalIgnoreCase);

	/// <summary>Art group name of a level asset (lower case, letters / digits / - _ only).</summary>
	public static string ArtOf(string asset)
	{
		StringBuilder b = new StringBuilder(Prefix);
		foreach (char c in asset.ToLowerInvariant())
		{
			b.Append(char.IsLetterOrDigit(c) || c == '-' || c == '_' ? c : '-');
		}
		return b.ToString();
	}

	public static void Clear()
	{
		lock (Lock)
		{
			_byArt.Clear();
		}
	}

	public static void Register(Source s)
	{
		lock (Lock)
		{
			_byArt[s.Art] = s;
		}
	}

	public static Source? Get(string art)
	{
		lock (Lock)
		{
			return _byArt.TryGetValue(art, out Source? s) ? s : null;
		}
	}

	/// <summary>The meshes of an art group (empty when the open map does not have it).</summary>
	public static List<MeshData> Meshes(string art) => Get(art)?.Meshes.ToList() ?? new List<MeshData>();

	public static List<Source> All()
	{
		lock (Lock)
		{
			return _byArt.Values.ToList();
		}
	}
}
