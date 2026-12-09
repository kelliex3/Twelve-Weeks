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
TITLE = "UPDATE 204"

CONTENT = {
    "en": [
        ("h", "FIRST, AN APOLOGY"),
        ("img", "barrel-block.png"),
        ("p", "Time to come clean: since Twelve Weeks came out, a bug kept the barrel block from ever working (it did in pre-release), so shooting around corners without showing yourself was a real tactic. I honestly feel stupid for not noticing it sooner. It's fixed now, so expect denied shots (an X on your reticle) when you fire without showing your body. Sorry about that!"),
        ("p", "Welcome to update 204. The big ones are here; every change is in the launcher news and on the website."),
        ("sec", "FAIRER FIGHTS"),
        ("b", "Bows and crossbows also need your body out to fire (they allowed even more corner peeking)."),
        ("b", "Teammates don't block each other with collision. Enemies are still solid."),
        ("b", "Players lying still in prone don't show in listen mode: a better answer to grass campers."),
        ("b", "Downed protection is 0.35 s (was 1 s): Burst Rifle headshots still can't insta-kill, but you waste fewer bullets finishing someone off."),
        ("b", "Hunting Rifle and Military Sniper: no over-the-shoulder aim during the bolt or reload."),
        ("sec", "GUN BALANCE"),
        ("b", "Vintage Rifle: faster bolt, bigger magazine, full damage to 20 m."),
        ("b", "Variable Rifle: slower fire, more kick, spreads when spammed. Less kick through the scope."),
        ("b", "Variable Rifle scope: 2x zooms inside the lens, SPACE switches 1x / 2x without leaving the scope."),
        ("b", "Controller aim assist now helps on enemies instead of teammates, and pulls less."),
        ("b", "Semi-Auto Rifle: fires slower and spreads when spammed. Paced shots unchanged."),
        ("b", "Frontier Rifle: back to 2013 accuracy. Hip lever fixed."),
        ("b", "Combat Rifle: less kick, a bit more accurate."),
        ("b", "Hunting Rifle: 75 body damage, so a body shot + one Revolver shot downs. The Hunting Rifle + Revolver combo works again, like in 2013. Upgrades speed up the bolt and reload."),
        ("b", "Hunting Pistol: 3 rounds per buy, slower reload."),
        ("b", "Tactical Shotgun: new look akin to the OG Tac SG, grazes do less damage, suppressed shots heard to 50 m."),
        ("b", "Bought guns: own ammo each (some shared ammo with primaries, which could be abused), no free rounds on respawn, kills drop their ammo."),
        ("sec", "HIGHLIGHTS"),
        ("h", "NEW SKILL: ADRENALINE"),
        ("p", "Made for melee builds: running at someone with a melee weapon is finally a real option. With fists or a melee weapon in hand, sprint straight at a standing enemy and you take less damage on the way in. Level I (3 LP): 10 % less within 5 m. Level II (5 LP): 15 % less within 8 m, and another 15 % of each hit lands as a bleed you can heal."),
        ("img", "adrenaline.png"),
        ("h", "HIT MARKERS"),
        ("img", "down-tick.png"),
        ("p", "The marker now tells you what your hit did: white = a hit, light red = you downed them, red = a kill. Headshots get the round marker. Every hit has a subtle sound, headshots an extra layer, kills a soft thud. Let me know how it feels!"),
        ("h", "MATCH REPLAYS"),
        ("p", "Every match you play on a server is saved on your PC. CLAN > RAIDS > WATCH REPLAY."),
        ("img", "replay.png"),
        ("h", "NEW HUD LOOK"),
        ("p", "MODERN (white, like the story game) is the default. Want the 2013 colours? OPTIONS > MULTIPLAYER > HUD STYLE > CLASSIC."),
        ("img", "hud-style.png"),
        ("h", "FRIENDS AND PARTIES"),
        ("p", "Rebuilt Friends page with match banners and recent players. PARTY SETTINGS, members can invite, and JOIN ONGOING MATCH when you join your leader after their match formed."),
        ("sec", "NEW"),
        ("b", "STORE on the death screen, and upgrade arrows next to your gun."),
        ("b", "RECONNECT keeps your spot and your stuff for 90 s. FIX STUCK PLAYER when you can't move."),
        ("b", "AGILITY's crouch and walk bonus finally works."),
        ("b", "Melee: finishers play out, finished players fall as reactive ragdolls, dodge out of combos, smoother camera."),
        ("b", "Houses: the fence vaults from both sides. Houses was the quickest first test of our new level editor: more map changes are coming soon."),
        ("b", "Convention Center is out of the map rotation for now. Hillside stays, so a vote can't offer both mid maps."),
        ("b", "Real ping on the scoreboard and up to ~50 ms less delay."),
        ("b", "Voice volume sliders, a speaker icon while you talk, the game's own key pictures in prompts, and SHOULDER SWAP as its own key in MP settings (works outside aim too)."),
        ("b", "Every language the game has: our menus, server messages and the clan journal follow your game's text language (the new ones are machine translated)."),
        ("b", "The Epic Games version and PCs without AVX2 are supported now. Reading this on one? Then it works."),
        ("sec", "NEW LOOKS"),
        ("h", "WEAPON LOOKS"),
        ("p", "CUSTOMIZE has a WEAPONS bench: 17 story looks for 10 guns, everyone in the match sees yours. Each look has a challenge."),
        ("img", "weapons.png"),
        ("h", "ARMOUR, GLOVES AND A NEW SERAPHITE WARDROBE"),
        ("p", "New ARMOR and GLOVES tabs. Seraphites get new robes, belted coats and ponchos inspired by the show and the concept art, with their own cloth physics; the WLF get new story jackets, hats and the BERET. The story gas masks and the bong mask are back for OGs."),
        ("img", "armor.png"),
        ("img", "characters.png"),
        ("img", "customize-tabs.png"),
        ("h", "NEW MENU MUSIC"),
        ("p", "From the story's score: the end credits, the theater arrival, the Seattle safe house and Tommy at the farm. Sudden Death plays the Rat King fight. OPTIONS > MULTIPLAYER > AUDIO > MENU MUSIC > CLASSIC for the old tracks."),
        ("img", "menu-music.png"),
        ("sec", "FIXED"),
        ("b", "Hugging a wall or a corner with your shoulder swapped no longer bends your arms out of shape."),
        ("b", "Your team could show under THE ENEMY on the scoreboard."),
        ("b", "ESC did not close CUSTOMIZE."),
        ("b", "Gunslinger, Second Chance and the clan spare magazine gave no ammo."),
        ("b", "Prone players slid under the edge walls on Capitol Hill Shops, Downtown and Outpost."),
        ("b", "Overtime never ended when the other team left before the buzzer."),
        ("b", "Late stats showed as 0 on the post-match scoreboard."),
        ("b", "Crashes: lip sync, respawn, physics, animation (vaults, spawns), map loading and many more."),
        ("sec", "THANK YOU"),
        ("p", "Thanks to Sylvanas, Qntm, KyeXVIII, Des, Freaky Kojima, Bubber, Popi, Natalie, Blue, dak12, Kawso, Shreff and Swizsy for helping out test the update before release and find any last-minute bugs I missed myself."),
        ("p", "As always, please report any bugs you encounter using the <w>REPORT A BUG</w> feature in the launcher. I get everything I need to fix any jank or crashes or other issues you encounter for next patch."),
        ("p", "Please enjoy! And if you'd be willing to, <w>support my Ko-Fi</w> to help with personal funding to avoid upkeep and development costs to go out of my own (or qntm's) pocket."),
        ("h", "LOVE YA GUYS!"),
        ("p", "<w>Kellie <3</w>"),
    ],
}
