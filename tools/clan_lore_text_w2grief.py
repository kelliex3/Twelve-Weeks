"""Wave-2 clan lore text: grief pools (numb, item, ritual, vow, end.ok, kid)."""
POOLS = {}

# ---------------------------------------------------------------- grief.numb
POOLS["grief.numb"] = [
    # ---- par: A is B's parent
    ("*", "par", "A PINCH, NEVER A SPOON",
     "The stew wanted salt, and {B} reached for the tin and felt {B_his} hand stop in the air. {A} had always said a pinch, "
     "never a spoon, in the same flat voice, every single time. {B} put in a pinch. The cook tasted it, nodded, and went back "
     "to the pot without a word, which was the kindest thing anyone did that day."),
    ("*", "par", "REMINDERS IN INK",
     "{A} used to write on the back of {B}'s hand when {B} was in a hurry: WATER, STRAPS, HOME BY DARK. The last one was "
     "fading after the fourth wash. {B} stopped washing that hand, and when the cook saw the grey smear on the ladle, a "
     "different ladle appeared and nothing was said."),
    ("*", "par", "THE JAR ON THE TOP SHELF",
     "The jar was where {A} had always put it, out of reach by design, and {B} dragged a crate across the floor to climb up "
     "for it. {A} used to fetch it down without being asked, every time, whistling through {A_his} teeth. {B} sat on the crate "
     "with the jar in {B_his} lap and did not open it."),
    ("*", "par", "A BAD HAIRCUT ON THE STEP",
     "{A} cut {B}'s hair every month with the kitchen scissors, and the month was up. {B} sat on the step with a shard of "
     "mirror and a pair of shears and made a poor job of it. A scout going past stopped, took the shears without a word, and "
     "evened up the back. Neither of them said whose job it was."),
    ("*", "par", "WHAT THE NEWCOMER ASKED",
     "The newcomer asked, kindly, whether {B}'s family was in camp. {B} looked at the bowl for a while and said that {B_his} "
     "{A_rel} had been. The newcomer went red to the ears and tried to take it back, and {B} said it was all right, it was a "
     "fair question. It was the longest sentence {B} spoke that day."),
    ("W", "par", "NINE O'CLOCK ON THE NET",
     "Every night at nine {A} keyed the handset twice, click and click, to say the roof post was quiet. {B} sat in the radio "
     "room the night after and heard the net go still at nine exactly, a gap the length of two clicks. The operator kept the "
     "channel open a full minute longer than the schedule allowed. Nobody had given that order."),
    ("W", "par", "THE DOG AT THE KENNEL GATE",
     "{A}'s dog, a lean brindle, lay outside the kennel gate and would not take food from any hand but {B}'s. {B} did not "
     "want to be the one. {B} sat in the dirt with a tin bowl until the dog ate, and the kennel master turned a bucket "
     "upside down by the fence and left it there for {B} to sit on."),
    ("S", "par", "THE BREAD BLESSING",
     "At the evening meal the loaf went round, and whoever held it said the blessing, and that night {A}'s turn in the order "
     "fell to {B}. {B} held the loaf in both hands for a long moment while the whole table waited. Then {B} remembered the "
     "words {A} had taught {B} at five, and said them very quietly."),
    ("S", "par", "THE KNOT ON THE WHISTLE CORD",
     "{A} had tied {B}'s whistle to its cord with a knot nobody else on the island could tie, and the cord frayed on the "
     "second day. {B} sat on the rocks with a bone needle and tried to copy the knot from memory. The third try held. {B} "
     "blew one low note across the water to test it, and the watch on the headland answered as if nothing had happened."),
    # ---- chi: A is B's child
    ("*", "chi", "NOTCHES ON THE DOORFRAME",
     "The frame of the old bunkroom door had pencil notches climbing it, one for every winter, each with a date and {A}'s "
     "name in {B}'s hand. {B} stood in front of it with the stub of pencil and could find no honest place for the next line. "
     "In the end {B} put the pencil in a pocket and kept it there."),
    ("*", "chi", "GOOD MORNING TO THE BUNK",
     "{B} said good morning to {A}'s bunk across the aisle, the way {B} had said it every day for years, and then "
     "stood very still with the blanket in both fists. The room found things to do. Someone put the kettle on "
     "without being asked, and someone else opened the shutter only a little, so the light would not be too sudden."),
    ("*", "chi", "A TOOTH IN A TIN",
     "At the bottom of {B}'s pack, wrapped in a handkerchief, was a tin, and in the tin a milk tooth gone brown with age. "
     "{B} had carried it through three camps and never told {A}. On the third night {B} took it out and sat holding it, and "
     "the cook, who knew, put a hot cup beside {B_him} and went away."),
    ("*", "chi", "THE SHOUT ACROSS THE YARD",
     "A voice across the yard called a child in for supper, one long ragged shout, and {B} had turned round for {A} "
     "before {B_he} knew it. The yard looked at {B} and then at its own boots. {B} went into the nearest shed and "
     "stood with a forehead against the doorpost until the shout came again, fainter, and was only somebody else's."),
    ("*", "chi", "THE WRONG ORDER OF THINGS",
     "The old people at the fire said a parent is not meant to outlast a child, and {B}, who had just buried {A}, "
     "got up and walked out of the circle. Outside, {B} counted the posts of the fence until the number came out "
     "right, and then counted them again. The sentry on the gate looked the other way, and went on looking the other "
     "way until it was light."),
    ("W", "chi", "STRUCK OFF THE DUTY SHEET",
     "On the duty sheet in the FOB office {A}'s name still stood against Thursday's mess detail. {B} held the sergeant's "
     "pencil over it and could not bring it down. In the end the sergeant took the pencil back and drew one clean line, "
     "and wrote 'relieved' in the margin, as if there had been a shift to be relieved from."),
    ("W", "chi", "THE RED ARMBAND, WASHED",
     "{A}'s red armband came back in a sack with the rest of the gear, and somebody in the quartermaster's store had "
     "washed it. {B} carried it up to the stadium roof where the wind came off the water and held it by one corner until "
     "it dried stiff. It did not smell of anything now. {B} sat there with it until the lights came on below."),
    ("S", "chi", "THE CRADLE SONG BEHIND THE BOAT SHED",
     "Behind the boat shed {B} was humming the cradle song of the island, the one {B} had sung to {A} on a hundred nights, "
     "and an Elder stopped on the path and stood and let it finish. 'The Prophet's light is a long way off for some of us,' the Elder "
     "said. {B} laughed once, an ugly, grateful sound, and did not stand up."),
    ("S", "chi", "A HAMMER LEFT ON THE BENCH",
     "In the workshop {A}'s hammer lay on the bench where it had been put down, the handle dark with use. {B} swept round "
     "it for two days and would not move it. On the third the smith set a second bench beside it and said the tool could "
     "wait there as long as it liked."),
    # ---- love: A is B's spouse or lover
    ("*", "love", "THE LEFT SIDE OF THE STAIR",
     "{A} always took the left side of the narrow stair, because {B} was clumsy on the right and {A} walked outside to catch "
     "any fall. On the third morning {B} went down on the left, one shoulder to the wall, taking up room for two. At the "
     "bottom a boy stood aside and did not know why."),
    ("*", "love", "THE BEGINNINGS OF A LETTER",
     "{B} began a letter to {A} on the back of a ration slip and got as far as the date. Then {B} put the pencil down and "
     "started carefully again at the top, as if the first try might have had a mistake in it. By midnight there was a heap "
     "of beginnings on the floor and not one ending."),
    ("*", "love", "THE ONE UMBRELLA",
     "There was one umbrella in camp, black, missing two ribs, and it had always been {A} and {B} under it, shoulder to "
     "shoulder across the yard. The day the rain came {B} held it up over {B_his} own head and the wide space beside, and "
     "walked slowly so as not to leave anyone behind."),
    ("*", "love", "A THREAD ROUND THE FINGER",
     "A year ago {A} and {B} had tied matching loops of red thread round the same finger and never spoken of it. {B}'s was "
     "grey now, frayed at the knot. {B} turned it with a thumb all through the long watch, and when the thread finally parted "
     "in the grey light, {B} caught the two ends and tied them again."),
    ("*", "love", "PINE SOAP FROM THE MARKET",
     "A scout came back from the market with a cake of pine soap, the kind {A} used, and for one second the whole room "
     "smelled of {A} before the draught moved it on. {B} walked out. Behind {B} the scout stood holding the soap and "
     "not knowing what to do with it, until the cook took it away and put it in the cupboard."),
    ("W", "love", "ONE EARPIECE",
     "{A} and {B} had always shared a radio on watch, one earpiece each with a cord between, and the cord lay coiled "
     "in {B_his} kit with its second earpiece. On the roof that night {B} wore only the one and let the other swing, "
     "and kept the volume low, in case somebody on the net spoke in {A}'s cadence."),
    ("W", "love", "THE LEAVE PASS ON THE BOARD",
     "On the FOB notice board hung the leave pass the two of them had put in for, three days at the river cabin, signed by "
     "the captain back in spring. It still carried both names and one date. {B} took it down, folded it small, and put it "
     "in the pocket over {B_his} heart, and told the empty bunk that {A} would see that river yet."),
    ("S", "love", "A CORD AT THE WRIST",
     "{A} had braided a cord for {B}'s wrist at the last full moon, in the pattern of the island's tide knot, and {B} "
     "still wore it. The Elders said a cord cut away lets the soul go free, a cord kept binds it. {B} said nothing to the "
     "Elders and tied a second knot above the first."),
    ("S", "love", "THE SKIFF ON THE SHINGLE",
     "The little skiff {A} and {B} had patched out of salvage lay on the shingle with its oars shipped, and every evening "
     "the tide came up around it and tried to float it away. {B} stood in the shallows with a hand on the gunwale and held "
     "it down, every time, until the water turned."),
    # ---- sib: A is B's sibling
    ("*", "sib", "THE JACKET NEVER BORROWED",
     "For ten years {B} had refused to borrow {A}'s jacket, on principle, because of the smell. On the second morning {B} "
     "put it on, and it still held the smell of woodsmoke and old canvas and {A}, and {B} could not take it off. It went "
     "to the table, to the well, and to bed."),
    ("*", "sib", "AN ARGUMENT WITH A CHAIR",
     "Over something as small as whose turn it was to wash the pans, {B} found {B_himself} quarrelling with {A}'s "
     "empty chair, loud, low, and unfair. The kitchen went silent. Then the cook said steadily that it had been "
     "{B}'s turn, and {B} laughed until it stopped being laughter."),
    ("*", "sib", "THE SAME NOSE",
     "A newcomer looked across the table at {B} and said, kindly, that {B} had a familiar face, someone from the "
     "road maybe. 'I know,' said {B}, and put down the spoon, and turned that face to the wall. Everyone at the "
     "table knew where the likeness had been seen first, on {A}."),
    ("*", "sib", "NINETY STEPS",
     "{A} and {B} had grown up counting the steps of every stair they climbed, aloud, a game that never ended. {B} went up "
     "the water tower counting all ninety, because somebody had to say the numbers. At the top the sentry looked down, and "
     "counted the last two under {B_his} breath so that it came out even."),
    ("W", "sib", "A SCOPE SET FOR ANOTHER EYE",
     "{A}'s scope was zeroed for {A_his} eye, with a notch of tape on the dial, and {B} lay behind the rifle on the "
     "roof and could not make it right. Every correction drifted a hair off. At last {B} left the tape where it was "
     "and learned to see the way {A} had seen, a little to the left."),
    ("W", "sib", "THE DOG AND THE EMPTY FLANK",
     "The patrol dog kept stopping at one spot on the right of the line, where {A} always used to walk, and sitting down to "
     "wait. {B} pulled at the lead twice before giving up and letting the animal sit. After a minute the whole squad had "
     "stopped too, and nobody hurried it."),
    ("W", "sib", "THE STRIPES ON THE COLLAR",
     "{A} had made corporal a month before {B}, and {B} had never let it go. The sergeant handed over the little cloth "
     "stripes from {A}'s collar, still sewn to a scrap of shirt, and {B} turned them in the lamplight. 'First and fair,' "
     "{B} said, and the sergeant looked hard at the floor."),
    ("S", "sib", "THREE SHORT AND A LONG",
     "{A} and {B} had a call of their own, three short and a long, used since they were small, and the island's whistles "
     "had never answered it with anything but patience. Out on the cliff path {B} gave it once to the wind. Far below a "
     "gull answered, wrongly, and {B} sat down on the stones."),
    ("S", "sib", "A LOCK OF HAIR",
     "The Elders let {B} cut one lock from {A}'s head before the prayers, and {B} wound it twice round a finger and "
     "knotted it. Born a year apart, the two of them, and {B} had always assumed the order would run the other way. "
     "{B} said so to the Elder, and the Elder, to {B_his} surprise, agreed."),
    # ---- fri: A is B's old friend
    ("*", "fri", "THE NONSENSE WORD",
     "In the old days {A} and {B} had a nonsense word they muttered at checkpoint gates to make each other laugh while the "
     "soldiers searched them. {B} said it aloud at the gate now, quietly, and the guard asked what it meant. 'It means we "
     "are nearly through,' said {B}, and the guard let it stand."),
    ("*", "fri", "TWO HANDWRITINGS ON A MAP",
     "The camp's one road map carried {A}'s notes in green and {B}'s in black, an argument that had run for years. There "
     "was a mistake in a green note that {B} could have corrected in a moment, and {B} stood with the pen over it and did "
     "not. Some arguments, {B} found, are the only company left."),
    ("*", "fri", "THE DAY THEY MET, TOLD AGAIN",
     "{B} told the story of the day {B} and {A} met to a roomful of people who had heard it before, because they asked. A "
     "trader's cart, a blistered foot, an apple, a lie about the apple. Nobody laughed in the right places, but they all "
     "stayed to the end, and the next night they asked again."),
    ("*", "fri", "THE ONE THAT GOT AWAY",
     "{B} caught {B_himself} composing a lie, a good one, about the fish that got away, and turned to tell it to {A}, and "
     "had to stand there with the whole fine lie in {B_his} mouth. A friend is someone who believes a story halfway. {B} "
     "swallowed it and went to wash the pans."),
    ("W", "fri", "A GAP IN THE BUDDY LINE",
     "In the FOB every recruit is paired at the door of the mess, two by two, buddy and buddy. On the third morning "
     "{B} stood at the end of the line and the sergeant, who knew, did not bark. The line shuffled forward. Beside "
     "{B} the width of {A}'s body was left clear, and nobody stepped into it."),
    ("W", "fri", "WINTER'S BINOCULARS",
     "The binoculars had belonged to both of them by a rule they had made over cards: {B} had them in winter, {A} in "
     "summer. It was winter. {B} handed them in to the rack, took them out again, and stood on the roof glassing the broken "
     "hills for a long while after the shift had ended."),
    ("S", "fri", "A PRAYER FOR A DOUBTER",
     "{A} had doubted aloud, now and then, and the Elders had forgiven it every time. At evening prayer {B} brought that "
     "doubt forward on {A}'s behalf, plainly, in front of everyone, and the Elder did not rebuke it. Some prayers, the Elder "
     "said later, are the better for their questions."),
    ("S", "fri", "TWO NOTES FROM THE DARK",
     "On the night watch {B} blew the two-note whistle of friends, the one the pair of them had used to say I am awake and "
     "you are not alone, and no answer came from the dark. The watch beside {B} blew it back, softly, in {A}'s place. "
     "Every watch after that did the same."),
    ("S", "fri", "THE PAIR OF SHELLS",
     "In a crack of the sea wall {B} found the two shells that {A} and {B} had picked up years ago and forgotten, chips "
     "hardly bigger than a thumbnail. {B} put one in each fist, then both in a pocket, and at the next low tide went down "
     "and gave one to the water."),
]

