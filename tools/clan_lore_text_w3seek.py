"""Wave-3 clan lore text: seekers (arrive, ask) and week beats 2-12."""
POOLS = {}

POOLS["seek.arrive"] = [
    ("*", "", "THE KEY THAT FITS NOTHING HERE",
     "{A} wears a house key on a bootlace, for a door in {A_from} that fell in years ago. On the first evening {A} "
     "tried it in every lock the camp has, politely, one after another: the pantry, the tool shed, the cook's tin "
     "box. None turned. \"There were two keys,\" {A} said. \"{Q} has the other.\" If anyone finds a key that looks like "
     "it, we're to tell {A}."),
    ("*", "", "HALF A COIN",
     "{A} put half a coin on the table, sawn clean through, the cut edge still bright. {Q} has the other half. They "
     "cut it the night before they were parted. The quartermaster turned it over with one finger and said anyone "
     "coming through the gate with the matching half gets walked straight to {A}'s bunk. That's an order, and I've "
     "put it here so nobody forgets it by next week."),
    ("*", "", "SEVEN KNOTS IN A STRING",
     "{A} has a length of tarred string with a knot for every winter since {Q} was last seen. Tonight {A} tied the "
     "seventh, with {A_his} teeth. A kid asked what for. \"Counting,\" said {A}. \"I haven't run out.\" Seven winters. "
     "I'd have guessed three."),
    ("*", "", "A NAME INKED IN THE COLLAR",
     "{A} came in wearing a coat too big in the shoulders. The quartermaster offered to unpick the lining for "
     "patches and {A} said anything but the collar. Inside it, in laundry ink gone brown, is {Q}'s name. Three "
     "winters now."),
    ("*", "", "THE SECOND BOWL",
     "{A} has been setting a second bowl and spoon at supper, at the empty space between {A_him} and the wall. Says "
     "nothing about who it's for and acts like it's a camp custom. Nobody asked. Tonight is the third night and "
     "somebody has shoved the bench up so the gap is gone, and somebody else put a heel of bread in the bowl. I'm "
     "annoyed, because I'm fairly sure that was my heel of bread."),
    ("*", "", "A SUN WITH A FACE",
     "{A} pinned a drawing above the bunk today. It's on the back of a calendar page: two people holding hands in "
     "front of a house, and a sun with a face on it. {Q} drew it, {A} says, a long time before all this. Two "
     "splinters of wood hold it up. The kids lined up underneath and traced the rays in the air without touching, "
     "which is more manners than they show at meals. If the roof leaks on it we're all in trouble."),
    ("*", "", "A GAP LEFT IN THE FENCE",
     "{A} walked the fence on the first morning and found a place where two posts have rotted through, and asked the "
     "guard not to mend it. \"{Q} won't use the gate,\" {A} said. \"{Q_He} never could stand being looked at coming "
     "in.\" So the guard tied a rag to the gap-post instead and goes to check it every dawn. A hole in the fence is a "
     "hole in the fence, and I said so. I was outvoted by a rag."),
    ("*", "", "PENCIL IN THE MARGINS",
     "{A} reads aloud from a paperback with the cover gone, since every margin is crowded with {Q}'s pencil: "
     "arguments with the author, sums, a recipe, the word \"no\" underlined twice. A bus ticket marks the page. The "
     "cook asked to borrow it and {A} said yes, but only to read in the room, where {A} can see it. The cook read it "
     "standing up and didn't skip the margins. I've been meaning to ask for a turn myself."),
    ("*", "", "THE GAME LEFT STANDING",
     "{A} chalked squares on the end of the common room table, set out bottle caps, and plays both sides, because "
     "{Q} was the better player and the board looks wrong with one hand. On the third morning one of the other "
     "side's caps had moved in the night. {A} never found out whose hand it was. {A} answered the move, and the next "
     "morning there was another. I'm not going to look into it. Some games shouldn't be inspected."),
    ("*", "", "A SPARE PAIR OF SPECTACLES",
     "{A} carries a second pair of {Q}'s spectacles in a dented case, one lens cracked, the arms bent to fit a head "
     "{A} hasn't seen in years. The mender offered to pin the crack. \"Leave it,\" said {A}. \"It's how they'll be "
     "known.\""),
    ("*", "", "LIFTING THE THIRD BOARD",
     "Wherever they lived, {Q} hid things under the third floorboard from the window, and {A} asked our leave to "
     "lift that board in every hut, in case {Q} had sheltered here once and left something. It was a foolish "
     "request. We said yes. By the end of the week half the common room floor was up, and under it were a tin of "
     "buttons, two letters nobody could read, and a dead mouse in a sock. The carpenter put the boards back in "
     "careful rows and numbered them in chalk."),
    ("*", "", "ONE RED MITTEN",
     "{A} carries one red mitten, the other lost at a checkpoint the day {A} and {Q} were parted. The quartermaster "
     "pointed to the nail by the gate where lost things hang and held out a hand for it. {A} shook {A_his} head. "
     "\"It's not lost,\" {A} said. \"It's waiting.\" So the quartermaster hammered in a bare nail beside the others, and "
     "left it empty."),
    ("*", "", "THE LAST ARGUMENT WAS ABOUT A BUCKET",
     "{A} asked for the heaviest job in camp, hauling water from the cistern, and now does it at dawn with a yoke "
     "across both shoulders. The last thing {A} and {Q} said to each other was a quarrel over whose turn it was with "
     "the bucket. \"I'm paying it off,\" {A} told the cistern keeper. People have offered to take one end of the yoke "
     "and {A} says no every time and fills the bucket to the brim. Somebody should tell {A} the bucket isn't keeping "
     "score. It won't be me."),
    ("*", "", "NOT ONE THING CHANGED",
     "The barber cuts every newcomer's hair against lice. {A} said no: comb it through with vinegar, but don't cut. "
     "\"{Q} will be looking for this face,\" {A} said. \"I'd like it to be the face.\" The barber was about to argue, "
     "then put the scissors in a jar and spent an hour in the yard with the fine comb while the kids watched like it "
     "was a show. I would have cut it. I'm glad I'm not the barber."),
    ("*", "", "A SPIRAL ON EVERY HINGE",
     "{A} offered to mend whatever's broken in camp and signs every job with a small spiral scratched near the edge, "
     "the mark {Q} put on all {Q_his} work. A hinge. A pot handle. A bucket bail. A month on there's a spiral on "
     "half the metal in camp, and the traders carry our pots down roads {A} will never walk. \"Somebody will wonder,\" "
     "said {A}. I wonder already. What kind of person marks every hinge?"),
    ("*", "", "AN OLD DOG AT THE GATE",
     "{A} arrived leading a grey-muzzled mongrel on a length of rope. It's {Q}'s dog. Every pair of boots that "
     "crossed the gate, the dog lifted its head and then put it down again. The cook said dogs forget. \"Not that "
     "one,\" said {A}. At the sixth pair of boots the old dog stood up completely and the whole yard held its breath, "
     "and the boots belonged to the water carrier. I had to leave the yard for a minute."),
    ("*", "", "THE FULL ADDRESS",
     "{A} gives the house where {A} and {Q} last lived the way a postal clerk would: street, number, the colour of "
     "the door, the name of the neighbour with the bad hip. {A} says it to every trader that comes through, in the "
     "same order, until the traders can say it back. One of them said the street's burned since. \"Then tell them "
     "that,\" said {A}. \"Tell them where to look instead.\""),
    ("*", "", "TO SAY FIRST",
     "The cook found a ration slip under a bowl and brought it to me because it looked like a list. It's {A}'s, "
     "headed \"to say first\", the handwriting getting smaller with every line. The name of the camp. Who is dead. "
     "That the dog is well. That {A} is not angry. The last line is a question, crossed out and written again: \"Did "
     "you eat?\" I put the slip back exactly as it was."),
    ("*", "", "TWO SHORT AND ONE SLOW",
     "{A} knocks on the gatepost every morning: two short, one slow. It's a knock from {A_from}, and {Q} would "
     "answer with the same three from the other side of any wall. The sentry started knocking back from inside, as a "
     "courtesy. A week later the whole watch answers, post to post along the fence, and the knock goes round the "
     "camp every dawn. I can't sleep through it now. Not complaining, just reporting."),
    ("*", "", "THE RED STAR IN THE SOUTH",
     "{A} has picked a star to wait under. It's the low red one in the south, the one {A} and {Q} agreed on years "
     "ago as the place to meet if they were ever split up. Every night {A} climbs onto the common room roof to find "
     "it. The sentry asked which one, so {A} pointed, and by the next watch the sentry was looking at it too. By the "
     "end of the week the whole watch had a name for it and nobody can say who chose it. I think it's silly. I "
     "looked at it twice myself."),
    ("W", "", "SECTION 312, ROW F, SEAT 14",
     "New arrival, {A}, still had the ticket stub, soft as cloth: section 312, row F, seat 14, of the stadium that's "
     "now our FOB. On the first evening {A} climbed up through the rain-dark plastic to that exact seat and sat in "
     "it. Season tickets, once, {A} and {Q}, every home game, the same two seats. {A} watched the empty field until "
     "the floodlights came on. If {Q} is alive and anywhere close, that is where {Q} would think to look, and I've "
     "told the gate to let {A} sit there as long as {A_he} like{A_s}. I have a feeling I'll find {A} up there in the "
     "cold tomorrow too."),
    ("W", "", "A CHANNEL LEFT ON",
     "{A} came to the radio room today and asked us to keep one set tuned to an old channel, one {A_he} used as a "
     "kid with somebody {A_he} grew up with. It's twelve years out of date. {A} paid for it with the last of {A_his} "
     "batteries. The signaller grumbled about the drain, then turned the dial a notch to be sure, and left it. Now "
     "the room hums static to nobody all night, and every time the pitch changes the signaller makes a pencil mark "
     "on a card. Fine by me, as long as the batteries aren't ours."),
    ("W", "", "THE EXTRA NAME IN THE OATH",
     "Swearing-in on the ramp this morning. The recruits said the oath together: for Seattle, for the Front, to the "
     "last. {A} said it with them, and at the end, under the noise, said one more name. Isaac was up front with the "
     "dog handlers, much too far off to hear. He looked straight at {A} anyway. The sergeant keeping the roll put a "
     "tick beside {A}'s name. I'd like to know what the tick means and nobody will tell me, so I'm going to assume "
     "it's a good one."),
    ("W", "", "TAPE ON THE LOCKERS",
     "In the old home-team locker room, where the Front sleeps in shifts, every locker has a strip of tape on the "
     "door with a name in marker: the players first, then the dispossessed who followed them, a name written over a "
     "name. {A} read every one, door by door. Not one was {Q}'s. {A} wrote it on a fresh strip anyway and stuck it "
     "on a locker nobody had claimed."),
    ("W", "", "THE LISTENER",
     "{A} asked to go on the salvage crews, the ones that work the flooded blocks for copper and tins. Sergeant said "
     "the first week is all digging. {A} dug. By the fifth day the crew was calling {A} the Listener, because in "
     "every kitchen {A} stands still for a full minute before touching anything. I think {A} is working out which "
     "doors are worth opening, and that every door in this district gets opened sooner or later. The crew says it's "
     "creepy. They also say the kitchens go faster."),
    ("W", "", "THE BIGGEST SIGN IN THE CITY",
     "{A} climbed the iron ladder behind the dead scoreboard with a pot of paint and a brush and wrote {Q}'s name "
     "across it in letters as tall as a person. Isaac allowed it, with one remark: the weather will take it. On a "
     "clear day it can be read from the water through glasses. The dog handlers have taken to pointing it out to the "
     "boat crews, as the one thing in the stadium that isn't for the war."),
    ("W", "", "THE FIRST ROLL OF THE FRONT",
     "The earliest muster of the Front, from the winter of the uprising, is kept in a tin trunk under the stands: a "
     "hotel register with ballpoint names in four hands. A clerk stood over {A} while {A_he} read it. Page after "
     "page, and a quarter of the names crossed out. {Q} wasn't among them. {A} read the crossed-out ones twice to be "
     "sure, and the clerk, who knew many of them, said who each one had been. Decent of the clerk, for a stranger's "
     "sake. I've decided I don't mind clerks."),
    ("W", "", "A PASSWORD WITH A NAME IN IT",
     "{A} asked the gate sergeant if today's password could be {Q}'s name. Sergeant said no, and fair enough: a "
     "password a stranger could guess is no password, and the Scars listen to everything. This morning the word of "
     "the day was something {A} let slip about {Q} at the fire last night, a private joke, and not even a good one. "
     "The sergeant didn't explain and {A} didn't ask. I was standing right there and I still can't tell if that was "
     "a kindness or a mistake."),
    ("W", "", "TWO LONG, A SHORT, TWO LONG",
     "{A} borrowed a shuttered lantern and went up the east wall at dusk, flashing it across the flooded blocks in a "
     "pattern from when {A_he} {A_was} young that means home: two long, a short, two long. We told the sentries it "
     "was a drill. No answer. But the sentry on the next post flashes it back every night now, to the empty water, "
     "and has the rhythm right. Damn fool thing. I wouldn't stop it for anything."),
    ("W", "", "A LINE ON EVERY RATION SLIP",
     "The QM has a little hand press for stamping ration slips, and after some persuading let {A} set one line of "
     "type: \"Anyone knowing {Q}, ask for {A} at the FOB.\" It goes out with every supply sack to the outposts on the "
     "south road. It comes back stained with grease and thumbprints, and nobody has written back. The QM keeps the "
     "line locked in the press and wipes the type every month. That's more patience than I'd have."),
    ("S", "", "THE BOAT WITH TWO NAMES",
     "{A} asked the boatwright for the old skiff nobody wanted, patched it with pitch, and burned {Q}'s name into "
     "the bow beside its own with a hot iron. It's the first boat on the island to carry a human name. The Elders "
     "hold that boats are named for the Prophet's virtues, and they thought about it for a night and then let it "
     "stand. It sits at the end of the landing and takes the rain. {A} sits in it most evenings, and nobody asks "
     "why. The boatwright says the pitch will hold through the winter if nobody sits in it, so I expect a quarrel."),
    ("S", "", "SLACK WATER AT THE SOUTH SPIT",
     "The oldest fisher told {A} that the island can only be landed on by night, at slack water, on the south spit. "
     "So at every slack, dusk or dawn, {A} stands on the spit with a shuttered lamp in case a boat comes. In all the "
     "fisher's years nobody has come that way but seals. Tonight the tide was over {A_his} boots. I took down a "
     "blanket. {A} thanked me and stayed where {A_he} {A_was}."),
    ("S", "", "THE BUNK BY THE MAINLAND WINDOW",
     "{A} traded a week of bread and the bunk by the stove to the old weaver for the bunk under the only window in "
     "the sleeping hut that looks back at the mainland. The weaver agreed at once, delighted, the cheat. From the "
     "new bunk {A} can see the grey far shore and the line of the ferry route. Every morning {A} is awake before "
     "light with a hand flat on the cold glass."),
    ("S", "", "THE HYMN IN THE WRONG TUNE",
     "{A} sings the evening hymn to a tune from {A_from}, slow and rolling, with an extra rise at the end of each "
     "line. The hymn-leader corrected {A}, gently. \"No,\" said {A}. \"That's how {Q} sang it.\" And went on. A week "
     "later the faithful on {A}'s bench are singing the rise too, shyly, and the hymn-leader has let it go. I still "
     "prefer the old tune. But I would sooner hear a wrong hymn sung with love than a right one sung asleep."),
    ("S", "", "THE POLISHED TIN",
     "We keep a square of polished tin by the longhouse door, the only mirror on the island, for the newly cut to "
     "check their cheeks. On the second morning {A} looked into it for a long time, then asked the hymn-leader "
     "whether a face can change so much that {Q} would walk past it on the shore. The hymn-leader said the face is "
     "the least of what is known. {A} nodded and looked again anyway. I'd have looked too."),
    ("S", "", "THE SMOKEHOUSE DOOR",
     "Every boat that comes to the island stops at the smokehouse to trade, so {A}, new among us, asked for the work "
     "of turning the fish there, in the smoke and the heat with a rag over the mouth. {A} comes out each evening "
     "grey with ash and smelling of oak. Every boatman gets the same question across the racks, and a hot fish off "
     "the rack for the answer, whatever it is. It costs us a lot of fish. The Elders haven't complained. The boatmen "
     "are starting to look forward to it, and I'm told a few of them now give a real answer."),
    ("S", "", "THE WORST OAR",
     "{A} asked for a place on the supply boat and was given the worst oar, the one that bites. That's a month now "
     "of rowing to the mainland camps and back, and the blisters are all the same raw red. At every landing {A} is "
     "first out of the boat, oar still in hand, asking the faithful on the shingle. By the third trip the helmsman "
     "had moved the best oar to {A}'s bench without a word. Nobody told the helmsman to. I think better of the boat "
     "crew for it. The bad oar went to the next newcomer, as is only fair."),
    ("S", "", "WHOSE KNIFE",
     "{A} asked tonight who cuts the cheeks of the new faithful at the mainland camps. Whoever holds the knife that "
     "season, we said, and every hand cuts a little different, a curl here, a hook there. One of the old women sat "
     "down with {A} and drew the patterns in the ash, one after another. It took me until the third pattern to see "
     "why {A} wanted them: if {Q} ever comes back wearing one, {A} wants to know whose knife it was. That is a hard "
     "thing to learn for one face."),
    ("S", "", "BEADS FOR THE BOATS",
     "{A} keeps a cord and strings a bead on it for every boat that lands, black for supply boats, white for "
     "fishers. A month in, it's too heavy to wear. Not one boat carried {Q}. {A} won't take a bead off: a no has to "
     "be kept too, or the next boat thinks it is the first."),
    ("S", "", "THE WASHING SPRING",
     "The washing spring below the longhouse is where the best news on the island comes from. {A} knelt among the "
     "women the first morning with a bar of salt soap and a question, and was scolded for scrubbing too hard and "
     "shown how. A week on, {A} knows the whole shore's gossip, and a better way with a collar, and nothing at all "
     "of {Q}. We keep telling {A} that is a decent week's work. I'm not sure {A} hears us."),
]

