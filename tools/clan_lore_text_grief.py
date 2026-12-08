"""Clan lore text: grief, memory and seeker pools (journal v2).

A is dead in every grief.* and mem.* row: A appears only in memory, never acting now.
Seeker rows: A is the newcomer, Q the person being searched for (not in camp).
Format: POOLS[name] = [(scope, req, "HEADLINE", "body"), ...]; see re/clan-lore-1208/SPEC.md.
"""

POOLS = {}

# ---------------------------------------------------------------------------
# grief.numb: the first days
# ---------------------------------------------------------------------------
POOLS["grief.numb"] = [
    # --- B lost a parent
    ("*", "par", "TWO BOWLS AT THE POT",
     "{B} filled two bowls at the pot on the first night out of habit and was halfway across the room, one in each "
     "hand, before the room went quiet. {Cook} came over and carried the second bowl back to the pot. {B} ate "
     "standing up by the door and then went to bed before the others had finished. We're keeping {A}'s place at the "
     "end of the bench empty for two more nights."),
    ("*", "par", "THE COAT STILL SMELLS OF SMOKE",
     "{B} woke on the second morning in {A}'s bunk, with no memory of crossing the room, wrapped in {A}'s coat. It "
     "smells of woodsmoke and of the tobacco {A} swore {A_he} had given up years ago. {B} lay there until the rest "
     "of the bunkroom had gone out, then folded the coat, unfolded it again and wore it to the water run. It's too "
     "big in the shoulders and too short in the arms. {B} says it fits fine, and I'm not going to be the one who "
     "argues."),
    ("*", "par", "THE LIST IN THE POCKET",
     "{B} went through {A}'s pockets this afternoon, on the third day, because somebody had to and {B} wouldn't let "
     "anyone else. There was a coil of string, a sweet wrapper smoothed flat, a stub of pencil and a list in {A}'s "
     "cramped writing: {B}'s boot size with a question mark after it, and under that, \"ask about the heel\". {B} read "
     "it standing in the doorway and couldn't move either way, in or out, until the lamp-lighter came past. I found "
     "{B} there and went round by the yard instead so as not to see {B_his} face. The heel on {B}'s left boot really "
     "is split, and it has been for weeks. Tomorrow I'm taking that boot to the quartermaster to be fixed, because "
     "{A} was going to."),
    ("*", "par", "THE WOODPILE",
     "{B} split wood all through the second night after {A} died, by lantern light, in a steady rhythm that didn't "
     "change when anyone spoke to {B_him}. By dawn the stack was leaning against the shed roof, and {cook}, who "
     "counts these things, said it was three weeks of burning. {B} looked at the stack, then at {B_his} own hands, "
     "which were blistered and split open across both palms and both thumbs, and asked what else needed splitting. "
     "Nothing did. {Medic} wrapped the hands and told {B} to keep them out of use for two days. I made something up "
     "anyway and sent {B} to sort the nails in the tool shed, because I could see that sitting still was worse than "
     "the blisters."),
    ("*", "par", "IS, NOT WAS",
     "A scout said at the fire tonight that {A} had been good with traps, and {B} corrected the word very quietly: "
     "\"Is.\" Everybody heard it. The scout went red and stared at the fire, and for the rest of the evening people "
     "talked around {A} so carefully that nobody had to choose a word. {B} has not changed out of the same shirt "
     "since {A} died and has hardly eaten since. I'll let {B} keep the word for a few more days. After that somebody "
     "has to sit down with {B} and say it properly, and I think it has to be me."),
    ("*", "par", "THE STEP ON THE STAIRS",
     "{B} heard footsteps on the stairs tonight at the hour {A} used to come off shift, heavy on the left foot and "
     "light on the right, and had the door open before remembering that {A} is dead. It was one of the kids carrying "
     "firewood, with one wet boot that made the uneven sound. The kid said sorry, though there was nothing to be "
     "sorry for, and {B} held the door until the kid was past and then sat down on the floor of the landing with "
     "{B_his} back against the wall. I found {B} still sitting there half an hour later and helped {B_him} up, and "
     "{B_his} legs had gone stiff. That is the second time since {A} died. Tomorrow there will be a mat on that "
     "landing, even if I have to cut up my own blanket for it, so at least the stairs will sound different."),
    # --- B lost a child
    ("*", "chi", "AT DUSK BY THE GATE",
     "Every evening since we lost {A}, {B} has stood at the gate at dusk with arms folded, watching the road the way "
     "{B} always did when {A} was late back. On the first night the guard told {B} to go inside. By the third night "
     "the guard had stopped asking and was standing next to {B}, watching the same road. Tonight I took tea out to "
     "both of them."),
    ("*", "chi", "BOOTS STILL TIED",
     "{B} makes {A}'s bed every morning now, corners tight and the blanket squared, though nobody has slept in it "
     "for three days. {A}'s boots are still under it with the laces knotted, because {A} never untied them and only "
     "kicked them off, and every morning {B} nudges them straight with a foot before leaving. The quartermaster "
     "asked yesterday whether the bunk could go to one of the new people, who are sleeping on sacks in the corridor. "
     "{B} didn't answer and went on folding the corners, and the quartermaster hasn't asked again. We are short of "
     "beds, and the new people are tired of sacks. We'll cope for a few more days, and then I'm the one who has to "
     "ask {B}."),
    ("*", "chi", "ONE SPOON AT A TIME",
     "{B} hadn't eaten anything since the news, two whole days. This evening {cook} sat down beside {B} with a bowl "
     "of broth and held the spoon out, the way {B} must once have held one out to {A} when {A} was small. {B} opened "
     "{B_his} mouth. It took a long time, nearly an hour, and the bowl was empty at the end of it. {Cook} has "
     "promised to sit with {B} again at breakfast, and I'll be there too."),
    ("*", "chi", "DO UP YOUR COAT",
     "The last thing {B} ever said to {A} was \"Do up your coat,\" and {B} has been saying it over and over since. {B} "
     "says it to the fire at night and to the water barrel in the morning, the same four words each time, as if "
     "saying them enough would change how that day ended. This morning {B} was still muttering it when the day shift "
     "went out the gate. {B} has eaten nothing since yesterday's breakfast, and {medic} says {B} hasn't slept more "
     "than an hour at a time. It wasn't a goodbye or anything worth carving on a stone, only the kind of thing "
     "anyone says, and I keep thinking that it's what I would have said too. Somebody needs to stay near {B} this "
     "week, and I'm moving my bunk next to {B}'s tonight."),
    ("*", "chi", "THREE DAYS OF MENDING",
     "In the three days since {A} died, {B} has mended everything this crew owns: socks, pack straps, the cover over "
     "the well, and a bucket handle that has been broken for months. By tonight nothing in the camp was torn. {B} "
     "sat by the lamp with a needle and nothing left to use it on, and then unpicked a good seam in {B_his} own "
     "sleeve so as to have something to sew. Tomorrow I'm bringing {B} the torn tent from the back of the store, "
     "because I'd rather {B} sewed that than {B_his} own clothes."),
    ("*", "chi", "THE NAME ON THE BOARD",
     "{B} rubbed {A}'s name off the chore board this morning, three days after {A} died, so that nobody else would "
     "have to do it. It was still there in chalk against the water run. {B} wiped it off carefully with a sleeve and "
     "then went and did the water run. I had walked past that board six times and left it there, because I was "
     "waiting for somebody else to be the one."),
    # --- B lost a partner
    ("*", "love", "THE FAR EDGE OF THE COT",
     "{B} has slept on the far edge of the cot for two nights, leaving {A}'s half empty and the blanket folded back. "
     "This morning {B} woke in the middle with an arm across the empty side and came to breakfast red-eyed, ashamed "
     "of having slept at all. {B} asked me if that was wrong. I said no, and {B} didn't believe me, and I couldn't "
     "think of anything better to say."),
    ("*", "love", "A SHIRT ON THE LINE",
     "{B} won't let anyone take {A}'s shirt off the washing line. It has been hanging there since the morning {A} "
     "died, and when {cook} reached for it yesterday, {B} said \"Leave it\" in a voice that ended the matter. The "
     "trouble is that {B} is on gate watch this week and keeps turning round to look at the shirt instead of the "
     "road. Tonight the patrol coming back had to call out twice before {B} heard them and opened up. Nothing "
     "happened, and nobody was hurt. Someone has to talk to {B} before it happens on a night when it matters, and I "
     "know that someone is me."),
    ("*", "love", "THE NORTH BUNK, BY THE STOVE",
     "{B} asked the quartermaster for a bunk in the new block today and said, \"We'll take the north one, by the "
     "stove.\" We. {A} has been dead for two days. The quartermaster's face went so sorry that {B} turned round, "
     "walked out and slept the night on a coil of rope in the doorway of the store. I took a blanket out at midnight "
     "and {B} pretended to be asleep. Tomorrow I'll ask the quartermaster to give {B} any bunk but that one."),
    ("*", "love", "ELEVEN LAST THINGS",
     "{B} went from bunk to bunk today asking everyone what the last thing was that {A} said to them. There were "
     "eleven answers, and not one of them was goodbye: a request for salt, a complaint about a boot, \"Save me a "
     "seat.\" {B} wrote every one of them on the inside of {B_his} forearm in charcoal and slept with the arm outside "
     "the blanket so the words wouldn't smudge. Mine was the twelfth. {A} told me the stew needed salt, and {B} "
     "wrote that down too. I wish I'd said something better back to {A} than \"Get it yourself.\""),
    ("*", "love", "THE JOKE TOLD WRONG",
     "On the second night after {A} died, one of the kids told {A}'s favourite joke at the fire, badly, with the "
     "ending in the wrong place, and {B} laughed before {B_he} could stop {B_himself}. The laugh went on a moment "
     "too long and turned into crying, and the kid froze, sure of having done something terrible. {B} wiped {B_his} "
     "face and waved a hand: go on, tell it again, tell it right. So the kid told it again and got it right the "
     "second time. I don't think {B} heard the end, but the kid did, and slept soundly, and that was worth "
     "something."),
    ("*", "love", "A HAIR IN THE SEAM",
     "{B} found one of {A}'s hairs on the collar of a shirt this morning and held it up to the window as if it might "
     "tell {B} something. Then {B} wound it round one finger, then another, and couldn't think where to keep it "
     "safe. In the end {B} pushed it into the stitching inside {B_his} boot, where nobody would ever look, and now "
     "{B} walks on it all day. I only know because {B} told me tonight, very quietly, as if it were a crime. I "
     "promised not to tell anybody, and I'm only writing it here."),
    # --- B lost a sibling
    ("*", "sib", "{A} IS STILL ON THE ROTA",
     "{A}'s name was still on the watch rota for last night, and nobody wanted to be the one to cross it out, so {B} "
     "took the shift. Then {B} took {B_his} own shift after it, ten hours straight at the south post with the "
     "lantern turned low. \"Somebody should hold {A}'s hours,\" {B} told the relief, who nodded and went back to bed. "
     "Tonight {B} is down for the same again. I counted, and that is twenty-two hours awake out of the last thirty. "
     "The road was empty last night, so nothing was lost, but if something comes down it at four in the morning, a "
     "person that tired won't see it. I've told the watch leader {B} can keep tonight and no more, and I'll stand "
     "the second shift at that post myself."),
    ("*", "sib", "AN APOLOGY WITH NOWHERE TO GO",
     "{B} had been working up to an apology to {A} for four days when {A} died, and now {B} can't stop saying it. "
     "They had fought over a pair of boots {B} borrowed and lost on a raid, and {B} was too proud to say sorry while "
     "it would still have counted. Since then {B} has said it to the water barrel, to the wall of the store, and to "
     "{cook}'s back while {cook} was stirring the pot, the same words every time. {Cook} kept stirring and let {B} "
     "finish, and then handed {B} a bowl. I told {B} to go and say it at the grave. {B} told me to shut up and "
     "walked off. Maybe the grave is no better than the barrel, so tomorrow I'm just going to sit by the barrel with "
     "{B} and listen."),
    ("*", "sib", "SOCKS BY THE BUNK",
     "{B} nagged {A} for years about leaving socks on the floor, and they are still there by {A}'s bunk, one of them "
     "inside out. This afternoon {B} sat down on the floor with one of them in both hands and stayed there until the "
     "lamp burned dry. The quartermaster wanted the bunk cleared by tonight. I told the quartermaster the socks stay "
     "where they are."),
    ("*", "sib", "TWO SHORT AND ONE LONG",
     "{B} knocked on the bunkroom wall tonight, two short and one long, the knock {A} and {B} used as children to "
     "ask \"are you awake?\" {B_He} knew there would be no answer and knocked anyway, softly, and then lay listening "
     "to the rest of the room snore. After a few minutes {B} knocked once more and then lay with {B_his} forehead "
     "pressed against the planks. I'm in the next bunk, and I heard every knock. I didn't knock back, because it "
     "wasn't mine to answer."),
    ("*", "sib", "CHALK TICKS ON THE MORNING ROUND",
     "{B} walked {A}'s morning round today for the first time, gate, well and the broken stair, and found that {A} "
     "had marked the whole route for years. There was a chalk tick on a gatepost, a pebble on a windowsill, and the "
     "word \"dry\" scratched on the side of the water tank. None of us had ever noticed them, and {B} never knew {A} "
     "left them. {B} followed them all the way round like a trail and added none of {B_his} own. All those years we "
     "walked past {A}'s marks and never once asked about them, and I'm ashamed of that."),
    ("*", "sib", "ONE CLEAN SWING",
     "{B} hit the scout who brought the news about {A}, one swing to the mouth before {B} even understood what had "
     "been said. The scout didn't hit back. The scout stood there with a split lip and said, \"Again, if you need "
     "it,\" and {B} needed it once more. Then {B} sat down in the dirt of the yard with both hands open on {B_his} "
     "knees and cried until the light went. Today the scout's lip is swollen to twice its size, and this morning the "
     "scout brought {B} breakfast anyway. I'm putting nobody on a charge, and if anybody asks, the scout walked into "
     "a door."),
    # --- B lost an old friend
    ("*", "fri", "THE RIVER STORY",
     "Someone at the fire asked tonight how {A}'s long story about the river crossing ended, and {B} realised that "
     "nobody else alive knew. {B} told it badly, lost the best part in the middle and found it again near the end, "
     "and had to stop twice. I'm sorry I never heard {A} tell it, because {A} told it better."),
    ("*", "fri", "THE EMPTY SIDE OF THE BOARD",
     "{B} played both sides of the old board game tonight, the scratched one {A} and {B} played every night for "
     "years. {B_He} set up {A}'s pieces as well and played {A}'s side too, with {A}'s favourite opening, all the way "
     "to the end, and lost to {B_himself}. Nobody offered to sit down opposite. Somebody should have, and by "
     "somebody I mean me, and tomorrow night I'm going to."),
    ("*", "fri", "THE NEXT OF KIN",
     "Somebody at the fire asked tonight who would take {A}'s things, and the quiet that followed made it plain to "
     "everyone that {B} is all the family {A} had. {B} said, \"I will,\" and then sat looking at the fire as if "
     "surprised at the sound of {B_his} own voice. Afterwards {B} couldn't remember who had asked the question. I "
     "do. It was me. It needed asking, and I asked it badly, in front of everyone, two days too early, and I'm "
     "sorry, {B}."),
    ("*", "fri", "THE ROOF BY THE CHIMNEY",
     "On the third evening after {A} died, {B} climbed up to the flat stretch of roof by the chimney where the two "
     "of them used to sit after their shift and talk about nothing in particular. {B} stayed up there until it was "
     "fully dark, and when the lamps were lit in the yard, {B} moved round to the far side of the chimney so nobody "
     "below could see {B_his} face. Two bricks in that chimney are loose, and {A} was always the one who warned "
     "people about them. I went far enough up the ladder to tell {B} about the bricks, and {B} nodded without "
     "turning round, so I came down again. {Cook} kept a bowl of stew warm at the back of the stove until midnight, "
     "and it was still there in the morning. I've left the ladder where it is, because {B} needs one place in this "
     "camp where nobody follows."),
    ("*", "fri", "A BOOTLACE",
     "{B} finally cried for {A} this morning, three days after, over a bootlace. People had started talking about it "
     "in low voices, that {B} hadn't cried once, and some of them thought it meant something bad. Then a lace "
     "snapped in {B}'s hands while {B} was getting ready for the water run, an ordinary lace, and {B} sat down on "
     "the step and wept over it for most of an hour while the early shift stepped round. Somebody left a spare lace "
     "on the step beside {B}. It was me. I hope nobody saw."),
    ("*", "fri", "THE BET CALLED OFF",
     "{B} called off the bet tonight that {A} and {B} kept going for eleven years, over which of them would see a "
     "light on in the Space Needle first. The stake was a chipped blue marble. {B} put it on {A}'s empty bunk and "
     "said, \"You win.\" Then {B} said, \"No, nobody wins,\" and took the marble back. {B} is still holding it. I wanted "
     "to say something, and I couldn't think of anything that wasn't stupid."),
]

