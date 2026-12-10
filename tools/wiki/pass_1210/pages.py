"""Wiki pass for build 204: the extended melee guide, new pages, screenshot slots and page additions.

Pages are written from the 204 patch notes, the live 204 code and the existing wiki text. Unknown values stay {TODO}.
Screenshot slots use the reader's markup [shot: id | caption | side]: the picture is site/assets/wiki/shots/<id>.jpg.
apply.py merges all of this into a copy of the live wiki.json through the real wiki.rs (wikitest harness)."""

SC = "assets/wiki/scenes/"
SK = "assets/wiki/skills/"


def page(slug, title, category, cats, lead, sections, infobox=None, preset="article", hidden=False):
    return {"slug": slug, "title": title, "category": category, "preset": preset, "lead": lead,
            "infobox": infobox, "sections": [{"h": h, "text": t.strip("\n")} for h, t in sections],
            "cats": cats, "hidden": hidden, "home": False}


def band(name, rows):
    return {"name": name, "rows": [{"k": k, "v": v} for k, v in rows]}


# ---------------------------------------------------------------------------------------------------------------
MELEE_GUIDE = page(
    "melee-guide", "Melee guide", "Guides", ["Guides", "Combat", "Melee"],
    "This is a step-by-step guide to winning fights up close in Twelve Weeks. It walks through a fight in the order it happens: "
    "closing in, reading the swing, dodging, countering, pins, finishers and shivs. The rules and exact numbers are on the "
    "[[brawl|BRAWL]] page; this page is about using them.",
    [
        ("Overview", """
Melee in Twelve Weeks is a **duel**. Two players lock in, the camera moves close, and every swing has a wind-up that both of you can see. Timing wins fights, not button speed: a fighter who dodges once at the right moment beats a fighter who presses three times.

[shot: melee-guide-duel | Two players locked in a duel: the camera moves in to the story game's melee framing. | center]

A fight goes in this order:
1. **Close in** and start the duel.
2. **Read** the enemy's wind-up.
3. **Dodge**, **parry** or **swing first**.
4. **Counter** after a clean dodge.
5. **Chain** your blows, or **pin** them against a wall.
6. **Finish**: the blow that downs them plays a finisher; a downed enemy can be **executed**.

Everyone has **100 health**. Fists down in 6 hits, a hatchet in 4, the [[machete]] in 3. A blade down is a kill; a fist or blunt down can still be revived.
"""),
        ("Controls", """
| Action | Keyboard | Pad |
| Melee (swing, counter, parry) | **F** | {TODO} |
| Dodge | **Alt** | {TODO} |
| Execute, shiv, escape a pin | **E** | triangle / Y |
| Shoulder swap | set it under MP settings | {TODO} |

Keys can be changed in the Controls page. The prompts on screen use the game's own key pictures, and the pad's buttons when you play on a controller.
"""),
        ("Step 1: Close in", """
Swing at a standing enemy within **2.4 m** and roughly in front of you, and you both lock into the duel. A **sprinting** attack brakes into the fight, and openers can start from 3 to 5 m away.

- When you press melee, a **standing enemy within 3 m** wins the lock-on over a downed body. You do not waste your swing on someone who is already down.
- Coming in at a sprint with fists or a melee weapon? [[adrenaline|ADRENALINE]] takes 10 % (15 % at level II) off the damage you take on the way in.
- A third player who hits, grabs or shoots either of you **breaks the duel** for both. Do not start a duel next to an enemy with a gun out.

[shot: melee-guide-engage | A sprinting opener braking into the duel. | right]
"""),
        ("Step 2: Read the wind-up", """
Every light swing takes **280 ms** from the press to the contact. That is the window you play with: you see the arm go back, and you have a little more than a quarter of a second to answer.

[shot: melee-guide-windup | The enemy's wind-up: the arm going back is your cue. | center]

- Watch the weapon, not the body. A two-handed weapon has a bigger, easier wind-up to read.
- When watching other players fight, their wind-ups show too, so you can read a fight before you join it.
- The answer depends on where you are in the wind-up: **dodge** early in it, **parry** near the end, or **swing first** to clash.
"""),
        ("Step 3: Dodge", """
Press **dodge once** while the enemy swing is coming. Your movement keys or stick pick the direction: left, right, forward or back (no input = back). If a wall is in the way, the game picks the clear side.

[shot: melee-guide-dodge-prompt | The dodge prompt as an enemy swing comes in. | center]
[shot: melee-guide-dodge | A clean side dodge: the blow whiffs past. | center]

| Rule | Value |
| Press at least | 40 ms before the blow shows on your screen |
| Time to react | about 240 ms with a light swing |
| Untouchable after the press | 260 ms |
| Charges | 2 in a row |
| Refill | 1.5 s after your last dodge and the last hit you took |
| Getting hit | drops you to 1 charge |

### Bad dodges
- **Too early** (no swing about to land): a slow, heavy dodge with **no** safety time, 550 ms without melee or guns, and the full cooldown.
- **Mashing**: a press with nothing coming locks the dodge for 350 ms, and every new press renews it. One early press alone is never punished.
- **Too late**: nothing happens. No dodge and no cooldown, so the blow lands.

[[boxers-footwork|Boxer's Footwork]] brings the dodge back sooner, and at level III one dodge per life that dodged nothing costs no cooldown.
"""),
        ("Step 4: Counter", """
A clean dodge makes the attacker **whiff**: they cannot swing again for 800 ms. Press **melee within 600 ms** of the dodge for the **counter**, the story game's connected counter for your weapon.

[shot: melee-guide-counter-prompt | The counter prompt right after a clean dodge. | center]
[shot: melee-guide-counter | The counter: it always lands and cannot be escaped. | center]

- A counter does **40 damage**, always lands and cannot be escaped.
- A counter that would kill **downs** instead.
- [[counter-fighter|Counter Fighter]] widens the window from 600 to 850 ms; level II also counters after a late dodge.

Dodge plus counter is the core of every fight. If you remember one thing from this page: **one dodge, then counter at once.**
"""),
        ("Step 5: Clash and parry", """
You do not have to dodge. Two other answers to a swing:

### Clash
Swing yourself. When both fighters swing within **276 ms** of each other the blows meet: nobody takes damage and nobody gains anything. The same pair cannot clash again for 2 s. A clash buys time; it does not win the fight.

[shot: melee-guide-clash | Two swings meeting in a clash. | center]

### Parry
Press **melee** late in the attacker's swing, about 133 to 300 ms before contact, in reach and facing them. You take no damage and **you** get the initiative: their next swing is held back 300 ms longer. Parry works with bare fists. After a parry you wait 4 s before you can parry again.

[shot: melee-guide-parry | A parry shoving the blow aside. | center]

[[steady-stance|Steady Stance]] takes away the 300 ms penalty when **your** blow is parried.
"""),
        ("Step 6: Chain your blows", """
A landed blow **staggers** the victim: no aiming, shooting, reloading or throwing for about 550 ms (fists) or 700 ms (weapons), up to 1.4 s in a chain. Use it.

- The next press is taken from 330 ms after a hit lands. An earlier press waits in a one-slot queue, so you never lose a press to bad timing.
- Chains run up to four blows, plus extra strikes as blows five and six. After the fourth blow there is a one-second gap.
- After a stagger the victim is safe from a new one for 900 ms, so nobody gets stun-locked.
- On the receiving end: you can still dodge the next blow of a combo. Do not give up after the first hit.

[shot: melee-guide-combo | A combo in progress: the victim staggers after each blow. | center]
"""),
        ("Step 7: Pins", """
Hit someone who has a wall or low cover behind them and you push them into it: a **pin**. A pin is up to five blows, and before each one the victim gets an **ESCAPE** prompt.

[shot: melee-guide-pin | An enemy pinned against a wall. | center]

### Pinning someone
- Fight with your back to the open and theirs to the wall.
- If your weapon breaks mid-pin, the pin goes on with bare hands.
- The blow that downs them ends in a **wall finisher**.

### Escaping a pin
- Press **E** (triangle / Y) when the **ESCAPE** prompt shows. The window is short, about 290 ms.
- **Do not mash.** A press before the prompt burns that chance.
- An escape throws the attacker off and lands a sure **20 damage** counter, and the same attacker cannot pin you again for 8 s.
- A missed prompt is a normal hit.

[shot: melee-guide-escape-prompt | The ESCAPE prompt during a pin. | center]
[shot: melee-guide-escape | Escaping: the attacker is thrown off. | center]

[[iron-grip|Iron Grip]] gives you 50 % more time to escape; level II escapes the first pin of each life for you.
"""),
        ("Step 8: Pull-outs", """
A **prone** player, also one under a vehicle, can be grabbed by the ankles from behind within 2.5 m: press **melee**. The victim gets a **400 ms** ESCAPE window to counter; otherwise they are downed.

[shot: melee-guide-pull-out | Pulling a prone enemy out by the ankles. | center]

Lying prone in grass is not safe from melee. If you are prone and hear footsteps behind you, get ready for the prompt.
"""),
        ("Step 9: Finishers and takedowns", """
The blow that downs a player plays a **finisher** that fits the place: against a wall, at a ledge, over low cover, or in the open. A finisher plays out to the end, and a player who is shivved or finished falls as a reactive ragdoll.

[shot: melee-guide-wall-takedown | A wall takedown. | center]
[shot: melee-guide-ledge-takedown | A takedown at a ledge. | center]

- A **blade** down is a kill. A **fist or blunt** down leaves the victim downed: they can be revived or executed.
- A crafted **melee upgrade** takes one hit off its weapon class (never below 2).
- [[heavy-hands|Heavy Hands]] II makes blunt finishers kill; [[steady-stance|Steady Stance]] II stops takedowns wearing your weapon.
"""),
        ("Step 10: Executions", """
Walk up to a **downed** enemy and press **E**. The move depends on what you hold, with several variants for each weapon. Executions need no ammo and pay a **Special Execution** award.

[shot: melee-guide-execution | An execution on a downed enemy. | center]

- While a standing enemy is in melee reach, **E** belongs to the fight, not to the execution. Deal with the standing one first.
- [[lethal-efficiency|Lethal Efficiency]] swaps in a fast (I) or fastest (II) neck-snap. A fast execution matters when the downed player's team is coming to revive.
- Hitting a downed player does normal damage but is not an execution.
"""),
        ("Step 11: Shivs", """
A shiv kills a **standing** enemy outright, no down. You need a crafted [[shiv]] and either:

- an enemy **stunned** by a [[smoke-bomb|smoke bomb]], from any side within 2 m, or
- a position **behind** them, within 2.5 m.

[shot: melee-guide-shiv-behind | A shiv from behind. | center]
[shot: melee-guide-smoke-shiv | Smoke, then shiv from the front. | center]

- No shiv on an enemy who hit you in the last 3 s, unless they are stunned.
- You need a clear path and line of sight. Not while you are downed, prone or in another move.
- The shiv is used up only when the kill completes; a cancelled press costs nothing.
- A shiv kill pays 75 parts, and [[executioner|Executioner]] doubles it.
"""),
        ("Choosing a weapon", """
[icons: assets/wiki/ui/fist-hd.png = Fists, assets/wiki/loot/crowbar.png = Crowbar, assets/wiki/loot/pipe.png = Lead pipe, assets/wiki/loot/hatchet.png = Hatchet, assets/wiki/weapons/machete-hd.png = Machete]

| Weapon | Hits to down | Lasts | Best for |
| Fists | 6 | never breaks | parries, disarms, a fight you did not plan |
| One-hand blunt {small: crowbar, pipe wrench, hammer, club} | 5 | 10 hits | long fights, several opponents |
| Two-hand blunt {small: two-by-four, bat, lead pipe} | 4 | 5 hits | hard hits, wall pins |
| One-hand blade {small: hatchet, tomahawk} | 4 | 4 hits | one sure kill |
| [[machete]] | 3 | never breaks | everything, if you can pay for it |

[shot: melee-guide-durability | A melee weapon's durability dashes on the HUD. | right]

- Melee weapons come from [[supply-box|supply boxes]]. Each connecting blow costs one durability point, shown as dashes on the HUD. Parry, clash and counter blows never wear a weapon.
- A hatchet lasts exactly **one kill**: the killing blow breaks it. Pick your target before you swing it.
- Unarmed and up against a weapon? Down them with fists and you can **disarm** them and take it. The machete cannot be taken.
- The machete is bought in the match store, never breaks, and comes back on every respawn once bought.
"""),
        ("Melee builds", """
Skills cost loadout points (LP) from the same 13 LP budget as your guns, and a loadout has four skill rows. The 9mm costs 0 LP, so a melee player often takes it to keep points for skills. Three starting points:

| Build | Skills | LP | Plays like |
| **Duelist** | [[counter-fighter|Counter Fighter]] II, [[boxers-footwork|Boxer's Footwork]] II | 3 + 4 = 7 | dodge, counter, repeat; wins the one-on-one |
| **Bruiser** | [[brawler|Brawler]] I, [[adrenaline|ADRENALINE]] I, [[iron-grip|Iron Grip]] I | 2 + 3 + 2 = 7 | runs in, heals on every hit, hard to pin |
| **Blade** | [[blade-discipline|Blade Discipline]] II, [[lethal-efficiency|Lethal Efficiency]] I, [[executioner|Executioner]] I | 3 + 2 + 1 = 6 | spawns with a hatchet, ends fights for good |

The fourth row is yours: [[covert-training|Covert Training]] for a spawn shiv, [[fortitude|Fortitude]] for longer bleed-outs, or a gun skill. All melee skills: [[brawl|BRAWL]], section Melee skills.
"""),
        ("Fighting as a team", """
- **Never walk into a 2v1.** Any hit or shot from a third player breaks the duel, and the enemy's friend will not wait for you to finish.
- **Break your teammate's duel** the same way when they are losing it: one shot is enough.
- **Down, then cover.** A blunt down can be revived in 5 s. Execute fast, or stand over the body.
- **Blades for the last enemy.** A blade down cannot be revived, so it is the cleanest way to close a round.
- **Smoke opens doors.** A smoke bomb stuns everyone within 4.25 m; a stunned enemy can be shivved from the front. Your own smoke stuns you too, unless you have [[bomb-expert|Bomb Expert]] III.
"""),
        ("Common mistakes", """
- **Mashing dodge.** You get the slow dodge with no protection, then nothing at all.
- **Waiting after a dodge.** The counter window is 600 ms; after that the chance is gone.
- **Fighting with your back to a wall.** That is how pins start.
- **Mashing E in a pin.** A press before the prompt burns that escape.
- **Swinging at the downed one.** Downed enemies are not going anywhere; the standing one is the threat.
- **Wasting a hatchet.** Four hits, one kill. Do not spend it on a fight you cannot finish.
- **Charging a gun.** Melee wins inside 2.4 m. From further away a shotgun wins.
"""),
        ("Quick reference", """
| You do | Against | Result |
| Dodge in the window | a swing | they whiff, 800 ms locked; you can counter for 40 |
| Swing | a swing within 276 ms | clash, no damage |
| Parry | a swing near contact | no damage, you get the initiative |
| Dodge too early | nothing coming | slow dodge, no safety, 550 ms locked |
| Counter | anything | always lands |
| ESCAPE at the prompt | a pin | free, plus a 20 damage counter |
| Shoot or hit | someone else's duel | breaks the duel |

Every rule and number: [[brawl|BRAWL]].
"""),
    ],
    infobox={"title": "Melee guide", "image": SC + "204-melee.jpg", "caption": "Read the swing, dodge once, counter.", "gold": True,
             "bands": [band("In short", [("Dodge", "once, as the swing winds up"), ("Counter", "melee within 600 ms"),
                                         ("Escape a pin", "E when the prompt shows"), ("Execute", "E on a downed enemy"),
                                         ("Shiv", "from behind, or a stunned enemy")]),
                       band("See also", [("Rules", "[[brawl|BRAWL]]"), ("Skills", "[[survival-skills]]"),
                                         ("Tips", "[[tips-and-tricks]]")])]})

