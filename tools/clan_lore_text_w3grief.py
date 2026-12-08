"""Wave-3 clan lore text: grief (numb, ritual, vow, item, kid). A = the dead, B = the one left."""
POOLS = {}

POOLS["grief.numb"] = [
    # ---- req "" (any bond) : 13 *, 6 W, 6 S
    ("*", "", "THE HENS STILL CAME TO THE WIRE",
     "The hens were {A}'s to feed, and at dusk they gathered at the wire and complained. Nobody moved. In the end "
     "{B} went with the scoop of scraps and stood among them while they pecked at {B_his} boots. The count came to "
     "nine and {B} said it aloud twice to be sure. Somebody has to take over the hens. I'll put it on the chore "
     "board tomorrow and see who's brave enough to ask."),
    ("*", "", "SWEEPING THE CLEAN PORCH",
     "{B} swept the porch at dawn again. It was swept last night and the night before. The broom goes carefully "
     "round the patch by the door where {A} used to take off {A_his} boots. When the quartermaster came out {B} was "
     "still at it, and the quartermaster held the dustpan so there'd be something to sweep into. I'm telling you, "
     "the cleanest porch in the whole camp, and nobody can say a word against it."),
    ("*", "", "HALF A NAME",
     "In the supply line today {B} opened {B_his} mouth to call {A} over and got as far as the first sound. Then "
     "stopped. The clerk at the counter stood waiting with the scoop in the air. {B} shut {B_his} mouth, took the "
     "flour and went out the long way round. I was behind {B} in the line and I looked at the floor. I think "
     "everyone did. It is not the sort of thing you can help with. It'll happen again. It happens to everybody. A "
     "month from now the name will come out of {B}'s mouth without a catch in it and that will be harder, I think."),
    ("*", "", "THE LANTERN ON THE PORCH RAIL",
     "For three nights {B} has lit the lantern and set it on the porch rail, as {A} always did when somebody was out "
     "late. Tonight the neighbour opposite lit theirs too. Oil's short and I ought to say something. I won't."),
    ("*", "", "WHERE THE TALK STOPPED",
     "Whenever {B} comes into a room these days the talk stops halfway through a word. Since {A} died {B} has "
     "learned to read the silence from the doorway: whose eyes slide off, who finds a job for their hands. By the "
     "fifth room {B} had stopped going in and just stood with a shoulder against the frame, listening to people "
     "begin again. I know we do it because we don't know what to say. It's still a rotten thing to do to someone, "
     "and I'm as guilty as anybody. I intend to do better tomorrow."),
    ("*", "", "A NAME ON THE SLATE",
     "{B} wrote {A}'s name on the sign-out slate by the gate out of habit, then stood there with the chalk in hand. "
     "It stayed a full day. The sentry, who passes it fifty times a shift, wiped round it. I won't be the one to rub "
     "it out."),
    ("*", "", "A HAND FROM A STRANGER",
     "A trader passing through, who knew nothing about {A}, put a hand on {B}'s shoulder and said what a good camp "
     "this is, you can feel it. {B} stood stiff as a post under the hand. When the trader had gone {B} found {B_his} "
     "own fingers curled shut and four red crescents in the palm. Damn trader meant well. In {B}'s place I'd be "
     "sick."),
    ("*", "", "THE MARK ON THE CUFF",
     "There's a rust-coloured mark on {B}'s cuff and {B} scrubbed at it in the trough until the knuckles bled. It "
     "won't lift. The laundry hand came over, looked, and said it was only dirt from the raid, from nothing that "
     "mattered. {B} knows it's {A}'s. {B} scrubbed for the length of one more bucket, then stopped. I'm going to "
     "find a clean shirt for {B} and quietly burn that one."),
    ("*", "", "THE LINE IN THE REGISTER",
     "The camp register is a fat book with a cracked spine, and there's a line in it now that reads {A}, a date, and "
     "one word in the clerk's tidy hand. {B} read it at the lectern with a finger under the letters like a child. "
     "Then {B} asked for the pen, and the clerk, after a moment, said there was nothing to add. {B} should have been "
     "allowed to write something. Cost of ink isn't the issue here."),
    ("*", "", "A BOW TIED, UNTIED, TIED",
     "{B} sat on the edge of the porch the morning after {A} was buried, tying and untying one shoe. Tied it, looked "
     "at it, pulled the bow undone, tied it again. A child watched from the step and at last offered to do the "
     "other. {B} held out the foot and let the child finish, bow and all, and said it was a very good bow. It was. "
     "I'd say the child is hired."),
    ("*", "", "THE BACKS IN THE CROWD",
     "On trading day {B} searched the crowd by the awnings for {A} the way a tongue goes to a missing tooth. Twice "
     "{B} half raised an arm at a back of the right height. Both times the back turned round and was a stranger's, "
     "and both times {B} lowered the arm slowly. We bought salt and nothing else. I'd had it on my list to ask {B} "
     "about the trade goods and I'll leave that."),
    ("*", "", "A BUCKET AT THE WRONG DOOR",
     "{B} carried a bucket of water to {A}'s door this morning and knocked before remembering. {B} left it on the "
     "step and it stood there till evening with a skin of dust on the water. I took it in, and I think that was a "
     "mistake."),
    ("*", "", "THE LAUGH THAT ESCAPED",
     "Five days after {A} died somebody dropped a pan in the mess and {B} laughed. One short bark. The whole room "
     "went still. {B} put a hand over {B_his} mouth as if something had got out. Then the cook dropped a second pan "
     "on purpose, with a face like a judge, and everybody let go of the breath they'd been holding. I think we all "
     "needed that. I wish I'd thought of it."),
    ("W", "", "THE TAGS IN A CLOSED FIST",
     "The quartermaster stamped {A}'s tags and handed one back, as the FOB does, and kept the other for the ledger. "
     "{B} held the chain in a closed hand all through the briefing. The edge printed a line across the palm and it "
     "was still there at supper."),
    ("W", "", "THE RIFLE CLEANED TWICE",
     "After {A}'s funeral {B} stripped and cleaned the rifle, and again before lights out, and was reaching for the "
     "oil a third time when the armourer took it away. \"It's clean,\" the armourer said. \"Look at it.\" The barrel "
     "shone like water and {B_his} hands had nowhere to go. I put {B} on the rota for tomorrow's range cleanup, "
     "because I figure hands need something to do."),
    ("W", "", "COUNTING THE FLOODLIGHTS",
     "The stadium floodlights come on at dusk, one tower at a time, each clanking into life, and {B} watched them "
     "from the stands. {A} used to count them out loud, a joke on the engineer. {B} counted under {B_his} breath, "
     "lost the number at thirty, and went back to one. The engineer, bless the man, has promised to leave the fourth "
     "tower dark for a night to see what {B} does. I think that's cruel and I haven't said so."),
    ("W", "", "THE BOX MARKED RELATIONSHIP",
     "At the FOB office the clerk pushed a form across and tapped the box marked relationship. {B} wrote {A_rel} in "
     "capitals and stared at it. First time it's been written down as something finished. The clerk stamped it "
     "without looking up."),
    ("W", "", "THREE DAYS OF LEAVE",
     "The sergeant struck {B} from the patrol roster for three days after {A} died. At first light on the first day "
     "{B} was on the wall. \"Go and sit somewhere,\" said the sergeant. {B} sat on the wall. That counts as leave in "
     "my book."),
    ("W", "", "CLEARING {A}'S LOCKER",
     "The clerk cleared {A}'s locker today, second day, as the form says. {B} stood in the doorway and watched. Two "
     "shirts, a cracked mirror, and half a bar of chocolate gone white with age. The clerk held the chocolate up and "
     "{B} said throw it away, and then said no, give it here. It's in {B_his} pocket now. I'd bet money it never "
     "gets eaten."),
    ("S", "", "THE BASIN AND THE CLEAN CLOTH",
     "Before the burial {B} was handed the basin and the clean cloth, because among the faithful the dead are washed "
     "by their own. Cold seawater, a little lye soap, a long quiet on the shore. {B} washed {A}'s hands first, each "
     "finger in turn, and for some time could not do more. I stood nearby with the shroud. When {B} was ready we did "
     "the rest together."),
    ("S", "", "THE ELDER'S ONLY QUESTION",
     "\"What do you need?\" the Elder asked on the day {A} was buried, and {B} said nothing, and the Elder nodded as "
     "though that were an answer. Then the Elder took a hammer and a bucket of nails to the boat shed and asked {B} "
     "to hold the planks steady. They worked until the light went. It was the only counsel {B} was given all week, "
     "and the only kind that helped. I have been thinking I should ask that question more often and speak less."),
    ("S", "", "A GAP IN THE EVENING PRAYER",
     "The words of the evening prayer, which {B} has known since before learning to read, came apart tonight for the "
     "first time without {A}. {B} got as far as the word Light and then there was nothing where the next line should "
     "be. The faithful on either side carried it on in low voices and {B} stood between them with {B_his} lips "
     "moving over the gap. I believe Her Light heard the silence as well. I will say so to {B}."),
    ("S", "", "THE YOKE AND THE BUCKETS",
     "It fell to {B} to carry water up to the long house for the meal. The Elders give that work to the grieving so "
     "the hands stay busy, and {B} is grieving {A}. Forty steps up, forty down, the yoke biting into the shoulders. "
     "By the tenth trip {B} had stopped hearing the prayers and heard only the slosh, and was grateful for it. I "
     "carried the last two loads. It is a good penance and I am not ashamed to take a share. The Elders were right, "
     "as usual. I hate that they're right as often as they are. Two more days of the yoke and {B} will be strong as "
     "an ox, and may even sleep."),
    ("S", "", "THE NET LOFT AFTER PRAYERS",
     "{B} sat in the net loft with the big wooden needle long after the others had gone to prayers for {A}. A tear "
     "that should have taken an hour took three, because {B} kept undoing the knots to tie them better. The loft "
     "master looked in once and went down again without disturbing the work. It is the best repair on the island and "
     "I cannot fault it. Somebody ought to stay and pray with {B} tomorrow, and it may as well be me."),
    ("S", "", "A SMOOTH STONE AT THE LIP",
     "On the shore path {B} stooped for a flat grey stone, the kind {A} used to skip. {B} threw it once, badly, and "
     "it sank at the first touch. A fisher mending a boat nearby saw it and went on mending."),
    # ---- par : 2 *, 1 W, 1 S
    ("*", "par", "THE LAST ADVICE, FORGOTTEN",
     "{B} can't remember the last piece of advice {A} gave. Only that it was irritating, and that {B} brushed it "
     "off. All week {B} has been turning that afternoon over, hunting for the words, the tilt of the head. It was "
     "about boots, or about trust, or about the price of salt. {B} told me {B_he} would give a year of {B_his} life "
     "for any of the three. I said it was probably boots. If it was trust, it was probably \"don't.\" If it was salt, "
     "it was \"buy more.\" I think every piece of advice anyone ever gave me came down to one of those."),
    ("*", "par", "THE CHARCOAL CROSS ON THE SACKS",
     "Every sack in the store was marked with a stroke of {A}'s charcoal: a cross for seed, a ring for flour, a line "
     "for something else. {B} walked the row on the second morning and read them one by one. The sack with the line "
     "holds nothing but sand, kept for the stove. It was never a secret at all. I've been wondering how many of "
     "{A}'s other marks I've been misreading around camp."),
    ("W", "par", "THE COMMENDATION IN AN ENVELOPE",
     "{A} had been put up for a commendation at the FOB, and the paper came through on the third day, stamped and "
     "signed. The clerk gave it to {B} in an envelope tied with string. {B} read the citation twice at the mess "
     "table, looking for the place where it says what {A} was like, and found only dates and a unit number. It's a "
     "lousy piece of paper and I'd tell Isaac so. I won't. The citation misspells {A}'s surname, too. I noticed it "
     "and didn't tell {B}. Someone in the office will have to be told, but not today."),
    ("S", "par", "THE OAR AND THE FIRST COLD MORNING",
     "On the second evening a fisher put an oar in {B}'s hands to test the arms, not the memory. The blade went in "
     "too deep and dragged. Then {B} turned the wrist the way {A} showed on a grey morning long ago, and the blade "
     "skimmed, and the boat ran straight. The fisher nodded once. I would say {B} is ready for the boats again, and "
     "I will tell the Elders so."),
    # ---- chi : 2 *, 1 W, 1 S
    ("*", "chi", "THE HIGH SHELF",
     "{B} moved everything dangerous to the high shelf the winter {A} learned to climb: the knife, the lamp oil, the "
     "matches. On the third day after the news {B} went to take them down, since there's nobody left to keep them "
     "from, and stood with an arm raised. The arm stayed there until it shook. {B} left it all where it was. I think "
     "it's a sound place for the oil, anyway, whatever the reason."),
    ("*", "chi", "CALLED IN THE SMALL HOURS",
     "In the small hours {B} woke sure that {A} had called out from the next room, the old call, the one that meant "
     "a bad dream. {B} was on {B_his} feet and across the floor before the room had finished arriving. The next room "
     "held a stack of sacks. {B} sat down among them in the dark and stayed there, to be called. I found {B} like "
     "that at first light and fetched a blanket."),
    ("W", "chi", "INITIALS IN BLUE",
     "The supply sergeant had it ready on a clipboard: {A}'s bunk goes to the new recruit at noon. {B} was asked to "
     "initial it. The pen left blue on {B_his} thumb, and the blue stayed three days. I get it, the recruit needs a "
     "bed."),
    ("S", "chi", "THE BOATS COMING IN",
     "At the evening bell {B} found {B_himself} on the shingle with an extra cup in hand, held out toward the boats "
     "coming in, where {A} would once have stepped ashore first. The fishers lifted their oars in passing, one after "
     "another, and not one of them spoke. {B} drank the second cup at the water's edge, slowly, because the first "
     "would not do. I stood at the top of the beach. I did not go down. Was that wrong? I truly do not know."),
    # ---- love : 2 *, 1 W, 1 S
    ("*", "love", "HAND PALM UP",
     "{B} woke up with an arm stretched across the blanket, palm up, the way {A} used to leave a hand out for {B} to "
     "find in the night. It had gone dead, cold and heavy. {B} lay there looking at it like it was somebody else's, "
     "and told us at breakfast that the pins and needles when they came were almost welcome. I think {B} needs to "
     "sleep somewhere else for a while. Moving bunks might help. It might not. I know because the bunk next to mine "
     "is {B}'s and the thing woke me. Nobody in the row said a word about it at breakfast, which is the decent way "
     "to be in a crowded room. I'll ask the quartermaster whether the bunk by the window is free. A cold wall is "
     "better than that arm."),
    ("*", "love", "A TUNE WITHOUT WORDS",
     "{B} was humming over the pans without knowing it. \"That's the one {A} whistled,\" said the cook. {B} stopped. "
     "The cook said \"No, go on,\" and when {B} lost the place where the tune turns, the cook hummed that part."),
    ("W", "love", "THE FLASK THAT DID NOT COME UP",
     "{B} stayed on the stadium wall till the sky went pale, because {A} always came up at that hour with a flask of "
     "something hot. No flask. The day relief found {B} gripping the rail with both hands. Tomorrow I'm bringing two "
     "cups."),
    ("S", "love", "THE SPLIT ROCK",
     "{B} walked the cliff path at the hour the two of them always walked it, as far as the split rock where {A} "
     "used to stop and say the names of the boats. At the rock {B} said them one by one, in the old order. At the "
     "last one {B} stopped, and could not say whether that boat is still afloat. I will go down and look at the "
     "moorings in the morning and tell {B} what I find."),
    # ---- sib : 2 *, 1 W, 1 S
    ("*", "sib", "ONLY ONE OTHER WITNESS",
     "Only {A} knew the true version of what happened to the two of them as children: the dog, the well, the lie "
     "told afterwards. {B} told it at the fire tonight, and halfway through came to a part that rested on a detail "
     "{A} had held. {B} filled the gap with a guess, and nobody can say whether it's wrong. That's the loss, "
     "plainly. There's no one left to say so. I've been wondering what stories of mine only one other person "
     "remembers. I've half a mind to write down what I remember of it before it goes the same way, because I was "
     "told the dog story myself, years ago, and I'd hate for the version in my head to be the one that survives."),
    ("*", "sib", "{A}'S LAUGH AT THE LONG TABLE",
     "Someone laughed at the end of the long table tonight and {B} spun round, because it was {A}'s laugh, hitch at "
     "the close and all. It belonged to a lanky stranger who went red at being stared at. \"Do it again,\" {B} said, "
     "in such a strange voice that the stranger did, once. {B} listened with head tilted, thanked the stranger, and "
     "left. I felt for the lad. A laugh is nobody's fault."),
    ("W", "sib", "THE MEAL CHIT STAMPED VOID",
     "At the stadium kitchen {B} was handed {A}'s meal chit, stamped VOID in red, and told to turn it in at the next "
     "window. {B} stood in the line with it between two fingers. At the window the clerk held out a hand, and {B} "
     "laid the chit on the counter and then, without having decided to, picked it up again. The clerk let it go. I'm "
     "glad the clerk didn't make a fuss."),
    ("S", "sib", "THE HIGH PART OF THE HYMN",
     "{B} has always sung the low part of the evening hymn and {A} the high one. Tonight the high part wasn't there. "
     "The faithful sang round the gap until a young voice, cracked and unsure, rose to cover it. I will see that "
     "voice sings it again tomorrow."),
    # ---- fri : 2 *, 1 W, 1 S
    ("*", "fri", "THE FAVOUR WAS NEVER NAMED",
     "{A} owed {B} a favour. Six years it's been, and neither of them ever said what it was. At the fire tonight {B} "
     "brought it up, light, like it was nothing, and then it got very quiet. {B} said it was cancelled. That was a "
     "generous thing to say and about the worst thing {B} could have picked. {B} didn't eat after. The thing is, I "
     "think {A} knew. {A} never named it because naming it would have made it a debt, and {A} liked it better as a "
     "thing between friends. So now it is cancelled and gone, and {B} will be chewing on that for a month. Somebody "
     "should tell {B} that cancelling a favour is not the same as being done with the person."),
    ("*", "fri", "THE LONG PATH PAST THE ORCHARD",
     "On the second evening {B} took the longer path back from the washhouse, the one {A} and {B} always took "
     "because it goes past the orchard. The trees are bare now, with a single apple, frost-blackened, on the top "
     "bough. {B} stood beneath it until a sentry asked what was up there. \"Nothing,\" said {B}. \"A piece of fruit.\" "
     "That apple is going to be there all winter. Someone will want it. I'll make sure it isn't picked."),
    ("W", "fri", "THE ONLY PHOTOGRAPH",
     "{B} found the photograph in the quartermaster's drawer, soft at the corners: {A} and {B} at the stadium, "
     "grinning in helmets borrowed from the armoury, both far too big. The quartermaster said it could stay in the "
     "drawer, if that's what {B} wanted. {B} took it. Good. It's the only picture of either of them I know of, and "
     "it should be on a wall, not in a drawer."),
    ("S", "fri", "A NEW PARTNER AT THE OARS",
     "The boats row in pairs on the island, and with {A} gone {B}'s partner is a stranger. The stroke fell out of "
     "time and the blades clashed, until the Elder at the tiller called a halt and said nothing, only waited. {B} "
     "began again, slowly, and the stranger matched without being told. I rowed the next boat over and watched. It "
     "was a poor start and a good finish."),
]