POOLS["seek.ask"] = [
    ("*", "", "A MARK ON THE DOORPOST",
     "{A} stood against the doorpost and had a scout scratch a line level with the top of {A_his} head, and another "
     "a hand above it: {Q}'s height. \"When you find someone you can't name,\" {A} said, \"lay them against the line.\" "
     "It's a way to say no to a body, kindly, before hope can argue."),
    ("*", "", "READ THE WALLS",
     "{A} copied three lines of {Q}'s handwriting onto a scrap of card, the way {Q} looped every g, and asked the "
     "raiders to read the writing on walls, because people leave messages where they shelter: names, arrows, \"gone "
     "north\". \"Compare it,\" said {A}. For a month the squad has stood in empty rooms reading other people's scrawl "
     "by lamplight, and brought back rubbings of four. None matched. I've seen the rubbings. Somebody's spelling is "
     "awful. The best of them says 'gone to the river, back soon', which is not what I'd write if I were hiding."),
    ("*", "", "THE SAME SCAR",
     "{A} rolled up a sleeve at the table and showed the squad a long ridge of old burn on the forearm. \"{Q} has the "
     "same, in the same place,\" {A} said. \"We reached for the same pot.\" Now whenever a raider meets a stranger with "
     "an arm to show, out it comes: \"That's a burn. Is it from a stove?\" The squad is a little embarrassed by now. "
     "Nobody has stopped."),
    ("*", "", "A DOUBLE STITCH",
     "{A} picked the sole of an old boot apart on the table to show the squad the stitch inside, a close slanting "
     "double stitch that {Q} used on every pair {Q_he} ever mended. \"If you find a cobbler,\" said {A}, \"or a boot "
     "that's been resoled.\" The raiders spent a fortnight turning over boots in cleared houses. One came back with a "
     "sole that was nearly right and put it in {A}'s hands without a word. It wasn't. {A} kept it anyway, on the "
     "shelf over the bunk."),
    ("*", "", "THE DRAWER BY THE STOVE",
     "{A} told the squad where {Q} would leave a message, if {Q} ever had: the drawer nearest the stove, under the "
     "string and the spare candles. Since then, in every kitchen the squad clears, somebody opens that drawer first, "
     "before the shelves, before the cellar. So far they've found string, a tin of buttons, a child's tooth in an "
     "envelope, and once a note signed with a name that wasn't {Q}'s. They brought that back anyway and pinned it on "
     "the board. I'd have thrown it away. That's why I don't clear kitchens."),
    ("*", "", "THE SAME WINTER",
     "A raider who spent the same winter in the same district as {A} sat up with {A} one evening, and they went "
     "through that winter street by street, trading what each remembered: which bridge was closed, where the soup "
     "line ran, the day the water failed. Somewhere in the second hour they worked out they had stood in the same "
     "queue. Neither could remember faces. {A} wrote down the street anyway, and the raider drew the queue on the "
     "map from memory, the people as small ticks. Nothing came of it. Still the best night this month."),
    ("*", "", "BREAD FOR THE FAR SIDE OF THE BRIDGE",
     "Before each raid {A} presses a twist of bread into every raider's hand and names a place: \"Eat it on the far "
     "side of the second bridge. That's where {Q} would go.\" The raiders eat the bread on the far side of whatever "
     "bridge they reach, second or not, and look about while they chew. It's not much of a search and everybody "
     "knows it. The habit has lasted all winter, and I like it."),
    ("*", "", "ONE STREET OF MY OWN",
     "The lead agreed to one condition and no more: on every raid, one street of {A}'s choosing, picked from the map "
     "the night before, gets walked at the end if the squad has light and breath. {A} chooses carefully, a different "
     "street each time, with a reason written beside it. By autumn the squad had walked fourteen of {A}'s streets, "
     "and the lead has started, without a word, to leave the end of each raid a little room. Fourteen streets nobody "
     "would otherwise have walked."),
    ("*", "", "THE COAT FOR THE FIRST STRANGER",
     "{A} gave a raider a spare coat, rolled tight, to hand to the first shivering stranger on the road, with two "
     "questions only: where have you been, and whom did you meet. \"Someone may have done as much for {Q},\" {A} said. "
     "The coat went to a traveller at a ford who had met nobody. The traveller kept it anyway and asked the raider "
     "what {Q} looks like, for next time. Not a bad return on one coat."),
    ("*", "", "THE QUESTION IN ANOTHER TONGUE",
     "{A} taught the squad one sentence in the language {A} and {Q} spoke at home, one that only a handful of people "
     "in this country still use, and drilled them in the yard until the vowels were right. \"If you hear it "
     "answered,\" {A} said, \"you'll know.\" The raiders have said it to strangers at fords and in markets. Mostly they "
     "get stares. Twice they got a smile that was the wrong one, and the raider reported it faithfully, as asked. "
     "That's more discipline than I thought they had."),
    ("*", "", "A LIST OF THEIR OWN",
     "The raiders have started handing {A} names of their own: a daughter on the Tacoma road, a brother last seen at "
     "Bremerton, a friend from a bar in Ballard. {A} took a clean sheet and wrote them all, the missing of the whole "
     "squad, a page long by dusk, and pinned it by the door next to {Q}'s. \"It's easier to ask for twelve,\" {A} "
     "said, \"than for one.\" True. I'm adding my own tomorrow."),
    ("*", "", "THE CHIMNEY COUNT",
     "{A} asked the raiders to note every chimney with fresh smoke they see from a rooftop and mark it on the map "
     "with a small dot, because people who are hiding still have to cook. By the first frost the map by the door was "
     "freckled with dots, a whole scattered population nobody knew was out there. None of them {Q}. The lead copied "
     "the map and said it's the best thing anyone has brought the squad all year."),
    ("*", "", "THE ODD BUTTON",
     "{Q}'s coat had four black buttons and one brass one off a uniform, sewn on by {A} in a hurry the winter they "
     "parted. {A} drew it on the table with a finger: five circles, one with a ring round it. \"Look at the buttons,\" "
     "said {A}. For a month now, raiders passing a stranger's coat look at the buttons first, and the strangers, "
     "noticing, button up. I find that funny."),
    ("*", "", "FOLLOW THE WATER",
     "{A} gave the squad one rule about {Q}: when lost, go downhill, go with the water, until you meet a river or a "
     "sea. It has got the two of them lost as often as it has saved them. The raiders have started reading maps "
     "differently, along culverts and creeks, checking where the drains come out. They've found a good many things "
     "at the mouths of drains, none of them {Q}'s, and learned a bit about what a city sheds. Mostly I wish they "
     "hadn't told us. The lead wants the mouth of every drain in the district marked by spring."),
    ("*", "", "EYES, NOT PROMISES",
     "A raider shifted a pack and said, \"I can't promise anything.\" \"I didn't ask for a promise,\" said {A}. \"I asked "
     "for your eyes. Promises are for people who can keep them.\" The raider chewed on that for the length of a road, "
     "and at the next ford, unprompted, crouched and read every print in the mud before standing up. When the squad "
     "got in, the raider's first words to {A} were a list of everything the eyes had seen, down to the heron."),
    ("*", "", "TEN MORE MINUTES",
     "{Q} said one thing, always, when it was time to go: \"Ten more minutes, then we run.\" {A} taught it to the "
     "squad as a joke, and then, once the joke was over, as an instrument. In markets and at fords the raiders say "
     "it aloud in passing, to nobody, and watch the crowd. Mostly it gets a laugh. Once it made a stranger go very "
     "still, and by the time the raider turned, the stranger was gone. That one I'd like to follow up."),
    ("*", "", "THE YARD PATROL",
     "The camp's kids have formed a patrol and sworn, on a rope knotted between two posts, to report every new face "
     "in the yard to {A}. They run the yard in twos with sticks, pointing at tinkers and cats. Not one new face has "
     "been missed. Reports reach {A} from dawn to dark, and every child gets thanked with a straight face. I "
     "couldn't keep mine straight."),
    ("*", "", "THE SKETCHBOOK OF STRANGERS",
     "One raider draws, badly, for comfort, and keeps a sketchbook of the faces seen on raids, dead and living, in "
     "soft pencil. {A} asked to look and was handed the book without a word. {A} turned every page, studying each "
     "face the way you check a coin, and stopped at one a long time. \"No,\" said {A}. \"But the ear is right.\" The "
     "raider drew the ear again, bigger, and gave {A} the page."),
    ("*", "", "A KNOCK AT THE BUNK FRAME",
     "{A} pays the night sentry in dried plums to knock twice on the bunk frame whenever a squad comes in with a "
     "stranger in tow, at any hour. The sentry says that happens once a season. In the first month it never did. "
     "Still {A} wakes a little before the hour the squads usually come in and lies there, eyes open, listening. I "
     "told {A} the plums are wasted. {A} said the plums are cheap."),
    ("*", "", "THE CIRCLE THAT WIDENS",
     "{A} pinned a loop of string to the map where {Q} was last seen and swung the other end round in a circle, a "
     "day's walk for someone tired and hungry. The raiders check everything inside it. Every week {A} lets the "
     "string out a finger's width, and the circle is creeping across the map toward our own walls. \"One day,\" said "
     "{A}, \"the circle will be big enough to include us.\" I measured it. Another month at this rate."),
    ("W", "", "THE FIREFLY ON THE WALL",
     "The oldest of the old Fireflies here says that in the fight years people who wanted to be found painted a "
     "small firefly on a wall at the edge of town: a blob with a wing. {A} drew it on a slate for the squads. \"Check "
     "the corners of cleared towns,\" said {A}. \"Under the eaves.\" The squads found three, faded to ghosts, and one "
     "that looks newer. {A} went to see them all and was careful not to hope. I'd have gone along, but I'm no good "
     "at not hoping either."),
    ("W", "", "NOT AN ORDER",
     "The lieutenant said it plainly: no, a squad can't be ordered on a detour for one person's search, not in the "
     "middle of a war. {A} said that was fair. The lieutenant looked at the roster, and the map, and the clock, and "
     "added that a squad is free to take its own road home within an hour of the plan. That evening the squad chose "
     "the long road by the old ferry. The vote took four seconds. I counted."),
    ("W", "", "SIZE NINE AND A HALF",
     "{A} asked the supply sergeant to check the boot book, where every pair issued to a recruit goes down by size, "
     "for anyone with {Q}'s size, nine and a half. The sergeant had a good many names. Then the sergeant asked how "
     "{Q} walks, wrote the answer down, and put it to the whole issue queue next morning. First time anyone here has "
     "treated a boot size as a lead. It's thin, but it is a lead."),
    ("W", "", "A VERSE IN THE MARCHING SONG",
     "The squads sing a long cadence on the drill field, a verse for every person who joined or fell, and {A} asked "
     "leave to add a line. The sergeant made {A} sing it twice, flat and loud, then put it in at the end of the "
     "third verse. A month later the whole field sings {Q}'s name at dawn drill without knowing whose it is. Not "
     "allowed on a raid, for the noise, so on the road the squad hums it."),
    ("W", "", "THE SMUGGLER AT THE LOW DOCK",
     "The smuggler at the low dock knows every boat and every name that moves on the water, and for a tin of tobacco "
     "will say what's in it. {A} went along on a supply run and waited at the end of the pier with the tin in both "
     "hands. The smuggler listened, took the tin, and said slowly that there are places the Front never goes, and "
     "that someone answering to {Q}'s description might have passed through one. First time anyone has said might. I "
     "don't trust the smuggler, but I'll take might."),
    ("W", "", "THE COURIER'S SATCHEL",
     "The couriers run notes between the stadium and the outposts on the south road, legs like wire, and {A} presses "
     "a page into every satchel: a few lines, a name, a description, and \"please read at supper\". The outposts do "
     "read it at supper. Answers come back, none useful, written on ration stubs, all starting the same way: \"Sorry. "
     "Not here.\" {A} keeps every one in a biscuit tin. I have counted thirty-one."),
    ("W", "", "THE LATRINE QUEUE",
     "Longest wait in the whole FOB is the line for the east latrines at dawn, a hundred people with nowhere else to "
     "be, and {A} has stood in it every morning for a week with a mug and a question. It's the one place in the "
     "stadium where everyone is equal and almost everyone talks. {A} has collected a recipe, a love story and a "
     "rumour about a priest. On the sixth day somebody said, \"Did you say a limp?\" Best news yet. I'm going to find "
     "out who said it. Tomorrow I'm standing in that queue myself, with a mug."),
    ("W", "", "A PUP WITH A NAME",
     "The kennel master let {A} name the runt of the litter, and {A} gave it {Q}'s name. A joke the first week. By "
     "the third it was the name shouted a hundred times a day across the yard, over the wire, down the tunnel, with "
     "a whistle after it, and the handlers who yell it have gone gentler without noticing. {A} stopped flinching at "
     "it around week four. Sometimes {A} says it back to the pup. Ask me, that is the best-loved animal on the FOB."),
    ("W", "", "A POSTSCRIPT ON EVERY LETTER",
     "Half the squad can't write, so {A} writes their letters home, to Tacoma, to Bremerton, to farms up the Skagit, "
     "at a crate in the mess tunnel with a stub of pencil. On every letter {A} adds a last line in the margin: a "
     "name and a question. They went out on the next convoy. Replies are coming back, thick with news of the "
     "writers' families, and in the margin of one a single line: \"Ask at the ferry.\" That's the first real lead this "
     "season, so I've told the lieutenant."),
    ("W", "", "NIGHT WATCHES FOR QUESTIONS",
     "{A} offered to take the night watch off any raider who'd ask {Q}'s name at every post on the next patrol. They "
     "agreed, one after another, and by the end of the first week {A} was standing four watches in a row on the wall "
     "in a blanket, red-eyed and half-frozen. The raiders asked. They came back and said so, and {A} said thank you "
     "and took the next watch. Some of them lied, I'd bet. I'm not going to say who."),
    ("S", "", "THE FIRST BOWL FOR THE RETURNING",
     "{A} was given the ladle at the shore, where the broth pot hangs for patrols coming off the water. The rule is "
     "that the returning eat first and speak after, and {A} keeps it: the question waits behind each bowl. When the "
     "spoons are down, {A} asks it gently of every tired face and is answered gently. \"No,\" they say, one after "
     "another. \"Not yet.\" The word is new, and {A} filled the next bowl a little fuller for it."),
    ("S", "", "THE ROLL OF THE LEFT",
     "We keep a spoken roll of those who have gone from the faithful, the apostates, name and year, held in the "
     "oldest memory on the island. {A} asked the roll-keeper to say it through, all of it, and sat on the stones "
     "from dusk until the stars. The roll-keeper said it once without a break, and once again slower. {Q}'s name was "
     "not in it. {A} told me later it had been worse to hope than to hear it. I had not thought of that."),
    ("S", "", "THE FLETCHER'S EYE",
     "{A} laid a single arrow found on the shore on the fletcher's bench and asked which camp made it. The fletcher "
     "turned it under the lamp and said the feathers were grey goose, bound with gut, notched the mainland way. "
     "Then, to {A}'s surprise, the fletcher said goose fletching is traded at only three camps, and scratched their "
     "names into the bench with the point of an awl. Three camps. It's a shorter list than we had."),
    ("S", "", "THE WAY-HOUSE FIRES",
     "We keep way-houses along the mainland shore, low sheds where a traveller can lie by a fire, and every patrol "
     "knows them by heart. {A} asked which of them keep a fire burning all night and which have a cold hearth, and "
     "the patrol captain, surprised, told {A}. Then {A} asked that every patrol carry a word to the keepers: {Q}'s "
     "name, a description, and an invitation to a bowl on the island. The captain agreed. It costs us a sentence."),
    ("S", "", "A MAP CUT IN BIRCH BARK",
     "The patrol's tracker cut a map of the coast in birch bark with a bone awl, every inlet and spit, to show where "
     "a person could walk dry-foot. {A} knelt over it by the fire and marked the places {Q} might have gone with a "
     "sooty finger. The tracker said nothing and burned a small notch beside each one so the marks would not rub "
     "out. By morning the bark was full of notches and the tracker had a plan. I'd back that tracker over anyone's "
     "guess. Notch for notch, the most careful plan we've had all year."),
    ("S", "", "THE SCOUT WHO WATCHES THE STADIUM",
     "A scout who had been lying in the reeds across from the Wolves' stadium, watching the lines of the dog yard, "
     "came back half-frozen, and {A} fed the scout in the longhouse. {A} asked whether anyone in the Wolves' lines "
     "walks like {Q}: a slight drag, a hand to the hip. The scout, who had looked at nothing else for a month, said "
     "yes. Then, seeing {A}'s face: \"A hundred of them do. It's a stadium.\" {A} laughed and covered {A_his} mouth. "
     "First time I've heard {A} laugh."),
    ("S", "", "WHAT DID THE ROAD SHOW YOU",
     "The Elders put the same question to every patrol that comes home: \"What did the road show you?\" The answers "
     "are all weather, tracks, sick trees. {A} asked, in the quiet after, whether they might add two words. The "
     "oldest Elder thought about it, and the next patrol was asked: \"What did the road show you, and whom?\" For a "
     "long time the answers were still about the weather. But the patrols have begun to look."),
    ("S", "", "MUSHROOMS FOR A QUESTION",
     "The foragers' baskets came back from the forest full of mushrooms, and {A} swapped a question for every basket "
     "at the gate, before any reached the cook. The foragers had been so far in that the road was only a rumour. "
     "They said people go to the forest to be alone. \"If {Q} had come, we'd have seen smoke,\" one said. \"We saw "
     "none.\" {A} took the basket in both hands and carried it to the cook as carefully as an egg."),
    ("S", "", "A STONE IN THE SHOE",
     "The oldest Elder told {A} that hope is a stone in the shoe: every step teaches it again. {A} thought about "
     "that, standing very straight, and said then {A_he} would walk lame. The Elder smiled, which is rare, and laid "
     "a hand on {A}'s shoulder. \"The faithful have always done so,\" the Elder said. \"Nobody walks to the sea without "
     "a pebble.\" Then {A} went down to the shore, where the patrol was beaching, and asked."),
    ("S", "", "WHICH PRAYER",
     "At evening prayer an Elder asked whether we should pray for the living or the dead. {A} said neither. \"Pray "
     "for the road, and whoever is on it.\" The longhouse murmured it back, and the patrols took it out with them in "
     "the morning as a charge."),
]

