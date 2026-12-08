"""Wave-3 clan lore text: grief (numb, ritual, vow, item, kid). A = the dead, B = the one left."""
POOLS = {}

POOLS["grief.numb"] = [
    # ---- req "" (any bond) : 13 *, 6 W, 6 S
    ("*", "", "THE HENS AT THE WIRE",
     "The hens were {A}'s job, and at dusk today they gathered at the wire and complained, because nobody had fed "
     "them for two days. Nobody else moved. In the end {B} went in with the scoop of scraps and stood in the middle "
     "of them while they pecked at {B_his} boots. {B} counted them out loud twice to be sure: nine. We have been "
     "eating their eggs every morning, and nobody thought about who was feeding them. Somebody has to take over the "
     "hens. I'm putting my own name on the chore board for them tomorrow, and if {B} wants the job later, it's "
     "{B_his}."),
    ("*", "", "SWEEPING THE CLEAN PORCH",
     "{B} swept the porch at dawn again this morning, though it was swept last night and the night before. The broom "
     "goes carefully round the patch by the door where {A} used to sit and take off {A_his} boots. When the "
     "quartermaster came out with the morning list, {B} was still sweeping, so the quartermaster put the list down "
     "and held the dustpan so that there would be something to sweep into. It is the cleanest porch in the whole "
     "camp, and as long as {B} needs to sweep it, I'm going to let {B}."),
    ("*", "", "HALF A NAME",
     "{B} started to call {A} over in the supply line today and got as far as the first sound before stopping. The "
     "clerk at the counter stood waiting with the scoop in the air. {B} shut {B_his} mouth, took the flour and went "
     "out the long way round, behind the sheds. I was right behind {B} in the line, and I looked at the floor, and I "
     "think everyone else did too. It will happen again, and there is nothing any of us can do to stop it. I'm more "
     "worried about the day a month from now when the name comes out of {B}'s mouth without any catch at all."),
    ("*", "", "THE LANTERN ON THE RAIL",
     "For three nights {B} has lit a lantern and set it on the porch rail, because {A} always did that when somebody "
     "was still out after dark. {B} sits beside it until the last patrol is in, then blows it out and goes to bed "
     "without eating. Lamp oil is short and I know I should say something about it. I'll let it burn the rest of "
     "this week."),
    ("*", "", "WHERE THE TALK STOPS",
     "Whenever {B} walks into a room now, the talk stops halfway through a word. It has been three days since {A} "
     "died, and {B} has learned to see it from the doorway: whose eyes slide off, who suddenly finds something to do "
     "with their hands. By the fifth room today {B} had stopped going in at all and just stood in the doorway with a "
     "shoulder against the frame, listening to people start talking again once they thought {B} had gone. We do it "
     "because we don't know what to say, and that's no excuse. I'm as guilty as anyone. At supper tomorrow I'm going "
     "to sit down next to {B} and talk about {A} on purpose, and if the whole table goes quiet, they can listen."),
    ("*", "", "A NAME ON THE SLATE",
     "{B} wrote {A}'s name on the sign-out slate by the gate this morning out of habit, next to {B_his} own, and "
     "then stood there with the chalk in {B_his} hand. The name stayed up all day. The sentry, who uses that slate "
     "fifty times a shift, wrote everyone else's name round it. I won't be the one who rubs it out."),
    ("*", "", "FOUR MARKS IN THE PALM",
     "A trader passing through put a hand on {B}'s shoulder this afternoon and said what a good, happy camp this is, "
     "that you can feel it the moment you walk in. The trader knew nothing about {A}, who has been dead two days. "
     "{B} stood stiff under the hand until the trader moved on to the stores, then opened both fists, and there were "
     "four red marks in each palm where the nails had gone in, and one of them was bleeding. I wrapped it with a "
     "strip of clean cloth. The trader meant well, and I still wanted to push the whole cart back out of the gate."),
    ("*", "", "THE STAIN ON THE CUFF",
     "There's a brown stain on {B}'s shirt cuff from the day {A} died, and this morning {B} scrubbed at it in the "
     "wash trough until the skin over {B_his} knuckles split and bled into the water. The stain did not come out. "
     "The laundry keeper came over and told {B} it was probably only mud, and {B} threw the brush into the trough "
     "and said it was {A}'s and {B} knew it. Then {B} picked the brush back out and kept scrubbing for one more "
     "bucket before giving up. {Medic} wrapped {B_his} knuckles afterwards and told {B} to keep them dry for two "
     "days. I'm going to find {B} a clean shirt tonight and burn that one while {B} sleeps, and if {B} asks, I'll "
     "say it got lost in the wash."),
    ("*", "", "THE LINE IN THE REGISTER",
     "{B} read {A}'s line in the camp register this morning, and then asked for the pen and was told there was "
     "nothing to add. The register is a fat book with a cracked spine, and {A}'s line is a name, a date and one word "
     "in the clerk's tidy hand. {B} read it standing at the table with a finger under the letters, slowly, like a "
     "child learning. Then {B} held out a hand for the pen, and the clerk, after a moment, said that the line was "
     "complete and that was how the book was kept. {B} wanted to write something for {A}, and I don't even know "
     "what. Ink is not the problem. If the clerk still says no tomorrow, I'll write it in the margin myself."),
    ("*", "", "A BOW TIED, UNTIED, TIED",
     "{B} sat on the edge of the porch the morning after {A} was buried and tied and untied the same shoe for most "
     "of an hour. {B_He} tied it, looked at it, pulled the bow undone and tied it again, over and over. One of the "
     "kids watched from the step and finally offered to do the other shoe. {B} held out the foot and let the kid "
     "finish, bow and all, and said it was a very good bow. It was a good bow, and {B} went to the water run in that "
     "pair of shoes. I've asked the kid to sit with {B} again tomorrow morning."),
    ("*", "", "THE WRONG BACK IN THE CROWD",
     "{B} kept looking for {A} in the crowd at the trade tables today, two days after {A} died. Twice {B} started "
     "toward somebody of the right height in a coat like {A_his}, and twice the person turned round and was a "
     "stranger. The second time {B} had already put a hand on the stranger's shoulder, and then stood there "
     "apologising over and over until I took {B_his} arm and walked {B_him} back to the cart. We traded for salt and "
     "left early. I had planned to hand the bargaining over to {B} next week, because {B} is better at it than I am, "
     "and I'm not going to ask now."),
    ("*", "", "A BUCKET AT THE WRONG DOOR",
     "{B} carried a bucket of water to {A}'s door this morning and knocked before remembering. {B_He} left it on the "
     "step, and it stood there all day collecting dust on the water. I took it inside at dusk to save the water, and "
     "then {B} came looking for it and stood on the empty step until it was dark. That was a mistake, and I should "
     "have left it where it was."),
    ("*", "", "THE SECOND PAN",
     "Three days after {A} died, somebody dropped a pan in the mess hall and {B} laughed, one short bark, before "
     "{B_he} could stop it. For a moment nobody even reached for a spoon. {B} put a hand over {B_his} mouth as if "
     "something had escaped and went white. Then {cook} picked up a second pan and dropped it on purpose, with a "
     "face as serious as a judge, and the whole room let out the breath it had been holding. Two of the kids started "
     "dropping their spoons as well, and {cook} had to take the spoons away. {B} laughed again, properly this time, "
     "and then cried into {B_his} sleeve, and the people on either side moved closer. I'd have given anything to be "
     "the one who thought of dropping that second pan."),
    ("W", "", "THE TAGS IN A CLOSED FIST",
     "The quartermaster stamped {A}'s tags this morning, kept one for the ledger as the FOB does, and handed the "
     "other one to {B}. {B} held the chain in a closed fist all through the morning briefing, and the edge printed a "
     "red line across {B_his} palm that was still there at supper. I gave that briefing and never once looked at "
     "{B}."),
    ("W", "", "THE RIFLE CLEANED THREE TIMES",
     "{B} stripped and cleaned {B_his} rifle after {A}'s funeral, then again before lights out, and was reaching for "
     "the oil a third time when the armourer took the rifle away. \"It's clean,\" the armourer said. \"Look at it.\" The "
     "barrel shone and {B_his} hands had nowhere left to go, The armourer said {B} had gone through half a tin of "
     "oil in one night, which we can't spare. {B} sat on the armoury bench rubbing {B_his} thumbs together until the "
     "armourer sent for me. I walked {B} back to the bunkroom and sat on the next bunk until {B} slept. I've put {B} "
     "on tomorrow's range cleanup, a full day of hard work, because those hands need something to do or they'll find "
     "something worse."),
    ("W", "", "COUNTING THE FLOODLIGHTS",
     "{B} watched the stadium floodlights come on from the stands tonight, one lamp at a time with a clank, and "
     "counted them under {B_his} breath the way {A} used to count them out loud to annoy the engineer. {A} made a "
     "game of it every night, guessing which lamp would come on last and betting a cigarette on it. {B} lost the "
     "count at thirty and started again from one, and then lost it again and sat there in the dark until the guard "
     "came round. The engineer heard about it and offered to bring the lamps up all at once tomorrow so {B} wouldn't "
     "have to count. I said no. I think {B} needs to keep losing the count for a while, and I'm going to sit up "
     "there with {B} tomorrow night and lose it too."),
    ("W", "", "THE BOX MARKED RELATIONSHIP",
     "At the FOB office this morning the clerk pushed a form across the desk to {B} and tapped the box marked "
     "relationship. {B} wrote {A_rel} in capitals and then stared at the word, because it was the first time anyone "
     "had made {B} write it down as something finished. The clerk stamped the form without looking up. I should have "
     "filled that form in myself so that {B} never had to see it."),
    ("W", "", "THREE DAYS OFF THE ROSTER",
     "The sergeant took {B} off the patrol roster for three days after {A} died, but {B} was up on the north wall "
     "before first light anyway, in full kit, with nobody to relieve. When the sergeant ordered {B_him} down, {B} "
     "climbed down, walked to the far end of the wall and went straight up the next ladder. By noon {B} still had "
     "not eaten, and {B_his} hands were shaking so hard on the rail that the sentry beside {B_him} quietly took the "
     "rifle and unloaded it. {Medic} says {B} has slept maybe four hours since {A} died, and that a body runs on "
     "nothing like that for a few days and then simply stops. I sat with {B} on the wall through the whole afternoon "
     "watch, because I could not think of anything better to do and I did not want {B} up there alone. Tomorrow I'm "
     "putting {B} on my own shift, so at least somebody is watching {B_him} while {B_he} watch{B_es} the street."),
    ("W", "", "CLEARING {A}'S LOCKER",
     "The clerk cleared {A}'s locker today, on the second day, because that is what the form says, and {B} stood in "
     "the doorway and watched every item come out. There were two shirts, a cracked shaving mirror, a deck of cards "
     "with the four of clubs missing, and half a bar of chocolate gone white with age. The clerk held the chocolate "
     "up, and {B} said to throw it away, then said no, give it here. It's in {B_his} pocket now, and {B} keeps "
     "touching the pocket to check it's still there. The shirts went to the stores and the cards went to the mess "
     "hall. The clerk wrote every item on the form, and {B} signed for all of it without reading a line. I'd bet a "
     "week of my rations that chocolate never gets eaten."),
    ("S", "", "THE BASIN AND THE CLEAN CLOTH",
     "{B} washed {A}'s body this morning before the burial, because among the faithful the dead are washed by their "
     "own. An Elder handed {B} the basin and the clean cloth at the door of the washing house. It was cold seawater "
     "with a little lye soap, and {B} began with {A}'s hands, each finger in turn, and then had to stop and sit back "
     "on {B_his} heels with the cloth dripping in {B_his} lap. I stood by the wall holding the shroud and waited. "
     "When {B} was ready, we did the rest together, and I have never been so careful with my hands."),
    ("S", "", "THE ELDER'S ONLY QUESTION",
     "An Elder came to {B} the day after the prayers for {A} and asked only one question: \"What do you need?\" {B} "
     "could not answer it, so the Elder took a hammer and a bucket of nails down to the boat shed and asked {B} to "
     "come and hold the planks. They worked on the hull of the old skiff until dark, and {B} held every plank steady "
     "while the Elder nailed. Afterwards {B} ate a full bowl for the first time in two days and slept through until "
     "the morning bell. It was the only help {B} was given all week that did any good. I have been talking at {B} "
     "for two days, and tomorrow I will ask that same question and then keep quiet."),
    ("S", "", "A GAP IN THE EVENING PRAYER",
     "{B} lost the words of the evening prayer tonight for the first time in {B_his} life, three days after {A} "
     "died. {B_He} {B_has} known that prayer since before learning to read, and tonight {B} got as far as the word "
     "Light and then there was nothing where the next line should have been. The faithful on either side carried the "
     "prayer on in low voices, and {B} stood between them with lips moving over the gap until the end. I believe Her "
     "Light heard the gap as clearly as the words, and I will tell {B} so in the morning."),
    ("S", "", "THE YOKE AND THE BUCKETS",
     "It fell to {B} to carry the water up to the long house for the meals for the next three days, because the "
     "Elders give that work to the grieving so that their hands stay busy. It is forty steps up from the well and "
     "forty down, and the yoke bites into the shoulders until the skin goes raw. By the tenth trip {B} had stopped "
     "hearing the prayers from the long house and heard only the slosh of the buckets, and was grateful for it, {B} "
     "told me. I carried the last two loads myself, and my own shoulders ache tonight. The Elders were right about "
     "the work. {B} ate a full bowl tonight for the first time since {A} died, and I want two more nights like this "
     "one."),
    ("S", "", "THE NET LOFT AFTER PRAYERS",
     "{B} stayed in the net loft with the big wooden needle after the rest of us had gone to the prayer house to "
     "pray for {A}. A tear in the long net that should have taken an hour took three, because {B} kept pulling the "
     "knots out and tying them again, more neatly each time. The loft master looked in once, saw who it was, and "
     "went back down the ladder. It is the best repair on the island and I cannot fault it. Tomorrow I will stay "
     "behind from prayers and sit in the loft with {B}, because {B} will not come to the prayer house without {A}."),
    ("S", "", "A FLAT GREY STONE",
     "{B} skipped a stone on the shore path this morning, the way {A} always did when they walked to the boats. "
     "{B_He} chose it carefully, a flat grey one, and threw it badly, and it sank at the first touch. A fisher "
     "mending a boat nearby saw it and went on mending. I walked the rest of the way to the boats with {B} and did "
     "not mention it."),
    # ---- par : 2 *, 1 W, 1 S
    ("*", "par", "THE LAST ADVICE, FORGOTTEN",
     "{B} can't remember the last piece of advice {A} gave, only that it was annoying and that {B} waved it away. "
     "All week {B} has been going over that afternoon at the water store, trying to find the words or even the way "
     "{A} tilted {A_his} head saying them. {B} has gone and sat by the water store at the same hour every afternoon "
     "since, hoping it will come back. It was about boots, or about trusting someone, or about the price of salt at "
     "the trader's. Tonight {B} told me {B_he} would give a year of {B_his} life to know which. I told {B} it was "
     "probably about boots, because with {A} it usually was. I don't know that it's true, and I said it anyway, "
     "because {B} needed one of the three to be the answer."),
    ("*", "par", "THE MARKS ON THE SACKS",
     "{B} worked out {A}'s marks on the food sacks this morning, because {A} ran our stores and nobody else knew "
     "what they meant. Every sack has a charcoal mark in {A}'s hand: a cross, a ring, two lines, a dot. For two days "
     "we had been guessing, and {cook} had already opened a sack of seed for porridge before {B} stopped {cook}. {B} "
     "opened every sack in the row, checked what was inside and wrote the meanings on the wall: a ring for flour, "
     "two lines for beans, a dot for salt, and a cross for seed that must not be eaten. There were two sacks with "
     "crosses that none of us knew about. We came very close to eating the next planting, and I'm ashamed that "
     "nobody but {A} ever learned how our own food is marked."),
    ("W", "par", "A PAPER WITH THE NAME SPELLED WRONG",
     "{A}'s commendation came through from Isaac's office today, three days after {A} died, signed and stamped. The "
     "clerk handed it to {B} in an envelope tied with string, and {B} read it twice at the mess table, looking for "
     "one line about what {A} was like as a person. There were only dates, a unit number and {A}'s name spelled "
     "wrong. {B} folded it very small and put it inside {B_his} shirt anyway, and kept a hand pressed flat over it "
     "for the rest of the meal, eating with the other hand. When the patrol came in and the mess got loud, {B} got "
     "up and left with the bowl still half full. I saw the spelling and didn't point it out. Tomorrow I'll go to the "
     "office myself and make them write it out again properly, and if the clerk argues, I'll take it to Isaac."),
    ("S", "par", "THE OAR",
     "A fisher put an oar in {B}'s hands this evening to see whether {B} could go back out on the boats, two days "
     "after {A} died. The first strokes were bad: the blade went in too deep and dragged, and the boat swung round. "
     "Then {B} turned the wrist the way {A} showed {B} on an early morning years ago, and the blade skimmed and the "
     "boat ran straight. The fisher nodded once. {B} rowed the boat back in without speaking and sat in it at the "
     "landing until the bell. The fishers say a rower who can find the stroke again on the first evening will be "
     "fine. I will tell the Elders that {B} is ready for the boats, and I will go out with {B} on the first few "
     "mornings."),
    # ---- chi : 2 *, 1 W, 1 S
    ("*", "chi", "THE HIGH SHELF",
     "{B} tried to take the knife, the lamp oil and the fire striker down from the high shelf today, and couldn't do "
     "it. Everything dangerous went up there the year {A} learned to climb, and it has stayed there ever since. On "
     "the third day after {A} died, {B} decided there was nobody left to keep them from and reached up for the oil, "
     "and then stood with an arm raised until the arm started to shake. In the end {B} lowered the arm and left "
     "everything where it was. I'm not going to be the one who moves those things."),
    ("*", "chi", "CALLED IN THE SMALL HOURS",
     "{B} woke in the small hours sure that {A} had called out from the next room, the old call {A} used as a child "
     "when there was a bad dream. {B_He} {B_was} on {B_his} feet and across the floor before properly waking. The "
     "next room is the store now, and it held nothing but a stack of sacks. {B} sat down among the sacks in the dark "
     "and stayed there in case the call came again. I found {B} at first light, cold and stiff, and fetched a "
     "blanket. I don't know how to help with this, and I'm going to ask the older parents in camp tomorrow what "
     "helped them."),
    ("W", "chi", "INITIALS IN BLUE",
     "The supply sergeant asked {B} this morning to sign away {A}'s bunk, because a new recruit was arriving at noon "
     "and there was no other bed in the east block. {B} initialled the clipboard with the sergeant's pen, which "
     "leaked, and the ink left a blue smear on {B_his} thumb that {B} still hasn't washed off. At noon {B} sat on "
     "{B_his} own bunk across the room and watched the recruit, who came in with yesterday's convoy, put three "
     "shirts into {A}'s locker. The recruit asked {B} whether it was all right to use the top shelf, and {B} said "
     "yes and then went out. I told the sergeant it could have waited a week, and the sergeant showed me the list of "
     "people sleeping on the floor of the mess hall. The recruit needed that bed. I know that, and it still feels "
     "like we stole it."),
    ("S", "chi", "THE EXTRA CUP",
     "{B} went down to the shingle at the evening bell with two cups of tea, because {A} always came ashore first "
     "from the boats and {B} always had a cup waiting. When the boats came in, {B} held the second cup out toward "
     "them. The fishers saw it and lifted their oars one after another as they passed, and not one of them called "
     "out. {B} drank both cups at the water's edge, slowly, and then stood there until the last boat was tied up. "
     "{B_His} hands were red from holding the hot cups, and {B} had not eaten anything all day. I stood at the top "
     "of the beach and did not go down to {B}. Maybe {B} wanted to be alone, or maybe {B} was waiting for one of us. "
     "I do not know, and I keep asking myself which."),
    # ---- love : 2 *, 1 W, 1 S
    ("*", "love", "AN ARM ACROSS THE BLANKET",
     "{B} woke this morning with one arm stretched across the empty half of the bunk, palm up, the way {A} used to "
     "reach for {B_his} hand in the night. The arm had gone dead from lying like that for hours, and {B} sat on the "
     "edge of the bunk rubbing it and crying without making a sound until the feeling came back. It is the second "
     "night since {A} died. At breakfast {B} could not grip the spoon, so {cook} cut the bread into small pieces and "
     "set them in front of {B_him} without being asked. I sleep two bunks down, and I saw that arm on the blanket an "
     "hour before {B} woke, and I left it there because I could not bring myself to touch it. Tomorrow I'll ask the "
     "stores keeper whether the bunk by the far wall is free, so {B} can stop waking up on that side."),
    ("*", "love", "A TUNE WITHOUT WORDS",
     "{B} was humming over the pans tonight without knowing it, and {cook} said, \"That's the one {A} used to "
     "whistle.\" {B_He} stopped at once. {Cook} said, \"No, go on,\" and when {B} lost the place where the tune turns, "
     "{cook} hummed that part, and the two of them finished it together. I stood in the doorway until they were "
     "done."),
    ("W", "love", "TWO CUPS ON THE WALL",
     "{B} stayed up on the stadium wall until it was light this morning, because at that hour {A} always climbed up "
     "with a flask of something hot. Nobody came up. The day relief found {B} gripping the rail with both hands and "
     "had to say {B_his} name three times before {B} let go. {B} has been on that wall eleven hours out of the last "
     "twenty-four, and the sergeant has noticed. Tomorrow I'm going up there before dawn with two cups and a flask, "
     "and if {B} wants to stay, I'll stay too."),
    ("S", "love", "THE SPLIT ROCK",
     "{B} walked the cliff path tonight at the hour {A} and {B} always walked it, as far as the split rock where {A} "
     "used to stop and name every boat in the harbour. At the rock {B} named them one by one, in {A}'s order. At the "
     "last name {B} stopped, because that boat went out four days ago with the line fishers and {B} could not say "
     "whether it had come back. It has. I will go down to the moorings with {B} in the morning so that {B} can see "
     "it with {B_his} own eyes."),
    # ---- sib : 2 *, 1 W, 1 S
    ("*", "sib", "ONLY ONE OTHER WITNESS",
     "{B} told the story about the dog and the well at the fire tonight, the one from when {A} and {B} were "
     "children, and halfway through came to a part that only {A} ever remembered properly. {A} always told the "
     "middle, about the lie they told their mother afterwards and how long it took to get the dog out. {B_He} "
     "stopped, started that part twice, then filled the gap with a guess, and nobody at the fire can say whether the "
     "guess is right. {B} went to bed straight after, without finishing the tea. I heard {A} tell that story once, "
     "years ago, and I can't remember the middle either. {B} and I are going to write the whole thing down tomorrow, "
     "what {B} remembers and what I do, before any more of it goes."),
    ("*", "sib", "{A}'S LAUGH AT THE LONG TABLE",
     "Someone laughed at the far end of the long table tonight, and {B} spun round, because it was {A}'s laugh, "
     "hitch at the end and all. It belonged to a lanky stranger who joined us a week ago and went red at being "
     "stared at. \"Do it again,\" {B} said, in a voice so strange that the stranger did, once, nervously. {B} listened "
     "with {B_his} head tilted, said thank you, and left the hall without finishing supper, and went to lie facing "
     "the wall in the bunkroom. The stranger looked at all of us as if waiting to be punished. I went and sat with "
     "the stranger afterwards and explained, because none of it was the stranger's fault."),
    ("W", "sib", "THE MEAL CHIT STAMPED VOID",
     "At the stadium kitchen this morning {B} was handed {A}'s meal chit, stamped VOID in red, and told to turn it "
     "in at the next window. {B} stood in the line holding it between two fingers. At the window the clerk held out "
     "a hand for it, and {B} laid the chit down on the counter and then, without seeming to decide to, picked it up "
     "again and put it in a pocket. The clerk let it go. The chits are counted every week, and that one will be "
     "missing from the count. If anyone in the office asks about it, I'll tell them I lost it."),
    ("S", "sib", "THE HIGH PART OF THE HYMN",
     "{B} has always sung the low part of the evening hymn and {A} the high part, and tonight the high part was "
     "missing. {B_He} kept singing the low part alone, louder and louder, until a young voice from the back, cracked "
     "and unsure, came in on the high notes to cover the gap. When {B} turned round to see who it was, the voice "
     "nearly stopped, and {B} nodded at it and sang on to the end. I will find that young one tomorrow and ask for "
     "the high part again at evening prayer."),
    # ---- fri : 2 *, 1 W, 1 S
    ("*", "fri", "THE FAVOUR NOBODY NAMED",
     "{B} cancelled the favour {A} owed, at the fire tonight, in front of everyone. It was six years old, and "
     "neither of them had ever said what it was. {B} brought it up lightly, as if it were nothing, and the fire went "
     "very quiet. \"It's cancelled,\" {B} said. \"{A_He} {A_does}n't owe me anything.\" Then {B} got up without eating "
     "and went to bed. I think {A} never named the favour because naming it would have made it a debt, and {A} "
     "wanted it to stay a thing between friends. Now {B} has given it away for nothing, and I can see {B} already "
     "regretting it. I'm going to tell {B} tomorrow that a favour between friends doesn't need cancelling, and that "
     "{B} is allowed to keep it."),
    ("*", "fri", "THE LAST APPLE",
     "{B} took the long way back from the washhouse this evening, past the orchard, because that was the path {A} "
     "and {B} always took together. The orchard has been picked clean except for one apple at the very top of the "
     "tallest tree, too high for anyone to reach. {B} stood under it until a sentry came over and asked what was up "
     "there. \"Nothing,\" {B} said. \"A piece of fruit.\" The kids have been eyeing that apple for a week, and one of "
     "them will try to climb for it soon. I'm going to tell the kids to leave that one alone, and I'll give them one "
     "of mine instead."),
    ("W", "fri", "THE ONLY PHOTOGRAPH",
     "{B} found the photograph in the quartermaster's drawer today, soft at the corners from being handled. It shows "
     "{A} and {B} at the stadium gate in their first week, grinning under helmets borrowed from the armoury, both of "
     "them far too big. Nobody knew who had taken it. The quartermaster said it could stay in the drawer if that's "
     "what {B} wanted, and {B} took it and put it inside {B_his} shirt. It's the only picture of either of them that "
     "I know of. I want to find a frame for it before {B} wears it out."),
    ("S", "fri", "A NEW PARTNER AT THE OARS",
     "{B} rowed with a new partner today because {A} is dead, and for the whole first hour their strokes would not "
     "keep time. The blades clashed twice, and the second time {B} let go of the oar and sat with both arms wrapped "
     "round {B_his} knees while the boat drifted toward the rocks. The Elder at the tiller steered us clear and "
     "waited and did not call out. After a while {B} picked up the oar and began again very slowly, and the new "
     "partner slowed down to stay with {B_him}. We brought in half the catch we usually do, and the drying racks are "
     "half empty tonight. I rowed the boat beside them all morning, and tomorrow I'm putting {B} in my own boat so "
     "the new partner does not have to carry {B} alone."),
]

