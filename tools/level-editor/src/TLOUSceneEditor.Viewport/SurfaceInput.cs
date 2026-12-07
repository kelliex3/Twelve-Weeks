using Egodystonic.TinyFFR;
using Egodystonic.TinyFFR.Environment.Input;

namespace TLOUSceneEditor.Viewport;

/// <summary>The engine's keyboard / mouse input with the cursor in render-surface pixels instead of scene-view DIPs (the move handle casts its own
/// rays through the renderer; at Windows display scaling above 100 % its arrows could not be grabbed). Everything else passes through.</summary>
internal sealed class SurfaceInput : ILatestKeyboardAndMouseInputRetriever
{
	private ILatestKeyboardAndMouseInputRetriever _in = null!;
	private float _kx = 1f, _ky = 1f;

	[System.ThreadStatic]
	private static SurfaceInput? _one;

	public static ILatestKeyboardAndMouseInputRetriever Wrap(ILatestKeyboardAndMouseInputRetriever input, (float X, float Y) k)
	{
		if (k.X == 1f && k.Y == 1f)
		{
			return input;
		}
		SurfaceInput s = _one ??= new SurfaceInput();
		s._in = input;
		s._kx = k.X;
		s._ky = k.Y;
		return s;
	}

	private XYPair<int> Scale(XYPair<int> p) => new XYPair<int>((int)System.MathF.Round(p.X * _kx), (int)System.MathF.Round(p.Y * _ky));

	public XYPair<int> MouseCursorPosition => Scale(_in.MouseCursorPosition);
	public XYPair<int> MouseCursorDelta => Scale(_in.MouseCursorDelta);
	public int MouseScrollWheelDelta => _in.MouseScrollWheelDelta;
	public IndirectEnumerable<ILatestKeyboardAndMouseInputRetriever, KeyboardOrMouseKeyEvent> NewKeyEvents => _in.NewKeyEvents;
	public IndirectEnumerable<ILatestKeyboardAndMouseInputRetriever, KeyboardOrMouseKey> NewKeyDownEvents => _in.NewKeyDownEvents;
	public IndirectEnumerable<ILatestKeyboardAndMouseInputRetriever, KeyboardOrMouseKey> NewKeyUpEvents => _in.NewKeyUpEvents;
	public IndirectEnumerable<ILatestKeyboardAndMouseInputRetriever, KeyboardOrMouseKey> CurrentlyPressedKeys => _in.CurrentlyPressedKeys;
	public IndirectEnumerable<ILatestKeyboardAndMouseInputRetriever, MouseClickEvent> NewMouseClicks => _in.NewMouseClicks;
	public bool KeyIsCurrentlyDown(KeyboardOrMouseKey key) => _in.KeyIsCurrentlyDown(key);
	public bool KeyWasPressedThisIteration(KeyboardOrMouseKey key) => _in.KeyWasPressedThisIteration(key);
	public bool KeyWasReleasedThisIteration(KeyboardOrMouseKey key) => _in.KeyWasReleasedThisIteration(key);
}