POOLS["grief.ritual"] = [
    ("*", "", "A BENCH FROM {A}'S DOOR",
     "When {A}'s old hut was pulled down for timber, the carpenter kept the door and made a bench of it, hinges and "
     "all. It's under the eaves by the cookhouse where the sun first reaches in the morning. Nobody sat on it at "
     "first. Then the cook's old dog climbed up, turned three times and lay down, and the rest of us followed."),
    ("*", "", "THE FIRST BERRIES",
     "The first berries went on a plate for {A} and the children stood round it all through supper with their hands "
     "behind their backs. By morning the plate was empty and one small boy had a purple face. Nobody asked."),
    ("*", "", "{A}'S RUNG ON THE LADDER",
     "The carpenter cut {A}'s name into the fourth rung of the lookout ladder, deep enough to feel with a thumb. "
     "Everybody going up touches it now. {B} climbed last and stayed on that rung longer than the climb needed."),
    ("*", "", "HANDS IN THE PLASTER",
     "Everyone in camp pressed a hand in the wet plaster by the store door today. {B} put one next to the print {A} "
     "left the day the wall was built. Mine is in there too, near the cook's, the one with the missing fingertip."),
    ("*", "", "THE KITE IN THE STORE ROOM",
     "The children found {A}'s kite behind the barrels and flew it from the high field. Crooked, dipped, hung over "
     "the roofs a long minute. Somebody said that was {A} all over and the whole field laughed."),
    ("*", "", "NAMES SHOUTED DOWN THE CISTERN",
     "There's a dry cistern behind the stable, deep enough to throw an echo back, and the camp has taken to shouting "
     "names into it. {A}'s comes back clear and a little late. The children do it for fun. Then the grown ones "
     "started, quietly, on their own. {B} goes at night and calls the name, listens, and calls it again. I went once "
     "myself. I'm not saying what I shouted. Funniest thing is the children have started to believe the cistern "
     "answers back with more than an echo. One of them told me this morning that {A} said hello. I did not correct "
     "the child. Next week I'm going to have to explain what an echo is, and I would honestly rather not."),
    ("*", "", "A SAPLING IN A BUCKET",
     "We dug a sapling out of the ditch and planted it in a tin bucket by the door, with {A}'s name painted on the "
     "side in white. Whoever's up first waters it at dawn. It's been out nine leaves since we planted it and a child "
     "counts them out loud to anyone going past. It's a ditch weed, I think. Don't tell the child."),
    ("*", "", "ONE PLANK LONGER",
     "The common table was one plank short when the first of our dead was counted, so the carpenter added one, rough "
     "and unplaned, at the end. Every death since has added another. {A}'s plank is from the same oak beam as the "
     "first and sits next to it. {B} ran a palm along the grain and found it already smooth from elbows. I'm sitting "
     "at the table as I write this and I can feel where it's joined. The table's getting longer than the room. The "
     "carpenter says at this rate the stove will have to lose a corner. That was a joke, and nobody laughed, and "
     "then we all did, a bit. I'd rather have a table too long for the room than a gap in it, though I won't claim "
     "to enjoy the arithmetic."),
    ("*", "", "A FIDDLE WITH THREE STRINGS",
     "{A} played the fiddle badly and loved it. We found it in a trunk, a string missing, and tonight the old "
     "cobbler took it up and scraped through the tune {A} always butchered. It came out worse than {A} ever managed. "
     "Every one of us sat through it and clapped at the end, and I clapped hardest."),
    ("*", "", "{A}'S NAME IN THE DUST",
     "The rusted truck at the edge of camp has a hood furred with dust, and at the wake the children wrote {A}'s "
     "name on it with a finger. Then they drew a sun and a dog and a rude word. Nobody rubbed any of it out. It "
     "rained once, and the next dry day somebody wrote the name again, a little neater. I think I know who."),
    ("*", "", "ONE ROW EACH",
     "A grey scarf is going round camp and each person knits one row on it before passing it on: the cook, the "
     "scouts, the old man who can't see the stitches. The scarf for {A} is longer than anyone's arm. When it was "
     "done we laid it over {B}'s knees, and {B} said the wool was uneven and then wouldn't let anyone take it away."),
    ("*", "", "THE PRICE STANDS",
     "At the market {A} always asked a fair price and never one coin more, and we've agreed to keep to it. A trader "
     "tried to bargain our old goods down today and was told, gently, there is a price and it will stand. The trader "
     "paid it, looked puzzled, and I expect will be back next week. Which is the point."),
    ("*", "", "THE BLUE DOOR",
     "{A} once said the gatehouse door ought to be blue, the colour of a good morning, and got laughed at. The day "
     "after the wake somebody found a tin of old blue paint in the cellar. By noon half the camp had painted a "
     "stroke each, badly, and the door stands out against the grey like a bruise. Honestly it's the ugliest thing we "
     "own and I'd fight anyone who touched it."),
    ("*", "", "THE RACE NOBODY WON",
     "Every runner in the spring race stopped a body's length short of the line and walked the last strides "
     "together, because {A} always won it. {B} came in last. We held a place open. I recorded no winner."),
    ("*", "", "ONE TOOL EACH",
     "{A}'s workbench stayed untouched for a week. This morning the carpenter said it was time. Everyone who knew "
     "{A} took one tool and one job: the plane, the bent saw, the awl. We'll use them this month for the small "
     "repairs the camp always has waiting. {B} took the mallet, the one with a groove worn into the handle by a grip "
     "that was not {B_his}. It doesn't fit {B}'s hand yet. {B} says that's fine."),
    ("*", "", "THE BABY'S MIDDLE NAME",
     "A baby was born the week after {A} died. The parents asked at supper, aloud, whether {A}'s name could be the "
     "middle name, with {B} sitting right there. {B} said yes. Then \"Say it again.\" They did."),
    ("W", "", "ONE LONG HORN AT DUSK",
     "At dusk the motor pool leaned on the horn of {A}'s old patrol truck, one long note round the stadium and back "
     "off the stands. Fuel is tight. Nobody grudged it."),
    ("W", "", "{A}'S MUG ON THE PEG",
     "A chipped tin mug hangs on a peg by the mess door with {A}'s number in grease pencil on it, and nobody drinks "
     "from it. Whoever comes off night watch fills it with whatever's hot and hangs it back, and it's cold by the "
     "time anyone remembers. {B} drank from it once, quickly, then rinsed it and hung it up again. The QM wants it "
     "gone. I say leave it a month. It does get a bit sad watching someone fill a mug nobody drinks from, but I also "
     "notice the night watch comes in off the wall looking at it first, before they look at the stove, and that "
     "tells me what it does for them. We will keep it on the peg through the winter at least. After that I'm not "
     "sure."),
    ("W", "", "TWO FINGERS TO THE BROW",
     "The squad has a sign for {A} now, two fingers to the brow and a flick outward, used on patrol wherever we "
     "would have said the name. Recruits who never met {A} use it. {B} uses it in the dark, where nobody can see."),
    ("W", "", "THE BEST TIME ON THE COURSE",
     "The training course through the stadium concourse has a chalk board for best times, and {A}'s is still at the "
     "top. The instructor won't rub it out. The instructor chalked a line beneath it: \"Beat this.\" Recruits run the "
     "course watching that board, and two of them have come close. One cried at the finish. Good. It's supposed to "
     "hurt."),
    ("W", "", "THE FLAG HALFWAY",
     "The flag on the stadium rim went halfway down at sunrise and the guard stood to on the ramp. {B} watched it "
     "from the north wall all morning. I did not ask who it was for."),
    ("W", "", "THE SHORTEST EULOGY",
     "The captain's eulogy for {A} was four lines long and corrected twice in pencil. \"{A} was on time. {A} did the "
     "work. {A} was owed more than we gave. Dismissed.\" Nobody moved for a moment. Then the mess cook, who has never "
     "once spoken up in front of the squad, said, \"That's all of it,\" and the ranks broke. The cook is right. I've "
     "been trying to add to it for an hour and can't. I wanted to say something afterwards and didn't. Nobody did. "
     "In the mess the soup went round and not one person said a word until the cook banged the pot and said eat. The "
     "captain had gone back to the office by then. I think four lines was all {A} would have wanted, if I'm honest. "
     "It was fair, and it was short, and it was true."),
    ("W", "", "A BLACK PIN ON THE OPS MAP",
     "A black pin went into the ops map today where {A} fell. The map officer straightened it with a thumb "
     "afterwards. {B} stood in the door looking at it, then left. There are too many black pins on that map."),
    ("S", "", "A LINE FOR {A} IN THE HYMN",
     "We put a new line in the evening hymn for {A}. It was sung unsure tonight and with more nerve at dawn. The "
     "children's idea, not the Elders'. I hope the Elders do not mind."),
    ("S", "", "SEA GLASS FOR {A}",
     "Our chapel window is a mosaic of sea glass, one piece for each of the dead, and the glassmaker set {A}'s into "
     "the lower left today. Green, with a milky edge. It threw the first light of morning on the stone floor, and "
     "{B} knelt in the green patch of it and did not move until the lamps were lit. Nobody asked {B} to."),
    ("S", "", "{A}'S NAME ON THE BOW",
     "The old skiff {A} patched was painted anew, and {A}'s name went on the bow in white with the mark the island "
     "puts for the faithful. We launched it at the flood tide, empty, and rowed once round the bay. {B} was asked to "
     "stand in the bow, and stood there, and kept eyes away from the name. I'd have done the same."),
    ("S", "", "THE FIRST FISH GOES BACK",
     "The first fish out of the first net went back to the sea alive this morning, in {A}'s name. It lay stunned a "
     "moment, then flicked and was gone. An old fisher said that was right. We lost the catch and I can live with "
     "it."),
    ("S", "", "A SPOON OF HONEY",
     "The keeper of the hives opened a comb at the meeting house, and each of us took a spoon of honey for {A}, and "
     "no more. It was the only sweetness anyone has had this month. A child took two spoons and was not stopped. {B} "
     "licked the spoon clean and sat holding it a long time. I'll say it plain: I wanted a third."),
    ("S", "", "THE VERSE {A} LOVED",
     "The Elder read the teaching {A} loved best, the short one about the lamp and the long road, in the plain voice "
     "we keep for the dead. Halfway through the Elder paused and asked whether anyone wished to go on. {B} said the "
     "next line, from memory, and the one after that. Nobody breathed. The Elder let {B} finish, then nodded, and I "
     "think we all learned something about {B} tonight. It was the first time I heard {B}'s voice go steady all "
     "week. The rest of the evening {B} said little, but ate a full bowl, and I took that for a good sign. The Elder "
     "told me later that the verse is not usually learned by heart by anyone under thirty. So {A} must have recited "
     "it many times, in earshot. That is a kind of teaching too."),
    ("S", "", "RAKED SHINGLE",
     "At dawn the path down to the water was raked smooth, chapel to tideline, and left unwalked. We watched from "
     "above while the light caught the combed stones. Then {B} went down it alone, last, and left the only marks in "
     "it, clear and exact. The tide was already taking them while {B} stood there. We said the morning words, and I "
     "will not forget how straight those prints were."),
]

