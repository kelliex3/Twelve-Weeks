#pragma once

// The weapon reparent / attach half of the TAB hand-off (ext BpReparentHook /
// BpAttachHook / InstallBpEngineHooks weapon sites). Split from
// backpack-prop.cpp: it owns the two engine-body hooks and the attach-point
// maths, not the controller or the worn bag.
namespace engine::backpack_prop::attach {

    void Install();     // idempotent, safe every frame
    bool WpnBody();     // t2r-bp-weapons-body.txt: the weapons stay on the body
    int  WpnHooks();    // 1 = both weapon hooks live
    void Reset();

} // namespace engine::backpack_prop::attach