POOLS["grief.ritual"] = [
    ("*", "", "A BENCH FROM {A}'S DOOR",
     "When {A}'s hut was pulled down this week for timber to patch the fence, the carpenter kept the door and made a "
     "bench out of it, hinges and all, and set it under the eaves by the kitchen. For the whole morning nobody would "
     "sit on it. Then {cook}'s old dog climbed up, turned round three times and lay down across it, and people "
     "started laughing and sat down beside the dog, one after another, until the bench was full. {A} built that hut "
     "with {A_his} own hands in our first week here, and I'm the one who agreed to pull it down."),
    ("*", "", "THE FIRST BERRIES",
     "The first ripe berries from the bushes along the fence went on a plate for {A} tonight, because {A} had been "
     "watching those bushes for weeks and talking about the day they would be ready. The children stood around the "
     "plate all through supper with their hands behind their backs. By morning the plate was empty, and one of the "
     "youngest had a purple mouth and a very guilty face. Nobody scolded the kid. At six I'd have eaten them too."),
    ("*", "", "{A}'S RUNG ON THE LADDER",
     "The carpenter cut {A}'s name into the fourth rung of the lookout ladder today, deep enough to feel with a "
     "thumb, because {A} climbed that ladder more often than anyone. Everyone going up to the lookout touches the "
     "name now. {B} was last up tonight and stopped on that rung so long that the sentry above called down to ask if "
     "{B} was hurt. I'll take {B}'s watch tomorrow, so {B} doesn't have to climb past it again so soon."),
    ("*", "", "HANDS IN THE PLASTER",
     "Everyone in camp pressed a hand into the fresh plaster by the store door today, beside the handprint {A} left "
     "there on the day {A} helped build that wall. {B} put a hand right next to {A}'s and held it there so long that "
     "the plaster set round {B_his} fingers, and {B_he} had to work them loose. Mine is near {cook}'s, the one with "
     "the missing fingertip. Three people laid a hand over {A}'s print this afternoon to compare the size, and I was "
     "one of them."),
    ("*", "", "THE KITE IN THE STORE ROOM",
     "The children found {A}'s kite behind the barrels in the store room today, the one {A} had been promising to "
     "fly with them for a week, and took it up to the high field. It would not lift on its own, so the oldest ran "
     "the length of the field with it again and again until it finally went up crooked and dipping, which is exactly "
     "how it flew every time {A} tried. Somebody shouted that it was {A} all over, and the whole field laughed. On "
     "the last run it came down on the bunkhouse roof and tore a corner. I'll mend the corner tonight so they can "
     "run with it again tomorrow."),
    ("*", "", "NAMES SHOUTED DOWN THE CISTERN",
     "{B} went to the dry cistern behind the stable tonight and called {A}'s name down into it, the way the children "
     "do for fun because the echo comes back late. {B_He} called, listened, and called again for most of an hour, "
     "until {B_his} voice went hoarse. One of the children told me this morning that the cistern had answered with "
     "{A}'s voice, and I didn't correct the child. After {B} had gone to bed I went there myself and called the name "
     "once, and what else I said down there stays out of this journal."),
    ("*", "", "A SAPLING IN A BUCKET",
     "We dug a sapling out of the ditch today and planted it in a tin bucket by the door, with {A}'s name painted on "
     "the side in white. Whoever is up first waters it. It has put out two new leaves already, and one of the "
     "children counts them out loud to anyone who walks past. I'm fairly sure it's a weed and not a tree, and the "
     "child will never hear that from me."),
    ("*", "", "ONE PLANK LONGER",
     "The carpenter added a plank to the end of the common table tonight for {A}, the way one has been added for "
     "each of our dead, so the table is now longer than the room was built for. {A}'s plank came from the same old "
     "beam as the first one. {B} ran a palm along it before supper and got a splinter, because it has not been "
     "planed yet, and laughed at that for the first time in days. The carpenter said that at this rate the stove "
     "will have to move outside. It was meant as a joke and nobody laughed, and then everybody did. I'd rather the "
     "table were too long than have a gap in it, but I'm sick of watching it grow, and the planks are on me."),
    ("*", "", "A FIDDLE WITH THREE STRINGS",
     "Tonight the old cobbler played {A}'s fiddle for {A}, though it has only three strings, and scraped through the "
     "tune {A} always played badly. {A} loved that fiddle and played it terribly every night, and half the bunkroom "
     "used to throw boots. The cobbler played it even worse than {A} did. Everyone sat through the whole tune and "
     "clapped at the end, and I clapped hardest, because I threw the most boots."),
    ("*", "", "{A}'S NAME IN THE DUST",
     "At the wake for {A}, the children wrote {A}'s name with their fingers in the dust on the hood of the rusted "
     "truck at the edge of camp. Then they drew a dog, a sun and a rude word next to it, and nobody rubbed any of it "
     "out. This morning the water cart had to be parked beside that truck, and the driver backed it in twice to keep "
     "from brushing the hood. I've started walking the long way round it too."),
    ("*", "", "ONE ROW EACH",
     "The scarf for {A} was finished tonight. A ball of grey wool went round the camp for three days, and each "
     "person knitted one row before passing it on: {cook}, the scouts, the old man who can hardly see the stitches. "
     "It came out longer than anyone's arm and uneven all the way down. We laid it over {B}'s knees at supper, and "
     "{B} said the wool was lumpy and then would not let anyone take it away, even to eat. {B} wore it to bed. My "
     "row is the one with the dropped stitch near the end, and I'm leaving it in."),
    ("*", "", "THE PRICE STANDS",
     "At the trading table today we asked {A}'s kind of price, fair and not one bit more, because that is how {A} "
     "always traded. A trader tried to beat us down on the old boots and was told politely that the price was the "
     "price. The trader paid it, looked puzzled, and said {A} had sold to the trader the same way. That is the first "
     "time an outsider has said {A}'s name to me since {A} died, and I had to walk away from the table for a minute."),
    ("*", "", "THE BLUE DOOR",
     "{A} once said the gatehouse door ought to be painted blue, the colour of a good morning, and everybody laughed "
     "at {A} for it. Yesterday somebody found a tin of old blue paint in a cellar, and this morning half the camp "
     "lined up to paint one stroke each, badly. By noon the door was blue and streaked and dripping, and it stands "
     "out against the grey walls like a bruise. It's the ugliest thing we own. I laughed at {A} too, back then, and "
     "I'll fight anyone who paints over it now."),
    ("*", "", "THE RACE NOBODY WON",
     "We ran the camp foot race this evening, the one {A} won the last three times, and every runner stopped a "
     "body's length short of the finish line and walked the last strides together. Nobody planned it beforehand. {B} "
     "came in last, limping on a blister, and the others waited at the line until {B} was level with them before "
     "anybody stepped over. I keep the score book, and I wrote no winner for today."),
    ("*", "", "ONE TOOL EACH",
     "{A}'s workbench stayed untouched until this morning, when the carpenter said it was time to share out the "
     "tools. Everyone who knew {A} took one tool and one of the small repair jobs that have been waiting: the plane, "
     "the bent saw, the awl. {B} took the mallet, the one with a groove worn into the handle by {A}'s grip, and "
     "spent the afternoon fixing the gate hinge with it. The mallet doesn't fit {B}'s hand yet, and {B} hit {B_his} "
     "own thumb twice, hard enough to blacken the nail, and kept going until the gate swung true. I took the awl and "
     "mended the strap on my pack, and I thought about {A} every time I pushed it through the leather."),
    ("*", "", "THE BABY'S MIDDLE NAME",
     "A baby was born in the camp this week, and at supper tonight the parents asked out loud whether the child "
     "could carry {A}'s name as a middle name, with {B} sitting right there at the table. {B} put the spoon down and "
     "said yes, and then asked them to say the whole name once more. They said it, and {B} repeated it twice under "
     "{B_his} breath, as if learning it by heart. Then {B} held the baby for the rest of the meal and would not hand "
     "it back until it started crying for milk. I'm glad they asked at the table and not in private, because {B} "
     "needed the whole room to hear it."),
    ("W", "", "ONE LONG HORN AT DUSK",
     "At dusk the motor pool leaned on the horn of {A}'s old patrol truck for one long note, and it went all the way "
     "round the stadium and came back off the empty stands. {A} drove that truck on more raids than anybody. Fuel is "
     "tight and the battery was already weak, so the mechanics will have to push-start it tomorrow because of "
     "tonight. Nobody grudged it, and I'll be there to push."),
    ("W", "", "{A}'S MUG ON THE PEG",
     "{A}'s chipped tin mug hangs on a peg by the mess door with {A}'s number in grease pencil on the side, and "
     "nobody drinks from it. Tonight whoever came off night watch filled it with whatever was hot and hung it back "
     "up, and it went cold there. {B} came in at midnight, drank from it once, quickly, then rinsed it and hung it "
     "up again and stood with a hand on it for a minute. The quartermaster wants it gone by the end of the week, "
     "because the peg is needed and the mug is wasting coffee we don't have. I'm going to argue for a few more days, "
     "because I watch the night watch look at that mug before they look at the stove, and I can't be the one who "
     "tells them to stop."),
    ("W", "", "TWO FINGERS TO THE BROW",
     "The squad has started using a sign for {A} on patrol, two fingers to the brow and a flick outward, wherever we "
     "would have said the name on the radio. {A} used to do that to the gate guards every time a patrol went out. "
     "Recruits who never met {A} were doing it by this afternoon. {B} does it only in the dark, at the back of the "
     "line, where nobody can see. I've seen it every time, and I've let {B} believe nobody has."),
    ("W", "", "THE BEST TIME ON THE COURSE",
     "{A}'s time is still at the top of the chalk board by the training course in the concourse, and the instructor "
     "refused to rub it out today when the board was cleaned. Under it the instructor wrote \"Beat this.\" Six "
     "recruits ran the course this afternoon with their eyes on that board, and one came within two seconds and "
     "threw up at the finish. Another one cried. Nobody laughed at either of them. Good. I want every one of those "
     "recruits faster than {A} by our next raid, because we need them to be, and because {A} would have pushed them "
     "until they were."),
    ("W", "", "THE FLAG AT HALF HEIGHT",
     "The flag on the stadium rim went down to half height at sunrise today for our latest dead, and the guard stood "
     "to on the ramp for the whole morning. {B} was supposed to be on the sandbag detail and stood at the north wall "
     "watching the flag instead, and the sergeant let {B_him} stay there. At noon the flag went back up, and {B} "
     "went straight to the detail and carried sandbags until dark without stopping once, not even for water. I "
     "didn't need to ask who the flag was for. I've put {B}'s name on tomorrow's raid crew anyway, because {B} will "
     "want to be out there and I need every pair of hands we have."),
    ("W", "", "THE SHORTEST EULOGY",
     "The captain's eulogy for {A} was four lines long, with two words crossed out in pencil: \"{A} was on time. {A} "
     "did the work. {A} was owed more than we gave. Dismissed.\" Nobody moved for a moment. Then {cook}, who never "
     "speaks up in front of the squad, said, \"That's all of it,\" and the ranks broke up. In the mess nobody talked "
     "until {cook} banged the pot and told everybody to eat. I tried for an hour tonight to add something to those "
     "four lines, and I couldn't. \"Owed more than we gave\" is the line I keep reading, because I'm the one who "
     "decides how much we bring home, and lately it hasn't been enough."),
    ("W", "", "A BLACK PIN IN THE OPS ROOM",
     "A black pin went up on the ops room board today beside {A}'s name card, in the row with all the others for our "
     "dead. The duty officer pushed it in and then straightened it with a thumb. {B} stood in the doorway and "
     "counted the black pins out loud, every one of them, and then walked out before anybody could say anything. I "
     "counted them again after {B} had gone, twice, to be sure. The duty officer asked me if I wanted the board "
     "taken down while {B} was on the ops room shift this week, and I said no, because {B} would only ask where it "
     "went. There are too many fucking black pins on that board, and every one of them went in since we walked "
     "through the stadium gate."),
    ("S", "", "A LINE FOR {A} IN THE HYMN",
     "The children added a new line to the evening hymn for {A} today, about the nets {A} mended for them, and sang "
     "it at prayer tonight without asking the Elders first. They sang it shakily the first time and loudly the "
     "second. The Elders let it stand for tonight and said they would talk about it tomorrow. I hope they leave it "
     "in, and I will tell them so, because I am the one who taught the children the tune."),
    ("S", "", "SEA GLASS FOR {A}",
     "The glassmaker set {A}'s piece of sea glass into the chapel window today, low down in the left corner, among "
     "the pieces for our other dead. {B} chose it on the shore: green, with a milky edge. In the morning light it "
     "threw a small green patch on the stone floor, and {B} knelt in that patch through the whole morning prayer and "
     "then through the work hours after it, until the light moved off. The Elders let {B} stay. I did {B}'s share at "
     "the drying racks as well as my own, and I will do it again tomorrow if {B} needs another day."),
    ("S", "", "{A}'S NAME ON THE BOW",
     "The old skiff {A} patched was painted fresh today, and the Elders let {B} paint {A}'s name on the bow in white "
     "with the mark the island gives the faithful. We launched it at high tide, empty, and rowed it once round the "
     "bay with {B} standing in the bow. {B} kept {B_his} eyes on the shore the whole way so as not to look down at "
     "the name. When we landed, {B} jumped out into the shallows and walked straight up to the prayer house without "
     "helping to haul the boat. Nobody blamed {B} for it, and I hauled {B}'s side up the shingle myself."),
    ("S", "", "THE FIRST FISH GOES BACK",
     "This morning the first fish from the first net went back into the sea alive for {A}, because {A} always said "
     "the sea gives more to those who give something back. It lay still on the surface for a moment, then flicked "
     "its tail and was gone. An old fisherman said that was the right way to do it. The net tore on the rocks an "
     "hour later and we lost the rest of that catch, so the drying sheds will be half empty tonight. I'm not sorry "
     "about the fish."),
    ("S", "", "A SPOON OF HONEY",
     "The keeper of the hives opened one comb at the meeting house today for {A}, and each of us took one spoon of "
     "honey in {A}'s name. It is the only sweet thing anyone here has tasted this month. One of the children took "
     "two spoons and nobody stopped the child. {B} licked the spoon clean and then sat holding it for a long time, "
     "turning it over and over. I will say it plainly: I wanted a third spoon, and I am ashamed of how much."),
    ("S", "", "THE VERSE {A} LOVED",
     "The Elder read {A}'s favourite teaching at the prayer house tonight, the short one about the lamp and the long "
     "road, in the plain voice the island keeps for the dead. Halfway through, the Elder stopped and asked if "
     "anybody wished to go on. {B} stood up and said the next line from memory, and then the rest of it, steady and "
     "clear, while the whole hall held still. The Elder told me afterwards that hardly anyone under thirty knows "
     "that teaching by heart, so {B} must have heard {A} say it a great many times. {B} ate a full bowl after the "
     "prayers, the first in three days, and asked for more bread. I did not know {B} could do that, and I wish {A} "
     "had been there to hear it."),
    ("S", "", "RAKED SHINGLE",
     "At dawn today the path from the chapel down to the water was raked smooth for our dead, and nobody set foot on "
     "it while the morning prayer was said. Then {B} walked down it alone, as the one closest to the dead does, and "
     "left the only footprints in it. {B} walked slowly and in a perfectly straight line, and at the water's edge "
     "stood still until the tide began to take the prints. Then {B} came back up over the rocks at the side so as "
     "not to step in them again. The Elder told me afterwards that {B} had asked to walk it barefoot and was "
     "refused, because the shingle cuts. I would have let {B} walk it barefoot, and I told the Elder so."),
]

