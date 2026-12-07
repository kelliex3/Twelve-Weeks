using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Numerics;
using System.Text;
using Newtonsoft.Json.Linq;
using TLOUSceneEditor.Core;

namespace TLOUSceneEditor.Viewport;

/// <summary>Baked light of objects cut out of another map (sdk/lightbake/lb_bake.py).  A copy's light belongs to one exact place: the folder
/// name holds the place, so a copy that moves falls back to its old light until it is baked again.</summary>
public sealed partial class GameView
{
	private readonly Dictionary<(string Art, Matrix4x4 World), string?> _baked = new Dictionary<(string, Matrix4x4), string?>();

	/// <summary>The light pictures of the level around the baked copies are used (only when every copy stands where it was baked).</summary>
	internal bool UseBakedSurroundings { get; set; }

	/// <summary>A light bake of this map is on disk (used or not).</summary>
	internal bool HasBake => File.Exists(Path.Combine(BakeRoot, "job.json"));

	/// <summary>Status line left up once the view is ready ("" = none): why the bake on disk is not shown.</summary>
	internal string ReadyNote { get; set; } = "";

	/// <summary>Level pieces drawn with removed / moved triangles (Geometry edit), as last sent: draw number, local corners, index list.</summary>
	private readonly Dictionary<int, (IReadOnlyList<Vector3> V, IReadOnlyList<int> I)> _edited = new Dictionary<int, (IReadOnlyList<Vector3>, IReadOnlyList<int>)>();

	/// <summary>Draw numbers of one level object (the copies of its placement record that stand where it came from).</summary>
	internal List<int> DrawsOf(MapItem it)
	{
		List<int> r = new List<int>();
		if (_draws == null || _base == null || it.PlacementOffset <= 0 || !_draws.TryGetValue((Path.GetFileNameWithoutExtension(it.Source), (uint)it.PlacementOffset), out List<int>? list))
		{
			return r;
		}
		foreach (int i in list)
		{
			if (Vector3.DistanceSquared(_base[i].Translation, it.BaseTransform.Translation) <= 1e-4f && MathF.Abs(_base[i].M11 - it.BaseTransform.M11) + MathF.Abs(_base[i].M33 - it.BaseTransform.M33) <= 1e-2f)
			{
				r.Add(i);
			}
		}
		return r;
	}

	/// <summary>The level changes the last bake was made for ("" = none).</summary>
	internal string BakedSig()
	{
		try
		{
			string f = Path.Combine(BakeRoot, "job.json");
			return File.Exists(f) ? (string?)JObject.Parse(File.ReadAllText(f))["sig"] ?? "" : "";
		}
		catch
		{
			return "";
		}
	}

	private Process? _baker;
	private volatile bool _stopBake;

	/// <summary>Stops a running bake; the light that was there before stays.</summary>
	internal void StopBake()
	{
		_stopBake = true;
		try
		{
			_baker?.Kill(true);
		}
		catch
		{
		}
	}

	private string BakeRoot => Path.Combine(Cache, _name, "bake");

	internal static string BakeScript => Folder.Length > 0 ? Path.GetFullPath(Path.Combine(Folder, "..", "lightbake", "lb_bake.py")) : "";

	/// <summary>Folder name of a copy's light: the prefab and its place to the centimetre.</summary>
	internal static string BakeId(string art, Matrix4x4 w)
	{
		StringBuilder s = new StringBuilder(art.ToLowerInvariant());
		foreach (float f in new[] { w.M11, w.M12, w.M13, w.M21, w.M22, w.M23, w.M31, w.M32, w.M33, w.M41, w.M42, w.M43 })
		{
			s.Append('|').Append((long)Math.Round(f * 100.0));
		}
		ulong h = 14695981039346656037UL;
		foreach (char c in s.ToString())
		{
			h = (h ^ c) * 1099511628211UL;
		}
		return $"{LevelPrefabs.NameOf(art).ToLowerInvariant()}-{h:x16}";
	}