# ---------------------------------------------------------------------------------------------------------------
ADRENALINE = page(
    "adrenaline", "ADRENALINE", "Skills", ["Skills", "Survival skills", "Melee"],
    "**ADRENALINE** is a survival skill with 2 levels, made for melee. Sprinting at an enemy with fists or a melee weapon in hand, you take less damage.",
    [
        ("Levels", """
| Level | LP | Effect |
| I | 3 | With fists or a melee weapon in hand, sprinting towards an enemy within 5 m: 10 % less damage while you sprint. |
| II | 5 | With fists or a melee weapon in hand, sprinting towards an enemy within 8 m: 15 % less damage, and another 15 % of each hit comes as a bleed that any heal stops. |
"""),
        ("How it works", """
- It works only while you **sprint straight at a standing enemy** with fists or a melee weapon in hand.
- Level I takes 10 % off within 5 m. Level II takes 15 % off within 8 m, and a further 15 % of each hit comes as a **bleed** instead of at once. Any heal stops the bleed.
- It protects the run in. Once the duel starts, dodging and countering do the rest: see the [[melee-guide]].
"""),
        ("Pairs well with", """
- [[brawler|Brawler]]: 10 health back on every melee hit.
- [[iron-grip|Iron Grip]]: harder to pin once you are in.
- [[marathon-runner|Marathon Runner]]: a longer sprint to close the gap.
"""),
        ("Origin", "A Twelve Weeks skill made for [[brawl|BRAWL]] melee; it was not in the 2013 game."),
    ],
    infobox={"title": "ADRENALINE", "image": SK + "adrenaline.png", "caption": "", "gold": False,
             "bands": [band("Skill", [("Levels", "2"), ("LP per level", "3 / 5"), ("Origin", "Twelve Weeks")])]},
    preset="skill")

