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
     "On the first night {B} filled two bowls at the pot out of habit and carried them toward the corner where {A} always "
     "ate. {B} was halfway across the room, one bowl in each hand, before it went quiet around {B_him}. The cook came and "
     "took the second bowl away without a word. {B} ate standing up, and the corner stayed empty all week."),
    ("*", "par", "THE COAT STILL SMELLED OF SMOKE",
     "{B} woke on the second morning in {A}'s bunk with no memory of crossing the room, wrapped in {A_his} coat. It "
     "smelled of woodsmoke and of the tobacco {A} swore {A_he} had given up. {B} lay there until the others had gone out, "
     "then folded the coat, unfolded it, and wore it to the water run."),
    ("*", "par", "THE LIST IN THE POCKET",
     "Somebody had to go through {A}'s pockets, and on the third day {B} did it. A coil of string, a sweet wrapper "
     "smoothed flat, a nub of pencil, and a list in {A_his} cramped hand: {B}'s boot size, with a question mark, and under "
     "it \"ask about the heel\". {B} read it standing in the doorway, unable to go in or out."),
    ("*", "par", "THE WOODPILE",
     "{B} split wood through the whole of the second night after {A} died, by lantern, in a rhythm that did not "
     "break when anyone spoke. By dawn the stack leaned against the shed roof, and the cook, who counted such "
     "things, said it was three weeks of burning. {B} looked at it, then at {B_his} hands, and asked what else "
     "needed splitting."),
    ("*", "par", "THE WRONG TENSE",
     "A scout said at the fire that {A} was good with the traps, and {B} said, very quietly, \"Is.\" Everybody heard it. "
     "Nobody used the word again that night. It was {B} who said \"was\" first, two mornings later, and then went behind "
     "the shed for a while."),
    ("*", "par", "THE FOOTSTEP ON THE STAIRS",
     "At the hour {A} used to come off shift, {B} heard the tread on the stairs, the heavy left foot and then the "
     "light right one, and had the door open before {B_he} remembered. It was a boy with a wet boot and an armful of "
     "kindling, who said sorry, though there was nothing to be sorry for, and {B} stood aside to let the boy "
     "through."),
    # --- B lost a child
    ("*", "chi", "AT DUSK BY THE GATE",
     "Every dusk since the raid {B} stood by the gate and watched the road with folded arms, the way {B_he} did whenever "
     "{A} was late. On the second night the guard stopped telling {B_him} to go in. On the third the guard came and stood "
     "alongside, and the two of them watched the road go dark together."),
    ("*", "chi", "BOOTS STILL TIED",
     "{A}'s boots were under the bunk with the laces still knotted, because {A} never undid them, only kicked them off. "
     "{B} made the bed every morning, corners tight, though nobody slept in it, and every morning nudged the boots "
     "straight with a foot. The quartermaster asked once whether the bunk could be given to someone else. {B} did not "
     "answer, and the quartermaster did not ask again."),
    ("*", "chi", "THE COOK'S SPOON",
     "{B} had not eaten since the news. On the second evening the cook sat down beside {B_him} with a bowl of broth and "
     "held out the spoon, the way {B} must once have held one out to {A}, and {B} opened {B_his} mouth. It took a long "
     "time. Neither of them said a thing, and the bowl was empty at the end."),
    ("*", "chi", "THE LAST THING WAS A COAT",
     "The last thing {B} said to {A} was to do up {A_his} coat. {B} told it to the fire that night in the same words, and "
     "again to the water barrel in the morning, as if the sentence might come out different with enough tries. It never "
     "did. {B} was still saying it under {B_his} breath when the day shift went out."),
    ("*", "chi", "THREE DAYS OF MENDING",
     "{B} mended everything in the first three days without {A}: socks, pack straps, the tarp over the well, a "
     "bucket handle that had been broken since spring. By the third evening nothing in camp was torn. {B} sat with a "
     "needle and nothing to use it on, then unpicked a seam of {B_his} own sleeve so as to have something to sew."),
    ("*", "chi", "THE NAME ON THE BOARD",
     "The chore board by the kitchen still had {A}'s name against the water run, in chalk, three days old. {B} stood in "
     "front of it a long time while people went round. Then {B} rubbed it out with a sleeve, carefully, leaving no streak, "
     "before anyone else could be the one to do it."),
    # --- B lost a partner
    ("*", "love", "ONE EDGE OF THE COT",
     "{B} kept to the far edge of the cot for two nights, folded up small, leaving {A}'s half flat and cold like a place "
     "held at a table. On the third morning {B} woke in the middle, with an arm thrown across the empty side. {B} lay "
     "rigid with shame at having slept at all."),
    ("*", "love", "A SHIRT ON THE LINE",
     "{B} would not take {A}'s shirt off the line. It had hung there since the morning of the raid, stiff with two "
     "nights of dew, and when the cook reached for it {B} said \"Leave it\" in a voice nobody argued with. By the third "
     "day the sun had faded one shoulder. {B} watched it more than {B_he} watched the gate."),
    ("*", "love", "WE'LL TAKE THE NORTH BUNK",
     "At the quartermaster's table {B} asked for a bunk, then said, \"We'll take the north one, by the stove,\" and "
     "heard it only after it was out, with {A} gone. The quartermaster looked up with a pity so open that {B} left "
     "without any bunk at all. {B} slept that night on a coil of rope in the doorway."),
    ("*", "love", "ELEVEN LAST THINGS",
     "{B} went from bunk to bunk asking what {A} had said last. Eleven answers, and not one of them was goodbye: a "
     "request for salt, a complaint about a boot, \"Save me a seat.\" {B} wrote them on the inside of {B_his} forearm in "
     "charcoal and slept with the arm outside the blanket so as not to smudge them."),
    ("*", "love", "THE JOKE THAT STILL WORKED",
     "On the second night a boy told the joke {A} used to tell, badly, with the ending wrong, and {B} laughed before "
     "{B_he} could stop. The laugh went on a moment too long and turned into something else. The boy stood frozen in "
     "the firelight until {B} waved a hand at the boy: go on, tell it again, tell it right."),
    ("*", "love", "A HAIR IN THE SEAM",
     "{B} found one of {A}'s hairs on a collar and held it up to the window, a thread of dark glass. {B} wound it round "
     "one finger, then another, then could not think where to keep it. In the end it went into the stitching of {B_his} "
     "boot, where nobody would look, and {B} felt it under {B_his} heel with every step."),
    # --- B lost a sibling
    ("*", "sib", "THE WATCH NOBODY CROSSED OUT",
     "The rota still had {A} down for the night watch, and nobody had the face to cross it out. So {B} took the shift, and "
     "the one after it, and sat at the post with the lantern low and the road in front of {B_him} for ten hours straight. "
     "\"Somebody should hold {A_his} hours,\" {B} told the relief, who nodded and went back to bed."),
    ("*", "sib", "AN APOLOGY WITH NOWHERE TO GO",
     "{B} had been rehearsing an apology for four days when {A} died, and could not make it stop. {B} said it to the "
     "rain barrel, to the wall of the water store, to the cook's back, and each time the words came out in the same shape. "
     "There was no one left to hand them to. By the third day {B} knew them by heart and hated every one."),
    ("*", "sib", "SOCKS ON THE FLOOR",
     "For years {B} had nagged {A} about the socks on the floor. They were still there, by {A}'s bunk, one of them "
     "inside out. {B} stepped round them for three days, then picked one up and sat down on the boards with it in both "
     "hands, and did not get up until the lamp ran dry."),
    ("*", "sib", "THREE KNOCKS ON THE BUNK FRAME",
     "As children they had a knock for \"are you awake\": two short and one long on the wall between their beds. {B} "
     "knocked it that night, softly, knowing {A} could not answer, and then lay listening to the camp snore. Nothing "
     "came back. {B} knocked once more, and then put {B_his} forehead against the planks."),
    ("*", "sib", "CHALK TICKS ON THE MORNING ROUND",
     "{B} walked {A}'s morning round on the second day, gate, well, broken stair, and found {A_his} private marks "
     "all along it: a chalk tick on a post, a pebble on a sill, the word \"dry\" scratched on the cistern. {B} had "
     "never known {A_he} left them. {B} followed them like a trail of crumbs and added none of {B_his} own."),
    ("*", "sib", "ONE CLEAN SWING",
     "{B} hit the scout who brought the news of {A}, one swing, before {B_he} had understood it. The scout did not "
     "hit back, only stood there with a split lip and said, \"Again, if you need it.\" {B} needed it once more. Then "
     "{B} sat down in the dirt of the yard with both hands open on {B_his} knees."),
    # --- B lost an old friend
    ("*", "fri", "THE STORY NOBODY COULD FINISH",
     "At the fire someone asked how {A}'s long story about the river crossing ended, and {B} realised {B_he} was the only "
     "one left who knew. {B} told it badly, forgot the best part, got it back halfway through, and landed the last line "
     "more or less. The silence afterwards was a kind of applause."),
    ("*", "fri", "THE EMPTY SIDE OF THE BOARD",
     "{A} and {B} had played the same scratched board game every night for years, with bottle caps for pieces. On the "
     "second evening {B} set up both sides and made the first move. Nobody offered to sit opposite. {B} played {A}'s side "
     "too, badly, to the end, and lost to {B_himself}."),
    ("*", "fri", "THE NEXT OF KIN",
     "Someone at the fire asked who would take {A}'s things, and the quiet that followed made it plain: {B} was all the "
     "family {A} had. {B} said, \"I will,\" and was surprised by how much weight a voice could carry. Afterwards {B} "
     "could not remember who had asked."),
    ("*", "fri", "THE ROOF WHERE THEY SAT",
     "On the third evening {B} climbed to the slope of roof where {A} and {B_he} used to sit with a chimney at their "
     "backs. {B} stayed until the light went, and talked about nothing, which was all they had ever talked about. "
     "Down in the yard somebody lit the lamps. {B} was not ready to be seen and stayed up there a while longer."),
    ("*", "fri", "A BOOTLACE",
     "{B} did not cry for {A} for three days, and the camp talked about it in lowered voices. Then a bootlace "
     "snapped in {B}'s hands, an ordinary lace, and {B} sat down on the step and wept over it for most of an hour "
     "while the early shift stepped round. Nobody said a word. Someone left a spare lace on the step beside {B_him}."),
    ("*", "fri", "THE BET OF ELEVEN YEARS",
     "They had a bet running for eleven years over which of them would see a light on in the Space Needle again. {B} put "
     "the stake, a chipped marble, on {A}'s empty bunk and said, \"You win.\" That felt wrong, so {B} said, \"Nobody "
     "wins,\" took the marble back, and carried it in a fist the whole next day."),
]