POOLS["week.2"] = [
    ("W", "", "GEESE OVER THE FIELD",
     "A wedge of geese came over the stadium so low that drill stopped mid-step and sixty heads tipped back "
     "together. The sergeant let it run to the end of the line before barking, and the bark had no heart in it. By "
     "evening the recruits were arguing over which way was south. I told them it doesn't matter, the geese know. "
     "They did not accept this."),
    ("W", "", "GREEN TOMATOES UNDER THE STANDS",
     "We picked the last tomatoes green, ahead of the first frost, and laid them out on newspaper in the dark under "
     "the south stands. The cooks check them every morning like patients. Not one is red yet. Everything the {n} of "
     "us are hoping for this month rides on a tomato, which says a lot about October."),
    ("W", "", "WASPS ON THE BREAD",
     "Drunk wasps on the bread again. They're slow with the cold nights and furious about it, and one stung a "
     "recruit on the lip at breakfast. We all eat with a hand over the plate now. The cook says the first hard night "
     "will finish them off. I hope so, I'm tired of picking them out of my cup. It's the worst of the wasps' season, "
     "so eat early, cover your cup, and don't swat one when your hand's full of bread. The cook has already put in a "
     "request for a net over the serving table, and the quartermaster has written it down, which means the answer is "
     "no."),
    ("W", "", "THE SCOREBOARD SHADOW",
     "By noon the shadow of the dead scoreboard reaches the fifty-yard line, and it's longer every day. The drill "
     "sergeants have moved morning exercises an hour into the sun to keep the recruits warm. Nobody has said it's "
     "autumn. The shadow said it, and that's good enough for me. Warm clothes next. I'll put in the request."),
    ("S", "", "THE SWALLOWS HAVE GONE",
     "The swallows left the eaves this morning, all at once. Just a row of empty mud cups under the roof. The "
     "children counted them, got it wrong, counted again. Fourteen. I counted too."),
    ("S", "", "SPIDER CRABS",
     "The crab pots came up heavy with spider crabs, clacking and furious, and the children carried them up the "
     "shingle in pails with their fingers well back. First catch in weeks that wasn't thin. A boiling pot stood on "
     "the landing until dusk and the whole island ate with its hands. I had four legs and the claw. Her Light is "
     "generous when it wants to be."),
    ("S", "", "THE COVE IS CLOSED",
     "The Elders closed the bathing cove at the south end today, with a rope across the path and a small bare stone "
     "hung on it. The water has stopped being kind. Nobody grumbled. I'll miss that cove until spring."),
    ("S", "", "SEEDS ON THE BEAMS",
     "Seeds are drying on the longhouse beams in paper twists: beans, squash, the small red kale, each twist notched "
     "with its keeper's mark. An Elder said a seed hung in autumn is a prayer with a date on it. {n} of us walk "
     "under them every morning. I have started touching the beam as I pass. It's a silly habit. I'm keeping it."),
]

