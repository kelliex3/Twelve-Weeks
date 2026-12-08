"""Wave-2 clan lore text: grief pools (numb, item, ritual, vow, end.ok, kid)."""
POOLS = {}

# ---------------------------------------------------------------- grief.numb
POOLS["grief.numb"] = [
    # ---- par: A is B's parent
    ("*", "par", "A PINCH, NEVER A SPOON",
     "The stew needed salt tonight. {B} reached for the tin and the hand stopped halfway. {A} always said a pinch, "
     "never a spoon, in that same flat voice, every single time. So {B} put in a pinch. The cook tasted it, nodded, "
     "and went back to the pot without a word. Best thing anybody did all day."),
    ("*", "par", "REMINDERS IN INK",
     "{A} used to write on the back of {B}'s hand whenever {B} was in a hurry: WATER, STRAPS, HOME BY DARK. The last "
     "one is fading after the fourth wash. {B} has stopped washing that hand, and when the cook saw the grey smear "
     "on the ladle a different ladle turned up and nothing was said. That hand is going to need a wash sooner or "
     "later. I've no idea what we do then."),
    ("*", "par", "THE JAR ON THE TOP SHELF",
     "The jar is where {A} always put it, out of reach by design, and {B} had to drag a crate across the floor to "
     "climb up for it. {A} used to fetch it down without being asked, every time, whistling through {A_his} teeth. "
     "{B} sat on the crate with the jar in {B_his} lap and did not open it. Whatever is in it, it's not for me to "
     "say. I wouldn't mind knowing, but I'll wait."),
    ("*", "par", "A BAD HAIRCUT ON THE STEP",
     "{A} cut {B}'s hair every month, and the month was up. {B} tried it alone with a shard of mirror and made a "
     "mess. A scout going by took the shears and evened up the back without a word. Decent cut, but don't tell {B}; "
     "the back still sticks up."),
    ("*", "par", "WHAT THE NEWCOMER ASKED",
     "The newcomer asked, kindly, whether {B}'s family was in camp. {B} looked at the bowl for a while and said that "
     "{B_his} {A_rel} had been. The newcomer went red to the ears and tried to take it back, and {B} said it was all "
     "right, it was a fair question. It was the longest thing {B} said all day. I'd say the newcomer is going to be "
     "fine here."),
    ("W", "par", "THE GAP AT NINE O'CLOCK",
     "Every night at nine {A} keyed the handset twice, click and click, to say the roof post was quiet. Tonight {B} "
     "sat in the radio room and heard the net go still at nine exactly, a gap the length of two clicks. The operator "
     "kept the channel open a full minute past schedule. Nobody gave that order. Nobody is going to give it again "
     "either, I expect. It is just going to happen every night. I stayed on the roof afterwards and listened to the "
     "hiss for a while myself. Funny how you can miss a thing you only ever noticed when it was working. The new "
     "relief will tap twice at nine if {B} wants it, the operator says. I don't think {B} does. It would be the "
     "wrong hands."),
    ("W", "par", "THE DOG AT THE KENNEL GATE",
     "{A}'s dog, a lean brindle, has been lying outside the kennel gate and won't take food from anyone but {B}. {B} "
     "didn't want to be the one. Today {B} sat in the dirt with a tin bowl until the dog ate, and the kennel master "
     "turned a bucket upside down by the fence and left it there for {B} to sit on. So that's settled: the dog's "
     "{B}'s now, whether {B} likes it or not. I've put it on the sheet. The kennel master has put a bowl by the gate "
     "with {B}'s name chalked on it. We'll find out in a week whether the dog agrees to that. The brindle is thin "
     "and I don't like it."),
    ("S", "par", "WHO SAYS THE BLESSING",
     "At the evening meal the loaf goes round and whoever holds it says the blessing. Tonight it should have been "
     "{A}'s turn in the order, so it fell to {B}. {B} held the loaf in both hands for a long time, the whole table "
     "waiting and nobody moving. Then {B} said the words {A} taught {B} when {B} was five, very quietly, every one "
     "in the right place. I have eaten that bread all my life and it never went down so hard. The Elders did not "
     "correct a word of it. When {B} finished, the whole table said the closing together, louder than usual, and the "
     "loaf kept going round. I think that is the whole of what we have: the next person takes the bread. I was "
     "handed it right after, and my hands were not steady either."),
    ("S", "par", "THE KNOT ON THE WHISTLE CORD",
     "{A} tied {B}'s whistle to its cord with a knot nobody else on the island can tie, and the cord frayed on the "
     "second day. {B} sat on the rocks with a bone needle and tried to copy the knot from memory. It took three "
     "attempts and the third held. {B} blew one low note across the water to test it, and the watch on the headland "
     "answered as if nothing had happened. I do not know the knot either. Nobody does. Perhaps {B} has it now."),
    # ---- chi: A is B's child
    ("*", "chi", "NOTCHES ON THE DOORFRAME",
     "The frame of the old bunkroom door has pencil notches climbing it, one for every winter, each with a date and "
     "{A}'s name written in {B}'s hand. {B} stood in front of it today with the stub of pencil and couldn't find an "
     "honest place for the next line. In the end {B} put the pencil in a pocket and kept it there. I'm not touching "
     "the frame either. Not until {B} says."),
    ("*", "chi", "GOOD MORNING TO THE BUNK",
     "{B} said good morning to {A}'s bunk across the aisle, as {B} has every day for years, and then stood still "
     "with the blanket in both fists. Somebody put the kettle on without being asked. Somebody else opened the "
     "shutter only a little."),
    ("*", "chi", "A TOOTH IN A TIN",
     "At the bottom of {B}'s pack, wrapped in a handkerchief, there's a tin, and in the tin a milk tooth gone brown "
     "with age. {B} has carried it through three camps and never told {A}. Tonight {B} finally took it out and sat "
     "holding it, and the cook, who knew all along, put a hot cup beside {B_him} and went away. I only learned about "
     "the tooth tonight myself. Funny what people keep."),
    ("*", "chi", "THE SHOUT ACROSS THE YARD",
     "Somebody across the yard called a child in for supper, one long ragged shout, and {B} had turned round for {A} "
     "before {B_he} knew it. The whole yard looked at {B} and then at its own boots. {B} went into the nearest shed "
     "and stood with {B_his} forehead against the doorpost until the shout came again, fainter, and was only "
     "somebody else's. I stayed outside the shed and kept the others from going in. That's all I could do, and it's "
     "not much."),
    ("*", "chi", "THE WRONG ORDER OF THINGS",
     "The old people at the fire said a parent isn't meant to outlast a child, and {B}, who has just buried {A}, got "
     "up and walked out of the circle. Outside, {B} counted the posts of the fence until the number came out right, "
     "and then counted them again. The sentry on the gate looked the other way and kept looking the other way until "
     "it was light. I want to know who started that talk. It's not a thing to say at a fire with {B} there. The old "
     "people didn't mean any harm. They said what the old always say, and it fell on the wrong ears, that's all. "
     "I've told them to hold it in future when {B} is near."),
    ("W", "chi", "STRUCK OFF THE DUTY SHEET",
     "On the duty sheet in the FOB office {A}'s name was still down for Thursday's mess detail. {B} held the "
     "sergeant's pencil over it and couldn't bring it down. In the end the sergeant took the pencil back, drew one "
     "clean line and wrote \"relieved\" in the margin, as if there'd been a shift to be relieved from. Somebody else "
     "has the mess detail Thursday. I've told them to be quiet about why."),
    ("W", "chi", "THE RED ARMBAND, WASHED",
     "{A}'s red armband came back in a sack with the rest of the gear, and somebody in the quartermaster's store had "
     "washed it. {B} took it up to the stadium roof where the wind comes off the water and held it by one corner "
     "until it dried stiff. It doesn't smell of anything now. {B} sat up there with it until the lights came on "
     "below. I'd like to know who washed it. I'd like to have a word."),
    ("S", "chi", "THE CRADLE SONG",
     "Behind the boat shed {B} was humming the cradle song of the island, the one {B} sang to {A} on a hundred "
     "nights, and an Elder stopped on the path and stood and let it finish. \"The Prophet's light is a long way off "
     "for some of us,\" the Elder said. {B} laughed once, an ugly, grateful sound, and did not stand up. I was "
     "mending a net nearby. I looked at the net and kept quiet."),
    ("S", "chi", "A HAMMER LEFT ON THE BENCH",
     "In the workshop {A}'s hammer is still lying on the bench where it was put down, the handle dark with use. {B} "
     "swept round it for two days and would not move it. On the third the smith set a second bench beside it and "
     "said the tool could wait there as long as it liked. I thought that was well done. The smith does not say much, "
     "and so it is worth something when it comes."),
    # ---- love: A is B's spouse or lover
    ("*", "love", "THE LEFT SIDE OF THE STAIR",
     "{A} always took the left side of the narrow stair, because {B} is clumsy on the right and {A} walked on the "
     "outside to catch any fall. This morning {B} went down on the left, one shoulder to the wall, taking up room "
     "for two. At the bottom a kid stood aside and didn't know why. I'd bet {B} nearly fell twice. Nobody was there "
     "to catch it."),
    ("*", "love", "THE BEGINNINGS OF A LETTER",
     "{B} started a letter to {A} on the back of a ration slip and got as far as the date. Then {B} put the pencil "
     "down and began again at the top, as if the first try might have had a mistake in it. By midnight there was a "
     "heap of beginnings on the floor and not one ending. I swept them up this morning and left them in a pile by "
     "the door, because I wasn't sure it was mine to throw out."),
    ("*", "love", "THE ONE UMBRELLA",
     "We have one umbrella, black, with two ribs gone, and it's always been {A} and {B} under it. The rain came "
     "today and {B} held it over {B_his} own head and the wide space beside, and walked slowly so as not to leave "
     "anyone behind."),
    ("*", "love", "A THREAD ROUND THE FINGER",
     "A year ago {A} and {B} tied matching loops of red thread round the same finger and never spoke of it. {B}'s is "
     "grey now, frayed at the knot. All through the long watch {B} turned it with a thumb, and when the thread "
     "finally parted in the grey light {B} caught the two ends and tied them again. I saw it from the post. Not my "
     "business, but I hope the knot holds."),
    ("*", "love", "PINE SOAP",
     "A scout came back from the market with a cake of pine soap, the kind {A} used, and for one second the whole "
     "room smelled of {A}, before the draught carried it away. {B} walked out. The scout stood there holding the "
     "soap and not knowing what to do with it, until the cook took it and put it in the cupboard. Someone should "
     "have warned the scout. Nobody could have known. That's the trouble with soap. I've since had a word with the "
     "scout, who is miserable about it, and a word with the cook about where the soap is kept, and a third with "
     "myself about why I didn't smell it first."),
    ("W", "love", "ONE EARPIECE",
     "{A} and {B} shared a radio on watch for years, one earpiece each with a cord between. The cord is coiled in "
     "{B_his} kit now with its second earpiece. Tonight on the roof {B} wore only one and let the other swing, and "
     "kept the volume low. I asked why and {B} said in case somebody on the net spoke the way {A} did. Nobody on the "
     "net talks like {A}. I didn't say so. Our radio is the one thing in camp that never goes quiet, so it's a hard "
     "place for a person to grieve. I've offered {B} a day off the roof. {B} said no, and that the quiet is worse. "
     "Fair enough. I'll put the other earpiece on the hook by the set so it's there if wanted, and it can stay "
     "there."),
    ("W", "love", "THE PASS ON THE NOTICE BOARD",
     "{B} took the leave pass off the notice board today, the one {A} and {B} put in for: three days at the river "
     "cabin, both names on it. {B} folded it small and told {A}'s empty bunk that {A} would see that river yet. I "
     "let that stand."),
    ("S", "love", "A CORD AT THE WRIST",
     "{A} braided a cord for {B}'s wrist at the last full moon, in the pattern of the island's tide knot, and {B} "
     "still wears it. The Elders say a cord cut away lets the soul go free and a cord kept binds it. {B} said "
     "nothing to them and tied a second knot above the first. I won't take that up with {B}. It is not for me to say "
     "which way is right, and the Elders did not forbid it."),
    ("S", "love", "THE SKIFF ON THE SHINGLE",
     "The little skiff {A} and {B} patched together out of salvage is lying on the shingle with its oars shipped, "
     "and every evening the tide comes up round it and tries to float it off. Every evening {B} stands in the "
     "shallows with a hand on the gunwale and holds it down until the water turns. The fishers offered to haul it "
     "higher up the beach. {B} said no. We have stopped offering, and I have started bringing {B} a dry cloak."),
    # ---- sib: A is B's sibling
    ("*", "sib", "THE JACKET NEVER BORROWED",
     "For ten years {B} refused to borrow {A}'s jacket, on principle, because of the smell. This morning {B} put it "
     "on. It still smells of woodsmoke and old canvas and {A}, and now {B} can't take it off. It's been to the "
     "table, the well and bed. I've said nothing. Not one of us has, and the jacket needs washing about as badly as "
     "any garment I've seen."),
    ("*", "sib", "AN ARGUMENT WITH A CHAIR",
     "Over whose turn it was to wash the pans, {B} ended up quarrelling with {A}'s empty chair, loud and unfair. The "
     "kitchen went silent. The cook said calmly it had been {B}'s turn, and {B} laughed until it stopped being "
     "laughter. The pans got done."),
    ("*", "sib", "THE SAME NOSE",
     "A newcomer looked across the table at {B} and said kindly that {B} had a familiar face, someone from the road "
     "maybe. \"I know,\" said {B}, and put down the spoon and turned that face to the wall. Everybody at the table "
     "knew where the likeness had been seen first. It was on {A}. Not one of us explained it to the newcomer, and I "
     "feel I should have."),
    ("*", "sib", "NINETY STEPS",
     "{A} and {B} grew up counting every stair they climbed. Today {B} went up the water tower counting all ninety, "
     "because somebody had to say the numbers. The sentry at the top counted the last two under {B_his} breath so it "
     "came out even."),
    ("W", "sib", "A SCOPE SET FOR ANOTHER EYE",
     "{A}'s scope was zeroed for {A_his} eye, with a notch of tape on the dial, and {B} lay behind the rifle on the "
     "roof and couldn't make it right. Every correction drifted a hair off. Hours of it. In the end {B} left the "
     "tape where it was and learned to see the way {A} saw, a little to the left. I checked the group on the target "
     "afterwards. Tighter than it's been since spring. I think that's the whole of it: you can borrow a rifle but "
     "not an eye. {B} would never say that, and I'd never say it to {B}'s face, but it's the sort of thing that "
     "seems worth writing down."),
    ("W", "sib", "THE DOG AND THE EMPTY FLANK",
     "The patrol dog keeps stopping at the spot on the right of the line where {A} always walked, and sitting down "
     "to wait. {B} pulled the lead twice and gave up. After a minute the whole squad had stopped too. I logged it as "
     "\"dog\"."),
    ("W", "sib", "THE STRIPES ON THE COLLAR",
     "{A} made corporal a month before {B}, and {B} has never let that go. Today the sergeant handed over the little "
     "cloth stripes from {A}'s collar, still sewn to a scrap of shirt, and {B} turned them in the lamplight. \"First "
     "and fair,\" said {B}, and the sergeant looked hard at the floor. I was there. I've never seen the sergeant lose "
     "a staring contest with a wall before."),
    ("S", "sib", "THREE SHORT AND A LONG",
     "{A} and {B} had a call of their own, three short and a long, since they were small. Nobody else on the island "
     "ever used it. Tonight {B} went out on the cliff path and whistled it once into the wind, and a gull answered "
     "somewhere down the rocks, which was the wrong answer, and {B} sat down on the stones. I went after {B} with a "
     "blanket. We said the evening words together. {B} is not angry yet, but the Elders say anger comes after, and "
     "I'd rather it came when the rest of us are close by."),
    ("S", "sib", "A LOCK OF HAIR",
     "The Elders let {B} cut one lock from {A}'s head before the prayers, and {B} wound it twice round a finger and "
     "knotted it. Born a year apart, those two, and {B} had always assumed the order would run the other way. {B} "
     "said so to the Elder, and the Elder, to my surprise and I think {B}'s, agreed. It is not for us to know the "
     "order of things, but I have been thinking about it all day."),
    # ---- fri: A is B's old friend
    ("*", "fri", "THE NONSENSE WORD",
     "{A} and {B} had a nonsense word they used to mutter at checkpoint gates to make each other laugh while the "
     "soldiers searched them. Today at our gate {B} said it quietly. \"It means we're nearly through,\" {B} told the "
     "guard, who let it stand."),
    ("*", "fri", "TWO HANDWRITINGS ON A MAP",
     "The camp's road map has {A}'s notes in green and {B}'s in black, an argument that ran for years. One green "
     "note is wrong and {B} could fix it in a moment, and doesn't. Some arguments are the only company left. Nobody "
     "touch that map."),
    ("*", "fri", "THE DAY THEY MET, TOLD AGAIN",
     "{B} told the story of the day {B} and {A} met to a roomful of people who'd all heard it before, because they "
     "asked. A trader's cart, a blistered foot, an apple, a lie about the apple. Nobody laughed in the right places "
     "but they all stayed to the end. Tonight they asked for it again and I think they'll keep asking. I never knew "
     "{A} well enough to say whether the apple lie was true. It sounds true."),
    ("*", "fri", "THE ONE THAT GOT AWAY",
     "{B} caught {B_himself} making up a good lie about a fish that got away, and turned to tell it to {A}. Then {B} "
     "had to stand there with the whole lie in {B_his} mouth. For the record, there was no fish."),
    ("W", "fri", "A GAP IN THE BUDDY LINE",
     "In the FOB every recruit pairs off at the mess door, buddy and buddy, two by two. This morning {B} stood at "
     "the end of the line and the sergeant, who knew, didn't bark. The line shuffled forward. Beside {B} there was a "
     "space the width of {A}, and nobody stepped into it. We're going to have to put someone there soon enough. Not "
     "yet. The sergeant agrees with me, and that's not nothing."),
    ("W", "fri", "WINTER'S BINOCULARS",
     "The binoculars belonged to both of them by a rule they made over cards: {B} has them in winter, {A} in summer. "
     "It is winter. {B} handed them in to the rack, took them out again, and spent a long time on the roof glassing "
     "the broken hills after the shift ended. Rules are rules. I'll leave the rack unlocked, the whole winter, in "
     "case."),
    ("S", "fri", "A PRAYER FOR A DOUBTER",
     "{A} doubted aloud now and then, and the Elders forgave it every time. At evening prayer {B} brought that doubt "
     "forward on {A}'s behalf, plainly, in front of everyone, and the Elder did not rebuke it. Some prayers, the "
     "Elder said later, are better for their questions. I confess I was afraid for {B} when the words were spoken, "
     "and I am glad to have been wrong."),
    ("S", "fri", "TWO NOTES FROM THE DARK",
     "On the night watch {B} blew the two-note whistle of friends, the one that means I am awake and you are not "
     "alone. Nothing answered out of the dark. The watch beside {B} blew it back in {A}'s place, and so did every "
     "watch after."),
    ("S", "fri", "THE PAIR OF SHELLS",
     "In a crack in the sea wall {B} found two small shells that {A} and {B} picked up years ago and forgot. At the "
     "next low tide {B} went down and gave one to the water. I asked which one. {B} said it didn't matter. I think "
     "it did."),
]