# ---------------------------------------------------------------------------
# grief.item: B and A's item
# ---------------------------------------------------------------------------
POOLS["grief.item"] = [
    ("*", "", "THE LEFT POCKET",
     "{B} kept {A_item} in the left pocket, where it knocked against {B_his} hip, and checked for it by touch a dozen "
     "times a day without knowing. On the wall at night, on the road, in the queue for food, the hand would slip down and "
     "find it and come back. {B} only noticed when a scout grinned and said, \"Still there?\" Then {B} had to leave the room."),
    ("*", "", "A SMALL HAND ASKED TO HOLD IT",
     "A small boy from the next bunk asked to hold {A_item}, just for a minute, because {A} had once allowed it. {B} "
     "nearly said no. Instead {B} knelt down and put it in the boy's two hands, and showed the boy where to grip so "
     "it would not slip, the way {A} always had."),
    ("*", "", "WHAT THE TRADER WANTED",
     "A trader at the south gate had antibiotics, enough for the boy with the abscess, and wanted something old and "
     "handmade in return. {B} stood at the table a long while, then laid {A_item} down on it. {B} did not stay to watch it "
     "go into the trader's bag. The boy lived. {B} had to learn to go on being glad of that."),
    ("*", "", "A CRACK IN IT NOW",
     "On the second raid {B} went down a stairwell badly and landed on {A_item}. On the landing {B} sat turning it over "
     "in the torchlight, finding where it was damaged, while the squad stood round with the guilty look of people who "
     "have seen something private. It was only a crack. {B} spent that night mending it with pine resin and a prayer, "
     "and it held."),
    ("*", "", "UNDER THE FLOORBOARD",
     "{B} prised up a board beside the bunk and made a hollow for {A_item}, lined with a scrap of blanket. Not because "
     "anyone had threatened to take it. {B} just could not stand the thought of it lying in the open, being looked at, "
     "being a thing among other things. Each night {B} checked the board, and each night it was as {B} had left it."),
    ("*", "", "PASSED TO THE NEWCOMER",
     "A newcomer came in with nothing, not even a spare shirt, and sat shaking by the stove. {B} watched for an "
     "hour. Then {B} walked over and set {A_item} down in the newcomer's lap and said, \"It was {A_hers}. Use it.\" "
     "Back at the bunk {B}'s hands did not know what to do, and {B} folded them."),
    ("*", "", "WORN SMOOTH",
     "{B} was not a gentle owner. By the end of the month {A_item} had been rubbed so many times, in so many cold hands, "
     "that the marks {A} had known were gone. {B} understood then that a keepsake is a thing you wear away by loving "
     "it, and went on loving it anyway."),
    ("*", "", "BACK FOR IT IN THE DARK",
     "{B} dropped {A_item} in a black room full of spores on the last raid, and heard it go. The squad was already at the "
     "exit. \"Leave it,\" the lead said. {B} tied a wet cloth over {B_his} face, went back in alone, and felt along the "
     "floor for what seemed an hour and was three minutes. {B} came out coughing, with it."),
    ("*", "", "A PLACE AT THE TABLE",
     "At every meal {B} set {A_item} on the table beside the bowl, in the spot {A} would have taken. People got used to "
     "it the way you get used to a stove. A new arrival once reached across and moved it to make room, and the whole "
     "table stopped chewing. {B} said, \"Put it back,\" quite mildly, and it was put back."),
    ("*", "", "SCRATCHED UNDERNEATH",
     "Cleaning {A_item} one evening, {B} turned it over and found, scratched where nobody would look, a date and two sets "
     "of initials. One set was {A}'s. The other was {B}'s, from a day {B} had entirely forgotten. {B} sat looking at it "
     "until the light failed, trying to remember that day, and could not."),
    ("*", "", "THE RAIL OF THE FOOTBRIDGE",
     "{B} walked out to the middle of the footbridge with {A_item} in a fist and held it over the rail, over the black "
     "flooded street, for a slow count of a hundred. The water did not need it. {B} walked back with it, and the "
     "lookout on the bridge, who had watched the whole thing, said nothing and poured a cup of something hot."),
    ("*", "", "THE SEVENTH-DAY RAG",
     "Every seventh day {B} took out {A_item}, a rag and a little oil, and went over it carefully while the camp "
     "pretended not to notice. It got no cleaner. That was not the point. It was an hour with {A} in which {B} did "
     "something with {B_his} hands and nobody asked how {B_he} was."),
    ("*", "", "WHO IT BELONGED TO NOW",
     "Two of the scouts quarrelled over who should have {A_item}, since {A} had owed one of them a favour. {B} said "
     "nothing until they ran out of breath. Then {B} told them, quite quietly, that it was not on the list of things in "
     "camp that could be owed. They apologised, not to {B}, but to the thing itself, which was worse."),
    ("*", "", "A LONG WAY TO CARRY IT",
     "{A} had brought {A_item} all the way from {A_from}, through more than one near thing. {B} knew every place it had "
     "been mended. Carrying it across the yard that morning, {B} thought: it got through all that, and {A} did not. It "
     "was not an easy thing to hold."),
    ("*", "", "THE SMELL WENT FIRST",
     "For a week {A_item} still smelled of {A}, and {B} kept it in a pouch with the neck pulled tight, to hold that in. "
     "Then it smelled of {B}'s pocket, and of oil, and of the camp. {B} sat on the bunk and breathed in as hard as "
     "{B_he} could, hunting the last of it, and it was not there."),
    ("*", "", "DUG UP AGAIN",
     "At first light {B} dug a hole behind the latrines, laid {A_item} in it, and filled the hole in. Then {B} sat on the "
     "earth for a time. Then {B} dug it up with bare hands, scraped the dirt off with a thumbnail, and carried it back "
     "to the bunk. Nobody had seen, which was the only mercy in it."),
    ("*", "", "FOR LUCK",
     "{B} started taking {A_item} on every raid, tied at the belt, for luck. The squad found it funny for about a week. "
     "Then {B} walked through a doorway ahead of a Stalker that had been in the rafters the whole time, and the Stalker "
     "dropped a hand's breadth behind {B_his} heels, and nobody laughed any more. They gave {B} the point after that."),
    ("*", "", "THE PROMISE TO THE YOUNGEST",
     "{A} had told the youngest in camp that {A_item} would go to the girl someday. {B} had forgotten until the girl "
     "came and stood at the foot of the bunk, not asking, just standing. {B} handed it over on the spot and showed "
     "the girl what {A} used to do with it, and the girl did it right the first time, which made it worse."),
    ("*", "", "SOMETHING FOR THE HANDS",
     "In the evening meetings {B} turned {A_item} over and over in {B_his} fingers until the person beside {B_him} asked, "
     "mildly, whether {B_he} could stop. {B} stopped for the length of one sentence. Then {B} started again, and the "
     "person beside moved their stool a little closer and let it be."),
    ("*", "", "THE THIEF WHO GAVE IT BACK",
     "{A_item} went missing from {B}'s bunk one night. By morning {B} had found the thief, a hungry-eyed boy of ten, "
     "asleep behind the water store with it clutched to a thin chest. {B} did not wake the thief. {B} sat down in "
     "the dust and waited, and when the boy woke and held it out with both hands, {B} took it, and pushed half a "
     "biscuit across instead."),
    ("*", "", "TALKING TO A POUCH",
     "Some nights {B} left {A_item} in its pouch, and some nights {B} took it out and talked to it. It was a very "
     "ordinary object. It did not help, and {B} was not looking for help. {B} was only afraid that if the talking "
     "stopped, the pouch would just be a pouch."),
    ("*", "", "LEFT ON THE STONE FOR A NIGHT",
     "{B} left {A_item} on the marker stone at the edge of camp before turning in, to give {A} some company. Around "
     "midnight the rain began. {B} was out of bed, barefoot, running through the mud for it, and came back with it under "
     "{B_his} shirt, soaked to the skin and laughing in a way that frightened the sentry."),
    ("*", "sib", "THE ONE THING NEVER SHARED",
     "{A} had never let {B} touch {A_item}, not once in all their years, not even as a joke. Now it lay in {B}'s palm, "
     "weighing nothing, and {B} found {B_he} was too frightened to close the hand. The first time {B} did, it was dark, "
     "and there was no one to say \"Hands off.\""),
    ("*", "fri", "THE WORST WAY TO WIN",
     "{B} had spent four years pretending to want {A_item}. They had a ritual: {B} asked, {A} laughed, {B} asked again. "
     "Now {B} had it, and had no idea what to say to it. It was the worst possible way to win an argument, and {B} "
     "kept it anyway."),
    ("*", "love", "A CREASE THE SHAPE OF IT",
     "{B} slept with {A_item} under {B_his} cheek, not for comfort, {B} told the bunk across the aisle, but because it "
     "was easier than lying awake wondering where to put it. The bunk across the aisle said nothing. In the morning "
     "there was a crease in {B_his} face the exact shape of it, and {B} wore the crease all day like a letter."),
]

# ---------------------------------------------------------------------------
# grief.map: TODAY the clan raided the map where A died; B goes to the spot
# ---------------------------------------------------------------------------
POOLS["grief.map"] = [
    ("*", "sib", "FOUR MINUTES, THEN BACK",
     "The lead gave {B} four minutes. {B} spent the first walking to {site0}, the second standing where {A} had gone down, "
     "and the third doing nothing at all, because the floor still had its dark shape under the dust. At the fourth {B} "
     "said, \"Right,\" to nobody, and went back out to carry crates."),
    ("*", "par", "LUNCH AT THE SPOT",
     "{B} ate lunch in {site0}, sitting in the dust with {B_his} back against the wall, a heel of bread and a strip of "
     "dried meat. The squad ate on the stairs, out of earshot. \"Eat,\" {A} used to say to anyone who looked thin, and "
     "{B} chewed every mouthful as if it were an order, then picked up the crumbs."),
    ("*", "", "SOMEONE HAD BEEN BEFORE US",
     "Three small stones were stacked on the sill of {site0}, and under them a twist of dry grass tied with thread. The "
     "dust round them was unmarked. Nobody in the squad had come this way, and the clan had not been on {map0} in "
     "months. {B} stood a long time wondering who else had known {A}, and loved {A_him}, and whether they were still "
     "alive."),
    ("*", "love", "THE LAST VIEW",
     "{B} stood where {A} had fallen in {site0} and turned slowly, looking at everything {A} could have seen: a bent "
     "signpost, a strip of grey sky between two roofs, a gutter with a bird in it. It was nothing. It was an ordinary view "
     "of nothing, and {B} found that was the part that could not be forgiven."),
    ("*", "fri", "THE PUNCHLINE",
     "{A} had started a joke the night before {A_he} died and never finished it. In {site0}, with a Runner's blood still "
     "drying on {B}'s sleeve, {B} said the punchline out loud to the empty room. It was not funny. It had never been funny. "
     "{B} laughed anyway, once, hard, and the squad on the stairs pretended to hear nothing."),
    ("*", "men", "BY A'S BOOK",
     "{B} cleared {site0} the way {A} had taught: back to the wall, check the ceiling, count to five at every corner, "
     "never trust the quiet. It took three times as long as it needed to. At the last corner {B} said, \"Five,\" aloud, "
     "in {A}'s flat voice, and the squad, who had been getting impatient, fell silent and waited out the count."),
    ("*", "win", "A GOOD HAUL AND A COLD ROOM",
     "The raid went the way raids are meant to: nobody downed, every crate on the carts. {B} slipped back to {site0} "
     "afterwards, because for the whole length of the fight there had been no one to say that was the place. {B} stood "
     "there and told {A} it had gone well. It sounded like something said to a child, and {B} said it again."),
    ("*", "loss", "THE LAST ONE OUT",
     "The raid was lost and everyone knew it, and the order to fall back came twice. {B} held {site0} instead, because "
     "it was where {A} had died, and {enemy} were not going to walk across that floor while {B} could still stand. {B} "
     "was last through the exit with a torn sleeve. The lead did not speak to {B} for a day, which was fair and worse."),
    ("*", "", "A CLICKER FACING THE WALL",
     "A Clicker was standing in {site0}, face to the wall, swaying, almost exactly on the spot. {B} took it in one clean "
     "thrust and stood over it, breathing. It had been somebody once. They all had. {B} found {B_he} was apologising to "
     "it, and could not have said whether the apology was owed to the Clicker or to {A}."),
    ("*", "par", "SEEDS IN A CRACK",
     "{B} had carried three seeds from the camp kitchen in a twist of cloth, and pushed them one by one into the crack in "
     "the floor of {site0}, where a little light came down. Nobody would water them. Nothing would likely come up. {B} "
     "patted the dust over them with two fingers, as if tucking someone in, and left."),
    ("*", "sib", "A NAME ON THE BEAM",
     "{B} had brought a nail for it. In {site0}, on a beam at head height, {B} scratched the letters of {A}'s name, slowly, "
     "because the nail kept skidding, and then the date. The squad drifted in one by one to watch. When the last letter "
     "was done the youngest scout took the nail and, without a word, scratched a small star underneath."),
    ("*", "chi", "THE DOORWAY",
     "{B}'s feet stopped at the door of {site0} and would not go on. The squad filed past with their eyes down. "
     "After a while a lanky raider who had never spoken to {B} before came back, took {B_his} hand without asking, "
     "and said, \"Which way?\" {B} pointed. They went in together, and the raider stayed small and silent until {B} "
     "was ready to come out."),
    ("*", "love", "LYING DOWN IN THE DUST",
     "{B} lay down on the floor of {site0} in the place where the dust was thinnest, and put {B_his} cheek against the "
     "boards. It was cold. It was only a floor. {B} counted the dry beams above, thirty-one of them, until the lead's "
     "whistle came. Getting up was the hardest thing {B} did on that raid, and the raid had been hard."),
    ("*", "fri", "A TIN OF PEACHES",
     "{B} had carried one tin of peaches through three raids, saving it for a good day, and there was no good day "
     "coming. In {site0} {B} opened it with a knife, ate half with {B_his} fingers, and set the rest down with the lid "
     "propped beside it. \"Your half,\" {B} said. A rat got it in the end, and {B} found {B_he} did not mind."),
    ("*", "", "A NEST IN THE RAFTERS",
     "There was a nest in the rafters over {site0}, a real one, sticks and grey fluff, with three speckled eggs that "
     "nobody had touched. {B} looked at it for a time. Of everything that could have grown in that room, life had picked "
     "this. {B} told the squad not to fire in there, and for once nobody argued."),
    ("*", "", "WHO ARE YOU TALKING TO",
     "A scout found {B} in {site0}, speaking low toward the corner, and asked who {B} was talking to. {B} said, \"{A}.\" "
     "The scout stood there a moment and then said, \"Tell {A_him} we've got the north side,\" and went out. It was the "
     "kindest thing anyone said to {B} all month."),
    ("*", "par", "A WET CLOTH OVER THE FACE",
     "{site0} was thick with spores, a haze in the light from the broken roof. {B} wrapped a wet cloth round {B_his} face, "
     "the way {A} had once shown a whole camp how, and went in alone. The fungus had come up through the floor at the "
     "spot. {B} did not touch it. {B} said {A}'s name through the cloth, and the cloth swallowed it, and that was all."),
    ("*", "sib", "THE LAST FORTY STEPS",
     "{B} paced the way in from the street to {site0}, counting under {B_his} breath, trying to walk it as {A} had, in a "
     "hurry, with the others behind. Forty-one. Around the thirtieth {B} noticed a corner {A} could have used for cover "
     "and had not. Then there was only the last step and the floor, and {B} did not count what came after."),
    ("*", "", "A BOARD FOR THE WINDOW",
     "The window of {site0} had been broken for years, and the rain had been coming in on the spot where {A} died. {B} had "
     "brought a board and three nails for the purpose, and fitted it, crooked, in the quarter hour the raid allowed. It "
     "was a ridiculous thing to do. The room would stay dry for as long as nobody kicked it in."),
    ("*", "men", "READING TO THE WALL",
     "{A} had taught {B} to read, a page at a time, off whatever was lying around. On the wall of {site0} an old notice "
     "was still pinned, brown and curling, something about fire exits, in three languages. {B} read it aloud from the "
     "first word to the last, in the voice of someone showing off, until the lead came to find out what the noise was."),
    ("*", "win", "TOLD IT WENT WELL",
     "{B} walked past a crate of medicine in {site0} that the others were fighting over, and did not touch it. Instead "
     "{B} sat with {B_his} back to the wall for the ten minutes it took the squad to load the carts. Nobody told {B} to "
     "move. It was a clean win, the lead said afterwards, and added, \"Take the rest of the day.\""),
    ("*", "chi", "SHOWING IT THE PLACE",
     "{B} had brought {A_item} on the raid, in a pouch. In {site0} {B} took it out and turned it slowly through the room, "
     "left to right, as if it could see: the doorway, the window, the stain, the stairs. {B} said, \"This is where.\" "
     "Then {B} put it away and went back to work with a clean, empty feeling, like a pocket turned out."),
    ("*", "fri", "THEY HAD BEEN HERE BEFORE",
     "Low on the wall of {site0}, someone had scratched two initials inside a lopsided heart. {B} stared at it. It was "
     "old, from a raid long before, when {A} had thought it the funniest thing in the world, and {B} had forgotten it "
     "entirely. {B} sat down under it with a face full of laughing and crying and no way to tell which was which."),
    ("*", "sib", "TWO MINUTES AND A GUARD",
     "{B} asked the lead for two minutes in {site0}. The lead did not ask why. The biggest of the squad was sent "
     "along, and that one turned to face the street, arms folded, giving {B} the only privacy a raid allows. When "
     "the two minutes were up the big one coughed once and walked ahead."),
    ("*", "par", "SHOW ME WHERE",
     "One of the squad had been there when {A} fell, and had never spoken of it. On {map0} {B} said, \"Show me where,\" "
     "and the raider led the way to {site0} and stood off. \"Didn't make a sound,\" the raider said at last. \"Just sat "
     "down, like {A_he} was tired.\" It was better than anything {B} had imagined."),
    ("*", "love", "ALWAYS LEFT",
     "At every fork on {map0} {B} stopped and then went left, because {A} always went left, and the squad followed "
     "without argument. It was not the shortest way. It led, in the end, straight to {site0}, and {B} understood that "
     "{A} must have known the place by heart. {B} stood in the doorway a long time, then took the right-hand door out."),
    ("W", "", "THE DOG SAT DOWN FIRST",
     "{B} had brought one of the kennel dogs along on the lead, and the dog walked straight to {site0} without being told, "
     "nose down, and sat. It would not move. {A} had fed that dog out of {A_his} own ration for two winters. {B} knelt beside "
     "it with an arm around the thick neck, and the two of them stayed there, breathing, until the radio crackled."),
    ("W", "", "A MINUTE OF STATIC",
     "In {site0} {B} took the radio out of its harness, held the key down, and said nothing. A full minute of open "
     "channel went out over the stadium net to every post, nothing but hiss. Somebody in the FOB, a long way off, must "
     "have understood. The next transmission, from the tower, was a flat \"Copy, quiet minute.\" That was all, and it "
     "was enough."),
    ("W", "", "WHISTLES IN THE WINDOW",
     "The {enemy} had strung bone whistles and feathers across the window of {site0}, as if the place were theirs. {B} "
     "cut every cord, and then, standing in the middle of the room where {A} had died, crushed the whistles one by one "
     "under a heel. The squad did not mention it to Isaac. {B}'s boots stayed chalky with bone dust for the rest of "
     "the day."),
    ("S", "", "SEAWATER ON THE FLOOR",
     "{B} had carried a flask of seawater all the way from the island shore, and in {site0} poured it out in a thin line "
     "on the boards where {A} had lain, and said the prayer for the dead under {B_his} breath, the whole long one, not "
     "the short one. Wolves' boots had crossed that floor. For the length of a prayer it was clean. A whistle in the "
     "street called the squad on, and {B} answered it, once."),
    ("S", "", "A STRIP OF CLOTH ON THE NAIL",
     "{B} tore a strip from {B_his} own sleeve and tied it to a nail in the wall of {site0}, with three knots, the way "
     "the faithful mark a place where Her Light has touched the dead. It stirred a little in the broken window. \"She will "
     "find {A_him} there,\" {B} said, and the youngest of the squad, not yet old enough for the cuts, nodded as if it "
     "were plain fact."),
    ("S", "", "THE HYMN WITHOUT WORDS",
     "In {site0} {B} hummed the low hymn for the dead, the one without words that the Prophet was said to have hummed "
     "on the road, and the squad took it up from the doorway, one voice after another, until a room full of killers "
     "sounded like a choir. A Wolf patrol in the street, hearing it, thought better of coming in."),
]

