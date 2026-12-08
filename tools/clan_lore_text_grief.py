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
     "On the first night {B} filled two bowls at the pot out of habit and was halfway across the room with one in "
     "each hand before it went quiet. The cook took the second bowl away. {B} ate standing up. We're keeping {A}'s "
     "corner empty all week."),
    ("*", "par", "THE COAT STILL SMELLED OF SMOKE",
     "{B} woke on the second morning in {A}'s bunk with no memory of crossing the room, wrapped in {A_his} coat. It "
     "smells of woodsmoke and of the tobacco {A} swore {A_he} had given up. {B} lay there until the others had gone "
     "out, then folded the coat, unfolded it, and wore it to the water run. Fine with me. It's cold enough, and the "
     "coat was going to waste. The coat is a size too big in the shoulder and a size too short in the arm. {B} says "
     "it fits fine. Everyone has decided that's true."),
    ("*", "par", "THE LIST IN THE POCKET",
     "Somebody had to go through {A}'s pockets, and on the third day {B} did it. A coil of string, a sweet wrapper "
     "smoothed flat, a nub of pencil, and a list in {A_his} cramped hand: {B}'s boot size with a question mark, and "
     "under it \"ask about the heel\". {B} read it standing in the doorway, unable to go in or out. I found {B} there "
     "and walked the long way round so as not to see {B_his} face. The heel on those boots really is bad. I'll look "
     "at it tomorrow. The rest of the pockets we sorted into the usual three heaps: keep, trade, bury. String went "
     "into the keep pile, wrapper in the bury pile. The pencil nub went with {B}, which is as it should be."),
    ("*", "par", "THE WOODPILE",
     "{B} split wood through the whole of the second night after {A} died, by lantern, in a rhythm that didn't break "
     "when anyone spoke. By dawn the stack was leaning against the shed roof, and the cook, who counts such things, "
     "said it was three weeks of burning. {B} looked at the stack, then at {B_his} own hands, and asked what else "
     "needed splitting. Nothing did. I made something up: the north fence rail. It'll keep {B} busy until noon."),
    ("*", "par", "IS, NOT WAS",
     "A scout said at the fire tonight that {A} was good with the traps, and {B} said very quietly, \"Is.\" Everybody "
     "heard. Nobody said the other word the rest of the evening, and I'd have bitten my tongue off before I did. "
     "We're giving {B} a few more days. Not forever though, because it gets worse the longer it's let stand."),
    ("*", "par", "THE FOOTSTEP ON THE STAIRS",
     "At the hour {A} used to come off shift, {B} heard the tread on the stairs, heavy left foot, light right, and "
     "had the door open before remembering. It was a kid with one wet boot and an armful of kindling, who said sorry "
     "although there was nothing to be sorry for. {B} stood aside to let the kid through. That's the second time "
     "this week. I'm going to ask the quartermaster to put a mat on the landing, so at least the stairs sound "
     "different."),
    # --- B lost a child
    ("*", "chi", "AT DUSK BY THE GATE",
     "Every dusk since the raid {B} has stood at the gate with arms folded, watching the road, the way {B_he} always "
     "did when {A} was late. By the third night the guard had stopped telling {B_him} to go in and was standing "
     "there too. Tea for both."),
    ("*", "chi", "BOOTS STILL TIED",
     "{A}'s boots are still under the bunk with the laces knotted, because {A} never undid them, only kicked them "
     "off. {B} makes the bed every morning, corners tight, though nobody sleeps in it, and every morning nudges the "
     "boots straight with a foot. The quartermaster asked once whether the bunk could be given to someone else. {B} "
     "didn't answer, and the quartermaster hasn't asked again. We're short of beds, I know. We'll cope."),
    ("*", "chi", "THE COOK'S SPOON",
     "{B} hadn't eaten since the news. This evening the cook sat down beside {B_him} with broth and held out the "
     "spoon, the way {B} must once have held one out to {A}. {B} opened {B_his} mouth. It took a long time, and the "
     "bowl was empty at the end."),
    ("*", "chi", "DO UP YOUR COAT",
     "The last thing {B} said to {A} was to do up {A_his} coat. {B} has been telling that to the fire at night and "
     "the water barrel in the morning, same words each time, as if enough tries would change how it came out. It "
     "doesn't. {B} was still muttering it when the day shift went out. Somebody ought to stay near {B} this week. I "
     "keep thinking about how small it was. Not a goodbye, not a last word worth putting on a wall, just do up your "
     "coat, it's cold. That's what most of us would say too, if it came to it, and I find that frightening and a bit "
     "comforting at once."),
    ("*", "chi", "THREE DAYS OF MENDING",
     "In the first three days without {A}, {B} mended everything we own: socks, pack straps, the tarp over the well, "
     "a bucket handle that had been broken since spring. By tonight nothing in camp is torn. {B} sat with a needle "
     "and nothing to use it on, then unpicked a seam in {B_his} own sleeve so as to have something to sew. I'd bring "
     "{B} my trousers but I'm wearing them."),
    ("*", "chi", "THE NAME ON THE BOARD",
     "{A}'s name was still on the chore board against the water run, in chalk, three days old. {B} stood in front of "
     "it a long while, then rubbed it out with a sleeve, carefully, before anyone else could be the one to do it."),
    # --- B lost a partner
    ("*", "love", "ONE EDGE OF THE COT",
     "{B} has kept to the far edge of the cot for two nights, leaving {A}'s half flat and cold. This morning {B} "
     "woke in the middle with an arm across the empty side, and lay rigid with shame at having slept at all."),
    ("*", "love", "A SHIRT ON THE LINE",
     "{B} won't let anyone take {A}'s shirt off the line. It's hung there since the morning of the raid, stiff with "
     "two nights of dew, and when the cook reached for it {B} said \"Leave it\" in a voice nobody argued with. By the "
     "third day the sun had faded one shoulder. {B} looks at it more than {B_he} look{B_s} at the gate. Somebody has "
     "to say something to {B} about the gate. It won't be me."),
    ("*", "love", "THE NORTH BUNK, BY THE STOVE",
     "{B} asked the quartermaster for a bunk and said \"We'll take the north one, by the stove.\" We. {A} is gone. The "
     "quartermaster looked so sorry that {B} walked out and slept on a coil of rope in the doorway."),
    ("*", "love", "ELEVEN LAST THINGS",
     "{B} went from bunk to bunk asking what {A} said last. Eleven answers, and not one of them was goodbye. A "
     "request for salt. A complaint about a boot. \"Save me a seat.\" {B} wrote them on the inside of {B_his} forearm "
     "in charcoal and slept with the arm outside the blanket so as not to smudge them. I gave mine, the twelfth, and "
     "{B} wrote it down as well. It was about the weather."),
    ("*", "love", "THE JOKE THAT STILL WORKED",
     "On the second night a kid told the joke {A} used to tell, badly, with the ending wrong, and {B} laughed before "
     "{B_he} could stop. The laugh ran on a moment too long and turned into something else. The kid stood frozen in "
     "the firelight until {B} waved a hand: go on, tell it again, tell it right. So the kid did, and got it right "
     "this time, and I don't think {B} heard the end."),
    ("*", "love", "A HAIR IN THE SEAM",
     "{B} found one of {A}'s hairs on a collar and held it up to the window, a thread of dark glass. {B} wound it "
     "round one finger, then another, then couldn't think where to keep it. In the end it went into the stitching of "
     "{B_his} boot, where nobody would look, and {B} feels it under {B_his} heel with every step. I only know "
     "because {B} told me. I won't tell anybody else."),
    # --- B lost a sibling
    ("*", "sib", "{A} IS STILL ON THE ROTA",
     "The rota still has {A} down for tonight's watch and nobody had the heart to cross it out. So {B} took the "
     "shift. And the one after. {B} sat at the post ten hours straight with the lantern low and the road in front. "
     "\"Somebody should hold {A}'s hours,\" {B} told the relief, who nodded and went back to bed. It's kind, but {B} "
     "can't do doubles forever, and I'll say so if it goes past the week. The night was clear and nothing came down "
     "the road, so nothing was lost by it, but I counted: that is twenty-two hours awake in the last two days. I "
     "have told the sergeant {B} can keep the first night and no more. If I have to cross {A}'s name off myself to "
     "make {B} sleep, I will. It's only ink."),
    ("*", "sib", "AN APOLOGY WITH NOWHERE TO GO",
     "{B} had been rehearsing an apology to {A} for four days when {A} died, and can't make it stop. {B} has said it "
     "to the rain barrel, to the wall of the water store, to the cook's back, and each time it comes out in the same "
     "shape. There's no one left to hand it to. By now {B} knows the words by heart and hates every one. If I were "
     "{B} I'd say it to the grave. I told {B} so. {B} told me to shut up. Maybe the rain barrel is the better "
     "listener. It certainly doesn't say anything back, which {B} may need. I'd just like {B} not to say it to the "
     "horses tomorrow."),
    ("*", "sib", "SOCKS BY THE BUNK",
     "{B} nagged {A} for years about socks on the floor. They are still there by {A}'s bunk, one inside out. This "
     "afternoon {B} sat down with one in both hands and stayed until the lamp ran dry. The socks stay."),
    ("*", "sib", "THREE KNOCKS",
     "When they were small, {A} and {B} had a knock for \"are you awake\": two short and one long on the wall between "
     "their beds. {B} knocked it tonight, softly, knowing {A} couldn't answer, and then lay there listening to the "
     "rest of the hut snore. Nothing came back. {B} knocked once more and put {B_his} forehead against the planks. "
     "I'm in the next bunk. I heard every knock and I'm not going to pretend I didn't."),
    ("*", "sib", "CHALK TICKS ON THE MORNING ROUND",
     "{B} walked {A}'s morning round on the second day: gate, well, broken stair. All along it were {A_his} private "
     "marks, a chalk tick on a post, a pebble on a sill, the word \"dry\" scratched on the cistern. {B} never knew {A} "
     "left them. {B} followed them like a trail of crumbs and has added none of {B_his} own. We should have noticed. "
     "All those years and we never did."),
    ("*", "sib", "ONE CLEAN SWING",
     "{B} hit the scout who brought the news about {A}. One swing, before {B_he} understood it. The scout didn't hit "
     "back, only stood there with a split lip and said, \"Again, if you need it.\" {B} needed it once more. Then {B} "
     "sat down in the dirt of the yard with both hands open on {B_his} knees. I'll put no one on charge. If anybody "
     "asks, the scout fell on a bucket."),
    # --- B lost an old friend
    ("*", "fri", "THE STORY NOBODY COULD FINISH",
     "Somebody at the fire asked how {A}'s long river-crossing story ended, and {B} realised {B_he} {B_was} the only "
     "one left who knew. {B} told it badly, lost the best part and found it again halfway. I'm sorry I never heard "
     "{A} tell it."),
    ("*", "fri", "THE EMPTY SIDE OF THE BOARD",
     "{A} and {B} played the same scratched board game every night for years. Tonight {B} set up both sides and "
     "played {A}'s as well, badly, to the end, and lost to {B_himself}. Nobody offered to sit opposite. Somebody "
     "should have, and I mean me."),
    ("*", "fri", "THE NEXT OF KIN",
     "Someone at the fire asked who would take {A}'s things, and the quiet that followed made it plain: {B} is all "
     "the family {A} had. {B} said \"I will,\" and was surprised how much weight a voice can carry. Afterwards {B} "
     "couldn't remember who had asked. I did. It was me. I'm sorry, {B}, it needed saying and I did it badly."),
    ("*", "fri", "THE ROOF WHERE THEY SAT",
     "On the third evening {B} climbed up to the slope of roof where {A} and {B_he} used to sit with a chimney at "
     "their backs. {B} stayed until the light went and talked about nothing, which is all those two ever talked "
     "about. Down in the yard somebody lit the lamps. {B} wasn't ready to be seen and stayed up there longer. I know "
     "where the ladder is. I've left it where it is. The chimney still has two bricks that are loose, and I mean to "
     "tell {B} before the frost, because that roof is the one place {B} goes to be alone."),
    ("*", "fri", "A BOOTLACE",
     "{B} didn't cry for {A} for three days, and the camp was starting to talk about it in low voices. Then a "
     "bootlace snapped in {B}'s hands, an ordinary lace, and {B} sat down on the step and wept over it for most of "
     "an hour while the early shift stepped round. Nobody said a word. Somebody left a spare lace on the step beside "
     "{B_him}. It was me. I hope nobody saw."),
    ("*", "fri", "THE BET {B} CALLED OFF",
     "{A} and {B} had a bet going for eleven years over who would see a light on in the Space Needle first. Tonight "
     "{B} put the stake, a chipped marble, on {A}'s empty bunk and said \"You win.\" Then \"No, nobody wins,\" and took "
     "it back. {B} is still holding it."),
]