# ---------------------------------------------------------------- grief.item
POOLS["grief.item"] = [
    ("*", "", "THE SENTRY LOWERED A HAND",
     "At the gate the sentry held a hand out for {A_item}, as the rules say, and {B} didn't move. The sentry lowered "
     "the hand and waved {B} through. That's a breach, and I'm writing it down as a kindness."),
    ("*", "", "WRAPPED IN A SHIRT",
     "{B} wrapped {A_item} in a shirt {A} left hanging on the line, tied the bundle with cord, and packed it at the "
     "bottom of the bag under the spare socks. On every raid since, {B} checks the bundle at the same fence post, "
     "the way you check on a sleeping child. The shirt never comes out. It's been washed twice, and I'm not sure {B} "
     "noticed."),
    ("*", "", "THE ROW OF SMALL HANDS",
     "At supper {B} laid {A_item} on the table and the children measured it with their hands, one by one. \"Bigger "
     "than mine,\" said the smallest. \"It was,\" said {B}. Nobody said anything else."),
    ("*", "", "THE GIFT TABLE BEFORE THE SNOW",
     "Before the first snow each household lays one thing on the long table for the common good, and tonight {B} "
     "stood up, set {A_item} down in front of the whole room, and sat. For a breath nobody spoke. The cook took it "
     "in both hands. By morning it was back on {B}'s bunk with a bowl of oats next to it. That's what the table is "
     "for: it tells you what you're allowed to keep."),
    ("*", "", "A POCKET SEWN TO FIT",
     "{B} sewed a pocket into the lining of a coat just for {A_item}, small fine stitches by lamplight, and it came "
     "out too small and had to be unpicked and sewn again. Three evenings in all. {B} wore the coat to the table "
     "tonight with a hand pressed flat over the place, in plain sight, and no one asked. I wanted to ask. I'm glad I "
     "didn't."),
    ("*", "", "WHAT THE DOG DRAGGED OUT",
     "Three weeks after, the camp dog hauled {A_item} out from under a bunk, slobbered and proud, and dropped it at "
     "{B}'s boots. {B} wiped it on a sleeve and couldn't decide whether to be angry at the dog or kneel to it. The "
     "dog sat down and waited to be told what it had done right. Good dog. Somebody give it a bone, and somebody "
     "else find out who kicked that thing under the bunk."),
    ("*", "", "LENT FOR ONE NIGHT",
     "A scout on night watch asked to borrow {A_item}. {B} said no so fast that both of them jumped. At dusk {B} "
     "climbed the watch post and held it out anyway, with a hot drink in the other hand. It came back with soot on "
     "it. Fine."),
    ("*", "", "THE KNOCKING AT NIGHT",
     "That knocking in the hut is {A_item} against the bunk frame whenever {B} turns over. {B} wrapped it in rag and "
     "now it's silent and {B} still can't sleep. Says the quiet is worse. Nobody has complained."),
    ("*", "", "THE DENT FOR A THUMB",
     "{B} has been studying the places where {A_item} is worn through: the pale patch, the rubbed edge, the dent "
     "where a thumb always rested. It's a map of {A}'s hands. {B} started holding it so the thumb falls in the dent, "
     "and by now the dent has learned to fit another thumb. I didn't think things did that. Apparently they do."),
    ("*", "", "A COPY, AND WHY NOT",
     "The smith offered to forge a copy of {A_item}, true to every scratch, so the original could stay safe in the "
     "bunk. {B} thought about it for a day. Then said no, and carried the original out on the next raid, scratches "
     "and all. The point was never that it should be safe, {B} told the smith. The smith took that better than I "
     "would have. I've seen the smith's copies. They're good. It still wouldn't have been the same."),
    ("*", "", "A STRANGER ASKS THE STORY",
     "A traveller with a bad cough noticed {A_item} on {B}'s belt and asked for the story. {B} told it out loud for "
     "the first time, badly, in the wrong order. The traveller said only that it was a good thing to have been "
     "given, and went on down the road coughing. {B} stood in the dust a long while. I wondered if {B} could say it "
     "at all. Now we know."),
    ("*", "", "A WEEK IN THE DRAWER",
     "{B} kept {A_item} in a drawer for a week and seemed lighter. On the eighth day {B} opened the drawer, only to "
     "check, and sat on the floor beside it half the evening. Don't tell {B} I saw."),
    ("*", "", "GREEN STRING FROM THE NET BASKET",
     "{B} tied a loop of string through {A_item} so it can hang round {B_his} neck and never get dropped again. It's "
     "the green kind from the net-mender's basket, and the net-mender, noticing, handed over a longer length without "
     "being asked, along with a lot of sharp advice about knots. {B} didn't take the advice. It'll slip, I'd bet. "
     "We'll see."),
    ("*", "", "LIKE STEALING",
     "The first day {B} used {A_item} for its proper work it felt like stealing, the second day like borrowing, and "
     "by the end of the week like nothing at all, which was the worst of the three. {B} sat up that night until the "
     "feeling came back, the way you press a bruise to see if it still hurts. I told {B} to go to sleep. Of course "
     "that didn't work."),
    ("*", "", "NOT JUNK",
     "A boy from the lower huts called {A_item} junk, loudly, in front of the gate guard, and {B} had the boy by the "
     "collar before the word was finished. The guard peeled {B}'s fingers off one at a time. \"The boy didn't know,\" "
     "said the guard. \"Nobody knows,\" said {B}. \"Tell them.\" I'm going to. At the next meeting, whether {B} likes it "
     "or not."),
    ("*", "", "STITCHED SHUT, CUT OPEN",
     "All through this wet month {B} has kept {A_item} in a wrapping of oilcloth, stitched shut against the damp. "
     "Every morning {B} cuts the stitches to have a look at it, and every night stitches it up again. Of course the "
     "oilcloth gave at the seams in the end. The cook owns that oilcloth and says it was used in a good cause, which "
     "is more generous than I'd have been about my cloth. I'm going to find {B} a proper tin before the next rain."),
    ("*", "", "THE CARVER'S COPY",
     "{B} asked the carver for a copy of {A_item} in wood, small enough to hang on a nail by the door, and stood "
     "over the work for two evenings, correcting it. \"The notch is wrong,\" said {B}. The carver cut it again. "
     "Tonight {B} said it was right and took it away. The nail by the door isn't bare any more, and I like it there. "
     "Everyone who comes in sees it."),
    ("*", "", "OUT OF THE DRYING SHED",
     "The drying shed caught fire today and {B} ran in through the smoke for the bunk with a wet cloth over {B_his} "
     "mouth. {B} came out coughing, with {A_item} under one arm and the hair scorched on one side, then sat in the "
     "yard laughing and crying while the bucket line carried on behind. The shed's gone. What {B} went in for came "
     "out fine. Don't ever do that again, {B}, you idiot. The smoke still hangs over the yard. We lost half the "
     "dried fish and every rack, which is a lean week gone. {B} is on shed duty to rebuild it, and asked for it."),
    ("*", "", "LEFT ON THE BUNK FOR A DAY",
     "{B} left {A_item} on the bunk for one raid to see if the work would be easier without it. It wasn't. Halfway "
     "through, {B} stopped on a stairwell with a hand on the empty place. Next day {B} carried it again."),
    ("*", "", "WHAT IT IS FOR",
     "\"What is it for?\" a child asked, pointing at {A_item}. {B} said a lot of things, and mostly now remembering "
     "{A}. The child said that was a lot for one thing. {B} agreed."),
    ("*", "", "THE WEIGHT ON THE CHEST",
     "{B} balances {A_item} on {B_his} chest in the dark to feel it rise and fall with the breathing. The doctor "
     "says that's the whole prescription, and prescribed it again. Nightly, apparently."),
    ("*", "", "A STRIP OF RED CLOTH",
     "On a shelf {A_item} looks like any other thing in camp, and that was the hard part: it could be anybody's. So "
     "{B} tied a strip of red cloth round it, so that anyone who picks it up asks whose it is. People ask. {B} tells "
     "them, every time, from the beginning. I've heard the story five times now. It never comes out the same, and "
     "that's the point."),
    ("*", "", "A ROUND OF THE WALL AT DUSK",
     "At dusk {B} carried {A_item} on a slow walk around the camp wall, past the gate, the well, the garden and the "
     "dog run, the way {A} used to, stopping at each for the length of a breath. The sentry on the wall took it for "
     "an inspection. Then the sentry understood and stood to attention anyway. I saluted too, from the kitchen door, "
     "which no one saw."),
    # ---- W
    ("W", "", "RELEASED TO BEARER",
     "The armoury sergeant tagged {A_item} for the dead-effects locker and filled in the form, as regulations "
     "require. {B} read it upside down, found the line for next owner, and stood there until the sergeant crossed "
     "out the locker number and wrote \"released to bearer.\" Isaac never saw the form. If Isaac asks, I know nothing, "
     "and neither does the sergeant. The ledger is the sergeant's business anyway, so I'll copy it into the log as "
     "\"transferred\" and leave it at that."),
    ("W", "", "AN EXTRA ITEM IN THE LOCKER",
     "The captain went down the lockers this morning and found {A_item} in {B}'s, sitting in among the regulation "
     "kit. Not regulation. The captain picked it up, turned it over, put it back, squared it with one finger and "
     "moved on to the next locker without writing a thing. That one was a mess and got told so, at length. I was "
     "standing right there and I'd say {B} just got let off the hook, and knows it."),
    ("W", "", "WHAT THE SQUAD LEFT",
     "{B} was told to lay out {A}'s effects for the squad to take what they needed, which is custom at the FOB, and "
     "the whole squad filed past and took socks and ammunition and a tin of peaches. Nobody touched {A_item}. They "
     "went round it as if it were a sleeping animal, and {B} put it in a pocket when the last had gone. I took the "
     "peaches. I'm not proud of it."),
    ("W", "", "THE GUARD IN THE TUNNEL",
     "The guard on the stadium tunnel spotted {A_item} on {B}'s hip during the night rota and asked where it came "
     "from. \"It was {A}'s,\" {B} said. The guard knew {A} and gave a crooked salute, nothing regulation about it. "
     "Since then the guard checks for it every night when {B} comes through and nods. Small thing. I think it "
     "matters to {B} more than the formal condolences did."),
    ("W", "", "ONE IN EACH HAND",
     "{B} sat the roof post with the handset in one hand and {A_item} in the other. The relief found {B} asleep "
     "sitting up, both hands still closed. I'd have woken {B} gently. The relief didn't, and has been told."),
    ("W", "", "THE KENNEL MASTER'S TEST",
     "The kennel master says a dog never forgets a smell, so {B} let {A_his} old dog sniff {A_item}. The dog looked "
     "up at {B}, sighed, and lay down with its chin on {B_his} boot. Small mercy. {B} took it."),
    ("W", "", "SIGNED FOR IN BLOCK CAPITALS",
     "{B} signed the effects ledger for {A_item} in block capitals at the foot of a page full of the dead, under a "
     "column headed RECEIVED. It was the only column {B} could stand to write in. The clerk stamped it, WLF and a "
     "date, and for once didn't hurry the stamp off the page. Fair. That's one entry I wouldn't want rushed either."),
    ("W", "", "WHAT THE NEW SERGEANT SAID",
     "The new sergeant, trying to be hard, told {B} that sentiment kills more soldiers than it ever keeps alive. {B} "
     "put {A_item} on the table between them. \"Then take it,\" said {B}. The sergeant looked at it, then at {B}, and "
     "found there was nothing hard left to say, and said so. Good for the sergeant. I was ready to dislike that one."),
    ("W", "", "READING THE OLD THING IN DAYLIGHT",
     "{B} took {A_item} up the high stadium steps at noon, where the light is clean, and held it to the sun to read "
     "what the years have done to it. The scratch from the fence at the river. The gum of old tape. A tooth mark "
     "from some training dog. That's {A}'s whole history in the FOB, in one object, and {B} went through it the way "
     "the clerks go through a ledger, line by line, not skipping any. I sat two steps below and kept quiet. It took "
     "most of an hour. The crack down the middle is new. I couldn't tell you when that happened, only that it wasn't "
     "there when {A} had it, and {B} found it before I did, and said nothing."),
    ("W", "", "A POCKET IN THE SLEEVE",
     "{B} had the tailor sew a pocket into the left sleeve of the uniform, high up by the shoulder where nobody "
     "would think to look, just for {A_item}. The tailor did it for nothing and added a flap and a button. \"In case "
     "of rain,\" the tailor said, and bit off the thread. Regulations say no pockets there. I'm not going to mention "
     "it."),
    ("W", "", "THE BARREL FIRE IN THE YARD",
     "On cold nights the FOB keeps a barrel fire going in the yard, and {B} stands by it turning {A_item} slowly in "
     "both hands in the heat, the way {A} used to. Nobody asks for a light. The fire pops and the ash climbs. A "
     "corporal laid a plank beside the barrel for {B} to sit on and went away. I'll see the corporal gets an extra "
     "ration."),
    # ---- S
    ("S", "", "ALLOWED, IF PUT TO USE",
     "The Elders ruled that a keepsake is allowed as long as it's put to use and not hoarded in a bunk. So {B} took "
     "{A_item} back to the work it always did, awkward and slow, with the whole shore politely looking elsewhere. By "
     "evening the net-menders had stopped looking elsewhere and one of them showed {B} a better grip. A sensible "
     "ruling. I wish the Elders were as sensible about the salt ration."),
    ("S", "", "SEWN INTO SAILCLOTH",
     "{B} sewed {A_item} into a square of old sailcloth with the tide-line stitch we keep for sacred things, and "
     "hung it on a peg above the bunk. The stitches are crooked and the cloth smells of salt and tar. Every evening "
     "at the end of prayers {B} touches the peg with two fingers. The Elders have let it be. Her Light knows what it "
     "is."),
    ("S", "", "THE SHORE BLESSED IT",
     "{B} whistled the island's short blessing over {A_item}, three notes down, three notes up, holding it out at "
     "arm's length like a lamp. A child on the beach whistled it back, thin and off key, and then three more. By the "
     "third round the whole shore was blessing the thing and nobody had asked them to. I joined in. Her Light has no "
     "objection to off key."),
    ("S", "", "ON THE CHAPEL STEP OVERNIGHT",
     "{B} left {A_item} on the chapel step overnight so that Her Light could look at it. In the morning there was "
     "dew on it, and a moth. \"Her Light doesn't mind,\" said the Elder with the reed broom, and swept round it."),
    ("S", "", "A CORD UNDER THE SHIRT",
     "{B} wears {A_item} on a cord under the shirt, against the skin, the way the faithful carry the Prophet's "
     "words. When {B} knelt to pray it swung forward and tapped the ground, once, twice, as if it wanted to come in. "
     "{B} didn't tuck it away again. The Prophet would understand, I think, and I don't believe the Elders will "
     "mind."),
    ("S", "", "NOT IN THE SKIFF",
     "{B} nearly put the supply skiff over this morning, standing up in the swell to look at {A_item}. The Elder at "
     "the tiller said a word that is not in the Prophet's teaching, and I will leave it unwritten. {B} sat down at "
     "once. The Elder spoke no more all the way across, and at the landing said only that there are things you keep "
     "in your pocket when you are in a boat. A fair rebuke. I would have shouted for longer."),
    ("S", "", "WHAT THE KNOT-TELLER READ",
     "The old knot-teller, who can read a life in the cord at a person's belt, took {A_item} in both hands and said "
     "it was heavier than any cord and a better teller. \"It has been in a lot of weather with somebody good,\" the "
     "knot-teller said, gave it back, and refused the bread {B} offered. {B} was hurt by that. So was I, on {B}'s "
     "behalf."),
    ("S", "", "SAND AND SEAL FAT",
     "Salt gets into everything on the island, and by spring {A_item} was spotted green and white at every corner. "
     "{B} scrubbed it with sand and seal fat for a week and watched the spots come back. At last the net-mender said "
     "the sea takes what the sea wants. {B} had no answer but to keep scrubbing. I took a turn myself yesterday. "
     "It's good quiet work, and it doesn't finish."),
    ("S", "", "THE TEACHER'S ANSWER",
     "At the morning school a child asked what the Prophet would say about carrying a dead person's things. The "
     "teacher said, honestly, that the Prophet kept a button from every life lost on the road, and was wise to. {B} "
     "was at the back with {A_item} in a pocket and slipped out, but came back for the evening lesson. I never heard "
     "that story about the buttons, but I'm not going to correct the teacher."),
    ("S", "", "THE STORY GROWS",
     "{B} tells the little ones the story of {A_item} on the dark evenings, and it grows every time. Last night "
     "there was a whale as big as the island. {B} corrects none of it, and says a story carries more than a pocket "
     "can."),
    ("S", "", "A NOOK UNDER THE THWART",
     "{B} has made a place for {A_item} in the old boat. Two planks meet under the thwart, and {B} cut a shallow "
     "nook there and lined it with dried moss. Now {B} touches the plank above it at every launch and every landing, "
     "and the crew have started doing the same. Nobody has asked why. I think they all know, and would rather not be "
     "told. I touched it this morning too and said a short prayer for {A}."),
]