# ---------------------------------------------------------------------------
# grief.vow: anger, revenge, a vow
# ---------------------------------------------------------------------------
POOLS["grief.vow"] = [
    ("*", "", "THE WHETSTONE",
     "Every night after the watch changed {B} sat on the step and worked a whetstone down the blade until the edge "
     "sang. {B} never said why. The new recruits learned to give that step a wide berth, and the camp's one old man, "
     "passing with a pipe, said only, \"It's sharp enough, you know,\" and was not answered."),
    ("*", "", "TALLY ON THE DOORPOST",
     "{B} took a knife to the doorpost of the gatehouse and cut a nick for every infected put down since the raid. By "
     "the second week there were forty-one. {B} no longer said where the nicks had started, or for whom. The post was "
     "beginning to look like a ladder going nowhere."),
    ("*", "", "A PROMISE AT THE WELL",
     "{B} made the promise at the well in the grey before dawn, to the water and the dark and nobody else: that whatever "
     "had put {A} down would be put down. It was not a speech. It was one sentence, said flat, and the bucket came up "
     "full. {B} carried it back across the yard without spilling a drop."),
    ("*", "", "THE WORST SHIFT",
     "{B} asked the quartermaster for the graveyard shift on the west wall, the one nobody took, under the dead lamp, "
     "facing the trees where the infected drifted at night. {B} kept it for a month. Nobody died on it, which the "
     "quartermaster put down to luck, and {B} put down to being awake."),
    ("*", "", "SWORN ON IT",
     "{B} laid a palm over {A_item} and swore before the fire that no one else from this camp would be left lying where "
     "{A} had been left. A few of the older hands rolled their eyes. They stopped when {B} went back through two rooms of "
     "spores for a scout nobody else would risk, and brought the scout out breathing."),
    ("*", "", "THE LIST INSIDE THE LID",
     "{B} kept a list on the inside of the ration box lid: everyone and everything that had been on that raid, the "
     "faces, the one who had run. A line was struck through each name as it was dealt with. Most were not names at all. "
     "{B} struck them out regardless, with the stub of a pencil, and the box was never opened without being looked at."),
    ("*", "", "NO SHARED FIRE",
     "{B} would not sit at the same fire as the raider who fell back on the day {A} died. Falling back was the right "
     "call, the lead said, and everyone agreed that it was. {B} got up each time the raider sat down, and ate alone on "
     "the wall for weeks, and nobody made {B} stop."),
    ("*", "", "NOBODY ELSE",
     "On the next raid a scout went down in a doorway full of Runners, and every sensible voice said to wait for cover. "
     "{B} went through the doorway instead and came out with the scout over a shoulder and a gash along one arm, shouting "
     "\"Nobody else!\" into the dark at nothing in particular. The Runners, for some reason, did not follow."),
    ("*", "", "BURNING OUT THE PUMP HOUSE",
     "{B} spent two days burning out the fungus in the old pump house at the edge of camp, with a can of lamp oil and a "
     "long pole. It was not necessary. The spores had been quiet for months. {B} burned it anyway, down to the last "
     "glowing root, and stood in the stink with a cloth over {B_his} face, watching the smoke go where the wind took it."),
    ("*", "", "A LINE OF TIN CANS",
     "{B} strung a line of wire and tin cans along the creek path at the edge of camp, the way {A} had shown, and checked "
     "it every hour. The first night it sang at three in the morning. {B} was standing over the Runner before the cans "
     "stopped rattling. \"One,\" {B} said, and wiped the knife on the grass."),
    ("*", "", "THE REPORT, THREE TIMES",
     "{B} went through the raid report with the lead line by line, three times, asking where each person had stood, what "
     "the light was like, which way the door opened. The lead answered patiently. On the third pass {B} stopped and said, "
     "\"It was nobody's fault,\" in a voice like a thing being nailed shut. Then the questions started again."),
    ("*", "", "THE SHINGLES ON THE EAST SHED",
     "{B} told the empty bunk that the east shed would be roofed by first frost, the shed {A} had started and left "
     "half-shingled. It was not revenge, not a vow in any proper sense, only a promise, and promises were the one thing "
     "{B} could still keep. {B} was up on the rafters at dawn with a hammer, and the first shingle went on crooked."),
    ("W", "", "A NAME ON THE NORTH PATROL",
     "{B} stood in line in the stadium tunnel to sign for the north patrol, the one that walked the Scar border and did not "
     "always come home. The clerk looked up and asked if {B} was sure. {B} took the pen. The {enemy} would be met, one "
     "at a time, in the order they came, and {B} did not care who watched."),
    ("W", "", "THE WHISTLE STRING",
     "{B} strung the bone whistles of every Scar put down since the raid on a leather cord, one for each, and hung the "
     "cord over the bunk. Eleven by the third week. The younger recruits eyed it with respect; the older ones said "
     "nothing. It rattled when the door opened, which {B} liked, because it meant nobody could come in unheard."),
    ("W", "", "THE PUP THAT BIT",
     "{B} asked the kennel master for the pup from the grey bitch's litter, the one that bit, and began training it to "
     "the smell of Scar-cloth: woodsmoke, pitch, old blood. By the fourth week it pulled hard on the lead at the scent of "
     "a captured tunic and howled. The kennel master said that was a good dog, and then, kindly, that it was not the "
     "dog's fault."),
    ("W", "", "ISAAC'S PATIENCE",
     "Isaac told the camp that the war would be won in time, with numbers, with ground. {B} said nothing. {A} had "
     "believed all of it, once. The next morning {B} was at the quartermaster's cage, asking for ammunition and the map of "
     "the river crossings where the Scars slipped through by night, and no officer thought it wise to ask what for."),
    ("S", "", "BEFORE THE PROPHET'S TREE",
     "{B} knelt at the old tree where the camp left cloth strips for the Prophet, and swore in a low steady voice that "
     "Her Light would see the Wolves answer for {A}. The Elders, passing, did not correct {B}. They said only that wrath "
     "could be a prayer, so long as it did not outrun the one who prayed."),
    ("S", "", "THE HEAVY HAMMER",
     "{B} asked the Elders for a hammer, a real one, the heavy sort kept for the front line, and a place on the next raid "
     "against the Wolves' camp. The Elders weighed the request in a long silence. Then they handed it over, and told {B} "
     "to carry it for a month before using it, so that {B} would know exactly what it weighed."),
    ("S", "", "A KNOT FOR EACH",
     "{B} tied a knot in a cord at the belt for every Wolf who fell to {B_his} hand, slowly, with a murmured word for "
     "{A}. It was not boasting. The faithful keep such tallies for the day of reckoning. By the third week the cord was "
     "heavy enough to swing when {B} walked, and the children moved aside for it."),
    ("S", "", "A FORMER WOLF AT THE FIRE",
     "There was a man in camp who had run with the Wolves once and come over, welcome by the Elders' word. {B} was "
     "civil to the man and no more. Every morning {B} saw the badge that man used to wear, and every morning the "
     "Prophet's teaching on mercy lay on {B_his} tongue like a stone that would not go down. The man understood, and "
     "kept to the far side of the fire."),
]