# ---------------------------------------------------------------------------
# grief.item: B and A's item
# ---------------------------------------------------------------------------
POOLS["grief.item"] = [
    ("*", "", "THE LEFT POCKET",
     "{B} keeps {A_item} in the left pocket and checks it by touch a dozen times a day without knowing it. On watch, "
     "on the road, in the food line, the hand goes down, finds it, and comes back. Today a scout noticed and said "
     "with a grin, \"Still there?\" {B} went red and walked out of the room. The scout felt terrible and came to me "
     "about it, and I said {B} wouldn't stay angry for long. An hour later {B} was back and sat down next to the "
     "scout at supper, so I was right."),
    ("*", "", "A SMALL HAND ASKED TO HOLD IT",
     "{B} let the child from the next bunk hold {A_item} today, after nearly saying no. The child asked for one "
     "minute only, because {A} used to let the child hold it every evening before bed. {B} knelt down on the floor, "
     "put it into the child's two hands and showed exactly where to grip so it wouldn't slip, the same way {A} "
     "always did. The child held it for a lot longer than a minute and then gave it back without being asked. {B} "
     "went to bed early. I watched from the door and decided not to go in, because I think {B} wanted to do that "
     "part alone."),
    ("*", "", "WHAT THE TRADER WANTED",
     "{B} traded {A_item} at the south gate today for antibiotics, and the child with the abscess in {camp} has a "
     "real chance now. The trader wouldn't take food or ammunition, only something old and made by hand, and "
     "{A_item} was the only thing in {camp} that fit. {B} stood at the table for a long time, then put it down and "
     "walked away without watching it go into the trader's bag. {Medic} gave the first dose tonight, and by supper "
     "the swelling in the child's jaw had gone down a little. We were only trading at the gate because the last "
     "raids came home without a single packet of medicine. {B} gave up the last thing of {A}'s to cover for that, "
     "and it should have been me covering it."),
    ("*", "", "A CRACK IN IT NOW",
     "{B} cracked {A_item} today by falling down a stairwell on the raid and landing on it. The fall itself did "
     "little harm, only a long, deep scrape down one shin that {medic} had to pick the grit out of, but the first "
     "thing {B} did at the trucks was take it out and turn it over and over, looking for the damage, while the rest "
     "of us pretended to be busy with the crates. It was a single crack, right across. {B} limped to supper and back "
     "without a complaint about the shin. Tonight {B} sat up by the lamp mending it with pine resin, and it held. "
     "{B} asked me if {A} would have been angry about it. I said {A} would have been angry about the shin and not "
     "the crack, and {B} laughed. I hope I was right."),
    ("*", "", "UNDER THE FLOORBOARD",
     "{B} lifted a floorboard beside the bunk tonight and made a hollow for {A_item} underneath, lined with a piece "
     "of blanket. Nobody has threatened to take it. {B} just can't bear to see it lying in the open, being looked "
     "at, one thing among all the other things in the bunkroom, because to {B} it is the last of {A}. Before "
     "sleeping {B} lifted the board twice more to check, and both times it was exactly where {B} had left it. The "
     "whole bunkroom knows about the board, and nobody has touched it. I'll make sure it stays that way."),
    ("*", "", "PASSED TO THE NEWCOMER",
     "{B} gave {A_item} to a newcomer tonight. The newcomer arrived this afternoon with nothing, not even a spare "
     "shirt, and sat shaking by the stove for an hour while the rest of us ate. {B} watched the whole hour, then "
     "walked over, put it in the newcomer's lap and said, \"It was {A}'s. Use it.\" Back at the bunk {B} didn't know "
     "what to do with {B_his} empty hands and ended up sitting on them. I'm proud of {B} and I'll never say it to "
     "{B_his} face, because {B} would hate that."),
    ("*", "", "WORN SMOOTH",
     "The marks {A} left on {A_item} are gone, because {B} has rubbed them away. Every night since {A} died, {B} has "
     "held it, turning it with a thumb, and last night {B} noticed that the worn places {A} made have been worn over "
     "by {B}'s own. That didn't stop the thumb. It went on turning, slower, while {B} stared at the wall. I won't "
     "ask {B_him} to stop. It's {B}'s now, whether {B} wants that or not."),
    ("*", "", "BACK FOR IT IN THE DARK",
     "{B} went back to the raid site alone tonight for {A_item}, the one thing of {A}'s that {B} carries everywhere, "
     "and came home with it and a gash across {B_his} palm. It had fallen out of {B_his} jacket during the fighting, "
     "and {B} only noticed at the trucks while we were loading the wounded. I said no, because the shooting had gone "
     "on for an hour and every infected for blocks around would be heading for the noise. {B} waited until I was "
     "busy with the stretchers and went anyway. A Runner came out of a doorway on the way back, and {B} cut {B_his} "
     "hand open to the bone on a broken window getting away from it. {Medic} put nine stitches in the palm tonight. "
     "Tomorrow I'll put {B} on stores and explain why in private, because if I shout in front of everyone, {B} will "
     "only hide the next thing from me."),
    ("*", "", "A PLACE AT THE TABLE",
     "{B} has put {A_item} in {A}'s old place at the table at every meal since we buried {A}, and today a newcomer "
     "moved it. The newcomer had been in {camp} for two days and needed somewhere to set a bowl down, so {A_item} "
     "got pushed along to the end of the bench. {B} stood up so fast that the bench went over behind {B_him}, put it "
     "back exactly where it had been, and then held on to the edge of the table with both hands until the shaking "
     "stopped. The newcomer apologised three times and went to eat on the steps outside. Afterwards I went out and "
     "explained whose seat it was, because nobody had told them, and telling them was my job. Tomorrow I'll find the "
     "newcomer a place at my end of the table before {B} comes in."),
    ("*", "", "SCRATCHED UNDERNEATH",
     "{B} found a date and two sets of initials scratched on the underside of {A_item} tonight while cleaning it. "
     "One set was {A}'s and the other was {B}'s, and the date was from a day {B} cannot remember at all. {B} sat "
     "looking at it until the lamp ran out of oil, going back through every year they spent together, trying to find "
     "that day. {A} must have scratched it in secretly and kept it for years without saying. I wish I could tell {B} "
     "what the day was. Tomorrow I'll ask the people who knew them longest."),
    ("*", "", "OVER THE RAIL",
     "{B} held {A_item} out over the footbridge rail this evening for a slow count of a hundred and then brought it "
     "back. The lookout on the bridge saw all of it and told me afterwards. {B} had walked out to the middle with it "
     "in a fist and stretched the arm out over the black water of the flooded street, and later told the lookout "
     "why: keeping it hurts every day, and dropping it would only hurt once. At a hundred {B} pulled the arm back, "
     "slid down against the rail and cried with both hands over the face. The lookout poured {B} a cup of something "
     "hot and stayed until {B} could stand. I'd have grabbed {B}'s arm at ten, so it's lucky it was the lookout up "
     "there. Tomorrow I'm moving {B} to a watch that doesn't cross the bridge."),
    ("*", "", "THE SEVENTH-DAY RAG",
     "Every seventh day {B} takes out {A_item} and a soft rag and sits on the bunk going over it for an hour. It "
     "never gets any cleaner, and that isn't why {B} does it. For that hour {B} is with {A}, hands busy, and nobody "
     "asks how {B_he} {B_is}. The whole room leaves {B} alone for that hour without anybody having said so, and the "
     "kids go and play outside. It's one of the better things we do in this camp."),
    ("*", "", "WHO IT BELONGS TO",
     "Two of the scouts had a loud fight this morning over who should have {A_item}, and {B} ended it. One said {A} "
     "had promised it in return for a favour, the other said {A} had lost it at cards, and they were shouting it at "
     "each other in front of everyone in the yard. {B} waited until they ran out of breath, then said quietly that "
     "{A} had given it to {B} on the last night, and that anyone who wanted to argue with {A} about it would have to "
     "dig. Both of them apologised, and one of them cried. I don't know if {A} really gave it to {B} that night, and "
     "I'm not going to ask."),
    ("*", "", "A LONG WAY TO CARRY IT",
     "{B} stopped me in the yard this morning to say that {A_item} came all the way from {A_from} with {A}, and that "
     "it survived the trip and {A} didn't. The words came out flat, like a report. {B} knows every place it was "
     "mended on the road: a crack from a river crossing, a wire repair from months hiding in a cellar, a scorch from "
     "the fire where they nearly lost everything. Then {B} went through the list a second time, touching each mark. "
     "{A} carried it through all of that and then didn't last a few months with us, and that's the part {B} can't "
     "get past. I can't get past it either, because the road didn't kill {A}, and I'm the one who decides how much "
     "we bring home."),
    ("*", "", "THE SMELL WENT FIRST",
     "{B} noticed today that {A_item} doesn't smell of {A} any more. For a week after the burial it still did, of "
     "smoke and {A}'s soap, and {B} used to hold it to {B_his} face at night. Now it smells of {B}'s pocket and of "
     "camp. {B} breathed in hard for a long time, looking for the last of it, and then put it away. I think {B} "
     "cried, and I left the room."),
    ("*", "", "DUG UP AGAIN",
     "{B} buried {A_item} behind the latrines at first light and dug it up again an hour later. The idea was that "
     "keeping it was why the nights were so bad, and that putting it in the ground would let {A} rest and let {B} "
     "sleep. After filling in the hole, {B} sat on the earth beside it until the light came up. Then {B} dug it out "
     "with bare hands, tearing two fingernails, and scraped the dirt off with a thumb. I saw it because I was on the "
     "latrine rota. {B} hasn't told anyone, and I'm keeping it to myself."),
    ("*", "", "FOR LUCK",
     "{B} has tied {A_item} to {B_his} belt for every raid since {A} died, for luck, and today the squad stopped "
     "laughing about it. During the raid the knot came loose and it fell, and {B} bent down to grab it just as a "
     "shot from {enemy1} went through the doorframe where {B_his} head had been. {B} came home with splinters of "
     "wood in one cheek and nothing worse. The squad had been teasing {B} about it for a week, and tonight three of "
     "them asked {B} to touch their belts before the next raid. Luck, I suppose. Or {A}. I don't know, and I'm not "
     "going to tell them to stop."),
    ("*", "", "THE PROMISE TO THE YOUNGEST",
     "{B} gave {A_item} to the youngest child in camp today, because {A} had promised it to the child months ago and "
     "{B} had forgotten. The child never asked for it. All week the child just came and stood at the foot of {B}'s "
     "bunk every evening, until {B} finally asked why and the child explained the promise in a very small voice. {B} "
     "handed it over straight away and showed the child how {A} always held it, and the child got it right the first "
     "time, which made {B} turn to the wall for a minute. The child slept with it under the pillow tonight. It was "
     "the right thing and it cost {B} the last of {A}. I'm writing the promise down here so that nobody in this camp "
     "can forget it again."),
    ("*", "", "SOMETHING FOR THE HANDS",
     "{B} can't sit through the evening meeting any more without {A_item} in {B_his} hands. Since {A} died, {B} "
     "turns it over and over the whole time, and tonight the person on the next bench asked {B} to stop, because it "
     "was hard to listen with it going round and round. {B} put it in a pocket and lasted about a minute before the "
     "hand went back for it. This time the neighbour moved a little closer on the bench instead of further away and "
     "let it go on. {B} looked at the floor for the rest of the meeting, but the hands slowed down. Tomorrow I'm "
     "moving the meeting to the bigger room, so that nobody has to sit that close, and I'm putting {B} on the end of "
     "a bench by the wall."),
    ("*", "", "THE THIEF WHO GAVE IT BACK",
     "Someone stole {A_item} from {B}'s bunk last night, and by morning {B} had found the thief: a hungry kid of "
     "about ten, asleep behind the water store with it held tight in both hands. Instead of waking the kid, {B} sat "
     "down in the dirt and waited for an hour. When the kid woke up and saw {B}, the kid held it out at once with "
     "both hands, shaking. {B} took it back, gave the kid half a biscuit for it, and showed the kid where the food "
     "line starts. The kid has followed {B} around all day. We have been short for days, that kid was stealing "
     "anything that might be traded for food, and I should have noticed before {B} did."),
    ("*", "", "TALKING TO A POUCH",
     "{B} talks to {A_item} at night. Some nights it stays in its pouch, and some nights {B} takes it out and tells "
     "it about the day, very quietly: what we ate, who argued, how the raid went. It is an ordinary thing and it "
     "never answers. {B} told me {B_he} {B_is} afraid that if the talking stops, it will only be a thing in a pouch, "
     "and then {A} will be gone completely. I can hear it through the wall most nights. I haven't told {B} that, and "
     "I'm not going to."),
    ("*", "", "LEFT ON THE STONE",
     "{B} ran out barefoot at midnight to fetch {A_item} back from the marker stone at the edge of camp. Before bed "
     "{B} had left it there so that {A} would have company, and then lay awake thinking about the scavengers who "
     "sometimes come up to the fence in the dark. The sentry saw {B} run across the yard and back with it pressed "
     "against {B_his} chest, laughing in a high, frightened way, and came to wake me. This is not the first night "
     "that {B} has done something like this. I told the sentry to leave {B} be. After supper tomorrow I'll sit down "
     "with {B} and ask how the nights are going, though I think I already know the answer, and I don't like it."),
    ("*", "sib", "THE ONE THING NEVER SHARED",
     "{A} never let {B} touch {A_item}, not once in all their years together, not even as a joke. Now it's in {B}'s "
     "hand, and last night {B} told me {B_he} {B_was} frightened to close the fingers around it, because {A} always "
     "pulled it away and said \"Hands off.\" When {B} finally closed them on it, in the dark, nobody was there to say "
     "it. So I said it, quietly, from the next bunk, in the closest voice to {A}'s that I could manage. {B} laughed, "
     "and then cried for a long time. I hope that was the right thing to do, and I think it was."),
    ("*", "fri", "THE WORST WAY TO WIN",
     "{B} has {A_item} now, after four years of asking {A} for it as a joke. It was their game: {B} asked, {A} "
     "laughed and said \"When I'm dead,\" and {B} asked again the next week. The note {A} left gave it to {B} in one "
     "line, with the same joke written underneath. {B} read the note in the bunkroom and threw it at the wall, then "
     "picked it up and smoothed it flat on {B_his} knee. Since then {B} has carried both of them everywhere. If it "
     "were me I'd be angry too, and I'm a little angry at {A} for writing it."),
    ("*", "love", "A CREASE THE SHAPE OF IT",
     "{B} slept with {A_item} under {B_his} cheek last night, and this morning it had left its shape pressed red "
     "into {B_his} face. When the bunk across the aisle asked, {B} said it wasn't for comfort, only that there was "
     "nowhere else to put it where {B} could be sure it was safe. The mark stayed until well after breakfast and {B} "
     "didn't try to hide it, so half the camp saw it and guessed. Two of the scouts spent the day being careful "
     "around {B}, offering to carry things. {B} let them. I don't think {B} has slept properly once since {A} died, "
     "and if this is how {B} manages it, I'm not going to take it away."),
]

# ---------------------------------------------------------------------------
# grief.map: TODAY the clan raided the map where A died; B goes to the spot
# ---------------------------------------------------------------------------
POOLS["grief.map"] = [
    ("*", "sib", "FOUR MINUTES, THEN BACK",
     "The lead gave {B} four minutes at {site0} after the raid today. {B} spent one walking there, one standing "
     "where {A} was found, and two looking at the dark stain that is still on the floor under the dust. Then {B} "
     "said \"Right,\" walked back and carried crates to the trucks with everyone else until the last one was loaded. I "
     "counted the minutes. It was four exactly, and I don't know how {B} did it."),
    ("*", "par", "LUNCH AT THE SPOT",
     "{B} ate lunch at {site0} after today's raid, sitting in the dust with {B_his} back against the wall where {A} "
     "was lying when we found {A_him}. It was a heel of bread and a strip of dried meat. {A} used to tell anyone who "
     "looked thin to eat, and {B} chewed every mouthful slowly, as if it were an order, and then picked the crumbs "
     "up off the floor and ate those too. The rest of us ate on the stairs outside, out of sight, watching the "
     "street because of all the noise we had made. The lead kept us there forty minutes, the longest lunch anyone "
     "has had in a month, and nobody complained once, even though we were all hungry and wanted to get home. I'm "
     "writing it down because I know {B} won't tell anyone."),
    ("*", "", "SOMEONE HAD BEEN BEFORE US",
     "Someone else has been visiting {site0}, where we found {A}. After today's raid at {map0}, {B} went in and "
     "found three small stones stacked on the windowsill, with a twist of dry grass tied with yellow thread "
     "underneath them. Nobody from {camp} has been inside since we carried {A} out, and we don't use yellow thread. "
     "So somebody else knew {A} and came back to mourn. {B} stood there a long time wondering who it was and whether "
     "they are still alive. I've asked the scouts to watch for that yellow thread on the next raids, because if that "
     "person is alive, I'd like to meet them."),
    ("*", "love", "THE LAST VIEW",
     "After today's raid {B} went to {site0} and stood where we found {A}, looking at everything {A} could have seen "
     "from there at the end. There was a bent signpost, a strip of sky between two roofs and a gutter full of dead "
     "leaves. {B} turned all the way round twice and came back to the trucks white in the face. On the drive home "
     "{B} said that the worst part was that it wasn't even a good view, and that {A} lay there for hours looking at "
     "a gutter. Before we left I went and looked at it myself, and {B} is right, there's nothing there. If we had "
     "found {A} sooner, {A} wouldn't have been lying there looking at that gutter at all, and I'm the one who called "
     "off the search for the night."),
    ("*", "fri", "THE PUNCHLINE",
     "{B} told the end of {A}'s last joke at {site0} after the raid today, to an empty room. {A} started it the "
     "night before {A_he} died and never finished it, and nobody else knew how it went, so {B} spent two weeks "
     "asking around until a trader at the gate knew the ending. Standing where we found {A}, {B} said the punchline "
     "out loud. It wasn't funny. {B} laughed anyway, once, hard, and the rest of us on the stairs outside pretended "
     "not to hear. I didn't get the joke either. I'm going to ask the trader to tell it to me from the beginning, "
     "because I want to know what {A} was trying to say."),
    ("*", "men", "BY {A}'S BOOK",
     "{B} cleared {site0} the way {A} taught us, after today's raid: back to the wall, check the ceiling, count to "
     "five at every corner and never trust the quiet. The shooting had been loud enough to draw infected, so "
     "somebody had to clear it before {B} could stand where {A} was found, and {B} insisted on doing it alone. It "
     "took three times as long as it needed to. At the last corner {B} counted \"five\" out loud in {A}'s flat voice, "
     "and the squad, who had been getting impatient, stopped shuffling and waited out the count. There was nothing "
     "in there. I wasn't with them, and I wish I had been."),
    ("*", "win", "THE BEST HAUL IN TWO WEEKS",
     "We won today at the place where {A} died, and afterwards {B} went back to {site0} to tell {A} about it. Nobody "
     "was badly hurt, and we carried home two crates of tinned food, a box of bandages and a case of tools. {B} "
     "stood on the spot and said, \"We won,\" then said it again, because the first time it sounded like something "
     "you'd say to a child. I watched from the cart and didn't call {B} back. At supper everybody ate well and "
     "nobody talked much. It was the best haul we've had in two weeks, and I couldn't finish my bowl either."),
    ("*", "loss", "THE LAST ONE OUT",
     "{B} was the last one back to the trucks today, because {B} wouldn't leave {site0}. After the raid {B} went to "
     "stand where {A} was found, and when the lead called everyone back because the shooting had drawn infected "
     "toward us, {B} didn't move. The lead called twice. I went in and pulled {B} out by the jacket, and we reached "
     "the trucks with Runners already in the street behind us. {B} caught a sleeve on a nail in the doorframe on the "
     "way out and has a long cut down one forearm that {medic} closed with eleven stitches tonight. The lead hasn't "
     "spoken to {B} since, and that's fair, and it's worse than shouting. I don't think I could have left that room "
     "either, but next time I'll go in with {B} from the start."),
    ("*", "", "A CLICKER ON THE SPOT",
     "{B} killed a Clicker at {site0} this afternoon, on the spot where {A} died, and then apologised to it. The "
     "raid was over and the shooting had drawn the infected in from all around, but {B} wanted to see the place, so "
     "I went along. The Clicker was standing there swaying, facing away from us. Clickers hunt by sound, so {B} took "
     "off {B_his} boots and walked up behind it in socks and put the knife in at the base of its skull. Then {B} "
     "knelt next to it and kept saying sorry, and I couldn't tell whether {B} was saying it to the Clicker or to "
     "{A}. I had to pull {B} away because we could hear more of them coming. It was a stupid risk with the whole "
     "street waking up, and I took it because I couldn't say no to {B}."),
    ("*", "par", "THREE BEAN SEEDS",
     "{B} planted three bean seeds at {site0} today, on the spot where {B_his} parent died. {B_He} took them from "
     "the seed store this morning without asking, because it was {B_his} parent who taught half this camp how to "
     "grow anything at all. After the raid {B} pushed them into the dirt one at a time with a thumb. I counted the "
     "seed store when we got back, and we can spare three. If anybody asks, I gave them to {B}."),
    ("*", "sib", "A NAME ON THE BEAM",
     "{B} scratched {A}'s name into a beam at {site0} after today's raid, with a nail brought from {camp} for the "
     "job. The letters went in at head height, slowly, because the nail kept skidding on the hard wood, and then the "
     "date we found {A} there. The squad came in one by one to watch. When the last letter was done, the youngest "
     "scout took the nail and scratched a small star underneath, then handed the nail back. {B} kept it in a pocket "
     "all the way home. I didn't know that scout knew {A} at all, and tomorrow I'm going to ask."),
    ("*", "chi", "THE DOORWAY",
     "{B} couldn't make {B_himself} walk into {site0} after the raid today until a raider {B} barely knows took "
     "{B_his} hand. We had stopped there on the way out because it's the place we carried a body out of a few weeks "
     "ago, the body {B} still can't talk about, and {B} had asked to see it. At the door {B}'s feet stopped and "
     "wouldn't go on, and {B} stood there shaking while the rest of us waited in the street, listening for anything "
     "the shooting had drawn in. Then a tall, quiet raider who had hardly spoken to {B} before came back, took "
     "{B_his} hand and asked, \"Which way?\" They went in together and came out ten minutes later, still holding "
     "hands. I'm giving that raider a double ration tonight, and I'm going to learn that raider's name."),
    ("*", "love", "LYING DOWN WHERE IT HAPPENED",
     "{B} lay down flat on the ground at {site0} after today's raid, on the spot where {B_his} partner died, and "
     "wouldn't get up when we called. {B_He} told me later that {B_he} wanted to see the last thing {B_his} partner "
     "saw, so {B_he} lay there looking up and counting whatever was overhead. We couldn't wait long, because all "
     "that shooting draws the infected in from blocks away, and the first ones were already moving at the end of the "
     "street. In the end I pulled {B} up by the collar and walked {B_him} to the carts with my hand still on {B_his} "
     "back. Both of {B_his} knees are skinned from where {B_he} went down. I'd pull {B} up again tomorrow if I had "
     "to, but I keep wishing I'd given {B} five more minutes."),
    ("*", "fri", "HALF A TIN OF PEACHES",
     "{B} left half a tin of peaches at {site0} today for the friend {B} lost there. The two of them found the tin "
     "weeks ago and agreed to open it on the first day the camp had a full week of food, and that day never came. "
     "After the raid {B} sat down on the spot, opened the tin with a knife, ate half of it with {B_his} fingers and "
     "set the rest down with the lid bent back. \"Your half,\" {B} said, and then wiped {B_his} fingers on {B_his} "
     "trousers and wouldn't look at me. I wanted to take it back to the kids, because they haven't had fruit in "
     "eleven days and peaches are worth more than bullets to them. I didn't. Half a tin is two days of fruit for "
     "three children, and I let it sit there for the rats."),
    ("*", "", "A NEST IN THE RAFTERS",
     "{B} found a bird's nest in the rafters over {site0} after the raid today, with three speckled eggs in it. "
     "Nobody had touched it through all the shooting. {B} had gone in to stand for a minute where we found the "
     "person {B} lost, looked up, and came out asking the rest of us to come and see. On the way out {B} asked the "
     "squad to keep the noise down near it, and for once nobody argued, and we went out by the back so as not to "
     "walk underneath it. It is the first thing at that place that {B} has wanted to look at. If we are there again, "
     "I want to know if those eggs hatched."),
    ("*", "", "WHO ARE YOU TALKING TO",
     "After today's raid {B} went back to {site0}, the place where {A} died, and talked to {A} out loud for most of "
     "an hour. I walked past twice while we were loading and pretended not to hear, because I didn't know what I "
     "could say that would help. One of our scouts, a kid of about sixteen, was sent to fetch {B} and asked straight "
     "out who {B} was talking to. \"{A},\" {B} said. The scout thought about it and said, \"Tell {A_him} we're all "
     "going home tonight,\" and then waited a few steps off until {B} was ready to walk back to the carts with "
     "everyone else. {B} told me about it on the road and laughed for the first time since we lost {A}. A kid did in "
     "one sentence what I couldn't do in two passes, and I'm going to find that scout tomorrow and say so."),
    ("*", "par", "THE SPORE CLOTH",
     "{B} left {A}'s spore cloth at {site0} after today's raid, on the spot where {A} died, with a stone on it so "
     "that nothing could carry it off. {A} was the one who taught the whole camp to wet a cloth and tie it over the "
     "mouth and nose before going into dark places, and {A} wore that same green cloth for years. {B} hadn't thought "
     "about the way home. The road back goes through a flooded underpass where the spores hang thick, and {B} had "
     "nothing left to cover {B_his} face with. I gave {B} my own cloth and breathed through my sleeve the whole way, "
     "and my throat burned all evening. {Medic} says I'll be coughing for a few days. I would rather cough than tell "
     "{B} that leaving the cloth was a mistake."),
    ("*", "sib", "FORTY-ONE STEPS",
     "{B} walked {A}'s last route into {site0} today and counted every step. We were done with the raid and loading "
     "up, and {B} wanted to know how far {A} had been from getting out. It was forty-one steps from the street, and "
     "{B} paced it twice more to be sure. Around the thirtieth {B} stopped at a corner where {A} could have taken "
     "cover and hadn't, and stood there long enough that I went over. \"Why didn't {A_he} stop here?\" {B} asked me, "
     "and kept asking all the way back to the carts. I don't know why. Maybe {A} was helping someone, or maybe {A} "
     "just didn't see it. I told {B} I didn't know, which is the truth, and I hate that the truth was all I had to "
     "give."),
    ("*", "", "A BOARD FOR THE WINDOW",
     "{B} nailed a board over the broken window of {site0} after today's raid, because that window is where the "
     "birds and the rats get in, and it's where we found {A}. The board and three nails had come all the way from "
     "{camp} in {B}'s pack without anyone being told why, and {B} did the job in the ten minutes the lead allowed, "
     "crooked, with a rock for a hammer. I told the lead it was a waste of time, but only when {B} couldn't hear me. "
     "The board came off a pallet in the storeroom and the nails came out of the supply drawer without anyone asking "
     "the storekeeper. I'll cover for that. Rats or no rats, I was wrong about the waste of time, and I'm going to "
     "tell {B} so tomorrow."),
    ("*", "men", "READING ALOUD",
     "{B} read a whole sign out loud at {site0} today, the first thing {B_he} ever read without {A} there to help. "
     "{A} taught {B} to read over the last year, one page at a time, off ration labels and old newspapers and "
     "whatever else was lying around the camp. After the raid {B} found an old notice by the spot where {A} died, "
     "faded and curling, about fire exits, and read it from the first word to the last, sounding out the long ones. "
     "The squad lead came over to hurry us along, heard the last line, and waited until {B} was done. {B} got every "
     "word right. Tomorrow at supper I'm going to ask {B} to read the supply count to the whole camp, because {A} "
     "would have wanted everyone to hear it."),
    ("*", "win", "TOLD IT WENT WELL",
     "We won today at the place where {B} lost {B_his} friend, and {B} sat out the loading. While the rest of us "
     "carried two crates of medicine and a sack of flour to the carts, {B} sat at {site0} with {B_his} back to the "
     "wall and {B_his} hands in {B_his} lap. The squad lead told {B} afterwards that it had been a clean win and to "
     "take the rest of the day off. We had enough hands to carry everything without {B}, and if we hadn't, I'd still "
     "have left {B} sitting there."),
    ("*", "chi", "SHOWING IT THE PLACE",
     "{B} took {A_item} to {site0} today, so that something of {A}'s would see the place where {A} died. It had been "
     "in a pouch on {B_his} belt all through the raid. Afterwards {B} took it out and turned it slowly from one side "
     "to the other, the way you show a small child a new room, and said, \"This is where.\" Then {B} put it away and "
     "helped us load the carts, and wouldn't let anyone else touch the pouch, not even to pass it up onto the cart. "
     "On the road home {B} told me it had left a clean, empty feeling. I said that sounded like a step forward, and "
     "{B} said it wasn't. {B} knows better than I do, so I'm going to stop telling {B} how {B_he} should feel."),
    ("*", "fri", "INITIALS AT THE SITE",
     "{B} found the initials {A} carved at {site0} months ago, theirs side by side, and sat down under them after "
     "today's raid. {A} carved them one afternoon while we waited for the carts, laughing about it like it was the "
     "funniest thing in the world, and {B} had forgotten all about it. Today {B} laughed and cried at the same time "
     "and kept wiping {B_his} nose on {B_his} sleeve. The rest of us waited twenty minutes. Twenty minutes is a long "
     "time to sit still at a raid site after all that shooting, with the infected moving in from every side, and I "
     "let it run anyway. I was the one who kept checking the street, and I'd have given {B} longer if we'd had it."),
    ("*", "sib", "TWO MINUTES AND A GUARD",
     "{B} asked the lead for two minutes at {site0} after today's raid, and got them. That is where we found the one "
     "{B} lost, and {B} hadn't been back since. The lead didn't ask why. The biggest of the squad was sent along to "
     "stand outside with arms folded, facing the street, in case the shooting had drawn anything in. I'd have asked "
     "for five minutes, and I wouldn't have got them."),
    ("*", "par", "SHOW ME WHERE",
     "After today's raid at {map0}, {B} made the raider who was with {A} at the end show {B_him} the spot. The "
     "raider had been keeping away from {B} since it happened, sitting at the far end of the mess hall and swapping "
     "watches to avoid {B}, and I had told {B} that I thought the raider was hiding something. At {site0} the raider "
     "stood a few steps back and finally told it. \"{A_He} didn't make a sound,\" the raider said. \"{A_He} just sat "
     "down, like {A_he} {A_was} tired, and then {A_he} {A_was} gone.\" {B} asked whether {A} had been frightened, and "
     "the raider said no. Then {B} hugged the raider so hard that they both nearly went over. The raider had been "
     "afraid of being blamed, that was all. I was wrong about the raider, and I said it to {B} out loud, so tomorrow "
     "I owe the raider an apology too."),
    ("*", "love", "ALWAYS LEFT",
     "{B} led the squad out of {map0} today by turning left at every fork, because {A} always went left, and it took "
     "them straight to {site0}. The squad followed without arguing, though it wasn't the shortest way home. When {B} "
     "saw where the turns had led, {B} understood that {A} must have known that route by heart and walked it all the "
     "way to the place where we found {A}. {B} stood in the doorway for a long time and then took the right-hand "
     "road out. I wasn't with them, but three people told me the same story tonight. They followed {B} because after "
     "enough raids you trust anyone who has decided something, and I'm not sure that's a good thing when the one in "
     "front is grieving."),
    ("W", "", "THE DOG SAT DOWN FIRST",
     "{B} took one of the kennel dogs on the raid today, and afterwards the dog walked straight to {site0} without "
     "being told and sat down where we found {A}. It wouldn't move. {A} had been feeding that dog half of {A_his} "
     "own ration for two years, and the dog hadn't been out on a raid since. {B} knelt beside it with one arm around "
     "its thick neck, and the two of them stayed there until the radio called us back to the trucks. The handler "
     "says dogs don't understand death. I don't care what the handler says. That dog knew."),
    ("W", "", "A MINUTE OF STATIC",
     "{B} held the radio key down for a full minute at {site0} after today's raid, and every post on the stadium net "
     "heard nothing but hiss. That spot is where we lost the person {B} was closest to in this whole camp, and {B} "
     "told me afterwards that {B_he} had meant to say something and couldn't find a single word. The tower waited "
     "out the whole minute and then answered, \"Copy, quiet minute,\" and two of the posts clicked their keys twice to "
     "show they'd heard. The sergeant wants it written up, because an open key blocks the net and somebody could "
     "have needed it. I'm not writing it up, and if the sergeant wants a name on a charge sheet, it can be mine."),
    ("W", "", "THE SCAR MARKERS",
     "{B} tore down the Scar markers at {site0} today, at the spot where {A} died. After the raid we found that the "
     "Scars had strung cords of feathers and bone whistles across the place, the way they mark ground they say is "
     "theirs. {B} cut every cord, then stood in the middle of the spot and crushed the whistles one by one under a "
     "heel. A shard of bone went deep into {B_his} palm, and tonight {medic} had to dig it out with a needle before "
     "putting in four stitches. We won't be telling Isaac about this, because he would call it provoking the Scars, "
     "and he would be right. I should have stopped {B}. Instead I held the knife while {B} cut the last cords down, "
     "and I'd do that again."),
    ("S", "", "SEAWATER AT THE PLACE",
     "{B} carried a flask of seawater from the island all the way to the raid today and poured it out at {site0}, "
     "where {A} died. Among the faithful we wash the ground where one of our own fell, so that the Wolves' boots are "
     "not the last thing to touch it. {B} poured it in a thin line over the spot and then said the prayer for the "
     "dead, the long one, not the short one we say on the road. Two of the young fishermen came up and said the last "
     "lines with {B}, but the older ones at the boats grumbled because the tide was turning and we would lose an "
     "hour waiting. I held the boat for {B} and told them to pray with {B} or keep quiet. We came home an hour late, "
     "the Elder scolded me in front of the dock, and I am not sorry."),
    ("S", "", "A STRIP OF CLOTH ON THE NAIL",
     "{B} marked the place where {A} died at {site0} today with a strip torn from {B_his} own sleeve. The faithful "
     "mark a place where Her Light has touched the dead with a strip of cloth tied in three knots, and {B} had been "
     "waiting for a raid to take us back there. \"She will find {A_him} here,\" {B} said, and the youngest of our "
     "squad, not yet old enough for the cuts, nodded as if it were a plain fact. {B_His} hands were shaking too "
     "badly to pull the last knot tight, so I tied the third knot myself."),
    ("S", "", "THE HYMN WITHOUT WORDS",
     "{B} hummed the low hymn for the dead at {site0} after today's raid, and the whole squad took it up. That is "
     "the place where we found the one {B} mourns, and {B} asked for a moment there before we went home. It is the "
     "hymn without words that the Prophet is said to have hummed on the road, and {B} began it alone, kneeling on "
     "the floor, and then one voice after another joined from the doorway until every one of us was humming it. We "
     "kept it short, because the noise of the raid would bring the infected in soon, and two of us watched the "
     "street while the rest hummed. {B} wiped {B_his} face on a sleeve before standing up and walked out first. I am "
     "glad we did it, and I hope Her Light heard us."),
]