# ---------------------------------------------------------------- grief.ritual
POOLS["grief.ritual"] = [
    ("*", "", "THE LOAF WITH A NAME",
     "The cook scratched {A}'s name into tonight's loaf with a nail and we passed it round, eating standing. {B} got "
     "the heel. The cook had saved it for {B} and watched until it was gone."),
    ("*", "", "A HAND DEALT FACE DOWN",
     "The card table dealt {A} in for one more hand, face down. Each turn a different player took {A}'s cards and "
     "played them the way {A} would have: badly, with great confidence. And the hand won. Nobody is suggesting it "
     "was fixed, though I'd like to see the deck."),
    ("*", "", "A ROW NOBODY WEEDS",
     "{A} left a twist of paper in a coat pocket with seeds in it and no label. We put them in at the end of the "
     "garden, in a row nobody else is allowed to weed, and waited to see what would come up. Beans. We decided that "
     "was the right answer. {B} does the weeding and nobody argues. First pick is not till late summer, and I intend "
     "to be there for it. The plan is to let the beans run up the fence and see what the pods look like. If they are "
     "anything like what {A} grew back home, they will be small and stringy and wonderful. I'm saving a pocketful of "
     "seed, in case the garden is ever somewhere else. You never know in this camp, and it is best to keep something "
     "to plant."),
    ("*", "", "THE SHUTTER PROPPED OPEN",
     "Every evening somebody props {A}'s old window shutter open a hand's width, like {A} always did for the night "
     "air, and every morning somebody closes it. Nobody arranged this. When the shutter-keeper finally asked who was "
     "doing it, no one could say, so it just goes on being done."),
    ("*", "", "THE RUDE RHYME STAYS",
     "{A}'s rude rhyme about the quartermaster is staying on the latrine door. The quartermaster's own ruling. "
     "Repainted, with a border. {B} read it for a long minute, nearly smiling."),
    ("*", "", "A BIRTHDAY WE CHOSE",
     "Nobody knew the day {A} was born, so we chose the first morning the sun reaches the yard. Dried-apple pie, and "
     "a song none of us knew the words to. {B} ate the biggest slice, on the cook's orders."),
    ("*", "", "TEN PAST FOUR",
     "{A}'s wristwatch stopped at ten past four on the afternoon of the raid, and nobody will wind it. It hangs on a "
     "nail by the common-room door. A newcomer said the thing was wrong, and the cook said that for one hour of the "
     "day it was exactly right."),
    ("*", "", "THE FIRST CUP TO THE GATEPOST",
     "The first cup of every brew goes on the ground by the gatepost for {A}, and the second one we drink. A weed "
     "has come up there. {B} waters it. It flowered today, yellow. It is ridiculous and I am glad of it."),
    ("*", "", "A DAY OF {A}'S CHORES",
     "Once a month we're going to do {A}'s chores for a day, every one, and we tried the first today. We did them "
     "badly. The well bucket came up half full, the lamps burned smoky, the dog got fed twice. Nobody could work out "
     "how {A} finished it all so fast. By evening we understood how much had been done unseen, and we said so, at "
     "length, to the cold stove. We'll do it again next month. I have already put my name down for the lamps, and I "
     "will do them right this time, because I was shown how by watching {A} for two years and was too proud to ask. "
     "That is a thing I regret, and I am saying it here so that I stop."),
    ("*", "", "CUTTINGS FROM {A}'S SILL",
     "The green plant on {A}'s windowsill put out a shoot, and the cook cut it. Then every household took a cutting "
     "in a jam jar and set it on a sill. There's hardly a corner of camp now without some small stubborn green thing "
     "in it. I water ours twice a week and I'm not even fond of plants."),
    ("*", "", "THE RUNT AND THE NAME",
     "The runt of the cat's litter got {A}'s name and answered to it at once. It sleeps in a boot and has the best "
     "place by the stove. We say the name gently now, the way you do to an animal, and it works better than I "
     "expected."),
    ("*", "", "A STORY, ONE SENTENCE EACH",
     "Third night, and each person at the fire told one piece of a story about {A}, a sentence each, going round. "
     "The sentences did not agree. A fish that grew every year. A boot lost in a river. Both can't be true, and "
     "everyone knew it, and nobody minded. When it came to {B} the circle went quiet, and {B} told only the last "
     "piece, which was the true one. That's the whole of it: a record of someone that no one person owns. I added "
     "mine, which was about {A} snoring through a thunderstorm, and I think it was the one that made the fire laugh "
     "the hardest. The cook says we'll do it again at midwinter."),
    ("*", "", "FOUR BRICKS AND A PLANK",
     "There is a bootprint of {A}'s in the dried mud by the well, a notch in the heel. Somebody laid four bricks "
     "round it and a plank over. The children go round it now like a sleeping person. So do I."),
    ("*", "", "WALKING THE POSTS",
     "At dawn the whole camp walked the perimeter once, in a line, slow and silent, past each post and gate and "
     "corner where {A} stood watch. At the last corner {B} stopped and the line stopped behind. Nobody pushed. The "
     "dead field beyond the wire was empty. I think we'll do this every season, and I'd like it written down that I "
     "suggested it."),
    ("*", "", "WHAT {A} SHOUTED UP THE STAIRS",
     "Every morning now the camp-keeper calls out what {A} used to shout up the stairs at first light, word for word "
     "in a flat voice, and the bunkhouse groans the way it always did. It's not a prayer. It does the same work as "
     "one, and the keeper has no plans to stop."),
    ("*", "", "RIBBON AND SWEETS",
     "At the trading day each household traded a handful, and {A}'s share was set aside in a jar to be spent in "
     "spring on something small and silly for the children: ribbon, a tin whistle, a bag of boiled sweets. We won't "
     "say whose gift it is. They'll know."),
    ("*", "", "CHALK STARS",
     "Somebody climbed up with a nub of chalk and drew a star on the rafters over {A}'s bunk. Now every bunk in the "
     "row has one, a star for each person we lost, and the ceiling looks like a clear night. The children lie on "
     "their backs and count. There are more than there should be."),
    # ---- W
    ("W", "", "NAMES ON THE SCOREBOARD",
     "The clerks chalked {A}'s name on the old scoreboard today, at the head of a new column. {B} held the ladder. I "
     "do not like that we needed a new column."),
    ("W", "", "THE RED SEAT IN ROW TWELVE",
     "Every red seat in the lower stands is one of our dead. {A}'s is row twelve, ninth from the aisle. {B} brought "
     "a cushion, which is against the rules, and the rule-keeper found something very interesting in the sky."),
    ("W", "", "A TRAY AT THE HEAD OF THE TABLE",
     "We set a full tray at the head of the squad's table tonight and left it. A stray from the kennels ate it at "
     "midnight and nobody drove the dog off. \"It will go to someone,\" the cook said, and put the tray out again the "
     "next night. Fine by me. Rations being what they are, I'd rather a dog ate it than it sat there."),
    ("W", "", "THE GAP IN THE LINE",
     "At morning formation the line closed up over the space where {A} used to stand. On the sergeant's order the "
     "squad opened it again, a pace wide, and stood eyes front across it for the whole inspection. That's a week "
     "now. Nobody complains. Our line has never been tidier, and the gap is the best-kept part of it."),
    ("W", "", "RED OVER THE ROOFTOPS",
     "At midnight on the third night a flare went up from the stadium roof, red, for {A}, and hung over the rooftops "
     "a full minute. Isaac does not allow waste as a rule. The QM signed it out as training. Everyone knows that, "
     "and I'd bet Isaac does too."),
    ("W", "", "THE KENNELS LET OUT",
     "The dogs were let out at dusk, as the FOB does for its dead, and the whole pack howled for {A}. Ugly, honest "
     "noise. {B} stood in it up to the knees and said afterwards it was a relief. It was for me too."),
    ("W", "", "A CASING FOR {A}",
     "The squad hung one spent casing on the perimeter fence for {A}, a brass loop on a twist of wire. When the wind "
     "gets up, the casings along that stretch chime together. It's the only music the FOB allows after curfew, and I "
     "notice the sergeant hasn't once told them to take it down."),
    ("W", "", "{A}'S WALK",
     "The north patrol route is {A}'s Walk on the duty board now, in marker pen, and by next day the name had stuck "
     "on the net. \"Patrol on {A}'s Walk, all quiet,\" says the operator, every call, a dozen times a night. I thought "
     "it'd get tiresome. It hasn't."),
    ("W", "", "THE LAST PACK IN THE STORES",
     "The sergeant opened the last pack of cigarettes in the FOB stores for {A}. We each lit one and let it burn "
     "down unsmoked in the dark yard, a row of red coals. Nobody coughed."),
    # ---- S
    ("S", "", "A WHITE SHELL FOR {A}",
     "We keep a white shell on the long house ledge for each of the dead, and {A}'s is the new one by the corner. "
     "{B} polished it every morning until the Elders pointed out it was white to begin with. That evening the Elders "
     "themselves moved it a little nearer the light. Not one of them said why. I think we all know why."),
    ("S", "", "{A}'S NAME TO THE TIDE",
     "At the turn of the tide we stood in the shallows and said {A}'s name to the water. When it came to {B} the "
     "water was at the knee, and {B} said it loud. I could not get mine above a whisper."),
    ("S", "", "A STONE FOR EVERY YEAR",
     "A stone for every year {A} lived went onto the cairn on the headland, carried up by whoever knew {A}. It took "
     "all day. The old brought small ones and the young ran up with big ones. By dusk the cairn stood higher than a "
     "person, and the wind has to go round it now. I carried three. I'd have carried more if there were more years."),
    ("S", "", "THE ANSWER AT ROLL",
     "At dawn roll the watch whistled each name, and whistled {A}'s too. In the silence after, the whole shore "
     "whistled back the answer the dead cannot give, together, softly, once. The Elder said it is not in the "
     "teaching. We did it again the next morning, and the Elder did not stop us."),
    ("S", "", "CRUMBS AT THE ROOT OF THE TREE",
     "At the evening meal each of us broke a crumb from the loaf and set it aside for {A}, and afterwards the crumbs "
     "went into the earth at the foot of the Prophet's tree. A small dark handful. The birds will get most of it. "
     "The Elders say that is right, that nothing given in love is wasted, and I believe them, though I would have "
     "liked it to be more bread. I had a bad moment holding mine. It was a good crust, a heel, the kind I'd keep for "
     "myself, and I thought: what a waste. Then I thought what {A} would have said about that, and I put it down "
     "without another word. The roots will take it. They always have, and every year the tree is a bit greener."),
    ("S", "", "ONE NOTE FROM THE BUOY BELL",
     "The old buoy bell was rung for {A}, a single note out over the black water on the quarter hour all night, in "
     "shifts. {B} took the hour before dawn. Elder says it carries a long way. I believe it. Folk on the far shore "
     "will have heard."),
    ("S", "", "A HANDSBREADTH OF CLOTH",
     "The weavers wove {A}'s colours into the long cloth today, a handsbreadth of red-brown and grey in the pattern "
     "of the hills. {B} was allowed to draw the last thread tight. Her Light keep that thread."),
    ("S", "", "LISTENING FOR {A}",
     "At first light we stood on the shingle in silence as long as it took the sun to clear the water, listening for "
     "the Prophet's light, as we do. {B} listened for {A} instead. The Elder at the end of the line has heard worse "
     "prayers and let it be."),
    ("S", "", "SEAWATER UP THE STEPS",
     "We climbed the carved chapel steps barefoot for {A}, one at a time through the whole day, each carrying a "
     "handful of seawater. The stone ran dark and wet. {B} was last in line, poured the water at the top, and sat "
     "there until the stars came out. I took {B} a blanket at dusk. {B} took it without a word, which is the right "
     "answer."),
]