# ---------------------------------------------------------------------------
# grief.ritual: the camp remembers A
# ---------------------------------------------------------------------------
POOLS["grief.ritual"] = [
    ("*", "", "A NAME ON THE LONG BEAM",
     "The camp's carver cut {A}'s name into the long beam of the common room, between a hunter and a child who had died "
     "of the cough, and got the last letter wrong. Nobody liked to say. {B}, finally, took the chisel and put it right, "
     "badly, so that the name now has a scar through it. It looks right, everyone said, which was not quite what they meant."),
    ("*", "", "SOUP THE WRONG WAY",
     "The cook tried to make {A}'s soup from the one recipe nobody had ever written down, and got it wrong. Everyone said "
     "it was fine. {B} said, \"It needs more pepper,\" and the cook said, \"Then you do it,\" and they stood side by side at "
     "the pot, stirring, arguing about pepper until dark. It was never right. It was the best soup of the year."),
    ("*", "", "THE CHAIR BY THE STOVE",
     "Nobody sat in {A}'s chair by the stove. Newcomers were steered round it, the way you steer people round a hole in "
     "the floor. One night a trader, dead tired, simply sat down in it. The room held its breath. Then {B} said, \"It's "
     "fine. {A_he} would have told you to put your feet up,\" and the trader, not understanding a word, did."),
    ("*", "", "THE SHEEP VERSE",
     "{A} could never remember the words of any song and made them up. The night the news came someone started the one "
     "about the lighthouse and got it wrong, and everyone sang it wrong on purpose, loudly, until they reached {A}'s own "
     "terrible verse about a sheep. {B} was the only one who knew it. {B} sang it alone, first, and then everyone."),
    ("*", "", "A BREATH FOR THE NAME",
     "At morning roll call the roll-keeper read {A}'s name out, as the rota required, and the silence that followed "
     "was written down as an answer. By the fifth morning the whole camp had learned to leave a breath for it. A boy "
     "of seven, new to the rule, once answered \"Here\" for {A}, loudly. Nobody corrected the boy."),
    ("*", "", "A STONE ON THE SHELF",
     "On the long shelf above the door every dead person had a stone: smooth, from the river, one each. {B} took an "
     "hour to choose {A}'s from forty. It was grey with a white vein running straight across, like a road on a map. "
     "The shelf was a dreary place on the whole, and {A}'s stone was set at the end, a little apart, where {A} had "
     "always liked to sit."),
    ("*", "", "THE LAST BOTTLE",
     "There was one bottle of something strong left in camp, kept for the worst day, and the camp voted to open it for "
     "{A}. It was thin and sour and tasted of the cellar it came from. Everyone drank a capful. {B} drank the last of it "
     "and said, \"{A} would have complained about this,\" and the whole room laughed until it hurt."),
    ("*", "", "THE BUNK MADE UP",
     "For three nights the bunk stayed as {A} had left it, blanket thrown back. On the fourth {B} and two others "
     "made it up properly, tight, and left it for whoever needed it next. The next was a ragged boy who came in off "
     "the road at midnight. The boy slept in {A}'s blanket without ever knowing, and in the morning {B} brought the "
     "boy breakfast and said nothing."),
    ("*", "", "THE JAR OF BUTTONS",
     "Somebody started a jar of buttons: one from the clothes of each person lost, cut off by someone who loved them. "
     "{B} cut {A}'s from a shirt that had come back from the raid, a round brown button with four holes. The jar lived "
     "on the windowsill. On bad days the small children shook it to hear the little brave sound."),
    ("*", "", "THE GAME BEHIND THE WOODSHED",
     "The younger children started a game in which one of them played {A} and did something heroic and ridiculous. {B} "
     "went over to put a stop to it, and stood at the fence instead, and watched a six-year-old die slowly and "
     "dramatically behind the woodshed, be revived, and die again. In the end {B} gave them better lines."),
    ("*", "", "ONE TRUE THING",
     "They had one candle stub left in camp, an inch of blue wax from a drawer in the old world. It was lit at dusk and "
     "burned as long as it took each person to say one true thing about {A}. It was a long candle that night. {B} went "
     "last and could not find the thing, and the flame guttered, and {B} said, \"{A_he} was wrong about everything and "
     "I would have followed {A_him} anywhere.\""),
    ("*", "", "THE GREEN PEG",
     "{A}'s peg stayed on the line, the green one, and nobody used it. One windy day it took off down the yard and a "
     "dozen people chased it, laughing, tackling, a bedsheet coming loose, a cook with a ladle in mid-air. {B} was the "
     "one who caught it. They put it back on the highest wire, where it could be seen."),
    ("*", "", "A CONTEST OF BAD MEMORIES",
     "At the wake, on {B}'s suggestion, everyone told the worst thing {A} had ever done. The theft of the dried apples. "
     "The wrong turn on the bridge. A bet lost in the first week and paid off in boot polish. It went on for two hours, "
     "and nobody wept, and at the end somebody said, \"We were lucky,\" and nobody asked what was meant."),
    ("*", "", "THE HOOK BY THE DOOR",
     "{A}'s coat hook by the door stayed empty. Visitors took it for a rule. Every morning someone hung a small thing "
     "on it: a wrapper, a sprig, a bent nail, an oak leaf, a feather. By the end of the month it held a small bundle of "
     "nothing much, and {B}, who had hung nothing yet, took off {B_his} own scarf, hung it there, and left it."),
    ("W", "", "WHITE PAINT ON THE TUNNEL WALL",
     "The wall of the stadium tunnel is where the FOB paints its dead: name, rank, date, in white. {B} painted {A}'s "
     "while the sergeant held the lamp. Beneath it someone had added a small dog's paw, which meant nothing in "
     "particular, and which made the whole wall look like a family. {B} said, \"That's right,\" and left the brush "
     "in the bucket for the next."),
    ("W", "", "THE CALL SIGN RETIRED",
     "{A}'s call sign was retired the way Isaac has them retired: read out on the net at midnight, three times, by the "
     "person who knew {A_him} best, which meant {B}. {B} read it flat, as ordered. On the third time the voice cracked. "
     "Every post on the net held the silence for a full minute, and a dog started up on the south wall, and then another."),
    ("W", "", "THE GAP IN THE RIFLE RACK",
     "The rifle rack by the gate had a gap where {A}'s rifle had stood, and the armourer would not fill it. For a week "
     "the gap stayed, with a strip of tape across it and the name in grease pencil, and every patrol that went out "
     "touched the tape on the way past without ever agreeing to. {B} touched it last, and left a thumbprint of oil."),
    ("S", "", "A LAMP ON THE WATER",
     "At dusk the camp carried a lamp down to the shore for {A}, a rag in a jar of seal oil, and floated it out on a "
     "plank. The faithful stood in a line along the water and whistled one low note, and the lamp went out toward the "
     "island. {B} stood at the edge with wet boots until it could not be told from the stars."),
    ("S", "", "STRIPS ON THE PROPHET'S TREE",
     "Each of the faithful tore a strip from a sleeve and tied it to the Prophet's tree for {A}, a hundred small colours "
     "stirring in the wind. {B} tied the last, a strip from {A}'s own shirt, with three knots, and said what is said. "
     "The Elders added that the dead are not gone but only ahead. {B} thought about that for a good while."),
    ("S", "", "A BOWL FOR THE ONE AHEAD",
     "At the evening meal the Elders set a bowl at the end of the table for the one who was gone. Nobody ate from it, "
     "and at the end it was cleared away with the others. This was the custom. It was the first time {B} understood what "
     "the custom was for, which was to give the hands something to do with the loss."),
]

# ---------------------------------------------------------------------------
# grief.end.ok: B comes back to life a little, carries A on
# ---------------------------------------------------------------------------
POOLS["grief.end.ok"] = [
    ("*", "", "A SECOND BOWL, ON PURPOSE",
     "For no reason at all {B} sat down at the common table, ate a whole bowl, and asked for another. The cook did not "
     "look up, only ladled, and put the ladle down very gently, as if the pot were asleep. {B} was ashamed to be hungry, "
     "and ate it anyway. {A} would have kicked {B_him} under the table for doing anything else."),
    ("*", "", "THE KNOT THAT DOES NOT SLIP",
     "A boy asked {B} how to tie the knot that does not slip. {B} did not know it was {A}'s knot until {B_his} "
     "fingers made it, under, over, twice through, and stopped. The boy waited. {B} showed the boy again, slower, "
     "and the knot held. It held for the rest of the winter, on the boy's pack, and nobody ever tied it differently."),
    ("*", "", "BREAD, FOR ONCE RIGHT",
     "{B} had tried {A}'s bread three times and burned it twice. The third loaf came out soft, with a crust that crackled "
     "like ice on a puddle. {B} stood by the oven with it in both hands, and for the first time in weeks nothing hurt. "
     "Then it did, a little, which was fine. The camp ate it in four minutes."),
    ("*", "", "A TUNE ON THE NIGHT WATCH",
     "{B} started humming on the night watch, a thin tuneless thing, without knowing whose it was, and the sentry on "
     "the next post leaned out to ask what the song was. \"Don't know,\" {B} said, and hummed it all the way to dawn, and "
     "found that it no longer went through {B_his} ribs like a splinter."),
    ("*", "", "GARLIC THROUGH THE FROST",
     "{B} planted a row of garlic along the south fence in the cold mud, using {A}'s dibber, which was a sharpened stick. "
     "Nobody thought it would take. It took. By the end of the month there were green shoots through the frost, and the "
     "whole camp walked past to look and said nothing, because nothing was needed."),
    ("*", "", "A DRY SOCK AND A HEEL OF BREAD",
     "A frightened girl came in off the road with a blistered foot, and {B} found {B_himself} doing for the girl "
     "exactly what {A} had once done for {B}: a dry sock, a heel of bread, a wordless shove toward the fire. It was "
     "not planned. {B} noticed only afterward, standing alone in the yard, with a feeling like standing in {A}'s "
     "boots."),
    ("*", "", "THE OLD TRICK AT THE CARD TABLE",
     "{B} sat down at the card table for the first time since and won two hands with {A}'s old trick, a sigh at just the "
     "right moment. The table groaned. \"That's {A}'s,\" somebody said, outraged, and {B} said, \"It was,\" and raked in "
     "the winnings: two buttons and a bent nail. It was the nicest thing that had happened in weeks."),
    ("*", "", "THE DRAINS UNDER THE MARKET",
     "{A} had left a hand-drawn map of the drains under the market, half inked, the western tunnels a blank. {B} took it "
     "on the next raid, walked the tunnels with a lantern, and filled them in. The lines are not as neat as {A}'s. They "
     "go to the same places. The map hangs in the quartermaster's hut now with both hands showing in it."),
    ("*", "", "A WET DOG ON THE ROAD HOME",
     "On the road home a wet dog shook itself all over the lead scout, and {B} laughed, a real laugh, loud and out of "
     "control, and the whole squad stopped to stare. Then they began laughing too. It went on until a Runner's scream "
     "somewhere far off cut it short. {B} wiped {B_his} eyes. \"{A} would've laughed,\" {B} said, and nobody argued."),
    ("*", "", "TWO NOTES FROM THE WALL",
     "{A}'s two-note whistle had been the camp's call for \"all clear\" for years, and nobody had dared use it since. On a "
     "still morning {B} stood on the wall and whistled it, thin and a little flat, over the yard. A second whistle "
     "answered from the east shed, then a third. It was only a signal. But it had come back."),
    ("*", "", "SAID WITHOUT STOPPING",
     "{B} said {A}'s name in the middle of a sentence and did not stop. \"As {A} used to say,\" {B} said, and went on "
     "cutting beans. The cook, who had been waiting for a month, laid down the knife and turned to stir a pot that did "
     "not need stirring."),
    ("*", "", "OATS FOR THE GOAT",
     "{A} had fed the camp's one goat every morning from a handful of {A_his} own oats, and the goat had waited at the "
     "fence for four days. On the fifth {B} came with a handful from {B_his} own bowl. The goat butted {B} hard in the "
     "thigh, once, in rebuke, and then ate."),
    ("*", "", "NOON, AND NO ONE WOKE ME",
     "{B} slept through a whole night for the first time, and woke at noon to find the next bunk had been moved a foot "
     "closer, someone's idea of company, with a blanket tucked round {B_his} shoulders and a mug of cold tea at the "
     "pillow. It was the first morning since the raid that had not felt like an insult."),
    ("*", "", "THUMB BEHIND THE BLADE",
     "{B} showed a ten-year-old how to whittle the way {A} had: thumb behind the blade, away from the body, slow. "
     "The boy got cut on the second go and did not cry, and {B} bound it up, and heard {B_himself} say, \"{A} did "
     "that too,\" and then kept on talking about {A}, easily, until the lamp was low. Nobody had let {B} talk that "
     "long before, and {B} had not known there was so much."),
    ("*", "", "FOUR LINES ON A RATION SLIP",
     "{B} wrote four lines on the back of a ration slip to whoever might still be waiting for {A} somewhere: that {A} "
     "had been fed, laughed with, missed. There was no way to send it. A trader going east took it for a button and a "
     "favour, and {B} did not ask whether it would arrive. It was enough to have written \"was loved\" in a hand that "
     "did not shake."),
    ("*", "", "THE LONG WAY ROUND",
     "At the fork on the way home {B} said, \"Not that way,\" and led the squad round by the long road. It cost an hour. "
     "Nobody saw the Bloater asleep in the underpass, so nobody knew what it had saved. {B} only wanted, for once, to "
     "take the careful way, as {A} had always insisted. In camp {B} said nothing, but put a coin in {B_his} pocket for it."),
    ("W", "", "THE PUP WITH THE BAD NAME",
     "{B} went down to the kennel at feeding time and was bitten, bumped, and loved, in that order, by the pup {A} had "
     "named. It still answered to the name {A} had given it, which was a terrible one. {B} took the lead from the kennel "
     "master and walked it round the stadium ring, twice, fast, and the pup pulled and {B}, for once, let {B_himself} "
     "be pulled."),
    ("W", "", "ISAAC'S ONE WORD",
     "Isaac's morning inspection came down the line, stopped at {B}, and took in the boots, the rifle, the face. \"Better,\" "
     "Isaac said. That was all. {B} had not known anyone was watching. It was the first praise in a long month and it "
     "arrived like a hand on the shoulder, and {B} stood straighter than {B_he} had in weeks."),
    ("S", "", "THE MORNING PRAYER",
     "{B} was asked to lead the morning prayer, which had been {A}'s place in the rota, and said the old words in a "
     "voice that cracked on the second line and held on the third. The faithful answered together. When it was done an "
     "old Elder touched {B}'s cheek, over the scars, and said, \"She hears you.\" {B} did not weep. {B} went down to "
     "feed the boats."),
    ("S", "", "OARS WORN TO ANOTHER'S HANDS",
     "{B} took {A}'s place at the oars of the supply boat, the long crossing before dawn. The oars had been worn to the "
     "shape of {A}'s hands and did not fit. By the fifth crossing they did. The crew rowed in silence and sang on the "
     "last stretch, and {B} sang with them, a word behind the others, as one sings at the back of a choir."),
]