# ---------------------------------------------------------------------------------------------------------------
CORNER = page(
    "corner-check", "Corner check", "Combat", ["Combat", "Weapons"],
    "The **corner check** stops shots fired from fully behind cover. Part of you has to be out in the open to shoot; when the "
    "shot cannot go out, your reticle shows an **X** and the gun clicks.",
    [
        ("How it works", """
[img: assets/wiki/scenes/204-barrel-block.jpg | Behind cover: the X on the reticle, and the shot does not go out. | right]
- **Part of your body must be out to fire.** If the lines from your gun and your head to where you aim are both blocked, the shot does not go out.
- **A blocked shot shows an X on your reticle and the gun clicks**, so you know why. The crosshair can also move or grey out.
- **No X, no block.** A shot is held back only while the X (or the moved or greyed crosshair) is on your screen.
- **Only real corners.** Cover has to be within **1 m** of your gun to stop a shot. A door frame a couple of metres in front of you does not block you; hugging a wall and shooting around it does.
- **Bows and crossbows too**, checked the moment you let go.
"""),
        ("Tips", """
- Lean out far enough that your gun clears the corner. Watch for the X before you commit to the shot.
- Shooting from a window or a doorway works when you stand back from the frame rather than pressing against it.
- **Shoulder swap** (its own key in MP settings) lets you peek from the other side of a corner.
"""),
    ],
    infobox={"title": "Corner check", "image": SC + "204-barrel-block.jpg", "caption": "The X means the shot is blocked.", "gold": False,
             "bands": [band("", [("Blocked when", "gun and head both behind cover"), ("Cover counts within", "1 m of your gun"),
                                 ("Shows", "X on the reticle, gun clicks"), ("Applies to", "every gun, bow and crossbow")])]})