POOLS["grief.vow"] = [
    ("*", "", "THE POLE ON THE FLOOR",
     "{B} tests every floor with a long pole before stepping on it now, and the scouts laughed at that until "
     "yesterday, when the pole went straight through a board in the old hotel and there was a two-storey drop "
     "underneath. The scout who had laughed loudest cut a pole the same evening and has carried it everywhere since. "
     "I'm cutting one for myself tomorrow."),
    ("*", "", "STITCHES AT THE INFIRMARY TABLE",
     "{B} has been at {medic}'s table every morning since the funeral asking for the next job: boil the cloths, wash "
     "the knife, hold the lamp. {Medic} never wanted an assistant, but after the first few days started explaining "
     "what each thing is for, and now {B} can close a gash with a curved needle. Yesterday I cut my thumb open on a "
     "tin, and {B} put five stitches in it with a steady hand and never looked away. {Medic} says {B} has good hands "
     "and a weak stomach, and it's true: after every bad wound {B} goes outside, throws up behind the woodpile, "
     "rinses out and comes back in. If we come home short from the next raid, {B} will be the one stitching our "
     "people, and I'm not sure either of us is ready for that."),
    ("*", "", "THE SACK ON THE ROPE",
     "{B} has started dragging a sack of sand the weight of a grown person across the yard on a rope every morning "
     "before breakfast, from the gate to the kitchen and back. {Cook} says it's the strangest thing anybody has done "
     "in this camp. {B} says that the next time somebody is down and has to be dragged home, {B} will be strong "
     "enough to do it alone. This morning the rope tore the skin off both of {B}'s palms, and {B} wrapped them in "
     "rag and dragged the sack one more length, leaving brown marks on the rope. I'm giving {B} my gloves tonight, "
     "and I won't tell {B} to stop."),
    ("*", "", "THE HIDING GAME",
     "{B} has taught the children a game: when the bell rings, each child runs to a hiding place and makes no sound "
     "until {B} calls them out. There is a place for each of them, behind the water barrel, under the back stairs, "
     "in the empty trough. {B} started it after the funeral, because {B} wanted the children to know how to be quiet "
     "before they ever needed to be. Today the youngest stayed in the trough without a sound for eleven minutes and "
     "came out so proud that {B} gave the child {B_his} own bread. They still think it's a game, and I want to keep "
     "it that way for as long as we can."),
    ("*", "", "A STRETCHER BY THE GATE",
     "{B} built a stretcher from two poles and a tarp and hung it by the gate, with the straps sewn in double "
     "thread. The last time we brought someone home hurt, four of us carried them in a blanket and it tore halfway. "
     "We used the stretcher the same evening, when a recruit came back from the woodpile with an axe cut to the "
     "shin. I'm glad somebody thought of it before we needed it."),
    ("*", "", "A SKILL A DAY THIS WEEK",
     "{B} chalked a list on the kitchen wall today of things that only one or two people in camp know how to do: how "
     "to brew fever tea, how to splice a rope, how to set a broken bone. {B_He} want{B_s} each of them taught to "
     "everybody this week, so that when one of us is gone, the knowing is not gone too. {Medic} agreed to teach the "
     "bone-setting tomorrow, and the old hands were pleased to be asked for once. I'm down for the rope splicing on "
     "Friday, and I've been practising on a piece of cord all evening so I don't make a fool of myself in front of "
     "the recruits."),
    ("*", "", "MUD AND STRAW ON THE THIN PLACES",
     "A Runner went the whole way round our wall last night without finding a way in, and that is {B}'s work. Since "
     "the funeral {B} has walked the wall every evening with a bucket of wet clay and an armful of straw, plugging "
     "the thin places: a gap where a brick had fallen out, a hollow under the footing, a loose plank behind the "
     "latrines. {B} says it was the only thing that stopped {B_his} hands shaking. It took eleven evenings, and "
     "{B}'s fingernails are still packed with clay at every meal. Last night the sentry watched the Runner push at "
     "every one of those places, then give up and wander off toward the road. I have walked that wall almost every "
     "day since we came here and never saw half of those holes."),
    ("*", "", "THE LONG WAY ROUND",
     "{B} takes the long way round to every job now: around the open yard, behind the storehouse and along the "
     "shadow of the wall. It adds most of an hour to every errand. When I asked why, {B} said, \"Shorter is how it "
     "happens,\" and kept walking. Three of the younger ones have started walking it with {B}. That cost us an hour "
     "of water carrying today, and I'm letting it go for this week."),
    ("*", "", "A MILE BEFORE BREAKFAST",
     "{B} has run the wall circuit every morning before the first fire since the funeral, with a sack of stones "
     "across {B_his} shoulders. Today {B} finished it in half the time of the first day and went straight round "
     "again, saying it still wasn't fast enough. {B}'s feet are bleeding through the socks, so tonight I'm walking "
     "{B} to {medic} myself."),
    ("*", "", "{A}'S NAME BEFORE EVERY DOOR",
     "Before opening any door on a salvage run, {B} now says {A}'s name once under {B_his} breath, the way somebody "
     "else might knock. It takes half a second, and after the first day the crew stopped teasing {B} about it. Last "
     "week, in that half second, one of the scouts saw a trip wire across a doorway at knee height, tied to a jar of "
     "nails balanced over the frame, and nobody walked into it. {B} took the wire down and kept the jar. I've "
     "started saying a name of my own at doors, and I'm not going to write down whose."),
    ("*", "", "THE ROUTES BY HEART",
     "{B} has spent every evening since the funeral learning the streets around the raid sites by heart, from the "
     "drawings in the scouts' book, until {B} can walk them in the dark: the turnings, the alleys, the floors that "
     "give way. Tonight at the fire {B} started testing the recruits with their eyes shut. \"Left at the bakery, "
     "then?\" \"Left at the bakery,\" the recruit said. \"And then?\" The recruit had to think about it, and {B} waited, "
     "and waited, until the right answer came. I got one of the routes wrong myself, and {B} made me say the whole "
     "thing again from the start, in front of the recruits. We go out tomorrow, and I'll know that route."),
    ("*", "", "THE CLICK IN THE DARK",
     "A Clicker came right up to our fence last night, and not one of the scouts on watch froze, because {B} has "
     "spent a week teaching them what that sound means. Every night {B} stood in the dark yard clicking a tin "
     "cricket in a cupped hand, the closest thing we have to that sound, and made the scouts walk past it until they "
     "stopped flinching and learned to go still and quiet instead. They hated {B} for it, and one of them threw a "
     "boot at {B} on the third night. When the real one clicked out past the fence, the scouts on the wall stood "
     "like posts and let it wander off toward the road. {B} was right, and I'm writing it here because none of them "
     "will say it to {B}'s face."),
    ("*", "", "A CODE OF RAGS",
     "{B} sewed coloured rags onto everyone's sleeves this week, a code for when we cannot shout: red for wounded, "
     "white for clear, black for pull back. It took three evenings and every scrap in the rag bag, and {B}'s "
     "fingertips are pricked raw from the needle. Tonight {B} drilled us in the yard, holding up colours from the "
     "far end until everyone moved on the right one without thinking. {Medic} came out halfway through to ask where "
     "all the clean rags had gone, because the white ones were the ones being boiled for dressings. {B} would not "
     "give them back. Now I have to choose between {B}'s white rags and {medic}'s dressings, and whichever way I "
     "choose, somebody I care about is going to be angry with me."),
    ("W", "", "THE CODEBOOK BY LANTERN",
     "{B} has copied out the whole radio codebook by hand three times since the funeral, night after night in the "
     "signal tent, until the code words come as fast as breathing. The operator offered {B} a spare printed copy, "
     "and {B} said it was not the same thing and kept writing. Tonight the main set died in the middle of the "
     "evening check, the book was locked in the ops room, and {B} was the only one in the tent who could pass the "
     "patrol calls on the hand set from memory. Every patrol came in. {B} is on the signal desk for tomorrow's raid, "
     "and I'll sleep better for it."),
    ("W", "", "BARBED WIRE ON THE PRACTICE FIELD",
     "{B} has strung barbed wire at knee height across the stadium practice field and crawls under it every night "
     "with a rifle across {B_his} forearms, from one end to the other and back. The recruits watch from the stands, "
     "and last night I sat with them and counted eleven crossings before I gave up and went to bed. For the first "
     "few nights {B} came in with the back of the shirt torn and bloody, but by the end of the week {B} could do the "
     "whole length without touching a barb and had started teaching the recruits. {B} sleeps face down in the "
     "afternoons now, because of the cuts across {B_his} back. The QM says it's ruining the uniforms. Fuck the "
     "uniforms. If crawling under wire is what gets {B} through the night, the QM can sew."),
    ("W", "", "A QUESTION FOR THE PRISONER",
     "{B} asked the guard today to be let into the cage with the Scar prisoner, to ask the one question {B} has "
     "carried since the funeral: where the Scars cross the river at night. The Scar stared at {B} for a long time "
     "and then answered in a flat voice. {B} wrote it down and walked out without touching the prisoner, though the "
     "writing is so shaky I can barely read it. We check the crossing tomorrow, and if it's true, the prisoner gets "
     "a full bowl."),
    ("W", "", "SANDBAGS ON THE NORTH WALL",
     "{B} restacked every sandbag on the weak corner of the north wall last night, one at a time, until the slump "
     "was gone. The corporal on watch said it was work for a detail, and {B} answered, \"I am a detail,\" and kept "
     "lifting. By dawn the corner stood square, and the corporal had a bag on each shoulder and had stopped arguing. "
     "{B}'s knuckles are rubbed raw from the rough sacking. I found {B} asleep against the finished corner at "
     "breakfast, so I let {B} sleep through roll call and told the sergeant it was my order."),
    ("W", "", "A RED LENS ON THE FLASHLIGHT",
     "{B} swapped the lens of a flashlight for a square of red glass and has walked every night patrol with it since "
     "the funeral, because red light keeps your eyes ready for the dark. The rest of the patrol laughed at first. "
     "Then two of them tried it and saw movement at the end of the road that they would have missed with a white "
     "beam, and by the end of the week half the patrol wanted one. The QM is out of red glass now, so tomorrow I'm "
     "going through the broken tail lights in the car park with a screwdriver."),
    ("W", "", "THE PERIMETER, TWICE A NIGHT",
     "{B} asked the sergeant this morning for the double perimeter walk, round the FOB at midnight and again at "
     "four, alone with a dog, and the sergeant checked the roster, found nothing against it and signed. {B_He} "
     "want{B_s} to be the one standing between the wall and whatever is out there, and told the sergeant exactly "
     "that. Tonight was the first night. I watched {B} go out at midnight with the dog at heel and come back at one, "
     "wet to the knees from the drainage ditch, and drop asleep on the bunk in {B_his} boots for three hours before "
     "going out again. The dog was asleep before {B} was. I'm taking the four o'clock walk tomorrow, whether the "
     "sergeant signs for it or not."),
    ("S", "", "FLETCHING BY CANDLE",
     "{B} has fletched forty arrows by candlelight since we lost our dead, trimming gull feathers with the edge of a "
     "shell after evening prayer. {B} wants fifty ready before the next raid, so that nobody in our boats has to "
     "count arrows. The children have started bringing feathers to {B}'s door, and {B} thanks each child by name. I "
     "asked the Elders for a second candle for {B}, and they gave me two."),
    ("S", "", "TRACKS IN THE TIDE MUD",
     "{B} has walked the tide flats every dawn since the prayers, reading every print in the mud: gull, crab, "
     "fisherman, and this morning the long flat prints of a Wolf scout who came ashore in the night. {B_He} measured "
     "them with a hand and drew them in the wet sand with a stick so our scouts would know them. By midday two of "
     "the scouts could tell a Wolf boot from one of ours at a glance. The prints were less than a day old, so I "
     "asked the Elders to double the shore watch tonight, and I am taking the first turn with {B}."),
    ("S", "", "A LADDER DOWN THE CLIFF",
     "{B} has finished a ladder of cord and driftwood down the cliff to the hidden cove, so the children have a way "
     "down to the boats if the Wolves come over the wall. Every rung was tested with {B}'s full weight before it was "
     "tied in, and two of them snapped, so {B} carved new ones. Tonight {B} climbed the whole ladder in the dark "
     "with eyes shut, to know it could be done without a light, while I held the top and prayed. Tomorrow {B} wants "
     "to take the children down it one at a time, and I've said yes, because I would rather they learn it now than "
     "on the night they need it."),
    ("S", "", "A SLING AND THE GULLS",
     "{B} took up a sling a few days ago and spends every evening knocking gulls off the harbour wall at a hundred "
     "paces. The Elders spoke against it at first, because they do not like a life taken for nothing, and {B} "
     "answered that the Wolves will not sit as still as the gulls. So {B} started bringing every gull down to "
     "{cook}, plucked and gutted, for the children's soup, and the Elders have stopped speaking against it. {B} "
     "misses less every evening and has worn a raw groove into two fingers from the cord. I counted six gulls in the "
     "pot this week, and I won't be the one who tells {B} to stop."),
    ("S", "", "A NEW CALL FOR DANGER",
     "{B} made up a new danger whistle today, three falling notes and a pause, and spent the whole evening teaching "
     "it to the scouts and the children on the shore. \"If I am not there to warn you, this will warn you,\" {B} told "
     "them. The smallest children learned it fastest, and by dark they were whistling it at each other until an "
     "Elder told them to stop before the whole island came running. I learned it too, and I got the pause wrong "
     "twice before {B} was satisfied with me."),
    ("S", "", "THE WATCH ON THE BELL ROCK",
     "{B} asked the Elders for the night watch on the Bell Rock, where the sea is loudest, and has sat out there "
     "from dusk to dawn every night since. They gave {B} a lamp and a blanket, and the children carry food out along "
     "the rocks at dusk because {B} will not come in for it. {B_His} lips are cracked from the salt, and {B} sleeps "
     "through the midday meal with {B_his} face to the wall. No Wolf boat has come ashore in that time, and {B} "
     "gives the credit to the Rock. I give it to {B}, though I won't say so aloud. Tomorrow night I'm taking the "
     "watch myself, whether {B} agrees or not, because {B} has not lain down in a proper bed since we lost our dead."),
]