# ---------------------------------------------------------------------------
# grief.item: B and A's item
# ---------------------------------------------------------------------------
POOLS["grief.item"] = [
    ("*", "", "THE LEFT POCKET",
     "{B} keeps {A_item} in the left pocket, where it knocks against {B_his} hip, and checks for it by touch a dozen "
     "times a day without noticing. On the wall at night, on the road, in the food queue, the hand slips down, finds "
     "it, comes back. {B} only noticed when a scout grinned and said, \"Still there?\" Then {B} had to leave the room. "
     "The scout feels terrible. I've told the scout to bring {B} tea."),
    ("*", "", "A SMALL HAND ASKED TO HOLD IT",
     "A small boy from the next bunk asked to hold {A_item}, only a minute, because {A} once allowed it. {B} nearly "
     "said no. Instead {B} knelt down, put it in the boy's two hands and showed the boy where to grip so it wouldn't "
     "slip, the way {A} always did. I watched from the door. I didn't go in."),
    ("*", "", "WHAT THE TRADER WANTED",
     "A trader at the south gate had antibiotics, enough for the boy with the abscess, and wanted something old and "
     "handmade in return. {B} stood at the table a long while, then laid {A_item} down on it, and didn't stay to "
     "watch it go into the trader's bag. The boy lived. {B} is going to have to learn to be glad of that, and so am "
     "I. I'm not there yet."),
    ("*", "", "A CRACK IN IT NOW",
     "On the second raid {B} went down a stairwell badly and landed on {A_item}. On the landing {B} sat turning it "
     "over in the torchlight, looking for the damage, while the squad stood round with the guilty look of people "
     "who've seen something private. It was only a crack. {B} spent the night mending it with pine resin and a "
     "prayer, and it held. It'll never be as it was, but then nothing is. I asked if we should hold the next raid a "
     "day. {B} said no, and I didn't push."),
    ("*", "", "UNDER THE FLOORBOARD",
     "{B} prised up a board beside the bunk and made a hollow for {A_item}, lined with a scrap of blanket. Not "
     "because anyone threatened to take it. {B} just can't bear the thought of it lying about in the open, being "
     "looked at, being one thing among other things. Every night {B} checks the board and every night it's as {B} "
     "left it. I know about the board. Everybody does. Nobody has touched it."),
    ("*", "", "PASSED TO THE NEWCOMER",
     "A newcomer came in with nothing, not even a spare shirt, and sat shaking by the stove. {B} watched for an "
     "hour, then walked over, set {A_item} in the newcomer's lap and said, \"It was {A_hers}. Use it.\" Back at the "
     "bunk {B}'s hands didn't know what to do, so {B} folded them. I'm proud of {B}. I'd never say so to {B_his} "
     "face."),
    ("*", "", "WORN SMOOTH",
     "{B} isn't gentle with things. A month of rubbing {A_item} in cold hands and the marks {A} knew on it are gone. "
     "{B} noticed last night and went quiet, and went on rubbing it. I wouldn't ask {B_him} to stop."),
    ("*", "", "BACK FOR IT IN THE DARK",
     "{B} dropped {A_item} in a black room full of spores on the last raid and heard it go. The squad was already at "
     "the exit. \"Leave it,\" said the lead. {B} tied a wet cloth over {B_his} face, went back in alone, and felt "
     "along the floor for what seemed an hour and was three minutes. Came out coughing, with it. That was stupid and "
     "I'd have done the same. The lead gave {B} a week of latrine duty and {B} took it happily."),
    ("*", "", "A PLACE AT THE TABLE",
     "At every meal {B} puts {A_item} on the table beside the bowl, in the spot {A} would have taken. People have "
     "got used to it the way you get used to a stove. A new arrival reached across once and moved it to make room, "
     "and the whole table stopped chewing. \"Put it back,\" {B} said, quite mildly, and it got put back. I told the "
     "new arrival to find another seat."),
    ("*", "", "SCRATCHED UNDERNEATH",
     "Cleaning {A_item} one evening, {B} turned it over and found, scratched where nobody would look, a date and two "
     "sets of initials. One set was {A}'s. The other was {B}'s, from a day {B} had entirely forgotten. {B} sat "
     "looking at it till the light failed, trying to remember that day, and couldn't. I'd tell {B} what day it was "
     "if I knew. I wasn't there either."),
    ("*", "", "OVER THE RAIL",
     "{B} walked out to the middle of the footbridge with {A_item} in a fist and held it over the rail, over the "
     "black flooded street, for a slow count of a hundred. Then {B} walked back with it. The lookout on the bridge "
     "saw all of it, said nothing, and poured {B} a cup of something hot. I'm glad it was the lookout and not me. "
     "I'd have grabbed {B}'s arm. Nobody has asked what the hundred was for. The lookout and I agree on that much."),
    ("*", "", "THE SEVENTH-DAY RAG",
     "Every seventh day {B} takes out {A_item}, a rag and a little oil, and goes over it carefully while the camp "
     "pretends not to notice. It never gets any cleaner. That's not the point. It's an hour with {A}, doing "
     "something with {B_his} hands, and nobody asks how {B_he} {B_is}. We've all agreed not to. It's one of the "
     "better rules we have."),
    ("*", "", "WHO IT BELONGS TO NOW",
     "Two of the scouts fell to quarrelling this morning over who should have {A_item}, because {A} owed one of them "
     "a favour. Loud, ugly, and in front of everyone. {B} said nothing until they ran out of breath, and then told "
     "them very quietly that a favour owed is not on the list of things in this camp that pass to anyone. They both "
     "apologised, not to {B}, but to the thing itself. That was worse, and I think they knew it. {B} keeps it for "
     "now. The quartermaster wants it logged somewhere. The two scouts want a ruling. I say there's nothing to rule "
     "on, and that nobody gets it until {B} decides, and {B} hasn't decided yet."),
    ("*", "", "A LONG WAY TO CARRY IT",
     "{A} carried {A_item} all the way from {A_from}, through more than one near thing, and {B} knows every place it "
     "has been mended. This morning {B} carried it across the yard and said to me, flat, that it got through all of "
     "that and {A} didn't. I had nothing to say back. It's a hard thing to hold when you think about it, and {B} has "
     "been thinking about it. We keep a lot of things in this camp that outlast their owners, boots mostly, and "
     "nobody gets sentimental about boots. This one is different and everyone can see it. Nobody has offered to help "
     "carry it."),
    ("*", "", "THE SMELL WENT FIRST",
     "For a week {A_item} still smelled of {A}. Now it smells of {B}'s pocket and oil and camp. {B} breathed in "
     "hard, hunting for the last of it. Gone. {B} knows. It had to go sometime."),
    ("*", "", "DUG UP AGAIN",
     "At first light {B} dug a hole behind the latrines, laid {A_item} in it and filled it in. Then {B} sat on the "
     "earth a while. Then {B} dug it up with bare hands, scraped the dirt off with a thumbnail and carried it back "
     "to the bunk. Nobody saw, which was the only mercy in it. I only know because I was up early on the latrine "
     "rota, and I'm keeping it to myself."),
    ("*", "", "FOR LUCK",
     "{B} has started taking {A_item} on every raid, tied at the belt, for luck. The squad found it funny for about "
     "a week. Then {B} walked through a doorway ahead of a Stalker that had been in the rafters the whole time, and "
     "it dropped a hand's breadth behind {B_his} heels, and nobody laughed again. They've given {B} the point. Luck, "
     "I guess. Or {A}."),
    ("*", "", "THE PROMISE TO THE YOUNGEST",
     "{A} had told the youngest in camp that {A_item} would go to the girl someday. {B} forgot all about it until "
     "the girl came and stood at the foot of the bunk, not asking, just standing. {B} handed it over on the spot and "
     "showed the girl what {A} used to do with it, and the girl did it right first time, which made it worse. A "
     "promise kept is still a promise kept. It stung, though. I could see. I'm putting it in the log so that promise "
     "doesn't get lost a second time."),
    ("*", "", "SOMETHING FOR THE HANDS",
     "In the evening meetings {B} turns {A_item} over and over in {B_his} fingers until the person beside asked, "
     "mildly, if {B_he} could stop. {B} stopped for one sentence. Then started again. The person beside shifted a "
     "stool a little closer and let it be. It's quieter than the people who tap their cups, anyway."),
    ("*", "", "THE THIEF WHO GAVE IT BACK",
     "{A_item} went missing from {B}'s bunk last night. By morning {B} had found the thief, a hungry-eyed boy of "
     "ten, asleep behind the water store with it clutched to a thin chest. {B} didn't wake the thief. {B} sat down "
     "in the dust and waited, and when the boy woke and held it out with both hands, {B} took it and pushed half a "
     "biscuit across instead. I'd have shouted. {B} knew better. We'll find the boy a bunk."),
    ("*", "", "TALKING TO A POUCH",
     "Some nights {B} leaves {A_item} in its pouch, and some nights {B} takes it out and talks to it. It's a very "
     "ordinary object. It doesn't help, and {B} isn't looking for help. {B} is just afraid that if the talking stops "
     "it'll only be a thing in a pouch. I hear it through the wall and turn over."),
    ("*", "", "LEFT ON THE STONE",
     "{B} left {A_item} on the marker stone at the edge of camp before turning in, to give {A} some company. About "
     "midnight it started to rain. {B} was out of bed barefoot, running through the mud for it, and came back with "
     "it under {B_his} shirt, soaked and laughing in a way that frightened the sentry. The sentry reported it to me. "
     "I told the sentry to leave it be. That's the third night running {B} has done something like this. I'm keeping "
     "a quiet eye."),
    ("*", "sib", "THE ONE THING NEVER SHARED",
     "{A} never once let {B} touch {A_item}, not in all their years, not even as a joke. Now it's in {B}'s palm, "
     "weighing nothing, and {B} told me {B_he} {B_was} too frightened to close the hand. The first time {B} did, it "
     "was dark and there was no one to say \"Hands off.\" So I said it, quietly, from the next bunk. {B} laughed. Then "
     "cried. That's allowed."),
    ("*", "fri", "THE WORST WAY TO WIN",
     "{B} spent four years pretending to want {A_item}. They had a ritual: {B} asked, {A} laughed, {B} asked again. "
     "Now {B} has it and has no idea what to say to it. It's the worst possible way to win an argument. {B} is "
     "keeping it anyway, and if it were me I'd be a bit angry too."),
    ("*", "love", "A CREASE THE SHAPE OF IT",
     "{B} slept with {A_item} under {B_his} cheek last night, not for comfort, {B} told the bunk across the aisle, "
     "but because it was easier than lying awake wondering where to put it. The bunk across the aisle said nothing. "
     "This morning there was a crease in {B_his} face the exact shape of it, and {B} wore it all day like a letter. "
     "Not for comfort, obviously. Everybody knows that."),
]

# ---------------------------------------------------------------------------
# grief.map: TODAY the clan raided the map where A died; B goes to the spot
# ---------------------------------------------------------------------------
POOLS["grief.map"] = [
    ("*", "sib", "FOUR MINUTES, THEN BACK",
     "The lead gave {B} four minutes. {B} spent one walking to {site0}, one standing where {A} went down, and two "
     "doing nothing, because the floor still has its dark shape under the dust. Then {B} said \"Right\" and went back "
     "to carrying crates."),
    ("*", "par", "LUNCH AT THE SPOT",
     "{B} ate lunch in {site0} today, sitting in the dust with {B_his} back to the wall, a heel of bread and a strip "
     "of dried meat. The squad ate on the stairs, out of earshot. \"Eat,\" {A} used to say to anyone who looked thin, "
     "and {B} chewed every mouthful as if it were an order. Then picked up the crumbs. I heard all this second hand "
     "from the lead, who was clearly moved and pretended to be annoyed about the delay. The lead had us on the "
     "stairs for forty minutes in the end, the longest lunch the squad has had in a month. Nobody grumbled. We just "
     "sat there chewing and not looking at {B}."),
    ("*", "", "SOMEONE HAD BEEN BEFORE US",
     "There were three small stones stacked on the sill of {site0}, and under them a twist of dry grass tied with "
     "thread. The dust around them was untouched. Nobody in the squad had come this way, and the clan hasn't been on "
     "{map0} in months. So somebody else was here, and knew {A}. {B} stood there a long time wondering who they were "
     "and whether they're alive. If they are, I'd like to meet them. The thread was a bright yellow, nothing we use. "
     "I've asked the scouts to keep an eye out for the same yellow on later raids, in case it turns up somewhere "
     "else."),
    ("*", "love", "THE LAST VIEW",
     "{B} stood where {A} fell in {site0} and turned slowly, looking at everything {A} could have seen. A bent "
     "signpost. A strip of grey sky between two roofs. A gutter with a bird in it. Nothing. An ordinary view of "
     "nothing. {B} says that's the part that can't be forgiven, that it wasn't even a good view. I thought about "
     "this a lot on watch. I think {B} is wrong, but I haven't worked out why. I went and looked at that view "
     "myself, a few days after, and it is nothing. There's a signpost, there's a roof, there's a gutter. That's the "
     "whole of it. I can see why {B} is angry."),
    ("*", "fri", "THE PUNCHLINE",
     "{A} started a joke the night before {A_he} died and never finished it. In {site0}, with a Runner's blood still "
     "drying on {B}'s sleeve, {B} said the punchline out loud to the empty room. It wasn't funny. It never was "
     "funny. {B} laughed anyway, once, hard, and the squad on the stairs pretended to hear nothing. Fuck, I wish "
     "someone had finished it for {A} before. That's all I have to say about it. I was on the stairs. I heard the "
     "punchline and I didn't get it either. The joke was about a mule and a priest, as far as anyone can tell, and I "
     "intend to ask around until I find someone who knows how it goes."),
    ("*", "men", "BY {A}'S BOOK",
     "{B} cleared {site0} the way {A} taught: back to the wall, check the ceiling, count to five at every corner, "
     "never trust the quiet. It took three times as long as it needed to. At the last corner {B} said \"Five\" aloud, "
     "in {A}'s flat voice, and the squad, who'd been getting impatient, shut up and waited out the count. I wish I'd "
     "seen it. It sounds like exactly what {A} would have done, and then complained about the delay."),
    ("*", "win", "A GOOD HAUL AND A COLD ROOM",
     "The raid went the way raids should. Nobody downed, every crate on the carts. After, {B} slipped back to "
     "{site0}, because for the whole fight there was no one to tell that this was the place. {B} stood there and "
     "told {A} it had gone well. It sounded like something you say to a child, so {B} said it again. I saw it from "
     "the cart and left it be. We got everything. What a thing to feel guilty about. We split the haul that night: "
     "two crates of tinned food, one of bandage, a case of tools. By any measure it was a good day, and nobody at "
     "supper looked it."),
    ("*", "loss", "THE LAST ONE OUT",
     "The raid was lost and everybody knew it. The order to fall back came twice. {B} held {site0} instead, because "
     "it's where {A} died and {enemy} weren't going to walk across that floor while {B} could still stand. {B} was "
     "last out the exit with a torn sleeve. The lead hasn't spoken to {B} for a day. That's fair, and it's worse "
     "than shouting. My own view is that the lead is right and I still wouldn't have been able to pull {B} out. "
     "Nobody was hurt, thank God, only a torn sleeve and some hurt pride. Next time the squad goes in, I think the "
     "lead should put {B} on the rear and spell out the fall-back order so there's no room for a mistake."),
    ("*", "", "A CLICKER FACING THE WALL",
     "A Clicker was standing in {site0} with its face to the wall, swaying, almost exactly on the spot where {A} "
     "fell. {B} took it in one clean thrust and stood over it breathing. It had been somebody once. They all had. "
     "Then {B} found {B_he} {B_was} apologising to it, and couldn't say whether the apology was owed to the Clicker "
     "or to {A}. I've seen the squad do worse to worse. Still, I'd keep it quiet. It happens on every raid, one of "
     "us ends up standing over something that was somebody's neighbour. Usually we get on with it. {B} didn't, this "
     "time, and I'm not going to pretend that isn't the right way to feel."),
    ("*", "par", "SEEDS IN A CRACK",
     "{B} took three seeds from the camp kitchen and pushed them one by one into the crack in the floor of {site0}, "
     "where a little light comes down. Nobody will water them. They'll probably not come up. I checked the stores "
     "and we won't miss them."),
    ("*", "sib", "A NAME ON THE BEAM",
     "{B} had brought a nail for the job. On a beam in {site0}, at head height, {B} scratched the letters of {A}'s "
     "name, slowly, because the nail kept skidding, and then the date. The squad drifted in one by one to watch. "
     "When the last letter was done the youngest scout took the nail and, without a word, scratched a small star "
     "underneath. If we're back there again, I'd like to see that star."),
    ("*", "chi", "THE DOORWAY",
     "{B}'s feet stopped at the door of {site0} and wouldn't go on. A lanky raider who'd never said a word to {B} "
     "came back, took {B_his} hand without asking and said, \"Which way?\" They went in together. I'm giving that "
     "raider a double ration."),
    ("*", "love", "LYING DOWN IN THE DUST",
     "{B} lay down on the floor of {site0} and put a cheek to the boards. Cold. Only a floor. {B} counted thirty-one "
     "dry beams overhead until the lead's whistle went. Getting up was the hardest thing {B} did on the raid."),
    ("*", "fri", "A TIN OF PEACHES",
     "{B} had been carrying one tin of peaches through three raids, saving it for a good day. There's no good day "
     "coming. In {site0} {B} opened the tin with a knife, ate half with {B_his} fingers, and set the rest down with "
     "the lid propped beside it. \"Your half,\" {B} said. A rat had it by the time the squad came back, and {B} said "
     "{B_he} didn't mind. Waste of good peaches, I say, but I'd say the same of most things. There were two peaches "
     "left on the rat's side of the can, I saw them. The lead says it's contraband to leave food lying around. I'd "
     "call it a funeral."),
    ("*", "", "A NEST IN THE RAFTERS",
     "There's a nest in the rafters over {site0}, a real one, sticks and grey fluff, with three speckled eggs that "
     "nobody has touched. {B} looked at it for a time and told the squad not to fire in there. Of everything that "
     "could have grown in that room, life picked this. For once nobody argued. We'll leave it alone, and I want to "
     "know next time we pass whether the eggs hatched."),
    ("*", "", "WHO ARE YOU TALKING TO",
     "A scout found {B} in {site0} speaking low toward a corner and asked who {B} was talking to. \"{A},\" said {B}. "
     "The scout said, \"Tell {A_him} we've got the north side,\" and went out. Kindest thing said to {B} all month."),
    ("*", "par", "A WET CLOTH OVER THE FACE",
     "{site0} was thick with spores, a haze in the light from the broken roof. {B} wrapped a wet cloth over {B_his} "
     "face, the way {A} once showed the whole camp, and went in alone. The fungus has come up through the floor at "
     "the spot. {B} didn't touch it. {B} said {A}'s name through the cloth, and the cloth swallowed it. That's the "
     "report. I asked the lead to log it as a spore check. Can't see why not."),
    ("*", "sib", "THE LAST FORTY STEPS",
     "{B} paced out the way in from the street to {site0}, counting under {B_his} breath, trying to walk it the way "
     "{A} did, in a hurry with the others behind. Forty-one. Around thirty {B} saw a corner {A} could have used for "
     "cover and hadn't. Then the last step, and the floor, and after that {B} stopped counting. {B} told me all this "
     "in the evening without being asked, and I let {B_him} finish. The street is more than forty steps, I measured "
     "it later, forty-three. {B} says that doesn't count. {B} says it was forty-one, the way {A} would have run it, "
     "and I haven't argued."),
    ("*", "", "A BOARD FOR THE WINDOW",
     "The window of {site0} has been broken for years and the rain comes in on the spot where {A} died. {B} brought "
     "a board and three nails for the purpose, and fitted it, crooked, in the quarter hour the raid allowed. "
     "Ridiculous, and I said so, to the lead, when {B} wasn't near. The room will stay dry for as long as nobody "
     "kicks it in. That could be a week. It could be a winter. The board came off a pallet and the nails came out of "
     "the supply drawer without a word to the quartermaster. I'll cover for that. If the squad passes through "
     "{site0} again, we ought to check whether it held."),
    ("*", "men", "READING TO THE WALL",
     "{A} taught {B} to read, a page at a time, off whatever was lying around. On the wall of {site0} there's an old "
     "notice still pinned up, brown and curling, something about fire exits in three languages. {B} read it aloud "
     "from the first word to the last, in the voice of someone showing off, until the lead came to find out what the "
     "noise was. The lead listened to the last line, then said nothing. I'd call that a pass."),
    ("*", "win", "TOLD IT WENT WELL",
     "The squad fought over a crate of medicine in {site0} and {B} walked past it and sat with {B_his} back to the "
     "wall until the carts were loaded. The lead called it a clean win and told {B} to take the rest of the day. I "
     "hope {B} took it kindly."),
    ("*", "chi", "SHOWING IT THE PLACE",
     "{B} brought {A_item} on the raid in a pouch. In {site0} {B} took it out and turned it slowly through the room, "
     "left to right, as if it could see: the doorway, the window, the stain, the stairs. \"This is where,\" said {B}. "
     "Then {B} put it away and went back to work. {B} told me it left a clean, empty feeling, like a pocket turned "
     "out. I said that sounded like progress. {B} said it didn't."),
    ("*", "fri", "THEY HAD BEEN HERE BEFORE",
     "Low on the wall of {site0} someone had scratched two initials inside a lopsided heart. {B} stared at it. It "
     "was old, from a raid long before, when {A} thought it the funniest thing in the world and {B} forgot it "
     "entirely. {B} sat down under it with a face full of laughing and crying and no way of telling which was which. "
     "I'm told the squad waited twenty minutes without a word of complaint. Even the lead."),
    ("*", "sib", "TWO MINUTES AND A GUARD",
     "{B} asked the lead for two minutes in {site0}. The lead didn't ask why. The biggest of the squad was sent "
     "along to stand with arms folded and face the street. I'd have asked for five, and I'd not have got it."),
    ("*", "par", "SHOW ME WHERE",
     "One of the squad was there when {A} fell and has never spoken of it. On {map0} today {B} said, \"Show me "
     "where,\" and the raider led the way to {site0} and stood off. \"Didn't make a sound,\" the raider said at last. "
     "\"Just sat down, like {A_he} {A_was} tired.\" {B} told me it was better than anything {B_he} had imagined. I "
     "hadn't known any of this and I don't know why the raider kept quiet so long. Scared of being blamed, probably. "
     "I'd been dreading the raider telling it, and I'd got the reason wrong. It wasn't the telling that hurt, it was "
     "that the quiet turned out to have been kindness."),
    ("*", "love", "ALWAYS LEFT",
     "At every fork on {map0} {B} stopped and then went left, because {A} always went left, and the squad followed "
     "without arguing. It wasn't the shortest way. It led, in the end, straight to {site0}. {B} understood then that "
     "{A} must have known the place by heart. {B} stood in the doorway for a long time, then took the right-hand "
     "door out. I wasn't there, but I've had it from three different people and they all tell it the same. The squad "
     "was more comfortable following than I'd have been. I suppose after enough raids you trust whoever's out in "
     "front, even a grieving one, because at least they've decided something."),
    ("W", "", "THE DOG SAT DOWN FIRST",
     "{B} took one of the kennel dogs along on the lead today, and the dog walked straight to {site0} without being "
     "told, nose down, and sat. It would not move. {A} fed that dog out of {A_his} own ration for two winters. {B} "
     "knelt by it with an arm round its thick neck and the two of them stayed there, breathing, until the radio "
     "crackled. I don't care what the handlers say about dogs not knowing. This one knew."),
    ("W", "", "A MINUTE OF STATIC",
     "In {site0} {B} held the radio key down and said nothing. A whole minute of hiss went out over the stadium net "
     "to every post. The tower came back with a flat \"Copy, quiet minute.\" That was all, and it was enough. I'm not "
     "logging it as a breach."),
    ("W", "", "WHISTLES IN THE WINDOW",
     "The {enemy} had hung bone whistles and feathers across the window of {site0}, as if the place were theirs. {B} "
     "cut every cord, and then, standing in the middle of the room where {A} died, crushed the whistles one by one "
     "under a heel. The squad won't be telling Isaac, and neither will I. {B}'s boots stayed white with bone dust "
     "the rest of the day. Good. Let the dust be a lesson. The whistles were cheap stuff, but the {enemy} don't hang "
     "things for nothing. A message, probably, or a boundary. Somebody ought to check what else they put up on the "
     "way in."),
    ("S", "", "SEAWATER ON THE FLOOR",
     "{B} carried a flask of seawater all the way from the island shore, and in {site0} poured it out in a thin line "
     "on the boards where {A} lay, and said the prayer for the dead under {B_his} breath, the whole long one, not "
     "the short one. Wolves' boots had crossed that floor. For the length of a prayer it was clean. A whistle in the "
     "street called the squad on, and {B} answered it, once. I will say the long prayer for {A} myself tonight, with "
     "{B}, if {B} allows it. The island flask was a small one, and I'm told it was almost empty by the time it came "
     "ashore. It was enough. The Elders do not measure such things by the cup."),
    ("S", "", "A STRIP OF CLOTH ON THE NAIL",
     "{B} tore a strip from {B_his} own sleeve and tied it to a nail in the wall of {site0}, with three knots, the "
     "way the faithful mark a place where Her Light has touched the dead. It stirred a little in the broken window. "
     "\"She will find {A_him} there,\" {B} said, and the youngest of the squad, not yet old enough for the cuts, "
     "nodded as if it were plain fact. I think it is. I will say so to the Elders if they ask."),
    ("S", "", "THE HYMN WITHOUT WORDS",
     "In {site0} {B} hummed the low hymn for the dead, the one without words that the Prophet is said to have hummed "
     "on the road, and the squad took it up from the doorway, one voice after another, until a room full of killers "
     "sounded like a choir. A Wolf patrol in the street heard it and thought better of coming in. I am not sure "
     "whether to be proud of that last part, but I am glad of the hymn."),
]