# ---------------------------------------------------------------------------
# grief.vow: anger, revenge, a vow
# ---------------------------------------------------------------------------
POOLS["grief.vow"] = [
    ("*", "", "THE WHETSTONE",
     "Every night after the watch changes, {B} sits on the gatehouse step and works a whetstone down the same blade "
     "until the edge sings. {B} started the night of the funeral and has not missed one since. The new recruits walk "
     "the long way round that step, and last night the oldest of us stopped on the way past, said \"It's sharp "
     "enough, you know,\" and got no answer. The blade is worn thin in the middle now. Tomorrow I'm going to take the "
     "knife off {B} for one night and see if {B} sleeps."),
    ("*", "", "TALLY ON THE DOORPOST",
     "{B} has cut a nick in the gatehouse doorpost for every infected put down near {camp} since the funeral, and "
     "there are forty-one of them now. {B} cuts them with the same small knife, always at night, and won't say where "
     "the count started or who it is for. The new recruits touch the doorpost on the way out as if it were lucky, "
     "and that bothers me more than the nicks do. Tomorrow I'll ask {B} who the first one was for."),
    ("*", "", "A PROMISE AT THE WELL",
     "{B} made a promise to {A} at the well this morning, before light, when nobody else was supposed to be awake: "
     "whatever put {A} down will be put down. I heard it because I was behind the shed with an armful of kindling. "
     "It was one sentence, said flat, and then {B} pulled up the bucket and carried it across the yard without "
     "spilling a drop. {B} hasn't eaten a full bowl since {A} died, and this morning {B} ate two. I'd rather {B} had "
     "told me than the water. If {B} goes looking, I'm going too, and I'll tell {B} so tonight instead of pretending "
     "I didn't hear."),
    ("*", "", "THE WORST SHIFT",
     "{B} has taken the night watch on the west wall every night since the funeral, the shift nobody wants, under "
     "the broken lamp and facing the trees where the infected drift after dark. The other sentries say nobody has "
     "been hurt on that watch because of luck. {B} says it is because somebody stays awake on it. {B} eats supper "
     "cold at dawn, sleeps through the day with boots on and has stopped coming to meals with the rest of us. "
     "Tomorrow night I'm taking the second half of that watch, so at least {B} isn't alone up there."),
    ("*", "", "SWORN ON {A}'S THINGS",
     "{B} put a hand on {A_item} at the fire last night, the one thing of {A}'s that {B} kept, and swore that the "
     "next time somebody from this camp needs carrying, {B} will be the one who carries them. Some of the older "
     "hands rolled their eyes. Today {B} kept it. A scout fell through the rotten floor of a house we were stripping "
     "for timber, into a cellar full of spores, and broke an ankle at the bottom. While the rest of us were still "
     "arguing about whose mask had the newest filter, {B} pulled on the first mask to hand, went down the ladder and "
     "came back up with the scout over {B_his} shoulder, both of them coughing. {Medic} has the two of them on the "
     "porch tonight, checking their breathing every hour, and so far both are clear. None of the older hands rolled "
     "their eyes today. I was the one standing at the top of that ladder arguing about filters."),
    ("*", "", "THE LIST INSIDE THE LID",
     "{B} keeps a list on the inside of the ration box lid of everything {B} blames for the funeral, and today I "
     "finally read it. Most of the lines are things: the gate latch that stuck, the cart wheel that came off, the "
     "lamp oil we ran out of. {B} strikes each one out with a stub of pencil once it gets fixed, and nearly all of "
     "them are struck out now. Two of the lines are the names of people who are still in this camp, and those are "
     "struck out too, with nothing written beside them and the pencil pressed so hard it has cut into the wood. I "
     "need to know what {B} thinks striking out a name means, and I'm asking tonight, before {B} does anything about "
     "it."),
    ("*", "", "NO SHARED FIRE",
     "{B} will not sit at the same fire as the scout who was with {A} on the day {A} died, and swore so in front of "
     "everybody at the funeral. Every evening since, when the scout sits down, {B} gets up with {B_his} bowl and "
     "goes to eat alone on the wall. Everybody agrees, {B} included when pressed, that the scout did everything that "
     "could have been done. Now the scout has started eating standing up by the kitchen door so that {B} can have "
     "the fire, and tonight the scout did not eat at all. That's two people eating alone in this camp instead of "
     "one, and both of them are getting thinner. Tomorrow I'm sitting the two of them down at my fire, and neither "
     "of them leaves until they have talked about that day."),
    ("*", "", "NOBODY ELSE",
     "{B} went out through the gate last night after one of our scouts, who had been caught by two Runners at the "
     "water pump, while the rest of us were still arguing about waiting for more people. We heard {B} shouting "
     "\"Nobody else!\" over and over in the dark, and a minute later {B} came back through the gate with the scout "
     "over one shoulder and the other arm cut open on the broken fence wire from elbow to wrist. The Runners "
     "followed as far as the wire, and the sentries put them down there. {Medic} checked both of them for bites by "
     "lamplight, found none, and put nineteen stitches in {B}'s arm while {B} kept asking whether the scout was all "
     "right. The scout is asleep in the infirmary with a sprained ankle and nothing worse. I was the one arguing to "
     "wait, and if {B} had listened to me, that scout would be dead."),
    ("*", "", "BURNING OUT THE PUMP HOUSE",
     "{B} spent two days burning the fungus out of the old pump house at the edge of {camp}, with lamp oil and a "
     "long pole. Nobody asked {B} to, and nobody has used that pump house since we came here, but {B} said the "
     "spores in there were the one danger in camp that {B} could actually do something about. {B} stood in the smoke "
     "with a wet cloth over {B_his} face until the last root stopped glowing, and came out coughing so hard that "
     "{medic} had to wash {B_his} eyes with clean water for half an hour. The pump house is bare black walls now, "
     "and the whole east side smells like a burnt pot. It took both of our cans of lamp oil, which is ten nights of "
     "light in the infirmary, and I let {B} take them because I couldn't find a way to say no."),
    ("*", "", "A LINE OF TIN CANS",
     "{B} strung wire and tin cans along the creek path at the edge of {camp}, the way {A} once showed {B}, and now "
     "checks the line every hour through the night. On the first night the cans rang at three in the morning, and "
     "{B} was standing over a Runner with a knife before they stopped rattling. \"One,\" {B} said, and wiped the blade "
     "on the grass. {B} has asked for the creek path every night this week and gets angry when the cans stay quiet. "
     "I'm glad of the wire, but I don't like that {B} is keeping count."),
    ("*", "", "THE REPORT, THREE TIMES",
     "{B} went through the written report of that day with the patrol lead tonight, line by line, three times over: "
     "where everybody was, what time it was, who saw what first. The lead answered every question patiently, every "
     "time. On the third pass {B} stopped and said, \"It was nobody's fault,\" as if it hurt to say, and then started "
     "again from the top. I was in the room for all three passes. {B} does not believe it yet, and I'm not sure the "
     "lead does either, because the lead was there that day too and needs to hear the answers as much as {B} does. "
     "They finished at midnight with a cold pot of tea between them. Tomorrow I'm putting the two of them on the "
     "same work detail so they can keep talking."),
    ("*", "", "THE EAST SHED ROOF",
     "{B} has started finishing the roof of the east shed, the one {A} began and left half-shingled. Last night {B} "
     "told {A}'s empty bunk that the roof would be done by the end of the week, and this morning {B} was up on the "
     "rafters at dawn with {A}'s hammer and a bucket of nails. The first shingle went on crooked. {B} sat on the "
     "beam staring at it for a long time and then started to cry, because {A} always set the first one straight and "
     "left the rest to {B}. Every time a nail bent, {B} straightened it on the beam with the hammer instead of "
     "taking a new one, because {A} hated waste. I held the ladder all day and passed up the nails. We left the "
     "crooked shingle where it is, and tomorrow I'm going up with {B} to do the north side."),
    ("W", "", "A NAME ON THE NORTH PATROL",
     "{B} signed up today for the north patrol, the one that walks the Scar border and does not always come home "
     "whole. The clerk in the stadium tunnel looked up and asked {B} twice if {B} was sure. {B} took the pen, "
     "signed, and said, \"The {enemy} will be met one at a time, in the order they come.\" Half the queue heard it, "
     "and nobody laughed. The patrol goes out tomorrow at six. I've put my own name down under {B}'s, because nobody "
     "walks that border with {B} without somebody watching {B}'s back, and that somebody had better be me."),
    ("W", "", "THE WHISTLE STRING",
     "{B} has hung a cord of Scar bone whistles over {B_his} bunk, eleven of them now, all picked up off the ground "
     "after our raids. The Scars wear them on strings round their necks and the strings break when they go down "
     "hard, so {B} walks back over the ground while the trucks are loading and fills a pocket. {B} started doing it "
     "after the last funeral, and when I asked why, {B} said that every whistle on that cord is one that will not be "
     "blown at us. The whistles rattle against each other every time the door opens, so nobody in that bunkroom "
     "sleeps through a shift change, and two of the younger recruits have asked to be moved. The noise I can live "
     "with. What bothers me is that {B} counts them out loud every night before lying down and gets angry if anyone "
     "touches the cord. Shit. I'm going to sit down with {B} tomorrow and find out what number {B} is counting "
     "toward."),
    ("W", "", "THE PUP THAT BITES",
     "{B} has been training the pup from the grey bitch's litter to the smell of Scar cloth, and today it found a "
     "Scar tunic buried in the kennel straw in under a minute. {B} asked the kennel master for that pup after the "
     "funeral, the one nobody else wanted because it bites, and has spent every evening since rubbing woodsmoke, "
     "pitch and old blood from a captured tunic onto rags and hiding them for it. Now the pup pulls so hard at the "
     "scent that it drags {B} across the yard, howling. The kennel master says it is a good dog and that its temper "
     "was never its fault. I've told {B} that the funeral was not {B}'s fault either, many times, and it has made no "
     "difference. {B} puts more into that dog every day than into anything else, and I'm scared of what happens to "
     "{B} the first time the dog gets hurt."),
    ("W", "", "ISAAC'S PATIENCE",
     "{B} went to the quartermaster's cage this morning and asked for extra ammunition and the drawings of the river "
     "crossings where the Scars slip through at night. Two days ago Isaac told the whole camp that the war will be "
     "won slowly, with numbers and ground, and {A} used to believe every word of those speeches. {B} listened to "
     "that one with arms folded and walked out before the end. {B} also asked for a second canteen and two days of "
     "dry rations, which is what you carry when you don't plan to be back by dark. Nobody at the cage asked {B} what "
     "any of it was for. Isaac has never lied to us about the numbers, but the numbers won't bring {A} back, and {B} "
     "knows it. If {B} goes to that river alone, it will be because I stood in that line right behind {B} and didn't "
     "ask."),
    ("S", "", "BEFORE THE PROPHET'S TREE",
     "{B} knelt at the Prophet's tree this morning, where we tie the cloth strips for the dead, and swore in a low "
     "steady voice to do {A}'s work as well as {B_his} own until the drying sheds are full again. The Elders who "
     "heard it did not correct {B}. They said only that a promise can be a prayer, as long as it does not outrun the "
     "one who makes it. {B} went straight from the tree to the boats, and from the boats to {A}'s place at the "
     "drying racks, and at dusk {B} fainted at the racks with the gutting knife still in hand and cut {B_his} own "
     "wrist on the way down. The Elders were right, and I should have stopped {B} at noon. Tomorrow {B} does one "
     "share, and I will do {A}'s."),
    ("S", "", "THE HEAVY HAMMER",
     "{B} asked the Elders for one of the heavy hammers kept for the front line, and for a place at the front of the "
     "next raid against the Wolves. The Elders were quiet for a long time before they agreed, and then they told {B} "
     "to carry the hammer everywhere for a week before using it, so that {B} would know exactly what it weighs. {B} "
     "took it without arguing. It has gone with {B} to meals, to the nets and into the prayer house, and tonight it "
     "lay on the mat beside {B} while {B} slept. Both of {B}'s palms are blistered from the handle. I lifted that "
     "hammer this afternoon and could barely hold it level. I think the Elders hope {B} will be tired of it before "
     "the raid, and I hope so too, because I don't want {B} at the front."),
    ("S", "", "A KNOT FOR EACH",
     "{B} has tied a knot in the cord at {B_his} belt for every Wolf who has fallen to {B_his} hand since {A} died, "
     "and says {A}'s name over each knot as it is pulled tight. It isn't boasting. We keep such tallies for the day "
     "of reckoning, and the Elders have not spoken against it. The cord is heavy enough now to swing when {B} walks, "
     "and the children step aside when it passes. The Elders say the day of reckoning is not ours to hurry, and I "
     "believe that, but I have not said it to {B}, because {B} would hear it as me telling {B} to forget {A}."),
    ("S", "", "THE FORMER WOLF AT THE FIRE",
     "{B} has prayed at dawn every day this week for the strength to forgive the newcomer, who ran with the Wolves "
     "until a few months ago and was taken in on the Elders' word. The Prophet teaches mercy for those who turn "
     "back, and {B} knows it, but the newcomer still has the old Wolf tattoo on one forearm, and {B} sees it at "
     "every meal. {B} has been polite and nothing more. Today the newcomer carried {B}'s nets up from the shore "
     "without being asked, and {B} said thank you loudly in front of everyone, then went behind the drying sheds and "
     "was sick. I'm keeping the two of them on different boats tomorrow, because {B} is trying harder than any of us "
     "would, and I don't want to test it yet."),
]