# ---------------------------------------------------------------------------
# grief.end.bad: B does not come back
# ---------------------------------------------------------------------------
POOLS["grief.end.bad"] = [
    ("*", "", "THE BOWL SENT BACK",
     "For two weeks {B}'s bowl came back from the table as full as it went. The cook stopped scolding after the first "
     "day and began serving the portion on a smaller plate, as if that might help. It did not. {B}'s belt went in a hole, "
     "and then another, and the camp watched with the helpless faces of people at a window."),
    ("*", "", "FIRST THROUGH EVERY DOOR",
     "{B} took the point on every raid, without a mask, and went through doorways like someone late for an appointment. "
     "The squad stopped assigning anyone behind {B}. \"Lucky,\" said the lead, and the word was meant as a warning and "
     "heard as a compliment. Twice that month {B} went down. Both times {B_he} was angry to be pulled up."),
    ("*", "", "A VOICE LIKE A DOOR",
     "When a boy cried over a skinned knee in the yard, {B} said, \"Everyone loses somebody. Get up.\" The yard went "
     "silent. Nobody had heard {B} speak like that, and the boy stared with mouth open. {B} walked away, not "
     "quickly, and did not look back, and for the rest of the day nobody asked {B} for anything."),
    ("*", "", "YOU KNOW WHO",
     "{B} would not say {A}'s name. When it came up, {B} left the room; when someone said it carelessly, {B} stopped "
     "chewing. The camp learned to say \"you know who\", and the phrase grew a weight that was worse than the name. By "
     "the sixth week a child said it at the fire without thinking, and {B} said, \"Don't,\" and the fire seemed to hold still."),
    ("*", "", "THE BUNK NOBODY COULD HAVE",
     "{B} kept {A}'s bunk as it was, week after week, and slept on the floor beside it. When the cold came and the camp "
     "was short of beds, nobody dared say so. People gave up places for newcomers and sat in the passages, while {B} "
     "stood at the foot of the bunk and said, \"No.\" Eventually the quartermaster stopped putting the question."),
    ("*", "", "THREE RAIDS WITHOUT A WORD",
     "{B} came back from three raids in a row without having spoken to anyone on the squad, and was not missed. On the "
     "fourth the lead asked plainly whether {B} wanted to stay home. {B} said, \"Whatever's easiest,\" and the lead said, "
     "\"That's not an answer,\" and {B} shrugged. That was when the lead stopped hoping."),
    ("*", "", "THE SHORT FIGHTS",
     "{B} picked fights, small ones, over a ration, a turn at the stove, a look. They were short because the other "
     "party always backed off, and {B} was left standing with fists up and nobody to hit. After a month people ate with "
     "their backs to {B}. The cook kept a roll of bandage by the pot, and it was used on {B}'s hands more than anyone's."),
    ("*", "", "THE KNIFE BY THE PILLOW",
     "{B} cleaned the same knife every night until the blade wore thin, and slept with it by the pillow, and woke at every "
     "creak. The camp said {B} was only alert. Perhaps. But {B} was alert in the way of something in a trap, and on the "
     "sixth night of fever {B} called {A}'s name loudly enough to wake the east hut, and the east hut did not complain."),
    ("W", "", "ISAAC'S WORD FOR IT",
     "Isaac called {B} to the office under the stands and told {B} to rest from the front. {B} said that rest was for "
     "the dead. Isaac said, \"Then take it for the living,\" and {B} saluted, and was back on the wall by dusk. A good "
     "soldier, the officers said. It was a long way from the best word for it."),
    ("W", "", "THE QUIET SENTRY",
     "{B} took every night watch on the stadium roof, alone, with the rifle across the knees and the radio turned low. "
     "The sentries on the next posts began to call across, to check. {B} stopped answering. In the end they climbed up "
     "to look and found {B} awake, dry-eyed, staring at the Scar side of the river as if reading it. \"Fine,\" said "
     "{B}, and that was the whole conversation."),
    ("S", "", "THE ELDERS ASKED FOR WORDS",
     "The Elders asked {B} to speak of {A} at the evening prayer, and {B} stood and said nothing for a long while, and "
     "sat. The next night the same. By the third the faithful stopped asking. {B} still came to every prayer and sat "
     "at the back, holding the Prophet's name in the mouth like a pebble. Her Light waits, the Elders said. {B} was not "
     "sure that it did."),
    ("S", "", "THE HAMMER GOES IN FIRST",
     "{B} went first through every breach on the raids against the Wolves, hammer swinging before the whistle, and "
     "stopped waiting for the signal. The raid leader scolded and {B} said, \"Yes,\" and did it again. The faithful called "
     "{B} fearless, and then braver than was healthy, and then, in lowered voices, something else, the word one uses for "
     "a blade that cuts the hand that holds it."),
]

# ---------------------------------------------------------------------------
# grief.kid: a child grieving A
# ---------------------------------------------------------------------------
POOLS["grief.kid"] = [
    ("*", "Bkid par", "THE QUESTION AT BEDTIME",
     "Every night {B} asked the same thing at bedtime: was {A} coming back? Every night the answer was no, softer each "
     "time. On the ninth night the answer was only a hand on {B}'s hair. On the tenth {B} did not ask. {B} rolled "
     "toward the wall and said, in a very small voice, \"Don't you go too.\""),
    ("*", "Bkid par", "BETWEEN THE FLOUR SACKS",
     "{B} was found in the pantry between the flour sacks, curled up, with {A}'s scarf over {B_his} face. Nobody dragged "
     "{B} out. The cook sat on a barrel outside the door and peeled potatoes for an hour, slowly, and remarked loudly "
     "to nobody that a person could stay in there as long as they liked, there was plenty of room."),
    ("*", "Bkid par", "A DRAWING IN COAL",
     "{B} drew {A} on the wall of the bunkhouse with a lump of coal, huge, with the wrong number of fingers and a very "
     "happy face. Someone went to scrub it off. A scout stopped them. By the end of the month the drawing had grown a "
     "house, a dog, and an enormous sun, and half the camp had signed their names in the corner."),
    ("*", "Bkid par", "BOOTS TOO BIG",
     "{B} wore {A}'s boots every day, stuffed with rags at the toes, clomping through the yard like a small giant. "
     "Nobody told {B} they were too big. The cobbler cut insoles from a tyre and fitted them in, in silence, and "
     "{B} tried them out in the mud and said, \"They're better,\" with the look of a proud old man."),
    ("*", "Bkid par", "COUNTING ON THE FENCE",
     "{B} played a game in which {A} was only late. Every dusk {B} climbed the fence and watched for a figure on the "
     "road, counting to a hundred and then again. The grown-ups found {B} there night after night and let {B} keep the "
     "counting. On the twentieth night {B} stopped at forty, climbed down, and walked in to supper without being told."),
    ("*", "Bkid sib", "FEET OVER THE EDGE",
     "{B} and {A} had always shared a bunk, one above and one below, and now the top was empty. {B} would not sleep "
     "beneath it. For a week {B} slept in the passage with a blanket over the head, until a scout climbed into the top "
     "bunk and let {B_his} boots hang over the edge, so that {B} could look up and see feet."),
    ("*", "Bkid sib", "A KNOCK NOBODY ANSWERED",
     "{A} and {B} had a secret language of knocks and clicks, and {B} went round the camp using it, to the sentry, "
     "the cook, the dogs, the water barrel. Nobody answered. At last one of the old hands, who had been listening "
     "all along, tapped back the one reply that could be guessed, slow, wrong, near enough. {B} sat down on the step "
     "and cried, and the old man sat with {B_him} and tapped again."),
    ("*", "Bkid sib", "BEHIND THE RAIN BARREL",
     "{B} insisted on playing hide and seek with the other children, and when it came to {B_his} turn to seek, went "
     "straight to every place {A} had ever hidden. The third was behind the rain barrel. {B} looked behind the "
     "barrel for a long time. Nobody told {B} to stop. The others came out of their places and stood around, and one "
     "asked quietly if {B} wanted to hide this time."),
    ("*", "Bkid sib", "TWO HEAPS ON THE GROUND",
     "{B} divided {A}'s few things into two heaps, one for {A} and one for {B}, with great care and a strong sense of "
     "justice. The heaps were not even. {B} kept correcting them. When {A}'s pile had grown to most of everything, {B} "
     "sniffed, carried it to the fence, and set it in a neat line along the post where the sun would touch it first."),
    ("*", "Bkid", "THE GOOD CHILD",
     "{B} did every chore at once, without being asked. Beds made, water hauled, no noise at night, never a complaint. "
     "The grown-ups, who knew about good children, began to worry. It was the cook who dropped a bowl on purpose, and {B} "
     "did not clean it up. \"Good,\" said the cook. \"Now be a child.\" {B} broke the second bowl on purpose, and cried."),
    ("*", "Bkid", "A STONE IN EACH POCKET",
     "{B} collected stones from the yard and carried them, one in each pocket, because a boy from the next hut had said "
     "the dead like heavy things. By the end of the week {B}'s trousers hung round {B_his} knees. A scout took the stones "
     "out one at a time and laid them in a line on the wall, and said they could stay there, where {A} could see them "
     "better."),
    ("*", "Bkid", "THE SIMPLE ANSWER",
     "A younger child asked {B} where {A} had gone, and {B} said, flatly, \"Dead.\" The younger child nodded, satisfied, "
     "and went back to digging. {B} stood amazed at how simple it had been, and then more amazed that it did not get "
     "lighter. A grown-up found {B} later, sitting by the pen, and sat down without speaking, and that was the better answer."),
]