# ---------------------------------------------------------------------------
# grief.vow: anger, revenge, a vow
# ---------------------------------------------------------------------------
POOLS["grief.vow"] = [
    ("*", "", "THE WHETSTONE",
     "Every night after the watch changes {B} sits on the step and works a whetstone down the blade until the edge "
     "sings. {B} has never said why. The new recruits give that step a wide berth, and the camp's one old man passed "
     "with a pipe and said only, \"It's sharp enough, you know.\" {B} gave no answer. I don't think the stone is about "
     "the blade."),
    ("*", "", "TALLY ON THE DOORPOST",
     "{B} took a knife to the gatehouse doorpost and cut a nick for every infected put down since the raid. "
     "Forty-one by the second week. {B} won't say where the nicks started, or for whom. The post is starting to look "
     "like a ladder going nowhere. I'd say fetch another post, but that's not the real problem."),
    ("*", "", "A PROMISE AT THE WELL",
     "{B} made the promise at the well in the grey before dawn, to the water and the dark and nobody else: whatever "
     "put {A} down will be put down. It wasn't a speech. One sentence, said flat, and then the bucket came up full "
     "and {B} carried it back across the yard without spilling a drop. I wasn't meant to hear. I was behind the shed "
     "with an armful of kindling. Whatever it was that put {A} down, {B} will go looking. I can see that now, and "
     "the rest of us will go too if it's asked. So there it is, said at a well, with nobody there. I'd have liked to "
     "be told, but I suppose that's not how these things are done."),
    ("*", "", "THE WORST SHIFT",
     "{B} asked the quartermaster for the graveyard shift on the west wall, the one nobody takes, under the dead "
     "lamp, facing the trees where the infected drift at night. {B} has kept it a month. Nobody has died on it. The "
     "quartermaster puts that down to luck. {B} puts it down to being awake."),
    ("*", "", "SWORN ON {A}'S THINGS",
     "{B} laid a palm over {A_item} and swore before the fire that nobody else from this camp would be left lying "
     "where {A} was left. Some of the older hands rolled their eyes. They stopped when {B} went back through two "
     "rooms of spores for a scout nobody else would risk, and brought the scout out breathing. I'm not rolling mine. "
     "The scout lives. The scout's name is not important, and the scout has been told not to say thank you to {B} "
     "more than once, because it makes {B} go quiet. I think we are all learning to leave {B} space about it. That's "
     "all I can say. It's not a ceremony."),
    ("*", "", "THE LIST INSIDE THE LID",
     "{B} keeps a list on the inside of the ration box lid: everybody and everything that was on that raid, the "
     "faces, the one who ran. A line gets struck through each name as it's dealt with. Most of them aren't names at "
     "all, just things. {B} strikes them out regardless, with a stub of pencil. I've noticed nobody opens the box "
     "now without looking at the lid first. I find I do it too. I once looked inside the lid myself, out of pure "
     "nosiness, and there are two names that have a second line through them already. I do not think {B} is done. I "
     "think {B} wants every single line gone before spring, and that is the way this ends: with an empty lid and "
     "nothing else."),
    ("*", "", "NO SHARED FIRE",
     "{B} won't sit at the same fire as the raider who fell back the day {A} died. Falling back was the right call, "
     "the lead says, and everyone agrees it was. {B} gets up each time the raider sits down, and has been eating "
     "alone on the wall for weeks. Nobody has told {B} to stop. I haven't either, but I'm thinking about it."),
    ("*", "", "NOBODY ELSE",
     "On the next raid a scout went down in a doorway full of Runners and every sensible voice said wait for cover. "
     "{B} went through the doorway anyway and came out with the scout over a shoulder and a gash along one arm, "
     "shouting \"Nobody else!\" into the dark at nothing in particular. The Runners, for some reason, did not follow. "
     "I've gone back and forth on whether to call that brave or stupid. It's a bit of both and I'm done deciding. "
     "The scout will live, and so will {B}, the medic says, though the arm will need a month. Nobody on the raid "
     "will talk about the doorway but everyone saw it. I have decided not to scold. That's the lead's job. My job is "
     "to say thank you, and I intend to say it often."),
    ("*", "", "BURNING OUT THE PUMP HOUSE",
     "{B} spent two days burning the fungus out of the old pump house at the edge of camp, with a can of lamp oil "
     "and a long pole. It wasn't necessary. Spores have been quiet for months. {B} did it anyway, down to the last "
     "glowing root, and stood in the stink with a cloth over the face watching the smoke go where the wind took it. "
     "Well, damn. That's one thing off the list at least. I wish I knew which list {B} is working from. The pump "
     "house is bare black walls now, and it smells like a burned pot for two streets. I walked past this morning and "
     "found {B}'s cloth on the step, soaked through, and left it there. If {B} wants to talk about it, I'll be in "
     "the cookhouse, drinking the hot stuff. If not, fine."),
    ("*", "", "A LINE OF TIN CANS",
     "{B} strung wire and tin cans along the creek path at the edge of camp, the way {A} showed {B}, and checks it "
     "every hour. The first night it sang at three in the morning. {B} was standing over the Runner before the cans "
     "stopped rattling. \"One,\" {B} said, and wiped the knife on the grass."),
    ("*", "", "THE REPORT, THREE TIMES",
     "{B} went through the raid report with the lead line by line, three times, asking where each person stood, what "
     "the light was like, which way the door opened. The lead answered patiently. On the third pass {B} stopped and "
     "said, \"It was nobody's fault,\" in a voice like something being nailed shut. Then the questions started again "
     "from the top. I was in the room. I'd say {B} doesn't believe it yet, and I'd say the lead knows. I am not sure "
     "why the lead puts up with it, except that the lead was there too and wants to hear the same answers. Both of "
     "them know it will not change anything. They go through it anyway, quietly, with a pot of tea, and by the end "
     "of the night they look slightly less tired."),
    ("*", "", "THE EAST SHED ROOF",
     "{B} told the empty bunk that the east shed would be roofed by first frost, the shed {A} started and left "
     "half-shingled. It isn't revenge. It isn't even a vow, really, just a promise, and promises are the one thing "
     "{B} can still keep. {B} was up on the rafters at dawn with a hammer, and the first shingle went on crooked. I "
     "held the ladder. We left it crooked."),
    ("W", "", "A NAME ON THE NORTH PATROL",
     "{B} stood in line in the stadium tunnel to sign for the north patrol, the one that walks the Scar border and "
     "doesn't always come home. The clerk looked up and asked if {B} was sure. {B} took the pen. \"The {enemy} will "
     "be met,\" {B} said, \"one at a time, in the order they come.\" {B} did not care who was watching, and a few of us "
     "were. I'd have gone along but I wasn't asked."),
    ("W", "", "THE WHISTLE STRING",
     "{B} strung the bone whistles of every Scar put down since the raid on a leather cord, one for each, and hung "
     "it over the bunk. Eleven by the third week. The younger recruits eye it with respect and the older ones say "
     "nothing. It rattles when the door opens, which {B} likes, since that means nobody can come in unheard. It also "
     "means nobody sleeps past it. Shit, I'd move bunks if I could. It is still a bit grim for a barracks, to be "
     "honest, and the new ones are giving it a wide berth when it's dark. I will say it's useful. Every raid so far, "
     "the first thing the squad does when they're in is look at it, and straighten their backs. So it works, in the "
     "way a flag works."),
    ("W", "", "THE PUP THAT BIT",
     "{B} asked the kennel master for the pup from the grey bitch's litter, the one that bites, and has started "
     "training it to the smell of Scar cloth: woodsmoke, pitch, old blood. Four weeks in, it pulls hard on the lead "
     "at the scent of a captured tunic and howls. The kennel master says it's a good dog and then, kindly, that it's "
     "not the dog's fault. I've told {B} the same thing about {B_himself}. No effect. The pup is eight months old "
     "now and has never been wrong about the smell. I'd trust it with my life, and I think that's the problem: {B} "
     "is putting more and more of what's left of {B_himself} into a dog, and the dog does not know what it is being "
     "trained for."),
    ("W", "", "ISAAC'S PATIENCE",
     "Isaac told the camp the war will be won in time, with numbers and ground. {B} said nothing. {A} believed all "
     "of it, once. This morning {B} was at the quartermaster's cage asking for ammunition and for the map of the "
     "river crossings where the Scars slip through by night, and no officer thought it wise to ask what for. I "
     "didn't either. If {B} is going where I think, I'd rather say the right thing was done and not the wise one. "
     "Isaac has never lied about the numbers, I'll give him that. But numbers do not come back from a crossing and "
     "sit across a fire from you. I think {B} knows more about the river than the intelligence tent by now and "
     "nobody is listening, which is how things are done. We'll see."),
    ("S", "", "BEFORE THE PROPHET'S TREE",
     "{B} knelt at the old tree where we leave cloth strips for the Prophet and swore in a low steady voice that Her "
     "Light would see the Wolves answer for {A}. The Elders passing by did not correct {B}. They said only that "
     "wrath can be a prayer so long as it does not outrun the one who prays. I thought that was fair. I hope {B} did "
     "too. I don't think the Elders will be able to hold {B} to that, though. They say it, and they mean it, but "
     "I've seen {B}'s hands at night, and anger does not wait to be told it has outrun anybody. All we can do is "
     "keep the camp close, pray, and be ready when the day comes."),
    ("S", "", "THE HEAVY HAMMER",
     "{B} asked the Elders for a hammer, a real one, the heavy sort kept for the front line, and a place on the next "
     "raid against the Wolves' camp. They weighed it in a long silence. Then they handed it over, and told {B} to "
     "carry it a month before using it, so {B} would know exactly what it weighs. {B} accepted without argument. "
     "I've lifted that hammer. Its weight is the whole argument. I think the Elders chose well. A hammer like that "
     "is not a thing you want a person to carry lightly, and {B} has not set it down since it was handed over. Not "
     "at meals. Not in the chapel. I saw it propped by the door of the long house, and the youngest children gave it "
     "a very wide berth."),
    ("S", "", "A KNOT FOR EACH",
     "{B} ties a knot in a cord at the belt for every Wolf who falls to {B_his} hand, slowly, with a murmured word "
     "for {A}. It isn't boasting. We keep such tallies for the day of reckoning, and the Elders haven't said a word "
     "against it. By the third week the cord was heavy enough to swing when {B} walks, and the children move aside "
     "for it. I'd like to see {B} stop counting before the cord gets too long to carry. I worry, that's all. The "
     "Elders say the day of reckoning is not ours to hurry, and I agree, though I don't say it to {B}'s face. I just "
     "put a spare strip of cord by {B}'s bunk, in case it ever runs out of length."),
    ("S", "", "THE FORMER WOLF AT THE FIRE",
     "There's a newcomer in camp who ran with the Wolves once and came over, welcome by the Elders' word. {B} is "
     "civil to the newcomer and no more. Every morning {B} sees the old badge marks on that coat, and every morning "
     "the Prophet's teaching on mercy sits on {B_his} tongue like a stone that won't go down. The newcomer "
     "understands and keeps to the far side of the fire, fetches water, cuts wood, and has not once asked for "
     "thanks. I don't envy either of them. But {B} isn't the only one here who keeps a record, and I'd like to be in "
     "the room the day that stone finally goes down, so somebody calm is there."),
]