POOLS["week.3"] = [
    ("W", "", "BUCKETS HAVE NAMES",
     "Every leak in the east tunnel has a bucket under it now, and every bucket has a name: the Drummer, the "
     "Preacher, Old Faithful. There's a rota chalked on the wall for emptying them. At night the drips keep three "
     "different times and nobody sleeps through all of them. I got the Preacher at 0300 and nearly tripped over it, "
     "which I think was deserved."),
    ("W", "", "BLUE BREAD",
     "Bread went blue in two days in this wet. The bakers scrape every loaf and nobody asks what they're scraping. "
     "Mine had a green edge today. I ate it."),
    ("W", "", "THE SCRAPER BAR",
     "Iron bar bolted across the gate arch floor. Every boot gets dragged over it. The rasp is awful, but mud is a "
     "way into the tunnels for everything. By day three I'd started to like it."),
    ("W", "", "MOTHS IN THE FLOODLIGHT",
     "The floodlights pulled a blizzard of moths out of the wet dark tonight. Pale wings in the beams, drifting like "
     "snow that has somewhere to be. I stood my post under the white cones with my collar up and let them land on "
     "me. I'd say it's the last soft thing of the year, and I'd rather it didn't end."),
    ("S", "", "THE TIDE ON THE STEPS",
     "The tide came up over the lowest landing step and stayed there. We hauled the boats higher on their rollers "
     "and doubled the ropes. All night the water sucked and slapped at the stones, and {n} of us slept lightly, each "
     "of us knowing where the nearest dry plank was. The Elders say it will drop back. I'd like to see that."),
    ("S", "", "BRACKEN FOR THE BEDS",
     "We carried bracken down from the headland for the hut floors. The old women say it sleeps longer than "
     "feathers. I tried it. I slept to the second bell and the children had to wake me."),
    ("S", "", "ACORN FLOUR",
     "Acorns soak three days in a net sack in the stream to lose the bitterness. The flour is grey and sour but it "
     "fills a stomach. The Elders call it the gift of the oak. We say thanks."),
    ("S", "", "DYE VATS AT THE WEAVERS' SHED",
     "The dye vats at the weavers' shed are boiling again: onion skin, oak gall and ash. The cloth comes out the "
     "colour of wet earth and that's what we'll all be wearing. No other dye lasts a winter, and no other colour "
     "hides so much. The weavers say nobody has complained, which is a lie, but a polite one."),
]