# ---------------------------------------------------------------------------------------------------------------
HUD = page(
    "hud-and-hit-markers", "HUD and hit markers", "Combat", ["Combat", "Start"],
    "What the in-match HUD shows: the two HUD styles, hit markers that tell you what your hit did, upgrade arrows and the voice speaker.",
    [
        ("HUD style", """
[img: assets/wiki/scenes/204-hud-style.jpg | MODERN (left) and CLASSIC (right). | center]
- **MODERN** is the default: the story game's white HUD on the game's own blurred backdrop.
- **CLASSIC** brings back the 2013 colours.

Switch in **OPTIONS > MULTIPLAYER > INTERFACE > HUD STYLE**.
"""),
        ("Hit markers", """
[img: assets/wiki/scenes/204-down-tick.jpg | The light red marker: that hit downed the enemy. | right]
The marker tells you what your hit did, like in the story game:

| Marker | Meaning |
| White | a hit |
| Light red | you downed them |
| Red | a kill |
| Round marker | a headshot |

A light red marker means the enemy is down but can still be revived: finish them or keep the area covered.
"""),
        ("Upgrade arrows", """
[img: assets/wiki/scenes/204-upgrade-arrows.jpg | Upgrade arrows next to the gun. | right]
Arrows next to your gun on the HUD show its upgrade level. Upgrades are bought in the match store: [[store-and-armor]].
"""),
        ("Voice", """
A speaker icon shows every time you talk, so you can tell your microphone is sending. See [[chat-and-voice]].
"""),
        ("Death screen", """
[img: assets/wiki/scenes/204-store.jpg | The store on the death screen. | center]
While you wait to respawn, press the backpack button to open the **store**, like in 2013. Buy ammo, upgrades, your purchasable or armor before you are back in. See [[store-and-armor]].
"""),
    ],
    infobox={"title": "HUD", "image": SC + "204-hit-marker.jpg", "caption": "A white hit marker.", "gold": False,
             "bands": [band("", [("Styles", "MODERN {small: (default)}, CLASSIC"), ("Setting", "OPTIONS > MULTIPLAYER > INTERFACE > HUD STYLE"),
                                 ("Hit markers", "white hit, light red down, red kill")])]})