# ---------------------------------------------------------------------------
# grief.ritual: the camp remembers A
# ---------------------------------------------------------------------------
POOLS["grief.ritual"] = [
    ("*", "", "{A}'S NAME ON THE BEAM",
     "The carpenter cut {A}'s name into the long beam of the common room today, next to the names of the others we "
     "have lost, and got the last letter wrong. Nobody wanted to be the one to say it, so for an hour people walked "
     "past, looked up and kept quiet. In the end {B} took the chisel, climbed onto the table and cut the letter "
     "right, badly, so now the end of the name has a deep gouge through it. {B} came down with splinters in both "
     "palms and let {medic} pull them out one by one at the table without flinching once. Everyone who came in for "
     "supper said the name looks right now, and {B} nodded at each of them. I'm the one who gave the carpenter the "
     "job, and I should have checked the spelling with {B} first."),
    ("*", "", "SOUP THE WRONG WAY",
     "{Cook} tried to make {A}'s soup tonight from a recipe {A} never wrote down, and got it wrong. Everybody said "
     "it was fine. {B} tasted it and said it needed more pepper, and {cook} handed over the spoon and said, \"Then "
     "you do it.\" The two of them stood at the pot until dark, stirring and arguing about pepper and about a leaf "
     "from the north garden that {B} swears {A} always put in and {cook} swears {A} never touched. It never tasted "
     "right, it was the best soup we've had all week, and I had three bowls. {B} went to bed full and still arguing, "
     "which is the first time since the funeral that {B} has gone to bed talking. I've asked {cook} to make it wrong "
     "again on Friday, with the leaf this time."),
    ("*", "", "THE CHAIR BY THE STOVE",
     "A trader sat down in {A}'s chair by the stove tonight, and nobody has sat in that chair since {A} died. The "
     "trader had walked all day, was grey with tiredness and did not know. The whole room went still. Then {B} said, "
     "\"It's fine. {A_He} would have told you to put your feet up,\" and the trader, who understood none of it, put "
     "both feet up on the woodbox and was asleep within minutes. Before going to bed, {B} laid a blanket over the "
     "trader and tucked it in at the sides, the way {A} used to do for whoever fell asleep by that stove. A week ago "
     "I would have been furious about that chair, and tonight I was the one who kept the fire going until morning."),
    ("*", "", "THE SHEEP VERSE",
     "Tonight we sang the lighthouse song for {A}, wrong on purpose, because {A} never remembered the words to any "
     "song and always made them up. When we got to the verse {A} invented about a sheep, only {B} knew it. {B} sang "
     "it alone first, shakily, standing up at the table, and then everyone joined in the second time through. The "
     "verse does not fit the tune and the sheep never gets anywhere, and that was {A}'s whole joke. We sang it four "
     "times, louder each time, until the night sentries on the wall were singing it too. Even {cook} sang, and "
     "burned the bread doing it. Tomorrow {B} is going to say the verse slowly so I can write it in this journal "
     "before any of us forgets it."),
    ("*", "", "A BREATH FOR THE NAME",
     "At roll call this morning the roll-keeper read out {A}'s name with the others, the way we do for a few days "
     "after a death, and we left a breath of silence after it. A seven-year-old who only came in last week didn't "
     "know about the silence and shouted \"Here!\" for {A}, very loudly. Nobody corrected the kid, and the roll-keeper "
     "waited a moment and went on to the next name. I had to stare at my boots until roll call was over."),
    ("*", "", "A STONE FOR {A}",
     "{B} spent an hour at the river today choosing a stone for {A} out of hundreds, and came back with a grey one "
     "with a single white line straight across it. We set it on the shelf at the end of the common room, a little "
     "apart from the others, because {A} liked to sit apart. {B} has straightened it four times since. I'm leaving "
     "{B} to it."),
    ("*", "", "THE LAST BOTTLE",
     "We opened the last bottle of strong drink in the camp tonight for {A}. It had been kept for the worst day, and "
     "enough people asked that it was opened for this one. It was thin and sour and tasted of the cellar it came "
     "from, and everyone got one capful. {B} drank the last of it and said, \"{A} would have complained about this,\" "
     "and the whole room laughed until people were holding their sides. It was the best sound we've made in a week. "
     "Somebody will call it a waste of a whole bottle on one night. Now there is nothing left in the stores being "
     "saved for something worse, and I don't like that at all."),
    ("*", "", "MAKING UP THE BUNK",
     "Tonight {B} made up {A}'s bunk, three days after {A} died, so that whoever needs it next will have a bed. "
     "Until then it had stayed exactly as {A} left it, with the blanket thrown back. {B} and two others pulled the "
     "sheet tight and folded the blanket square, and {B} did the corners twice. The bunk was needed sooner than "
     "anybody thought: a starving kid came in off the road at midnight, and the gate guard brought the kid straight "
     "to the only empty bed in the row. In the morning {B} brought the kid breakfast and sat on the next bunk while "
     "the kid ate two bowls. Nobody has told the kid whose bed it was, and I won't be the first."),
    ("*", "", "THE BUTTON JAR",
     "{B} cut a button off {A}'s shirt today and dropped it into the jar on the windowsill, where we keep one button "
     "from each of our dead. {A}'s is round and brown with four holes. The little ones shake the jar on bad days to "
     "hear the sound it makes, and tonight one of them shook it right after {B} put the button in. {B} took the jar "
     "out of the child's hands and held it against {B_his} chest for a moment, and I thought {B} was going to shout. "
     "Then {B} gave it back and asked the child to shake it again, louder. I hate that sound, and I'll never stop "
     "the children making it."),
    ("*", "", "THE GAME BEHIND THE WOODSHED",
     "The younger children have started playing a game where one of them is {A} and does something brave and "
     "ridiculous, and then dies slowly behind the woodshed. {B} went over to stop it this afternoon and stood at the "
     "fence watching instead. A six-year-old played {A}, gave a long speech about beans and a river, fell over and "
     "died, then got up and died again because the first one had not been dramatic enough. The second time {B} "
     "started laughing, then crying, and then climbed over the fence and told the child to say a different line, one "
     "{A} really used to say when something went wrong. The children played it {B}'s way until supper, and {B} stood "
     "behind the woodshed the whole time feeding them the words. I was on my way over to stop that game myself, and "
     "now I'm going to let it run as long as they want."),
    ("*", "", "ONE TRUE THING ABOUT {A}",
     "We lit our last candle stub for {A} tonight, and while it burned, each of us said one true thing about {A}. "
     "People said that {A} carried other people's packs on the long walks home, that {A} could not keep a secret for "
     "an hour, that {A} sang badly and knew it. {B} went last and could not find the words for a long time, until "
     "the flame was almost down to the wax. Then {B} said, \"{A_He} {A_was} wrong about nearly everything, and I "
     "would have followed {A_him} anywhere.\" Nobody added anything to that. Mine was small: {A} still owed me a pair "
     "of boots, and that got the only laugh of the night. The candle went out before people had finished wiping "
     "their eyes. I owed {A} a lot more than boots, and I never once said so while {A} could hear it."),
    ("*", "", "THE GREEN PEG",
     "{A}'s green clothes peg was still on the washing line today, because nobody had touched it since {A} died, and "
     "this afternoon a sheet came loose and knocked it off into the yard. Back in our first week {A} paid a trader a "
     "whole tin of beans for that peg, and the whole camp laughed about it for days. A dozen people went after the "
     "peg at once, tripping over each other and the dogs, and {cook} came running out of the kitchen with a ladle "
     "still in hand. {B} got to it first, held it up over {B_his} head and laughed, and then sat down in the dirt "
     "holding it and did not get up for a while. We put the peg back on the highest line, where everybody can see "
     "it. I laughed harder this afternoon than I have since the funeral, and I felt guilty about it the moment I "
     "stopped."),
    ("*", "", "THE WORST THINGS {A} DID",
     "At the wake for {A} tonight, {B} asked everybody to tell the worst thing {A} ever did instead of the best. "
     "People told about the stolen dried apples, the wrong turn on the bridge that cost a whole day, and the bet {A} "
     "lost in the first week and paid off in boot polish. It went on for two hours and nobody cried, which I think "
     "is exactly what {B} wanted. I told the dried apple story and got it wrong, and three people corrected me at "
     "once, shouting over each other. By the end {B} was laughing so hard that {B_he} had to hold on to the table. "
     "Afterwards {B} slept through the night for the first time since {A} died. It was the laughing that did it, and "
     "I want to remember that the next time somebody tells me a wake should be quiet."),
    ("*", "", "THINGS ON {A}'S HOOK",
     "{A}'s coat hook by the door has stayed empty since {A} died, and since the funeral people have been hanging "
     "small things on it as they pass: a sweet wrapper, a bent nail, a feather, a scrap of red ribbon. Nobody "
     "organised it. Today {B}, who had not hung anything yet, took off {B_his} own scarf, hung it on the hook and "
     "walked out to the evening watch without it. {B} stood the whole watch with a bare neck and did not go back for "
     "it. I've put my spare scarf on {B}'s bunk, and I'm keeping quiet about where it came from."),
    ("W", "", "{A} ON THE TUNNEL WALL",
     "{B} painted {A}'s name on the stadium tunnel wall today in white, with {A}'s rank and the date, while the "
     "sergeant held the lamp. That wall is where the FOB puts its dead. Somebody had already drawn a small dog's paw "
     "under the empty space, because {A} was the one who fed the kennel strays, and {B} painted carefully round the "
     "paw instead of over it. {B}'s hand was steady for the name and shook on the date, and the last number came out "
     "crooked. I held the paint pot, and tomorrow I'll go back down with a thin brush and fix that number before {B} "
     "sees it again."),
    ("W", "", "{A}'S CALL SIGN READ OUT",
     "{A}'s call sign was retired on the radio net at midnight, the way the FOB does it for its dead: read out three "
     "times by whoever knew {A} best. That was {B}. {B} read it flat the first two times, as ordered, and on the "
     "third {B_his} voice broke halfway through and the operator had to finish it. Then {B_he} put the handset down "
     "and went out to stand at the rail with {B_his} back to the room. Every post on the net then held a full minute "
     "of silence, and after that the dogs on the south wall started howling, and nobody told the handler to quiet "
     "them. I was on the east post with the handset in my lap and heard eleven stations go quiet, one after another. "
     "Tomorrow somebody new gets {A}'s place on the roster, and I'm the one who has to choose who."),
    ("W", "", "THE GAP IN THE RIFLE RACK",
     "The armourer left a gap in the rifle rack by the gate today where {A}'s rifle used to stand, with a strip of "
     "tape across it and {A}'s name in grease pencil. The rifle itself went to a new recruit this morning, because "
     "we can't spare a gun. Every patrol going out touched the tape on the way past, without anyone telling them to. "
     "{B} went out last and left an oily thumbprint on the tape and a second one on the empty slot. The armourer "
     "says the gap stays for one week and then the rack gets used. Somebody should clean those prints off, and it "
     "won't be me."),
    ("S", "", "A LAMP ON THE WATER",
     "We floated a lamp out to sea for {A} at dusk tonight, a rag wick in a jar of seal oil, set on a plank. The "
     "whole village stood along the shore and hummed one low note while it drifted, and {B} walked into the water up "
     "to the waist to push it out past the breakers. The Elder said the lamp would burn out long before it reached "
     "open water and that it did not matter, because the prayer is in the sending. {B} stayed in the water until the "
     "light was gone, and two of the fishermen had to wade out and bring {B} back to the beach, shaking so badly "
     "that {B_his} teeth knocked together. I gave {B} my dry coat and walked {B_him} back up to the long house with "
     "an arm round {B_his} back. That oil was meant to last the lamps in the long house all week, and I would give "
     "it again."),
    ("S", "", "STRIPS ON THE PROPHET'S TREE",
     "Today each of us tore a strip of cloth from a sleeve and tied it on the Prophet's tree for {A}, until the "
     "lower branches were covered in small colours. {B} tied the last one, a strip cut from {A}'s own shirt, with "
     "three knots, and said the words for the dead. The Elders told {B} that the dead are not gone, only ahead of "
     "us. {B} asked them ahead where, and the Elders said that is not ours to know. Then {B} cried for a long time "
     "with a hand still on the knot, and two of the women from the drying sheds stood on either side until it "
     "passed. I tied mine a little higher than the others. I cannot say why, and I have been thinking about {B}'s "
     "question all evening."),
    ("S", "", "A BOWL FOR THE ONE AHEAD",
     "At the evening meal the Elders set an empty bowl at the end of the table for the one who has gone ahead, as "
     "they do after every death, and tonight {B} was the one asked to carry it there. {B}'s hands shook so badly "
     "that the spoon rattled in the bowl all the way along the table. Nobody eats from that bowl, and it is cleared "
     "away with the rest. Afterwards {B} asked to be the one to wash it, and stood at the tub washing that one clean "
     "bowl for a long time while the rest of us dried the others. I think the custom is there to give the hands "
     "something to do. Tomorrow I'll find {B} work at the nets for the same reason."),
]

# ---------------------------------------------------------------------------
# grief.end.ok: B comes back to life a little, carries A on
# ---------------------------------------------------------------------------
POOLS["grief.end.ok"] = [
    ("*", "", "A SECOND BOWL, ON PURPOSE",
     "{B} ate a full bowl at supper today and asked for a second one, the first time since {A} died. {Cook} filled "
     "it to the top and put an extra piece of bread beside it. {A} used to kick {B} under the table for leaving "
     "food. {B} finished both bowls and wiped them clean with the bread. I nearly clapped."),
    ("*", "", "THE KNOT THAT DOES NOT SLIP",
     "{B} taught a kid to tie {A}'s knot today, the one that doesn't slip, without meaning to. The kid asked how to "
     "tie a pack shut so the straps stay put, and {B}'s fingers made the knot before {B_he} had thought about it: "
     "under, over, twice through. Then {B} stopped with the rope in both hands, because it was {A}'s knot, and the "
     "kid waited. After a moment {B} showed it again, slower, and the kid got it on the fourth try and pulled it "
     "tight. When the kid asked where the knot came from, {B} told the whole story of {A} teaching it, and a month "
     "ago I don't think {B} could have done that."),
    ("*", "", "{A}'S BREAD, THIRD TRY",
     "{B} baked {A}'s bread today, and on the third try it came out right. {A} used to bake on the days we came home "
     "with flour, and nobody had the recipe written down, so {B} spent the morning asking everyone what they "
     "remembered about it. The first loaf burned and the second didn't rise. The third came out soft inside, with a "
     "hard crust that cracked when you pressed it. {B} stood by the oven holding it in both hands and laughed, cried "
     "a little, and then laughed again. The camp ate it in four minutes. I got one slice, and it tasted the way it "
     "used to."),
    ("*", "", "HUMMING ON NIGHT WATCH",
     "{B} hummed through the whole night watch, the first sound {B} has made up on the wall since the burial. The "
     "guard on the next post leaned over to ask what the song was, and {B} said {B_he} didn't know, it was just "
     "stuck in {B_his} head, and kept humming until dawn. This morning {B} told me it doesn't hurt to breathe any "
     "more. When I wrote up the watch list tonight, {B} asked to be put on it."),
    ("*", "", "GARLIC ALONG THE FENCE",
     "{B} planted a row of garlic along the south fence today, using {A}'s dibber, the sharpened stick {A} carved "
     "for planting. Nobody thought the soil there was good enough, and {A} had been saying for weeks that it was. "
     "{B} dug out the stones first, a whole bucket of them, then mixed in ash from the cookfire the way {A} used to, "
     "and pushed the cloves in one by one. Half the camp came by to watch, and some of them made bets. If the garlic "
     "comes up, {A} was right all along and {B} wins four buttons from me."),
    ("*", "", "A DRY SOCK AND A HEEL OF BREAD",
     "{B} took in a frightened kid off the road today and did exactly what {A} once did for {B}: a dry sock, a heel "
     "of bread, and a push toward the stove. The kid had walked for two days on a blistered foot and wouldn't let "
     "anyone near it, but let {B} take the boot off. Nobody planned any of it. Afterwards {B} came and found me in "
     "the yard and said it felt like standing in {A}'s boots. {B} has asked to look after the kid until we find out "
     "where the kid's people are, and I said yes."),
    ("*", "", "{A}'S OLD CARD TRICK",
     "{B} sat down at the card table tonight for the first time since {A} died and won two hands with {A}'s old "
     "trick. The trick is a long, sad sigh at exactly the right moment, so everyone thinks your cards are bad. When "
     "it worked the second time somebody shouted, \"That's {A}'s!\" and {B} said, \"It was,\" and pulled in the "
     "winnings, two buttons and a bent nail. The whole table laughed. One of those buttons was mine, and I don't "
     "want it back."),
    ("*", "", "THE DRAWING OF THE DRAINS",
     "{B} finished {A}'s drawing of the drains under the market today. {A} had drawn half the tunnels in ink on a "
     "sheet of old wallpaper before {A_he} died, and left the western half blank, and nobody had touched it since. "
     "Over the last three days {B} walked the western tunnels with a lamp and a stick of charcoal and drew them in. "
     "{B}'s lines are shakier than {A}'s, but they go to the same places, and one of them leads to a dry room nobody "
     "knew about. It's pinned up in the storeroom now with both their handwriting on it, and I sent the scouts down "
     "that new tunnel this afternoon."),
    ("*", "", "THE WET DOG ON THE ROAD",
     "{B} laughed on the road home today, a real laugh, loud and helpless, and the whole squad stopped to stare. A "
     "stray dog ran out of a doorway and shook itself all over the lead scout, who was already soaked from the ditch "
     "and cursed at it until the dog licked the scout's face. {B} laughed until {B_he} had to lean on a wall. When "
     "{B} could breathe again, {B_he} wiped {B_his} eyes and said, \"{A} would have laughed harder.\" The dog followed "
     "us all the way back to {camp}, and we're keeping it. I wasn't on that walk, and I've heard the story four "
     "times tonight."),
    ("*", "", "THE ALL-CLEAR WHISTLE",
     "{B} whistled {A}'s all-clear from the wall this morning, the two notes {A} always used to tell the camp a "
     "patrol was home safe. Nobody had used it since {A} died. It came out a little flat. Then someone answered it "
     "from the woodshed, and someone else from the gate, until half the camp had whistled it back. Tonight, when our "
     "patrol came in, I whistled it myself."),
    ("*", "", "AS {A} USED TO SAY",
     "{B} said {A}'s name in the middle of a sentence today and kept going. We were cutting beans for supper, and "
     "{B} said, \"As {A} used to say, you cut toward the pot, not toward your thumb,\" and carried on cutting. {Cook} "
     "had to put the knife down and turn away for a moment. It's the first time since the burial that {B} has said "
     "the name without stopping, and I was there to hear it."),
    ("*", "", "OATS FOR THE GOAT",
     "{B} took over feeding the goat today, the job {A} did every morning with a handful of {A_his} own oats. Since "
     "the burial the goat has stood at the fence every dawn waiting for {A}. This morning {B} came instead, with a "
     "handful from {B_his} own bowl. The goat butted {B} hard in the leg, once, and then ate out of {B}'s hand. {B} "
     "has limped a little all day and smiled about it, and I'll take that."),
    ("*", "", "SLEEPING TILL NOON",
     "{B} slept through the whole night for the first time since the raid we lost, and woke up at noon. Somebody had "
     "pushed the next bunk a little closer in the night so {B} wouldn't wake up alone, tucked a blanket round "
     "{B_his} shoulders, and left a mug of tea on the floor by the pillow. {B} drank the tea cold and said it was "
     "the best thing {B_he} had tasted in weeks. I know who moved the bunk, and I'm keeping it to myself."),
    ("*", "", "THUMB BEHIND THE BLADE",
     "{B} taught a ten-year-old to whittle today, the way {A} used to: thumb behind the blade, cut away from the "
     "body, slowly. On the second try the kid cut a thumb anyway and didn't cry, and while {B} bandaged it, {B} "
     "heard {B_himself} say, \"{A} did that too.\" After that {B} kept talking about {A}, easily, the whittling and "
     "the jokes and the terrible singing, until the lamp burned low. Nobody had heard {B} talk about {A} for that "
     "long since the burial. I stayed up to listen, and I'm tired today, and glad of it."),
    ("*", "", "WAS LOVED",
     "{B} wrote a letter today to whoever might still be waiting for {A} somewhere, and sent it east with a trader. "
     "It was four lines on the back of a ration slip: that {A} lived with us, ate with us, made us laugh, and was "
     "loved. {A} used to talk about family who might still be alive near {A_from}, and {B} wanted someone there to "
     "know. The trader took it for a button and promised nothing. {B} knows it will probably never arrive and wrote "
     "it anyway. Afterwards {B} came and ate supper with the rest of us for the first time in a week."),
    ("*", "", "THE LONG WAY ROUND",
     "{B} made the squad take the long road home today, the careful way {A} always insisted on, and for once nobody "
     "argued. It added an hour to the walk. At the fork {B} said, \"Not through the underpass,\" and when the scout "
     "asked why, {B_he} said, \"Because {A} would have killed us.\" The scout laughed, and {B} laughed too, which none "
     "of us has heard in weeks. We got home tired and late with every sack and every person. I'm letting {B} pick "
     "the route home next time as well."),
    ("W", "", "THE PUP WITH THE BAD NAME",
     "{B} has taken over the pup {A} raised, and the two of them walked the stadium ring twice today. {A} gave that "
     "pup a ridiculous name that the whole kennel still laughs at, and it answers to nothing else. {B} went down at "
     "feeding time, got nipped on the thumb, knocked flat and licked, and then took the lead from the dog handler. "
     "The handler wants to give the pup a proper name now that {A} is gone. {B} said no, and I'm on {B}'s side."),
    ("W", "", "ISAAC SAID BETTER",
     "Isaac stopped in front of {B} at inspection this morning and said one word: \"Better.\" It was the first time "
     "since the funeral that {B} stood the line with clean boots, a clean rifle and a shave. Isaac looked at the "
     "boots, then at {B}'s face, said it, and moved on down the line. {B} hadn't known anyone was watching. All day "
     "{B} stood straighter, and at supper {B} told the story twice. Isaac doesn't hand out praise, and I'm glad this "
     "one went to {B}."),
    ("S", "", "THE MORNING PRAYER",
     "{B} led the morning prayer today, in the turn that used to be {A}'s. On the second line {B}'s voice cracked, "
     "but it held on the third, and after that the faithful answered together, loud and steady. When it was over an "
     "old Elder touched {B}'s cheek, over the scars, and said that Her Light hears {B}. {B} did not cry. Instead {B} "
     "went down to the landing to push the boats out, and I watched {B} eat a full breakfast afterwards."),
    ("S", "", "OARS WORN TO ANOTHER'S HANDS",
     "{B} has taken {A}'s place at the oars of the supply boat, and today the crew made the long crossing without "
     "losing a single sack. The oars are worn smooth where {A}'s hands held them, and at first they didn't fit {B}'s "
     "grip, so {B} came back from the early crossings with blisters torn open on both palms. By the fifth crossing "
     "those blisters had hardened. On the last stretch home the crew started the rowing hymn, and {B} joined in, a "
     "word behind the others. I heard {B} sing for the first time since we gave {A} to the sea."),
]