POOLS["week.4"] = [
    ("W", "", "BREATH ON THE LENS",
     "Sentries keep their scopes inside their coats now. One breath clouds a lens, one minute out and it ices. The "
     "clink of eyepieces on buttons is the sound of the night watch this month."),
    ("W", "", "CARROTS IN SAND",
     "The cooks packed carrots in damp sand in barrels along the old equipment tunnel. A sergeant is posted to see "
     "nobody pulls one early. It's the only thing in the stadium anyone guards with a straight face, and I've seen "
     "them guard a tin of beans with a grin. Orange crowns in the gloom. I walked past twice today just to look. I "
     "do get the joke of guarding vegetables while the east wall has a gap. Isaac stopped at the barrels twice this "
     "week and said nothing. If he says nothing a third time, I think the sergeant should be worried."),
    ("W", "", "SALT ON THE RAMP",
     "Black ice formed on the stadium ramp overnight and the stretcher teams went down it like a sledge. Then a "
     "pallet of road salt turned up in the vehicle bay, God knows from where, and it went over the slope by the "
     "shovelful. The salt hissed. By evening the ramp ran with brown water and nobody had fallen. Good enough for a "
     "Tuesday."),
    ("W", "", "THE FLAG COMES DOWN",
     "The halyard of the stadium flag snapped in the cold and the cloth came down in a stiff heap on the roof. "
     "Nobody went up to put it back. For two days we had a bare pole against the sky, and everyone walked under it "
     "like they hadn't noticed. Then somebody climbed up with a rope and pliers and fixed it and wouldn't say a word "
     "about it. Fine by me."),
    ("S", "", "THE BOATS ARE PUT TO BED",
     "We turned the boats keel-up on trestles today. The shore looks bare, a row of black bellies. The fishers "
     "touched each one as they passed. End of fishing till spring. I don't like how quiet it is."),
    ("S", "", "HENS IN THE LONGHOUSE",
     "The hens were brought into the longhouse to roost in the rafters, away from the foxes on the headland, and now "
     "they drop their opinions onto the Elders' bench. {n} of us have learned to shake the straw before we sit. The "
     "Elders are being very patient about it. I think they like the company."),
    ("S", "", "SHEEP DOWN FROM THE HIGH FIELD",
     "The flock came down from the high field at dusk, a long dirty river with a single bell in it, and we drove "
     "them into the walled yard behind the huts. The children counted by heads, then by bell, then by breath. Same "
     "number both times. Thanks be, because I would not have wanted to go back up there in the dark. One ewe with a "
     "torn ear came in last, limping, and is in the corner of the yard now with an old blanket. The shepherd says "
     "the ear will mend. I'd say that goes for all of us."),
    ("S", "", "FISH ON THE DRYING RACKS",
     "Split fish are hanging in rows on the drying racks. The smoke from the damp driftwood fires lies across them "
     "in a low band, and the whole shore smells of the winter to come. The children stood under the racks and "
     "breathed it in with their mouths open. I told them to stop. I did it too, when they weren't looking."),
]