# ---------------------------------------------------------------------------------------------------------------
REPLAYS = page(
    "match-replays", "Match replays", "Community", ["Community", "Guides"],
    "Every match you play on a server is saved on your PC, and you can watch it again with a free camera.",
    [
        ("Watching a replay", """
[img: assets/wiki/scenes/204-raids.jpg | CLAN > RAIDS lists your last matches. | center]
1. Open **CLAN > RAIDS**.
2. Pick a match.
3. Press **WATCH REPLAY**.

The last **20** matches are kept. Matches from before build 204 cannot be replayed.
"""),
        ("Controls", """
[img: assets/wiki/scenes/204-replay.jpg | A replay with the free camera. | center]
- **Free camera**: fly anywhere in the map.
- **Play / pause**, a **timeline**, **rewind** and **fast forward**.
"""),
        ("Uses", """
- **Learn from a loss.** Watch the fight you lost from the other side.
- **Screenshots and clips.** The free camera is the easiest way to take clean pictures of a fight, a map or a moment. Pictures for this wiki are welcome.
- **Reports.** Saw a cheater or a bug? The replay shows what happened; report it with REPORT A BUG in the launcher or REPORT PLAYER in the ESC menu. See [[rules]].
"""),
    ],
    infobox={"title": "Match replays", "image": SC + "204-replay.jpg", "caption": "", "gold": False,
             "bands": [band("", [("Where", "CLAN > RAIDS > WATCH REPLAY"), ("Kept", "last 20 matches"), ("Camera", "free"),
                                 ("Matches", "server matches from build 204 on")])]})