# ---------------------------------------------------------------------------
# grief.ritual: the camp remembers A
# ---------------------------------------------------------------------------
POOLS["grief.ritual"] = [
    ("*", "", "{A}'S NAME ON THE BEAM",
     "The carver cut {A}'s name into the long beam of the common room, between a hunter and a child who died of the "
     "cough, and got the last letter wrong. Nobody liked to say. In the end {B} took the chisel and put it right, "
     "badly, so the name has a scar through it now. Everyone said it looks right. That is not what they meant, but I "
     "knew what they meant. I keep going back to look at it. The beam is old oak and the names run along it in the "
     "order they were cut, so we can read our own history by touch. A hunter, a child, {A}. It is a hard thing to be "
     "proud of, a beam of names, but I find I am."),
    ("*", "", "SOUP THE WRONG WAY",
     "The cook tried to make {A}'s soup, from the one recipe nobody ever wrote down, and got it wrong. Everyone said "
     "it was fine. {B} said, \"It needs more pepper,\" and the cook said, \"Then you do it.\" They stood side by side at "
     "the pot, stirring and arguing about pepper until dark. It was never right. It was the best soup this year, and "
     "I had three bowls. {B} says the secret is a pinch of something from the north garden, a leaf, and the cook "
     "says rubbish, and so it goes. We now make the soup every Friday, wrong, on purpose. I do not expect we will "
     "ever get it right, and I find I do not want to."),
    ("*", "", "THE CHAIR BY THE STOVE",
     "Nobody sits in {A}'s chair by the stove. Newcomers get steered round it, the way you steer people round a hole "
     "in the floor. Tonight a trader, dead tired, just sat down in it and the room held its breath. Then {B} said, "
     "\"It's fine. {A_He} would have told you to put your feet up.\" The trader didn't understand a word, and did. I "
     "think the chair is going to be used again now. The trader slept in it that night, and I'd have been angry in "
     "the first week, but now I think the chair was waiting for exactly that. It's a good chair, it has a lean to "
     "it, and a chair should be sat in. {B} wouldn't say as much, but I saw {B} straighten the cushion when the "
     "trader left."),
    ("*", "", "THE SHEEP VERSE",
     "{A} could never remember the words to any song and made them up. The night the news came somebody started the "
     "one about the lighthouse and got it wrong, and everyone sang it wrong on purpose, loudly, until we reached "
     "{A}'s own terrible verse about a sheep. Only {B} knew it. {B} sang it alone first, and then all of us. The "
     "song doesn't scan and the sheep has no end, and I think that's the point. We sang it twice. By the second time "
     "even the dogs on the wall had joined in, a bit, in their own way. I'll try to write the verse down tomorrow "
     "before we lose the words, if {B} will say them slow."),
    ("*", "", "A BREATH FOR THE NAME",
     "At roll call the roll-keeper reads {A}'s name and we leave a breath for the answer. A boy of seven, new here, "
     "answered \"Here\" for {A}, very loudly. Nobody corrected the boy."),
    ("*", "", "A STONE FOR {A}",
     "{B} spent an hour choosing {A}'s stone out of forty from the river: grey, with one white vein straight across. "
     "We set it at the end of the shelf, a little apart, where {A} liked to sit."),
    ("*", "", "THE LAST BOTTLE",
     "We had exactly one bottle of something strong left in camp, saved for the worst day, and the camp voted to "
     "open it for {A}. Thin, sour, tasted like the cellar it came from. Everyone got a capful. {B} drank the last of "
     "it and said, \"{A} would have complained about this,\" and the whole room laughed till it hurt. Best noise we've "
     "made in a week, honestly. Somebody will call it a waste, a whole bottle on one night. I call it exactly what "
     "it was for. The bottle's empty now and the shelf where it stood is just a shelf, which is a bit sad in its own "
     "way, but there's nothing left that was being saved for something worse. Maybe that is a good sign."),
    ("*", "", "MAKING UP THE BUNK",
     "For three nights {A}'s bunk stayed as {A} left it, blanket thrown back. On the fourth {B} and two others made "
     "it up tight and left it for whoever needed it next. That turned out to be a ragged boy who came in off the "
     "road at midnight. The boy slept in {A}'s blanket without ever knowing, and in the morning {B} brought "
     "breakfast and said nothing about it. I won't either. Not to the boy."),
    ("*", "", "THE BUTTON JAR",
     "Somebody started a jar of buttons, one from the clothes of each person we've lost, cut off by someone who "
     "loved them. {B} cut {A}'s from the shirt that came back from the raid: round, brown, four holes. The jar lives "
     "on the windowsill. On bad days the little ones shake it to hear the sound. I don't like the sound, but I'd not "
     "stop them."),
    ("*", "", "THE GAME BEHIND THE WOODSHED",
     "The younger children started a game where one of them plays {A} and does something heroic and ridiculous. {B} "
     "went over to put a stop to it, and stood at the fence instead. I saw {B} watch a six-year-old die slowly and "
     "dramatically behind the woodshed, be revived, and die again. {B} finally gave them better lines. I'll let it "
     "go on. It's better than silence. The six-year-old playing {A} gave a speech before dying, something about "
     "beans and a river, and made it up as the thing went on. I can't remember the words but I am sure {A} would "
     "have wished to be remembered exactly that way. Ridiculous, brave, and a little bit wrong about the facts."),
    ("*", "", "ONE TRUE THING",
     "We had one candle stub left, an inch of blue wax from a drawer in the old world. We lit it at dusk and it "
     "burned as long as it took each person to say one true thing about {A}. It was a long candle tonight. {B} went "
     "last and couldn't find the thing, and the flame guttered, and then {B} said, \"{A_He} {A_was} wrong about "
     "everything and I would have followed {A_him} anywhere.\" Nobody added to that. I put in mine afterwards, very "
     "small: that {A} owed me a pair of boots and never paid up. It got a laugh. The candle was out before anyone "
     "had finished wiping their eyes, and it was dark and quiet and then somebody started humming. I'm not going to "
     "pretend I know what we are. But we did right by {A} tonight."),
    ("*", "", "THE GREEN PEG",
     "{A}'s green clothes peg stayed on the line, unused. Today the wind took it off down the yard and a dozen "
     "people chased it, laughing, tackling, a bedsheet coming loose, the cook with a ladle in mid-air. {B} caught it "
     "in the end. We put it back on the highest wire where it can be seen. I laughed more than I have in weeks."),
    ("*", "", "THE WORST THINGS {A} DID",
     "At the wake, on {B}'s suggestion, everybody told the worst thing {A} ever did. The theft of the dried apples. "
     "The wrong turn on the bridge. A bet lost in the first week and paid off in boot polish. It went on two hours "
     "and nobody wept. At the end somebody said, \"We were lucky,\" and nobody asked what was meant. I told the one "
     "about {A} and the dried apples. I got it wrong, and three people corrected me. That was the best part. By "
     "midnight I understood why {B} had asked for it: you cannot be afraid of a person you have been laughing at for "
     "two hours, and the fear is what had been choking all of us."),
    ("*", "", "THE HOOK BY THE DOOR",
     "{A}'s coat hook by the door stays empty, and visitors take it for a rule. Every morning someone hangs a small "
     "thing on it: a wrapper, a sprig, a bent nail, an oak leaf, a feather. By now it holds a little bundle of "
     "nothing much. Today {B}, who had hung nothing yet, took off {B_his} own scarf, hung it there, and left it."),
    ("W", "", "{A} ON THE TUNNEL WALL",
     "{B} painted {A}'s name on the tunnel wall today, white, with rank and date, while the sergeant held the lamp. "
     "Somebody had already put a small dog's paw underneath. It looks like a family, that wall."),
    ("W", "", "{A}'S CALL SIGN RETIRED",
     "{A}'s call sign was retired tonight the way Isaac has them retired: read out on the net at midnight, three "
     "times, by whoever knew {A_him} best. That was {B}. {B} read it flat, as ordered. On the third time the voice "
     "cracked. Every post on the net held the silence for a full minute, then a dog started up on the south wall, "
     "and then another. Nobody told the dogs to stop. I'd have thrown a boot at anyone who tried. I was on the east "
     "post and I heard it go round. Eleven stations, one after another, each going quiet in turn, and that told me "
     "something about this camp that eleven rows of rules never could. The captain says nothing about it in the log. "
     "I would put it in myself, but nobody asked me to keep that log."),
    ("W", "", "THE GAP IN THE RIFLE RACK",
     "The rifle rack by the gate has a gap where {A}'s rifle stood, and the armourer won't fill it. For a week it "
     "stays, a strip of tape across and the name in grease pencil. Every patrol going out touches the tape on the "
     "way past, none of them agreeing to. {B} touched it last and left a thumbprint of oil. Somebody should clean "
     "that. Not me."),
    ("S", "", "A LAMP ON THE WATER",
     "At dusk we carried a lamp down to the shore for {A}, a rag in a jar of seal oil, and floated it out on a "
     "plank. We stood in a line along the water and whistled one low note while the lamp went toward the island. {B} "
     "stood at the edge with wet boots till it could not be told from the stars. We'll do the same for the next one. "
     "I pray there isn't one soon. The Elder said the lamp would burn out before it reached the island, and that it "
     "did not matter. I think the Elder is right and I was still watching it go when the others went up to bed. If "
     "it floated back by morning, I would not be surprised, and I'd take it as a sign."),
    ("S", "", "STRIPS ON THE PROPHET'S TREE",
     "Each of us tore a strip from a sleeve and tied it on the Prophet's tree for {A}, a hundred small colours in "
     "the wind. {B} tied the last, a strip cut from {A}'s own shirt, with three knots, and said what is said. The "
     "Elders added that the dead are not gone but only ahead. {B} thought about that a good while. So did I. I can't "
     "say I believe it, yet. Ahead where? I haven't been told, and the Elders do not claim to know. But the strips "
     "will be there in the wind when I go past tomorrow, and it's something to walk past. That counts. I tied mine a "
     "little higher than the others, for no reason I could give."),
    ("S", "", "A BOWL FOR THE ONE AHEAD",
     "At the evening meal the Elders set a bowl at the end of the table for the one who has gone ahead. Nobody eats "
     "from it, and it's cleared away with the rest. That's our custom. I watched {B} tonight and I think it was the "
     "first time {B} understood what the custom is for: it gives the hands something to do with the loss. I'd never "
     "put it that way. I'll remember it. It's a small thing, but I've been in this camp a long time and no one has "
     "ever said it that way. We set the bowl, we clear the bowl, we say the words. The hands are the point. When I "
     "think back, my own mother's hands never stopped for a week after my father died, and I never understood until "
     "now what those hands were doing."),
]

# ---------------------------------------------------------------------------
# grief.end.ok: B comes back to life a little, carries A on
# ---------------------------------------------------------------------------
POOLS["grief.end.ok"] = [
    ("*", "", "A SECOND BOWL, ON PURPOSE",
     "{B} ate a whole bowl at the common table today and asked for another. The cook just ladled, very gently. {A} "
     "would have kicked {B_him} under the table for doing anything else. I almost clapped."),
    ("*", "", "THE KNOT THAT DOES NOT SLIP",
     "A boy asked {B} how to tie the knot that doesn't slip. {B} didn't realise it was {A}'s knot until {B_his} "
     "fingers made it, under, over, twice through, and stopped. The boy waited. {B} showed the boy again, slower, "
     "and the knot held. It's on the boy's pack now and I expect it stays there all winter. Nobody will tie it any "
     "other way."),
    ("*", "", "{A}'S BREAD, THIRD TRY",
     "{B} tried {A}'s bread three times and burned it twice. The third loaf came out soft, with a crust that "
     "crackled like ice on a puddle. {B} stood by the oven with it in both hands and for the first time in weeks "
     "nothing hurt. Then it did, a little, which is fine. The camp ate the loaf in four minutes. Four. I got one "
     "slice."),
    ("*", "", "THE TUNE ON NIGHT WATCH",
     "{B} started humming on the night watch, a thin tuneless thing, not knowing whose it was, and the sentry on the "
     "next post leaned out to ask what the song was. \"Don't know,\" said {B}, and hummed it all the way to dawn. {B} "
     "told me after that it no longer goes through {B_his} ribs like a splinter. Whatever it is, we're keeping it."),
    ("*", "", "GARLIC THROUGH THE FROST",
     "{B} planted a row of garlic along the south fence in the cold mud, using {A}'s dibber, which is a sharpened "
     "stick. Nobody thought it would take. It took. By the end of the month there were green shoots up through the "
     "frost, and half the camp walked past to look. We'll eat well in spring, assuming we're here."),
    ("*", "", "A DRY SOCK AND A HEEL OF BREAD",
     "A frightened girl came in off the road with a blistered foot, and {B} did for the girl exactly what {A} once "
     "did for {B}: dry sock, heel of bread, a shove toward the fire. Nobody planned it. {B} only noticed afterward, "
     "standing alone in the yard, and told me it felt like standing in {A}'s boots. Good boots. I'd say {B} fits "
     "them."),
    ("*", "", "{A}'S OLD CARD TRICK",
     "{B} sat down at the card table for the first time since, and won two hands with {A}'s old trick, a sigh at "
     "exactly the right moment. The table groaned. \"That's {A}'s!\" somebody said, outraged. \"It was,\" said {B}, and "
     "raked in the winnings, two buttons and a bent nail. Best thing that's happened in weeks. I lost a button, so "
     "I'm biased against it, but still."),
    ("*", "", "THE MAP OF THE DRAINS",
     "{A} left a hand-drawn map of the drains under the market, half inked, the western tunnels blank. {B} took it "
     "on the next raid, walked those tunnels with a lantern, and filled them in. The lines aren't as neat as {A}'s "
     "but they go to the same places. It hangs in the quartermaster's hut now with both sets of handwriting on it, "
     "and anyone going under the market uses it. That's a fair use of {A}'s work."),
    ("*", "", "THE WET DOG ON THE ROAD",
     "On the road home a wet dog shook itself all over the lead scout and {B} laughed, a real laugh, loud and out of "
     "control, and the whole squad stopped to stare. Then they started laughing too, until a Runner screamed "
     "somewhere far off and cut it short. {B} wiped {B_his} eyes. \"{A} would've laughed,\" {B} said, and nobody "
     "argued. I wasn't there, but three of them told me the same story, which for this camp is a miracle."),
    ("*", "", "THE ALL-CLEAR WHISTLE",
     "{A}'s two-note all-clear whistle hasn't been used since. This morning {B} whistled it from the wall, a bit "
     "flat. A whistle answered from the east shed, then a third. Only a signal, but it came back."),
    ("*", "", "AS {A} USED TO SAY",
     "{B} said {A}'s name mid-sentence today and didn't stop. \"As {A} used to say,\" and went on cutting beans. The "
     "cook, who has waited a month for that, set the knife down and stirred a pot that didn't need it."),
    ("*", "", "OATS FOR THE GOAT",
     "{A} fed the camp's one goat every morning from a handful of {A_his} own oats, and the goat waited at the fence "
     "for four days. On the fifth {B} showed up with a handful from {B_his} own bowl. The goat butted {B} hard in "
     "the thigh, once, as a rebuke, and then ate. That goat has better manners than most of us. It waited."),
    ("*", "", "SLEEPING TILL NOON",
     "{B} slept through a whole night for the first time and woke at noon to find the next bunk had been dragged a "
     "foot closer, somebody's idea of company, with a blanket tucked round {B_his} shoulders and a mug of cold tea "
     "by the pillow. I won't say who did it. It was the first morning since the raid that didn't feel like an "
     "insult, {B} told me."),
    ("*", "", "THUMB BEHIND THE BLADE",
     "{B} showed a ten-year-old how to whittle the way {A} did: thumb behind the blade, away from the body, slow. "
     "The kid got cut on the second go and didn't cry, and {B} bound it up and heard {B_himself} say, \"{A} did that "
     "too,\" and then kept on talking about {A}, easily, until the lamp was low. Nobody has let {B} talk that long "
     "before. I didn't know there was so much to say, and I think {B} didn't either. The kid asked for another go "
     "tomorrow and {B} said yes. That's two reasons to get up in the morning from one evening."),
    ("*", "", "WAS LOVED",
     "{B} wrote four lines on the back of a ration slip for whoever might still be waiting on {A} somewhere: that "
     "{A} was fed, laughed with, missed. There's no way to send it. A trader heading east took it for a button and a "
     "favour, and {B} didn't ask if it would arrive. I think {B} knows it won't. I think that's why it was easy to "
     "write \"was loved\" in handwriting that didn't shake."),
    ("*", "", "THE LONG WAY ROUND",
     "At the fork on the way home {B} said, \"Not that way,\" and led the squad round by the long road. It cost an "
     "hour. Nobody saw the Bloater asleep in the underpass, so nobody knows what the detour saved us from. {B} just "
     "wanted to take the careful way for once, the way {A} always insisted. In camp {B} said nothing, but I saw a "
     "coin go into {B_his} pocket. Careful is a habit worth keeping."),
    ("W", "", "THE PUP WITH THE BAD NAME",
     "{B} went down to the kennel at feeding time and was bitten, bumped and loved, in that order, by the pup {A} "
     "named. It still answers to the name {A} gave it, which is a terrible name. {B} took the lead from the kennel "
     "master and walked it round the stadium ring twice, fast, and the pup pulled and {B} let {B_himself} be pulled. "
     "The kennel master wants to rename the pup. Not a chance."),
    ("W", "", "ISAAC SAID BETTER",
     "Isaac's morning inspection came down the line, stopped at {B}, and took in the boots, the rifle, the face. "
     "\"Better,\" said Isaac. That was all. {B} hadn't known anyone was watching. It was the first praise in a long "
     "month, and {B} stood straighter than in weeks. Isaac doesn't say things twice. He didn't need to."),
    ("S", "", "THE MORNING PRAYER",
     "{B} was asked to lead the morning prayer, which was {A}'s turn on the rota, and said the old words in a voice "
     "that cracked on the second line and held on the third. The faithful answered together. When it was done an old "
     "Elder touched {B}'s cheek, over the scars, and said, \"Her Light hears you.\" {B} did not weep. {B} went down to "
     "feed the boats."),
    ("S", "", "OARS WORN TO ANOTHER'S HANDS",
     "{B} took {A}'s place at the oars of the supply boat, the long crossing before dawn. The oars are worn to the "
     "shape of {A}'s hands and they didn't fit. By the fifth crossing they did. The crew rowed in silence and sang "
     "on the last stretch, and {B} sang with them, a word behind, the way you sing at the back of the choir. Five "
     "crossings and not a sack lost. Good."),
]

