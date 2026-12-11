"""In-game patch notes (to1/patch-notes, tools/features/notice_widgets2.py build_patch_page, tools/ext/patchnote.c).

Shown once per player on the first game start of a new update (after the UNFINISHED notice and the RULES box), closed at any time.
Each update: set VERSION (= patchnote.c PN_VER, tests/test_launch_notice.py checks it), write CONTENT, put the pictures in
re/patch-notes/<VERSION>/ (PNG, any size: shown at most the box width; they ship as streaming/t2r/pn/<VERSION>-<file>).

Blocks, top to bottom:
  ("p", text)      paragraph (body colour; <w>..</w> = white emphasis)
  ("sec", text)    section header: small grey capitals + a hairline to the right (the options page headers)
  ("h", text)      headline of one change, white
  ("img", file)    a picture from re/patch-notes/<VERSION>/
  ("b", text)      bullet line
CONTENT is keyed by language code (loc-all-languages: N languages, English fallback); the page is built from "en" for now."""

VERSION = 204
TITLE = "UPDATE 204.4.2"

CONTENT = {
    "en": [
        ("h", "UPDATE 204.4.2"),
        ("b", "<w>Corner shooting (redone):</w> back to the original barrel rule: when your barrel is inside a wall or corner, the trigger just clicks. New: when you aim past a corner with only a sliver of you showing, enemies see you moved slightly out of cover on their screen, so they can see you and shoot back. Your own screen doesn't change, and it only happens while you aim."),
        ("b", "<w>Semi-Auto Rifle:</w> the ring reticle no longer disappears while you move."),
        ("b", "<w>Crash fix:</w> the game has twice the memory for physics, which fixes the \"Havok out of memory\" crash."),
        ("h", "UPDATE 204.4"),
        ("sec", "TEAM VOICE: YOUR CHARACTER TALKS LIKE A TLOU2 SQUAD"),
        ("b", "<w>Location callouts:</w> when you mark an enemy, your character says where they are wherever the map has a line for it: \"Upstairs!\", \"Downstairs!\", \"Behind the counter!\", \"In there!\", \"Under there!\" and more. Everywhere else you hear the usual callouts. Seraphites still whistle periodically."),
        ("b", "<w>Tall grass:</w> an enemy hiding in tall grass gets a grass callout."),
        ("b", "<w>Lost them:</w> when your team loses sight of an enemy, the nearest teammate calls out where they were last seen. Only one teammate calls at a time, so a 4v4 doesn't turn into a shouting match."),
        ("b", "<w>Stealth voice:</w> while you're undetected (out of the fight, standing, crouched or prone: no loud shot or throw from you, no hit on you, no enemy shooting past you or calling you out for 12 s), marks are quiet (\"Movement.\", \"Saw something.\") and throws are not called out loud, so you don't give yourself away."),
        ("b", "<w>Death calls:</w> every player on a team gets their own character name. When a teammate dies or bleeds out, your team calls out their name (unless the reacting teammate hasn't been detected, then their callout isn't audible by the enemy to avoid giving away your position)."),
        ("b", "<w>Team chatter:</w> short call-and-answer lines between teammates when not in \"attack\" mode. Seraphites use their proper whistles for this."),
        ("b", "<w>Seraphites:</w> whistles have been made more prominent to immerse yourself playing against or as Seraphites, but spoken lines still happen."),
        ("sec", "REVIVE AND TEAMWORK"),
        ("b", "<w>Revive:</w> the reviver and the revived player both end in the reviver's stance. A crouched revive stays crouched, with no stand-up first."),
        ("b", "<w>THANK YOU:</w> after a teammate revives you, heals you, gives you something or saves you, a prompt next to your character lets you thank them with the interact button. They hear your voice line."),
        ("sec", "BALANCE"),
        ("b", "<w>Semi-Auto Rifle (rework):</w> three body shots to down again (body 34, head 68). It is much harder to land them now: far bigger spread while you move or turn, and almost twice the kick. Stand still to hit."),
        ("b", "<w>Pump Shotgun:</w> a plain execution of a downed enemy drops no ammo. A Special Execution with the Pump Shotgun drops a shell."),
        ("b", "<w>Semi-Auto Rifle (correction):</w> the 204.3 notes said 30 % more kick. That part never took effect; the new kick above is real."),
        ("sec", "CONTROLLER"),
        ("b", "<w>Variable Rifle:</w> on controller, press jump (A / X) while scoped in to change the zoom. A hint shows while you're scoped in now, too."),
        ("sec", "OTHER CHANGES"),
        ("b", "<w>Kill feed:</w> a shiv kill now shows a new icon."),
        ("b", "<w>CUSTOMIZE progress:</w> some customization items that came with 204 were already unlocked for some players. That was not intended. Everything you've done since 204 came out has counted toward them, so any item you would have unlocked by now is yours. Other items need to be unlocked again."),
        ("b", "<w>CUSTOMIZE:</w> items unlocked by rank now unlock on both factions. Before, they could stay locked on the faction you weren't playing, even when you had the rank."),
        ("b", "<w>Gun looks:</w> the custom models of suppressible guns show the suppressor."),
        ("b", "<w>OG items:</w> tied to your account, so a reinstall or a new PC keeps them."),
        ("b", "<w>Ultrawide screens:</w> HUD pieces sit on the screen edges and menu art fills the whole width."),
        ("b", "<w>Counter Fighter:</w> clearer skill text in every language."),
        ("b", "<w>FACE 18</w> is out for now: it dropped the frame rate of everyone looking at it. If you wore it, you wear FACE 14 until it's back."),
        ("b", "<w>Freeze after finishers:</w> fixed the game freezing a few seconds after a finisher hit. This was the most reported crash."),
        ("b", "<w>Performance:</w> smoother frame rate in matches, and the ESC menu no longer stutters."),
        ("b", "<w>CUSTOMIZE crash:</w> fewer \"Allocation failed\" crashes when the game runs low on graphics memory."),
        ("b", "<w>Loading screens:</w> the tip pictures match their tips again."),
        ("b", "Several other crash fixes."),
        ("p", "As always, please report any bugs you encounter using the <w>REPORT A BUG</w> feature in the launcher. I get everything I need to fix any jank or crashes or other issues you encounter for next patch."),
        ("p", "Please enjoy! And if you'd be willing to, <w>support my Ko-Fi</w> to help with personal funding to avoid upkeep and development costs to go out of my own (or qntm's) pocket."),
        ("h", "LOVE YA GUYS!"),
        ("p", "<w>Kellie <3</w>"),
    ],
}