# ---------------------------------------------------------------------------------------------------------------
TIPS = page(
    "tips-and-tricks", "Tips and tricks", "Guides", ["Guides", "Start"],
    "Short tips for every part of a match, from the first spawn to the last revive. Each one links to the page with the full rules.",
    [
        ("Before the match", """
- **Spend your 13 LP on purpose.** The 9mm costs 0 LP; everything you save goes to skills. See [[loadouts]].
- **One Tactical Shotgun per team.** If two of you pick it, one is moved to another class.
- **Loadout changes apply at your next spawn**, so you can switch mid-match.
- **Pick your region** under Region Preference if matches keep putting you far away. See [[finding-a-match]].
"""),
        ("Moving and staying hidden", """
- **Sprint lasts 7 s**, then you run until the meter is back to 30 %. Do not arrive at a fight out of breath. See [[movement-and-health]].
- **Sprinting shows you on the enemy radar** inside 30 m. So does an unsilenced shot. Silenced guns keep you off it. See [[marking-and-radar]].
- **Lie still to hide from listen mode.** A prone player who is not moving does not show in listen mode. The other side of the coin: aim at a hidden prone enemy for 2.5 s and you mark them.
- **Crouch walking** with [[covert-training|Covert Training]] II keeps you out of listen mode on the move.
- **Teammates do not block you.** Only enemies are solid, so you can push through your own team in a doorway.
- **Stuck in the level?** Hold interact and you are put back where you last moved freely.
"""),
        ("Shooting", """
- **Part of you must be out to shoot.** From fully behind cover the gun clicks and shows an X. See [[corner-check]].
- **Shoulder swap** (its own key in MP settings) works outside aim too: peek from the side that hides more of you.
- **Hit markers tell you what happened**: white = hit, light red = down, red = kill, round = headshot. See [[hud-and-hit-markers]].
- **A downed enemy is protected for 0.35 s.** Do not empty a magazine into them right away; a moment later every round counts.
- **Bolt rifles**: no over-the-shoulder aim while the bolt cycles or you reload. Plan the second shot.
- **Silenced Tactical Shotgun shots** are heard only to 50 m.
- **Hunting Rifle body shot plus a Revolver shot** downs a player.
"""),
        ("Bought guns and ammo", """
- **Each bought gun has its own ammo.** Only the Crossbow refills from supply boxes; buy ammo for the rest in the store.
- **Kills with a bought gun drop some ammo.** Pick it up.
- **No free rounds on respawn** for bought guns: keep an eye on the count.
- **Shop while you are dead.** The store opens on the death screen with the backpack button. See [[store-and-armor]].
- **Armor costs more each time** you buy it (450, 500, 575, then +75); prices reset every match.
"""),
        ("Melee", """
- **Dodge once, then counter at once.** See the [[melee-guide]].
- **Keep your back off walls**, and press ESCAPE only when the prompt shows.
- **A hatchet is one kill.** Use it on the enemy you can finish.
- **A smoke bomb plus a shiv** kills from the front.
"""),
        ("Downs and revives", """
- **Revive first.** A revive saves a life from the pool; a bleed-out spends one. See [[downs-and-revives]].
- **Bleed-out gets shorter** with every revive in the same life: 15, then 11.25, then 7.5 s.
- **Revive next to the enemy lockbox** without worry: it revives instead of opening the lockbox.
- **A crouched or prone reviver** leaves the revived player crouched, which is safer under fire.
"""),
        ("Supply boxes and crafting", """
[shot: tips-supply-box | Opening a supply box. | right]
- **Boxes show on the radar as a chest**; a box on another floor is greyed with an arrow. See [[supply-box]].
- **Your first three boxes** of a match, before your first death, give a fixed starter set.
- **Every craft pays 30 parts.** Craft when you are safe, even if you do not need the item right away. See [[crafting]].
- **Your own placed bomb** can be picked up only by you, and a teammate's bomb is outlined blue up close.
"""),
        ("Game modes", """
- **Supply Raid**: watch the life counter. A team at 0 lives cannot respawn. See [[supply-raid]].
- **Interrogation**: down the interrogator and the intel is lost. One unlocker opens the lockbox as fast as four, so the rest should cover. See [[interrogation]].
"""),
        ("Connection", """
- **Dropped out of a match?** Start the game again: **RECONNECT** holds your spot and all your stuff for 90 seconds.
- **Something looks wrong after an update?** Use **Settings > Files > REPAIR** in the launcher. See [[install]].
- **Found a bug?** Use **REPORT A BUG** in the launcher: it sends what is needed to fix it. See [[known-issues]].
"""),
    ],
    infobox={"title": "Tips and tricks", "image": SC + "204-melee.jpg", "caption": "", "gold": False,
             "bands": [band("Guides", [("Melee", "[[melee-guide]]"), ("Loadouts", "[[loadouts]]"), ("Known issues", "[[known-issues]]")])]})

NEW_PAGES = [MELEE_GUIDE, ADRENALINE, CORNER, HUD, REPLAYS, TIPS]