# ---------------------------------------------------------------------------
# mem.map: the clan raids the map where A died (nobody bound to A is alive); C remembers
# ---------------------------------------------------------------------------
POOLS["mem.map"] = [
    ("*", "C", "TELLING THE NEW ONES",
     "On the way up to {site0} {C} told the two recruits who {A} had been, in order, flatly: what {A} carried, where {A} "
     "came from, the stupid thing {A} said the morning of the raid. The recruits listened the way people listen to a "
     "story about a stranger. At the doorway {C} stopped talking, and the recruits, who were not stupid, stopped too."),
    ("*", "C", "SIXTY SECONDS",
     "{C} asked the squad to wait outside {site0}, and nobody asked why. {C} stood in the spot where {A} died for "
     "exactly as long as it takes to count to sixty, then came out and said, \"Right,\" and the raid went on as if the "
     "room were not special. It was. Everybody carried the crates a little more carefully for the next hour."),
    ("*", "C", "THE WRONG ROOM",
     "{C} had been sure it was {site0}. It was the next room along. Everything about that day had gone soft in memory, and "
     "{C} stood in the real place with a small shock, as if {A} had moved. The mistake nagged for the rest of the raid. "
     "It was proof of how much time had passed, and {C} did not like having it."),
    ("*", "C", "A THING POINTED AT",
     "{C} climbed to the roof over {site0} to look for what {A} had pointed at in the last minute before it all started. "
     "{C} had never been sure what it was. There was only a water tank, a dead aerial, and the grey spread of the bay. "
     "It was probably the water tank. {A} had always liked water."),
    ("*", "C", "A PATCH ON THE BOARDS",
     "The dark patch on the boards of {site0} had gone brown and then grey, with the grain of the wood showing "
     "through, and {C} stood beside it with both hands in {C_his} pockets. A scout asked what it was. \"{A}. A "
     "friend,\" {C} said, and went to see about the crates."),
    ("*", "C", "ONE CIGARETTE, SAVED",
     "{C} had saved a single cigarette for the day the clan went back to {map0}. It was dry and bent and lit on the "
     "third match. {C} smoked it in {site0} the way {A} used to, held at the very end, with an air of disapproval, "
     "coughed, and stubbed it out carefully on the wall. \"Terrible habit,\" said a scout. \"Terrible person,\" said {C}, "
     "and meant it as a compliment."),
    ("*", "C", "THE GOOD LIGHT",
     "{C} kept glancing at the window of {site0} all through the raid, and when asked said only that {A} used to say the "
     "best light in the district came through that glass in the late afternoon. At four the sun did strike through it, "
     "pale and slanting, across the floor. {C} stopped work to watch it, and the squad, one by one, did too."),
    ("*", "C", "A CROSS IN PENCIL",
     "The squad's old hand-drawn plan of {map0} had a tiny cross at {site0}, in {A}'s writing, and a note: \"don't go "
     "in alone\". {C} had always meant to rub it out. Today {C} went over the cross in fresh pencil instead, so that it "
     "would show for whoever carried the plan next."),
    ("*", "C", "CHECKING FOR SOMEONE ELSE",
     "At the threshold of {site0} {C} made the squad wait while {C} tested every board with a toe and ran a hand along "
     "the wall. Nobody asked why. {A} had gone through that door in a hurry without checking, and {C} had been four steps "
     "behind. {C} checked for {A}, belatedly, and then let the others in."),
    ("*", "C", "A TUNE ON THE STAIRS",
     "Somebody on the squad whistled on the stairs of {site0}, and {C} snapped at them to stop, then put a hand over "
     "{C_his} mouth. It was the tune {A} always whistled, and the whistler could not have known. The whistler "
     "apologised. \"No,\" {C} said. \"Go on.\" The whole squad went up behind a tune that was not theirs, and let it "
     "belong to {A} for as long as the stairs lasted."),
    ("*", "C", "SWEEPING A CLEAN FLOOR",
     "{C} swept the floor of {site0}, where {A} had died, with a branch for a broom, and there was nothing wrong "
     "with the floor. It took ten minutes. The squad stood about with their weapons and pretended there was a "
     "reason. It was a poor day for sweeping and nobody said so. When the dust lay still again {C} took off a glove, "
     "laid a palm on the boards, and was done."),
    ("*", "C", "A SENTENCE LEFT OPEN",
     "In {site0} {C} began to tell the squad what {A} had said just before it happened, and stopped halfway through the "
     "sentence, and shook {C_his} head. It was better untold. The squad understood that too, and left the sentence "
     "hanging half open in the room, where it belonged."),
    ("*", "C", "NOT TODAY",
     "The quartermaster had kept {A}'s name on the raid roll for three years after, struck through, and still read it "
     "out by habit whenever the squad was told off for {map0}. {C} was the only one who answered, from the back, \"Not "
     "today.\" It had become a ritual neither of them had ever agreed to."),
    ("*", "C", "A COMPLAINT FROM THE DOOR",
     "\"{A} would have hated it here,\" {C} said, looking round {site0}, at the stained ceiling and the cheap shelving. "
     "\"Hated it. Would have complained from the door to the exit.\" The squad waited. \"I miss that,\" said {C}, meaning "
     "the complaining, and went to see about the supply carts."),
    ("*", "C", "NOT RESTING",
     "{C} sat down on a crate in {site0}, took off a boot, shook out a pebble, put the boot back on, and went on sitting "
     "long after it was necessary, in the particular silence of someone who is not resting. The squad hung in the "
     "doorway. They knew only a little of the story: that someone had died in that room, and that {C} had known {A_him}."),
    ("*", "C", "THE NORTH STAIRS",
     "It was the first time {C} had been on {map0} since the raid on which {A} died, and the first thing {C} did was "
     "ask a recruit to check the north stairs. The recruit asked why. \"I can't,\" {C} said, simply. The recruit went, "
     "and {C} stood at the foot with a gloved hand on the rail, breathing out. The stairs were fine. They were only stairs."),
    ("*", "C", "A COIN IN THE CRACK",
     "{C} pressed a coin from the old world into the crack between two boards in {site0}, an ordinary copper coin worn "
     "to a face you could no longer make out. It was not for luck or for anything. It was a way of leaving a little of "
     "the world behind in the place where {A} had left all of it."),
    ("*", "C", "HOW IT HAPPENED, IN FOUR SENTENCES",
     "The youngest of the squad asked {C} outright, in {site0}, in front of everyone, how {A} had died. {C} told it "
     "plainly, with no flourishes, in four sentences. When it was over the youngest said, \"I'm sorry,\" and {C} said, "
     "\"Thank you,\" and found that {C_he} meant it. It had been a long time since anyone had asked."),
    ("*", "C", "IN DAYLIGHT ONE MORE TIME",
     "{C} had brought {A_item}, which nobody had claimed after {A} died, and held it up at the window of {site0} so it "
     "could catch the light of {map0} once more. A raider asked if it was lucky. \"No,\" {C} said. \"{A} liked to see it "
     "in daylight.\" Then it went back into the bag."),
    ("W", "C", "WHITE CHALK, SMALL",
     "The stadium kept its dead on a roll in the armoury, and {C} had signed {A}'s line that day. At {site0} on {map0} "
     "{C} took a stub of chalk and wrote the date on the wall, small, and under it {A}'s service number, which {C} had "
     "been saying over to {C_himself} for weeks. It was the only graffiti in the place that was meant."),
    ("W", "C", "A DOUBLE CLICK FOR HOME",
     "{C} left the squad's radio on, tuned to the old channel, in the doorway of {site0} for a full minute while the "
     "others loaded. Nobody was on it, nobody talking. It was the channel {A} used to key at the end of every patrol, a "
     "sharp double click for \"home\". {C} keyed it once. And once more."),
    ("W", "C", "ASH OVER THE SPOT",
     "The Scars had left their mark on the wall of {site0}, a rough crescent in ash, directly over the place {A} had "
     "died. {C} did not scrub it. {C} stood in front of it, and laid a hand against the ash, and in the end drew it "
     "clean in one stroke with the flat of a knife. The squad understood, and no one made a joke."),
    ("S", "C", "FOREHEAD, LIPS, CHEST",
     "At {site0} the squad stopped in a line and the oldest of the faithful touched forehead, then lips, then chest, "
     "as is done for those who walk ahead, for {A} here. {C} was last, and slowest. Behind them the broken window "
     "let in the wind from the water. It said nothing in particular. The faithful took it for an answer."),
    ("S", "C", "A PRAYER NOT IN THE BOOK",
     "{C} knew {A}'s own prayer, the one that is not in the book, because {A} had said it aloud every night from the "
     "next bunk. In {site0} {C} said it, wrong in two places, and the squad, who had never heard it, answered \"So be "
     "it\" at the end. It was the first time anyone but its owner had said it."),
    ("S", "C", "THE BOW ON THE SILL",
     "{C} laid {C_his} bow across the sill of {site0} for the time of one slow breath, as is done to tell {A} that "
     "the fight goes on. A scout beside {C} did the same with a machete, and then they all did, one blade after "
     "another on the sill, until the window was edged in iron and the Wolves' road outside was entirely forgotten."),
]

# ===========================================================================
# SEEKERS: A is the newcomer, Q the person A is looking for (not in camp)
# ===========================================================================

# ---------------------------------------------------------------------------
# seek.arrive
# ---------------------------------------------------------------------------
POOLS["seek.arrive"] = [
    ("*", "", "A PHOTOGRAPH WORN TO FELT",
     "{A} came in at dusk with {A_item} and a photograph worn to felt along the folds: {A_his} {Q_rel}, {Q}, squinting "
     "at a lake. {A} showed it to the gate guard, then the cook, then a goat. By the time {A} reached the fire it had "
     "been passed round the whole camp, and nobody had seen {Q_him}. {A} thanked them as if they had."),
    ("*", "", "CHALK ON THE GATEPOST",
     "{A} chalked {Q}'s name on the gatepost the first morning, small, with the words \"looking for\" and the name of "
     "{A_from}. A scout rubbed it out, taking it for a boundary mark, and {A} chalked it again without a word. After "
     "the fourth time the scout left it alone and added a line beneath: \"Anyone?\""),
    ("*", "", "ELEVEN CROSSED-OUT PLACES",
     "{A} unrolled a strip of cloth by the fire with eleven place names stitched on it, each one crossed out in black "
     "thread, and a twelfth that was not. It was the road from {A_from}, all of it a search for {A_his} {Q_rel}, {Q}. {A} "
     "asked the camp quietly to tell what they knew, and sat there with the needle, ready."),
    ("*", "", "TWO WINTERS",
     "{A} arrived on a night with no moon, asking nothing at first, and only at breakfast told the cook that {A_he} "
     "was looking for {A_his} {Q_rel}, {Q}, and had been for two winters. The cook set down the pot. \"Two winters,\" the "
     "cook repeated, and then, there being no other answer, gave {A} the larger portion."),
    ("*", "", "FOUR QUESTIONS, SAME ORDER",
     "{A} sat on a crate at the gate and stopped every raider who came through with the same four questions about "
     "{Q}, in the same order, never changing a word in case a different phrasing was the one that worked. By evening "
     "{A} had asked forty people. The forty-first was the cook, who handed {A} a bowl."),
    ("*", "", "A NAME IN PENCIL ON THE WRIST",
     "{A} had {Q}'s name written on the inside of {A_his} wrist in pencil, renewed each morning because the sweat took it, "
     "and when {A} wiped a bowl the name showed. Nobody asked what it was. They all knew. It sat there the whole first "
     "week like a second pulse."),
    ("*", "", "THE BOOK OF NAMES AND NOS",
     "{A} carried a small book with every name {A} had met on the road, and what each had said of {Q}. Most pages said "
     "\"no\". Two said \"maybe\". One said, in a different hand, \"a woman at the Tacoma bridge thought so\". {A} read it aloud "
     "at the fire, flatly, one name at a time, like a prayer, and when it was done asked who else could add one."),
    ("*", "", "THE PLAINEST DEAL",
     "{A} told the camp what {A_he} was after: {Q}, {A_his} {Q_rel}, last seen the day it all went wrong. {A} would work "
     "the walls, haul water, take any raid that touched a new road. In return {A} asked for one thing, to be told the "
     "instant anyone heard the name. {leader} agreed. It was the plainest deal anyone had struck in weeks."),
    ("*", "", "BOOTS ON AND A LETTER",
     "{A} slept the first week with boots on and one hand under the pillow on a folded paper: the last letter from {Q}, "
     "three years old. \"In case,\" {A} said, when asked, and nothing more. In the mornings the paper was warm and the "
     "creases had gone soft as skin."),
    ("*", "", "WHAT THE GUARD ASKED",
     "{A} gave a name and a place and a reason, and the reason was a name: {Q}. \"Lots of people have a reason like "
     "that,\" the guard said, not unkindly. \"Mine's different,\" said {A}. The guard, who had looked at too many faces to be "
     "fooled, let {A} through, and at the end of the shift went to find {A} and ask what {Q} looked like."),
    ("*", "", "FOUR PINS AND RED THREAD",
     "{A} spread a map of the district across the table in the common room: four pins, red thread, a circle round the "
     "stretch of river where a trader had last seen someone who might be {Q}. \"It may be nothing,\" said {A}. \"I've only "
     "ever had nothing.\" The raiders leaned over, and for the first time that week someone wrote an arrow on it."),
    ("*", "", "THREE STONES AND AN ARROW",
     "{A} had left signs on the road for {Q} for two winters: three stones, a scratched arrow, the word \"here\". At the "
     "gate of the camp {A} did it again, cut into a post, with the camp's name beneath so that {Q} would know where "
     "to look. The sentry watched with folded arms. \"That'll bring all kinds,\" the sentry said. \"It's meant to,\" said {A}."),
    ("*", "", "DESCRIBING A LAUGH",
     "{A} sought out the oldest hand in camp, because the old always know who comes and goes, and described {Q}: the "
     "walk, the scar, the way {Q_he} laughed with a hand over {Q_his} mouth. The old hand listened to all of it and said, "
     "\"Come back tomorrow. I'll have remembered.\" {A} came back every day for a week. The old hand never remembered, "
     "and never said so."),
    ("*", "", "THAT LAUGH",
     "A scout laughed at the fire behind a hand, and {A} went white and stood up, and sat down again. \"Sorry,\" {A} "
     "said. \"It's only that {Q} does that.\" \"Does?\" said the scout. \"Did,\" said {A}, and then, stubbornly, \"Does.\""),
    ("*", "", "THE FIRST NIGHT ON THE WALL",
     "{A} volunteered for the night watch on the first night, and kept it up, because from the wall you could see the "
     "road for a mile and {Q} might be on it. Someone found {A} at dawn with frost on {A_his} shoulders, awake, the "
     "lantern still lit. \"Just in case,\" {A} said, and the sentry who found {A} did not tell the lead."),
    ("*", "", "TWO OF EVERYTHING",
     "{A}'s pack held two of everything: two cups, two spoons, two pairs of spare socks, one pair too small and one "
     "too large, the size {Q} would be by now. \"Optimism,\" {A} said, when someone laughed, and then, after a moment, "
     "\"Or stupidity.\" Nobody laughed again. The quartermaster found a spare bunk, and wrote nothing down."),
    ("W", "", "THE DRAWER MARKED ASKED AFTER",
     "{A} told the clerk at the FOB gate why: {Q}, {A_his} {Q_rel}, had been in the quarantine zone when it fell, and "
     "{A} was working through every settlement since. The clerk wrote {Q}'s name on a card and put it in a drawer "
     "marked \"asked after\". The drawer, it turned out, was full of such cards, and the clerk went through every one of "
     "them that night, in case."),
    ("W", "", "A SCRAP OF CLOTH FOR THE DOGS",
     "{A} had brought a scrap of cloth that had been {Q}'s, sealed in plastic, and asked the kennel master whether a "
     "dog could follow it. \"After this long? Not likely.\" The kennel master let {A} hold the pup anyway while the old "
     "dog sniffed the cloth in a long, serious way, and looked up, and sneezed. It was something. It was not enough. "
     "{A} thanked the dog."),
    ("S", "", "A PLACE AT THE FIRE, AND A BLESSING",
     "{A} knelt before the Elders and asked, as is allowed, for a place at the fire and a blessing on the search for "
     "{A_his} {Q_rel}, {Q}. The Elders said that the Prophet's door is open to all who come, and that none who seek are "
     "lost, only late. {A} bowed. It was the first thing in two winters that had felt like an answer."),
    ("S", "", "A CALL FROM THE ISLAND SCHOOL",
     "{A} had a whistle only {Q} would know, a three-note call from the island school, and tried it at the gate, on "
     "the shore, from the wall at dusk. The faithful grew used to it. The Elders let it be. Once, from far across the "
     "water, a bird answered in three notes, and {A} stood perfectly still for a quarter of an hour, and then went in."),
]