POOLS["grief.item"] = [
    ("*", "", "USED FOR THE WRONG JOB",
     "{B} used {A_item} to wedge the storeroom door open today while we unloaded sacks, and {cook}, passing by, "
     "stopped and stared. Nobody had ever seen it used for anything so ordinary. {B} did it on purpose, to see "
     "whether anything terrible would happen if it was treated like a thing instead of like {A}. Nothing did. After "
     "the last sack was in, {B} pulled it out, brushed the dust off on a sleeve and put it back in a pocket. The "
     "door still sticks and we still need a real wedge, so I'll cut one tomorrow."),
    ("*", "", "WASHED BY THE STOVE",
     "{B} washed {A_item} this morning for the first time since {A} died, and then sat by the stove all morning "
     "drying it. It still had dirt on it from the day {A} died, and until today {B} could not bring {B_himself} to "
     "wash that off. Once it was clean, {B} turned it a quarter turn every few minutes, the way you turn bread, "
     "until it was dry. I left a mug of tea next to the stove and went to stand {B}'s watch, so that {B} wouldn't "
     "have to stop."),
    ("*", "", "THE WAGON NEARLY LEFT WITHOUT IT",
     "{B} nearly made the whole raid party late this morning by running back for {A_item}. We were already loaded on "
     "the wagon when {B} felt for it and found the pocket empty, and before anyone could stop {B_him}, {B} had "
     "jumped down and was running back between the huts. The driver cursed us for ten minutes and still held the "
     "wagon until {B} came back, out of breath, holding it up over {B_his} head. At the raid site nobody mentioned "
     "the delay to {B}. If the day had gone badly, I'd have blamed {B} for it, and I'm glad I didn't have to."),
    ("*", "", "AN HOUR ON LOAN",
     "{Cook} asked {B} this morning to hold {A_item} for an hour, because {A} used to sit in the kitchen most "
     "evenings and {cook} hadn't been able to cry at the funeral. {B} handed it over. {Cook} sat in the corner by "
     "the flour sacks with it, wiping one eye with a floury wrist, while the porridge burned. After the hour it came "
     "back wrapped in a clean cloth. We ate burned porridge for breakfast and I am not complaining."),
    ("*", "", "HELD ABOVE THE WATER",
     "{B} waded a flooded underpass today with {A_item} held over {B_his} head in both hands. The road to the "
     "scavenging site runs under the old bridge, and the drains there collapsed last month, so the water stands "
     "waist deep. The others took the long way round, which adds two hours, but {B} went straight through, chest "
     "deep in black water at the worst part, because {B} wouldn't put {A_item} in a pack where it might get wet. On "
     "the far side {B} came out soaked to the neck with the thing perfectly dry. The others were still laughing "
     "about it at supper. Let them laugh, I say, because {B} got there first."),
    ("*", "", "{A}'S PRIVATE NAME FOR IT",
     "{B} used {A}'s private name for {A_item} in front of the whole yard today without meaning to. {A} had a silly "
     "name for it that only the two of them knew, and {B} has kept it secret since the funeral. This afternoon {B} "
     "asked a child to pass it across the yard, and the name came out before {B} could stop it. The child said it "
     "back, delighted, and by supper half the kids in {camp} were using it for anything small and shiny. {B} went "
     "red the first few times and then started laughing at it. I won't write the name down, because it still belongs "
     "to the two of them."),
    ("*", "", "A MONTH UNTOUCHED",
     "{B} took {A_item} out of the locker tonight for the first time since {A} died a month ago. For four weeks it "
     "sat wrapped in a shirt behind the spare boots, because {B} said that seeing it would make the days harder to "
     "get through. Tonight {B} unwrapped it, held it against {B_his} cheek for a few minutes and put it back. Then "
     "{B} slept until morning, which has not happened once since the funeral. I checked twice in the night to be "
     "sure."),
    ("*", "", "HEAVIER IN THE DREAM",
     "{B} told me about a dream this morning, the first one since {A} died that {B} has wanted to talk about. In it "
     "{A_item} weighed as much as a grown person, and {B} carried it across a wide flat field with aching arms, and "
     "at the far side it got lighter and lighter until it was a small thing in one hand again. {B} woke up with sore "
     "arms and went straight to the shelf to check it. It was the same as always. At breakfast {B} ate with both "
     "hands around the bowl and said it was the best night's sleep in weeks. {B} even went back for a second bowl, "
     "which hasn't happened since {A} died. I don't know what dreams mean, and I'm not going to ask what this one "
     "meant, in case asking spoils it."),
    ("*", "", "COUNTED IN WITH THE STORES",
     "At the stores count today the storekeeper found {A_item} among {B}'s things and wrote it on the tally board, "
     "because anything that could be traded gets counted. {B} asked for it to be crossed off. The storekeeper asked "
     "what it was, then, if it wasn't stores, and {B} stood there holding it in both hands and couldn't find the "
     "word. After a minute the storekeeper wiped the line off the board with a sleeve and went on to the next bunk. "
     "I would have called it a keepsake. {B} wanted a word that says it is still {A}'s, and there isn't one, so I "
     "left that line of the board empty."),
    ("*", "", "IN THE OTHER SLEEVE",
     "{B} turned the whole camp upside down this morning looking for {A_item}, and in the end it was in {B}'s own "
     "sleeve. It had been tucked in there before breakfast and forgotten, because nobody in that bunkroom has slept "
     "properly since {A} died. For three hours {B} went through the bunks, the kitchen and the woodpile, and the "
     "scouts dropped their own work to help without being asked. When it fell out of the sleeve onto the kitchen "
     "floor, {B} sat down right there and couldn't get up for a while. {Cook} put a mug of tea into {B}'s hands. "
     "Nobody laughed. That was three hours of work the camp lost, and I'd give three more hours tomorrow without "
     "thinking about it."),
    ("*", "", "A DRAWING OF THE THING",
     "A child drew {A_item} for {B} today on the back of a ration slip, in blue crayon. The drawing has a face and "
     "is holding hands with two stick people, and one of them has {A}'s name written under it in big uneven letters. "
     "The child had heard from the others that {B} has barely eaten since {A} died, and wanted to do something about "
     "it. {B} pinned the drawing over the bunk and ate a full bowl at supper, with the child on the bench alongside, "
     "watching every spoonful. I don't know if the drawing did it, but I'm finding that child more ration slips."),
    ("*", "", "{A}'S NAME ON A TAG",
     "{B} tied a small leather tag to {A_item} today, with {A}'s name burned into it with a hot nail, so that nobody "
     "can ever take it by mistake. Things get mixed up on the trucks after every raid, and last week it spent a "
     "whole day in someone else's pack before {B} tracked it down. {B} worked on the letters for an hour by the lamp "
     "and went over each one twice. Anyone who picks it up now will know whose it was. {B} showed me the tag "
     "afterwards and I said the letters were neat, and they were."),
    ("*", "", "STITCHED AROUND IT",
     "{B} cut {B_his} palm open on wire today and wouldn't let go of {A_item} long enough for {Medic} to stitch it. "
     "{Medic} needed the hand flat on the table and asked {B} twice to put it down, and {B} couldn't do it, even "
     "with blood running off the wrist. So {Medic} stitched round it, nine stitches with {B}'s fingers still locked "
     "around the thing. Afterwards {Medic} said it was the hardest sewing of the month and wouldn't take anything "
     "for it. When the cut heals, the line across {B}'s palm will curve around the shape of {A_item}, and I don't "
     "think {B} minds."),
    ("W", "", "LOGGED AS SALVAGE",
     "The gate checker tried to log {A_item} as salvage today, and {B} nearly started a fight over it. Everything "
     "that comes into the FOB from outside gets searched and written down, and {B} had carried {A_item} on patrol "
     "inside {B_his} jacket. The checker found it, wrote it on the salvage list and dropped it in the tray with the "
     "scrap. {B} grabbed the checker by the wrist hard enough to leave marks. The sergeant came over, heard whose it "
     "had been, crossed it off the list and handed it back. I'm thanking the sergeant tomorrow, and I'm having a "
     "word with that checker too."),
    ("W", "", "BESIDE THE CHART",
     "{B} put {A_item} on the corner of the planning table in the officers' room today, to hold down the chart of "
     "the next raid site, which kept curling up. {A} used to do that job with whatever was in a pocket, and {B} had "
     "only been called in to carry the coffee. The officers worked around it for an hour. Then one of them moved a "
     "marker off the edge of the paper and set it down on top of {A_item}, so that it counted as part of the plan. "
     "Nobody made a comment about it. I'll make sure {B} is in that room again for the next planning."),
    ("W", "", "KEEP IT CLEAN, SAID ISAAC",
     "Isaac stopped at {B} during inspection this morning, because {A_item} was hanging from {B}'s belt, which is "
     "against kit rules. Isaac knew {A}, and looked at it for a long moment while the whole line waited. \"Keep it "
     "clean,\" Isaac said, and moved on. {B} spent the evening on the bunk with a rag and a tin of grease, polishing "
     "it until it shone. The sergeant told me afterwards that Isaac had just let {B} break kit rules in front of "
     "sixty people. I take that as a pass, and I'll make sure {B} doesn't push it any further."),
    ("W", "", "A DAY AT THE ARMOURER'S BENCH",
     "{B} spent the whole day off at the armourer's bench cleaning {A_item}. It came back with {A}'s things caked in "
     "dirt and dried blood, and until today {B} could not look at it long enough to clean it. The armourer set out a "
     "rag, a brush and a can of solvent and stayed out of the way. By evening it was clean to the seams, and {B} sat "
     "holding it, unable to say why it had mattered so much to get every last mark off. I know why. I wish {B} had "
     "asked me to help with it, because some of that blood had been there since the day I sent {A} out."),
    ("W", "", "A NOTCH IN THE DASH",
     "{B} cut a notch into the dashboard of the patrol truck today to hold {A_item}. Since {A} died, {B} has propped "
     "it up there on every patrol, because that is where {A} always kept it, and it kept sliding off at the turns. "
     "For a week the driver held it in place with a thumb on the sharp bends without being asked. On the drive back "
     "today {B} took out a penknife and carved a slot into the dash, just wide enough, while the truck bounced over "
     "the potholes. The motor pool will be furious about damage to a FOB vehicle. I'll take the blame and tell them "
     "it was a bullet."),
    ("W", "", "ENGRAVED AT THE ARMOURY",
     "The armourer scratched {A}'s service number into {A_item} today and wouldn't take anything for it. It is a "
     "courtesy the armoury does for whoever keeps a dead soldier's things, and the armourer offered it to {B} at the "
     "counter this morning. {B} said no, then came back an hour later and said yes, but asked for the number only "
     "and not the date, because {B} doesn't want to read the date every time {B_he} pick{B_s} it up. The armourer "
     "cut it small and square on the underside, where only someone holding it would ever see. On the walk back "
     "across the yard {B} kept running a thumb over the marks. I owe the armourer a favour now, and I'm glad to owe "
     "it."),
    ("S", "", "SMOKE BEFORE PRAYERS",
     "Before evening prayers {B} held {A_item} in the cedar smoke, which the Elders do for the things of the dead so "
     "that their work is carried on by the living. {B} asked for it tonight because it has been nine days since {A} "
     "died, and {B} wanted it done before the tenth. The Elder turned it slowly in the smoke and said the words, and "
     "{B} knelt with both hands open on the floor the whole time. Afterwards {B} carried it back wrapped in a cloth "
     "and would not let anyone else hold it, not even me. The smell of cedar is still on {B_his} hands, and all "
     "evening {B} kept lifting them to smell it. Tomorrow {B} goes back out on the nets, and I will be in that boat "
     "beside {B}."),
    ("S", "", "A STRAP OF KELP LEATHER",
     "{B} made a strap of dried kelp today so that {A_item} can be carried at the shoulder in the boats. Since {A} "
     "died, {B} has not gone out without it, and twice this week it slid off the thwart into the bilge water. The "
     "kelp had to dry for three days and then be rubbed with fish oil until it bent without cracking, and {B} did "
     "that work at night after the nets were mended. The weaver looked it over and said it would hold, though it "
     "smells of low tide and always will. {B} put it on straight away and wore it to prayers, and nobody moved away. "
     "I gave {B} my own oil ration for it, and I would give it again."),
    ("S", "", "WHAT THE CHILDREN CALLED IT",
     "The island children gave {A_item} a name today, and {B} is using it. They had asked {B} on the beach whether "
     "it had a name, and when {B} said no, they held a council behind the fish racks that went on through most of "
     "the afternoon and ended with the smallest one in tears. The name they brought back made {B} sit down on the "
     "shingle, because it was close to what {A} used to call {B}. Nobody had told them that. {B} said the name out "
     "loud twice to hear it, and then thanked each child with a hand on the head, the way the Elders bless. I will "
     "not write the name here, because the children asked me not to."),
    ("S", "", "A BUCKET OF FRESH WATER",
     "{B} asked the Elder for a bucket of fresh water today to wash {A_item}. Fresh water is the most precious thing "
     "on the island, kept in the stone butt under the prayer house, and it was given with a long look. {B} washed it "
     "slowly in the yard, rinsing off a whole year of salt from the sea and from {A}'s hands, and then poured what "
     "was left over the roots of the young apple tree by the wall so that not a drop was wasted. I thought the "
     "bucket was a waste until I saw how carefully {B} poured it. The water for all of us comes out of the same "
     "butt, so I will drink less this week to make up for it."),
    ("S", "", "THE GULL TOOK IT",
     "A gull snatched {A_item} off the rock beside {B} this morning, and {B} went into the sea after it. {B} had set "
     "it down to gut the catch, the way {A} always set it down, and the gull must have taken it for food. It dropped "
     "it in the shallows a hundred yards out, and {B} waded in up to the chest, fully dressed, feeling along the "
     "bottom with both feet. It took most of an hour. {B} came back shaking, with lips gone blue, holding it in both "
     "hands. The fishermen wrapped {B} in a blanket by the fire and rubbed {B_his} feet until the colour came back. "
     "I have told {B} to keep it on a cord around the neck when we go out tomorrow, and {B} agreed without arguing, "
     "which shows how frightened {B} was."),
    ("S", "", "LEFT HAND, RIGHT HAND",
     "{B} can now carry {A_item} in the left hand all day and still draw a bow with the right. The faithful carry "
     "what they treasure in the left hand, so that the right stays free for the work and the bow, and {B} has "
     "practised it every day for three weeks, since {A} was taken from us. At first it kept slipping across to the "
     "right hand out of habit, and twice {B} dropped it in the mud of the practice yard. Today {B} shot the full "
     "round of twelve arrows with it held in the left and put nine of them into the straw at forty paces. The Elder "
     "who runs the practice nodded and wrote it down. I think {B} is ready to come out with us again, and I am "
     "taking {B} on the next raid."),
]