# ---------------------------------------------------------------------------
# grief.end.bad: B does not come back
# ---------------------------------------------------------------------------
POOLS["grief.end.bad"] = [
    ("*", "", "THE BOWL COMES BACK FULL",
     "Two weeks now of {B}'s bowl coming back from the table as full as it went out. The cook quit scolding after "
     "the first day and started serving smaller portions on a smaller plate, as if that would help. It doesn't. "
     "{B}'s belt has gone in a hole, then another. We stand round and watch, useless. Somebody has to make {B} eat "
     "and I've run out of ideas that don't involve a funnel."),
    ("*", "", "FIRST THROUGH EVERY DOOR",
     "{B} takes the point on every raid, no mask, through doors like someone late for an appointment. \"Lucky,\" the "
     "lead says, as a warning. Twice this month {B} went down, and {B_he} {B_was} angry to be pulled up. Luck runs "
     "out."),
    ("*", "", "EVERYONE LOSES SOMEBODY",
     "A kid cried over a skinned knee today and {B} said, \"Everyone loses somebody. Get up.\" The yard went dead "
     "quiet. {B} walked off, and nobody asked {B} for anything all day. I'm scared of how calm it sounded."),
    ("*", "", "YOU KNOW WHO",
     "{B} won't say {A}'s name. When it comes up {B} walks out, and if somebody says it carelessly {B} stops "
     "chewing. So we've learned to say \"you know who\", and the phrase has grown heavier than the name ever was. "
     "Sixth week now. Yesterday a child said {A}'s name at the fire without thinking, and {B} said, \"Don't,\" and the "
     "whole fire went still. I think we should say the name more, not less. I just don't know how to start. Maybe "
     "it's time to say the name plainly at supper and see what happens. Worst case {B} leaves the room, and {B} does "
     "that already."),
    ("*", "", "THE BUNK NOBODY COULD HAVE",
     "{B} is still keeping {A}'s bunk exactly as it was, week after week, and sleeping on the floor next to it. Now "
     "the cold has come and we're short of beds. People have given up their places to newcomers and are sitting in "
     "the passages while {B} stands at the foot of the bunk and says no. The quartermaster has finally stopped "
     "asking. That's a mistake, I think. It's a good bunk. But I'm not the one who'll tell {B}. It isn't wrong to "
     "want somewhere to put grief. It is wrong to make the rest of us sleep in the passage for it. The quartermaster "
     "and I have an understanding on that, mostly."),
    ("*", "", "THREE RAIDS, NOT A WORD",
     "{B} came back from three raids without a word to anyone on the squad. Before the fourth the lead asked if {B} "
     "wanted to stay home. \"Whatever's easiest.\" \"That's not an answer.\" {B} shrugged, and the lead gave up."),
    ("*", "", "SHORT FIGHTS",
     "{B} is picking fights. Small ones, over a ration, a turn at the stove, a look. They're short because the other "
     "person always backs off, so {B} ends up standing there with fists up and nobody to hit. A month of this and "
     "people eat with their backs to {B}. The cook keeps a roll of bandage by the pot and it's used on {B}'s hands "
     "more than on anyone's. Damn it, {B}. Hit a post."),
    ("*", "", "A KNIFE BY THE PILLOW",
     "{B} cleans the same knife every night until the blade is thin, sleeps with it by the pillow, and wakes at "
     "every creak. The camp says {B} is just alert. Maybe. But last night, in a fever, {B} shouted {A}'s name loud "
     "enough to wake the east hut, and the east hut didn't complain, which tells you how much they've noticed. I "
     "took the knife off the pillow and put it on the shelf. It was back by morning. The east hut has been good "
     "about it. I'd like to think any of us would be."),
    ("W", "", "ISAAC'S ORDER TO REST",
     "Isaac told {B} to rest from the front. {B} said rest is for the dead. \"Then take it for the living,\" said "
     "Isaac. {B} saluted and was back on the wall by dusk. Good soldier, the officers say. That's a long way from "
     "fine."),
    ("W", "", "THE QUIET SENTRY",
     "{B} has been taking every night watch on the stadium roof, alone, rifle across the knees, radio turned down "
     "low. The sentries on the next posts began calling over to check and {B} stopped answering. Last night they "
     "climbed up and found {B} awake and dry-eyed, staring across at the Scar side of the river. \"Fine,\" said {B}, "
     "and that was the whole conversation. It isn't fine. Somebody put {B} on a day rota before this gets worse. The "
     "rifle stays with {B} for now, since taking it would be telling {B} what we're all thinking. I'd rather say it "
     "to {B}'s face, once {B} is ready to hear it."),
    ("S", "", "THE ELDERS ASKED FOR WORDS",
     "The Elders asked {B} to speak of {A} at evening prayer. {B} stood and said nothing for a long time, and sat. "
     "The same again next night. By the third, the faithful stopped asking. {B} still comes to every prayer and sits "
     "at the back with the Prophet's name in {B_his} mouth like a pebble. Her Light waits, the Elders tell {B}. I "
     "wonder whether {B} believes that anymore, and I'm afraid to ask. I've seen faith hold up a whole camp and I've "
     "seen it go quiet in one person. {B} is the second kind just now, and nobody here has an answer that fits."),
    ("S", "", "THE HAMMER GOES IN FIRST",
     "On the raids against the Wolves {B} goes through every breach first, hammer already swinging before the "
     "whistle. The raid leader scolded. {B} said \"Yes,\" and did it again. The faithful call {B} fearless, then "
     "braver than is healthy, and lately, in lowered voices, another word, the one you use for a blade that cuts the "
     "hand holding it. We have lost one already. Her Light protect {B} from {B_himself}."),
]

# ---------------------------------------------------------------------------
# grief.kid: a child grieving A
# ---------------------------------------------------------------------------
POOLS["grief.kid"] = [
    ("*", "Bkid par", "{B} STOPPED ASKING",
     "{B} has asked at bedtime every night whether {A} is coming back, and every night the answer was no, a bit "
     "softer each time. On the ninth night the answer was only a hand on {B}'s hair. Tonight {B} didn't ask. {B} "
     "turned toward the wall and said, in a very small voice, \"Don't you go too.\" I'd rather have kept answering the "
     "question. Whoever tucks {B} in tomorrow, promise nothing you can't keep, but don't pretend you're not there. "
     "The kids' hut sleeps eight and {B} has the bunk by the stove. Tomorrow it's my night to sit up with them, and "
     "I intend to be there early, and to stay awake."),
    ("*", "Bkid par", "BETWEEN THE FLOUR SACKS",
     "We found {B} in the pantry between the flour sacks, curled up with {A}'s scarf over {B_his} face. Nobody "
     "dragged {B} out. The cook sat on a barrel outside the door and peeled potatoes for an hour, slowly, and said "
     "loudly to nobody that a person could stay in there as long as they liked, there was plenty of room. We'll need "
     "the flour by Friday. We'll manage. When {B} finally came out, hours later, the scarf came too, folded small "
     "and tucked into a pocket. Nobody said a thing about that either."),
    ("*", "Bkid par", "A DRAWING IN COAL",
     "{B} has drawn {A} on the bunkhouse wall with a lump of coal. It's huge, has the wrong number of fingers and a "
     "very happy face. Somebody went to scrub it off and a scout stopped them. I was ready to back the scout. By now "
     "the drawing has grown a house, a dog and an enormous sun, and half the camp has signed in the corner. It's the "
     "best wall in the place."),
    ("*", "Bkid par", "BOOTS TOO BIG",
     "{B} wears {A}'s boots every day, stuffed with rags at the toes, clomping around the yard like a small giant. "
     "Nobody tells {B} they're too big. The cobbler cut insoles out of a tyre and fitted them in without a word, and "
     "{B} tried them in the mud and said \"They're better,\" with the face of a proud old man. We needed the tyre for "
     "the cart. We'll find another."),
    ("*", "Bkid par", "COUNTING ON THE FENCE",
     "For the game {B} plays, {A} is only late. Every dusk {B} climbs the fence and watches the road for a figure, "
     "counting to a hundred and then again. We found {B} up there night after night and let {B} keep the counting. "
     "Tonight, on the twentieth night, {B} stopped at forty, climbed down and walked in to supper without being "
     "told. None of us said a word. Something changed and I'm not going to ask what."),
    ("*", "Bkid sib", "FEET OVER THE EDGE",
     "{B} and {A} always shared a bunk, one on top and one below, and now the top is empty. {B} won't sleep under "
     "it. For a week {B} has been sleeping in the passage with a blanket over {B_his} head. Tonight one of the "
     "scouts climbed into the top bunk and let both boots hang over the edge so {B} could look up and see feet. {B} "
     "is back in the lower bunk. Maybe it's a fix, maybe not. It's a night's sleep."),
    ("*", "Bkid sib", "A KNOCK NOBODY ANSWERED",
     "{A} and {B} had a secret language of knocks and clicks, and {B} has been going round camp using it, to the "
     "sentry, the cook, the dogs, the water barrel. Nobody answered. At last one of the old hands, who had been "
     "listening all along, tapped back the one reply anyone could guess, slow and wrong but near enough. {B} sat "
     "down on the step and cried, and the old man sat with {B_him} and tapped again. I wish I'd known the knocks. "
     "Nobody did but those two. The clicks are a pattern of two and three, and a long one after. I've tried it on "
     "the water barrel since, quietly, when nobody was around. Nothing answered, as you'd expect."),
    ("*", "Bkid sib", "HIDE AND SEEK",
     "{B} insisted on playing hide and seek with the other children, and when it came round to seeking, went "
     "straight to every place {A} ever hid. The third was behind the rain barrel. {B} looked behind it a long time. "
     "Nobody told {B} to stop. The others came out of their hiding places and stood around, and one of them asked, "
     "quietly, if {B} wanted to hide this time. {B} said yes. It was a good hiding place, too, and nobody found "
     "{B_him} for ages. Hide and seek ran on past dark. The little ones lost count of the rounds and no grown-up "
     "called time, which was probably the first rule we've broken properly all month, and I let it go."),
    ("*", "Bkid sib", "TWO HEAPS",
     "{B} divided {A}'s few things into two heaps on the floor, one for {A} and one for {B}, very carefully, very "
     "fair. The heaps weren't even and {B} kept fixing them. By the time {A}'s pile held nearly everything, {B} "
     "sniffed, carried the lot out to the fence and lined it up along the post where the sun hits first. Nobody has "
     "touched it. Nobody will, either, if I have any say, and I do on this one."),
    ("*", "Bkid", "THE GOOD CHILD",
     "{B} has done every chore at once, without being asked. Beds made, water hauled, no noise at night, never a "
     "complaint. The grown-ups know about good children, and they've started to worry. Today the cook dropped a bowl "
     "on purpose and {B} didn't clean it up. \"Good,\" said the cook. \"Now be a child.\" {B} broke the second bowl on "
     "purpose and cried. I thought it was the best thing that's happened in this camp all week."),
    ("*", "Bkid", "STONES IN THE POCKETS",
     "{B} has been carrying stones in both pockets because a kid from the next hut said the dead like heavy things. "
     "By the end of the week {B}'s trousers were round {B_his} knees. One of the scouts took the stones out one at a "
     "time and set them in a line on the wall, and said they could stay there where {A} would see them better. {B} "
     "thought about that and agreed. Fair enough. Saves the trousers, too. We took the stones in at night after the "
     "first frost so they wouldn't crack. I never thought I'd be bringing a row of rocks inside, but there we are."),
    ("*", "Bkid", "DEAD",
     "One of the younger kids asked {B} where {A} had gone and {B} said \"Dead.\" Just that. The little one nodded, "
     "satisfied, and went back to digging. {B} stood there amazed at how easy it had been and then more amazed that "
     "it didn't make anything lighter. A grown-up found {B} later sitting by the pen and sat down next to {B_him} "
     "without a word. Best answer anyone could have given. I was watching from the shed and I'm not proud that I "
     "stayed in it. The grown-up was the cook, in the end. I've asked the cook to keep an eye out for when {B} next "
     "goes quiet, because I think this was the start of it and not the end."),
]