# ---------------------------------------------------------------------------
# seek.ask
# ---------------------------------------------------------------------------
POOLS["seek.ask"] = [
    ("*", "", "THE PHOTOGRAPH PASSED DOWN THE TABLE",
     "{A} laid the photograph beside the lead's bowl at supper: {Q}, in a doorway, mid-laugh, a year before. The "
     "raiders passed it down the table like salt. Most shook their heads. One turned it over and read the back, where "
     "{A} had written a name and a date, and said that was the summer the market on the bridge opened. \"I was there,\" "
     "the raider said. \"I can't see a face. Let me think.\" It was more than most had given."),
    ("*", "", "FOUR DETAILS",
     "{A} had {Q} down to four details, to be said in under ten seconds before people's eyes slid away: left-handed, "
     "the tip of one finger missing, a scar through one eyebrow, and a habit of humming off key when afraid. The raiders "
     "learned the four details the way they would learn a password. By the end of the week half the squad was looking at "
     "strangers' hands before faces."),
    ("*", "", "DID YOU PASS ANYONE ALONE",
     "{A} put one question to every raider who came back, always the same: \"Did you pass anyone alone?\" It came out in "
     "the same flat voice each time, as though {A} were reading a ration slip. The raiders answered honestly, and with "
     "less and less ease. After the ninth no, a scout slid {A} a spare cup of the good coffee, which was not coffee, "
     "and sat with {A} in silence."),
    ("*", "", "THE LEAD'S LIST",
     "A trader had mentioned someone like {Q} at a ford two valleys over, and {A} cornered the lead and wanted the squad "
     "to go the next morning. The lead said the ford was forty miles off and full of Stalkers. {A} said, \"I know.\" The "
     "lead looked at {A}'s face for a long minute. \"I'll put it on the list. Third.\" And then, because it was not enough: "
     "\"Second.\""),
    ("*", "", "A PAPER FOR THE RAID",
     "{A} pressed a folded paper into a raider's hand before the squad left and said, \"If you see someone who looks "
     "like this, give them that.\" It had {Q}'s name on it in {A}'s writing, and three words under it, and nothing more. "
     "The raider promised. Afterwards the raider kept it in the lining of a boot, for luck, and for the one chance in "
     "a thousand."),
    ("*", "", "LOOK AT THE DEAD",
     "{A} asked the squad to look, on every raid, not at the living but at the dead, and to tell {A} what they found: a "
     "pack, a ring, a coat the colour of {Q}'s coat. The raiders were uneasy. It was a hard thing to ask, and {A} knew "
     "it, and asked anyway with plain, level courtesy. \"I would rather know,\" {A} said. \"I would rather know than "
     "keep walking.\""),
    ("*", "", "THE BOARD OF RUMOURS",
     "{A} pinned {Q}'s picture to the board in the common room, among the shift lists and the lost-and-found, and tied "
     "a pencil on a string beside it. People began, awkwardly, to write on the wall: \"not at the dam, Tuesday\", \"maybe "
     "the south bridge\". Within a week the board was a messy parish of rumours, and {A} read them every night."),
    ("*", "", "A RING FROM THE LAST MAP",
     "A raider came back with a ring taken from a dead hand on the last map, and held it out to {A} without speaking. "
     "{A} looked at it for a very long time, turned it in the light, and said, \"No. Not {Q}'s.\" The raider let out a "
     "breath. {A} said \"No\" again, more softly, because it was not good news, only no news."),
    ("*", "", "NINE HUNDRED AND THREE",
     "{A} kept a tally of the days since {Q} had last been seen, and told it to the raiders each morning, not as an "
     "argument but like a weather report: nine hundred and three, nine hundred and four. They stopped looking away. "
     "After a while the lead began to say the number back, quietly, with the squad, like a grace over a meal."),
    ("*", "", "A RED COAT ON THE RIDGE",
     "A raider said they had seen someone in a red coat on the ridge, and {A} was out of the gate before the sentence "
     "ended. It took three people to bring {A} back. The coat belonged to a stranger. {A} apologised to all of them, "
     "the raider most of all, and the raider said, \"Don't. Ask me again next time.\""),
    ("*", "", "EVERY BISCUIT I OWN",
     "{A} offered the squad every biscuit {A} owned in exchange for a single useful word on {Q}. It was a ludicrous "
     "price. The squad refused it, solemnly, and then, one by one, each came by and left a biscuit on {A}'s bunk "
     "anyway, without comment, until there were more of them than {A} had begun with."),
    ("W", "", "NAME ON THE STADIUM NET",
     "{A} asked the signaller to put the name out on the stadium net, and the signaller said it was against the rules "
     "and then, an hour later, did it anyway: \"Looking for {Q}, {Q_rel} of {A}, last at {A_from}.\" It crackled out over "
     "four posts and a hundred miles. Nobody replied. Three days later the signaller read it again without being asked."),
    ("W", "", "FIVE MINUTES WITH THE CAGE",
     "{A} asked to be allowed to question the Scar prisoners in the cage under the stands: had any of them seen {Q}? "
     "Isaac's lieutenant said it was not usual. Then the lieutenant said, \"Five minutes. I'll stand there.\" The "
     "prisoners had never heard of {Q}. But one asked what {Q} looked like, and listened, and promised to keep an "
     "eye out, for whatever a Scar's word was worth."),
    ("S", "", "THE QUESTION GOES ROUND THE FIRE",
     "At the evening prayer the Elders asked the faithful, all of them, whether any had heard of {Q}, {A}'s {Q_rel}, "
     "from the road. The question went round the fire as the cup does. Nobody had. But the oldest woman promised to "
     "carry the name in prayer, and {A}, who had not slept in a week, slept."),
    ("S", "", "A NAME KNOTTED IN THE ROPE",
     "{A} knotted {Q}'s name into the supply boat's rope, as the faithful do for the missing, and asked the oarsmen to "
     "carry it to the far shore where the other camps trade. \"It will find {Q_him}, or the sea will,\" one of them said. "
     "Then, seeing {A}'s face: \"It will find {Q_him}.\""),
]

# ---------------------------------------------------------------------------
# seek.find.dead
# ---------------------------------------------------------------------------
POOLS["seek.find.dead"] = [
    ("*", "", "THE COAT ON THE DOOR",
     "{A} knew the coat from the far side of the room. It hung from a hook on the back door of {site}, the sleeves "
     "empty, and in the pocket was a bus pass with {Q}'s name on it, scuffed soft. {A} sat on the floor under the coat "
     "and read the pass aloud twice. Nobody in the squad moved. When {A} stood, {A_he} folded the coat small and slid "
     "it inside {A_his} own."),
    ("*", "", "THE OTHER CHAIR",
     "{Q} sat at the table in {site} with folded hands, the way the dead sit when they have gone quietly of cold or "
     "hunger and nobody came. {A} stood in the doorway. \"Wait,\" {A} said, and when the squad did not, \"Wait,\" again, and "
     "they waited. {A} crossed the room, sat down in the other chair, and stayed there until the light changed."),
    ("*", "", "THE COLUMN OF DAYS",
     "On the wall of {site}, scratched into plaster with a nail, ran a column of days, and at the foot of the column a "
     "name: {A}'s. {Q} had been counting down to somebody. {Q} lay beneath it, curled toward the wall, with a canteen "
     "beside one hand. {A} counted the strokes. There were three hundred and eleven. The last five were shaky."),
    ("*", "", "A CROSS OF TENT POLES",
     "Somebody had buried {Q} at the back of {site}, under a heap of stones, with a cross of two tent poles tied "
     "with wire and {Q_his} name cut into a board with the care of affection. {A} did not know who. {A} knelt, moved "
     "no stone, thanked the stones and the stranger, and set {A_item} on the heap. Then, because it was owed, {A} "
     "sat there until dusk."),
    ("*", "", "THE PHOTOGRAPH IN THE POCKET",
     "{Q} lay in the corner of {site}, long past telling. In the shirt pocket was a photograph worn through at the "
     "folds, and it was of {A}, years younger, squinting at a lake. {A} had carried a picture of {Q} across half a "
     "country, and {Q} had been carrying one back. {A} laid the two side by side on the floor and for a while was not "
     "anywhere at all."),
    ("*", "", "THE TRIMMED WICK",
     "The lantern was still on its hook in {site}, full, with the wick trimmed, which was how {A} knew. {Q} had always "
     "trimmed the wick. {Q} lay beneath it on a pallet, a blanket pulled to the chin, as if asleep. Something had been "
     "kind in the end. {A} did not ask what. {A} trimmed the wick again, for the form of it, and lit it, and let it burn "
     "the afternoon down."),
    ("*", "", "NO PLACE TO STAY",
     "{Q} was in the cellar of {site}, and it was no place to stay: the walls furred with fungus, the air thick enough "
     "to taste. The squad dragged on masks and said it was time. {A} walked in anyway, ten steps, saw what there was to "
     "see, and walked out again, steadily, and said in a voice with no weather in it, \"It is {Q}. Burn it.\" That, in "
     "the end, was what they did."),
    ("*", "", "BACK BY DARK",
     "A scrap of paper lay under a stone on the table in {site}, in {Q}'s hand: \"Gone to look for {A}. Back by dark.\" "
     "The dust on it said it had been written a long time ago. {A} read it, held it, read it again. The last word was "
     "a smudge. {A} found {Q} in the end in the yard, a few yards from the gate, close to home."),
    ("*", "", "THE EXERCISE BOOK",
     "{Q} had kept a diary in the back of a school exercise book, and it lay open on the floor of {site}, weighted "
     "with a stone. The last entry was three weeks old and began with a joke. {A} read the whole book standing, and "
     "the squad let {A}, and then walked out with the book held to {A_his} chest like something that might spill."),
    ("*", "", "ALMOST A STRANGER",
     "{Q} had changed. The weight gone, the front teeth missing: {A} had to look at the boots to be sure, because {A} "
     "had mended those boots with {A_his} own hands. In {site}, among the shelving, {A} said \"Hello\" quite politely, as "
     "to a stranger, and then \"It's me,\" and then nothing more would come."),
    ("*", "", "TWO TINS AND TWO SPOONS",
     "In {site} an open tin lay on the floor beside {Q}, spoon still in it, and a second spoon was laid across a second "
     "tin, unopened. {Q} had been saving it for somebody. {A} understood who. {A} opened the tin and ate it there, every "
     "bite, sitting on the floor next to {Q}, and the squad guarded the door."),
    ("*", "", "THIRTY MILES THE WRONG WAY",
     "{A} had followed the rumours north for two winters, and {Q} was in {site}, thirty miles south, a day from where "
     "{A} had started. It was the kind of thing that does not bear thinking about. {A} thought about it anyway, for a "
     "whole raid, with perfect clarity, and then simply drew a blanket over {Q} and said, \"I walked past you.\""),
    ("*", "", "SOMEONE HAD COMBED THE HAIR",
     "Whoever left {Q} in {site} had laid {Q_him} on {Q_his} back, closed {Q_his} eyes, and combed {Q_his} hair with a "
     "hand that was not in a hurry. {A} stood very still. It was strange to be grateful to a stranger who was probably "
     "dead. At the foot of the bed {A} wrote on the wall in grease pencil, \"Thank you\", and the date."),
    ("*", "", "THE DOG THAT STAYED",
     "A dog lay across the door of {site}, thin, ribs showing, growling softly at the squad, and behind it, inside, "
     "was {Q}. The dog had stayed. It had not left in all that time. {A} sat down on the threshold and held out one "
     "hand, palm up, and waited, and when the dog finally lowered its head onto {A_his} knee, {A} understood that it "
     "had been waiting for somebody to come."),
    ("*", "", "ARROW AND THREE STONES",
     "On the post at the gate of {site} were three stones and an arrow, {A}'s own signal from the old days, and under "
     "it a new line: \"Waited here. Went on.\" {Q} had not got far. {A} followed the arrow two hundred yards and found "
     "the rest of the story at the edge of a ditch, under a tarp, beside a pack. It was a story with no villain in it, "
     "only distance."),
]