# ---------------------------------------------------------------------------
# grief.end.bad: B does not come back
# ---------------------------------------------------------------------------
POOLS["grief.end.bad"] = [
    ("*", "", "THE BOWL COMES BACK FULL",
     "{B} has hardly eaten in two weeks, and today {B_he} fainted in the food line. For days {B}'s bowl has gone "
     "back to {cook} as full as it came out. {Cook} tried serving {B} less in a smaller bowl, hoping it would look "
     "easier to finish, and that came back full too. {B}'s belt is two holes tighter than it was. Today {B} went "
     "down in the line face first and split {B_his} chin open on the edge of the table. {Medic} stitched it, and {B} "
     "drank half a cup of broth only because {Medic} wouldn't let go of the cup until it was done. We have little "
     "enough food as it is, and {B} is handing it back to the pot. Tomorrow I'm sitting next to {B} at every meal, "
     "and I'm not getting up until the bowl is empty."),
    ("*", "", "FIRST THROUGH EVERY DOOR",
     "Since the burial, {B} has run into every raid first and come home more badly hurt each time. {B_He} go{B_es} "
     "in without waiting for cover, as if being hurt would be a relief, and twice this week {B} went down and had to "
     "be dragged back to the trucks. The second time {B} came round with a gash across the forehead, and the first "
     "thing {B_he} did was curse the people who carried {B_him}. {Medic} put eleven stitches in it and asked {B} to "
     "sit out the next raid, and {B} refused. I'm keeping {B} at the trucks tomorrow whatever {B_he} say{B_s}, "
     "because next time nobody may get there in time."),
    ("*", "", "EVERYONE LOSES SOMEBODY",
     "{B} told a crying kid today that everyone loses somebody, so get up. The kid had fallen in the yard and "
     "skinned a knee and was sitting in the dirt howling the way kids do. {B} stood over the kid and said it flat "
     "and calm, and the whole yard went still. Then {B} walked off to the woodpile and split logs until dark. I "
     "picked the kid up myself. I'm more scared of how calm {B} sounded than I ever was of {B} shouting."),
    ("*", "", "YOU KNOW WHO",
     "{B} still won't let anyone say {A}'s name, and it's getting worse instead of better. When the name comes up, "
     "{B} gets up and walks out, even in the middle of a meal, so the rest of us have started saying you know who, "
     "which is worse. Last night a kid said {A}'s name at the fire without thinking, while telling the story of the "
     "time {A} fell into the latrine trench, and {B} said \"Don't\" so sharply that the kid burst into tears. Then {B} "
     "went to bed without eating and lay facing the wall. I think we need to say {A}'s name more, not less. I just "
     "don't know how to start without losing {B} as well."),
    ("*", "", "THE BUNK NOBODY CAN HAVE",
     "{B} still keeps {A}'s bunk exactly as {A} left it and sleeps on the floor beside it, and now we need that "
     "bunk. Six newcomers arrived this week, and two of them have been sleeping in the passage on a pile of sacks "
     "because every bed is full. When the storekeeper asked for {A}'s bunk, {B} stood in front of it with both arms "
     "crossed and said no, and said no again the next day. {A}'s spare shirt is still folded on the blanket, and {B} "
     "refolds it every morning. One of the two in the passage is a kid with a bad cough who coughs all night. I'm "
     "going to have to make {B} give up that bunk tomorrow, and I'm dreading it."),
    ("*", "", "THREE RAIDS WITHOUT TALKING",
     "{B} has gone out on three raids since the burial and hasn't spoken to anyone on any of them, not even to call "
     "for help. Before today's raid the squad leader asked whether {B} wanted to stay home, and {B} shrugged and "
     "said, \"Whatever's easiest.\" On the way back {Medic} noticed blood dripping off {B}'s fingers onto the truck "
     "floor and found a knife cut across the forearm that {B} had never mentioned. I'm not sending {B} out again "
     "until {B} talks to me."),
    ("*", "", "SPLIT KNUCKLES",
     "{B} is picking fights all over camp, small ones, over a place in the food line, a turn at the stove, a look. "
     "They never last, because the other person always backs away, so {B} ends up standing alone with fists up and "
     "nobody to hit. Then {B} punches the nearest wall instead. {Cook} keeps a roll of bandage by the pot now, and "
     "most of it has gone on {B}'s knuckles, which are split open on both hands. Half the camp eats with their backs "
     "to {B}. I'm putting {B} on the woodpile tomorrow with the heaviest axe we have, because those hands need "
     "something to hit that won't break them."),
    ("*", "", "THE KNIFE UNDER THE PILLOW",
     "{B} sleeps with a knife under the pillow now and wakes at every sound, and last night {B} nearly used it. "
     "Since {A} died, {B} has sharpened that same knife every evening until the edge is almost worn away. A little "
     "after midnight one of the kids got up for the bucket, and {B} came off the bunk with the knife out, shouting "
     "{A}'s name, and stopped a step away from the kid. The kid screamed loud enough to wake the whole hut. {B} sat "
     "on the floor shaking and couldn't tell us what the dream had been. I put the knife on the shelf by the door, "
     "and it was back under {B}'s pillow by morning. Tonight I'm sleeping in the next bunk, and I'm taking that "
     "knife again."),
    ("W", "", "ISAAC'S ORDER TO REST",
     "Isaac ordered {B} to rest today, and {B_he} {B_was} back on the wall before dark. Isaac came down to the east "
     "stand himself after {B} fell asleep standing up on watch two nights in a row, and told {B} to take three days "
     "off. {B} said rest was for the dead. Isaac said, \"Then take it for the living,\" and {B} saluted and walked "
     "straight back up the ladder. Since we buried the last of ours, {B} has stood four double shifts, and {B}'s "
     "hands shake so badly now that at supper a whole cup of water went down the front of the uniform. The officers "
     "call {B} a good soldier. I'll be sitting at the foot of that ladder tomorrow, and {B} will have to climb over "
     "me."),
    ("W", "", "THE QUIET SENTRY",
     "{B} has taken the night watch on the stadium roof night after night and has stopped answering the radio. The "
     "sentries on the next posts kept calling over to check, and when {B} went quiet for a full hour last night, "
     "they climbed up expecting the worst. They found {B} awake and dry-eyed, rifle across the knees, staring across "
     "the river toward the Scar side. When they asked if everything was all right, {B} said fine and turned back to "
     "the river. {B} hasn't slept a full night since the funeral and has lost so much weight that the belt is "
     "knotted now instead of buckled. The sergeant keeps putting {B} on nights because nobody else volunteers. "
     "Tomorrow I'm taking {B} off that roof and onto day patrols with me, and if {B} hates me for it, fine."),
    ("S", "", "THE ELDERS ASKED FOR WORDS",
     "{B} has been asked three times now to speak about {A} at evening prayer, and three times {B} has stood up, "
     "opened {B_his} mouth, and sat back down. After the third time the Elders stopped asking. {B} still comes to "
     "every prayer and kneels at the back on the bare floor, and when the rest of us say the Prophet's words, {B}'s "
     "lips do not move. Last night {B} left before the blessing, went down to the landing and sat in {A}'s boat "
     "until the tide lifted it off the sand. I am afraid {B} has stopped believing that Her Light holds {A}, and I "
     "am too much of a coward to ask."),
    ("S", "", "THE HAMMER GOES IN FIRST",
     "{B} goes through every breach first on the raids now, hammer already swinging, and today it nearly cost {B} an "
     "eye. The raid leader has told {B} three times to wait for the others, and three times {B} has said yes and "
     "gone in first anyway. Today a Wolf caught {B} across the face with a rifle butt, and {B_he} came home with the "
     "eyebrow split to the bone and the eye swollen shut, and {Medic} still cannot say whether it will see again. "
     "The faithful called {B} fearless at first. Now the older ones say that a blade which cuts the hand holding it "
     "is no use to anyone. We have already buried one of ours this month, and I will not bury {B} as well."),
]

# ---------------------------------------------------------------------------
# grief.kid: a child grieving A
# ---------------------------------------------------------------------------
POOLS["grief.kid"] = [
    ("*", "Bkid par", "{B} STOPPED ASKING",
     "{B} stopped asking at bedtime tonight whether {A} is coming back. For eight nights {B} asked, and every night "
     "the answer was no, a little softer each time, and on the ninth night the answer was only a hand on {B}'s hair. "
     "Tonight there was no question. {B} turned to face the wall and said, very quietly, \"Don't you go too.\" I'd "
     "rather have kept answering the question for another month. Tomorrow it's my night to sit up in the children's "
     "hut, and I'll be there early and stay awake, because I don't want {B} to wake up and find nobody there."),
    ("*", "Bkid par", "BETWEEN THE FLOUR SACKS",
     "We found {B} in the pantry today, curled up between the flour sacks with {A}'s scarf over {B_his} face. Nobody "
     "pulled {B} out. {Cook} sat on a barrel outside the door and peeled potatoes for an hour, slowly, and said "
     "loudly to nobody in particular that a person could stay in there as long as they liked, because there was "
     "plenty of room. When {B} came out at last, the scarf was folded small and tucked into a pocket. We'll need "
     "that flour by Friday, which is the only reason anybody would have gone in, and I'm glad nobody had to."),
    ("*", "Bkid par", "A DRAWING IN COAL",
     "{B} has drawn {A} on the bunkhouse wall with a lump of coal, huge, with the wrong number of fingers and a very "
     "happy face. Yesterday somebody went to scrub it off, because the walls are supposed to be kept clean, and a "
     "scout stood in front of it and wouldn't move. Since then the drawing has grown a house, a dog and a cooking "
     "pot, and half the camp has signed it in the corner. {B} sits under it after supper and adds things. I signed "
     "it too, and anyone who wants it scrubbed off can come and talk to me first."),
    ("*", "Bkid par", "BOOTS TOO BIG",
     "{B} wears {A}'s boots every day now, with rags stuffed in the toes, and clomps around the yard in them like a "
     "small giant. Nobody tells {B} they're too big. Today the cobbler cut a pair of insoles out of an old tyre and "
     "fitted them quietly, and {B} walked through the mud in them twice and said, with a proud, serious face, "
     "\"They're better.\" We needed that tyre for the cart, and the cart will have to wait until I find another on a "
     "raid."),
    ("*", "Bkid par", "COUNTING ON THE FENCE",
     "{B} climbed down from the fence tonight at the count of forty and walked in to supper without being called. "
     "For twenty nights {B} has climbed the fence at dusk and watched the road for {A}, counting to a hundred and "
     "then starting again, because in {B}'s game {A} is only late. We let {B} keep counting and brought supper out "
     "to the fence each night. Tonight {B} stopped at forty, came down, sat at the table with the others and ate "
     "everything. Something changed today, and I'm not going to ask {B} what. I'm just glad."),
    ("*", "Bkid sib", "FEET OVER THE EDGE",
     "{B} slept in the bottom bunk again tonight, because one of the scouts climbed into the top bunk and let both "
     "boots hang over the edge. {A} slept up there for as long as {B} can remember, and since {A} died {B} has "
     "refused to sleep under an empty bunk, so {B} has slept in the passage ever since, with a blanket over {B_his} "
     "head. The scout noticed and offered to take the top bunk for a few nights. {B} looked up, saw the boots and "
     "lay down without arguing. Maybe it's a fix, maybe it isn't, but it's a night's sleep. The scout is on early "
     "watch tomorrow, so I'll stand that watch."),
    ("*", "Bkid sib", "A KNOCK NOBODY ANSWERED",
     "Somebody finally knocked back to {B} today, and {B} sat down on the step and cried. {A} and {B} had a secret "
     "language of knocks, and for days {B} has gone around the camp knocking it on everything: the sentry box, the "
     "kitchen door, the dog kennel, the water barrel. Nobody answered, because nobody knew it. Then one of the old "
     "hands, who had been listening for days, knocked back the only reply anyone could guess, two short, three short "
     "and a long one, slow and not quite right. The old hand sat down on the step as well and knocked it again, and "
     "then again, until {B} stopped crying. I wish I'd learned those knocks while {A} was alive. I've been "
     "practising them on the water barrel when nobody is around."),
    ("*", "Bkid sib", "HIDE AND SEEK",
     "{B} played hide and seek with the other children today for the first time since {A} died, and went straight to "
     "every place {A} used to hide. When it was {B}'s turn to seek, {B} didn't count or look anywhere else: first "
     "under the porch, then the woodpile, then behind the water barrel, all of {A}'s old spots. {B} stood behind the "
     "barrel for a long time. One by one the other children came out of their hiding places and stood around in a "
     "half circle, and the oldest asked if {B} wanted to hide this time instead. {B} said yes, and hid so well that "
     "it took everyone until supper to find {B_him}. The game went on until dark, and none of the grown-ups called "
     "it off, me included. The chores didn't get done, so tomorrow I'll do the children's share myself."),
    ("*", "Bkid sib", "TWO HEAPS",
     "{B} sorted {A}'s things into two heaps on the bunkroom floor today, one for {A} and one for {B}, and gave {A} "
     "nearly all of it. The sorting was very careful and very fair, but {B} kept moving things across, until {A}'s "
     "heap had everything except a pair of socks. Then {B} carried that heap outside and lined it all up along the "
     "fence post where the morning light hits first, so that {A} could find it. Nobody has touched it. Nobody will "
     "while I have any say in it, and on this I do."),
    ("*", "Bkid", "THE GOOD CHILD",
     "{B} broke a bowl on purpose tonight and cried for the first time since the burial, and {cook} made it happen. "
     "For a week {B} has done every chore without being asked: bunks made, water hauled, floors swept, no noise at "
     "night and never a complaint. The grown-ups have seen children go quiet and good like that before, and we were "
     "all worried. At supper {cook} dropped a bowl on the floor in front of {B} on purpose, left the pieces lying "
     "there and said that {B} was allowed to make a mess too. {B} stared at the pieces, then picked up a second "
     "bowl, threw it at the wall and burst into tears. {Cook} held on to {B} for a long time. We are short two bowls "
     "now, and I'd break ten more to see that again."),
    ("*", "Bkid", "STONES IN THE POCKETS",
     "{B} has been carrying stones in both pockets all week, because a child from the next hut said the dead like "
     "heavy things. By the end of the week {B}'s trousers were hanging around the knees. Today one of the scouts sat "
     "down with {B}, took the stones out one at a time and set them in a line along the wall, and said they could "
     "stay there, where {A} would see them better than in a pocket. {B} thought about it for a long time and agreed. "
     "I've told everyone that nobody moves those stones, and tomorrow I'll talk to the child from the next hut, "
     "gently."),
    ("*", "Bkid", "DEAD",
     "{B} told one of the little ones today that {A} is dead, plainly, in one word. The little one had asked where "
     "{A} had gone, and {B} said \"Dead,\" and the little one nodded and went back to digging in the dirt. {B} stood "
     "there surprised at how easy it was to say, and then more surprised that saying it didn't make anything "
     "lighter. Later {cook} found {B} sitting behind the pen with both arms wrapped around {B_his} knees and sat "
     "down on the ground alongside until supper. I watched from the shed and didn't go out, and I'm not proud of "
     "that. I think today was the start of it and not the end, so tomorrow I'm going out there myself and sitting "
     "behind that pen until {B} wants to talk."),
]