# ---------------------------------------------------------------- grief.item
POOLS["grief.item"] = [
    ("*", "", "THE SENTRY WHO LOWERED A HAND",
     "At the gate the sentry held out a hand for {A_item}, as the rules said, and {B} did not move. The sentry looked at "
     "{B}'s face and lowered the hand, and waved {B} through with the thing still in {B_his} grip. Behind {B} the queue "
     "waited a little longer than it needed to."),
    ("*", "", "WRAPPED IN A SHIRT",
     "{B} wrapped {A_item} in a shirt {A} had left hanging on the line, tied the bundle with cord, and packed it at the "
     "bottom, under the spare socks. On every raid after, {B} checked the bundle at the same fence post, the way you check "
     "on a sleeping child. The shirt never came out."),
    ("*", "", "THE ROW OF SMALL HANDS",
     "At supper {B} laid {A_item} on the table, and a child set a thumb against it, and then a second child, and a third, "
     "until a row of small hands had measured the whole length. 'Bigger than mine,' said the smallest. 'It was,' said {B}, "
     "and no one at the table said anything else."),
    ("*", "", "THE GIFT TABLE BEFORE THE SNOW",
     "Before the first snow each household laid one thing on the long table for the common good, and {B} stood up and set "
     "{A_item} down in front of the whole room, and sat again. For the length of a breath no one spoke. The cook took it "
     "in both hands, and the next morning it was back on {B}'s bunk with a bowl of oats beside it."),
    ("*", "", "A POCKET SEWN TO FIT",
     "{B} sewed a pocket into the lining of a coat just for {A_item}, small fine stitches by lamplight, and the pocket was "
     "too small and had to be unpicked and sewn again. It took three evenings. {B} wore the coat to the table that night "
     "with a hand pressed flat over the place, in plain sight, and no one asked."),
    ("*", "", "WHAT THE DOG DRAGGED OUT",
     "The camp dog hauled {A_item} out from under a bunk three weeks after, slobbered and proud, and dropped it at {B}'s "
     "boots. {B} wiped it on a sleeve and could not decide whether to be angry at the dog or kneel to it. The dog sat down "
     "and waited to be told what it had done right."),
    ("*", "", "LENT FOR ONE NIGHT",
     "A scout with a long night watch asked to borrow {A_item}, only for the dark hours, and {B} said no so fast that both "
     "of them were startled. At dusk {B} climbed the watch post with a mug of something hot, and without a word held "
     "out {A_item}. It came back in the morning with a thumbprint of soot on it, which was all right."),
    ("*", "", "THE SOUND AGAINST THE BUNK FRAME",
     "{A_item} knocked against the bunk frame whenever {B} turned in the night, a small and particular sound, and for a "
     "week {B} lay awake because of it. Then {B} wrapped it in rag and the knocking stopped, and {B} lay awake because of "
     "that instead."),
    ("*", "", "THE DENT FOR A THUMB",
     "{B} studied the places where {A_item} had worn through: the pale patch, the rubbed edge, the dent where a thumb had "
     "always rested. It was a map of {A}'s hands, and {B} began to hold it so the thumb fell in the dent. By the end of "
     "the month the dent had been taught to fit another thumb."),
    ("*", "", "A COPY, AND WHY NOT",
     "The smith offered to forge a copy of {A_item}, true to every scratch, so the original could stay safe in the bunk. "
     "{B} thought about it for a day. Then {B} said no, and carried the original out on the next raid, scratches and all, "
     "because the point had never been that it should be safe."),
    ("*", "", "A STRANGER ASKS THE STORY",
     "A traveller with a bad cough noticed {A_item} on {B}'s belt and asked the story of it. {B} told it for the first time "
     "out loud, badly, in the wrong order. When it was over the traveller said only that it was a good thing to have been "
     "given, and went on down the road coughing, and {B} stood a long while in the dust."),
    ("*", "", "A WEEK IN THE DRAWER",
     "For a week {B} kept {A_item} in a drawer under a folded shirt, and went about the camp lighter. On the eighth day "
     "{B} opened the drawer to check, only to check, and sat on the floor beside it for most of the evening, with the "
     "drawer pulled out and the shirt in {B_his} lap."),
    ("*", "", "GREEN STRING FROM THE NET BASKET",
     "{B} tied a loop of string through {A_item} so that it could hang round {B_his} neck and never be dropped again. The "
     "string was the green kind from the net-mender's basket, and the net-mender, noticing, handed over a longer length "
     "without being asked, with a great deal of sharp advice about knots."),
    ("*", "", "LIKE STEALING",
     "The first day {B} used {A_item} for its proper work it felt like stealing, and the second day like borrowing, and "
     "by the end of the week like nothing at all, which was the worst of the three. {B} sat up that night until the "
     "feeling came back, the way you press a bruise to see if it still hurts."),
    ("*", "", "NOT JUNK",
     "A boy from the lower huts called {A_item} junk, loudly, in front of the gate guard, and {B} had hold of the boy's "
     "collar before the word was finished. The guard peeled {B}'s fingers off one at a time. 'The boy did not know,' said "
     "the guard. 'Nobody knows,' said {B}. 'Tell them.'"),
    ("*", "", "OILCLOTH AGAINST THE DAMP",
     "{B} wrapped {A_item} in oilcloth against the damp and stitched the cloth shut, and cut the stitches the next "
     "morning to look at it, and stitched it shut again. This went on all through the wet month, until the oilcloth gave "
     "at the seams. The cook, who owned the oilcloth, said it had been used in a good cause."),
    ("*", "", "THE CARVER'S COPY",
     "{B} asked the carver for a copy of {A_item} in wood, small enough to hang on a nail by the door, and stood over the "
     "work for two evenings, correcting it. 'The notch is wrong,' said {B}. The carver cut it again. Then {B} said it was "
     "right and took it away, and the nail by the door was not bare any more."),
    ("*", "", "THE SMOKE OF THE DRYING SHED",
     "When the drying shed caught fire {B} ran in through the smoke for the bunk with a wet cloth over the mouth, and "
     "came out coughing with {A_item} under one arm and the hair scorched on one side. {B} sat in the yard laughing and "
     "crying while the bucket line went on behind. The shed was gone by morning. {A_item} was fine."),
    ("*", "", "LEFT ON THE BUNK FOR A DAY",
     "{B} left {A_item} on the bunk for one raid, on purpose, to see whether the work would be easier without it. It was "
     "not. Halfway through the afternoon {B} stopped on a stairwell, in the dust, a hand going to the empty place, and "
     "the squad waited a moment while {B} breathed. The next day {B} carried it again."),
    ("*", "", "WHAT IT IS FOR",
     "'What is it for?' asked a child, pointing. {B} turned {A_item} over and tried to answer honestly. It was for a lot of "
     "things, {B} said, and mostly now it was for remembering {A}. The child thought this over and said that was a lot of "
     "things for one thing. {B} said it was."),
    ("*", "", "THE WEIGHT ON THE CHEST",
     "In the dark {B} balanced {A_item} on {B_his} chest, to feel its weight rise and fall with breathing, and found it "
     "steadier than anything the camp doctor had prescribed. When {B} confessed this, the doctor, a practical person, "
     "said that was the whole of the prescription, and prescribed it again."),
    ("*", "", "A STRIP OF RED CLOTH",
     "On a shelf {A_item} looked like any other thing in camp, and that was the hardest part: it could have been anyone's. "
     "{B} tied a strip of red cloth round it, so that anyone who picked it up would ask whose it was. People asked, "
     "and {B} told them, every time, from the beginning."),
    ("*", "", "A ROUND OF THE WALL AT DUSK",
     "At dusk {B} carried {A_item} on a slow walk around the camp wall, past the gate, the well, the garden and the dog "
     "run, the way {A} would have done it, stopping at each place for the length of a breath. The sentry on the wall "
     "thought it an inspection. Then the sentry understood, and stood to attention anyway."),
    # ---- W
    ("W", "", "RELEASED TO BEARER",
     "The armoury sergeant tagged {A_item} for the dead-effects locker and filled in the form, as the regulations "
     "required. {B} read the form upside down, found the line for the next owner, and stood there until the sergeant "
     "crossed out the locker number and wrote 'released to bearer.' Isaac never saw the form."),
    ("W", "", "A LOCKER NOT QUITE REGULATION",
     "The captain's inspection found {A_item} in {B}'s locker among the regulation kit, which was not regulation. The "
     "captain turned it over, set it down again, squared it with one finger, and moved on down the row without writing "
     "anything. The next locker was a mess, and was told so at length."),
    ("W", "", "WHAT THE SQUAD LEFT",
     "{B} was told to lay out {A}'s effects for the squad to take what they needed, a custom in the FOB, and the whole "
     "squad filed past and took socks and ammunition and a tin of peaches. Nobody touched {A_item}. They went round it as "
     "if it were a sleeping animal, and {B} swept it into a pocket when the last had gone."),
    ("W", "", "THE GUARD IN THE TUNNEL",
     "The guard on the stadium tunnel noticed {A_item} at {B}'s hip on the night rota and asked where it had come from. "
     "'It was {A}'s,' said {B}, and the guard, who had known {A}, gave a crooked salute. Every night after, the guard "
     "looked for it, and nodded."),
    ("W", "", "ONE IN EACH HAND",
     "{B} sat at the roof post with the handset in one hand and {A_item} in the other, switching between them when the net "
     "went quiet, one for the voice that came and one for the voice that did not. The relief arrived and found {B} asleep "
     "sitting up, both hands still closed."),
    ("W", "", "THE KENNEL MASTER'S TEST",
     "The kennel master said a dog never forgets a smell, and let {B} lay {A_item} before the nose of {A_his} old "
     "dog. The dog sniffed it for a long time, looked up at {B}, sighed, and lay down with its chin on {B_his} boot. "
     "It was a very small mercy, and {B} took it."),
    ("W", "", "SIGNED FOR IN BLOCK CAPITALS",
     "{B} signed the effects ledger for {A_item} in block capitals at the foot of a page full of the dead, under a column "
     "headed RECEIVED. It was the only column {B} could bear to write in. The clerk stamped it, WLF and a date, and for "
     "once did not hurry the stamp off the page."),
    ("W", "", "WHAT THE NEW SERGEANT SAID",
     "A new sergeant, trying to be hard, told {B} that sentiment killed more soldiers than it ever kept alive, and {B} put "
     "{A_item} on the table between them. 'Then take it,' said {B}. The sergeant looked at it, and at {B}, and found "
     "there was nothing hard to say, and said so."),
    ("W", "", "READ IN THE NOON LIGHT",
     "On the high stadium steps where the light fell clean, {B} held {A_item} up to the sun and read what the years had "
     "done to it: the scratch from the fence at the river, the gum of old tape, the tooth mark from a training dog. It was "
     "{A}'s whole history in the FOB, and {B} read it the way the clerks read a ledger."),
    ("W", "", "A POCKET IN THE SLEEVE",
     "{B} had the tailor sew a pocket into the left sleeve of the uniform, high up near the shoulder where nobody would "
     "think to look, just for {A_item}. The tailor did it for nothing and added a flap and a button. 'In case of rain,' "
     "the tailor said, and bit off the thread."),
    ("W", "", "THE BARREL FIRE IN THE YARD",
     "On cold nights the FOB kept a barrel fire burning in the yard, and {B} stood by it turning {A_item} slowly in both "
     "hands in the heat, the way {A} would have, and nobody in the yard so much as asked for a light. The fire popped and "
     "the ash climbed. A corporal laid a plank beside the barrel for {B} to sit on, and went away."),
    # ---- S
    ("S", "", "ALLOWED, IF PUT TO USE",
     "The Elders said a keepsake was allowed provided it was put to use and not hoarded in a bunk. So {B} took {A_item} "
     "back to the work it had always done, awkward and slow, with the whole shore politely looking elsewhere. By the "
     "evening the net-menders had stopped looking elsewhere, and one of them showed {B} a better grip."),
    ("S", "", "SEWN INTO SAILCLOTH",
     "{B} sewed {A_item} into a square of old sailcloth with the tide-line stitch the island kept for sacred things, and "
     "hung it on a peg above the bunk. The stitches were crooked and the cloth smelled of salt and tar. Every evening at "
     "the end of the prayers {B} touched the peg with two fingers."),
    ("S", "", "THE SHORE BLESSED IT",
     "{B} whistled the island's short blessing over {A_item}, three notes down, three notes up, holding it out at arm's "
     "length like a lamp. A child on the beach whistled it back, thin and off key, and then three more. By the third "
     "round the whole shore was blessing the thing, and nobody had been asked."),
    ("S", "", "ON THE CHAPEL STEP OVERNIGHT",
     "{B} left {A_item} on the step of the little chapel overnight so that the Prophet's light could look at it, and in the morning "
     "found dew on it, and a moth. 'The Prophet's light does not mind,' said the Elder who came sweeping, a stooped figure with a "
     "broom of reeds, and swept round it."),
    ("S", "", "CORD AT THE NECK, UNDER THE SHIRT",
     "{B} wore {A_item} on a cord under the shirt, against the skin, the way the faithful carry the Prophet's words. "
     "When {B} knelt to pray it swung forward and tapped the ground, once, twice, as if it wanted to come in. {B} did "
     "not tuck it away again."),
    ("S", "", "NOT IN THE SKIFF, NOT IN THE SWELL",
     "{B} nearly capsized the supply skiff by standing to look at {A_item} in the swell, and the Elder at the tiller said "
     "a word that is not in the Prophet's teaching. {B} sat down. The Elder said nothing more for the whole crossing, "
     "and at the landing said only that some things are kept in a pocket in a boat."),
    ("S", "", "WHAT THE KNOT-TELLER READ",
     "The old knot-teller, who could read a life in the cord at a person's belt, took {A_item} in both hands and "
     "said it was heavier than any cord and a better teller. 'It has been in a lot of weather with somebody good,' the "
     "knot-teller said, and gave it back, and refused the bread {B} offered."),
    ("S", "", "SAND AND SEAL FAT",
     "Salt got into everything on the island, and by spring {A_item} was spotted green and white at every corner. {B} "
     "scrubbed it with sand and seal fat for a week and watched the spots come back. At last the net-mender said the sea "
     "takes what the sea wants. {B} had no answer but to scrub on."),
    ("S", "", "THE TEACHER'S ANSWER",
     "At the island's morning school a child asked what the Prophet would say about carrying a dead person's things. The "
     "teacher said, honestly, that the Prophet had kept a button from every life lost on the road, and had been wise to. "
     "{B}, at the back with {A_item} in a pocket, slipped out and came back for the evening lesson."),
    ("S", "", "THE STORY THAT GREW",
     "On the long dark evenings {B} told the little ones the story of {A_item}, and in the telling it grew: a storm, a "
     "rescue, a whale as large as the island. {B} corrected none of it. A story told by a fire, {B} thought, is just "
     "another way of keeping the thing, and it will carry more than a pocket can."),
    ("S", "", "A NOOK UNDER THE THWART",
     "In the belly of the old boat, under the thwart, {B} cut a shallow nook where two planks met and lined it with dried "
     "moss for {A_item}. At every launch and landing {B} touched the plank above it, as sailors do for luck, and the "
     "crew began to as well. Nobody asked why."),
]