# ---------------------------------------------------------------------------
# seek.find.turned (a few rows use B: the one who finished it when A could not)
# ---------------------------------------------------------------------------
POOLS["seek.find.turned"] = [
    ("*", "", "A RUNNER IN A GREY SWEATER",
     "The Runner came out of the dark of {site} screaming, and {A} knew the sweater before the face: grey wool, one "
     "elbow darned in red thread, {A_his} red thread. {A} did not raise {A_item} for a long time. The thing that had "
     "been {Q} came on, and then it was on {A}, and {A} held its wrists, murmuring, until the lead put it down from "
     "behind. {A} was still murmuring when the lead stopped."),
    ("*", "", "THE BLUE RIBBON",
     "A Clicker stood at the window of {site}, swaying, a strip of blue ribbon still tied in the matted hair at the "
     "nape, and {A} knew whose ribbon it was. The squad lifted their weapons. \"Wait,\" said {A}, and then, \"No. Do it. "
     "Please.\" {B} did it, quickly, from behind, and {A} did not look away."),
    ("*", "", "KNEW FOR ONE SECOND",
     "{Q} came down the stairs of {site} as a Stalker, fungus splitting the face, but the eyes were still {Q_hers}, "
     "and for one second they knew {A}. Then they did not. {A} said {Q}'s name, once, in the voice used to call a "
     "child in off the road, and put the blade in clean, and kept hold of {Q} until the weight was too much."),
    ("*", "", "FOUR HOURS WITH A FEVER",
     "In {site} {A} found {Q} not yet turned, huddled in a corner with a bandaged hand, shaking with fever, "
     "bright-eyed. \"You shouldn't be here,\" {Q} said. \"I know,\" said {A}. They had an afternoon. {A} learned what had "
     "happened since, and told {Q} the other half, and then, as {Q} asked, left the room, and {B}, who understood, "
     "closed the door."),
    ("*", "", "THE LENGTH OF ONE BREATH",
     "{A} stood over the thing that had been {Q} in {site}, blade in hand, for the length of a long breath, and it "
     "was the longest of {A_his} life. The Runner did not wait. {A} did not move. A hand came from behind and took "
     "the weapon, gently, and the squad finished it, and nobody said a word, and afterwards {A} thanked the whole "
     "room."),
    ("*", "", "A BRASS FISH ON A BELT",
     "{Q} was a Shambler now, years of it, swollen and grey in the cellar of {site}, and the squad would not let {A} "
     "near. \"The spores,\" they said. {A} understood. {A} watched from the stairs, in a mask, and recognised the belt "
     "buckle, a little brass fish. Somebody threw a bottle of lit lamp oil, and the cellar went up in a roar of light, "
     "and {A} held the rail and watched the brass fish go dark."),
    ("*", "", "THE SAME LAUGH",
     "{Q}'s laugh came out of the Runner as it ran at {A}, a high, rising, helpless sound, and it was the laugh that "
     "did it, not the face. {A} dropped to both knees in the doorway of {site}, and the squad, seeing it, did what had "
     "to be done. Afterwards {A} said only, \"It was the same laugh.\""),
    ("*", "", "WIRE ON THE RADIATOR",
     "Someone had tied {Q} with wire to a radiator in {site}, and then left. {Q} had pulled at it until the wrists "
     "were raw. {A} put it down, and afterwards unwound the wire from the wrists one loop at a time, so that {Q} could "
     "be buried with free hands."),
    ("*", "", "A SWEET WRAPPER",
     "{Q} had always kept a sweet in a pocket, and {A} knew the habit before the thing: in {site} a Stalker crouched "
     "among the shelves with a crumpled wrapper in one fungus-crusted fist, turning it over and over. It had kept "
     "the habit when it lost everything else. {A} watched long enough for the squad to grow uneasy. \"Let me,\" {A} said, "
     "took the knife from {B}, and did what was necessary."),
    ("*", "", "WHICH ONE",
     "{Q} was among six Runners in the courtyard of {site}, and {A} could not tell which. The squad worked through "
     "them one by one, with {A} watching each face go by, saying, \"No, no, no, no.\" The fourth was {Q}. {A} said \"No\" "
     "once more in the same flat voice, and then \"Yes,\" and sat down on the cobbles with both hands over {A_his} face."),
    ("*", "", "THE FLOWERED PATCH",
     "The only way {A} could be sure was the collar. In {site} {Q}'s shirt was mended at the neck with a patch of "
     "flowered cloth that {A} had given long ago. The face was past knowing, the head split open like a flower. {A} laid "
     "the patch flat against the throat, tidied the collar, and said, \"There,\" as to someone about to go out in the "
     "rain, and nodded to the squad."),
    ("*", "", "THE ONE CLEAN BLADE",
     "{A} had kept one clean blade for this, and told no one, since the night {A} first understood that the road might "
     "end this way. In {site} it was needed. It was swift and clean, and {A} said afterwards that it was the only "
     "thing that had gone right in the whole business. Then {A} was sick on the stairs, neatly, rinsed {A_his} mouth, "
     "and went back to work."),
    ("*", "", "A MASK TIED TWICE",
     "Someone had strapped a gas mask on {Q} before {Q} turned, in {site}, the straps wound twice and buckled behind. "
     "It was not meant against spores; it was a kindness, a way of saying the face should not be seen. {A} left it on. "
     "{A} did what had to be done through the old rubber, and felt the lens crack. The squad lowered their heads."),
    ("*", "", "SAY IT AGAIN",
     "{B} had the shot in {site}. The Runner at the end of the corridor was {Q}, and {A} had gone down on the floor, "
     "unable to rise. \"Do it,\" said {A}. {B} did not. \"Say it again,\" {B} said. \"Do it,\" said {A}, and {B} did, and "
     "then picked {A} up off the boards and carried {A} out through the long dark like a sack of grain, and set {A} down "
     "by the fire, and did not leave."),
    ("*", "", "A KEY ON A STRING",
     "Around the Runner's neck in {site} hung a key on a string, and {A} knew the key: it was to a door in {A_from} that "
     "they had both left behind. When the thing fell, {A} took the key from its neck, and wiped it, and put it on {A_his} "
     "own string. It fit no door in the world now. {A} wore it anyway."),
]

# ---------------------------------------------------------------------------
# seek.find.enemy: Q is alive with the enemy (W: Q has a Scar's cut face; S: Q wears the Wolf patch)
# ---------------------------------------------------------------------------
POOLS["seek.find.enemy"] = [
    ("W", "", "A CRESCENT ON THE CHEEK",
     "From the roof of {site} {A} saw a patrol cross the yard below, six Scars with bows, and the third was {Q}. {A} "
     "knew the walk. The face had been cut, a clean pale line down each cheek, new enough to be pink. {Q} stopped, lifted "
     "{Q_his} head, and looked up at the roof, straight at {A}, as if {Q} had heard a name. Then the patrol moved on, and "
     "{A} did not shoot, and did not call out, and was sick for a day."),
    ("W", "", "WHISTLED, NOT SPOKEN",
     "{Q} answered the squad's challenge in {site} with a whistle, two low notes, the Scars' way, and stepped out with "
     "a bow already drawn. {A} lowered the rifle. \"It's me,\" {A} said. \"It's {A}.\" The bow did not move. {Q}'s eyes, "
     "between the new scars, were the same eyes. Then {Q} said, in a voice with the island in it, \"I know you,\" and "
     "ran, and the squad had to hold {A} back."),
    ("W", "", "THE HAMMER FIT THE HAND",
     "The Scars on the road out of {site} were a hunting party, and the one in front had {Q}'s old walk and a hammer "
     "that sat in {Q_his} hand as if it had grown there. {A} did not need the face. The squad had their rifles up. "
     "\"Don't,\" said {A}. \"Please. That's my {Q_rel}.\" The lead looked at {A}, at the road, and lowered the rifle. "
     "The Scars passed. They did not look back."),
    ("W", "", "THE TONGUE OF WHISTLES",
     "{Q} had learned their speech, and answered {A}'s call across the ruined street of {site} with the Scars' "
     "whistles. {A} stood in the open, hands wide, entirely exposed. {Q} stood across the road with a bow half drawn. "
     "For a long moment neither moved. Then {Q} said slowly, \"Go home,\" and {A} said, \"You're home,\" and {Q} did "
     "not know what to say to that."),
    ("W", "", "ALIVE, NOT YET",
     "{A} left a note under a stone at {site}, where Scar patrols were known to pass, in the old private code of "
     "their childhood. By the next dawn the note was gone, and in its place lay a scrap of cloth scratched with a nail: "
     "\"Alive. Not yet.\" {A} carried it home against {A_his} skin and told nobody."),
    ("W", "", "THE FACE IN THE SCOPE",
     "Through the scope {A} found {Q}'s face on the opposite roof, flat across the scar lines, tired, thinner. "
     "{A_item} lay at {A_his} elbow. \"Take the shot,\" said the lead, in {A}'s ear. {A} lowered the rifle and said, "
     "\"It's my {Q_rel}.\" The lead said, \"It's a Scar.\" Both were true. The scope kept finding {Q}'s face, however "
     "{A} tried to find something else."),
    ("S", "", "THE PATCH ON THE SHOULDER",
     "{A} crouched in the long grass beside {site} and watched the Wolf patrol go by, six rifles, a dog, and a face "
     "{A} knew above a grey jacket with the patch on the shoulder, a white wolf's head. {Q} walked easily among them. "
     "{Q} laughed at something. {A} had not heard that laugh in all the winters of searching, and it came across the "
     "grass as clearly as a bell."),
    ("S", "", "A RANK AND A DOG",
     "At the barricade of {site}, a captured Wolf spoke {Q}'s name in a mocking voice, and {A} froze. Not \"a\" {Q}: "
     "\"their sergeant {Q}\". The Wolf said {Q} had a rank now, and a dog, and a bunk by the east wall of the stadium. {A} "
     "listened without a word. In the night {A} said the prayer for the lost, and then, after a time, the prayer for the "
     "found, which was worse."),
    ("S", "", "NO CUTS ON THAT FACE",
     "{Q}'s face was bare, unscarred, and {A} wished in the end that it were not, because it made the thing so plain. "
     "{Q} wore the Wolves' grey and held a rifle with the ease of years. In {site} the two came within ten paces. {Q} "
     "took in {A}'s scars with a flicker, and lifted the rifle, and then, slowly, did not. \"Run,\" said {Q}. {A} did. "
     "{A} did not know, then or after, whether it was mercy."),
    ("S", "", "THE FAMILY WHISTLE",
     "{A} gave the family whistle in the quiet of {site}, three notes, the one the two of them had used on the island, "
     "and from across the wire a whistle answered, wrong in the middle, the tune learned long ago. {Q} stepped out in a "
     "Wolf's jacket, blinking. They looked at each other over the wire. The squad's bows were all drawn. Nobody could "
     "have said which of the two would break first."),
    ("S", "", "THE PATCH WITH A NAME STITCHED IN",
     "When the Wolves left {site} they left a body, and on its sleeve a patch with a name stitched in an unsteady "
     "hand: {Q}'s. {A} knelt and held it to the light. It was not {Q} who lay there but a boy wearing {Q_his} old "
     "patch, and in the boy's pocket was a letter. It was addressed to {A}. It said only, \"I am sorry. I went where "
     "the food was.\" {A} folded the letter and prayed for the one who wrote it, who was alive."),
    ("S", "", "THEY HAD A STOVE",
     "{A} learned in the end why {Q} had gone to the Wolves, from a prisoner in {site}, in four words: \"They had a "
     "stove.\" It was not conviction. It was hunger and a winter and a door that opened. {A} sat with that a long time. "
     "It was unbearable how reasonable it was. {A} prayed for {Q}, and the prayer came out as if it had always been "
     "meant for someone alive."),
]

# ---------------------------------------------------------------------------
# seek.find.none
# ---------------------------------------------------------------------------
POOLS["seek.find.none"] = [
    ("*", "", "THE LAST NOTCH",
     "{A} cut the final notch in the doorpost of the bunkhouse on the last day of the search, one for every map the "
     "clan had raided with {A_item} in {A_his} pocket and {Q}'s name in {A_his} mouth. Then {A} put the knife away. "
     "Nobody asked why. They took turns through the evening bringing {A} things: a cup, a coat, a hand on the shoulder. "
     "It was not nothing."),
    ("*", "", "NOT YET",
     "Whenever the clan was told off for a raid, {A} asked the same question: \"Is it a new place?\" If the answer was yes, "
     "{A} went, and looked, and came back with nothing, and asked it again. The camp stopped saying \"never\" about {Q}. "
     "They said, \"Not yet,\" as if it were the name of a season."),
    ("*", "", "A SEAT FOR NOBODY",
     "{A} laid a place at the fire every night for {Q}, a cup and a stone for a seat, and in the first month it was a "
     "hope. By the second it was a habit. By the third it was only a seat, and the children sat in it, and {A} let "
     "them, and understood that {Q} would not have minded."),
    ("*", "", "THE PHOTOGRAPH GIVEN AWAY",
     "{A} took down the photograph of {Q} from the board one morning and gave it to a scout bound east on a long "
     "patrol. \"Keep it,\" {A} said. \"I know the face.\" The scout looked at {A}, and at the photograph, and put it in "
     "the breast pocket over the heart. It was the nearest {A} had come to letting go."),
    ("*", "", "A LETTER READ TO THE FIRE",
     "{A} wrote to {Q} the night the search ended, a long letter, and had nowhere to send it, so {A} read it aloud to "
     "the fire, line by line, with the camp listening from the dark. At the end {A} burned it, and the ash went up "
     "toward the roof beam, and a small boy asked whether {Q} would get it. \"Yes,\" said {A}. \"Some day.\""),
    ("*", "", "TWO DAYS ON THE ROAD",
     "{A} walked out of camp one night with a pack and a lantern, and walked back two days later, hollow-eyed, with "
     "nothing. Nobody asked. The cook put a bowl in front of {A}, and the lead laid a hand on {A_his} shoulder for "
     "one second, and {A} ate and slept for a day and a night. The next morning {A} began mending the fence, as if "
     "the road had never been."),
    ("*", "", "THE FACE IN EVERY CROWD",
     "For months {A} saw {Q}'s face in every crowd: at the well, on the wall, among the recruits. It was never {Q}. It "
     "was a nose, a jaw, a way of standing. In the end {A} told the camp, with a rueful laugh, that it made {A} dizzy. "
     "A scout said, kindly, \"It means you remember.\" {A} thought that was probably the best answer there was."),
    ("*", "", "A GOOSE UNDER ONE ARM",
     "In the second month {A} began telling the camp stories about {Q}: how {Q} cheated at cards, how {Q} fell in the "
     "river with a goose under one arm. They grew in the telling. By midwinter the children knew {Q} better than they "
     "knew most of the living, and {A} found that this, strangely, was a kind of finding."),
    ("*", "", "THANK YOU FOR ASKING",
     "On the last day of the search {A} put the same question to the squad, as {A} had every day all autumn: any news? "
     "The lead shook a head. \"Not today.\" And {A}, instead of the usual nod, said, \"Thank you. For answering me every "
     "day.\" The lead had not realised, until then, that the answering had been the news all along."),
    ("*", "", "A LAMP IN THE EAST WINDOW",
     "{A} kept a lamp in the east window every night, lit at dusk, for {Q} to find in the dark, and nobody asked about "
     "oil. The camp saved a little each week, a thimble here, a cupful there, and never said who had poured it into "
     "the can. It burned the whole winter. It never once brought anyone home. It brought a good part of the camp to the "
     "window, to look."),
]