	private string? BakedFolder(string art, Matrix4x4 world)
	{
		if (!LevelPrefabs.IsArt(art))
		{
			return null;
		}
		if (_baked.Count > 4096)
		{
			_baked.Clear();   // a copy dragged around
		}
		if (!_baked.TryGetValue((art, world), out string? d))
		{
			string f = Path.Combine(BakeRoot, BakeId(art, world));
			_baked[(art, world)] = d = File.Exists(Path.Combine(f, "ok")) ? f : null;
		}
		return d;
	}

	/// <summary>Names of the copies the last bake of this map was made for.</summary>
	private HashSet<string> BakedIds()
	{
		try
		{
			string f = Path.Combine(BakeRoot, "job.json");
			return File.Exists(f) ? JObject.Parse(File.ReadAllText(f))["add"]!.Select(a => (string)a["id"]!).ToHashSet() : new HashSet<string>();
		}
		catch
		{
			return new HashSet<string>();
		}
	}

	/// <summary>0 = every copy has the light of its place, else how many copies do not (a removed copy counts too).</summary>
	internal int BakeOutOfDate(IReadOnlyCollection<(string Art, Matrix4x4 World)> copies)
	{
		HashSet<string> was = BakedIds(), now = copies.Select(c => BakeId(c.Art, c.World)).ToHashSet();
		return Math.Max(now.Count(i => !was.Contains(i)), was.Count(i => !now.Contains(i)));
	}

	/// <summary>Writes the bake job: the placed copies and the level pieces changed in the editor.</summary>
	/// <param name="removed">level objects removed for good (not the ones only hidden in the view)</param>
	/// <param name="sig">the editor's name for the level changes now (stored with the bake)</param>
	/// <returns>the job file (runs on the window's thread: it reads what the Game view shows now)</returns>
	internal string WriteBakeJob(IReadOnlyCollection<(string Art, Matrix4x4 World)> copies, IReadOnlyCollection<MapItem> removed, string sig)
	{
		JArray add = new JArray();
		foreach ((string art, Matrix4x4 w) in copies)
		{
			JArray p = (JArray)JObject.Parse(File.ReadAllText(LevelPrefabs.JsonPath(LevelPrefabs.NameOf(art))))["pivot"]!;
			Matrix4x4 m = Matrix4x4.CreateTranslation(-(float)p[0], -(float)p[1], -(float)p[2]) * w;
			add.Add(new JObject { ["id"] = BakeId(art, w), ["pack"] = art.ToLowerInvariant(), ["m"] = new JArray(m.M11, m.M21, m.M31, m.M41, m.M12, m.M22, m.M32, m.M42, m.M13, m.M23, m.M33, m.M43) });
		}
		// level pieces: removed objects, moved objects (old world -> new world), pieces with removed / moved triangles (Geometry edit)
		HashSet<int> gone = removed.SelectMany(DrawsOf).ToHashSet();
		JArray hide = new JArray(gone.OrderBy(i => i).Select(i => (object)i).ToArray());
		JArray move = new JArray();
		foreach (KeyValuePair<int, Matrix4x4?> e in _moved.ToList())
		{
			if (e.Value is not Matrix4x4 now || gone.Contains(e.Key) || _edited.ContainsKey(e.Key) || _base == null || !Matrix4x4.Invert(_base[e.Key], out Matrix4x4 inv))
			{
				continue;
			}
			Matrix4x4 d = inv * now;
			if (Math.Abs(d.M41) + Math.Abs(d.M42) + Math.Abs(d.M43) < 1e-4f && Math.Abs(d.M11 - 1) + Math.Abs(d.M22 - 1) + Math.Abs(d.M33 - 1) + Math.Abs(d.M12) + Math.Abs(d.M13) + Math.Abs(d.M21) + Math.Abs(d.M23) + Math.Abs(d.M31) + Math.Abs(d.M32) < 1e-5f)
			{
				continue;   // back where it was
			}
			move.Add(new JObject { ["draw"] = e.Key, ["m"] = new JArray(d.M11, d.M21, d.M31, d.M41, d.M12, d.M22, d.M32, d.M42, d.M13, d.M23, d.M33, d.M43) });
		}
		Directory.CreateDirectory(BakeRoot);
		string editFile = Path.Combine(BakeRoot, "next-edit.bin");
		int edited = 0;
		using (BinaryWriter w = new BinaryWriter(File.Create(editFile)))
		{
			foreach (KeyValuePair<int, (IReadOnlyList<Vector3> V, IReadOnlyList<int> I)> e in _edited.ToList())
			{
				if (gone.Contains(e.Key) || _base == null)
				{
					continue;
				}
				Matrix4x4 world = _moved.TryGetValue(e.Key, out Matrix4x4? mv) && mv is Matrix4x4 m2 ? m2 : _base[e.Key];
				IReadOnlyList<Vector3> v = e.Value.V;
				IReadOnlyList<int> ix = e.Value.I;
				int n = ix.Count / 3;
				w.Write(e.Key);
				w.Write(n);
				for (int t = 0; t < n; t++)
				{
					w.Write(t);
					for (int k = 0; k < 3; k++)
					{
						int j = ix[3 * t + k];
						Vector3 p = j >= 0 && j < v.Count ? Vector3.Transform(v[j], world) : new Vector3(float.NaN);
						w.Write(p.X);
						w.Write(p.Y);
						w.Write(p.Z);
					}
				}
				edited++;
			}
		}
		Log.Info($"Bake light: {copies.Count} copies, {gone.Count} removed level pieces, {move.Count} moved, {edited} with changed triangles.");
		string job = Path.Combine(BakeRoot, "next.json");
		File.WriteAllText(job, new JObject { ["add"] = add, ["hide"] = hide, ["move"] = move, ["edit_file"] = editFile.Replace('\\', '/'), ["sig"] = sig, ["around"] = true }.ToString());
		return job;
	}