POOLS["grief.vow"] = [
    ("*", "", "THE POLE ON THE FLOOR",
     "{B} prods every floor with a long pole before stepping on it. The scouts laughed. Then the pole went through a "
     "board with a two-storey drop underneath. One of them has cut a pole of {B_his} own."),
    ("*", "", "THE MEDIC'S TABLE",
     "{B} sits down at the medic's table every morning and asks for the next job: boil the cloth, wash the knife, "
     "hold the lamp. The medic, who never wanted an assistant, started explaining what each thing is for. By the "
     "third week {B} could close a gash with a curved needle and a steady hand, and didn't look away. I cut my thumb "
     "yesterday and {B} stitched it. I won't say it didn't hurt. The medic says {B} has good hands and a poor "
     "stomach for it, and will probably be better off for both. I have been going to see the medic more than I need "
     "to lately, mostly to watch. {B} doesn't talk during the stitching, only counts. Seven, eight, nine, ten. Then "
     "the knot."),
    ("*", "", "THE SACK ON THE ROPE",
     "{B} drags a sack of sand the weight of a grown person across the yard every dawn on a rope. The cook says it "
     "is the strangest thing ever seen here. {B} says nobody is getting left on the floor again."),
    ("*", "", "THE HIDING GAME",
     "{B} taught the children a game: when the bell rings you go to your place and make no sound. Behind the barrel, "
     "under the stair, in the empty trough. They played it for fun at first and now for real. {B} times them with a "
     "rag of cloth and the best time drops every day. I'd rather they never had to use it."),
    ("*", "", "A LITTER BY THE GATE",
     "{B} built a litter from two poles and a tarp and hung it by the gate, straps stitched in double thread. Nobody "
     "asked what for. It was in use within minutes the first time we came back with wounded. Good work."),
    ("*", "", "A SKILL A WEEK",
     "{B} chalked a list on the cookhouse wall: how to brew a fever tea, how to splice a rope, how to set a bone. "
     "One new skill every week, taught by whoever in camp knows it. The old ones were pleased to be asked. \"So the "
     "next gap is smaller,\" {B} said, and ticked off the first. I'm down to teach the rope one. Friday."),
    ("*", "", "MUD AND STRAW ON THE THIN PLACES",
     "{B} walked the wall at dusk with a bucket of clay and a fistful of straw and found the thin places: a gap "
     "where a brick had gone, a hollow under the footing. Each got a plug, thumbed in flat and wet. Eleven nights it "
     "took. On the twelfth a sentry reported a Runner at the wall that went all the way round and did not find the "
     "way in. That's our proof, then."),
    ("*", "", "THE LONG WAY ROUND",
     "{B} takes the long way now: round the open street, behind the garage, along the shadowed wall. It adds an hour "
     "to every errand. \"Shorter is how it happens.\" A few of us walk it too."),
    ("*", "", "A MILE BEFORE BREAKFAST",
     "{B} runs the wall circuit before the first fire with a sack of stones across the shoulders. Second month, half "
     "the time. \"Not fast enough yet.\" Round again."),
    ("*", "", "{A}'S NAME BEFORE EVERY DOOR",
     "Before opening any door on a raid, {B} says {A}'s name once under the breath, the way another person might "
     "knock. It takes no time and costs nothing. The squad noticed and said nothing, and every door now opens half a "
     "second slower than it would have. In that half second a scout caught the glint of a trap wire last week. I'd "
     "never have believed it."),
    ("*", "", "THE ROUTES BY HEART",
     "{B} has learned every route on the raid maps until the streets can be walked with eyes shut: the turnings, the "
     "alleys, the places where the floor gives. Recruits get quizzed in the dark at the evening fire. \"Left at the "
     "bakery, then?\" \"Left at the bakery,\" says the recruit. \"And?\" And the recruit has to think, and {B} waits."),
    ("*", "", "THE CLICK IN THE DARK",
     "{B} stood in the black yard at night with a tin whistle, making the dry click of an infected jaw over and over "
     "so the scouts would learn it in their bones. It's a hateful sound. They hated {B} for it, a bit, for a week. "
     "Last night a real one clicked out in the dark and not one of them froze. {B} was right. I'm saying so because "
     "nobody else will."),
    ("*", "", "A CODE OF RAGS",
     "{B} sewed coloured rags into a code and stitched them to every sleeve: red for wounded, white for clear, black "
     "for run. Three evenings it took, and every scrap in the camp's bag. Nobody got it at first. By the second "
     "raid, a black rag held up by a scout at the far end of a street got the whole squad moving at once. Worth "
     "every scrap."),
    ("W", "", "THE CODEBOOK BY LANTERN",
     "{B} copied out the whole radio codebook by hand, three times, night after night in the signal tent, until the "
     "code words came as fast as breathing. The operator offered a spare copy. \"Not the same,\" {B} said, and kept "
     "writing. Last night the net went to pieces in a storm and {B} was the only one in the tent who still knew the "
     "codes."),
    ("W", "", "BARBED WIRE ON THE PRACTICE FIELD",
     "{B} strung barbed wire at knee height across the stadium practice field and crawls under it in the dark, rifle "
     "across the forearms, day after day. Recruits watch from the stands. By the second week {B} could do the whole "
     "length without touching a barb and started teaching it. That's hell on the uniforms, the QM says. Fine. The QM "
     "can sew."),
    ("W", "", "A QUESTION FOR THE PRISONER",
     "{B} asked the guard to be let in to see the Scar in the cage, to put one question: where the crossing is. The "
     "Scar looked at {B} a long time and then answered, in a flat voice, and {B} wrote it down. No more was said and "
     "nothing was done. {B} came out holding the paper like a lantern. We'll check the answer tomorrow. If it's "
     "good, the Scar eats well."),
    ("W", "", "SANDBAGS ON THE NORTH WALL",
     "{B} restacked the sandbags on the north wall at night, one by one, correcting the slump on the weak corner. "
     "The corporal said that was work for a detail. \"I am a detail,\" {B} said, and went on hefting. By dawn the "
     "corner stood square, and the corporal had a bag on each shoulder and nothing to say."),
    ("W", "", "A RED LENS ON THE FLASHLIGHT",
     "{B} swapped the lens of a flashlight for a square of red glass and went out on night patrol with it, to keep "
     "the eyes ready for the dark. Others laughed. Then they tried it themselves and saw things down the road they "
     "hadn't seen before. The QM is out of red glass. I'd like to know where I'm going to find a lens now."),
    ("W", "", "THE PERIMETER, TWICE A NIGHT",
     "{B} asked for the double patrol, the long walk round the FOB at midnight and again at four, with a dog at heel "
     "and no partner. The sergeant checked the roster, found it legal, and signed. {B} has walked it every night for "
     "a month. The dog sleeps through the day. Nothing has come near the wire."),
    ("S", "", "FLETCHING BY CANDLE",
     "{B} fletches arrows by candle with gull feathers, trimming each vane with a shell edge. \"Fifty, and then fifty "
     "more.\" The children are carrying feathers to {B}'s door. Her Light, let it be enough."),
    ("S", "", "TRACKS IN THE TIDE MUD",
     "{B} walks the tide flats at dawn reading every print: gull, crab, fisher, and the long flat prints of a Wolf "
     "scout who landed the night before. {B} measured them with a hand and drew them in the wet sand with a stick. "
     "Soon our scouts could read them too, and one dawn they found a track before the tide did."),
    ("S", "", "A LADDER DOWN THE CLIFF",
     "{B} wove a ladder of cord and driftwood down the cliff to the cove, a way down only we know. Every rung tested "
     "with the full weight of the body and sworn at. Then {B} climbed it in the dark, eyes shut. I held the top."),
    ("S", "", "A SLING AND THE GULLS",
     "{B} took up a sling and spends evenings knocking gulls off the harbour wall at a hundred paces. The Elders "
     "disapprove of the waste. \"It is practice,\" {B} says. \"The Wolves will not sit as still.\" By the end of the "
     "season the gulls kept clear of {B} entirely, and the Elders have stopped asking."),
    ("S", "", "A NEW CALL FOR DANGER",
     "{B} made up a new danger whistle, three falling notes and a pause, and taught the scouts at dusk. \"If I am "
     "ever not there to say so, this will say it.\" A child used it first."),
    ("S", "", "THE WATCH ON THE BELL ROCK",
     "{B} asked the Elders for the watch on the Bell Rock, where the sea is loudest and the nights longest. They "
     "gave it, with a lamp and a blanket. {B} sat there dusk to dawn for a month, scanning the black water. No Wolf "
     "came ashore in that month, and {B} counts that as the Rock's doing. I'd call it {B}'s. But I won't say so "
     "aloud. Humility is also a prayer."),
]

