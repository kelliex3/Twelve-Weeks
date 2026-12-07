using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows.Threading;
using Newtonsoft.Json.Linq;
using TLOUSceneEditor.Core;
using TLOUSceneEditor.Viewport;

namespace TLOUSceneEditor;

/// <summary>
/// Test hook: T2R_EDITOR_SELFTEST=spprefab with T2R_EDITOR_QUIET=1, T2R_EDITOR_SPPARTS = one SP level set (tsk-...), T2R_EDITOR_PXFIND = regex on the
/// object's name (default "plank"). Opens the SP part, lists the objects named like that, opens the smallest one in the Prefab editor
/// (Save as Prefab...), saves it as "selftest-spprefab" and waits for the cut.  logs\selftest-spprefab.txt; the spec and the cut prefab are
/// deleted afterwards.
/// </summary>
public partial class MainWindow
{
	private bool MaybeRunSpPrefabTest()
	{
		if (Environment.GetEnvironmentVariable("T2R_EDITOR_SELFTEST") != "spprefab" || _viewport == null)
		{
			return false;
		}
		string set = (Environment.GetEnvironmentVariable("T2R_EDITOR_SPPARTS") ?? "").Split(',')[0];
		string find = Environment.GetEnvironmentVariable("T2R_EDITOR_PXFIND") is { Length: > 0 } f ? f : "plank";
		const string Name = "selftest-spprefab";
		List<string> rep = new List<string>();
		int fails = 0;
		void Check(bool ok, string what)
		{
			rep.Add((ok ? "ok   " : "FAIL ") + what);
			fails += ok ? 0 : 1;
		}
		void End()
		{
			try
			{
				File.Delete(Path.Combine(PxDir, Name + ".json"));
				string cache = Path.GetDirectoryName(LevelPrefabs.PakPath(Name)) ?? "";
				if (LevelPrefabs.CacheRoot.Length > 0 && cache.Length > 0 && Directory.Exists(cache))
				{
					Directory.Delete(cache, true);
				}
			}
			catch (Exception ex)
			{
				rep.Add("     cleanup: " + ex.Message);
			}
			rep.Insert(0, fails == 0 ? "PASS" : $"FAIL {fails}");
			File.WriteAllLines(Path.Combine(AppPaths.LogDirectory, "selftest-spprefab.txt"), rep);
			Log.Info("spprefab test: done " + rep[0]);
			Environment.Exit(fails == 0 ? 0 : 1);
		}
		SpCampaign.Part? part = null;
		DateTime t0 = DateTime.UtcNow;
		int settle = 0, step = 0;
		DispatcherTimer t = new DispatcherTimer { Interval = TimeSpan.FromSeconds(2) };
		t.Tick += (_, _) =>
		{
			try
			{
				if (step == 0)
				{
					if (_freshOpen || _importQueue.Count > 0 || (_viewport.MapItems.Count == 0 && (DateTime.UtcNow - t0).TotalSeconds < 300) || ++settle < 8)
					{
						return;
					}
					System.Text.RegularExpressions.Regex rx = new System.Text.RegularExpressions.Regex(find, System.Text.RegularExpressions.RegexOptions.IgnoreCase);
					File.WriteAllLines(Path.Combine(AppPaths.LogDirectory, "selftest-spprefab-names.txt"), _viewport.MapItems.GroupBy(i => i.BaseName).OrderBy(g => g.Key).Select(g => $"{g.Key} x{g.Count()} | {(g.First().RecordOffset >= 0 ? "record" : "world mesh")} | {(g.First().BoundsMax - g.First().BoundsMin).Length():0.0} m | {LevelStem(g.First())}"));
					List<MapItem> hits = _viewport.MapItems.Where(i => i.Meshes.Count > 0 && (rx.IsMatch(i.Name) || rx.IsMatch(i.BaseName))).ToList();
					rep.Add($"     {set}: {_viewport.MapItems.Count} objects, {hits.Count} named *{find}*");
					foreach (MapItem i in hits.OrderBy(i => (i.BoundsMax - i.BoundsMin).Length()).Take(25))
					{
						rep.Add($"     {i.Name} | {LevelStem(i)} | record {(i.RecordOffset >= 0 ? "0x" + i.RecordOffset.ToString("x") : "none")} | merged {PxIsMerged(i)} | {i.Triangles} tris | {(i.BoundsMax - i.BoundsMin).Length():0.0} m | meshes {i.Meshes.Count} ({i.Meshes.Count(m => m.FileOffset < 0)} not in the file, {i.Meshes.Count(PrefabModel.Usable)} usable)");
					}
					MapItem? it = hits.Where(i => !i.Hidden).OrderBy(i => (i.BoundsMax - i.BoundsMin).Length()).FirstOrDefault();
					Check(it != null, $"an object named *{find}* in {set}");
					if (it == null)
					{
						t.Stop();
						End();
						return;
					}
					rep.Add($"     taken: {it.Name} ({LevelStem(it)})");
					PxOpen(it);
					rep.Add($"     Prefab editor: {_pxItems.Count} objects ({string.Join(", ", _pxItems.Take(6).Select(i => i.Name + (PxIsMerged(i) ? " [shared mesh]" : "")))}), {_pxItems.Sum(i => i.Triangles):N0} triangles");
					step = 1;
					return;
				}
				if (step == 1)
				{
					JObject? spec = PxSpec(Name, out string why);
					Check(spec != null, "the Prefab editor makes a spec" + (spec == null ? ": " + why : ""));
					if (spec == null)
					{
						t.Stop();
						End();
						return;
					}
					rep.Add("     spec: " + spec.ToString(Newtonsoft.Json.Formatting.None).Substring(0, Math.Min(600, spec.ToString(Newtonsoft.Json.Formatting.None).Length)));
					_pxName!.Text = Name;
					step = 2;
					t.Stop();
					PxSave((code, lines) =>
					{
						rep.AddRange(lines.Select(l => "     " + l));
						Check(code == 0, $"the prefab is cut out of the level (exit {code})");
						List<MeshData> m = code == 0 ? LevelPrefabs.LoadMeshes(Name) : new List<MeshData>();
						Check(code != 0 || m.Sum(x => x.Indices.Count / 3) > 0, $"the prefab has {m.Sum(x => x.Indices.Count / 3):N0} faces");
						End();
					});
				}
			}
			catch (Exception ex)
			{
				t.Stop();
				Check(false, "step " + step + ": " + ex);
				End();
			}
		};
		Dispatcher.BeginInvoke(DispatcherPriority.ApplicationIdle, (Action)(async () =>
		{
			await System.Threading.Tasks.Task.Delay(3000);
			part = SpCampaign.Chapters.SelectMany(x => x.Parts).FirstOrDefault(p => p.Set == set);
			if (part == null)
			{
				Check(false, "SP part " + set);
				End();
				return;
			}
			try
			{
				t0 = DateTime.UtcNow;
				SpContent c = await PrepareSpPart(part, true, false, (_, _) => { }, default);
				ShowSpPart(part, c, false);
				t0 = DateTime.UtcNow;
				t.Start();
			}
			catch (Exception ex)
			{
				Check(false, set + ": " + ex);
				End();
			}
		}));
		return true;
	}
}