# ---------------------------------------------------------------------------
# mem.map: the clan raids the map where A died (nobody bound to A is alive); C remembers
# ---------------------------------------------------------------------------
POOLS["mem.map"] = [
    ("*", "C", "TELLING THE NEW ONES",
     "Going up to {site0}, {C} told the two recruits who {A} had been. In order, flat, no decoration: what {A} "
     "carried, where {A} came from, the stupid thing {A} said on the morning of the raid. The recruits listened the "
     "way you listen about a stranger. Then at the doorway {C} stopped, and the recruits, who aren't stupid, stopped "
     "as well. It'll be a different story to them when they've been here a year. That's probably how it has to be "
     "done. They need the facts first and the grief later, and some of them will be old enough to carry it by "
     "spring."),
    ("*", "C", "SIXTY SECONDS",
     "{C} asked the squad to wait outside {site0}, and nobody asked why. {C} stood in the spot where {A} died for as "
     "long as it takes to count to sixty, came out, said \"Right,\" and the raid went on as if it were any room. It "
     "wasn't. Everyone carried the crates a bit more carefully for the next hour. I noticed, and I think {C} did "
     "too. I counted. Sixty seconds is a long time, longer than any of us would have thought. A few of the squad "
     "stood outside with their caps in their hands, and I think they were praying."),
    ("*", "C", "THE WRONG ROOM",
     "{C} was sure it was {site0}. It was the next room along. Everything about that day has gone soft in {C_his} "
     "memory, and {C} stood in the real place with a small shock, as if {A} had been moved. The mistake nagged at "
     "{C} for the rest of the raid. It proves how much time has passed, and {C} doesn't like it. I can't say I would "
     "either."),
    ("*", "C", "WHAT {A} POINTED AT",
     "{C} went up on the roof over {site0} to see what {A} pointed at in the last minute. A water tank, a dead "
     "aerial, the grey bay. Probably the tank, {C} said. {A} always liked water."),
    ("*", "C", "A PATCH ON THE BOARDS",
     "The dark patch on the boards at {site0} has faded to grey. {C} stood next to it with both hands in {C_his} "
     "pockets. A scout asked what it was. \"{A}. A friend,\" {C} said, and went to see about the crates."),
    ("*", "C", "ONE CIGARETTE, SAVED",
     "{C} saved one cigarette for the day we went back to {map0}. It was dry and bent and took three matches. {C} "
     "smoked it in {site0} the way {A} used to, held at the very end, with a face of disapproval, then coughed and "
     "stubbed it out carefully on the wall. \"Terrible habit,\" a scout said. \"Terrible person,\" said {C}, and meant "
     "it kindly."),
    ("*", "C", "THE GOOD LIGHT",
     "{C} kept glancing at the window of {site0} all through the raid, and when asked, said {A} always claimed the "
     "best light in the district came through that glass late in the afternoon. At four the sun did come through it, "
     "pale and slanting, across the floor. {C} stopped work to watch, and one by one the squad did too. Nobody had "
     "to be told to."),
    ("*", "C", "A CROSS IN PENCIL",
     "The squad's old hand-drawn plan of {map0} has a tiny cross at {site0}, in {A}'s writing, with a note: \"don't "
     "go in alone\". {C} always meant to rub it out. Today {C} went over the cross in fresh pencil instead, so it'll "
     "show up for whoever carries the plan next. Good. I'm keeping the plan in the stores, not the squad bag, so it "
     "doesn't get lost."),
    ("*", "C", "CHECKING FOR SOMEONE ELSE",
     "At {site0} {C} made the whole squad wait at the threshold while {C} tested every board with a toe and ran a "
     "hand along the wall. Nobody asked. We all know why. {A} went through that door in a hurry without checking, "
     "and {C} was four steps behind. So {C} checked for {A}, a bit late, and then let the rest of us in. Fine by me. "
     "I'd wait all day."),
    ("*", "C", "A TUNE ON THE STAIRS",
     "One of the squad whistled on the stairs of {site0} and {C} snapped at them to stop, then put a hand over "
     "{C_his} own mouth. It was the tune {A} always whistled, and the kid had no way of knowing. The kid started "
     "apologising. \"No,\" {C} said. \"Go on.\" So the whole squad went up behind a tune that wasn't theirs and let it "
     "belong to {A} till the top of the stairs. The stairs seemed longer than they were. I asked the kid afterward "
     "to teach me the tune, and the kid was glad to."),
    ("*", "C", "SWEEPING A CLEAN FLOOR",
     "{C} swept the floor at {site0}, where {A} died, with a branch for a broom. There was nothing wrong with the "
     "floor. It took ten minutes. The squad stood around with their weapons and pretended there was a reason, and it "
     "was a poor day for sweeping and nobody said so. When the dust lay still, {C} took off a glove, laid a palm on "
     "the boards, and was done. I'd have said it was foolish, once. Now I think everybody does a bit of sweeping, in "
     "one way or another, and the lucky ones get to do it with a broom."),
    ("*", "C", "A SENTENCE LEFT OPEN",
     "In {site0} {C} started telling the squad what {A} said just before it happened, then stopped halfway through "
     "the sentence and shook {C_his} head. The squad let it hang. I'd like to know the end of it. I won't ask."),
    ("*", "C", "NOT TODAY",
     "The quartermaster still reads {A}'s name off the raid roll, struck through, whenever the squad is told off for "
     "{map0}. {C} answers from the back: \"Not today.\" Nobody agreed to make it a ritual. It is one."),
    ("*", "C", "A COMPLAINT FROM THE DOOR",
     "\"{A} would have hated it here,\" {C} said, looking round {site0} at the stained ceiling and cheap shelving. "
     "\"Would have complained from the door to the exit.\" The squad waited. \"I miss that,\" {C} said, and went to see "
     "about the supply carts."),
    ("*", "C", "NOT RESTING",
     "{C} sat down on a crate in {site0}, took off a boot, shook out a pebble, put the boot back on, and went on "
     "sitting long after it was needed. That's how you can tell someone isn't resting. The squad hung in the "
     "doorway. They only know a little of the story: that someone died in that room and that {C} knew {A_him}. I'd "
     "like to tell them more, but it isn't mine to tell. We do the recruits no favours by hiding it, but I don't "
     "think we do them any by telling it either. I'll let the boots speak for themselves."),
    ("*", "C", "THE NORTH STAIRS",
     "First time {C} has been on {map0} since the raid when {A} died. The first thing {C} did was ask a recruit to "
     "check the north stairs. The recruit asked why. \"I can't,\" {C} said, simply. The recruit went. {C} stood at the "
     "foot with a gloved hand on the rail and let out a long breath. The stairs were fine. They were only stairs. I "
     "didn't say anything, and I'm glad I didn't. It's the thing I think about most, how a staircase can be a "
     "person. I've asked the recruit to keep quiet about it, and the recruit said that was easy."),
    ("*", "C", "A COIN IN THE CRACK",
     "{C} pushed an old copper coin into a crack between two boards at {site0}, worn so smooth you can't see the "
     "face. Not for luck. {C} told me it was a way of leaving a bit of the world where {A} left all of it."),
    ("*", "C", "HOW IT HAPPENED, IN FOUR SENTENCES",
     "The youngest asked {C} straight out, in {site0}, how {A} died. {C} told it plainly, in four sentences. \"I'm "
     "sorry,\" said the youngest. \"Thank you,\" said {C}, and meant it. Nobody had asked in a long time."),
    ("*", "C", "IN DAYLIGHT ONE MORE TIME",
     "{C} brought {A_item} along, since nobody ever claimed it. At {site0} {C} held it up to the window to catch the "
     "light of {map0} once more. A raider asked if it was lucky. \"No,\" {C} said. \"{A} liked to see it in daylight.\""),
    ("W", "C", "WHITE CHALK, SMALL",
     "The stadium keeps its dead on a roll in the armoury, and {C} signed {A}'s line that day. At {site0} on {map0} "
     "{C} took a stub of chalk and wrote the date on the wall, small, and under it {A}'s service number, which {C} "
     "has been saying over to {C_himself} for weeks. I've seen a lot of graffiti in this war. That was the only "
     "piece that was meant."),
    ("W", "C", "A DOUBLE CLICK FOR HOME",
     "{C} left the squad radio on, tuned to the old channel, in the doorway of {site0} for a full minute while the "
     "others loaded up. Nobody was on it. That was the channel {A} used to key at the end of every patrol, a sharp "
     "double click for \"home\". {C} keyed it once. Then once more. I was standing right there and I'm not going to "
     "tell {C} I heard. Somebody had better tell the others the radio has to stay on that channel. Idle chatter "
     "would break it, and I'd break the radio first."),
    ("W", "C", "ASH OVER THE SPOT",
     "The Scars left their mark on the wall of {site0}, a rough crescent in ash, right over the place where {A} "
     "died. {C} did not scrub it. {C} stood in front of it and laid a hand to the ash, and in the end drew it clean "
     "in one stroke with the flat of a knife. The squad understood. Nobody made a joke. It's the sort of thing I'd "
     "have done myself if I'd had the nerve. I put it in the log as vandalism. It's not, really, but the QM wants "
     "everything in the log and I can't find a better word for a crescent in ash."),
    ("S", "C", "FOREHEAD, LIPS, CHEST",
     "At {site0} the squad stopped in a line and the oldest of the faithful touched forehead, then lips, then chest, "
     "as we do for those who walk ahead, this time for {A}. {C} was last, and slowest. Behind them the broken window "
     "let in a wind from the water. It said nothing in particular, and the faithful took it for an answer. I hope "
     "they're right."),
    ("S", "C", "A PRAYER NOT IN THE BOOK",
     "{C} knew {A}'s own prayer, the one that isn't in the book, because {A} said it aloud every night from the next "
     "bunk. At {site0} today {C} said it, wrong in two places, and the squad, who'd never heard it, answered \"So be "
     "it\" at the end. Nobody but {A} had ever said it before. I think {A} would have corrected the two mistakes and "
     "then been glad."),
    ("S", "C", "THE BOW ON THE SILL",
     "At {site0} {C} laid {C_his} bow across the sill for the time of one slow breath, as we do to tell {A} the "
     "fight goes on. A scout beside {C} did the same with a machete, then they all did, one blade after another, "
     "until the window was edged in iron. For that moment the Wolves' road outside was forgotten. I was proud to see "
     "it, and I will say so at the evening meal."),
]

# ===========================================================================
# SEEKERS: A is the newcomer, Q the person A is looking for (not in camp)
# ===========================================================================

# ---------------------------------------------------------------------------
# seek.arrive
# ---------------------------------------------------------------------------
POOLS["seek.arrive"] = [
    ("*", "", "A PHOTOGRAPH WORN TO FELT",
     "{A} came in at dusk with {A_item} and a photograph worn to felt along the folds: {A_his} {Q_rel}, {Q}, "
     "squinting at a lake. {A} showed it to the gate guard, then to the cook, then to a goat. By the time {A} got to "
     "the fire it had been passed round the whole camp and nobody had seen {Q_him}. {A} thanked everyone as if they "
     "had."),
    ("*", "", "CHALK ON THE GATEPOST",
     "The first morning {A} chalked {Q}'s name on the gatepost, small, with the words \"looking for\" and the name of "
     "{A_from}. One of the scouts rubbed it out, thinking it was a boundary mark, and {A} chalked it again without a "
     "word. After the fourth time the scout left it alone and added a line beneath it: \"Anyone?\" Good for the scout."),
    ("*", "", "ELEVEN CROSSED-OUT PLACES",
     "{A} unrolled a strip of cloth by the fire tonight with eleven place names stitched along it, each crossed out "
     "in black thread, and a twelfth that isn't. That's the road from {A_from}. All of it was a search for {A_his} "
     "{Q_rel}, {Q}. {A} asked us, very quietly, to say anything we know, and then just sat there holding the needle. "
     "We went round the whole fire. Nobody knew a thing. I hate that the twelfth name is us."),
    ("*", "", "TWO WINTERS",
     "{A} came in on a night with no moon and asked for nothing. At breakfast {A} told the cook that {A_he} {A_is} "
     "looking for {A_his} {Q_rel}, {Q}, and has been for two winters. The cook put the pot down. \"Two winters,\" the "
     "cook said, and since there was nothing else to say, gave {A} the bigger portion. I'd have done the same. I'd "
     "have given more if I'd had any."),
    ("*", "", "FOUR QUESTIONS, SAME ORDER",
     "{A} sat on a crate at the gate and asked every raider coming through the same four questions about {Q}, in the "
     "same order, in case a different wording was the one that worked. Forty people by evening. The forty-first was "
     "the cook, with a bowl."),
    ("*", "", "A NAME IN PENCIL ON THE WRIST",
     "{A} has {Q}'s name in pencil on the inside of {A_his} wrist and writes it again every morning, because the "
     "sweat takes it. You can see it when {A} wipes a bowl. Nobody asks. We all know."),
    ("*", "", "THE BOOK OF NAMES AND NOS",
     "{A} carries a small book with every name {A} has met on the road and what each one said about {Q}. Most pages "
     "say no. Two say maybe. One says, in a different hand, \"a woman at the Tacoma bridge thought so.\" Tonight {A} "
     "read it aloud at the fire, flat, one name at a time, like a prayer, and when it was done asked who else could "
     "add one. A few people did, and I wrote theirs in too, since {A}'s hands were shaking. The last blank page is "
     "already used up."),
    ("*", "", "THE PLAINEST DEAL",
     "{A} told us what {A_he} want{A_s}: {Q}, {A_his} {Q_rel}, last seen the day it all went wrong. In return {A} "
     "will work the walls, haul water, and take any raid that goes down a new road. The one condition is to be told "
     "the minute anyone hears the name. {leader} agreed on the spot. Plainest deal anyone has struck in weeks. I "
     "wish the rest were as easy to write down."),
    ("*", "", "SLEEPING IN BOOTS",
     "{A} has slept the whole first week with boots on and one hand under the pillow, on a folded paper. It's the "
     "last letter from {Q}, three years old. When I asked why, {A} said \"In case,\" and left it at that. The paper "
     "has gone soft at the folds from being handled. Somebody ought to tell {A} that sleeping in boots ruins your "
     "feet. That somebody is going to be me, and I'm dreading it."),
    ("*", "", "WHAT THE GUARD ASKED",
     "{A} gave a name and a place and a reason, and the reason was a name: {Q}. \"Lots of people have a reason like "
     "that,\" the guard said, not unkindly. \"Mine's different,\" said {A}. The guard, who has looked at too many faces "
     "to be fooled, let {A} in, and at the end of the shift went looking for {A} to ask what {Q} looked like."),
    ("*", "", "FOUR PINS AND RED THREAD",
     "{A} spread a map of the district over the common room table: four pins, red thread, a circle round the stretch "
     "of river where a trader last saw someone who might be {Q}. \"It may be nothing,\" said {A}. \"I've only ever had "
     "nothing.\" Somebody drew an arrow on it. Something, at last."),
    ("*", "", "THREE STONES AND AN ARROW",
     "For two winters {A} has left signs on the road for {Q}: three stones, a scratched arrow, the word \"here\". At "
     "our gate {A} did it again, cut into a post, with the name of our camp beneath so {Q} would know where to look. "
     "The sentry watched with folded arms. \"That'll bring all kinds,\" the sentry said. \"It's meant to,\" said {A}."),
    ("*", "", "DESCRIBING A LAUGH",
     "{A} went to the oldest hand in camp, since the old always know who comes and goes, and described {Q}: the "
     "walk, the scar, the way {Q_he} laughed with a hand over {Q_his} mouth. The old hand said, \"Come back tomorrow. "
     "I'll have remembered.\" {A} has gone back every day for a week. Nothing, and the old hand has never once said "
     "so. I'd like to say something to the old hand about that. I haven't found the words."),
    ("*", "", "THAT LAUGH",
     "A scout laughed at the fire behind a hand, and {A} went white, stood up, and sat down again. \"Sorry,\" {A} "
     "said. \"It's only that {Q} does that.\" \"Does?\" said the scout. \"Did,\" said {A}, and then, stubbornly, \"Does.\""),
    ("*", "", "A WATCH THAT NEVER ENDS",
     "{A} put in for night watch the very first night and hasn't stopped. From the wall you can see the road for a "
     "mile, and {Q} might be on it. At dawn the sentry found {A} with frost on {A_his} shoulders, wide awake, "
     "lantern still burning. \"Just in case,\" {A} said. The sentry didn't tell the lead, but did tell me. Frost is "
     "how people lose fingers. I'm going to tell {A} to wear a second coat, and if that fails I'll hide the lantern."),
    ("*", "", "TWO OF EVERYTHING",
     "{A} came in with a pack holding two of everything: two cups, two spoons, two pairs of spare socks, one pair "
     "too small and one too big, the size {Q} would be by now. When someone laughed {A} said, \"Optimism.\" Then, "
     "after a moment, \"Or stupidity.\" Nobody laughed again. The quartermaster found a spare bunk and didn't write "
     "anything down."),
    ("W", "", "THE DRAWER MARKED ASKED AFTER",
     "{A} went to the FOB gate and told the clerk why {A_he} had come. {Q}, {A_his} {Q_rel}, was in the quarantine "
     "zone when it fell, and {A} has been working through every settlement since. The clerk wrote {Q}'s name on a "
     "card and put it in a drawer marked \"asked after\". The drawer turned out to be full of cards like it. The clerk "
     "read through every one that night. I saw the lamp on in the gate office till past two."),
    ("W", "", "A SCRAP OF CLOTH FOR THE DOGS",
     "{A} brought a scrap of cloth that was {Q}'s, sealed in plastic, and asked the kennel master if a dog could "
     "follow it. \"After this long? Not likely.\" But the kennel master let {A} hold the pup while the old dog went "
     "over the cloth, long and serious, and then looked up and sneezed. That's something. It's not enough. {A} "
     "thanked the dog, which got a laugh out of the handlers, and I think it was the first laugh {A} has had here."),
    ("S", "", "A PLACE AT THE FIRE AND A BLESSING",
     "{A} knelt before the Elders and asked, as is allowed, for a place at the fire and a blessing on the search for "
     "{A_his} {Q_rel}, {Q}. The Elders answered that the Prophet's door is open to all who come, and that none who "
     "seek are lost, only late. {A} bowed. It was the first thing in two winters that sounded like an answer to "
     "{A_him}, you could see it."),
    ("S", "", "A CALL FROM THE ISLAND SCHOOL",
     "{A} has a three-note whistle only {Q} would know, a call from the island school, and tries it at the gate, on "
     "the shore, from the wall at dusk. We have got used to it. The Elders let it be. Tonight a bird answered from "
     "far across the water in three notes. {A} stood perfectly still for a quarter of an hour and then went in. I "
     "didn't tell {A} what kind of bird it was."),
]