POOLS["week.5"] = [
    ("W", "", "BOOT GREASE FROM THE POT",
     "The cooks' skimmings went into a tin this week instead of the dogs' bowls, and the tin went to the boot line, "
     "where the squads work the grease into the leather with their thumbs. The dogs are sulking. The boots kept the "
     "wet out for a week. Dogs can be bribed with scraps tomorrow. Boots can't."),
    ("W", "", "A FOX AT THE FENCE",
     "Fox tracks circled the dog line in the first snow, three times round, ending at the wire. Nobody shot the fox. "
     "The handlers say anything wild that dares the stadium has earned a night. Agreed."),
    ("W", "", "TRAYS DOWN THE AISLE",
     "Someone found a stack of plastic mess trays, and by noon recruits were riding them down the snowy aisle of the "
     "upper deck, one after another, shrieking. The sergeant stood at the bottom with a clipboard to take names. "
     "Then the sergeant went down it. Third in line. I took no names. I'd like that on the record."),
    ("W", "", "CHIMNEY FIRE IN THE TUNNEL",
     "A stovepipe fire lit up the east tunnel this afternoon, soot and sparks and a roar in the iron, and the "
     "buckets went hand to hand down a long line. Nobody was burned. The tunnel will stink of soot for a week and "
     "everything we own is wearing a grey film. Whoever packed that stove too tight, we know who you are, and so "
     "does the sergeant."),
    ("S", "", "BOWSTRINGS UNDER THE COAT",
     "Cold makes a bowstring brittle, so the watch keeps their spare strings coiled against their chests, under the "
     "coat. Every morning somebody tests a string between thumb and finger, the way a baker tests bread. Two went on "
     "the wall this week. We lost a night's sleep and found the cause: they'd been kept in the hut, not on the body."),
    ("S", "", "FISH HARD AS SLATE",
     "The first of the dried fish came down off the racks, hard as roof slate. We shaved it with a knife into curls "
     "and passed it round on a plank. The children sucked one curl for an hour. Salt and smoke and sea. The Elders "
     "say it's a winter's worth of promise, and I'd like to ask which month it promises."),
    ("S", "", "GULLS ON THE CHIMNEY",
     "Gulls crowd the longhouse chimney at dusk, a dozen on the warm stones, puffed up and grumbling. The Elders "
     "left them. A warm place is a warm place. I said I'd eat one. I was looked at."),
    ("S", "", "SHUTTERS IN THE NORTH WIND",
     "The north wind found every loose shutter on the island and the huts clapped and rattled all night like a bad "
     "audience. This morning we went round with wedges of driftwood. {n} of us slept the second night deeper than "
     "the first, so the wedges worked. Somebody check the shutter on the Elders' hut, it's still banging."),
]

POOLS["week.6"] = [
    ("W", "", "THE CAT ON THE RADIO",
     "A grey tom has taken to sleeping on the back of the radio set in signals, where the valves run warm, and "
     "nobody will own up to the cat. The signaller moves the cat to read the dials. The cat moves back. By the sixth "
     "week the roster lists a signal officer, and it has fur."),
    ("W", "", "SHIRTS THAT STAND",
     "Washing hung in the yard froze solid inside the hour, shirts and trousers standing upright on the line in the "
     "shapes of whoever wore them. Recruits walked among them on the way to the latrines and saluted, as a joke. The "
     "sergeant came by at dusk and saluted too, and nobody laughed, because it wasn't a joke any more. I don't like "
     "it. Take the washing in."),
    ("W", "", "THE SCRAPE OF SHOVELS",
     "Dawn starts with the scrape of shovels, the drill field being cleared in a line, recruits shoulder to shoulder "
     "like a long slow combing. There was a bet on who'd finish first, settled with a bottle cap. Under the snow the "
     "ground is black and steaming. {n} of us stood on it with our boots smoking, and I thought, we should do this "
     "every morning. Don't tell the sergeant I enjoyed it, but I did. A whole field, clear in a single morning, and "
     "we did that, and nobody died. If the days could all end like that I'd be out there with the shovel."),
    ("W", "", "A ROTATING WATCH",
     "Backs scorched, fronts frozen. Every squad in the tunnel turns in a slow circle in front of the stove, a few "
     "degrees at a time, like meat on a spit. The sergeant calls it a rotating watch. Whoever stops turning is the "
     "one, the sergeant says, who gets cold, and there's no arguing with that. Fine, I'm turning."),
    ("S", "", "SALT-STIFF ROPES",
     "The ropes on the landing stiffened with salt and ice, and the knots had to be cut, not untied. There's a pile "
     "of cut rope on the stones now, every end frayed in the same frozen splay. The Elders say new rope is a small "
     "price for an honest knot. Small, maybe. We have exactly one coil left."),
    ("S", "", "THE ICE LIFTS THE HULLS",
     "Ice rose under the hauled boats and the hulls creaked on their trestles all night. At dawn the children put "
     "their ears to the planks. They say the boats dream of water. I told them boats don't dream. I was told I was "
     "wrong."),
    ("S", "", "THE TURF ROOF FROZE",
     "The turf on the longhouse roof froze solid. The old women say that's the best roof there is, a lid of earth "
     "with the cold for rafters. They're right, it's warmer under it."),
    ("S", "", "SEALSKIN BOOTS",
     "The cobbler cut sealskin boots, fur turned inward, from the hides we saved in autumn, and the shore is going "
     "about in a soft mincing waddle. They smell of the sea. {n} of us wore them to bed last night, and nobody who "
     "owns a pair will trade. I asked the cobbler for mine by name. The list is long."),
]