POOLS["grief.item"] = [
    ("*", "", "USED FOR THE WRONG JOB",
     "{B} wedged a door open with {A_item} on a hot afternoon, and the cook, passing, stopped dead. Nobody has ever "
     "used the thing for anything so ordinary. {B} left it there a minute on purpose, to see if the world would end, "
     "and it didn't. Then {B} lifted it out and brushed the dust off. The door sticks, by the way. We still need a "
     "wedge."),
    ("*", "", "WARMED ON THE SILL",
     "On the first clear morning {B} put {A_item} on the windowsill in the sun and watched it, turning it a quarter "
     "turn every few minutes the way you turn bread. I left a mug by the sill."),
    ("*", "", "THE WAGON NEARLY LEFT WITHOUT IT",
     "We got the order to move out fast this morning, and {B} was already on the wagon when {B_he} remembered "
     "{A_item} was still under the bunk. {B} jumped down and ran back through the emptying huts and came out holding "
     "it up over {B_his} head. The driver had been cursing us for ten minutes and held the wagon three more seconds "
     "anyway. I'd have left. Glad it wasn't me on the reins. We lost the better part of a morning packing, and the "
     "whole column is still grumbling about the hut that got left half-stripped. Not one of them said a word about "
     "the delay when they saw what {B} was carrying."),
    ("*", "", "AN HOUR ON LOAN",
     "The cook asked to hold {A_item} for an hour. {B} handed it over and the cook sat with it in the kitchen "
     "corner, saying nothing, wiping one eye with a floury wrist, then gave it back in a clean cloth. I'm not saying "
     "a word about it."),
    ("*", "", "HELD ABOVE THE WATER",
     "The street flooded to the waist overnight and {B} waded it with {A_item} held up over {B_his} head, both hands "
     "locked round it. The water was black and cold and had things in it. {B} reached the far kerb soaked to the "
     "neck, with the thing dry as bread. The scouts, who took the long way round, were still laughing when {B} sat "
     "down. Let them laugh."),
    ("*", "", "{A}'S PRIVATE NAME FOR IT",
     "{A} had a private name for {A_item}, a silly one, and nobody else was ever told. Today {B} heard {B_himself} "
     "use it on a child in the yard without thinking: \"Hand me the...\" and out came the name. The child said it "
     "back, delighted. {B} let it stand, let it spread, and by evening half the camp was using it. It's a silly name "
     "and I won't write it down."),
    ("*", "", "A MONTH UNTOUCHED",
     "{A_item} sat in {B}'s locker a month, untouched. Tonight {B} took it out, held it to {B_his} cheek a minute, "
     "put it back, and slept properly for the first time in weeks. I'll take that."),
    ("*", "", "HEAVIER IN THE DREAM",
     "{B} told me about a dream. {A_item} weighed as much as a person and {B} carried it across a great flat field, "
     "arms aching, and at the far side it got lighter, and lighter again, until it was only a thing in the hand. {B} "
     "woke with the arms still aching and went to find it on the shelf, and it was exactly the size it always was. I "
     "don't read dreams, but that sounds like a good one to me."),
    ("*", "", "COUNTED IN WITH THE STORES",
     "At the quarterly count the quartermaster came to {A_item} among {B}'s things and made a mark on the tally "
     "board. \"That's not stores,\" said {B}. \"Then what is it?\" The quartermaster waited, pencil raised. {B} didn't "
     "know and said so, and the quartermaster stuck the pencil behind an ear and went on to the next bunk. I'd have "
     "called it a keepsake and left it. {B} wanted a better word, and there isn't one."),
    ("*", "", "IN THE OTHER SLEEVE",
     "{B} turned the camp upside down looking for {A_item}: under the bunks, in the cookhouse, down the well rope. "
     "The scouts joined in without being asked. We found it in {B}'s own sleeve, where {B} put it that morning. "
     "Nobody said anything. The cook set a mug of tea down and {B} drank it standing up. Three hours of searching "
     "and nobody laughed. I'm proud of us."),
    ("*", "", "A DRAWING OF THE THING",
     "A child drew {A_item} on the back of a ration slip in blue crayon, with great care and a very wrong "
     "perspective. It has a face. It's holding hands with two stick people, one of them labelled {A}. The child gave "
     "it to {B} without a word, and {B} pinned it up over the bunk. Where the child got a blue crayon, nobody will "
     "say. I want one for the log."),
    ("*", "", "A DAB OF RED PAINT",
     "{B} put a dab of red paint on {A_item}, small enough to hide under a thumb, so it can never be mistaken or "
     "taken in the confusion of a raid. It dried tacky in the sun. {B} touched it for a week to see if it had set, "
     "until the red was rubbed to a stain, and then painted it fresh. Anyone who steals that will have paint on "
     "their hands for a month."),
    ("*", "", "LET GO FOR THE STITCHES",
     "The medic needed both of {B}'s hands to close a cut across the palm and told {B} to put {A_item} down. {B} "
     "couldn't. So the medic stitched round it with {B}'s fingers still locked on the thing, and says it was the "
     "hardest sewing of the year. The scar on {B}'s palm runs around the shape of it. The medic wouldn't take "
     "anything for the job."),
    ("W", "", "SWABBED AT THE GATE",
     "The checker swabbed {A_item} at the FOB gate, as the rule says, and held it to the scanner. {B} stood rigid. "
     "The strip stayed white. The checker handed it back and swabbed the gate latch too, for form. Logged as "
     "routine."),
    ("W", "", "BESIDE THE MAP",
     "While the officers planned the next raid, {B} set {A_item} on the corner of the map table to stop it curling. "
     "They worked round it. One of them moved a marker off the paper and onto it. Nobody commented, and nobody "
     "should."),
    ("W", "", "KEEP IT CLEAN, SAID ISAAC",
     "On review Isaac walked the line slowly and stopped at {B}. A long look went to {A_item} at the belt, and "
     "stayed there. \"Keep it clean,\" said Isaac, and moved on. {B} polished it that night till it shone, and the "
     "next day on the line Isaac didn't stop at all. Take that how you like. I take it as a pass."),
    ("W", "", "A DAY AT THE ARMOURER'S BENCH",
     "{B} spent a whole off-duty day at the armourer's bench with {A_item} under the lamp, working at it with "
     "solvent and a brush the width of a finger. The armourer left a rag and a stool. By dusk it was clean to the "
     "seams, and {B} couldn't recall why it mattered, only that it did. I call that a good day off."),
    ("W", "", "A NOTCH IN THE DASH",
     "{B} propped {A_item} on the dashboard of the patrol truck and watched it slide at every bend. The driver "
     "started bracing it with a thumb on the sharp turns without being asked. By the end of the road there was a "
     "notch cut in the dashboard with a penknife, just the right size to hold it. The motor pool is going to "
     "complain. I'll tell them it was a bullet."),
    ("W", "", "ENGRAVED AT THE ARMOURY",
     "The armourer offered to engrave {A_item} with the number and the date, which is sometimes done as a courtesy. "
     "{B} said no, then yes, then asked for the number only. It's scratched in small and square on the underside, "
     "where only the owner will find it. Good work, and quick, and I never saw the armourer charge for it. Nobody "
     "asked for the date, so there isn't one."),
    ("S", "", "SMOKE BEFORE PRAYERS",
     "Before evening prayers {B} held {A_item} in the cedar smoke and turned it slowly in the grey ribbon that goes "
     "up from the fire. The Elders do this for the tools of the dead, so that the work is carried on. The smoke has "
     "clung to it, and {B} says the smell is on {B_his} hands a week later. I do not think {B} minds. We will smoke "
     "it again at the turn of the moon."),
    ("S", "", "A STRAP OF KELP LEATHER",
     "{B} cut and dried a long strip of kelp, rubbed it with fish oil till it was supple as leather, and made a "
     "strap to carry {A_item} on the shoulder. It smells of low tide. The weaver, who judges these things, looked it "
     "over and said it would hold, that it was ugly, and that those two facts were not unrelated. I agree on both "
     "counts."),
    ("S", "", "WHAT THE CHILDREN CALLED IT",
     "The island children asked if {A_item} had a name and {B} said no. By next morning it had one, decided in a "
     "council behind the fish racks, and it's a good one. {B} used it once to see how it sounded and says it fits "
     "like a glove, and the children were extremely pleased. I won't write the name here. It's theirs."),
    ("S", "", "A BUCKET OF FRESH WATER",
     "Fresh water is precious here, kept in the stone butt under the chapel, and {B} asked the Elder for one bucket. "
     "It was given with a long look. {B} washed {A_item} in it, slowly, rinsing off a whole year of salt, and poured "
     "what was left over the roots of the apple by the wall. I thought it a waste until I saw the apple. The Elder "
     "says no more buckets till the rain."),
    ("S", "", "THE GULL AND THE SHINE",
     "A gull took a shine to {A_item} and followed {B} round the island all week, landing on the roof of the long "
     "house to watch. Once it dived and was met with a flung hat. The Elders hold that gulls are the dead's own "
     "messengers. {B} holds that this one is just a thief, and carries the thing in a pocket now. I side with {B}. "
     "I've seen what that gull does to the fish racks."),
    ("S", "", "LEFT HAND, RIGHT HAND",
     "The faithful carry what they treasure in the left hand, to leave the right free for the bow, and {B} has been "
     "practising it with {A_item}. At first it kept slipping across to the right out of habit. Now, three weeks on, "
     "{B} can carry it all day on the left and still draw a string with the right. {B} says one hand is learning "
     "from the other. I say {B} has stopped dropping things, which is progress."),
]