# ---------------------------------------------------------------- grief.ritual
POOLS["grief.ritual"] = [
    ("*", "", "A LOAF WITH A NAME",
     "The cook scratched {A}'s name into the crust of the evening loaf with a nail, and the loaf was broken and passed "
     "hand to hand, every piece eaten standing up. {B} got the heel. The cook had saved it on purpose, and watched until "
     "it was eaten."),
    ("*", "", "A HAND DEALT FACE DOWN",
     "The card table dealt {A} in for one more hand, face down. The game went round, and when it came to {A}'s cards a "
     "different player took them each turn and played them as {A} would have: badly, with great confidence. The hand won. "
     "Nobody suggested it had been fixed."),
    ("*", "", "A ROW NOBODY WEEDED",
     "{A} had left a twist of paper in a coat pocket with seeds in it and no label. The camp put them in at the end of the "
     "garden, in a row that nobody else was allowed to weed, and waited to see what came up. Beans, in the end, which the "
     "camp declared the right answer. {B} did the weeding, and was left to it."),
    ("*", "", "A SHUTTER PROPPED OPEN",
     "Every evening someone propped {A}'s old window shutter open a hand's width, as {A} always had for the night air, and "
     "every morning someone closed it. Nobody had arranged it. When the shutter-keeper finally asked who was doing it, "
     "nobody could say, so it went on being done."),
    ("*", "", "THE RUDE RHYME STAYS",
     "{A} had scrawled a rude rhyme about the quartermaster on the latrine door, and for a year it had been scrubbed off "
     "and written back. The quartermaster was the first to announce that it would stay. It was repainted in careful "
     "letters, with a border, and {B} stood in front of it a long minute with a face that was nearly a smile."),
    ("*", "", "A BIRTHDAY THE CAMP CHOSE",
     "Nobody knew the day {A} was born, so the camp chose one: the first morning the sun reached the yard. There was a pie "
     "of dried apples, and a song that none of them knew the words to, sung loudly anyway. {B} got the biggest slice and "
     "ate all of it, which was the only instruction the cook had given."),
    ("*", "", "TEN PAST FOUR",
     "{A}'s wristwatch had stopped at ten past four on the afternoon of the raid, and nobody would wind it. It hung on a "
     "nail by the common-room door. When a newcomer remarked that the thing was wrong, the cook said that for one hour of "
     "the day it was exactly right."),
    ("*", "", "THE FIRST CUP TO THE GATEPOST",
     "The first cup from every new brew went onto the ground by the gatepost in {A}'s name, and the second was drunk. The "
     "gatepost grew a dark patch and a stubborn weed. {B} watered the weed. It was an ugly, ridiculous weed, and it "
     "flowered."),
    ("*", "", "A DAY OF SOMEONE ELSE'S CHORES",
     "Once a month the camp did {A}'s chores for a day, every one, and did them badly, because nobody knew how {A} had "
     "finished them so fast. The well bucket came up half full, the lamps burned smoky, the dog was fed twice. By evening "
     "the camp understood how much had been done unseen, and said so at length to the cold stove."),
    ("*", "", "CUTTINGS FROM THE WINDOWSILL",
     "The green plant on {A}'s windowsill grew a shoot, and the cook cut it, and then every household took a cutting in a "
     "jam jar and set it on a sill. Within a month there was not a corner of the camp that did not have a small stubborn "
     "green thing looking back at it."),
    ("*", "", "THE RUNT WITH A BORROWED NAME",
     "The runt of the camp cat's litter was given {A}'s name, to general discomfort, and answered to it at once. It slept "
     "in a boot and took the best place by the stove. The camp learned to say the name gently, as to an animal, and was "
     "astonished how well that worked."),
    ("*", "", "A STORY IN SENTENCES",
     "On the third night each person at the fire told one piece of a story about {A}, no more than a sentence, going "
     "round, and the sentences did not agree. A fish that grew every year. A boot lost in a river. When it came to {B} the "
     "circle went quiet, and {B} told only the last piece, which was true."),
    ("*", "", "FOUR BRICKS AND A PLANK",
     "{A}'s bootprint was in the dried mud by the well, a clear one with a notch in the heel. Someone laid four bricks "
     "around it and a plank above to keep off the rain, and the children walked a wide curve around the place from then "
     "on, the way you go around a sleeping person."),
    ("*", "", "THE WALK ROUND THE POSTS",
     "At dawn the camp walked the whole perimeter once, in a line, slowly and without talking, past each post and gate and "
     "corner where {A} had stood watch. At the last corner {B} stopped, and the line stopped behind. The dead field "
     "beyond the wire lay empty and still."),
    ("*", "", "WHAT WAS SHOUTED UP THE STAIRS",
     "Every morning the camp-keeper called out what {A} used to shout up the stairs at first light, word for word, in a "
     "flat voice, and the bunkhouse groaned the way it always had. It was not a prayer. It did the work of one."),
    ("*", "", "A JAR OF RIBBON AND SWEETS",
     "At the trading day each household traded a handful, and {A}'s share was set aside in a jar and spent in spring on "
     "something small and silly for the children: ribbon, a tin whistle, a bag of boiled sweets. Nobody said whose gift it "
     "was. The children knew."),
    ("*", "", "CHALK STARS OVERHEAD",
     "Someone climbed up with a nub of chalk and drew a small star on the rafters above {A}'s bunk. Soon every bunk in the "
     "row had one, a star for each person lost, until the ceiling looked like a clear night, and the children lay on their "
     "backs counting."),
    # ---- W
    ("W", "", "NAMES ON THE SCOREBOARD",
     "The old scoreboard at the end of the stadium still stood in its steel frame, and the clerks chalked the names of the "
     "dead on it, one to a line, in order of date. {A}'s went up in tall letters at the head of a new column. {B} held "
     "the ladder while the clerk wrote."),
    ("W", "", "THE RED SEAT IN ROW TWELVE",
     "In the lower stands one seat for each dead soldier was painted red, and nobody sat in it, not even the drunk on a "
     "Saturday night. {A}'s seat was ninth from the aisle in row twelve. {B} brought a cushion, which was against the "
     "rules, and the rule-keeper found something interesting in the sky."),
    ("W", "", "A TRAY AT THE HEAD OF THE TABLE",
     "At the mess hall a full tray was set at the head of the squad's table and left. A stray from the kennels ate it at "
     "midnight, and nobody drove the dog off. 'It will go to someone,' said the cook, and the next night set the tray out "
     "again."),
    ("W", "", "THE GAP IN THE FORMATION",
     "At morning formation the line closed up over the space where {A} used to stand, and on the sergeant's order the "
     "squad opened it again, a pace wide, and stood eyes front across it for the whole inspection. It lasted a week. "
     "Nobody complained, and the gap was the best-kept part of the line."),
    ("W", "", "RED OVER THE ROOFTOPS",
     "At midnight on the third night a flare went up from the stadium roof, red, in {A}'s name, and hung over the rooftops "
     "for a full minute. Isaac did not allow waste as a rule. The quartermaster signed it out as training."),
    ("W", "", "THE KENNELS LET OUT",
     "The kennel master let the dogs loose into the yard at dusk, as the FOB did for its dead, and the whole pack lifted "
     "its heads together and howled for {A}, a huge ugly honest noise that carried across the car park. {B} stood in it up "
     "to the knees and found it was a relief."),
    ("W", "", "CASINGS ON THE WIRE",
     "The squad hung one spent casing on the perimeter fence for {A}, a brass loop on a twist of wire, and when the wind "
     "got up the casings along that stretch of fence chimed together. It was the only music the FOB allowed after curfew."),
    ("W", "", "THE RENAMED PATROL",
     "The north patrol route was renamed {A}'s Walk on the duty board, in marker pen, and by the next day the name had "
     "stuck on the net. 'Patrol on {A}'s Walk, all quiet,' said the operator, and said it every call, a dozen times a "
     "night."),
    ("W", "", "THE LAST PACK IN THE STORES",
     "There was one pack of cigarettes left in the FOB stores, kept against an emergency nobody could name, and the "
     "sergeant broke it open for {A}. Every member of the squad lit one and held it unsmoked, burning down to the filter "
     "in the dark yard, a row of small red coals. Nobody coughed."),
    # ---- S
    ("S", "", "A WHITE SHELL ON THE LEDGE",
     "A white shell was set on the long house ledge for each of the dead, and {A}'s was the new one by the corner. {B} "
     "polished it every morning until the Elders pointed out that it had been white to begin with. That evening the "
     "Elders themselves moved it a little nearer the light."),
    ("S", "", "THE NAME TO THE TIDE",
     "At the turn of the tide the faithful stood in the shallows and said {A}'s name to the water, one after another, "
     "softly, in an order nobody had planned. The tide did not seem to mind. When it came to {B} the water was at the knee "
     "and cold, and {B} said the name loud."),
    ("S", "", "A STONE FOR EVERY YEAR",
     "A stone for every year {A} had lived went onto the cairn on the headland, carried up by whoever had known {A}. It "
     "took the whole day, the old with small stones and the young running with big ones. By evening the cairn stood "
     "higher than a person, and the wind had to go round it."),
    ("S", "", "THE ANSWER THE DEAD CANNOT GIVE",
     "At dawn roll the watch whistled each name, and whistled {A}'s too, and in the silence after it the whole shore "
     "whistled back the answer the dead cannot give, together, softly, once. The Elder said it was not in the teaching. "
     "It was done again the next morning."),
    ("S", "", "CRUMBS AT THE ROOT",
     "At the evening meal each of the faithful broke a crumb from the loaf and set it aside, and afterwards the crumbs went "
     "into the earth at the foot of the Prophet's tree, a small dark handful for {A}. The birds got most of them. The "
     "Elders held this to be right."),
    ("S", "", "ONE NOTE FROM THE BUOY BELL",
     "The bell on the old buoy was rung for {A}, a single note out over the black water on the quarter hour all night, by "
     "shifts of the faithful. {B} took the hour before dawn. The note carried further than anyone had thought it could."),
    ("S", "", "A HANDSBREADTH OF THE LONG CLOTH",
     "The weavers wove {A}'s colours into the long cloth in the meeting house, a handsbreadth of red-brown and grey in the "
     "pattern of the island's hills, one handsbreadth for each life. {B} sat with the shuttle in lap while the weaver "
     "worked, and was allowed to draw the last thread tight."),
    ("S", "", "THE LISTEN AT FIRST LIGHT",
     "At first light the faithful stood on the shingle in silence for as long as it took the sun to clear the water, "
     "listening for the Prophet's light. {B} listened for {A} instead. The Elder at the end of the line, who had heard worse "
     "prayers, let it be."),
    ("S", "", "WATER UP THE CARVED STEPS",
     "The carved steps up to the chapel were climbed barefoot for {A}, one person at a time through the whole day, each "
     "carrying a handful of seawater. The stone ran dark and wet. By dusk the last in line was {B}, who poured the water "
     "at the top and sat there until the stars came out."),
]