POOLS["week.7"] = [
    ("W", "", "WHITTLED THINGS",
     "Little whittled things are turning up under pillows: a wooden dog, a pine ring, a spoon with a face, each "
     "wrapped in magazine paper. Nobody says who made them. Everybody knows whose hands are cut."),
    ("W", "", "A LAMP ACROSS THE WATER",
     "Every night at the same hour a lamp shines from a high window on the far shore of the flooded blocks, a yellow "
     "square that lasts a quarter hour and goes out. The sentries watch for it now. Nobody knows whose it is, and "
     "nobody wants to know. I want to, and I'll say that here, even if I'll never say it at the post."),
    ("W", "", "TEA THAT FROZE",
     "Tea set down at the gate froze before anyone could lift it, a brown disc stuck to the tin. The quartermaster "
     "no longer tells recruits to drink it hot. They drink it fast."),
    ("W", "", "THE ECHO IN THE BOWL",
     "On the stillest night of the seventh week a shout from the east tunnel came back off the upper deck, three "
     "times, clear as a bell, and the whole camp lay listening. A recruit tried a name. It came back whole. After "
     "that, quietly, others tried theirs. I tried mine. We'll need to remember this when the weather turns, because "
     "that echo carries too far."),
    ("S", "", "SPRUCE IN THE RAFTERS",
     "Spruce boughs from the mainland shore were hung in the longhouse rafters, and the dark smells of resin for a "
     "week now. The old women say something green indoors in the longest cold is half a prayer. I'd say it's a whole "
     "one, and I don't think the Elders will mind."),
    ("S", "", "THE SEA SMOKES",
     "On the coldest night the sea steamed, white vapour lifting off black water in slow columns, as if the whole "
     "strait was on fire. We stood on the shingle in blankets and watched. Nobody spoke till it was gone. I can't "
     "tell you what I thought, only that I felt very small, and glad to be among the faithful."),
    ("S", "", "DRIED BERRIES LIKE COINS",
     "The last jar of dried berries was handed out one at a time, each placed in a palm like a coin. The Elders took "
     "theirs last. Mine lasted ten minutes."),
    ("S", "", "ASH ON THE SHORE PATH",
     "Ash from the hearths was spread along the shore path where the ice had turned it to glass. By evening the "
     "whole line from huts to landing was grey and gritted. {n} of us walked it twice a day and the ash held. We "
     "call ash the oldest grip. I didn't slip once, and I'd like to be thanked for that."),
]

POOLS["week.8"] = [
    ("W", "", "A SENTRY MADE OF SNOW",
     "A recruit built a sentry out of snow on the east parapet in the grey hour before dawn, coat and cap and a "
     "stick for a rifle. For most of a day patrols swung round to challenge it. When the sergeant finally spotted "
     "the joke, the sergeant said \"Stand easy\" to the snow. Whoever built it, come forward. You're on the roster for "
     "kitchen duty and I want to shake your hand."),
    ("W", "", "A SOUND LIKE A SHOT",
     "A sheet of glass in the old press box split in the cold with a crack like a rifle shot, and half the camp hit "
     "the floor. Nobody laughed till the dust settled. Then it was the best laugh of the week, and it went round "
     "twice. Somebody check the other windows. I'd rather a warning than another floor."),
    ("W", "", "THE LAST HONEY",
     "A tin of honey turned up behind the cook's flour. A spoon each, youngest first. The cook is in disgrace for "
     "hiding it and is also a hero. Both are true."),
    ("W", "", "FROZEN HAIR",
     "Wet hair freezes to the scalp in a minute at the gate. Recruits came in with crowns of white spikes, tapping "
     "them like bells. Somebody asked the medic for a remedy and was told: hats. The quartermaster said there are no "
     "hats. The medic said, then don't wash. I'm told that's now the official advice. Smell is a small price."),
    ("S", "", "THE SNOW OWL",
     "A white owl sat on the longhouse ridge three nights running, turning its head to follow the lamps. We left it "
     "a mouse on a plate. Gone by morning. I haven't asked who ate it."),
    ("S", "", "PANCAKE ICE",
     "The sea has thickened into round plates of ice that roll and clack together on the swell, pale as dinner "
     "plates, a long soft clatter along the tideline. It sounds like a hundred small hands clapping. The children "
     "collected the edges for drinking water. They had to be told twice not to go out on the plates. Three times, in "
     "one case."),
    ("S", "", "THE STORM'S WOOD",
     "A storm threw a forest's worth of driftwood up on the far beach, and we dragged it home on sledges in a long "
     "line, hauling by hand. {n} of us hauled until dark. My shoulders will complain tomorrow. But that's fire for a "
     "month in a single tide, and I'd haul it twice."),
    ("S", "", "BUNKS PUSHED TOGETHER",
     "This week the huts pushed their bunks together, four to a platform, to share the warmth. The nights are full "
     "of a low murmur of sleepers turning over. In the morning the blankets were in the wrong places, and we sorted "
     "them out with a laugh. I woke with somebody's elbow in my ear and a stranger's blanket on me. No complaints. "
     "Mine has a snorer on either side. I'd like to state that clearly, since nobody else will. The Elders have "
     "promised to split the platform when the cold eases, and I'll hold them to it."),
]

POOLS["week.9"] = [
    ("W", "", "SPEARS FROM THE STANDS",
     "As the thaw began the icicles came down off the east stand one after another, spears the length of an arm, "
     "shattering on the concrete. We've put up a rope and a line of chalk to keep the squads out from under them. "
     "Every loud crack from above is somebody's near miss. Stay behind the chalk. That's an order from me, and I "
     "don't even outrank you."),
    ("W", "", "RATS OUT OF THE BASEMENTS",
     "The thaw brought the rats up out of the flooded basements, sleek and shameless, and the dogs were let off the "
     "lines to hunt them across the field. Best day the kennels have had in months. The handlers kept a tally on the "
     "wall and lost count. Don't let the cook hear the number. They'll want to put it in the stew."),
    ("W", "", "BLACK WATER IN THE LOW TUNNEL",
     "Meltwater found the low tunnel under the south stands and stood a foot deep in the dark, so a hand pump was "
     "rigged to a bucket chain. All night the pump creaked and {n} of us took our turn on the handle. By morning the "
     "water had gone down a hand's width. A hand's width! Another night of that and we'd have floor."),
    ("W", "", "WHAT THE SNOW HAD HIDDEN",
     "The thaw gave back what winter hid on the field: a boot, a tin cup, a rifle sling, a dog's old bone. Each was "
     "picked up and read like a letter. The cup turned out to be the sergeant's, lost in the second week, and it was "
     "returned with a certain ceremony. I expect it'll be on a shelf for good. Who knew a cup could outlast the "
     "winter? Another thing: the thaw also gave back a glove, a small one, and nobody knows whose it is. It hangs on "
     "the wall now by the gate, and I expect that anyone who needs it will claim it."),
    ("S", "", "THE FIRST LARK",
     "A lark went up over the headland at dawn and sang a full minute, thin and mad. First sound in weeks with no "
     "use at all. The watchers couldn't stop smiling. Nor could I."),
    ("S", "", "SEEDS IN A SAUCER",
     "We set a few seeds from each twist in a saucer of damp wool by the hearth, guarded like babies. On the fourth "
     "day a bean split its coat. Half the island came to look. It's one bean."),
    ("S", "", "THE ROOF WEEPS",
     "The turf on the longhouse roof has thawed and is weeping, a slow brown drip onto the beds, and we move our "
     "blankets from place to place like a game of chairs. The old women say the roof is only letting go of the "
     "winter. For once the roof agreed with them. I've slept in four different spots this week and woken wet in two."),
    ("S", "", "WEEVILS IN THE FLOUR",
     "Weevils turned up in the flour this week, and the whole island sat and sieved it, handful by handful, onto "
     "cloths. What came through was grey and fine. What stayed behind was fed to the hens, who were delighted. I "
     "sieved for four hours. I'll be eating weevil in my dreams, and the hens will be eating better than I do."),
]

