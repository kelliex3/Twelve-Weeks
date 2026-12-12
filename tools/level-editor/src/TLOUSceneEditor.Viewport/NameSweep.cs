using System;
using System.Collections.Generic;
using System.Reflection;
using Egodystonic.TinyFFR.Factory.Local;
using Egodystonic.TinyFFR.World;
using TLOUSceneEditor.Core;

namespace TLOUSceneEditor.Viewport;

/// <summary>TinyFFR keeps the name of every object it ever drew, also after the object is gone. Object numbers come back after 256 uses, and the second
/// object with a number then fails with "Key already exists in this map" and takes the editor down. Tools that redraw lines while the mouse moves (the ring of the
/// grass painter: 40 lines a move) get there within minutes. This drops the names of objects that are gone.</summary>
internal sealed class NameSweep
{
	private const int Every = 20000;      // names; a number comes back after 256 rounds of at least 1024 numbers

	private readonly Func<int> _count;
	private readonly Func<int> _sweep;
	private int _last;

	private NameSweep(Func<int> count, Func<int> sweep)
	{
		_count = count;
		_sweep = sweep;
	}

	/// <summary>Null when the library does not look as expected (another version): nothing is swept then.</summary>
	public static NameSweep? For(LocalTinyFfrFactory factory)
	{
		const BindingFlags F = BindingFlags.Instance | BindingFlags.NonPublic | BindingFlags.Public;
		try
		{
			object builder = factory.ObjectBuilder;
			object live = builder.GetType().GetField("_activeInstanceTransforms", F)!.GetValue(builder)!;
			object globals = builder.GetType().GetField("_globals", F)!.GetValue(builder)!;
			object names = globals.GetType().GetField("_resourceNameMap", F)!.GetValue(globals)!;
			object strings = globals.GetType().GetProperty("StringPool", F)!.GetValue(globals)!;
			Type[] n = names.GetType().GetGenericArguments(), l = live.GetType().GetGenericArguments();
			return (NameSweep)typeof(NameSweep).GetMethod(nameof(Make), BindingFlags.Static | BindingFlags.NonPublic)!.MakeGenericMethod(n[0], n[1], l[0], l[1]).Invoke(null, new[] { names, live, strings })!;
		}
		catch (Exception ex)
		{
			Log.Warn("TinyFFR name list not found, names of removed objects stay: " + ex.Message);
			return null;
		}
	}

	private delegate TR Of<T, TR>(ref T key);

	private static NameSweep Make<TIdent, TName, THandle, TPlace>(IDictionary<TIdent, TName> names, IDictionary<THandle, TPlace> live, object strings) where TIdent : struct where THandle : struct
	{
		const BindingFlags F = BindingFlags.Instance | BindingFlags.NonPublic | BindingFlags.Public;
		Of<TIdent, nint> kind = typeof(TIdent).GetProperty("TypeHandle", F)!.GetMethod!.CreateDelegate<Of<TIdent, nint>>();
		Of<THandle, TIdent> ident = typeof(THandle).GetProperty("Ident", F)!.GetMethod!.CreateDelegate<Of<THandle, TIdent>>();
		Action<TName> giveBack = strings.GetType().GetMethod("Return", F, new[] { typeof(TName) })!.CreateDelegate<Action<TName>>(strings);
		THandle none = default;
		TIdent any = ident(ref none);
		nint instances = kind(ref any);
		return new NameSweep(() => names.Count, () =>
		{
			HashSet<TIdent> keep = new HashSet<TIdent>(live.Count);
			foreach (KeyValuePair<THandle, TPlace> p in live)
			{
				THandle h = p.Key;
				keep.Add(ident(ref h));
			}
			List<KeyValuePair<TIdent, TName>> gone = new List<KeyValuePair<TIdent, TName>>();
			foreach (KeyValuePair<TIdent, TName> p in names)
			{
				TIdent k = p.Key;
				if (kind(ref k) == instances && !keep.Contains(k))
				{
					gone.Add(p);
				}
			}
			foreach (KeyValuePair<TIdent, TName> p in gone)
			{
				if (names.Remove(p.Key))
				{
					giveBack(p.Value);
				}
			}
			return gone.Count;
		});
	}

	/// <summary>Once a frame: does its work only after many new names.</summary>
	public int Tick()
	{
		if (_count() < _last + Every)
		{
			return 0;
		}
		int n = _sweep();
		_last = _count();
		return n;
	}
}
