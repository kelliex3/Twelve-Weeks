using System;
using System.Collections.Generic;
using System.Numerics;
using System.Runtime.InteropServices;

namespace TLOUSceneEditor.Core;

public static class SpawnerPresets
{
	public static Spawner SimpleObject(Vector3 position, Func<string, string> generateName)
	{
		Spawner obj = new Spawner
		{
			SpawnerName = generateName("simple-object-1"),
			ProcessType = T2RProcessTypes.SimpleObject,
			ArtGroup = "barrel-wood-hvk",
			AutoSpawn = true,
			Position = position
		};
		int num = 1;
		List<SpawnerProperty> list = new List<SpawnerProperty>(num);
		CollectionsMarshal.SetCount(list, num);
		CollectionsMarshal.AsSpan(list)[0] = new SpawnerProperty
		{
			PropertyName = "NavBlockerType",
			DataType = "Int32",
			DataValue = "1"
		};
		obj.SpawnerProperties = list;
		return obj;
	}

	public static Spawner ProcessNavBlocker(Vector3 position, Func<string, string> generateName)
	{
		Spawner obj = new Spawner
		{
			SpawnerName = generateName("nav-blocker-1"),
			ProcessType = T2RProcessTypes.ProcessNavBlocker,
			ArtGroup = "",
			AutoSpawn = true,
			Position = position
		};
		int num = 3;
		List<SpawnerProperty> list = new List<SpawnerProperty>(num);
		CollectionsMarshal.SetCount(list, num);
		Span<SpawnerProperty> span = CollectionsMarshal.AsSpan(list);
		span[0] = new SpawnerProperty
		{
			PropertyName = "size-z",
			DataType = "Float",
			DataValue = "1"
		};
		span[1] = new SpawnerProperty
		{
			PropertyName = "size-x",
			DataType = "Float",
			DataValue = "1"
		};
		span[2] = new SpawnerProperty
		{
			PropertyName = "NavBlockerType",
			DataType = "Int32",
			DataValue = "3"
		};
		obj.SpawnerProperties = list;
		return obj;
	}

	public static Spawner SsProcess(Vector3 position, Func<string, string> generateName)
	{
		Spawner obj = new Spawner
		{
			SpawnerName = generateName("ss-process-1"),
			ProcessType = T2RProcessTypes.SsProcess,
			ArtGroup = "script-icon",
			AutoSpawn = true,
			Position = position
		};
		int num = 2;
		List<SpawnerProperty> list = new List<SpawnerProperty>(num);
		CollectionsMarshal.SetCount(list, num);
		Span<SpawnerProperty> span = CollectionsMarshal.AsSpan(list);
		span[0] = new SpawnerProperty
		{
			PropertyName = "NavBlockerType",
			DataType = "Int32",
			DataValue = "1"
		};
		span[1] = new SpawnerProperty
		{
			PropertyName = "state-script",
			DataType = "String",
			DataValue = "ss-tool-dialogue-reviewer"
		};
		obj.SpawnerProperties = list;
		return obj;
	}

	/// <summary>A gap the player squeezes through sideways (the game's own SqueezeThrough, with the settings of the two in multiplayer Shipyard).
	/// Origin = the floor at the narrowest point, z = the way through; the gap there is about 0.6 m wide.</summary>
	public static Spawner SqueezeThrough(Vector3 position, Func<string, string> generateName)
	{
		Spawner s = new Spawner
		{
			SpawnerName = generateName("squeeze-through-1"),
			ProcessType = T2RProcessTypes.SqueezeThrough,
			ArtGroup = "script-icon",
			AutoSpawn = true,
			Position = position
		};
		s.SpawnerProperties = new List<SpawnerProperty>
		{
			new SpawnerProperty { PropertyName = "charter-proxy-artgroup", DataType = "String", DataValue = "gap-dodge-guide" },
			new SpawnerProperty { PropertyName = "high-contrast-mode-type", DataType = "StringId64", DataValue = "Background" },
			new SpawnerProperty { PropertyName = "NavBlockerType", DataType = "Int32", DataValue = "1" }
		};
		foreach (string off in new[] { "half-meter-depth", "full-meter-depth", "force-crouched", "force-stand", "force-relaxed", "force-mirrored", "start-disabled", "no-collision", "no-camera-remaps", "use-animated-camera", "allow-blocker-when-disabled", "traversal-assist-force-crouch" })
		{
			s.SpawnerProperties.Add(new SpawnerProperty { PropertyName = off, DataType = "Int32", DataValue = "0" });
		}
		return s;
	}

	public static Spawner PositionMarker(Vector3 position, Func<string, string> generateName)
	{
		Spawner obj = new Spawner
		{
			SpawnerName = generateName("pos-1"),
			ProcessType = T2RProcessTypes.None,
			ArtGroup = "",
			AutoSpawn = true,
			Position = position
		};
		int num = 1;
		List<SpawnerProperty> list = new List<SpawnerProperty>(num);
		CollectionsMarshal.SetCount(list, num);
		CollectionsMarshal.AsSpan(list)[0] = new SpawnerProperty
		{
			PropertyName = "NavBlockerType",
			DataType = "Int32",
			DataValue = "1"
		};
		obj.SpawnerProperties = list;
		return obj;
	}
}