# ---------------------------------------------------------------------------
# seek.ask
# ---------------------------------------------------------------------------
POOLS["seek.ask"] = [
    ("*", "", "THE PHOTOGRAPH PASSED DOWN THE TABLE",
     "At supper {A} laid a photograph beside the lead's bowl: {Q} in a doorway, mid-laugh, a year before. The "
     "raiders passed it down the table like salt. Most shook their heads. One turned it over, read the date and name "
     "{A} had written on the back, and said that was the summer the market on the bridge opened. \"I was there,\" the "
     "raider said. \"I can't see a face. Let me think.\" More than most have given."),
    ("*", "", "FOUR DETAILS",
     "{A} has boiled {Q} down to four details, to be said in under ten seconds before people's eyes slide away: "
     "left-handed, the tip of one finger missing, a scar through one eyebrow, and a habit of humming off key when "
     "afraid. The raiders learned them like a password. Half the squad now looks at strangers' hands before faces. "
     "It's working. Hell of a way to meet people."),
    ("*", "", "DID YOU PASS ANYONE ALONE",
     "{A} puts one question to every raider who comes back, always the same: \"Did you pass anyone alone?\" It comes "
     "out in the same flat voice each time, like reading a ration slip. The raiders answer honestly, and with less "
     "and less ease. After the ninth no, a scout slid {A} a spare cup of the good coffee, which isn't coffee, and "
     "sat with {A} in silence."),
    ("*", "", "THE LEAD'S LIST",
     "A trader mentioned someone like {Q} at a ford two valleys over, and {A} cornered the lead and wanted the squad "
     "to go in the morning. The lead said the ford is forty miles off and full of Stalkers. \"I know,\" said {A}. The "
     "lead looked at {A}'s face for a long minute. \"I'll put it on the list. Third.\" And then, because that wasn't "
     "enough: \"Second.\""),
    ("*", "", "A PAPER FOR THE RAID",
     "{A} pressed a folded paper into a raider's hand before the squad left. \"If you see someone who looks like "
     "this, give them that.\" It has {Q}'s name on it and three words under it. The raider keeps it in a boot lining, "
     "for luck."),
    ("*", "", "LOOK AT THE DEAD",
     "{A} asked the squad to look, on every raid, not at the living but at the dead, and to report what they find: a "
     "pack, a ring, a coat the colour of {Q}'s coat. The raiders were uneasy. It's a hard thing to ask, and {A} knew "
     "it, and asked anyway with plain, level courtesy. \"I would rather know,\" {A} said. \"I would rather know than "
     "keep walking.\" I'd say the same in {A_his} place. I hope I never have to."),
    ("*", "", "THE BOARD OF RUMOURS",
     "{A} pinned {Q}'s picture to the board in the common room, between the shift lists and the lost-and-found, and "
     "tied a pencil to it on a string. People have started writing on the wall around it, awkwardly: \"not at the "
     "dam, Tuesday\", \"maybe the south bridge\". A week in, the board is a mess of rumours and {A} reads every one "
     "every night. Most are wrong. I'd still rather have a wall full of wrong than an empty one."),
    ("*", "", "A RING FROM THE LAST MAP",
     "A raider came back with a ring from a dead hand and held it out to {A}. {A} turned it in the light a very long "
     "time, then said, \"No. Not {Q}'s.\" The raider let out a breath. {A} said \"No\" again, softer. It wasn't good "
     "news. Only no news."),
    ("*", "", "NINE HUNDRED AND THREE",
     "{A} keeps a tally of the days since {Q} was last seen and says it to the raiders each morning like a weather "
     "report. Nine hundred and three. Nine hundred and four. They've stopped looking away. Now the lead and the "
     "squad say it back, like grace."),
    ("*", "", "A RED COAT ON THE RIDGE",
     "A raider said they'd seen someone in a red coat on the ridge, and {A} was out the gate before the sentence "
     "ended. Three of us fetched {A} back. The coat was a stranger's. {A} apologised to everyone. The raider said, "
     "\"Don't. Ask me next time.\""),
    ("*", "", "EVERY BISCUIT I OWN",
     "{A} offered the squad every biscuit {A_he} own{A_s} for one useful word about {Q}. Ridiculous price. They "
     "refused it, solemnly, and then one by one left a biscuit on {A}'s bunk anyway. {A} has more now than before."),
    ("W", "", "NAME ON THE STADIUM NET",
     "{A} asked the signaller to put the name out on the stadium net. The signaller said that's against the rules, "
     "and an hour later did it anyway: \"Looking for {Q}, {Q_rel} of {A}, last at {A_from}.\" It crackled out over "
     "four posts and a hundred miles. Nobody replied. Three days later the signaller read it out again without being "
     "asked. I wasn't meant to see the log. I did."),
    ("W", "", "FIVE MINUTES WITH THE CAGE",
     "{A} asked to question the Scar prisoners in the cage under the stands: had any of them seen {Q}? Isaac's "
     "lieutenant said it wasn't usual. Then said, \"Five minutes. I'll stand there.\" The prisoners had never heard of "
     "{Q}. One asked what {Q} looks like, though, and listened, and promised to keep an eye out. That's worth "
     "whatever a Scar's word is worth, which I'd put at nothing. {A} thanked the prisoner anyway."),
    ("S", "", "THE QUESTION GOES ROUND THE FIRE",
     "At evening prayer the Elders asked whether any of the faithful had heard of {Q}, {A}'s {Q_rel}, on the road. "
     "The question went round the fire like the cup. Nobody had. The oldest woman will carry the name in prayer, and "
     "{A}, sleepless a week, slept."),
    ("S", "", "A NAME KNOTTED IN THE ROPE",
     "{A} knotted {Q}'s name into the supply boat's rope, as we do for the missing, and asked the oarsmen to carry "
     "it to the far shore. \"It will find {Q_him}, or the sea will,\" one said. Then, seeing {A}'s face: \"It will find "
     "{Q_him}.\""),
]

# ---------------------------------------------------------------------------
# seek.find.dead
# ---------------------------------------------------------------------------
POOLS["seek.find.dead"] = [
    ("*", "", "THE COAT ON THE DOOR",
     "{A} knew the coat from the far side of the room. It was hanging on the back door at {site}, sleeves empty, and "
     "the pocket had a bus pass in it with {Q}'s name on it, scuffed soft. {A} sat on the floor under the coat and "
     "read the pass out loud, twice. We stood there. When {A} got up, {A_he} folded the coat small and put it inside "
     "{A_his} own. Wearing both, now. I won't be telling {A} to take one off. I held the door for {A} on the way "
     "out. It seemed the only useful thing I could do."),
    ("*", "", "THE OTHER CHAIR",
     "{Q} was at the table in {site}, hands folded, the way the dead sit when they've gone quietly and nobody came. "
     "{A} stood in the doorway. \"Wait,\" {A} said, and when the squad didn't, \"Wait,\" again, and they did. {A} sat in "
     "the other chair till the light changed."),
    ("*", "", "THE COLUMN OF DAYS",
     "There's a column of scratches on the wall at {site}, done with a nail, and at the bottom of it is one name: "
     "{A}'s. {Q} was counting down to somebody. {Q} lay under the wall, curled toward it, a canteen by one hand. {A} "
     "counted the strokes out loud. Three hundred and eleven. The last five were shaky. {A} stopped there and didn't "
     "say anything else, and I'm not writing down what the rest of us said."),
    ("*", "", "A CROSS OF TENT POLES",
     "Somebody got to {Q} before we did. At the back of {site} there's a heap of stones with a cross made of two "
     "tent poles tied with wire, and {Q_his} name cut into a board, carefully, by someone who took their time. {A} "
     "doesn't know who it was. {A} didn't move a single stone. {A} knelt, said thank you to the stones and to "
     "whoever stacked them, and left {A_item} on top. Then {A} sat there till dusk and we let {A_him}. It was owed."),
    ("*", "", "THE PHOTOGRAPH IN THE POCKET",
     "{Q} was in the corner of {site}, long gone. In the shirt pocket there was a photograph worn through at the "
     "folds. It was {A}, years younger, squinting at a lake. {A} has carried a picture of {Q} for half a country, "
     "and {Q} was carrying one back. {A} laid the two pictures side by side on the floor and just looked. For a good "
     "while {A} wasn't anywhere we could reach."),
    ("*", "", "THE TRIMMED WICK",
     "The lantern was still on its hook at {site}, full, with the wick trimmed, and that's how {A} knew. {Q} always "
     "trimmed the wick. {Q} was under it on a pallet with a blanket pulled up to the chin, like asleep."),
    ("*", "", "NO PLACE TO STAY",
     "{Q} was in the cellar of {site}, and nobody could stay down there. Fungus all over the walls, air you could "
     "taste. The squad pulled their masks on and said it was time to go. {A} walked in anyway, ten steps, looked, "
     "and walked back out, steady as anything. \"It's {Q},\" {A} said, flat. \"Burn it.\" So that's what we did. I think "
     "it was the kindest order I've heard {A} give, and I hope {A} never has to give another like it. The masks went "
     "into the fire with the rest. Nobody ate that night, and it wasn't the rations."),
    ("*", "", "BACK BY DARK",
     "There was a scrap of paper under a stone on the table at {site}, in {Q}'s hand: \"Gone to look for {A}. Back by "
     "dark.\" Dust all over it. It was written a long time ago. {A} read it, then again, then again. The last word "
     "was a smudge. We found {Q} in the yard in the end, a few yards from the gate. So close to home. {A} hasn't "
     "said a word since, and I'm not going to be the one to start."),
    ("*", "", "THE EXERCISE BOOK",
     "{Q} kept a diary in the back of a school exercise book, and it lay open on the floor of {site} with a stone on "
     "it. The last entry is three weeks old and starts with a joke. {A} read the whole book standing up, and the "
     "squad let {A}, and then {A} walked out with it held to {A_his} chest. None of us asked to read it. I hope one "
     "day {A} tells us the joke."),
    ("*", "", "ALMOST A STRANGER",
     "I'd never have known {Q}. Thinner, front teeth gone. {A} had to look at the boots to be sure, and only because "
     "{A} had mended those boots with {A_his} own hands. In {site}, between the shelves, {A} said \"Hello\" very "
     "politely, like to a stranger. Then \"It's me.\" Then nothing. {Q} is alive, that's the point, and I think {A} is "
     "still waiting to believe it."),
    ("*", "", "TWO TINS AND TWO SPOONS",
     "In {site} an open tin lay beside {Q}, spoon in it, and a second spoon across a second tin, unopened. {Q} had "
     "been saving it for somebody. {A} knew who. {A} opened it and ate it there, every bite, on the floor beside "
     "{Q}, the squad guarding the door."),
    ("*", "", "THIRTY MILES THE WRONG WAY",
     "{A} walked north on rumours for two winters. {Q} was at {site}, thirty miles south, a day's walk from where "
     "{A} began. I don't want to think about it, and {A} thought about nothing else the whole way back, very "
     "clearly, I'm told. Then at the end {A} just drew a blanket over {Q} and said, \"I walked past you.\" Which is "
     "the worst thing to say and I'd have said it too."),
    ("*", "", "SOMEONE HAD COMBED THE HAIR",
     "Whoever left {Q} at {site} laid {Q_him} on {Q_his} back, closed {Q_his} eyes, and combed {Q_his} hair, with a "
     "hand that wasn't in a hurry. {A} stood very still. Odd to be grateful to a stranger who's probably dead too. "
     "Before we left, {A} wrote on the wall by the foot of the bed in grease pencil: \"Thank you,\" and the date. If "
     "anybody from there ever comes through our camp, I want to be the first to hear about it."),
    ("*", "", "THE DOG THAT STAYED",
     "A dog was lying across the door at {site}, thin enough to count the ribs, growling at us, and {Q} was inside "
     "behind it. The dog never left. That's what gets me. {A} sat down on the threshold and held out a hand, palm "
     "up, and waited. It took a long time. When the dog finally put its head on {A_his} knee, {A} said it had been "
     "waiting for somebody to come. The dog is eating in the kitchen now. Nobody has asked who's paying for it."),
    ("*", "", "ARROW AND THREE STONES",
     "At the gatepost at {site} there are three stones and an arrow. That's {A}'s own signal from the old days. "
     "Under it, in new writing: \"Waited here. Went on.\" {Q} didn't get far. We followed the arrow two hundred yards "
     "and found the rest at the edge of a ditch, under a tarp, with a pack. No one did it. No fight, no trap. Just "
     "the distance, and not enough food. I keep going over it and I can't find anybody to be angry at. We took the "
     "pack, the tarp and the arrow. The ditch we left alone."),
]