# ---------------------------------------------------------------------------
# mem.map: the clan raids the map where A died (nobody bound to A is alive); C remembers
# ---------------------------------------------------------------------------
POOLS["mem.map"] = [
    ("*", "C", "TELLING THE NEW ONES ABOUT {A}",
     "On the way into {site0} after the raid today, {C} told the two newest of us who {A} had been, because that is "
     "where {A} died and they had only heard the name. {C} told it in order and without decoration: what {A} "
     "carried, that {A} came from {A_from}, and the stupid joke {A} made on the morning of that raid. The new ones "
     "listened politely, the way you listen to a story about a stranger. Then at the doorway {C} stopped walking, "
     "and both of them stopped too without being told. They have the facts now, and the rest will come if they stay "
     "long enough to lose someone. I hope they never have to."),
    ("*", "C", "SIXTY SECONDS",
     "Today's raid took us back to {site0}, where {A} died, and once it was over {C} asked the rest of us to wait "
     "outside for a minute. {C} went in alone and stood on the spot where it happened, with {C_his} hands pressed "
     "flat against {C_his} legs like someone waiting to be called, and I counted sixty seconds on my watch before "
     "{C} came out. Then {C} picked up the nearest crate and carried it to the trucks without stopping, even though "
     "it was a crate for two people and everyone could see {C_his} arms shaking. Two of the squad took their caps "
     "off while {C} was inside, and nobody had told them to. I timed it because I didn't know what else to do, and "
     "that's the part of today I'm ashamed of."),
    ("*", "C", "THE WRONG SPOT",
     "After today's raid {C} walked us to the place where {A} died, and it was the wrong place. {C} stopped twenty "
     "paces short of {site0} and said \"here\", and one of the older scouts had to point out that it was further on. "
     "{C} went pale and walked the last twenty paces with {C_his} jaw clenched, as if {A} had been moved while we "
     "weren't looking. It bothered {C} all the way home, because if {C} can lose the place, {C} can lose other "
     "things too, like the sound of {A_his} voice. I'd have walked to the wrong place too, and I haven't told {C} "
     "that."),
    ("*", "C", "THE PLACE WAS SMALLER",
     "{C} asked to be on today's raid crew because we were going back near {site0}, where {A} died, and {C} had "
     "never seen the place. When the fighting was over {C} walked once around the spot, slowly, and pressed a palm "
     "against the ground where {A} fell. Then {C} told me it was smaller than {C} had pictured it, and slept on the "
     "truck all the way home with {C_his} mouth open. I almost said no to {C} this morning, and I'm glad I didn't."),
    ("*", "C", "A GREY PATCH",
     "The stain where {A} died at {site0} has faded to a grey patch, and after today's raid {C} stood next to it "
     "with both hands in {C_his} pockets until the trucks were loaded. A new scout who joined after {A} was gone "
     "asked what it was. {C} said \"{A}, a friend of ours,\" and then spent a quarter of an hour telling the scout how "
     "{A} used to steal the last potato from the pot and blame whoever was standing nearest. The scout laughed in "
     "the right places. I think {C} needed to tell it to somebody who didn't already know, so tomorrow I'm putting "
     "the two of them on the same watch."),
    ("*", "C", "ONE CIGARETTE, SAVED",
     "{C} had been saving one of {A}'s cigarettes for the day a raid took us back to {map0}, and today was that day. "
     "When the fighting was over and we were loading the trucks, {C} walked to {site0}, where {A} died, and needed "
     "three tries to light it because {C_his} hands were shaking. {C} doesn't smoke. {C_He} held it pinched at the "
     "very end the way {A} always did, took two pulls, coughed until {C_his} eyes ran, and stubbed it out carefully "
     "on the ground. A young scout asked whether {A} had been a good friend, and {C} said {A} had been a terrible "
     "influence, and then laughed for the first time in days. I stood with them until the smell was gone, and then I "
     "made everyone hurry, because I wanted us home before dark."),
    ("*", "C", "THE BEST LIGHT IN THE PLACE",
     "Today's raid took us back to where {A} died, and afterwards {C} sat by the window at {site0} for an hour. {A} "
     "used to say the best light anywhere came through that window late in the afternoon, so {C} cleaned {C_his} "
     "knife there while we loaded up, and told two of the younger ones a story about {A}. Nobody hurried {C}, and "
     "I'm glad I didn't."),
    ("*", "C", "NOT ALONE, IN PENCIL",
     "Today's raid took us to {map0}, so {C} carried the squad's hand-drawn plan of the place, and {A}'s handwriting "
     "is still on it. Next to {site0} there is a small cross and the words \"not alone\", which {A} added after a bad "
     "scare there long before {A_he} died in that same spot. {C} has always meant to rub the note out. Tonight {C} "
     "sat at the mess table and went over the cross and both words in fresh pencil, pressing so hard that the lead "
     "snapped twice, so that whoever carries the plan next will be able to read them. I've moved the plan from the "
     "squad bag to the stores, because it's the last thing we have in {A_his} handwriting and I won't have it lost "
     "in a raid."),
    ("*", "C", "{C} CHECKED IT FIRST",
     "Our way out of today's raid ran past {site0}, and {C} made the whole squad wait while {C} went through first, "
     "testing the ground with a boot and checking every corner. {A} died at {site0}, and on that day {A} went "
     "through fast without checking anything, with {C} a few steps behind. Today {C} did all the checking {A} "
     "skipped, and it cost us ten minutes we didn't really have. Nobody complained, and I'd have waited an hour if "
     "{C} needed it."),
    ("*", "C", "{A}'S TUNE",
     "One of the recruits started whistling near {site0} while we loaded the trucks after today's raid, and {C} "
     "snapped at the recruit to stop. Then {C} clapped a hand over {C_his} own mouth, because it was the tune {A} "
     "always whistled, and the recruit had no way of knowing that {A} died right there. The recruit went red and "
     "started to apologise. {C} shook {C_his} head and said to keep going, so the recruit whistled it all the way "
     "back to the trucks, badly, while {C} walked behind with {C_his} eyes on the ground. Tonight I asked the "
     "recruit to teach me the tune, because {C} won't be able to whistle it for a long time, and somebody should "
     "keep it."),
    ("*", "C", "SWEEPING A CLEAN FLOOR",
     "{C} swept the ground at {site0}, where {A} died, after today's raid, using a dead branch because we hadn't "
     "brought a broom. Nothing there needed sweeping. It took ten minutes, and the squad stood around holding their "
     "weapons and pretending there was a reason to wait, because nobody wanted to be the one to call {C} back. When "
     "the dust settled, {C} pulled off a glove, laid {C_his} palm flat on the cleared patch, and then walked to the "
     "trucks without looking back. A year ago I'd have called it foolish. Today I held the trucks for those ten "
     "minutes, and I would hold them again."),
    ("*", "C", "A SENTENCE LEFT OPEN",
     "At {site0} today {C} started to tell the new ones what {A} said just before {A_he} died there, and stopped in "
     "the middle of the sentence. {C} shook {C_his} head, picked up {C_his} pack and walked outside, and the new "
     "ones looked at me. I don't know the end of that sentence either, because {C} was the only one with {A}. I'm "
     "not going to ask until {C} wants to tell me."),
    ("*", "C", "{A}'S KNIFE ON {C}'S BELT",
     "Today's raid was at {map0}, where {A} died, and {C} wore {A}'s old knife on {C_his} belt the whole day without "
     "once drawing it. When we got back {C} cleaned and oiled it anyway and put it back in the box under {C_his} "
     "bunk. I asked whether {C} wanted to sit out {map0} next time, and {C} said no, because then nobody would go "
     "there for {A}."),
    ("*", "C", "A COMPLAINT FROM THE DOOR",
     "{C} looked around {site0} after today's raid, at the place where {A} died, and said {A} would have hated it "
     "there, because {A} complained about every dirty place we ever searched, from the moment {A_he} walked in until "
     "{A_he} walked out. Then {C} kicked a loose stone across the ground, hard, and said the complaining was what "
     "{C} missed most. I miss it too, and I told {C} so on the way home."),
    ("*", "C", "{C} AND THE STONE IN THE BOOT",
     "{C} sat down on a crate at {site0} after the raid today, took off a boot to shake out a stone, and then sat "
     "there holding the boot long after the stone was out. That is the room where {A} died, and {C} was with {A} at "
     "the end. The new ones waited in the doorway, because they could see something was wrong and didn't know what. "
     "I told them quietly who {A} was and what happened there, so {C} would not have to. Then {C} put the boot back "
     "on and we went home. Tomorrow I'm going to sit down with the new ones and tell them about every one of our "
     "dead, so {C} never has to do it in a doorway."),
    ("*", "C", "THE STAIRS {C} COULDN'T CLIMB",
     "Today we went back to {map0} for the first time since {A} died there, and {C} could not make {C_himself} go up "
     "the stairs where it happened. {C} asked one of the new recruits to check them instead, and when the recruit "
     "asked why, {C} only said \"I can't.\" The recruit went up, and {C} stood at the bottom with one gloved hand on "
     "the rail and let out a breath so long and hard that I heard it from across the street. The stairs were fine. "
     "Afterwards I asked the recruit not to tell the others, and the recruit said that would be easy, because nobody "
     "would believe {C} was ever afraid of anything. I've known {C} longer than anyone here, and I didn't know it "
     "either until today."),
    ("*", "C", "A COIN IN THE CRACK",
     "{C} pushed an old copper coin into a crack between two boards at {site0} today, the place where {A} died. The "
     "coin is worn so smooth that the face is gone, and {A} gave it to {C} to settle a bet. {C} told me it was not "
     "for luck, only so that something of {A}'s would stay where {A} was last alive. I never knew about the bet, and "
     "now I can't ask {A} what it was."),
    ("*", "C", "HOW {A} DIED, IN FOUR SENTENCES",
     "One of the youngest in the crew asked {C} today how {A} died, while we waited at {site0} after the raid, "
     "because that is where it happened. {C} told it plainly, in four sentences, without looking away from the kid. "
     "Then {C} said thank you, because nobody had asked about {A} in weeks. I should have been the one asking."),
    ("*", "C", "NOBODY CLAIMED IT",
     "{C} carried {A_item} on today's raid to {map0}, because nobody in camp has claimed it since {A} died at "
     "{site0}, and {C} didn't want it lying in a drawer. Once the raid was over, {C} took it to {site0} and stood "
     "there turning it over in both hands, and then put it back in {C_his} pocket instead of leaving it. One of the "
     "newer raiders asked whether it was lucky. {C} said no, {A} had it in {A_his} pocket every day for years and it "
     "still didn't keep {A} alive. I'm writing down whose it was, because in a month the new ones will think it "
     "always belonged to {C}."),
    ("W", "C", "{A}'S NAME LOW ON THE WALL",
     "Today's raid took us back to {map0}, and afterwards {C} walked over to {site0} with a stub of chalk and wrote "
     "{A}'s name and the day {A} died on the wall, small, at knee height. {C} wrote it low on purpose, because the "
     "Scars scrub out anything of ours they can see, and {C} wants it still there the next time we come. It took "
     "three tries to get the letters straight, because {C_his} hand would not stop shaking, and the sergeant kept "
     "the trucks waiting until it was done, which the sergeant never does. The quartermaster keeps a roll of our "
     "dead in the armoury, but {C} says a line in a book is not the same as a place. I didn't argue, and the next "
     "time we go to {map0} I'm going to check that it's still there."),
    ("W", "C", "TWO CLICKS FOR HOME",
     "{C} sent {A}'s old signal over the squad radio at {site0} today, where {A} died. {A} used to key the radio "
     "twice at the end of every patrol, two sharp clicks that meant \"coming home\", and the whole post knew the "
     "sound. When the raid was over and the others were loading the trucks, {C} stood at {site0} with the radio, "
     "switched to {A}'s old channel and keyed it twice. Then {C} waited a full minute, as if somebody might answer, "
     "and keyed it twice more. I was close enough to hear both, and I'm not going to tell {C} that I did. Tonight I "
     "asked the quartermaster to keep that channel clear for a few days, and the quartermaster agreed without asking "
     "why, which I didn't expect."),
    ("W", "C", "{C} SCRAPED IT OFF",
     "The Scars have painted one of their marks on the wall at {site0}, right above the place where {A} died, and "
     "after today's raid {C} scraped it off. {C} did it with the flat of a knife, slowly, until there was nothing "
     "left but bare wall and a pile of grey flakes around {C_his} boots. The sergeant told {C} twice that the trucks "
     "were leaving, and {C} kept scraping until the last of it was gone. The quartermaster wants every mark we leave "
     "at a raid site written in the log, so I wrote it down as damage to Scar markings. It isn't the right word for "
     "what {C} did, and I don't give a damn."),
    ("S", "C", "FOREHEAD, LIPS, CHEST",
     "After today's raid the squad stopped in a line at {site0}, where {A} died, and one by one they touched "
     "forehead, lips and chest, as the faithful do for those who have walked ahead into Her Light. {C} came last and "
     "slowest, and when {C_his} hand reached {C_his} chest it stayed there, pressed flat, while {C_his} lips kept "
     "moving long after the rest of us had finished. {C} and {A} mended nets side by side for nine years, and {C} "
     "has not set foot in the drying sheds since {A} died. I asked {C} to come with me to the sheds tomorrow, and "
     "{C} said yes, which is more than {C} has said to anyone in days."),
    ("S", "C", "A PRAYER NOT IN THE BOOK",
     "{C} said {A}'s own prayer at {site0} today, where {A} died, the one that is not in any of our books, because "
     "{A} said it every night from the next mat. {C_He} got two words wrong, and the others, who had never heard it, "
     "answered \"So be it\" at the end. On the way to the boats {C} wept and let one of the young ones hold {C_his} "
     "arm. Next time we are there, I will ask {C} to teach me the words."),
    ("S", "C", "THE BOW ON THE SILL",
     "Today's raid took us back to {site0}, where {A} died, and afterwards {C} laid {C_his} bow across the sill "
     "there for the time of one slow breath, as we do to tell the dead the fight goes on. The scout beside {C} did "
     "the same with a machete, and then the others, one after another, until the whole sill was lined with blades "
     "and bows. {C} was the one who carried {A} out of that place, and had not been back since. On the way to the "
     "boats {C} walked at the back and kept touching the string of the bow. I was proud of all of them, and I will "
     "say so at the evening meal."),
]

# ===========================================================================
# SEEKERS: A is the newcomer, Q the person A is looking for (not in camp)
# ===========================================================================

# ---------------------------------------------------------------------------
# seek.arrive
# ---------------------------------------------------------------------------
POOLS["seek.arrive"] = [
    ("*", "", "A PHOTOGRAPH WORN SOFT",
     "{A} came in at dusk with {A_item}, a pack with one strap and a photograph of {A_his} {Q_rel}, {Q}, worn soft "
     "along the folds. In the picture {Q} is squinting into the sun beside a lake. {A} showed it to the gate guard, "
     "then to {cook}, then to everyone in the supper line one by one, and by the time {A} sat down to eat, it had "
     "been round the whole camp. Nobody had seen {Q}. One of the kids asked if {A} could draw {Q} the way {Q_he} "
     "would look now, older, and {A} didn't know how. Tomorrow I'm asking the kid who draws best to try, with {A} "
     "sitting alongside to describe {Q}."),
    ("*", "", "CHALK ON THE GATEPOST",
     "{A} joined us today and chalked {A_his} {Q_rel}'s name on the gatepost, small, with LOOKING FOR above it and "
     "{A_from} written underneath. One of the scouts rubbed it off by mistake, thinking it was an old patrol mark, "
     "and {A} chalked it up again. It happened three more times before the scout asked what it was. Then the scout "
     "picked up the chalk and added a line underneath: SEEN? ASK AT THE KITCHEN. I'm leaving a pencil and paper in "
     "the kitchen tomorrow, in case anybody does."),
    ("*", "", "ELEVEN CROSSED-OUT PLACES",
     "{A} unrolled a strip of cloth by the fire tonight with eleven place names stitched along it, each one crossed "
     "out in black thread, and a twelfth that isn't. Those are the camps {A} has passed through in the search for "
     "{A_his} {Q_rel}, {Q}, and the twelfth is ours. {A} asked us very quietly to say anything we knew, and then sat "
     "with the needle in {A_his} hand. We went round the whole fire, every one of us, and nobody knew anything. I "
     "hate that the twelfth name is ours, because I know how little we have to give {A}."),
    ("*", "", "THE BIGGER PORTION",
     "{A} came in last night and asked for nothing, and at breakfast {A_he} told {cook} that {A_he} had been looking "
     "for {A_his} {Q_rel}, {Q}, for two years. {Cook} put the ladle down, said \"Two years\" once, and filled {A}'s "
     "bowl to the rim. {A} ate half of it and wrapped the rest in a rag to carry, out of two years' habit on the "
     "road, and {cook} had to say twice that there would be supper tonight too before {A} would eat the rest. That "
     "full bowl came out of {cook}'s own share, because the last raid came home short. I'd have given {A} more if I "
     "had brought back anything to give."),
    ("*", "", "FORTY PEOPLE, FOUR QUESTIONS",
     "{A} sat on a crate at the gate all day and asked everybody who came through the same four questions about {Q}, "
     "in the same order, in case one of them had seen {Q} and only a certain question would bring it back. Forty "
     "people by evening. The forty-first was {cook}, with a bowl, because {A} had not eaten since dawn. Tomorrow "
     "I'll sit at the gate for an hour myself so {A} can eat."),
    ("*", "", "A NAME IN PENCIL",
     "{A} writes {Q}'s name in pencil on the inside of {A_his} wrist every morning, because sweat takes it off by "
     "night and {A} does not want to go a single day without it. You see it whenever {A} reaches for a bowl. "
     "Yesterday the pencil ran out, and {A} whittled the stub with a knife until there was nothing left to hold, "
     "then came and asked to borrow mine. I gave {A} the whole pencil."),
    ("*", "", "THE BOOK OF NAMES AND NOS",
     "{A} carries a small book with every name {A_he} {A_has} met on the road and what each one said about {Q}. Most "
     "of the pages say no. Two say maybe. One says, in a different hand, \"a woman at the Tacoma bridge thought so.\" "
     "Tonight {A} read the whole book aloud at the fire, flat, one name at a time, and when it was done asked if "
     "anyone could add another. Four people could, and I wrote their names in for {A}, because {A_his} hands were "
     "shaking too badly to hold the pencil. The last page is full now, so I've given {A} the back pages of this "
     "journal."),
    ("*", "", "THE PLAINEST DEAL",
     "{A} made us a plain offer tonight: {A_he} will work the walls, haul water and go out on any raid we send "
     "{A_him} on, and in return we tell {A_him} the minute anyone hears the name {Q}. {Q} is {A}'s {Q_rel}, and they "
     "lost each other the night the camp they lived in was overrun, two years ago. {leader} agreed on the spot. {A} "
     "went round the table afterwards and shook every hand, mine twice, as if {A_he} {A_was} afraid somebody would "
     "take the deal back. I said yes for all of us, and I'll be the one who has to tell {A} if that name ever comes "
     "back with bad news."),
    ("*", "", "BOOTS ON IN BED",
     "{A} joined us today and went to bed tonight with {A_his} boots still on. {A_He} sleep{A_s} with one hand under "
     "the pillow, on a folded letter from {A_his} {Q_rel}, {Q}, three years old and soft at the creases. When I "
     "asked about the boots, {A} said \"In case,\" and nothing more. Before lights out I told {A} that if anyone comes "
     "to the gate asking for {A_him}, the watch will wake {A_him} up, boots or not."),
    ("*", "", "WHAT THE GUARD ASKED",
     "{A} gave the guard a name, a place and a reason, and the reason was another name: {Q}. \"Lots of people have a "
     "reason like that,\" the guard said, not unkindly. \"Mine is different,\" {A} said, and stood there without "
     "blinking until the guard opened the gate. At the end of the shift the guard went looking for {A} to ask what "
     "{Q} looks like. That guard turned three people away last week, and I'm glad {A} wasn't the fourth."),
    ("*", "", "FOUR PINS AND RED THREAD",
     "{A} joined us today and spread a hand-drawn chart of the district across the common room table, with four "
     "pins, red thread between them and a circle round the stretch of river where a trader last saw someone who "
     "might be {A_his} {Q_rel}, {Q}. That sighting is three months old, and {A} said it was probably nothing, but "
     "nothing is all {A_he} {A_has} had for two years. After supper one of our scouts looked at the circle and said "
     "our patrols pass within a mile of it. {A} pushed in a fifth pin where the scout pointed. Tomorrow I'm sending "
     "{A} out with that patrol."),
    ("*", "", "THREE STONES AND AN ARROW",
     "For two years {A} has left the same sign on the road for {Q}: three stones, a scratched arrow and the word "
     "\"here\". At our gate {A} cut it into a post, with the name of our camp underneath, so {Q} would know where to "
     "come. The sentry watched with folded arms. \"That'll bring all kinds,\" the sentry said. \"It's meant to,\" said "
     "{A}. The sentry is right that it tells everyone on the road where we are, and I let it stay."),
    ("*", "", "COME BACK TOMORROW",
     "{A} has gone to the oldest hand in camp every day for a week, because the old always know who comes and goes, "
     "and on the first day {A} described {Q} in detail: the walk, the chipped front tooth, the way {Q_he} laughed "
     "with a hand over {Q_his} mouth. The old hand said, \"Come back tomorrow. I'll have remembered.\" {A} has gone "
     "back every morning since with a cup of hot water and sat on the step until the old hand woke up. The old "
     "hand's memory is going, and everybody in camp knows it except {A}. Nobody has had the heart to say it. "
     "Tomorrow I'll tell {A} myself, before {A} gives that step another week."),
    ("*", "", "THE LAUGH BEHIND A HAND",
     "{A} heard a scout laugh at the fire tonight and went white, because the scout laughs the way {Q} does, behind "
     "one hand. {A} stood up, sat back down and apologised. \"It's only that {Q} does that,\" {A} said. The scout "
     "asked if {A_he} meant did, and {A} said \"does\" again and walked out to the fence. I followed and stood a "
     "little way off until {A} came back in, because I didn't want {A_him} out there alone tonight."),
    ("*", "", "AWAKE ON THE WALL",
     "{A} put in for night watch on {A_his} first night here and hasn't stopped, because from the wall you can see "
     "the road for a mile, and {Q} might be on it. At dawn the sentry found {A} still on the wall, wide awake, with "
     "the lantern burning, which shows anyone on the road exactly where our post is. \"Just in case,\" {A} said. This "
     "afternoon {A} fell asleep standing up at the water trough. I'm taking {A} off the night watch for two days, "
     "and if {A} argues I'll hide the lantern."),
    ("*", "", "TWO CUPS ON THE HOOK",
     "{A} joined us today with a pack that holds two of everything: two cups, two spoons and two pairs of spare "
     "socks, one pair small and one pair big, the size {A_his} {Q_rel}, {Q}, would be by now. When somebody at the "
     "gate laughed at the second cup, {A} said it was hope, then thought about it and said it might be stupidity. "
     "Nobody laughed after that. {Cook} found a spare hook in the kitchen and hung the second cup on it, next to "
     "{A}'s. There are two cups on that hook now, and nobody in this camp is going to touch the second one."),
    ("W", "", "THE DRAWER MARKED ASKED AFTER",
     "{A} joined us today and told the clerk at the FOB gate that {A_he} had come to find {A_his} {Q_rel}, {Q}. They "
     "lost each other when the quarantine zone fell, and {A} has walked through every settlement between there and "
     "here asking the same question. The clerk wrote {Q}'s name on a card and dropped it into a drawer labelled "
     "ASKED AFTER. {A} asked to see the drawer, and the clerk pulled it all the way out: it was packed so tight with "
     "cards that they had to be pressed down to shut it. {A_He} stood there reading names for an hour, card by card, "
     "until the clerk needed the drawer back to lock up. I walked {A} to the bunks afterwards, and {A} asked me how "
     "many of the names in that drawer had ever been found. I said I didn't know, which was the truth, and {A} "
     "thanked me for not making a number up."),
    ("W", "", "A SCRAP OF CLOTH FOR THE DOGS",
     "{A} brought the kennel master a scrap of {Q}'s shirt today, sealed in plastic, and asked if a dog could follow "
     "it. The kennel master said that after this long it wasn't likely, but let {A} try anyway, because {A} had "
     "carried that scrap across half the state without opening the bag once so the smell would keep. {A} held the "
     "bag out with both hands, and they were shaking so badly that the kennel master had to take it and open it. The "
     "old tracking dog went over the cloth for a long time, very serious, then looked up and sneezed. {A} thanked "
     "the dog with a hand on its head, and the handlers laughed, and {A} laughed with them. It's the first time I've "
     "seen {A} laugh since {A_he} came through the gate, and I wanted to give the dog my supper for it."),
    ("S", "", "A PLACE AT THE FIRE",
     "{A} knelt before the Elders tonight and asked, as anyone who comes to us may, for a place at the fire and a "
     "blessing on the search for {A_his} {Q_rel}, {Q}. The Elders answered that the Prophet's door is open to all "
     "who come, and that nobody who is sought is lost, only late. {A} bowed so low that {A_his} forehead touched the "
     "floor of the hall and stayed there a long moment. It was the first thing in two years that sounded like an "
     "answer to {A_him}. I don't know whether the Elders are right. I prayed for {Q} with {A} tonight anyway."),
    ("S", "", "THREE NOTES ACROSS THE WATER",
     "{A} came to the village today, and since the boat landed {A_he} {A_has} been whistling three notes that only "
     "{A_his} {Q_rel}, {Q}, would know. They made up the call as children on this coast, before the outbreak, and "
     "used it to find each other on the shore. {A} whistled it at the landing, from the drying sheds and from the "
     "sea wall at dusk until the Elders rang the bell. Then a bird answered from across the water in three notes, "
     "almost the same ones. {A} stood without moving until it called again, and then came in and ate supper with "
     "{A_his} eyes on the door. I'll walk the shore with {A} tomorrow, in case it was more than a bird."),
]