# ---------------------------------------------------------------- grief.vow
POOLS["grief.vow"] = [
    ("*", "", "THE CHARCOAL MAP",
     "{B} drew every nest, den and sleeper's hole anyone had ever reported on a plank in charcoal and hung it in the "
     "gatehouse. It took four nights and a great many arguments. Whoever came in with a new place found a stub of "
     "charcoal and {B} waiting, and the plank slowly went black."),
    ("*", "", "STAND STILL, BREATHE THROUGH THE MOUTH",
     "{B} took the recruits into the dark storeroom with a bell on a string and showed them how a Clicker hears: stand "
     "still, breathe through the mouth, set down one foot at a time. Three failed. {B} made them do it again. Nobody "
     "complained, because everyone had heard how {A} died, or enough of it."),
    ("*", "", "NOBODY GOES ALONE",
     "{B} wrote on the board by the gate in letters a hand high: NOBODY GOES ANYWHERE ALONE. The quartermaster objected "
     "that there were not enough people. {B} said then there would be less going. The sign stayed up, and was obeyed, and "
     "in time was painted over in a nicer hand."),
    ("*", "", "A DOOR GOES SECOND",
     "From the next raid on {B} would not go through a doorway first or last, only second, one hand on the shoulder of "
     "whoever went ahead. It was a foolish rule and everyone took it up. A scout asked why second. 'So someone has a "
     "hand on me,' said {B}, 'and I on someone.'"),
    ("*", "", "CHARCOAL BETWEEN THE LAYERS",
     "{B} spent three nights sewing masks of layered cloth with charcoal between, testing each in a smoking barrel with a "
     "lid, and rejecting most. The rest went out at the gate with one rule: wear it before the door, not after. Nobody "
     "had to ask what had been learned, or at what price."),
    ("*", "", "THE PLAIN ACCOUNT",
     "{B} gave the recruits the plain account of how {A} died, no softening, standing at the front of the cold barn. A "
     "boy at the back was sick. {B} waited, handed the boy a cloth, and went on to the end. 'That is what it looks like,' "
     "{B} said, 'so you will know it.'"),
    ("*", "", "A HAND HIGHER",
     "{B} dug post holes on the weak side of the camp, a spade's depth at a time, from before dawn, and set the posts "
     "true with a stone and a nail on a string. The ground was hard. By the end of the week the fence stood a hand "
     "higher and {B}'s palms were open, and {B} said it was not enough."),
    ("*", "", "FOUR IN THE MORNING",
     "{B} began waking at four to walk the perimeter alone in the black, learning every sound the camp made in sleep: the "
     "loose shutter, the drip off the gutter, the wire singing. Anything out of tune would be heard first by {B}. The "
     "night sentries took to leaving a hot cup on the corner post."),
    ("*", "", "TIN BELLS ON THE OUTER WIRE",
     "{B} strung tin bells on the outer wire, one to a hand's width, and tested them with a thrown stone from three "
     "sides until the sound ran to the gate like a wave. 'Now nothing comes quietly,' said {B}, and looked at nothing in "
     "particular."),
    ("*", "", "THE MORNING ROUND OF WRISTS",
     "Every morning after that {B} walked the bunk rows with a lantern, checking wrists and necks, firm and quick, with "
     "the cook trailing behind with a bucket of water. Complaints were heard and met with the same words. Nobody would "
     "hide a thing again if {B} could help it, and the camp, grumbling, grew grateful."),
    ("*", "", "THE FLAT LIGHT",
     "{B} claimed the first watch of dusk, the worst hour, when the light goes flat and shapes stop being shapes. Night "
     "after night {B} stood at the same loophole with the same cold tea. Whatever the hour had taken, {B} told the "
     "loophole, it would not take another, not while someone was looking."),
    ("*", "", "A CARPET OF BOTTLES",
     "{B} laid a shed floor with bottles and tin cans, a carpet of noise, and made every raider cross it in socks, one at "
     "a time, for an hour a day. Most of them broke something. 'The floors out there are worse,' said {B}, and went back "
     "to laying out more bottles."),
    ("*", "", "THE ROPE ON THE STAIRS",
     "{B} began tying the squad together on stairwells, waist to waist, ten feet apart, and the habit came to be "
     "called {B_his} rope. It was a nuisance on corners. Within the month it saved one person on a rotten stair, and "
     "after that nobody cursed it."),
    ("*", "", "EVERY WAY OUT",
     "{B} walked every building the camp used and wrote the exits on a slate: every door, window, hatch and fire stair, "
     "with a rule beside each for where to go. The squads learned the slate by heart, and {B} tested them in the dead of "
     "night with a bell. 'If there is a second way out,' said {B}, 'someone will use it.'"),
    # ---- W
    ("W", "", "THE POST AT THE RIVER",
     "{B} asked for the post at the river border, the empty stretch where the Scars crossed at night, and carried a cot "
     "and a flask out to the sandbag nest. The sergeant approved the transfer without comment and with a small salute. "
     "The post had been dull for a year. It stopped being dull on the second night."),
    ("W", "", "HOLD STILL",
     "{B} asked the armourer for the long rifle with the worn stock and for the high roof on the east side, and spent four "
     "hours a day on the range learning to hold still. The armourer said a quarter inch was good enough. {B} said it was "
     "not. The armourer put the rifle in {B}'s hands and said, 'Then hold still.'"),
    ("W", "", "THE ISLAND CROSSING ON THE TABLE",
     "In the intelligence tent {B} stood over the map of the island crossing until the officer on duty offered a chair. "
     "{B} took notes in a hand that shook with something other than fear, and traced the water route twice with a pencil. "
     "'You will get your turn,' said the officer. 'I know,' said {B}, and folded the map."),
    ("W", "", "THE FLARE CARRIER",
     "{B} volunteered to carry the flares on the night raids on the Scars' camp, six to a satchel, the heaviest and "
     "slowest job on the squad. Nobody else wanted it. {B} wanted it above everything: from the back of the line, with "
     "the light in hand, a person could see everyone's backs."),
    ("W", "", "A BOOK OF WHISTLE CODES",
     "A trader had sold the FOB a book of Scar whistle codes, a bad copy with half the pages gone, and {B} took it up to "
     "the roof and studied it by lamp, whistling quietly. By the end of the week {B} could tell one coming from two "
     "coming from fall back, in the dark. The dogs, hearing it, grew restless."),
    ("W", "", "WHAT THE NORTH WALL HEARD",
     "{B} went to the north wall at night and said what {B} thought of the Scars across the dark ground, loudly and "
     "fluently, for an hour. The wall guard let {B} finish. When {B}'s voice cracked the guard put a canteen in "
     "{B_his} hand and observed that the Scars had not understood a word, but the dogs had, and approved."),
    ("W", "", "A SILENT BIRD, A NEAT ROOF",
     "{B} took the recruits out onto the stadium ramps and taught them the signs of a Scar ambush: the silent birds, the "
     "scrape of a bone whistle, a rooftop that was too neat. Two recruits quit by the second week. {B} did not mind. "
     "Those who stayed could see further, by month's end, than most of the veterans."),
    ("W", "", "THE LEAVE CHIT, IN FOUR",
     "{B} tore the leave chit the sergeant slid across the desk in half, and then in four, and dropped the pieces in the "
     "bin. 'Rest is for after,' said {B}. The sergeant said that was what people said until they fell over. {B} signed "
     "on for three raids running, and the sergeant, after some thought, signed on too."),
    # ---- S
    ("S", "", "THE EDGE BLESSED AT LOW TIDE",
     "{B} brought a machete down to the flats at low tide and asked the Elder to bless the edge, and the Elder, after a "
     "long look, did, saying the old words over wet sand while {B} knelt. The blade was good already. {B} wanted the "
     "words on it for the Wolves to hear in the dark."),
    ("S", "", "A VOW FOR THE WIND",
     "{B} climbed to the headland and whistled the vow into the wind, as the faithful do for what they cannot say, a long "
     "fall of notes ending on a hard one. The Elder, listening from the path, did not call it a prayer. It was something "
     "older, which the Prophet had also known."),
    ("S", "", "WAX AND A NAME",
     "{B} waxed a new string for the bow every night after prayers, working the wax in with a thumb and murmuring a name "
     "at each pass. At that rate a string would last a month, and at any other, a year. The Wolves would not know the "
     "difference, {B} said, until the first arrow."),
    ("S", "", "ON THE STONE TILL THE LAMP WENT OUT",
     "{B} knelt on the stone in the little chapel from dusk until the lamp burned dry, saying nothing aloud, hands open. "
     "The Elder who came at dawn found {B} still there, grey and upright, and sat on the step instead of waking {B}. "
     "'The Wolves will answer for it,' said {B} at last, in a voice scraped thin."),
    ("S", "", "THE OLD WAR CHANT",
     "{B} learned the old war chant from an Elder who had last sung it before the island had a wall, a rough slow thing "
     "in the throat, and sang it on the shore at night until the voice broke. The young people at their fires hushed one "
     "another to listen. Afterwards two of them asked to be taught."),
    ("S", "", "THE PIT IN THE REEDS",
     "{B} dug a pit in the reeds along the shore path where the Wolves' scouts came ashore, lined with sharpened stakes "
     "and covered with sedge, working at low tide in the dark. It took five nights. {B} checked it every dawn and told "
     "nobody but the Elder, who nodded, and said that prayer for the stakes could be arranged."),
    ("S", "", "COUNTING THE LIGHTS ACROSS THE WATER",
     "From the cliff {B} could see the lights of the mainland across the water, the cold white glare of the Wolves' camp, "
     "and counted them every night, writing the number on the rock in charcoal. The number changed. {B} learned which "
     "nights it fell, and brought that to the Elders, who listened more closely than they let on."),
    ("S", "", "THE TILLER, NOT THE OAR",
     "{B} offered to row the scouts across to the mainland in the black before dawn, a long cold crossing with muffled "
     "oars and no light, the most dangerous seat in the boat. The Elders gave {B} the tiller instead of an oar. The "
     "crossing was made in perfect silence, and {B} brought the boat back by the first grey."),
]