# ---------------------------------------------------------------- grief.vow
POOLS["grief.vow"] = [
    ("*", "", "THE CHARCOAL MAP",
     "{B} drew every nest, den and sleeper's hole anyone has ever reported onto a plank in charcoal and hung it in "
     "the gatehouse. Four nights, and a great many arguments. Whoever comes in with a new place finds a stub of "
     "charcoal and {B} waiting, and the plank is slowly going black. It's the most useful thing in the camp, and I "
     "told {B} so, and {B} said, \"Not yet.\""),
    ("*", "", "STAND STILL, BREATHE THROUGH THE MOUTH",
     "{B} took the recruits into the dark storeroom with a bell on a string and showed them how a Clicker hears: "
     "stand still, breathe through the mouth, set down one foot at a time. Three failed. {B} made them go again. "
     "Nobody complained, because everybody has heard how {A} died, or enough of it. The bell rang a lot the first "
     "hour. Less the third. By evening the last of them crossed the room without a sound. It's a strange lesson to "
     "give, because what you're teaching is how to be a thing no one notices. And the ones who learn it best are the "
     "ones who need it least: the quiet ones. The loud ones keep dropping boots. {B} knows. {B} has been saying so "
     "for two days and the bell on the string keeps ringing."),
    ("*", "", "NOBODY GOES ALONE",
     "{B} wrote on the board by the gate in letters a hand high: NOBODY GOES ANYWHERE ALONE. The quartermaster "
     "objected that we haven't the people. {B} said then there'll be less going. The sign stays up, and it's obeyed. "
     "Someone's already painted over it in a nicer hand, which tells you what the camp thinks of the rule."),
    ("*", "", "A DOOR GOES SECOND",
     "{B} will only go through a doorway second, a hand on the shoulder of whoever is ahead. Foolish rule. Everyone "
     "took it up. A scout asked why. \"So someone has a hand on me, and I on someone.\""),
    ("*", "", "CHARCOAL BETWEEN THE LAYERS",
     "{B} sewed masks of layered cloth with charcoal between and tested each in a smoking barrel. Most failed. The "
     "rest went out with one rule: wear it before the door, not after. We all know what that rule cost."),
    ("*", "", "THE PLAIN ACCOUNT",
     "{B} told the recruits plainly how {A} died, in the cold barn, no softening. A boy at the back was sick. {B} "
     "handed the boy a cloth and went on to the end. \"So you will know it.\""),
    ("*", "", "A HAND HIGHER",
     "{B} has been digging post holes on the weak side of camp, a spade's depth at a time, from before dawn, and "
     "setting the posts true with a stone and a nail on a string. The ground is hard. By the end of the week the "
     "fence stood a hand higher and {B}'s palms were open and raw. {B} says it isn't enough."),
    ("*", "", "FOUR IN THE MORNING",
     "{B} has started waking at four to walk the perimeter alone in the black, learning every sound the camp makes "
     "in its sleep: the loose shutter, the drip off the gutter, the wire singing. Anything out of tune, {B} will "
     "hear it first. The night sentries now leave a hot cup on the corner post. That was their idea, not mine."),
    ("*", "", "TIN BELLS ON THE OUTER WIRE",
     "{B} hung tin bells on the outer wire and tested them from three sides with a thrown stone. \"Now nothing comes "
     "quietly.\" A fox set them off at two and half the camp was up. Worth it."),
    ("*", "", "THE MORNING ROUND OF WRISTS",
     "Every morning now {B} walks the bunk rows with a lantern checking wrists and necks, firm and quick, with the "
     "cook trailing behind carrying a bucket of water. Complaints are heard and met with the same words. Nobody is "
     "going to hide a bite again if {B} can help it. We grumble. We're also grateful."),
    ("*", "", "THE FLAT LIGHT",
     "{B} has claimed the first watch of dusk, the worst hour, when the light goes flat and shapes stop being "
     "shapes. Night after night {B} stands at the same loophole with the same cold tea. Whatever the hour has taken, "
     "{B} says to the loophole, it will not take another, not while somebody's looking. That's my feeling too. I'll "
     "stand it with {B} on Thursday."),
    ("*", "", "A CARPET OF BOTTLES",
     "{B} laid the shed floor with bottles and tin cans, a carpet of noise, and makes every raider cross it in "
     "socks, one at a time, an hour a day. Most of them broke something. \"The floors out there are worse,\" {B} says, "
     "and goes back to laying out more bottles. Honestly, I can't argue."),
    ("*", "", "THE ROPE ON THE STAIRS",
     "{B} has begun tying the squad together on stairwells, waist to waist, ten feet apart, and the habit is now "
     "called {B_his} rope. It's a nuisance on corners. In under a month it saved one person on a rotten stair, and "
     "now nobody curses it. Not even me, and I curse everything."),
    ("*", "", "EVERY WAY OUT",
     "{B} walked every building and wrote every exit on a slate, with where to go from each. The squads know it by "
     "heart. {B} tests them in the dead of night with a bell. \"A second way out is one somebody will use.\""),
    # ---- W
    ("W", "", "A POST AT THE RIVER",
     "{B} asked for the post at the river border, where the Scars cross at night, and carried out a cot and a flask. "
     "The sergeant approved without comment. That post was dull for a year. On the second night it was not."),
    ("W", "", "HOLD STILL",
     "{B} wants four hours a day on the range with the long rifle, learning to hold still. The armourer says a "
     "quarter inch is good enough. {B} says it is not. The armourer gave in: \"Then hold still.\""),
    ("W", "", "THE ISLAND CROSSING ON THE TABLE",
     "In the intelligence tent {B} stood over the map of the island crossing until the officer on duty offered a "
     "chair. {B} took notes in a hand that shook with something other than fear and traced the water route twice "
     "with a pencil. \"You will get your turn,\" the officer said. \"I know,\" said {B}, and folded the map. I wouldn't "
     "want to be on that island this winter."),
    ("W", "", "THE FLARE CARRIER",
     "{B} volunteered to carry the flares on the night raids against the Scars' camp, six to a satchel, the heaviest "
     "and slowest job on the squad. Nobody else wanted it. {B} wanted it more than anything: from the back of the "
     "line, with the light in hand, a person can see everyone's backs. The sergeant doesn't like it, because it puts "
     "{B} last through every door. I say fine. Somebody has to count heads."),
    ("W", "", "A BOOK OF WHISTLE CODES",
     "A trader sold the FOB a book of Scar whistle codes, a bad copy with half the pages gone. {B} took it up on the "
     "roof and studied it by lamp, whistling quietly. By the end of the week {B} could tell one coming from two "
     "coming from fall back, in the dark. The dogs hear it and get restless, and so do I. If {B} is right we have a "
     "real edge on the Scars. If {B} is wrong, we have a roof full of whistling. I asked {B} what the Scars say, if "
     "it all comes through. {B} said mostly they say the same three things, over and over, like a bad marching song, "
     "and that most of the codes are simply someone saying where they are. That is the most useful thing I've "
     "learned all week, and it's from a book with the pages ripped out."),
    ("W", "", "WHAT THE NORTH WALL HEARD",
     "{B} stood on the north wall and told the Scars across the dark exactly what {B} thought of them, for an hour. "
     "The guard let {B} finish, then handed over a canteen. The Scars did not understand a word. The dogs did."),
    ("W", "", "SILENT BIRDS AND NEAT ROOFS",
     "{B} took the recruits out on the stadium ramps and taught them the signs of a Scar ambush: silent birds, the "
     "scrape of a bone whistle, a rooftop that's too neat. Two recruits quit by the second week. {B} didn't mind. By "
     "the end of the month the ones who stayed could see further than most of the veterans, myself included."),
    ("W", "", "THE LEAVE CHIT IN FOUR",
     "{B} tore the leave chit the sergeant slid across the desk in half, then in four, and dropped the pieces in the "
     "bin. \"Rest is for after,\" {B} said. The sergeant said that's what people say until they fall over. {B} signed "
     "on for three raids running, and the sergeant, after some thought, signed on too. Then I did. Don't ask me why. "
     "Somebody has to carry the first aid."),
    # ---- S
    ("S", "", "THE EDGE BLESSED AT LOW TIDE",
     "{B} brought a machete down to the flats at low tide and asked the Elder to bless the edge, and the Elder, "
     "after a long look, did, saying the old words over wet sand while {B} knelt. The blade was good already. {B} "
     "wanted the words on it for the Wolves to hear in the dark. I was not sure the Elder should have agreed. I did "
     "not say so."),
    ("S", "", "A VOW FOR THE WIND",
     "{B} climbed to the headland and whistled the vow into the wind, as we do for what we cannot say aloud, a long "
     "fall of notes ending on a hard one. The Elder listening from the path did not call it a prayer. It was "
     "something older, said the Elder, something the Prophet also knew. I'd stay clear of {B} till the weather "
     "turns."),
    ("S", "", "WAX AND A NAME",
     "{B} waxes a new bowstring every night after prayers, a name murmured at each pass. At that rate a string lasts "
     "a month. The Wolves will not know until the first arrow."),
    ("S", "", "ON THE STONE TILL THE LAMP WENT OUT",
     "{B} knelt on the stone in the little chapel from dusk until the lamp burned dry, saying nothing aloud, hands "
     "open. The Elder who came at dawn found {B} still there, grey and upright, and sat on the step instead of "
     "waking {B}. \"The Wolves will answer for it,\" {B} said at last, in a voice scraped thin. The Elder agreed to "
     "bring tea. I brought a cup of the hot tea myself and left it by the door, since I'm no good at silence. When I "
     "came back the cup was empty, and {B} was back in the long house with a full bowl, eating, and nobody said a "
     "word about it. Sometimes the plainest prayer is a person eating."),
    ("S", "", "THE OLD WAR CHANT",
     "{B} learned the old war chant from an Elder who last sang it before the island had a wall, a rough slow thing "
     "in the throat, and sang it on the shore at night until the voice broke. The young people at their fires hushed "
     "each other to listen. Two of them have asked to be taught. I don't know that it's right. But I know it's not "
     "going away."),
    ("S", "", "THE PIT IN THE REEDS",
     "{B} dug a pit in the reeds along the shore path where the Wolves' scouts come ashore. Sharpened stakes, sedge "
     "across the top, all of it done at low tide in the dark. Five nights it took. {B} checks it every dawn and told "
     "nobody but the Elder, who nodded and said prayer for the stakes could be arranged. I only know because I "
     "followed the mud to {B}'s boots. I won't tell either. I walked down at low tide to look at it. You can't see a "
     "thing. That is the whole idea, and it's very good work. I'm told prayers for stakes are not usually among the "
     "blessings of the faith, but then neither is {B}'s grief, and we find a way for those too."),
    ("S", "", "COUNTING THE LIGHTS",
     "From the cliff {B} can see the lights of the mainland across the water, the cold white glare of the Wolves' "
     "camp, and counts them every night, writing the number on the rock in charcoal. The number changes. {B} has "
     "worked out which nights it falls and brought that to the Elders, who listened more closely than they let on. I "
     "think we may owe {B} more than a blanket soon."),
    ("S", "", "THE TILLER, NOT THE OAR",
     "{B} offered to row the scouts across to the mainland in the black before dawn, a long cold crossing with "
     "muffled oars and no light, the most dangerous seat in the boat. The Elders gave {B} the tiller instead of an "
     "oar. The crossing was made in perfect silence and {B} brought the boat back by the first grey. I think the "
     "Elders chose that seat to keep {B} alive, and {B} knows it. The Elders told me nothing, and the scouts told me "
     "everything, which is the way of things. They say {B} never spoke and never needed to. The boat just went, "
     "quiet as a thought, and that tiller hand was as steady as a stone. I could not have done it, and I'm not "
     "ashamed to say so."),
]