# ---------------------------------------------------------------------------
# seek.ask
# ---------------------------------------------------------------------------
POOLS["seek.ask"] = [
    ("*", "", "THE PHOTOGRAPH PASSED DOWN THE TABLE",
     "{A} put the only photograph of {Q} on the supper table tonight and asked everybody to look at it properly "
     "before passing it on. It shows {Q} laughing in a doorway about a year before the two of them were separated, "
     "and the corners have gone soft from being carried. Most of the crew shook their heads after a few seconds. One "
     "raider turned it over, read the date {A} had written on the back, and said that was the month the market on "
     "the old bridge opened, and that the raider had traded there almost every day back then. The raider could not "
     "place the face but asked to keep the photograph overnight to think about it. {A} said yes and then checked "
     "that raider's bunk twice before going to sleep. If nothing comes back by breakfast, I'll be the one who walks "
     "the photograph back to {A}."),
    ("*", "", "FOUR DETAILS",
     "{A} has cut {Q} down to four details that can be said in under ten seconds, because strangers on the road stop "
     "listening after that: left-handed, the tip of one finger missing, an eyebrow split by an old cut that healed "
     "white, and humming off key when scared. At supper {A} tested us on them one by one until everyone could say "
     "them without stopping. Half the crew now looks at a stranger's hands before the face. I caught myself doing it "
     "to our own people at breakfast."),
    ("*", "", "DID YOU PASS ANYONE ALONE",
     "{A} puts the same question to everybody who comes back through the gate: \"Did you pass anyone alone?\" {A} is "
     "hoping that one day the answer will be yes, and the person alone on the road will be the one {A_he} {A_is} "
     "looking for. The question comes out in the same flat voice each time. People answer it honestly, and with less "
     "ease each time. After the ninth no today, a scout sat down beside {A} and handed over a cup of the hot drink "
     "we call coffee, which isn't coffee. I was the tenth to come back, and I made sure I had something to tell {A} "
     "before I reached the gate."),
    ("*", "", "SECOND ON THE LIST",
     "{A} cornered me this morning and asked for my crew to go to a ford two valleys over tomorrow, because a trader "
     "had mentioned someone like {Q} there. I told {A} the ford is forty miles off and that Stalkers have nested in "
     "the mill beside it. \"I know,\" {A} said. {A} had clearly been awake all night: the trader's words were written "
     "on the back of {A_his} hand, and {A_he} had already packed a bag. I looked at {A}'s face for a long minute and "
     "said I'd put it on the list, third. Then, because that wasn't enough, I said second, and now I have to find "
     "the people to send."),
    ("*", "", "A PAPER FOR THE RAID",
     "{A} has been giving a folded paper to every raider before we go out, and today I finally read mine. It has "
     "{Q}'s name at the top and {A}'s name under it, then three lines: that {A} is alive, where {A} sleeps here, and "
     "that {A} will come to any place {Q} names. {A} copies it out by hand every night, one for each of us, because "
     "paper gets wet and torn and bloody on the road. We are meant to hand it to anybody who fits {A}'s description "
     "of {Q}. Nobody has handed one over yet, but nobody has thrown one away either, and mine was still folded in my "
     "boot after three raids. I'm going to keep carrying it."),
    ("*", "", "LOOK AT THE DEAD",
     "{A} asked the whole crew at supper tonight to look at the dead we pass on the way home from raids and to "
     "report what we see: a pack, a ring, a coat the colour of {Q}'s, which is dark green with brass buttons. "
     "Several of the raiders looked down at their bowls, because it is a hard thing to ask of people who already see "
     "too much of that. {A} knew it, said so, and asked anyway. \"I would rather know than keep walking past,\" {A} "
     "said. I said yes for all of us before anybody else could answer, and I hope I'm never the one who brings {A} "
     "the buttons."),
    ("*", "", "THE BOARD OF RUMOURS",
     "{A} pinned {Q}'s picture to the board in the common room a week ago, with a pencil tied on a string, and "
     "tonight there were twenty-three notes around it. People write whatever they have heard: \"not at the dam\", "
     "\"maybe the south bridge\", \"someone like that at the fish market\", and most of them are unsigned. {A} reads "
     "every note before sleeping and copies them into a notebook in the order they arrived, with the day beside each "
     "one. Most of them are wrong, and two of them say opposite things about the same day. I'd still rather {A} had "
     "a wall full of wrong guesses than an empty one, and tonight I added one of my own."),
    ("*", "", "A RING FROM A DEAD HAND",
     "One of my raiders came back today with a ring taken off a dead hand on the road and held it out to {A}, "
     "because {A} had asked us to bring back anything that could have been {Q}'s. {A} turned it over in the "
     "lamplight, twice, three times. \"No,\" {A} said. \"Not {Q}'s.\" The raider let out a breath. {A} said no again, "
     "softer, and gave the ring back. I'm glad it wasn't, and I'm angry at myself for being glad, because it means "
     "{A} still knows nothing."),
    ("*", "", "NINE HUNDRED AND THREE",
     "It has been nine hundred and three days since {A} last saw {Q}, and {A} said the number out loud at breakfast "
     "this morning, as {A} does every morning. The first few times, the crew looked away. Today two raiders said it "
     "before {A} could, and one of them got it wrong by a day, and {A} corrected it gently without looking up from "
     "the bowl. Tomorrow I'll be the one who says it first."),
    ("*", "", "A RED COAT ON THE RIDGE",
     "{A} ran out of the gate alone this afternoon because a scout coming in from the ridge mentioned someone in a "
     "red coat. The one {A} came here to find was wearing a red coat on the day they lost each other, so {A} was "
     "gone before the scout had finished the sentence. Three of us went after {A} and caught up halfway up the "
     "ridge, where {A} was climbing with no water, no knife and one palm torn open on the rocks. The red coat "
     "belonged to an old trader cutting firewood, who nearly fell off the stump when {A} grabbed the sleeve. On the "
     "walk back {A} apologised to each of us twice and kept wiping the bleeding hand on {A_his} trousers. The rest "
     "of the scout's report was going to be that the stranger had a grey beard. Tomorrow the scouts report to me "
     "first, and I'll pass the news to {A} myself, all of it."),
    ("*", "", "EVERY BISCUIT",
     "{A} offered the squad every biscuit {A_he} own{A_s} for one useful word about {Q}. It was a ridiculous price, "
     "and they turned it down very seriously, and then one by one, over the next two days, each of them left a "
     "biscuit on {A}'s bunk anyway. {A} has more biscuits now than before, and I left one too."),
    ("W", "", "NAME ON THE STADIUM NET",
     "The signaller put {Q}'s name out over the FOB radio net tonight, after refusing {A} twice this week because "
     "personal messages are against the rules. {A} had been bringing the signaller half a ration of coffee every "
     "morning, but that is not what changed things. What changed it is that the signaller has a cousin lost on the "
     "road from Olympia, so the two names went out together: \"Looking for {Q}, {Q_rel} of {A}, last seen in "
     "{A_from}.\" Four posts heard it, and none of them answered. {A} sat on the stairs outside the radio room for an "
     "hour afterwards, picking at the skin around one thumbnail until it bled. I'm not supposed to know about any of "
     "this, and I'm going to keep pretending I don't."),
    ("W", "", "FIVE MINUTES AT THE CAGE",
     "Isaac's lieutenant gave {A} five minutes today with the Scar prisoners in the cage under the north stand, to "
     "ask if any of them had seen {Q}. The lieutenant stood beside the bars the whole time with one hand on a "
     "pistol. None of the prisoners knew the name. One of them, a thin Scar with a burned ear, asked {A} what {Q} "
     "looks like, listened to the whole answer, and promised to watch for {Q}. A Scar's promise is worth shit to me, "
     "and I told {A} so on the stairs, but {A} had already gone back down to thank that prisoner."),
    ("S", "", "THE QUESTION GOES ROUND THE FIRE",
     "At evening prayer tonight the Elders asked the whole village whether anyone had heard of {Q}, {A}'s {Q_rel}, "
     "on the roads or on the water. The question went round the fire the way the cup does, from hand to hand, and "
     "every one of the faithful answered it aloud. Nobody had heard the name. One of the old women from the drying "
     "sheds promised to say it in every dawn prayer. {A} had hardly slept for a week, and tonight {A} fell asleep "
     "sitting up by the fire before the cup had gone all the way round. We left {A} there under two blankets, and I "
     "am sleeping by that fire too."),
    ("S", "", "A NAME KNOTTED IN THE ROPE",
     "{A} knotted {Q}'s name into the supply boat's bow rope this morning, the way we do for the missing, so the "
     "boat would carry it to the far shore and back. It took {A} most of an hour because the knots have to be tied "
     "in the old order, and {A}'s fingers kept slipping. One of the oarsmen said the rope would find {Q} or the sea "
     "would, then saw {A}'s face and said it would find {Q}. I will ask the oarsmen tomorrow to keep the first half "
     "of that to themselves."),
]

# ---------------------------------------------------------------------------
# seek.find.dead
# ---------------------------------------------------------------------------
POOLS["seek.find.dead"] = [
    ("*", "", "THE COAT ON THE DOOR",
     "{A} knew {Q}'s coat from across the room at {site}, hanging on the back of a door, and {Q} was dead on the "
     "floor beneath it. We had gone in after the raid to look for medicine. There was a bus pass in the coat pocket "
     "with {Q}'s name on it, worn soft at the edges, and {A} sat down on the floor beside {Q} and read the pass out "
     "loud twice. Then {A} took the coat down, folded it small and buttoned it inside {A_his} own. At supper tonight "
     "{A} was wearing both coats and sweating through them. I won't be the one who tells {A} to take one off."),
    ("*", "", "THE OTHER CHAIR",
     "{Q} was sitting dead at a table in a room off {site}, hands folded, when {A} opened the door after the raid. "
     "{A} asked us twice to wait outside, and we did. For half an hour {A} sat in the other chair across the table "
     "while we watched the street for anything the shooting had drawn in. I counted every minute of that half hour, "
     "and I would give it again."),
    ("*", "", "THE COLUMN OF DAYS",
     "We found {Q} dead at {site} after the raid, lying under a wall covered in scratches made with a nail. {A} went "
     "in because the door had an old sign chalked on it, a circle with a line through it, which only {Q} would have "
     "used. The scratches were a count of days in one long column, and at the top of it {Q} had scratched {A}'s "
     "name. {A} counted the strokes out loud while we watched the door: three hundred and eleven. The last five were "
     "shaky and crooked, so {Q} was already ill or starving by then. {A} touched the last stroke with one finger and "
     "then helped us wrap the body. Three hundred and eleven days {Q} waited there, and we have been raiding within "
     "a mile of this place for weeks."),
    ("*", "", "A CROSS OF TENT POLES",
     "Someone buried {Q} before we got there. After the raid {A} went round the back of {site}, because a trader had "
     "said {Q} had been sleeping there, and found a mound of stones with a cross made of two tent poles tied with "
     "wire. {Q}'s name was cut into a board at the top, carefully, by somebody who took time over every letter. {A} "
     "did not move a single stone. Instead {A} knelt, thanked whoever had stacked them, and left {A_item} on top of "
     "the mound. We stood guard at the corners of the building for an hour while {A} sat by the grave, because the "
     "shooting had been loud and something always comes after it. Nothing came, and I would have given {A} another "
     "hour if I'd dared."),
    ("*", "", "THE PHOTOGRAPH IN THE POCKET",
     "We found {Q} dead today at {site}, in a corner we had walked past twice during the raid. After the fight {A} "
     "wanted one more look because the crew had seen a bedroll in that corner, and {Q} was under it, dead for weeks "
     "by the look of the body. In {Q_his} shirt pocket was a photograph worn through at the folds: {A}, years "
     "younger, squinting beside a lake. {A} has carried a picture of {Q} across half the country, and all that time "
     "{Q} was carrying one of {A}. Right there on the floor {A} laid the two pictures side by side and knelt over "
     "them until I touched {A_his} shoulder, because the shooting had been loud and we had to be gone before "
     "anything came to see what it was. We carried {Q} out in the bedroll. I walked past that corner twice today and "
     "never lifted the blanket."),
    ("*", "", "THE TRIMMED WICK",
     "{A} knew it was {Q} before we lifted the blanket, because the lantern on the hook at {site} had its wick "
     "trimmed square, and {Q} always trimmed a wick that way. {Q} lay on a pallet under it with the blanket pulled "
     "up to the chin, dead for days. We only went in after the raid because {A} saw the lantern through the door. "
     "I'm glad we did, and I wish we had come a week ago."),
    ("*", "", "NO PLACE TO STAY",
     "{Q} was dead in the cellar under {site}, and we could not carry {Q_him} home because the cellar was thick with "
     "spores. After the raid {A} spotted a strip of green cloth caught on the cellar door, the same green as {Q}'s "
     "old jacket, and nobody could have stopped {A} going down. We had one mask among us, so {A} wore it and went "
     "down alone while I held the lamp at the top of the stairs. Ten minutes later {A} came back up with a grey face "
     "and steady hands, pulled the mask off and said, \"It's {Q}. The growth has had {Q_him} for months. Burn it.\" So "
     "we poured our lamp oil down the stairs and lit it, and we waited in the yard until the smoke thinned. {A} gave "
     "{A_his} supper to the kids tonight. I kept the crew in that yard twenty minutes longer than was safe, because "
     "I wasn't going to be the one who told {A} to leave."),
    ("*", "", "BACK BY DARK",
     "We found {Q} dead in the yard at {site}, a few yards from the gate, and {Q} had gone out to look for {A}. "
     "After the raid {A} found a note on the table inside, under a stone and a thick layer of dust, in {Q}'s hand: "
     "\"Gone to look for {A}. Back by dark.\" It took {A} three readings, and then we searched the yard and found {Q} "
     "by the gate, dead for months. {A} hasn't said a word since we got back, and I'm not going to be the one who "
     "starts."),
    ("*", "", "THE EXERCISE BOOK",
     "We found {Q} dead at {site} after the raid, with a school exercise book lying open beside {Q_him} and a stone "
     "on the pages to keep them flat. {Q} had kept a diary in the back of it, and the last entry is three weeks old "
     "and starts with a joke. {A} read the whole book standing up while we searched the rest of the floor, and then "
     "walked out holding it against {A_his} chest. None of us asked to read it. I keep thinking about the three "
     "weeks between that last entry and today."),
    ("*", "", "ALMOST A STRANGER",
     "We found {Q} dead between the shelves at {site} after the raid, so changed that {A} only knew {Q} by the "
     "boots. {Q} was half the weight of the photograph, with the front teeth gone and {Q_his} hair hacked short with "
     "a knife. {A} had mended those boots years ago and threaded a red lace into the left one, and the red lace was "
     "still there. Then {A} knelt and said \"Hello\" very politely, the way you speak to a stranger, and then \"It's "
     "me.\" The rest of us stayed back between the shelves while {A} held {Q}'s hand. If {A} hadn't mended those "
     "boots, we would have buried {Q} as a stranger, and I would have let us."),
    ("*", "", "TWO TINS AND TWO SPOONS",
     "{Q} was dead at {site} with an empty tin beside {Q_him} and a second tin, unopened, with a clean spoon laid "
     "across it. {A} said {Q} was saving it for somebody, and {A} knew who. After the raid {A} sat on the floor next "
     "to {Q}, opened that tin and ate all of it while we guarded the door. Nobody hurried {A}, and I'm glad of that."),
    ("*", "", "THIRTY MILES THE WRONG WAY",
     "We found {Q} dead at {site} today, thirty miles south of every place {A} has searched. For two years {A} "
     "followed rumours north, and the whole time {Q} was here, a day's walk from where {A} started. After the raid "
     "{A} recognised {Q}'s knapsack hanging on a hook by the stairs and went up, and {Q} was in the room at the top, "
     "starved, so thin under a heap of coats that {A} lifted {Q_him} with one arm. {A} drew a blanket over {Q}'s "
     "face and said, \"I walked past you.\" On the ride home {A} worked out the dates aloud, again and again, and "
     "every time it came out the same: two years. Last month I told {A} the north road was the best lead we had, so "
     "some of those miles are mine."),
    ("*", "", "SOMEONE HAD COMBED THE HAIR",
     "We found {Q} dead at {site} after the raid, and somebody had looked after the body before us. {Q} was laid on "
     "{Q_his} back on a camp bed, eyes closed, hands crossed, and {Q_his} hair had been combed by someone who was "
     "not in a hurry. {A} stood beside the bed for a long time with one hand on the frame, breathing hard. Before we "
     "left, {A} wrote \"Thank you\" and the date on the wall above the bed in grease pencil, in case whoever did it "
     "comes back. If anybody from that place ever turns up at our gate, I want to be the first to know about it."),
    ("*", "", "THE DOG THAT STAYED",
     "{Q} was dead in a back room at {site}, and a dog had been guarding the door. {A} heard it growling after the "
     "raid and went to look, because a dog that doesn't run from gunfire is guarding something. It was a brown dog, "
     "thin enough to count the ribs, and {Q} lay on a mattress behind it, dead for at least a week. {A} knew {Q} at "
     "once by the coat. The dog would not let us near, so {A} sat down on the threshold with one hand held out, palm "
     "up, and waited most of an hour while the rest of us watched the street. When the dog finally laid its head on "
     "{A_his} knee, {A} cried for the first time since joining us. We carried {Q} out on the mattress, and the dog "
     "walked beside it the whole way home. {A} is sharing {A_his} bowl with that dog tonight, and I'm not going to "
     "be the one who stops it."),
    ("*", "", "ARROW AND THREE STONES",
     "We found {Q} dead in a ditch two hundred yards past {site}, and {Q} had died of hunger trying to reach {A}. "
     "After the raid {A} saw three stones and an arrow scratched on the gatepost, which is {A}'s own signal from the "
     "old days, and under it new writing: \"Waited here. Went on.\" We followed the arrow and found {Q} at the edge of "
     "the ditch under a tarp, with an empty pack. There was no wound on the body and no sign of a fight, only "
     "someone who walked too far without food. {A} took the pack and the tarp and left the arrow on the gatepost. I "
     "keep going over it, and there is nobody to be angry at except whoever kept us off this road a month ago, and "
     "that was me."),
]