# ---------------------------------------------------------------- grief.end.ok
POOLS["grief.end.ok"] = [
    ("*", "", "THE SHUTTERS ON THE OTHER SIDE",
     "{B} opened the shutters on {A}'s side of the long room for the first time since, and the whole bunk row blinked in "
     "the sudden light and dust. A neighbour coughed. {B} stood in the cold clean air with both hands on the sill, "
     "breathing, and it was nothing, an open window, and the first nothing in a long time."),
    ("*", "", "TWO GREEN HOOKS",
     "{B} planted the seeds {A} had left in a cracked pot on the sill and forgot about them for a fortnight. Then the cook "
     "shouted from the other end of the room, and {B} came to look: two green hooks, bent over, beginning to unfold. "
     "'Beans,' said the cook. {B} watered them with the whole mug, and then with a second."),
    ("*", "", "A LULLABY ACROSS THE AISLE",
     "{B} taught the lullaby {A} used to hum to a frightened recruit who could not sleep, a line at a time, whispered "
     "across the aisle. By the third night the recruit sang it back, flat, and slept. {B} lay awhile listening to the "
     "room breathe, and slept soon after."),
    ("*", "", "A NAME FOR THE BABY",
     "A baby born that month in the south hut was given {A}'s name, and the mother asked {B} to hold the child at the "
     "naming. {B} held the baby as if carrying a lit lamp across a windy yard. The baby caught a finger and had no "
     "intention of letting go, and {B} did not ask it to."),
    ("*", "", "TAR TO THE ELBOWS",
     "The corner of the roof above {A}'s old bunk had leaked for two winters. {B} went up on the first dry morning with a "
     "bucket of tar and a stack of shingles, and sat astride the ridge hammering, humming, and swearing. By noon the "
     "dripping had stopped. {B} came down tarred to the elbows and very hungry."),
    ("*", "", "A PATCH OF TYRE ON THE SOLE",
     "{B} resoled the boots of the new arrival by the stove, with a patch of tyre rubber and a great deal of "
     "patience, saying nothing of the fact that it was how {A} had resoled {B_hers}, years back. The new arrival "
     "said thank you. {B} said it was nothing, and knew exactly what it was."),
    # ---- W
    ("W", "", "THE ORDER OF THE PARTS",
     "{B} showed the replacement, a recruit with unsteady hands, how to strip and clean a rifle: brush, oil, the cloth "
     "through the barrel once and once only. It was {A}'s routine, to the order of the parts. By the time the recruit "
     "had it right {B} had stopped noticing whose it was, and for once the not noticing felt like a gift."),
    ("W", "", "A ROUND PAID FOR AT THE MESS",
     "At the mess hall {B} stood with a tin cup and announced, in a voice that carried, that {A} had owed the squad a "
     "round for eleven months and {B} was paying. A roar went up that the stadium itself would have envied. Cups were "
     "filled with the last of the barley beer, and {B} bought the second round too."),
    ("W", "", "ALL FOUR VERSES",
     "On the long walk back from the river post {B} sang the patrol song, the dirty version, all four verses, and the squad, "
     "who had not heard it since, joined in at the chorus without being asked. The corporal pretended not to hear. The "
     "corporal was seen mouthing the second verse."),
    # ---- S
    ("S", "", "THE FIRST NET OF THE SEASON",
     "{B} went out in the first boat of the netting season, a duty {A} had always taken, and drew the net up wet and heavy "
     "and silver in the dawn. One big fish flapped on the planks. 'For the table,' said {B}, and the whole boat cheered "
     "it as though it were an Elder."),
    ("S", "", "THE LONG CALL, TAUGHT",
     "A small child pulled at {B}'s sleeve to be taught the long whistle, and {B} knelt on the shingle and showed the "
     "shape of the lips and tongue and breath. The child managed a squeak. {B} whistled the full call back, as {A} had "
     "taught it, and the whole beach turned to look, and nobody stopped {B}."),
    ("S", "", "A LAUGH IN THE CHAPEL",
     "A stumbled word from an old Elder at evening prayer made {B} laugh out loud in the chapel, a loud and helpless "
     "bark. The faithful went still. Then the Elder laughed too, and then the whole room, a long wave of it. It seemed "
     "to {B} that the Prophet's light could stand a good deal of joy."),
]