POOLS["week.10"] = [
    ("W", "", "THE MENDING HEAP",
     "A heap of mending the size of a dog has grown by the stove: sleeves, knees, a glove with no thumb. By the "
     "tenth week even the roughest hands can darn a heel. My first darn is on my own left foot, and it holds."),
    ("W", "", "NAMING THE SOUPS",
     "The cooks have started naming the soups, since the ingredients no longer tell them apart. Monday's Brown. "
     "Tuesday's Grey. Thursday's Brown Again. The names go up in chalk on a slate at the serving hatch and the line "
     "reads them out loud every day, very solemn. I like it. It's the only menu we have, and it's honest."),
    ("W", "", "THE BENT SPOON",
     "Two recruits went at each other in the mess over a bent spoon, shoving, shouting, gasping, until both were on "
     "the floor. The sergeant picked up the spoon, announced that it was now the sergeant's, and ate soup with it. "
     "The recruits watched. Then they started laughing. It's the best ruling we've had all winter. Damn good "
     "sergeant."),
    ("W", "", "A PATCH OF SUN",
     "At noon the sun came over the east stand for a quarter of an hour and lay on one patch of the tunnel floor, "
     "and every chair in the camp was dragged over to it. {n} of us sat there with faces turned up and eyes shut "
     "until the patch moved on. Nobody talked. Afterward we all felt about a degree warmer, which is not nothing in "
     "the tenth week."),
    ("S", "", "SPRUCE TIP TEA",
     "Gums started bleeding this week and the healer boiled spruce tips in the big kettle into a bitter green tea, "
     "one cup each, to be drunk in a single swallow. The children made faces. The Elders drank theirs first and made "
     "the same face. It stings. It's meant to, the healer says. I'll take bitter over bleeding."),
    ("S", "", "EMPTY HOOKS",
     "The lines have come up with bare hooks day after day now. The fish have gone deep, under the ice. The fishers "
     "baited the hooks with bits of their own bread and pulled them up clean. They baited them again this morning. I "
     "don't know what else you do. Do you think the fish can be talked up? The fishers don't."),
    ("S", "", "ONE SPOON FOR ALL",
     "Tonight one carved spoon went from hut to hut at supper, hand to hand, so that every bowl was eaten with the "
     "same spoon in turn. It was the Elders' idea. Nobody grumbled and nobody asked why. I took it after the old "
     "fisher. It was still warm."),
    ("S", "", "EARLY TO BED",
     "For a week now the whole island has gone to bed with the last light and risen with the first, and the huts are "
     "quiet by dusk. The Elders allow it. The longhouse lamp burns alone in the dark, and the watchers on the wall "
     "have the shore to themselves. I find I sleep better than I have since the harvest. Is it the cold or the "
     "quiet? It might simply be the lack of food. Early sleep means a longer night, and a longer night means longer "
     "prayers. The watchers keep both ends."),
]

POOLS["week.11"] = [
    ("W", "", "STARLINGS",
     "A cloud of starlings came down on the stadium field at dusk, a black rippling sheet over the white. Everyone "
     "on the wall stopped to watch. First birds in weeks that weren't gulls. I don't believe in signs. I wrote it "
     "down anyway."),
    ("W", "", "THE FIRST DRY NIGHT",
     "No drip fell in the east tunnel all night, and a few of us woke at the quiet and lay listening for what was "
     "missing. In the morning the buckets stood empty and some were turned upside down, which is as near to a "
     "celebration as the week allows. Someone should check the roof before we trust it, and I'm the someone."),
    ("W", "", "PACKED BAGS",
     "A packed bag has turned up under every bunk this week, tied with the same lengths of cord, boots on top. "
     "Nobody gave the order. {n} of us now sleep with a foot against our own. I put mine under the bunk too, and I'm "
     "not sure I'd have thought of it myself. Someone else did the thinking, and it was right."),
    ("W", "", "A CASK OF SALT",
     "The salvage crew rolled a cask of salt the last mile on its rim, and the whole tunnel stood round it. The cook "
     "knocked off the hoop and put a hand in. It ran through the fingers white and dry. Now we can keep meat, if we "
     "ever have meat."),
    ("S", "", "THE WIND HAS CHANGED",
     "The wind turned this week and came off the open water smelling of weed and cold iron, and every nose on the "
     "shore lifted. The old fishers say it's the first honest wind since the autumn. They also say it will bring "
     "ice. I'm told both can be true."),
    ("S", "", "A CATKIN",
     "A gray catkin showed on the willow by the spring, soft as a mouse's ear. Nobody has touched it. The children "
     "come every morning to look and go away without a word. Early for it, I think. I hope it knows what it's doing."),
    ("S", "", "SWEPT TO THE BOARDS",
     "Every hut was swept down to the bare boards this week and every blanket beaten on the shingle, the way you do "
     "before a visit. Nobody could say who was expected. The Elders walked the rows and nodded at each swept floor, "
     "and said a clean floor is a kind of welcome. I swept mine twice. It couldn't hurt."),
    ("S", "", "ARROWS BY THE HUNDRED",
     "The fletchers have worked day and night and the stacks of arrows along the north wall keep growing, white "
     "shafts in bundles of ten tied with hemp. {n} of us count them as we pass. The count is always bigger than the "
     "last. I don't count them for comfort. I count them to know what the Elders are expecting."),
]

POOLS["week.12"] = [
    ("W", "", "THE ROSTER IN INK",
     "The final duty roster went up in ink, the first ink of the winter, since pencil won't be needed again. Every "
     "name is in its place. A few are spelled wrong. Nobody has fixed them, and nobody should."),
    ("W", "", "EVERY STOVE AT FULL",
     "Whatever was left in the woodpile went into the stoves at once, and the east tunnel was warm for the first "
     "time since autumn, walls sweating, the smell of old paint rising. People took their jackets off. They sat with "
     "bare arms and looked at them. Burning the last wood for one warm night is probably a mistake. I've had worse."),
    ("W", "", "THE SUN OVER THE EAST STAND",
     "This morning the sun came up clean over the east stand with nothing in front of it, a fat red coin, and "
     "everyone on the wall stopped what they were doing. As sunrises go it wasn't much. It was ours. I took a long "
     "look, and I'm putting it in the book because I don't expect to see another one like it."),
    ("W", "", "SAME AS YESTERDAY",
     "The sergeants gave the morning briefing in one line: \"Same as yesterday.\" Best speech of the winter. The whole "
     "field heard it in silence, then went to work."),
    ("S", "", "THE SEED TWISTS COME DOWN",
     "The paper twists of seed were taken down from the longhouse beams and handed out to the huts, each to its "
     "keeper, in rows of cupped hands. The Elders said the seed is not ours but the spring's. {n} of us went out "
     "into the cold with it held against our chests. Mine is the small red kale. I'm carrying it against my skin so "
     "it stays warm. Spring will come, and I'll be there. It is a fair weight to carry."),
    ("S", "", "THE LOWEST TIDE",
     "Today the tide went out farther than anyone can remember and bared the old drowned road for a mile, black and "
     "weeded, the lines of the lost streets running into the grey. We walked out onto it in a long line and came "
     "back with wet boots and nothing in our hands. Why we did it, I couldn't tell you. The Elders went first, so we "
     "followed."),
    ("S", "", "THE THIRTEENTH WEEK",
     "A child asked an Elder what comes after the twelfth week. \"The thirteenth,\" said the Elder, \"with its own "
     "work.\" The child said it sounded tiring. The Elder agreed and went on mending the net."),
    ("S", "", "THE ELDERS KNOCK",
     "On the morning of the last day the Elders went from hut to hut and knocked once on every door and said "
     "nothing. Every time the door opened. Every time somebody stood behind it, awake, already dressed."),
]