# ---------------------------------------------------------------------------------------------------------------
# Additions to existing pages: (slug, where, payload)
#   ("section_after", heading, (new heading, text))  insert a new section after the named one ("" = at the start)
#   ("append", heading, text)                         add text at the end of a section
#   ("replace", heading, (old, new))                  exact text swap inside a section (must be found once)
#   ("cats", None, [cats])                            set the categories
ADDS = [
    # BRAWL: 204 melee, screenshot slots, links to the guide
    ("brawl", "replace", "The idea", ("Most multiplayer melee is two players mashing the same button.",
                                      "New to melee? Start with the step-by-step [[melee-guide]].\n\nMost multiplayer melee is two players mashing the same button.")),
    ("brawl", "append", "Starting a fight", "- When you press melee, a standing enemy within 3 m wins the lock-on over a downed body.\n\n"
                                            "[shot: melee-guide-duel | Two players locked in a duel. | right]"),
    ("brawl", "append", "Swings and combos", "- You can still dodge the next blow of a combo after taking a hit.\n- When you watch others fight, their wind-ups show too."),
    ("brawl", "replace", "Dodge", ("Press **dodge** while an enemy swing is coming.",
                                   "[shot: melee-guide-dodge-prompt | The dodge prompt as an enemy swing comes in. | center]\n\nPress **dodge** while an enemy swing is coming.")),
    ("brawl", "replace", "Dodge", ("It does **40 damage**, always lands, and cannot be escaped. A counter that would kill downs instead.",
                                   "It does **40 damage**, always lands, and cannot be escaped. A counter that would kill downs instead.\n\n"
                                   "[shot: melee-guide-counter-prompt | The counter prompt right after a clean dodge. | center]")),
    ("brawl", "replace", "Pins and wall takedowns", ("- Press **E** (triangle / Y) when the prompt shows.",
                                                     "[shot: melee-guide-escape-prompt | The ESCAPE prompt during a pin. | right]\n- Press **E** (triangle / Y) when the prompt shows.")),
    ("brawl", "replace", "Pins and wall takedowns", ("The blow that downs a player picks a finisher that fits the place: against a wall, a ledge, low cover, or open ground.",
                                                     "The blow that downs a player picks a finisher that fits the place: against a wall, a ledge, low cover, or open ground. "
                                                     "A finisher plays out to the end, and a player who is shivved or finished falls as a reactive ragdoll.\n\n"
                                                     "[shot: melee-guide-wall-takedown | A wall takedown. | center]")),
    ("brawl", "append", "Pins and wall takedowns", "[shot: melee-guide-pull-out | Pulling a prone enemy out by the ankles. | center]"),
    ("brawl", "append", "Shivs", "[shot: melee-guide-shiv-behind | A shiv from behind. | center]"),
    ("brawl", "append", "Executions", "[shot: melee-guide-execution | An execution on a downed enemy. | center]"),
    ("brawl", "replace", "Melee skills", ("| {icon: assets/wiki/skills/footwork.png} [[boxers-footwork|Boxer's Footwork]] | 2 / 4 / 6 | dodge ready 10 / 15 / 20 % sooner |",
                                          "| {icon: assets/wiki/skills/footwork.png} [[boxers-footwork|Boxer's Footwork]] | 2 / 4 / 6 | dodge ready 10 / 15 / 20 % sooner; III: once per life, a dodge that dodged nothing costs no cooldown |\n"
                                          "| {icon: assets/wiki/skills/adrenaline.png} [[adrenaline|ADRENALINE]] | 3 / 5 | sprinting at an enemy with fists or a melee weapon: 10 % less damage within 5 m; II: 15 % within 8 m, plus 15 % of each hit as a healable bleed |")),
    ("brawl", "replace", "Tips", ("- **Do not mash dodge.**", "Full walkthrough: [[melee-guide]].\n\n- **Do not mash dodge.**")),
    # Survival skills: the new melee skill
    ("survival-skills", "append", "Melee skills", "### {icon: assets/wiki/skills/adrenaline.png} [[adrenaline|ADRENALINE]]\n"
                                                  "{small: LP per level: 3 / 5}\n"
                                                  "- **I**: With fists or a melee weapon in hand, sprinting towards an enemy within 5 m: 10% less damage while you sprint.\n"
                                                  "- **II**: With fists or a melee weapon in hand, sprinting towards an enemy within 8 m: 15% less damage, and another 15% of each hit comes as a bleed that any heal stops."),
    ("survival-skills", "infobox", None, ("", "Skills", "33")),
    # Home: the new pages
    ("home", "replace", "Start here", ("- [[brawl|BRAWL]]: how melee works",
                                       "- [[brawl|BRAWL]]: how melee works\n- [[melee-guide]]: melee, step by step\n- [[tips-and-tricks]]: short tips for every part of a match")),
    ("home", "replace", "Combat", ("- [[marking-and-radar]], [[movement-and-health]].",
                                   "- [[marking-and-radar]], [[movement-and-health]], [[corner-check]], [[hud-and-hit-markers]].")),
    ("home", "replace", "Community", ("- [[known-issues]]", "- [[known-issues]]\n- [[match-replays]]: watch your last 20 matches with a free camera")),
    # Customization: weapon looks, armor and gloves, new clothes (real pictures from the 204 notes)
    ("customization", "section_after", "How unlocks work", ("Weapon looks", """
[img: assets/wiki/scenes/204-weapons.jpg | CUSTOMIZE > WEAPONS: the weapon bench. | right]
**CUSTOMIZE > WEAPONS** is a weapon bench in your faction's menu scene. Pick a gun and its look, and turn it under the lamp.

- **17 story looks for 10 guns**, like the BERETTA, 1911, MODEL 81, M24, SAWED-OFF and the Seraphite bow and revolver.
- **Everyone in the match sees your pick.** Looks only: no stat changes.
- **Each look has a challenge.** Some need the right clothes: Dina's MODEL 81 is 30 Semi-Auto downs wearing the SHEARLING JACKET.
""")),
    ("customization", "section_after", "Weapon looks", ("Armor and gloves", """
[img: assets/wiki/scenes/204-armor.jpg | SERAPHITE ARMOR and TACTICAL ARMOR. | right]
- The **ARMOR** tab sets the look of the helmet and vest you buy in a match. Every set gives the same protection: see [[armor]].
- **POLICE ARMOR**, **TACTICAL ARMOR** for the WLF, and **SERAPHITE ARMOR** with a wolf headdress, wooden mask and steel plate.
- **GLOVES**: 14 gloves, 8 for the WLF and 6 for the Seraphites.
""")),
    ("customization", "section_after", "Armor and gloves", ("Clothes", """
[img: assets/wiki/scenes/204-characters.jpg | Seraphite robes, coats and ponchos. | center]
- **Seraphites**: robes, belted coats, the WAXED RAINCOAT and three ponchos, for men and women, with their own cloth physics. The ISLANDER NOMAD PONCHO is the reward for surviving 12 weeks.
- **WLF**: story jackets, hoodies, vests, 8 trousers, hats and a **BERET** (100 headshots).
- The story gas masks, and the bong mask for OG players.
- On a controller, the right stick turns and zooms the character in CUSTOMIZE.
""")),
    # Store on the death screen, Houses picture
    ("store-and-armor", "append", "What you can buy", "[img: assets/wiki/scenes/204-store.jpg | The store on the death screen. | center]"),
    ("houses", "append", "Overview", "[img: assets/wiki/scenes/204-houses.jpg | The fence by the bow house can be vaulted from both sides. | center]"),
    # Supply Raid / supply box / Interrogation: free-camera pictures of the objectives
    ("supply-raid", "append_first", None, "[shot: supply-raid-supply-box | A player at an open supply box. | right]"),
    ("supply-box", "append_first", None, "[shot: supply-box-open | An open supply box, seen with the replay's free camera. | right]"),
    ("interrogation", "append_first", None, "[shot: interrogation-lockbox | A team's lockbox (safe). | right]"),
    ("interrogation", "append_last", None, "[shot: interrogation-interrogating | An interrogation on a downed enemy. | center]"),
]