# ---------------------------------------------------------------- grief.kid
POOLS["grief.kid"] = [
    ("*", "Bkid par", "THE SPOON IN THE POCKET",
     "{B} carried {A}'s spoon in a pocket, a bent tin one, and ate every meal with it, even soup, even bread. The cook "
     "offered a clean spoon and {B} looked at it as if it were a stranger and held on to the bent one. In the end the cook "
     "stopped offering and began, quietly, to polish the bent one every night."),
    ("*", "Bkid par", "A SLATE OF QUESTIONS",
     "{B} kept a slate of questions for {A}, written in chalk by the stove: Is it dark? Does it hurt? Can {A} see the "
     "camp from there? The cook rubbed the slate clean each night, against the rules, and each morning it had new ones. "
     "Nobody was cruel enough to answer them with the truth. Everybody was kind enough to read them."),
    ("*", "Bkid sib", "A FORT WITH TWO DOORS",
     "{B} built a fort out of blankets and chairs behind the stove, and it had two doors, and the second was for {A}. "
     "Anyone who tried to crawl in through it was turned back with a stern look. The grown people made their way in by the "
     "first door, one at a time, and sat on the floor, and said it was a fine fort."),
    ("*", "Bkid", "THE ANGRY KIND",
     "{B} did not cry. {B} kicked the fence, then the bucket, then the cook's shin, with a boot much too hard, and stood "
     "there in the silence waiting for the punishment. The cook said nothing, lifted {B} like a sack of meal, and carried "
     "{B} to the pantry, where there was nothing to break, and sat down on the floor too."),
    ("W", "Bkid par", "A SMALL STIFF SALUTE",
     "{B} saluted every soldier who walked past, small and stiff, with the wrong hand, just as {A} had been saluted. The "
     "soldiers saluted back, correctly, with straight faces, all through the afternoon, and one sergeant stopped dead and "
     "saluted twice. By evening {B} had been saluted by the whole yard."),
    ("W", "Bkid sib", "THE RADIO WITH NO INSIDES",
     "{B} found an old radio with no insides in the supply room and talked into it every night under the blanket, "
     "quietly, a report on the day: what the dogs did, who cried, what was for supper. The night sentry heard through the "
     "wall and, at the end of the second week, said into the dark: 'Copy that.'"),
    ("S", "Bkid par", "THE SHELL AT THE EAR",
     "{B} sat on the shingle holding a big shell to one ear for hours, listening for {A}'s voice in the sound of the sea. "
     "The older children said it was only the water. {B} said so was {A}, a bit, and that was fine. The Elder who minded "
     "the little ones sat down beside {B} and, after a pause, held out a hand for the other shell."),
    ("S", "Bkid sib", "WHISTLING FOR TWO",
     "{B} whistled the pair's call on the shingle, the one that went up and waited for an answer, and then whistled the "
     "answer in the other voice, gruff and a little off, the way {A} always did it. It was a lonely thing to watch. The "
     "other children did not tease. One of them whistled the answer too, and then they took turns."),
]