# ---------------------------------------------------------------- grief.end.ok
POOLS["grief.end.ok"] = [
    ("*", "", "OPENING THE SHUTTERS",
     "{B} opened the shutters on {A}'s side of the long room, the first time since. The bunk row blinked at the "
     "dust. {B} stood there breathing. An open window and nothing else, and the first nothing in a long time. It was "
     "stuffy anyway."),
    ("*", "", "TWO GREEN HOOKS",
     "{B} planted the seeds {A} left in a cracked pot on the sill and forgot about them for a fortnight. Then the "
     "cook shouted across the room and {B} came over to look: two green hooks, bent double, just starting to unfold. "
     "\"Beans,\" said the cook. {B} watered them with the whole mug, and then a second one. If they live there'll be "
     "beans by autumn, and I'm going to pretend I don't care."),
    ("*", "", "A LULLABY ACROSS THE AISLE",
     "{B} taught the lullaby {A} used to hum to a recruit who couldn't sleep, a line at a time across the aisle. By "
     "the third night the recruit sang it back, flat, and slept. So did {B}. Simple, and I'll take it."),
    ("*", "", "A BABY NAMED FOR {A}",
     "A baby born this month in the south hut was given {A}'s name, and the mother asked {B} to hold the child at "
     "the naming. {B} held it as if carrying a lit lamp across a windy yard. The baby got hold of a finger and had "
     "no plans to let go, and {B} didn't ask it to. I'll admit I looked away. It was a good naming."),
    ("*", "", "TAR TO THE ELBOWS",
     "{B} tarred the leaking corner above {A}'s old bunk this morning, hammering, humming and swearing up on the "
     "ridge. The dripping stopped by noon. {B} came down tarred to the elbows and very hungry. About time."),
    ("*", "", "RESOLED WITH TYRE RUBBER",
     "{B} resoled the new arrival's boots by the stove with a patch of tyre rubber and a lot of patience, and didn't "
     "mention that it's how {A} resoled {B_hers}, years back. The new arrival said thank you. {B} said it was "
     "nothing, and knows exactly what it was. I'm glad {B} has somebody to be useful to."),
    # ---- W
    ("W", "", "THE ORDER OF THE PARTS",
     "{B} showed the replacement, a recruit with unsteady hands, how to strip and clean a rifle: brush, oil, the "
     "cloth through the barrel once and once only. It's {A}'s routine down to the order of the parts. By the time "
     "the recruit had it right {B} had stopped noticing whose it was, and for once the not noticing felt like a "
     "gift. I'm glad of that."),
    ("W", "", "A ROUND ON {A}",
     "At the mess {B} announced that {A} owed the squad a round for eleven months and {B} was paying. The roar shook "
     "the stadium. The last of the barley beer, two rounds. The barrel's dry now. Worth it."),
    ("W", "", "ALL FOUR VERSES",
     "{B} sang the patrol song on the walk back from the river post, the dirty version, all four verses, and the "
     "squad joined in. The corporal pretended not to hear, and was seen mouthing the second verse."),
    # ---- S
    ("S", "", "THE FIRST NET OF THE SEASON",
     "{B} went out in the first boat of the netting season, which was always {A}'s duty, and drew the net up wet and "
     "heavy and silver at dawn. One big fish flapped on the planks. \"For the table,\" said {B}, and the boat cheered "
     "it as though it were an Elder. We ate it at supper with the last of the salt. Her Light has been kind this "
     "week. The salt is nearly done and the Elders are already talking about the winter catch. {A} always kept that "
     "count. {B} has taken it up too, without being asked."),
    ("S", "", "TEACHING THE LONG CALL",
     "A small child pulled at {B}'s sleeve to be taught the long whistle, and {B} knelt on the shingle and showed "
     "the shape of the lips and tongue and breath. The child managed a squeak. {B} whistled the whole call back the "
     "way {A} taught it, and the entire beach turned to look, and nobody stopped {B}. It's the first time that call "
     "has been heard here since {A} went. We should hear it more."),
    ("S", "", "A LAUGH IN THE CHAPEL",
     "An old Elder stumbled over a word at evening prayer and {B} laughed out loud in the chapel, a loud helpless "
     "bark. Everyone froze. Then the Elder laughed too, and then the whole room, in a long wave. I think Her Light "
     "can stand a lot of joy. I think it asks for it. {B} laughed hardest of all, and I was glad to hear it."),
]