def shot_ids(text):
    import re
    return [(m.group(1), m.group(2) or "") for m in re.finditer(r"^\[shot:\s*([a-z0-9-]+)\s*(?:\|\s*([^|\]]*?)\s*)?(?:\|[^\]]*)?\]$", text, re.M)]


def checklist(pages):
    """the hidden editors' page: every screenshot slot in the wiki, which page it is on and what it should show"""
    seen, rows = {}, []
    for p in sorted(pages, key=lambda x: x["slug"]):
        for s in p.get("sections", []):
            for sid, cap in shot_ids(s.get("text", "")):
                if sid in seen:
                    seen[sid][1].append(p["slug"])
                    continue
                seen[sid] = (cap, [p["slug"]])
                rows.append(sid)
    table = "| File | Shows | On pages |\n" + "\n".join(
        "| %s.jpg | %s | %s |" % (sid, seen[sid][0] or "{TODO}", ", ".join("[[%s]]" % s for s in seen[sid][1])) for sid in rows)
    return page(
        "screenshots-needed", "Screenshots needed", "Guides", ["Guides"],
        "Every screenshot slot in the wiki. Players do not see this page or the empty slots; editors see a dashed frame where a picture is missing.",
        [
            ("How to add a screenshot", """
1. Take the picture (see below). **16:9**, at least 1280 x 720. Hide names you do not want shown.
2. Save it as a JPG named exactly as in the table, for example `melee-guide-dodge.jpg`.
3. Put it on the server in **site/assets/wiki/shots/**.

That is all. The slot shows the picture as soon as the file is there, on every page that has the slot; no page edit is needed. A picture you replace later needs a **new file name** (and the slot changed to it), because the old one stays cached for up to a day.

To add a new slot to a page, edit the page and press **+ screenshot**, or write `[shot: page-what | caption | center]` on its own line (left / right / center).
"""),
            ("Taking the pictures", """
- **Fights** (dodges, counters, pins, escapes): two players in a private match or on the test server. The best way is to **record the fight and pull single frames** from the video, so the prompt is on screen at the right moment.
- **Places** (a supply box, a lockbox): the free camera in [[match-replays|WATCH REPLAY]] (CLAN > RAIDS) is the easiest way, with no HUD in the way.
- Prompts (dodge, counter, ESCAPE) should be **visible** in the melee pictures: they are what new players need to recognise.
"""),
            ("Slots", table),
        ],
        hidden=True)
