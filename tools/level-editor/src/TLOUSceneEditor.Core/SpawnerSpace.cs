using System;
using System.Numerics;

namespace TLOUSceneEditor.Core;

/// <summary>
/// A spawner with a parent stores its position and rotation INSIDE the parent (the game places it at the parent's position + rotation,
/// without the parent's scale; sdk/gameview/export_map.py frame does the same).  Window papers, posters and drawer pickups are stored
/// that way; drawn raw they stood near the world origin.
/// </summary>
public static class SpawnerSpace
{
	private const int MaxDepth = 8;

	/// <summary>World position and rotation of a spawner.</summary>
	public static (Vector3 Position, Quaternion Rotation) World(Spawner s)
	{
		Vector3 p = s.Position;
		Quaternion q = s.EffectiveRotationQuaternion;
		Spawner? par = s.Parent;
		for (int i = 0; i < MaxDepth && par != null && !ReferenceEquals(par, s); i++)
		{
			Quaternion pq = par.EffectiveRotationQuaternion;
			p = Vector3.Transform(p, pq) + par.Position;
			q = Quaternion.Normalize(pq * q);
			par = par.Parent;
		}
		return (p, q);
	}

	public static Vector3 WorldPosition(Spawner s) => World(s).Position;

	/// <summary>Puts a spawner at a world position / rotation (stored in its parent's space when it has one).  rotation null = keep the rotation.</summary>
	public static void SetWorld(Spawner s, Vector3 position, Quaternion? rotation)
	{
		if (s.Parent == null)
		{
			s.Position = position;
			if (rotation is Quaternion r0 && MathF.Abs(Quaternion.Dot(r0, s.EffectiveRotationQuaternion)) < 0.9999999f)
			{
				s.RotationEuler = EulerMath.QuaternionToEulerDegrees(r0);
			}
			return;
		}
		(Vector3 pp, Quaternion pq) = World(s.Parent);
		Quaternion inv = Quaternion.Inverse(pq);
		s.Position = Vector3.Transform(position - pp, inv);
		if (rotation is Quaternion r)
		{
			Quaternion lq = Quaternion.Normalize(inv * r);
			if (MathF.Abs(Quaternion.Dot(lq, s.EffectiveRotationQuaternion)) < 0.9999999f)
			{
				s.RotationEuler = EulerMath.QuaternionToEulerDegrees(lq);
			}
		}
	}

	/// <summary>Gives a spawner a new parent (or none) and keeps where it stands in the world.</summary>
	public static void SetParentKeepWorld(Spawner s, Spawner? parent)
	{
		if (ReferenceEquals(s.Parent, parent))
		{
			return;
		}
		(Vector3 p, Quaternion q) = World(s);
		s.Parent = parent;
		SetWorld(s, p, q);
	}
}