POOLS["grief.kid"] = [
    ("*", "Bkid sib", "THE FOURTH CUP",
     "{B} set out four cups for the pretend tea party on the step, and the fourth was for {A}. The other children "
     "said nothing. {B} poured into all four, handed the last one to the empty air and nodded gravely, as someone "
     "who's been thanked."),
    ("*", "Bkid", "A PAPER BOAT",
     "{B} folded a boat out of a page torn from a ration book and set it down on the flooded street, where the water "
     "runs slowly toward the sea. There was a pencil message on it, too small to read. {B} followed it down three "
     "doorways until it caught on a drainpipe, then stood watching for a bit and came home calmer. I've never seen "
     "the message. I never will. That's the point of it."),
    ("*", "Bkid par", "THE BEAR HAD TO BE TOLD",
     "{B} told the rag bear first, in the corner behind the stove, in a whisper, in order. What had happened, who "
     "had cried, who had given {B} a sweet. The bear listened with its one button eye. Then {B} washed the bear in "
     "the trough, hung it on the line and watched it all afternoon to make sure it dried. It did. It smells of soap "
     "now, which is better than the stove."),
    ("*", "Bkid par", "DO THE VOICES",
     "{A} used to read the old picture book aloud every night with a different voice for every creature. On the "
     "third night {B} held the book out to the cook and said, \"Do the voices.\" The cook tried a deep growl, a "
     "squeak, an owl. All of them wrong. {B} corrected every single one, and for the first time in days sounded "
     "bossy and alive. I'm bringing the cook a cup of something warm. The owl is still bad."),
    ("*", "Bkid", "A HAND AT THE CROSSING",
     "At the flooded crossing this morning {B} stopped halfway across the planks and put a hand out sideways without "
     "looking, the way you hold it out for somebody to take. Nothing there. One of the scouts saw, crouched down and "
     "took the hand instead. \"Wobbly plank,\" the scout said. \"We'll do it together.\" I'm glad it was them and not "
     "me. Anything I said would have been stupid."),
    ("*", "Bkid", "AGAIN",
     "At the evening fire {B} told the adults, \"Don't stop. Tell about {A}. Anything.\" So they did. The burnt stew, "
     "the lost goat. They went for an hour and ran out of stories, and {B} stood up in front of them with arms "
     "folded, a very small judge, and said, \"Again.\" They started over from the beginning. I think they'll have to "
     "keep doing it. I've got a new story ready for tomorrow, and it isn't a good one."),
    ("W", "Bkid par", "BOTH PARTS OF THE CHALLENGE",
     "The sentry taught {B} the night challenge and the answer to it, which a kid has no use for. This evening {B} "
     "walked the stadium wall saying both parts, the challenge in a high voice and the answer in a low one, the way "
     "{A} used to say it. The sentry on the next stretch heard every word and answered each time, in order, "
     "straight-faced. Good man. I'd have laughed and ruined it."),
    ("W", "Bkid", "ASLEEP IN THE KENNEL STRAW",
     "We found {B} at dawn in the kennel straw, curled up between two of the old dogs with a hand buried in a coat. "
     "The kennel master stood in the doorway for a long minute. Then {B}'s breakfast got carried down to the kennels "
     "and left by the straw, and the dogs were told in a low voice they were on duty. I expect the dogs took it "
     "seriously. They do."),
    ("S", "Bkid", "NAMING THE CRABS",
     "{B} crouched at a rock pool for the whole of a low tide and gave every crab a name. Nine of them. The fishers "
     "coming up the beach heard the names called into the pool and kept their faces straight. The last crab was "
     "called {A}. {B} watched it sidle under a stone and be gone. Someone ought to tell {B} that crabs come back "
     "with the tide. I will, tomorrow."),
    ("S", "Bkid", "WHERE THE GULLS GO AT NIGHT",
     "{B} lay on the shingle with an old Elder tonight watching the gulls come in, and asked where they go at night. "
     "\"The far side of the sea,\" said the Elder. \"Do they come back?\" \"Every morning.\" They stayed until the shingle "
     "was cold."),
]
