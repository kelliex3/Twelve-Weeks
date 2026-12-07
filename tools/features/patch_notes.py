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
        ("p", "Welcome to update 204. The big changes first; the full list is on the website and in the launcher news."),
        ("sec", "HIGHLIGHTS"),
        ("h", "NEW HUD COLOURS"),
        ("p", "The HUD now uses the story game's <w>white look</w>: your team in white, enemies in light grey, enemy names stay red. "
              "The HUD panels sit on the game's own blurred backdrop. Prefer the 2013 colours? <w>OPTIONS > MULTIPLAYER > HUD STYLE > CLASSIC</w>."),
        ("img", "hud-style.png"),
        ("h", "NEW MENU MUSIC"),
        ("p", "New menu music from the story's score, and Sudden Death has its own track: the Rat King fight. "
              "Want the 2013 lobby tracks back? <w>OPTIONS > MULTIPLAYER > AUDIO > MENU MUSIC > CLASSIC</w>."),
        ("img", "menu-music.png"),
        ("h", "WEAPON LOOKS IN CUSTOMIZE"),
        ("p", "CUSTOMIZE has a <w>WEAPONS</w> page: pick a look for each gun, everyone sees it in matches. "
              "New <w>GLOVES</w> and <w>ARMOR</w> tabs, new Seraphite coats, robes, hoods and masks."),
        ("img", "customize-tabs.png"),
        ("sec", "BETTER"),
        ("b", "Lower delay on hits, swings and melee: up to about 50 ms less between you and other players."),
        ("b", "Ping on the scoreboard is your real ping to the match server."),
        ("b", "Vintage Rifle: faster bolt, bigger magazine, full damage to 20 m."),
        ("b", "Variable Rifle: fires slower, more recoil, less accurate when spammed."),
        ("b", "Corner peeking: no more shooting around a corner while fully hidden."),
        ("b", "Players no longer bump into each other."),
        ("sec", "FIXED"),
        ("b", "Bought guns: each one has its own ammo, and kills with them drop ammo."),
        ("b", "Interrogation: the two safes are no longer close together."),
        ("b", "Scoreboard: your team could be shown under THE ENEMY."),
        ("b", "ESC did not close CUSTOMIZE and CHALLENGES."),
        ("b", "Crashes: lip-sync, respawn, physics and level lists."),
    ],
}