	/// <summary>Runs the light baker on a job of WriteBakeJob; every progress line goes to say.  Runs on a worker thread.  "" = done, else what went wrong.</summary>
	internal string Bake(string job, Action<int, string> say)
	{
		string script = BakeScript;
		if (!File.Exists(script))
		{
			return "the light baker is not here: " + script;
		}
		ProcessStartInfo psi = new ProcessStartInfo("python") { WorkingDirectory = Path.GetDirectoryName(script)!, UseShellExecute = false, CreateNoWindow = true, RedirectStandardOutput = true, RedirectStandardError = true };
		foreach (string a in new[] { "-u", script, _name, job })
		{
			psi.ArgumentList.Add(a);
		}
		psi.Environment["T2R_GVCACHE"] = Cache.Replace('\\', '/');
		psi.Environment["PYTHONIOENCODING"] = "utf-8";
		StringBuilder err = new StringBuilder();
		_stopBake = false;
		using Process p2 = Process.Start(psi) ?? throw new InvalidOperationException("python could not be started");
		try
		{
			p2.PriorityClass = ProcessPriorityClass.BelowNormal;
		}
		catch
		{
		}
		_baker = p2;
		p2.ErrorDataReceived += (_, e) =>
		{
			if (e.Data != null)
			{
				err.AppendLine(e.Data);
			}
		};
		p2.BeginErrorReadLine();
		string? line;
		while ((line = p2.StandardOutput.ReadLine()) != null)
		{
			string[] q = line.Split(' ', 3);
			if (q.Length == 3 && q[0] == "P" && int.TryParse(q[1], NumberStyles.Integer, CultureInfo.InvariantCulture, out int pct))
			{
				say(pct, q[2]);
			}
		}
		p2.WaitForExit();
		_baker = null;
		if (_stopBake)
		{
			return "stopped";
		}
		if (p2.ExitCode == 0)
		{
			return "";
		}
		Log.Warn("Bake light: " + err);
		return err.ToString().Split('\n', StringSplitOptions.RemoveEmptyEntries).LastOrDefault()?.Trim() ?? "exit " + p2.ExitCode;
	}
}