# ---------------------------------------------------------------------------
# seek.find.turned (a few rows use B: the one who finished it when A could not)
# ---------------------------------------------------------------------------
POOLS["seek.find.turned"] = [
    ("*", "", "A RUNNER IN A GREY SWEATER",
     "The Runner that came at {A} out of the dark at {site} was {Q}, and {A} knew it by the sweater before the face: "
     "grey wool with one elbow darned in red thread, {A}'s own red thread. We had gone back in after the raid for a "
     "dropped pack, and the gunfire had already brought a few of them out of the side streets. {A} didn't raise the "
     "knife. The thing that had been {Q} came on, and {A} caught its wrists and held them, talking to it softly, "
     "until I came up behind and put it down. {A} was still talking to it after it stopped moving. Tomorrow I'll "
     "tell {A} again that nobody blames {A}, and I'll keep saying it until {A} hears it."),
    ("*", "", "THE BLUE RIBBON",
     "A Clicker at the window of {site} was the person {A} has been asking after on every road, and {B} put it down "
     "because {A} asked. We were back at the site after the raid looking for {B}'s lost pack when we saw it swaying "
     "by the window, with a strip of blue ribbon still tied in the matted hair at the neck, and {A} knew whose "
     "ribbon it was. Everybody raised their weapons. \"Wait,\" {A} said, and then, \"No. Do it. Please.\" {B} did it "
     "quickly, from behind, and {A} watched the whole time without looking away. I would have looked away, and I'm "
     "the one who is supposed to be steady."),
    ("*", "", "KNEW FOR ONE SECOND",
     "{Q} came down the stairs at {site} as a Stalker after the raid, and for one second {Q}'s eyes knew {A}. Then "
     "they didn't. We had gone back into the building for the water cans we dropped, and something had come in from "
     "the street while we were gone. {A} said {Q}'s name once, in the voice you use to call a child in off the road, "
     "put the blade in clean, and held on to {Q} until the weight was too much. We wrapped {Q} in a blanket and "
     "carried {Q_him} home, and {A} walked in front the whole way. I would rather {A} had never had that second at "
     "all."),
    ("*", "", "FOUR HOURS WITH A FEVER",
     "{A} found {Q} at {site} after the raid, alive but bitten, and four hours later {B} ended it. {Q} was huddled "
     "in a back room with a bandaged hand gone dark and a high fever, and the bite under the bandage was two days "
     "old. \"You shouldn't be here,\" {Q} said, and {A} said, \"I know.\" There is nothing in our bags that can stop a "
     "bite, so we gave them the afternoon, with the crew holding the doors. {A} told {Q} everything that had "
     "happened since they were separated, and {Q} told {A} the rest. When the shaking started, {Q} asked {A} to "
     "leave the room, and {A} did. {B}, who had been at the door the whole time, went in and closed it behind "
     "{B_him}. I'm not going to write down what we heard after that, and I'm the one who decided we could stay those "
     "four hours."),
    ("*", "", "THE LENGTH OF ONE BREATH",
     "{A} found {Q} turned at {site} after the raid and could not do it, so the crew did. We had gone back in "
     "because we needed to clear the stairs to carry a wounded raider down, and the shooting always brings infected. "
     "A Runner came round the landing, and it was {Q}. {A} stood over it with the blade raised for the length of one "
     "long breath, and the Runner did not wait. I pulled {A} back by the collar, and two others put {Q} down. "
     "Afterwards {A} thanked every one of us, one by one, and held my hand far too long. If I had been one step "
     "slower, we would be burying {A} as well."),
    ("*", "", "A BRASS FISH ON A BELT",
     "{A} found {Q} today in a flooded cellar near {site}, and {Q} had turned so long ago that the body had grown "
     "into a Shambler. {A} has searched every cellar on every raid site since {A_he} came to us, and today, after "
     "the raid, the thing in this one wore a belt buckle shaped like a small brass fish, the one {A} gave {Q} years "
     "ago. The air down there was thick with spores, so {A} watched from the top of the stairs through a mask while "
     "I held the lamp. A Shambler bursts when it is hurt, so we could not go near it with a knife. We threw a bottle "
     "of lamp oil down and set it alight, and {A} held the rail and watched until the fire was low. Then {A} asked "
     "me to go down and get the buckle, and I said no, because of the spores. I'm going back for it tomorrow with a "
     "proper filter, and I haven't told {A} yet."),
    ("*", "", "THE SAME LAUGH",
     "{Q} is dead, and the crew did it, because {A} couldn't. After the raid we went back into {site} to fetch a "
     "wounded raider's pack, and a Runner came out of the dark at {A}, making a high, rising sound that was almost "
     "{Q}'s laugh. {A} knew it before seeing the face and went down on both knees in the doorway with the knife "
     "hanging loose. Two of ours put the Runner down a step away from {A}. On the way home {A} only said that it was "
     "the same laugh. I never met {Q}, and I can still hear that sound tonight."),
    ("*", "", "WIRE ON THE RADIATOR",
     "{A} found {Q} today wired to a radiator in a room near {site}, turned. We were checking the rooms after the "
     "raid for anything the {enemy} had left behind, and {A} heard metal banging on metal behind a door. Somebody "
     "had tied {Q} there by both wrists with fence wire, and {Q} had pulled against it for so long that the wire had "
     "cut through the skin to the tendons. {A} did it quickly with a knife. Then {A} unwound the wire one loop at a "
     "time, because {A_he} wanted {Q} buried with free hands, and it took most of an hour, with {A_his} fingers "
     "bleeding on the cut ends. We carried {Q} home on a door and buried {Q} behind the store room. Whoever wired "
     "{Q} to that radiator either did it to protect somebody or did it out of cruelty, and I want to know which."),
    ("*", "", "A SWEET WRAPPER",
     "{A} put {Q} down at {site} today, after the raid, with {B}'s knife. {Q} always kept a sweet in one pocket, and "
     "the Stalker crouched among the shelves was turning a crumpled sweet wrapper over and over in one crusted fist, "
     "so {A} knew. It had come in after the fight, and it was between us and the door. {A} watched it for so long "
     "that the crew started shifting their feet. \"Let me,\" {A} said, took the knife from {B}, and did it. Since then "
     "{B} has kept {A} company, and tonight {B} found a sweet in the stores and left it on {A}'s pillow. I should "
     "have been the one to think of that."),
    ("*", "", "WHICH ONE",
     "{Q} was one of six Runners in the courtyard at {site} after the raid, and {A} could not tell which one until "
     "it was dead. They had come in after the noise, and they were between us and the trucks, so the crew had to "
     "work through them one at a time while {A} watched each face and said \"No\" each time. The fourth was {Q}. {A} "
     "said \"No\" once more in the same flat voice, then \"Yes,\" and sat down on the cobbles with both hands over "
     "{A_his} face. We stayed with {A} on the cobbles until the light started to go, and nobody tried to move "
     "{A_him}. I let the \"No\" go on too long, because I wanted it to be true as much as {A} did."),
    ("*", "", "THE FLOWERED PATCH",
     "{A} found {Q} today among the infected we had to kill near {site} on the way out of the raid, and {A} only "
     "knew {Q} by the collar. The shooting had drawn a group of them in, and we fought through them in the street "
     "with knives and pipes. When it was over {A} turned one of the bodies with {A_his} boot and went down on both "
     "knees. The face was gone under the growth, but the shirt was mended at the neck with a patch of flowered cloth "
     "that {A} sewed on for {Q} a long time ago. {A} kept asking whose blow had killed {Q}, {A_his} or mine, because "
     "we had both been swinging at that one. We carried {Q} home and buried {Q} with the patch still at the neck. I "
     "don't know whose blow it was. I told {A} it was mine, and I'll keep telling {A_him} that."),
    ("*", "", "THE ONE CLEAN BLADE",
     "{A} has kept one clean blade wrapped in oilcloth since the day {A_he} first understood that the search might "
     "end this way, and today at {site} it was needed. An hour after the fight there were infected in the building, "
     "drawn by the gunfire, and one of them still had the face of the person {A} had been looking for. It was quick "
     "and clean. Afterwards {A} said it was the only thing that went right in the whole business, then was sick on "
     "the stairs, rinsed {A_his} mouth from the canteen and went back to clearing rooms with us. We cleared the rest "
     "of that building together and found nothing else. I would call what {A} did discipline, and {A} would call it "
     "something worse, so I'm sitting up with {A} tonight."),
    ("*", "", "A MASK TIED TWICE",
     "{A} found {Q} today in a room near {site}, turned, with a gas mask strapped over the face. After the raid we "
     "searched the rooms nearby for anything the {enemy} had left, and {A} opened that door first. Somebody had put "
     "the mask on {Q} near the end and buckled the straps twice round the back of the head, and it was not for the "
     "spores, because the filter was missing. I think it was done so nobody would have to see what the face became. "
     "{A} left the mask on and did it with a knife under the jaw, and the lens cracked. On the walk home {A} kept "
     "rubbing {A_his} thumb over the buckle {A_he} had cut off and taken. Somebody looked after {Q} at the end, and "
     "{A} wants to find out who. I told {A} we can spend two days asking around after the next raid, and no more "
     "than that."),
    ("*", "", "SAY IT AGAIN",
     "{B} killed {Q} at {site} today, because {A} asked {B_him} to, twice. After the raid we went back in for a pack "
     "{B} had dropped, and by then there were infected on the lower floor, come to see what all the noise had been. "
     "The Runner at the end of the corridor was {Q}, and {A} went down on the floor and couldn't get up. \"Do it,\" "
     "{A} said. {B} didn't, because {B} needed to hear it twice. \"Say it again,\" {B} said, and {A} said it again, "
     "and {B} did it. Then {B} picked {A} up off the boards and carried {A} on {B_his} back all the way to the "
     "trucks. {B} has been sitting with {A} by the fire ever since, and when I asked how {B} found the strength, {B} "
     "said it wasn't strength, it was anger at whatever did this to {Q}. I'm keeping both of them off tomorrow's "
     "raid."),
    ("*", "", "A KEY ON A STRING",
     "The Runner we killed at {site} after the raid was the one {A} had crossed half the country to find, and {A} "
     "knew it by the key on a string round its neck. It is the key to a door back in {A_from}, a door they both "
     "walked out of years ago. The Runner came at us while we were carrying a wounded raider out, and {A} was the "
     "one who stopped it. When it fell, {A} took the key off its neck, wiped it on {A_his} sleeve and hung it on "
     "{A_his} own string. It doesn't open anything now. {A} wears it anyway, and I won't let anyone say a word "
     "against it."),
]

# ---------------------------------------------------------------------------
# seek.find.enemy: Q is alive with the enemy (W: Q has a Scar's cut face; S: Q wears the Wolf patch)
# ---------------------------------------------------------------------------
POOLS["seek.find.enemy"] = [
    ("W", "", "A CUT ON EACH CHEEK",
     "{A} saw {Q} today from the roof at {site}, walking with a Scar patrol, and {Q} has the Scars' cuts on both "
     "cheeks. After the raid we went up on the roof to watch the Scars pull back before we moved our wounded, and "
     "{A} knew the third one in their line by the walk. The cuts down {Q}'s cheeks were new enough to be pink. {Q} "
     "stopped in the middle of the yard, lifted {Q_his} head and looked straight up at our roof, as if somebody had "
     "called {Q_his} name, and then the patrol moved on. {A} did not shoot or call out, and spent the walk home "
     "throwing up at the side of the road. Six of us were on that roof. I haven't reported it to the lieutenant, and "
     "I'm not going to."),
    ("W", "", "WHISTLED, NOT SPOKEN",
     "{A} came face to face with {Q} at {site} today, after the raid, and {Q} ran back to the Scars. We were "
     "checking the building for our dropped gear when someone answered our challenge with two low whistles, the "
     "Scars' way, and {Q} stepped out with a bow drawn. {A} lowered the rifle and said, \"It's me. It's {A}.\" The bow "
     "didn't move. Between the new cuts on {Q}'s face the eyes were the same, and then {Q} said, \"I know you,\" and "
     "ran. It took four of us to stop {A} running after {Q} into Scar ground, and {A} split my lip with an elbow "
     "while we did it. Tonight {A} is at the east wall whistling those two notes into the dark, and I'm standing "
     "there too, because I'm not letting {A} go out after {Q} alone."),
    ("W", "", "THE HAMMER FIT THE HAND",
     "We met a Scar hunting party on the road out of {site} after the raid, and the one in front was {Q}. {A} knew "
     "{Q} by the walk before any of us could see a face, and by the hammer, which {Q} used to carry on {Q_his} belt "
     "back home. The squad had rifles up, and so did I. \"Don't,\" {A} said. \"Please. That's my {Q_rel}.\" {Q} looked "
     "at {A}, then at our rifles, and lowered the hammer, and the Scars walked past us without looking back. I had "
     "my finger on the trigger the whole time, and if any one of them had moved wrong I would have fired, {Q_rel} or "
     "not."),
    ("W", "", "THE TONGUE OF WHISTLES",
     "{A} found {Q} at {site} after the raid, and {Q} has gone over to the Scars so completely that {Q} answered {A} "
     "with their whistles. After the fight {A} had seen a Scar slip back into the ruins to fetch a dropped bow, and "
     "knew the walk. With both hands spread wide and no weapon, {A} walked out into the open street and called {Q}'s "
     "name. {Q} answered with two Scar whistles from behind a wall and then stepped out with a bow half drawn and "
     "fresh cuts down both cheeks. \"Go home,\" {Q} said. \"You are my home,\" {A} said, and {Q} lowered the bow, turned "
     "and walked into the trees. I had a rifle on {Q} the whole time, and {A} doesn't know that yet."),
    ("W", "", "ALIVE, NOT YET",
     "{A} got an answer from the Scars' side today, from the person {A} has been hunting for since arriving. Last "
     "week {A} left a note under a stone at {site} in a code they used as children, because Scar patrols pass "
     "through there. After today's fight the note was gone, and in its place was a strip of cloth with two words "
     "scratched into it with a nail: \"Alive. Not yet.\" {A} carried it home inside a sleeve and told nobody, and I "
     "only know because it fell out while {A} was washing at the trough. I put it back in the sleeve before anyone "
     "else saw. If the lieutenant ever finds out that {A} is writing to the Scars, I'll say it was my idea."),
    ("W", "", "THE FACE IN THE SCOPE",
     "{A} found {Q} through a rifle scope today, after the raid, on a roof with the Scars. The Scars were pulling "
     "back across the rooftops and {A} was covering our wounded at the trucks when {Q}'s face came into the scope: "
     "thinner, tired, with the Scar cuts across both cheeks. I was beside {A} and said to take the shot, because a "
     "Scar on a roof above our wounded is a Scar. {A} lowered the rifle and said, \"That's my {Q_rel}.\" By the time I "
     "understood, {Q} was gone over the ridge of the roof. I told {A} to shoot the person {A} came all this way to "
     "find, and I would have said it again if I hadn't heard the answer. Fuck."),
    ("S", "", "THE PATCH ON THE SHOULDER",
     "{A} watched {Q} walk past with a Wolf patrol near {site} today, laughing. After the raid we lay in the long "
     "grass waiting for the Wolves to leave before we carried our wounded out, and {A} saw a known face above a grey "
     "jacket with the wolf's head on the shoulder. {Q} walked easily among them and laughed at something one of them "
     "said, and {A} pressed {A_his} face into the grass so as not to make a sound. We lay there until dark and came "
     "home by the north path. The Elders will hear this from me tonight, and I will ask them not to send {A} back to "
     "that place this week."),
    ("S", "", "A RANK AND A DOG",
     "{A} learned today that {Q} is alive and is a sergeant with the Wolves. After the raid we found a Wolf at "
     "{site} with a bullet through the thigh, left behind by the others, and when {A} said {Q}'s name the Wolf "
     "laughed and said, \"Sergeant {Q}.\" The Wolf told us {Q} has a rank, a dog and a bunk by the east wall of the "
     "stadium, and seemed to enjoy telling it. {A} listened to the end, then walked away and was sick behind the "
     "wall. Tonight {A} said the prayer for the lost for {Q}, and then, after a long time, the prayer for the found, "
     "and the second one was harder to hear. {A} asked me not to write any of this down. I wrote it anyway, because "
     "one day {A} will want to know what this day was like."),
    ("S", "", "NO CUTS ON THAT FACE",
     "{A} met {Q} at {site} after the raid, and {Q} is a Wolf now, in their grey jacket, holding a rifle as if it "
     "had been in {Q_his} hands for years. {Q}'s face has no cuts on it, and I think {A} wished it had, because then "
     "it would be clear that {Q} had been taken by force. The two of them came within ten paces of each other in the "
     "yard. {Q} looked at the cuts on {A}'s cheeks and flinched, lifted the rifle, and then slowly lowered it. "
     "\"Run,\" {Q} said, and {A} ran. {A} does not know if it was mercy or fear of the other Wolves watching, and "
     "neither do I. I will tell the Elders exactly what {A} told me and nothing more."),
    ("S", "", "THE FAMILY WHISTLE",
     "{A} found {Q} today at {site}, after the raid, and {Q} is with the Wolves. When the fighting was over and the "
     "Wolves were pulling back, {A} gave our family's whistle from the island, three notes, as {A} has done at every "
     "raid site since coming to us. This time a whistle came back from across the wire, wrong in the middle the way "
     "{Q} always got it wrong. {Q} stepped out in a grey Wolf jacket with a rifle, blinking, and the two of them "
     "looked at each other over the wire for as long as it takes to say a short prayer. Every bow in our crew was "
     "drawn, and every Wolf rifle was up. Neither of them moved, and in the end the Wolves backed away and we walked "
     "home. I do not know what I would have ordered if {Q} had raised that rifle, and I have been afraid to think "
     "about it all evening."),
    ("S", "", "THE PATCH WITH A NAME STITCHED IN",
     "{Q} is alive and with the Wolves, and we learned it today from a body at {site}. After the raid {A} saw a Wolf "
     "who had been dead for days, long before the fighting, lying behind the wall with a patch on the sleeve and "
     "{Q}'s name stitched into it in {Q}'s own uneven stitches. It was not {Q}. It was a young Wolf wearing {Q}'s "
     "old patch, and in the pocket was a letter for {A}, written by {Q} and never delivered. The letter says, \"I am "
     "sorry. I went where the food was.\" {A} folded it into {A_his} sleeve and said a prayer for the young Wolf who "
     "had been carrying it. All evening {A} has been reading that letter by the lamp, and I have not been able to "
     "make myself go to sleep while {A} does."),
    ("S", "", "THEY HAD A STOVE",
     "A wounded Wolf left behind at {site} told {A} today why {Q} went over to the Wolves, and it was four words: "
     "\"They had a stove.\" After the raid we found the Wolf under a collapsed shelf with a broken leg, and {A} asked "
     "about {Q} while I splinted it. The Wolf knew {Q} and said {Q} came to them half starved in a hungry year, and "
     "the stadium had warm rooms, food and a door that shut, and that was all. It was not belief, only hunger. {A} "
     "carried that answer the whole walk home. At prayer tonight I heard {A} pray for {Q}, and halfway through the "
     "words changed from the prayer for the lost to the prayer for the living. We gave that Wolf water and left the "
     "splint on, and I do not know whether that was mercy or foolishness."),
]

# ---------------------------------------------------------------------------
# seek.find.none
# ---------------------------------------------------------------------------
POOLS["seek.find.none"] = [
    ("*", "", "THE LAST NOTCH",
     "{A} cut the last notch into the bunkhouse doorpost today, because the last place {A} had to search was today's "
     "raid site, and there was nothing there. There is one notch for every place the crew searched with {Q}'s name "
     "in {A_his} mouth, thirty-four of them. Then {A} put the knife away and sat on the bunk. All evening people "
     "kept bringing {A} things: a cup of tea, a dry pair of socks, a hand on the shoulder. I brought bread, and {A} "
     "ate it, so I'm counting today as better than it could have been."),
    ("*", "", "NOT YET",
     "After today's raid {A} asked me the same question {A} asks after every raid: was it a new place? It was, so "
     "{A} walked every room of it after the fight looking for {Q}, came back with nothing, and asked again. None of "
     "us says \"never\" about {Q} near {A}, and I've stopped thinking it."),
    ("*", "", "A SEAT FOR NOBODY",
     "{A} still sets a place for {Q} at the fire every night, a cup and a flat stone to sit on, even though today's "
     "raid used up the last of {A}'s leads. In the first month it was hope, and by the second it was habit. Tonight "
     "one of the kids sat down on {Q}'s stone, and {A} let the kid stay there and filled the cup with tea. I had to "
     "go outside for a minute."),
    ("*", "", "THE PHOTOGRAPH GIVEN AWAY",
     "{A} gave the photograph of {Q} to a scout leaving on a long patrol east tonight, because the last lead from "
     "today's raid turned out to be nothing. \"Keep it,\" {A} said. \"I know the face.\" The scout put it in a breast "
     "pocket and buttoned it shut. All through supper {A}'s hands kept reaching for the pocket where that photograph "
     "used to be, and I had to look away."),
    ("*", "", "A LETTER READ TO THE FIRE",
     "The search for {Q} is over, and tonight {A} wrote {Q} a letter with nowhere to send it. We searched the last "
     "building on {A}'s list after today's raid and found nothing but an empty room with somebody else's name on the "
     "wall. Back at camp {A} read the letter out loud to the fire, line by line, while the camp listened from the "
     "dark, and then burned it. One of the kids asked whether {Q} would get it. \"Yes,\" {A} said. \"Some day.\" I would "
     "never have said that to a child, and I'm glad it was {A} who answered and not me."),
    ("*", "", "TWO DAYS ON THE ROAD",
     "{A} walked back in through the gate this afternoon after two days alone on the road, with nothing, and the "
     "search {A} came here for is over. After the last raid {A} had gone out with a pack and a lantern, because the "
     "raid site was the last place anyone had seen the person {A_he} {A_was} looking for, and {A} wanted to follow "
     "the road beyond it. The lantern came back empty and one boot came back with the sole hanging off. {Cook} put a "
     "bowl in front of {A}, and {A} ate it and then slept for eighteen hours. Nobody lectured {A}, even though I "
     "badly wanted to, because two days alone out there could have cost us {A} as well."),
    ("*", "", "THE FACE IN EVERY CROWD",
     "{A} stopped looking for {Q} today, because the last place on the list was empty when we searched it after the "
     "raid. For months {A} has seen {Q}'s face in every crowd, at the well, on the wall, among the new arrivals, and "
     "it was never {Q}. Tonight {A} told the camp about it, laughing a little, and said it made {A_him} dizzy. I "
     "hope it stops for {A} now, but I doubt it will."),
    ("*", "", "A GOOSE UNDER ONE ARM",
     "The last lead on {Q} came to nothing after today's raid, and tonight {A} started telling the camp stories "
     "about {Q} instead. We had searched the street a trader named, every house, and found only a bedroll that "
     "belonged to someone else. At supper {A} told the kids how {Q} cheated at cards with a marked deck, and how {Q} "
     "once fell in a river with a stolen goose under one arm and would not let go of it. The kids laughed until one "
     "of them fell off the bench. {A} says that remembering out loud is a kind of finding. I think {A} is telling us "
     "so that someone will still remember {Q} when {A} can't, and I listened to every word."),
    ("*", "", "THANK YOU FOR ANSWERING",
     "{A} thanked me today for answering, on the last day of the search. Every evening since arriving, {A} has come "
     "to me after the raid and asked whether anyone saw the one {A_he} came here to find, and every evening I said "
     "no. Today, after we searched the last place {A} had heard of and found it empty, {A} asked again, and I shook "
     "my head, and {A} said, \"Thank you. For answering me every day.\" I hadn't understood until then that the "
     "answering mattered more than the answer. I could have been kinder about it weeks ago."),
    ("*", "", "A LAMP IN THE EAST WINDOW",
     "The last lead on {Q} died today, and {A} still lit the lamp in the east window tonight. {A} has lit it every "
     "night since coming here, so that {Q} could find us in the dark, and nobody has complained about the oil. The "
     "camp puts a little by for it every week, a spoonful here and a cupful there, and nobody will say who pours it "
     "into the can. After the raid we searched the house a trader had described, top to bottom, and found only rats "
     "and a stranger's old shoes. {A} lit the lamp anyway at dusk and sat beside it until it burned down. The can "
     "was nearly empty, so I filled it myself tonight."),
]