# ---------------------------------------------------------------------------
# seek.find.turned (a few rows use B: the one who finished it when A could not)
# ---------------------------------------------------------------------------
POOLS["seek.find.turned"] = [
    ("*", "", "A RUNNER IN A GREY SWEATER",
     "The Runner came out of the dark at {site} screaming, and {A} knew the sweater before the face. Grey wool, one "
     "elbow darned in red thread. {A}'s red thread. {A} didn't raise {A_item} for a long time. The thing that had "
     "been {Q} came on, and then it was on {A}, and {A} held its wrists, murmuring, until the lead put it down from "
     "behind. {A} was still murmuring when the lead stopped. I've told the lead nobody blames {A}, and {A} is going "
     "to hear that from me again tomorrow."),
    ("*", "", "THE BLUE RIBBON",
     "A Clicker was standing at the window of {site}, swaying, with a strip of blue ribbon still tied in the matted "
     "hair at the neck, and {A} knew whose ribbon it was. The squad raised their weapons. \"Wait,\" {A} said. Then, "
     "\"No. Do it. Please.\" {B} did it, quick, from behind, and {A} did not look away. I'd have looked away. I'd like "
     "to say I wouldn't have, and I can't."),
    ("*", "", "KNEW FOR ONE SECOND",
     "{Q} came down the stairs at {site} as a Stalker, fungus splitting the face, but the eyes were still {Q_hers}, "
     "and for one second they knew {A}. Then they didn't. {A} said {Q}'s name, once, in the voice you use to call a "
     "child in off the road, put the blade in clean, and held on to {Q} until the weight was too much. That's one "
     "second. {A} will have it the rest of {A_his} life. I'd rather {A} had nothing. We took {Q} home wrapped in the "
     "blue blanket, and {A} walked in front the whole way."),
    ("*", "", "FOUR HOURS WITH A FEVER",
     "At {site} {A} found {Q} not yet turned, huddled in a corner with a bandaged hand, shaking, bright-eyed with "
     "fever. \"You shouldn't be here,\" {Q} said. \"I know,\" said {A}. They had an afternoon. {A} learned everything "
     "that happened since, and told {Q} the other half. Then, as {Q} asked, {A} left the room, and {B}, who "
     "understood, closed the door. Four hours. I'm not going to write what we heard after. It was the right thing "
     "and it was the worst."),
    ("*", "", "THE LENGTH OF ONE BREATH",
     "{A} stood over what used to be {Q} at {site}, blade in hand, for the length of one long breath, and it was the "
     "longest of {A_his} life. The Runner didn't wait. {A} didn't move. A hand came from behind and gently took the "
     "weapon, and the squad finished it. Nobody said a word. Afterwards {A} thanked the whole room, one by one. We "
     "said it was nothing, and it wasn't, and it's the squad's job anyway."),
    ("*", "", "A BRASS FISH ON A BELT",
     "{Q} was a Shambler now, swollen and grey in the cellar at {site}, years of it by the look. The squad wouldn't "
     "let {A} near. \"The spores,\" they said, and {A} understood. {A} watched from the stairs in a mask and "
     "recognised the belt buckle, a little brass fish. Somebody threw a bottle of lit lamp oil, and the cellar went "
     "up in a roar of light. {A} held the rail and watched the brass fish go dark. We stayed until the fire was low."),
    ("*", "", "THE SAME LAUGH",
     "{Q}'s laugh came out of the Runner as it ran at {A}. High, rising, helpless. It was the laugh that did it, not "
     "the face. {A} went down on both knees in the doorway of {site}, and the squad saw, and did what had to be "
     "done. Afterwards {A} said only, \"It was the same laugh.\" That's all {A} has said. We'll let it be until {A} "
     "wants to talk. I keep hearing it myself and I never even met {Q}."),
    ("*", "", "WIRE ON THE RADIATOR",
     "Somebody tied {Q} to a radiator at {site} with wire, and left. {Q} pulled at it till the wrists were raw. I "
     "don't know who did that, and I want to. {A} did what had to be done. Afterwards {A} unwound the wire from the "
     "wrists one loop at a time, so {Q} could be buried with free hands. It took a long time. No one tried to hurry "
     "{A}."),
    ("*", "", "A SWEET WRAPPER",
     "{Q} always kept a sweet in a pocket, and {A} knew the habit before the thing itself. At {site} a Stalker was "
     "crouched among the shelves with a crumpled wrapper in one crusted fist, turning it over and over. It kept the "
     "habit after it lost everything else. {A} watched long enough that the squad started to get nervous. \"Let me,\" "
     "{A} said, took the knife from {B}, and did what had to be done."),
    ("*", "", "WHICH ONE",
     "{Q} was among six Runners in the courtyard at {site} and {A} couldn't tell which. The squad worked through "
     "them one at a time while {A} watched each face go by, saying \"No, no, no, no.\" The fourth was {Q}. {A} said "
     "\"No\" one more time in the same flat voice, and then \"Yes,\" and sat down on the cobbles with both hands over "
     "{A_his} face. I think the worst of it was how long the \"No\" was allowed to go on. We stayed with {A} on the "
     "cobbles until the light went, and nobody tried to move {A_him}."),
    ("*", "", "THE FLOWERED PATCH",
     "The only way {A} could be sure was the collar. At {site}, {Q}'s shirt was mended at the neck with a patch of "
     "flowered cloth that {A} gave {Q} a long time ago. The face was past knowing. {A} laid the patch flat against "
     "the throat, straightened the collar, and said \"There,\" like to someone going out in the rain, then nodded to "
     "the squad. It was over fast. I've never been so glad of a bit of flowered cloth. We buried {Q} under the old "
     "cedar with the flowered patch tucked back in at the neck."),
    ("*", "", "THE ONE CLEAN BLADE",
     "{A} kept one clean blade for this and told no one, since the night {A} first understood the road might end "
     "this way. At {site} it was needed. Quick and clean. {A} said afterwards it was the only thing that went right "
     "in the whole business. Then {A} was sick on the stairs, neatly, rinsed {A_his} mouth, and went back to work. "
     "I'd call that discipline. {A} would call it something else. I'll let {A} win that one. We went back through "
     "the rest of the building together. Nothing else was there."),
    ("*", "", "A MASK TIED TWICE",
     "Somebody strapped a gas mask on {Q} before {Q} turned, at {site}, the straps wound twice and buckled behind. "
     "It wasn't for the spores. It was a kindness, so no one would see the face. {A} left it on. {A} did what had to "
     "be done through the old rubber, and felt the lens crack. The squad lowered their heads. I'd like to meet "
     "whoever did it. I'd also like to buy them a drink, and I don't think we have drinks. Nobody knows whose mask "
     "it was. I wrote the number on the strap in case anyone ever asks."),
    ("*", "", "SAY IT AGAIN",
     "{B} had the shot at {site}. The Runner at the end of the corridor was {Q}, and {A} had gone down on the floor "
     "and couldn't get up. \"Do it,\" {A} said. {B} didn't. \"Say it again,\" {B} said. \"Do it,\" {A} said, and {B} did. "
     "Then {B} picked {A} up off the boards and carried {A} out through the long dark like a sack of grain and sat "
     "{A} down by the fire. {B} hasn't left. I brought tea and was ignored, rightly. I've no idea how {B} found the "
     "strength. I asked, and {B} says it wasn't strength, it was spite."),
    ("*", "", "A KEY ON A STRING",
     "There was a key on a string round the Runner's neck at {site}, and {A} knew the key. It's to a door in "
     "{A_from} that they both left behind. When the thing fell, {A} took the key off the neck, wiped it, and put it "
     "on {A_his} own string. It doesn't open a door anywhere now. {A} wears it anyway, and I'm not saying it's "
     "silly. It's a thing to carry."),
]

# ---------------------------------------------------------------------------
# seek.find.enemy: Q is alive with the enemy (W: Q has a Scar's cut face; S: Q wears the Wolf patch)
# ---------------------------------------------------------------------------
POOLS["seek.find.enemy"] = [
    ("W", "", "A CRESCENT ON THE CHEEK",
     "From the roof at {site} {A} watched a Scar patrol cross the yard, six with bows, and the third was {Q}. {A} "
     "knew the walk. A clean pale line down each cheek, new enough to be pink. {Q} stopped, lifted {Q_his} head, and "
     "looked up at the roof, straight at {A}, as if {Q} had heard a name. Then the patrol moved on. {A} didn't shoot "
     "and didn't call out, and was sick for a day afterwards. I'd have been sick too. Six of us were on that roof "
     "and not one has told the squad lead. I won't be the first."),
    ("W", "", "WHISTLED, NOT SPOKEN",
     "{Q} answered the squad's challenge at {site} with a whistle, two low notes, the Scars' way, and stepped out "
     "with a bow already drawn. {A} lowered the rifle. \"It's me,\" {A} said. \"It's {A}.\" The bow didn't move. Between "
     "the new scars, {Q}'s eyes were the same. Then {Q} said, in a voice with the island still in it, \"I know you,\" "
     "and ran. The squad had to hold {A} back. Eight of us. I've never seen {A} like that. That's three days now. "
     "{A} goes to the east wall every dusk and whistles the two notes. Nothing whistles back."),
    ("W", "", "THE HAMMER FIT THE HAND",
     "There was a Scar hunting party on the road out of {site}. The one in front had {Q}'s walk and a hammer that "
     "sat in {Q_his} hand like it grew there. {A} didn't need to see the face. The squad had the rifles up. \"Don't,\" "
     "{A} said. \"Please. That's my {Q_rel}.\" The Scar in front looked at {A}, at the road, and lowered {Q_his} "
     "weapon. The party went by and did not look back. I'll be honest, I'd have fired. I'm glad I wasn't there."),
    ("W", "", "THE TONGUE OF WHISTLES",
     "{Q} has learned their speech. {A} called across the ruined street at {site}, and {Q} answered with the Scars' "
     "whistles. {A} stood out in the open with both hands wide, completely exposed. {Q} was across the road with a "
     "bow half drawn. For a long moment, nothing. Then {Q} said slowly, \"Go home,\" and {A} said, \"You're home,\" and "
     "{Q} didn't know what to say to that. Neither do I."),
    ("W", "", "ALIVE, NOT YET",
     "{A} left a note under a stone at {site}, where Scar patrols are known to pass, in the old code from when {A} "
     "was a kid. By dawn the note was gone. In its place was a scrap of cloth with a message scratched into it with "
     "a nail: \"Alive. Not yet.\" {A} carried it home against the skin and told nobody. I only know because I saw the "
     "cloth drop out of a sleeve while {A} was washing. I put it back and said nothing. It isn't mine to say."),
    ("W", "", "THE FACE IN THE SCOPE",
     "Through the scope {A} found {Q}'s face on the roof across the way. Flat across the scar lines, tired, thinner. "
     "\"Take the shot,\" the lead said in {A}'s ear. {A} lowered the rifle. \"It's my {Q_rel}.\" \"It's a Scar,\" the lead "
     "said. Both true."),
    ("S", "", "THE PATCH ON THE SHOULDER",
     "{A} lay in the long grass near {site} and watched a Wolf patrol go by: six rifles, a dog, and a face {A} knew "
     "above a grey jacket with the white wolf's head on the shoulder. {Q} was walking easily among them. {Q} laughed "
     "at something. {A} hasn't heard that laugh in all the winters of looking, and it carried across the grass clear "
     "as a bell. We came home. We didn't say much. We'll go back, I expect. We lay up in the grass till dark and "
     "came home by the north path. The Elders will hear this from me, not from rumour."),
    ("S", "", "A RANK AND A DOG",
     "We took a Wolf prisoner at the barricade of {site}, and {A} froze when the Wolf said {Q}'s name in a mocking "
     "voice. Not \"a {Q},\" but \"their sergeant {Q}.\" The Wolf told us {Q} has a rank now, and a dog, and a bunk by "
     "the east wall of the stadium. {A} listened and said nothing. That night {A} said the prayer for the lost, and "
     "after a while the prayer for the found. The second one was worse. {A} asked me not to write it down. I did, "
     "because {A} will want to read it one day."),
    ("S", "", "NO CUTS ON THAT FACE",
     "{Q}'s face was bare. No scars. I think {A} wished otherwise, because it made it plain. {Q} wore the Wolves' "
     "grey and held a rifle with years of ease. At {site} they came within ten paces. {Q} looked at {A}'s scars and "
     "flinched, then lifted the rifle, and then slowly did not. \"Run,\" {Q} said. {A} ran. {A} doesn't know if it was "
     "mercy and neither do I. It might have been a fear of the rest of us watching. The Elders will want to hear it. "
     "I'll give them what {A} said and nothing more, since {A} has said it all."),
    ("S", "", "THE FAMILY WHISTLE",
     "{A} gave the family whistle at {site}, three notes, the ones the two of them used on the island. From across "
     "the wire a whistle came back, wrong in the middle, learned long ago. {Q} stepped out in a Wolf's jacket, "
     "blinking. They stood and looked at each other over the wire. Every bow in the squad was drawn. I don't know "
     "which of the two was going to break first, and I don't think they knew either. In the end neither did, and we "
     "all walked home."),
    ("S", "", "THE PATCH WITH A NAME STITCHED IN",
     "The Wolves cleared out of {site} and left a body behind. On the sleeve was a patch with a name stitched into "
     "it, badly: {Q}'s. {A} knelt and held it to the light. It isn't {Q} lying there. It's a boy wearing {Q_his} old "
     "patch, and in the boy's pocket was a letter to {A}. It says, \"I am sorry. I went where the food was.\" {A} "
     "folded the letter and prayed for the one who wrote it. {Q} is alive. That's the whole of it. We were told on "
     "the road there are more with patches like it, a whole line of boys."),
    ("S", "", "THEY HAD A STOVE",
     "A prisoner at {site} told {A} why {Q} went to the Wolves. Four words: \"They had a stove.\" Not belief. Hunger, "
     "and a winter, and a door that opened. {A} sat with that a long time. It's hard how reasonable it is. {A} "
     "prayed for {Q} tonight, and I heard the prayer change in the middle, as though it had always meant to be said "
     "for someone living. I don't know what to say to {A} about the stove. Nobody does. I think of the stove most. "
     "Warm hands, a door that shuts. It's a poor argument against anyone."),
]

# ---------------------------------------------------------------------------
# seek.find.none
# ---------------------------------------------------------------------------
POOLS["seek.find.none"] = [
    ("*", "", "THE LAST NOTCH",
     "{A} cut the last notch in the doorpost of the bunkhouse today, the last day of the search. One notch for every "
     "place the camp raided with {Q}'s name in {A_his} mouth. Then the knife went away. Nobody asked why. All "
     "evening people kept bringing {A} things: a cup, a coat, a hand on the shoulder. It wasn't nothing. I brought "
     "bread, and {A} ate it, so I'll count that as a good day."),
    ("*", "", "NOT YET",
     "Every time the camp gets told off for a raid, {A} asks the same thing: \"Is it a new place?\" If it is, {A} "
     "goes, looks, comes back with nothing, and asks again. We've stopped saying \"never\" about {Q} around {A}."),
    ("*", "", "A SEAT FOR NOBODY",
     "{A} lays a place at the fire every night for {Q}: a cup and a stone to sit on. In the first month it was hope. "
     "By the second it was habit. By the third it's just a seat, and the children sit in it, and {A} lets them."),
    ("*", "", "THE PHOTOGRAPH GIVEN AWAY",
     "This morning {A} took the photograph of {Q} down off the board and gave it to a scout heading east on a long "
     "patrol. \"Keep it,\" {A} said. \"I know the face.\" The scout looked at {A}, then at the picture, and put it in "
     "the breast pocket. Closest {A} has come to letting go. I think the scout understood. I hope so, anyway. It's a "
     "lot to carry for somebody you don't know."),
    ("*", "", "A LETTER READ TO THE FIRE",
     "The search is over, and tonight {A} wrote to {Q}: a long letter, and nowhere to send it. So {A} read it out "
     "loud to the fire, line by line, with the camp listening from the dark. At the end {A} burned it, and the ash "
     "went up toward the roof beam. A small boy asked if {Q} would get it. \"Yes,\" {A} said. \"Some day.\" I'd never "
     "have said that to a child. I'm glad it was {A} who did."),
    ("*", "", "TWO DAYS ON THE ROAD",
     "{A} walked out of camp the other night with a pack and a lantern, and walked back two days later, hollow-eyed, "
     "with nothing. Nobody asked. The cook put a bowl in front of {A}, and the lead put a hand on {A_his} shoulder "
     "for exactly one second, and {A} ate and slept for a day and a night. This morning {A} started mending the "
     "fence. I'd like it noted that we did not lecture. It was hard, but we managed. The fence is nearly done, and "
     "so is the nail supply."),
    ("*", "", "THE FACE IN EVERY CROWD",
     "For months {A} saw {Q}'s face in every crowd. At the well, on the wall, among the new arrivals. It was never "
     "{Q}. A nose, a jaw, a way of standing. Tonight {A} told the camp about it, laughing a bit, and said it makes "
     "{A_him} dizzy."),
    ("*", "", "A GOOSE UNDER ONE ARM",
     "Second month, and {A} has started telling us about {Q}. How {Q} cheated at cards. How {Q} fell in the river "
     "with a goose under one arm. They get better every time. By midwinter the children knew {Q} better than they "
     "know most of the living. {A} says that's a kind of finding. I say {A} has to stop adding geese. It's two geese "
     "now. I counted."),
    ("*", "", "THANK YOU FOR ASKING",
     "Last day of the search. {A} asked the squad lead what {A} has asked every day since autumn: any news? The lead "
     "only shook a head. Not today. And instead of the usual nod {A} said, \"Thank you. For answering me every day.\" "
     "The lead hadn't realised until then that the answering was the news the whole time. Neither had I. We could "
     "have been kinder sooner."),
    ("*", "", "A LAMP IN THE EAST WINDOW",
     "{A} has kept a lamp in the east window every night since autumn, lit at dusk, so {Q} can find us in the dark. "
     "Nobody has said a word about the oil. The camp puts a little by each week, a thimble here, a cupful there, and "
     "nobody will say who pours it into the can. It burned the whole winter. It never brought anyone home. It did "
     "bring half the camp to that window to look, which I suppose is something. I've started putting a bit by "
     "myself. Not enough to show, but my cup is lighter on lamp nights and nobody has noticed."),
]