# ---------------------------------------------------------------- grief.kid
POOLS["grief.kid"] = [
    ("*", "Bkid par", "THE BENT SPOON",
     "{B} carries {A}'s spoon, a bent tin one, and eats every meal with it, even soup, even bread. The cook offered "
     "a clean spoon and {B} looked at it like a stranger and held on to the bent one. The cook has stopped offering. "
     "Now the cook polishes the bent spoon every night when {B} is asleep. I wasn't meant to see that. I'm not "
     "telling."),
    ("*", "Bkid par", "THE SLATE",
     "{B} keeps a slate of questions for {A}, written in chalk by the stove. Is it dark? Does it hurt? Can {A} see "
     "the camp from there? The cook rubs it clean every night, which is against the rules we made about the slate, "
     "and every morning there are new ones. Nobody here is cruel enough to answer with the truth. We're all kind "
     "enough to read them. I read them over breakfast and I get nothing else done till noon. I don't know what we'll "
     "say if they ask us straight. The cook thinks we tell the truth in small pieces. I think that's right, but it's "
     "hard, and I'd rather be told how by somebody who's done it."),
    ("*", "Bkid sib", "A FORT WITH TWO DOORS",
     "{B} built a fort of blankets and chairs behind the stove, with two doors. The second is for {A}. Anyone who "
     "tries to crawl in through it gets a stern look. The rest of us go in by the first door, one at a time, and sit "
     "on the floor, and say it's a fine fort. It is. The floor is hard, though, and I'm too old for this."),
    ("*", "Bkid", "THE ANGRY KIND",
     "{B} didn't cry. {B} kicked the fence, then the bucket, then the cook's shin, in boots much too heavy for it, "
     "and stood there waiting for the punishment. The cook said nothing, picked {B} up like a sack of meal and "
     "carried {B} to the pantry, where there's nothing to break, and sat down on the floor too. Damn shin must still "
     "hurt. The cook says it doesn't."),
    ("W", "Bkid par", "A SMALL STIFF SALUTE",
     "{B} salutes every soldier who walks by, small and stiff, with the wrong hand, as {A} used to be saluted. The "
     "soldiers all saluted back properly with straight faces, and one sergeant saluted twice. By evening the whole "
     "yard had saluted {B}."),
    ("W", "Bkid sib", "COPY THAT",
     "{B} found an old radio with no insides in the supply room and talks into it every night under the blanket, a "
     "report on the day. The night sentry heard through the wall and said into the dark, \"Copy that.\" {B} has slept "
     "better since."),
    ("S", "Bkid par", "THE SHELL",
     "{B} sat on the shingle for hours holding a big shell to one ear, listening for {A}'s voice in the sound of the "
     "sea. The older children said it was only the water. {B} said so was {A}, a bit, and that was fine. The Elder "
     "who minds the little ones sat down on the shingle too and, after a pause, held out a hand for the other shell. "
     "I did not hear what they listened to. I do not need to."),
    ("S", "Bkid sib", "WHISTLING FOR TWO",
     "{B} stood on the shingle and whistled the pair's call, the one that goes up and waits for an answer. Then {B} "
     "whistled the answer too, in the other voice, gruff and a bit off, the way {A} always did it. It was lonely to "
     "watch. The other children didn't tease. One of them whistled the answer as well, and then they took turns. I'm "
     "glad. I would not have known how to join in."),
]