POOLS["grief.kid"] = [
    ("*", "Bkid sib", "THE FOURTH CUP",
     "{B} set out four cups for a pretend tea party on the step today, and the fourth was for {A}. The other "
     "children sat down at the first three and didn't ask. {B} poured water into all four cups, handed the last one "
     "to the empty air and nodded seriously, as if somebody had said thank you. When they had gone, I emptied the "
     "fourth cup slowly onto the ground instead of throwing it out, and I don't know why I did that."),
    ("*", "Bkid", "A PAPER BOAT",
     "{B} folded a boat from a page of the ration book today and sent it down the flooded street with a message on "
     "it. The message was in pencil, too small to read, and {B} wouldn't say who it was for, but everyone knew. {B} "
     "followed it along three doorways until it caught on a drainpipe, and came home calmer than in days. The ration "
     "book is short a page now and the storekeeper will notice, so I'll say I tore it out."),
    ("*", "Bkid par", "THE BEAR HAD TO BE TOLD",
     "{B} told the rag bear everything today, in a whisper, in order, in the corner behind the stove: what had "
     "happened, who had cried, and who had given {B} a sweet. The bear listened with its one button eye. Then {B} "
     "washed the bear in the trough, hung it on the line by its ears and sat watching it all afternoon to make sure "
     "it dried properly. It did. None of the grown-ups have been told any of it yet, and I'm going to wait until {B} "
     "is ready."),
    ("*", "Bkid par", "DO THE VOICES",
     "{B} made {cook} read the old picture book tonight and corrected every voice. {A} read that book to {B} every "
     "night with a different voice for each animal, and for three nights since the funeral {B} would not let anyone "
     "else touch it. Tonight {B} held it out to {cook} at the kitchen door and said, \"Do the voices.\" {Cook} tried a "
     "deep growl for the bear, a squeak for the mouse and a hoot for the owl, and {B} stopped the reading at every "
     "one to show how {A} did it. It went on for an hour, and {B} sounded bossy and alive for the first time since "
     "{A} died. The owl is still wrong, and {B} has said so four times. I took {cook} a cup of tea before bed, "
     "because that was hard work."),
    ("*", "Bkid", "A HAND AT THE CROSSING",
     "{B} reached out sideways for a hand that wasn't there at the flooded crossing this morning. Halfway across the "
     "planks {B} stopped and held a hand out without looking, the way you do when someone has always walked beside "
     "you. One of the scouts saw it, crouched down and took the hand, and said the plank was wobbly and they should "
     "cross together. They did. I was right behind, and I'm glad it was the scout, because anything I said would "
     "have been wrong."),
    ("*", "Bkid", "AGAIN",
     "{B} made the grown-ups tell stories about {A} at the evening fire tonight, and then made them tell them all "
     "again. \"Don't stop,\" {B} said. \"Tell about {A}. Anything.\" So they did: the burnt stew, the lost goat, the "
     "time {A} fell asleep on watch and blamed the dog. After an hour they ran out, and {B} stood up in front of "
     "them with arms folded like a very small judge and said, \"Again.\" They started over from the beginning. We'll "
     "be doing this for a long time, and I've got a new story ready for tomorrow, the one about {A} and me on the "
     "first day."),
    ("W", "Bkid par", "BOTH PARTS OF THE CHALLENGE",
     "{B} walked the stadium wall this evening saying both parts of the night challenge, the question in a high "
     "voice and the answer in a low one, the way {A} used to say it on watch. The sentry had taught {B} the "
     "challenge for fun months ago, when {A} was still up on that wall every night. Tonight the sentry on the next "
     "stretch heard every word, and each time {B} gave the question, answered it properly, straight-faced, in order. "
     "{B} walked the full length of the wall twice and then went down to bed without being told. I'd have laughed "
     "and ruined it, so I stayed on the stairs."),
    ("W", "Bkid", "ASLEEP IN THE KENNEL STRAW",
     "We found {B} asleep in the kennel straw at dawn, curled up between two of the old dogs with one hand buried in "
     "the fur. {B} had slipped out of the bunkroom some time after midnight, and nobody noticed until the morning "
     "count came up one short and half the FOB turned out to search. The kennel master found {B}, stood in the "
     "doorway for a while, and then had {B}'s breakfast brought down to the kennels instead of waking {B} up. The "
     "dogs didn't move until {B} did. Damn it, I should have been checking the bunks at night since the funeral, and "
     "I'm starting tonight."),
    ("S", "Bkid", "NAMING THE CRABS",
     "{B} named every crab in the rock pool today, nine of them, and called the last one {A}. The naming took the "
     "whole low tide, and the fishermen coming up the beach heard the names being called into the pool and kept "
     "their faces straight. When the last crab went under a stone and did not come out, {B} waited by the stone "
     "until the tide came back in and an Elder had to carry {B} up the beach, kicking. Somebody has to tell {B} that "
     "crabs come back with the tide. I will do it tomorrow, and I will take {B} down to the pool to see."),
    ("S", "Bkid", "WHERE THE GULLS GO AT NIGHT",
     "{B} asked an old Elder tonight where the gulls go at night, and the answer helped. They were lying on the "
     "shingle together watching the gulls fly out, because {B} would not go inside while there was still light. The "
     "Elder said they go to the far side of the sea. When {B} asked if they come back, the Elder said every morning, "
     "without fail. After that {B} went in to bed without being carried. I will be on the shingle with {B} tomorrow "
     "at the same hour."),
]
