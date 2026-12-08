"""Wave-2 clan lore text: grief pools (numb, item, ritual, vow, end.ok, kid)."""
POOLS = {}

# ---------------------------------------------------------------- grief.numb
POOLS["grief.numb"] = [
    # ---- par: A is B's parent
    ("*", "par", "A PINCH, NEVER A SPOON",
     "{B} took {A}'s turn at the stew pot tonight, because nobody else on the rota knew how {A} made it. When the "
     "stew needed salt, {B} reached for the tin and stopped with the spoon halfway, because {A} always said \"a "
     "pinch, never a spoon\" in the same flat voice whenever anybody else cooked. {B} put the spoon back and used a "
     "pinch, and then had to go outside and stand by the water barrel for a while. {Cook} finished the stirring, "
     "tasted it and served it without any fuss. It was the best stew we've had this week, and {B} did not eat any of "
     "it. I'll keep {B} off the pot for a few days."),
    ("*", "par", "INK ON THE BACK OF THE HAND",
     "{B} hasn't washed {B_his} left hand in three days, because the last note {A} wrote on it is still there. {A} "
     "used to write on the back of {B}'s hand whenever {B} was rushing out: WATER, STRAPS, HOME BY DARK. The ink has "
     "faded to a grey smear, and yesterday {cook} saw it on the ladle and quietly handed {B} a different ladle "
     "without asking. {Medic} says the hand has a cut on the knuckle that will go bad if it stays dirty. I have no "
     "idea how I'm going to ask {B} to wash it."),
    ("*", "par", "THE JAR ON THE TOP SHELF",
     "{B} dragged a crate across the kitchen floor this morning to climb up for the jar on the top shelf, the one "
     "{A} always kept out of reach on purpose. {A} used to fetch it down without being asked, whistling through "
     "{A_his} teeth. {B} got it down, sat on the crate with the jar in {B_his} lap and didn't open it. It sat there "
     "in {B_his} lap through the whole morning while the kitchen worked around the crate. Whatever is in it, it "
     "isn't for me to open. I'd like to know, but I'll wait until {B} wants to show me."),
    ("*", "par", "A BAD HAIRCUT",
     "{B} tried to cut {B_his} own hair this morning with a shard of mirror, because {A} always did it on the first "
     "of the month and the month came round two days after the funeral. It went badly, with a bald patch over one "
     "ear and the back in steps. A scout going past took the shears without asking and evened up the back. It's a "
     "decent cut now, apart from one tuft at the crown that still sticks straight up, and I'm not going to tell {B} "
     "about it."),
    ("*", "par", "WHAT THE NEWCOMER ASKED",
     "The newcomer asked {B} at supper, kindly, whether {B} had any family in camp. {B} looked at the bowl for a "
     "while and then said that {B_his} {A_rel} had been here, until very recently. The newcomer went red to the ears "
     "and tried to take the question back, and {B} said it was all right, it was a fair question to ask. That was "
     "the longest thing {B} has said to anyone since {A} died, and it was said to a stranger instead of to one of "
     "us."),
    ("W", "par", "THE GAP AT NINE O'CLOCK",
     "Every night at nine {A} keyed the handset twice from the roof post, click and click, to say all quiet. Tonight "
     "{B} sat in the radio room at nine and heard the net go still for exactly the length of two clicks. The "
     "operator kept the channel open a full minute past schedule without anybody asking, and then logged the roof "
     "post as quiet in {A}'s old words. I stayed in the radio room afterwards and listened to the hiss with {B} for "
     "a while. I've asked the operator to hold the minute open again tomorrow night, and after that we'll see what "
     "{B} wants."),
    ("W", "par", "THE BRINDLE AT THE KENNEL GATE",
     "{A}'s dog, a lean brindle, has been lying outside the kennel gate for two days and won't take food from "
     "anybody but {B}. {B} didn't want to be the one, because looking after the dog means looking at it. Today {B} "
     "sat in the dirt with a tin bowl of scraps for an hour, talking to it in a low voice, until it finally ate. The "
     "dog handler chalked {B}'s name on the kennel board under the brindle's, so the dog is {B}'s now, and I've put "
     "it on the duty sheet. The brindle is down to its ribs, and I'm worried about both of them."),
    ("S", "par", "WHO SAYS THE BLESSING",
     "At the evening meal the loaf goes round the table and whoever holds it says the blessing, and tonight it "
     "should have been {A}'s turn, so it fell to {B}. {B} held the loaf in both hands while the whole table waited "
     "and nobody moved. Then {B} said the words very quietly, the same words {A} taught {B} at five years old, every "
     "one of them in the right place. The Elder at the head of the table did not correct a word. When {B} finished, "
     "all of us said the closing together, louder than usual, and the loaf went on round. {B} did not eat {B_his} "
     "own piece, so {cook} wrapped it in a cloth and left it on {B_his} bunk. I have eaten that bread all my life, "
     "and tonight I could not finish my piece."),
    ("S", "par", "THE KNOT ON THE WHISTLE CORD",
     "{B} spent the morning on the rocks trying to copy the knot {A} tied on {B}'s whistle cord, because the cord "
     "frayed through two days after {A} died. Nobody else on the island knows that knot. {B} worked at it with a "
     "bone needle and wet fingers, and the first two tries slipped when {B} pulled them tight. The third one held. "
     "{B} blew one low note across the water to test it, and the watch on the headland answered as if nothing had "
     "changed. I do not know that knot myself. Tonight I will ask {B} to show me, so that two of us know it."),
    # ---- chi: A is B's child
    ("*", "chi", "NOTCHES ON THE DOORFRAME",
     "{B} stood in front of the old bunkroom door today with a pencil stub and couldn't make the next mark. The "
     "frame has notches climbing up it, one for every birthday of {A}'s since we came here, each with a date and "
     "{A}'s name in {B}'s writing. {A}'s birthday would have been on Thursday. In the end {B} put the pencil in a "
     "pocket and kept it there. I'm not going to touch that doorframe until {B} tells me what to do with it."),
    ("*", "chi", "GOOD MORNING TO AN EMPTY BUNK",
     "{B} said good morning to {A}'s bunk across the aisle today, the way {B} has said it every morning since we "
     "came here, and then stood holding {A}'s blanket in both fists. {B_He} could not let go of it to get dressed, "
     "so {cook} brought tea to the bunk and held the cup while {B} drank. It is two days since {A} died. I'll take "
     "{B}'s watch tonight."),
    ("*", "chi", "A TOOTH IN A TIN",
     "{B} has carried {A}'s first milk tooth in a tin at the bottom of {B_his} pack through three camps and never "
     "told {A}. Tonight {B} took the tin out for the first time since {A} died, unwrapped the handkerchief around it "
     "and sat holding the tooth in an open palm. {Cook}, who had known about it all along, put a hot cup beside {B} "
     "and went back to the pots. I only learned about it tonight. I lead this crew, and I had no idea."),
    ("*", "chi", "THE SHOUT ACROSS THE YARD",
     "Somebody across the yard called a child in for supper tonight, one long ragged shout, and {B} had turned round "
     "to answer for {A} before {B_he} even knew it. The whole yard looked at {B} and then down at its own boots. {B} "
     "went into the nearest shed and stood with {B_his} forehead against the doorpost until the shout came again, "
     "further off, and was only some other parent calling some other child. I stood outside the shed and kept "
     "everyone else from going in. That was all I could do, and it wasn't much."),
    ("*", "chi", "THE WRONG ORDER OF THINGS",
     "{B} walked away from the fire tonight because one of the old people said, loudly, that a parent is never meant "
     "to bury a child. It has been two days since we buried {A}. {B} went to the fence and counted the posts out "
     "loud from the gate to the well, lost count, and started again, over and over, until the sentry brought a "
     "lantern and stood with {B} without asking anything. The old one who said it meant no harm. It is what the old "
     "always say at a fire, and afterwards that old one came to me with shaking hands and asked whether to apologise "
     "tonight or wait. I said wait until morning. I was sitting right next to {B} when it was said, and I let {B} "
     "walk out into the dark alone."),
    ("W", "chi", "STRUCK OFF THE DUTY SHEET",
     "{A}'s name was still on the duty sheet in the FOB office this morning, down for Thursday's mess detail, and "
     "{B} was the one who found it. {B} took the sergeant's pencil to cross it out and held it over the paper "
     "without bringing it down. After a while the sergeant took the pencil back, drew one clean line through the "
     "name and wrote \"relieved\" in the margin, as if {A} had only finished a shift. Somebody else has Thursday's "
     "mess detail now. I told them to keep their mouths shut about why."),
    ("W", "chi", "THE ARMBAND CAME BACK WASHED",
     "{A}'s armband came back from the quartermaster's store today with the rest of {A_his} things, and somebody in "
     "the store had washed it. {B} held it to {B_his} face in the corridor, and when it smelled only of soap, {B} "
     "threw it on the floor, picked it up again and climbed to the top row of the stands. {B_He} sat up there with "
     "the armband twisted in both fists until the floodlights came on below. The quartermaster says washing the kit "
     "is regulation and nobody meant anything by it. I know that, and I still went down to the store and shouted at "
     "the kid who washed it until the kid cried. I'll go back tomorrow and apologise. I'm still fucking angry, and "
     "it isn't at the kid."),
    ("S", "chi", "THE CRADLE SONG",
     "Behind the boat shed this evening {B} was humming the cradle song the island sings to its babies, the one {B} "
     "sang to {A} on so many nights, and an Elder stopped on the path to listen until it ended. {B} had not cried "
     "once since {A} died, not even at the prayers, and the Elder knew it. The Elder told {B} that the song is a "
     "prayer too, and that it would reach {A}. {B} laughed once, a harsh sound, and then cried so hard that {B_he} "
     "could not get {B_his} breath, and the Elder knelt down on the stones and held {B} until it passed. I was "
     "mending nets a little way off, and I kept my eyes on the net, because {B} would not have wanted me to see. "
     "Tomorrow I'll take {B}'s place at the nets and send {B} to rest in the prayer house."),
    ("S", "chi", "A HAMMER LEFT ON THE BENCH",
     "{A}'s hammer is still lying on the workshop bench where {A} put it down, the handle dark with years of use, "
     "and {B} has spent two days working around it. {B} swept the bench but would not move the hammer, and when the "
     "smith needed the space, {B} stood in front of it. On the third day the smith set up a second bench beside the "
     "first and said the hammer could wait there as long as it needed. The smith does not say much, so it is worth "
     "something when the smith does. I thanked the smith tonight, and I will bring the smith's family fish from my "
     "share tomorrow."),
    # ---- love: A is B's spouse or lover
    ("*", "love", "THE LEFT SIDE OF THE STAIR",
     "{B} went down the narrow stair on the left side this morning, one shoulder pressed to the wall, the side {A} "
     "always took. {A} walked on the outside for years because {B} is clumsy on that stair and {A} wanted to be "
     "there to catch a fall. Today {B} took up the whole width as if there were still two of them, and a kid coming "
     "up stood aside without knowing why. Near the bottom {B} slipped on the worn step and caught the rail just in "
     "time. {Medic} says {B} has hardly eaten in three days, and that's why {B_his} legs are unsteady. I'll walk "
     "down that stair beside {B} every morning this week, on the outside, where {A} used to walk."),
    ("*", "love", "THE BEGINNINGS OF A LETTER",
     "{B} sat up last night writing a letter to {A} on the backs of ration slips and never got past the first line. "
     "Each time {B} wrote the date and {A}'s name, stopped, crumpled the slip and started again on a new one, as if "
     "the first try had a mistake in it. By midnight there was a heap of beginnings on the floor and not one of them "
     "had an ending. {B} fell asleep at the table with the pencil still in {B_his} hand. I swept the slips up this "
     "morning and left them in a pile by the door, because I wasn't sure they were mine to throw out."),
    ("*", "love", "THE TWO-HANDLED CAN",
     "{B} carried the big water can up from the well alone this morning, the one with two handles that {A} and {B} "
     "always carried between them. {B_He} leaned the whole way to one side, slopped half of it on the path and had "
     "to stop four times. When {B} reached the kitchen there was less than half a can left, and {cook} said that was "
     "plenty. Tomorrow I'm taking the other handle."),
    ("*", "love", "A THREAD ROUND THE FINGER",
     "{B} retied the red thread on {B_his} finger on watch last night, after it finally broke. A year ago {A} and "
     "{B} tied matching loops of red thread round the same finger and never explained them to anybody. {B}'s has "
     "gone grey and frayed at the knot, and all through the long watch {B} kept turning it with a thumb until it "
     "parted just before dawn. {B} caught both ends before they fell and spent ten minutes tying them back together "
     "in the bad light, with the road completely unwatched. If a patrol had come in or anything else had come down "
     "the road in those ten minutes, nobody at that post would have seen it. I saw all of it from the next post and "
     "watched the road for both of us. I'm not going to report it."),
    ("*", "love", "PINE SOAP",
     "A scout came back from the trader's cart today with a cake of pine soap, the same kind {A} always used, and "
     "unwrapped it in the bunkroom. For a second the whole room smelled of {A}, and {B} got up and walked out before "
     "the door had even closed behind the scout. The scout stood there holding the soap, not knowing what had "
     "happened, until {cook} took it and put it away in the kitchen cupboard. {B} slept in the stores tonight. The "
     "scout found out afterwards and came to me nearly in tears, asking whether to throw the soap away. I told the "
     "scout to keep it, because it cost two tins of beans and we'll need it. Somebody should have warned the scout "
     "what {A} used to smell like, and that somebody was me, because I knew."),
    ("W", "love", "ONE EARPIECE",
     "{A} and {B} shared one radio on watch for two years, one earpiece each with a cord between them. Tonight on "
     "the roof {B} wore only one earpiece and let the other hang, and kept the volume so low that {B} had to lean "
     "into it. When I asked why, {B} said it was in case somebody on the net talked the way {A} used to. Nobody on "
     "our net talks like {A}, and I didn't say so. I offered {B} a night off the roof, and {B} said the bunkroom was "
     "worse than the roof, so I'm leaving {B} up there and going up myself at midnight to check."),
    ("W", "love", "THE PASS ON THE NOTICE BOARD",
     "{B} took the leave pass down from the notice board today. {A} and {B} put in for it a month ago, three days at "
     "the river cabin with both their names on it, and it was finally approved the morning after {A} died. {B} read "
     "it twice, folded it small and put it in {B_his} breast pocket. Tonight I heard {B} tell {A}'s empty bunk that "
     "they would see that river yet. I didn't correct {B}. The pass runs out on Sunday, and I'm going to ask the "
     "sergeant whether {B} can take it alone, if {B} wants to."),
    ("S", "love", "A CORD AT THE WRIST",
     "{B} tied a second knot into the cord on {B_his} wrist this morning, the cord {A} braided for {B} in the "
     "island's tide pattern at the last full moon. The Elders teach that a cord cut away after a death lets the soul "
     "go free to Her Light, and a cord that is kept holds it back. An Elder reminded {B} of this at the morning "
     "meal, gently, and {B} listened, bowed, and went out to tie the second knot above the first. I will not take "
     "this up with {B}. It is not my place to say which way is right, and the Elders did not forbid it."),
    ("S", "love", "THE SKIFF ON THE SHINGLE",
     "{B} has stood in the shallows for two evenings holding down the little skiff {A} and {B} patched together out "
     "of salvage. It lies on the shingle with its oars shipped, and every evening the tide comes up round it and "
     "lifts it, and {B} stands in the water to the knees with a hand on the gunwale and holds it down until the "
     "water turns. The fishers offered to haul it higher up the beach, where the tide can't reach it. {B} said no. "
     "We have stopped offering, and I have started bringing {B} a dry cloak and dry socks."),
    # ---- sib: A is B's sibling
    ("*", "sib", "THE JACKET NEVER BORROWED",
     "{B} put on {A}'s jacket this morning for the first time ever. For ten years {B} refused to borrow it, on "
     "principle, because of the smell, and made a joke of it every time {A} offered. It still smells of woodsmoke, "
     "old canvas and {A}, and now {B} won't take it off. It has been to the table, to the well and to bed. None of "
     "us has mentioned it, though the jacket badly needs washing. I'll wash it for {B} when {B} is ready, and not a "
     "day before."),
    ("*", "sib", "AN ARGUMENT WITH A CHAIR",
     "{B} shouted at {A}'s empty chair in the kitchen tonight over whose turn it was to wash the pans, loud and "
     "unfair, as if {A} were sitting there. The whole kitchen went quiet. {Cook} said calmly that it had been {B}'s "
     "turn, and {B} started to laugh and kept laughing until it was crying instead. I washed the pans myself "
     "afterwards so that nobody had to."),
    ("*", "sib", "A FAMILIAR FACE",
     "A newcomer at supper told {B} kindly that {B} had a familiar face and asked if they had met somewhere on the "
     "road. They hadn't. The newcomer had seen {A}, who had the same face and the same nose, at the gate on the day "
     "the newcomer arrived, three days before {A} died. {B} put down the spoon and went out without finishing. None "
     "of us explained it afterwards, and we should have, because now the newcomer thinks {B} can't stand the sight "
     "of them and has been eating at the far end of the hall. I'll explain it tomorrow before it gets any worse."),
    ("*", "sib", "NINETY STEPS UP THE TOWER",
     "{B} climbed the ninety steps of the water tower to stand watch this morning and counted every one of them out "
     "loud, alone, because {A} and {B} have counted stairs together since they were small and nobody else knows the "
     "game. {B_He} said the numbers in a flat voice all the way up, and near the top the sentry, who had heard the "
     "two of them do it a hundred times, joined in on \"eighty-nine, ninety.\" {B} sat down on the platform and cried "
     "for the first time since {A} died, hard, with both hands over {B_his} face, and the sentry stood the watch for "
     "both of them for the next hour. I'm glad it was that sentry up there and not me, because I would have said "
     "something stupid and {B} would have stopped."),
    ("W", "sib", "A SCOPE SET FOR ANOTHER EYE",
     "{B} spent all afternoon on the roof with {A}'s rifle, trying to make {A}'s scope fit {B_his} own eye, and "
     "couldn't. {A} had zeroed it for {A_himself} and marked the dial with a notch of tape. Every correction {B} "
     "made drifted a little off, and {B} kept at it for four hours, through two boxes of the practice rounds the "
     "sergeant can barely spare. In the end {B} put the tape back where it was and learned to aim the way {A} aimed, "
     "a hair to the left. I checked the target afterwards, and the group was the tightest I've seen from anyone on "
     "this post. {B} shoots better with {A}'s rifle than with {B_his} own, and I don't know whether telling {B} that "
     "would help or hurt."),
    ("W", "sib", "THE DOG AND THE EMPTY FLANK",
     "The patrol dog stopped three times on this morning's round at the spot on the right of the line where {A} "
     "always walked, and sat down to wait. {B} had the lead and pulled it twice, then gave up and stood there with "
     "the dog. After a minute the whole patrol had stopped as well, eight of us standing in the road waiting for "
     "nobody. We came back forty minutes late. I logged the delay as a problem with the dog, and the handler let me."),
    ("W", "sib", "THE STRIPES ON THE COLLAR",
     "The sergeant gave {B} the corporal's stripes from {A}'s collar today, still sewn onto a scrap of the shirt. "
     "{A} made corporal a month before {B} did, and {B} never stopped complaining about it, at the mess table, on "
     "patrol, to anyone who would listen. {B} turned the stripes over and over in the lamplight, rubbing the "
     "stitching with a thumb. \"First and fair,\" {B} said at last, which is what {A} always said back. The sergeant "
     "looked hard at the floor. I've served under that sergeant for two years, and I have never once seen the "
     "sergeant look away from anything."),
    ("S", "sib", "THREE SHORT AND A LONG",
     "{B} whistled {A}'s call from the cliff path tonight, three short and a long, the call the two of them have "
     "used since they were small and that nobody else on the island ever used. {B_He} whistled it once, loud, and a "
     "gull answered from somewhere down the rocks. That was the wrong answer, and {B} sat down hard on the stones. I "
     "went after {B} with a blanket, and we said the evening words together, sitting there. {B} is not angry yet. "
     "The Elders say the anger comes after, and I would rather it came when the rest of us are close by."),
    ("S", "sib", "A LOCK OF HAIR",
     "The Elders let {B} cut one lock of {A}'s hair before the prayers for {A}, and {B} wound it twice round a "
     "finger and tied it with thread. {A} and {B} were born a year apart, and {B} told the Elder afterwards that "
     "{B_he} had always been sure the older one would go first. The Elder did not try to explain why it had not "
     "happened that way and only said that it should have. {B} has kept the lock in a closed fist all day, even "
     "while eating with the other hand, and would not open the fist for the evening prayer, though the Elder waited. "
     "Tonight {B} fell asleep sitting up in the prayer house with the fist still closed. I have been asking myself "
     "all day whether I could have done one thing differently for {A}, and I do not have an answer for the Elders or "
     "for myself."),
    # ---- fri: A is B's old friend
    ("*", "fri", "THE NONSENSE WORD",
     "{B} said the old nonsense word at our gate today, the one {B} and {A} used to mutter at checkpoints to make "
     "each other laugh while the soldiers searched their packs. The guard asked what it meant. \"It means we're "
     "nearly through,\" {B} said. The guard wrote it in the log as the word for tonight, and I didn't correct the "
     "log."),
    ("*", "fri", "TWO HANDS IN ONE ATLAS",
     "The big road atlas in the office has {A}'s notes in green ink and {B}'s in black, an argument between the two "
     "of them that ran for years in the margins. One of {A}'s green notes is wrong: it marks the river bridge as "
     "standing, and it came down months ago. {B} could fix it in a moment and won't. I've told the scouts not to "
     "touch that page, and to ask me about the bridge before they go out."),
    ("*", "fri", "THE APPLE STORY, TOLD AGAIN",
     "{B} told the story of the day {B} and {A} met to a full table tonight, because the table asked for it, even "
     "though every one of them had heard it before. It has a trader's cart, a blistered foot, a stolen apple and a "
     "lie {A} told about the apple that got them both out of trouble. {B} told it slowly and paused in all the "
     "places {A} used to pause. Nobody laughed in the right places, but nobody got up until {B} finished, and when "
     "{B} reached the lie about the apple, {cook} said the line along with {B}, word for word. Then they asked {B} "
     "to tell it again tomorrow. I never knew {A} well enough to say whether the lie was true, and I'm sorry I never "
     "asked."),
    ("*", "fri", "THE ONE THAT GOT AWAY",
     "{B} caught {B_himself} making up a good lie this afternoon about a fish that got away, a long one with a "
     "broken line in it, and turned round to tell it to {A}. Then {B} had to stand there in front of the rest of us "
     "with the whole lie in {B_his} mouth and nobody to tell it to. For the record, there was never any fish."),
    ("W", "fri", "A GAP IN THE BUDDY LINE",
     "Every morning the recruits pair off at the mess door two by two, and this morning {B} stood at the end of the "
     "line with nobody beside {B_him}. The sergeant, who barks at anyone who is out of step, knew why and didn't "
     "bark. The line shuffled forward, and the space next to {B} stayed open the whole way to the hatch, exactly the "
     "width of {A}. Nobody stepped into it, and I think the whole line was watching that space. We will have to pair "
     "{B} with somebody soon. Not this week, and for once the sergeant agrees with me."),
    ("W", "fri", "THE SHARED BINOCULARS",
     "The good binoculars belonged to {A} and {B} together, by a rule they made over a game of cards: {B} had them "
     "on odd days and {A} on even days. Today was an even day. {B} handed them in to the rack at the end of the "
     "shift, signed them out again a minute later, and spent three more hours on the roof glassing the broken hills "
     "to the east. The quartermaster wants them back on the rack where the whole post can use them, and the "
     "quartermaster is right. I'm going to argue for two more days anyway."),
    ("S", "fri", "A PRAYER FOR A DOUBTER",
     "{B} spoke {A}'s doubts aloud at evening prayer tonight, on {A}'s behalf, in front of everyone. {A} doubted now "
     "and then, aloud, and the Elders always forgave it. Tonight {B} stood up and said plainly that {A} had "
     "sometimes wondered whether Her Light could see this far, and asked that the doubt be carried along with {A}. "
     "The Elder did not rebuke {B}. Afterwards the Elder told {B} that some prayers are better for their questions. "
     "I was afraid for {B} when the words were spoken, and I am glad I was wrong to be."),
    ("S", "fri", "TWO NOTES FROM THE DARK",
     "On night watch {B} blew the two-note whistle of friends, the one that means I am awake and you are not alone, "
     "and nobody answered, because {A} was always the one who answered it. Then the watch on the next post blew it "
     "back in {A}'s place, and the post after that did the same, all the way round to the landing. I was on the "
     "headland post, and when it came to me I blew it too. I do not know whether that helped {B} or made it worse, "
     "but I would not be the one post that stayed quiet."),
    ("S", "fri", "THE PAIR OF SHELLS",
     "{B} found two small shells in a crack in the sea wall today that {A} and {B} picked up years ago and then "
     "forgot. At low tide {B} went down to the water and gave one of them back to the sea. I asked which one, {A}'s "
     "or {B}'s. {B} said it didn't matter. I think it mattered a great deal."),
]

# ---------------------------------------------------------------- grief.item
POOLS["grief.item"] = [
    ("*", "", "THE SENTRY LOWERED A HAND",
     "The sentry let {B} carry {A_item} through the gate today without checking it, which breaks the rules. "
     "Everything that goes out on a raid is supposed to be checked at the gate, and the sentry held out a hand for "
     "it the way it's always done. {B} didn't move and didn't hand it over, and after a moment the sentry dropped "
     "the hand and waved {B} through. The sentry knew {A} too. I'm counting that as a kindness, not a breach."),
    ("*", "", "WRAPPED IN A SHIRT",
     "{B} has wrapped {A_item} in the last shirt {A} left on the washing line and packed the bundle at the bottom of "
     "{B_his} bag under the spare socks. Before every raid {B} stops at the same post by the trucks and checks the "
     "bundle by feel, without taking it out. The shirt has never been unwrapped. {B} took it off the line the day "
     "after the funeral, still damp, and has not let anyone wash it since. I asked {B} once what would happen if the "
     "bag got lost, and {B_he} looked at me as if I had asked something cruel, and maybe I had."),
    ("*", "", "THE ROW OF SMALL HANDS",
     "{B} let the children hold {A_item} at supper tonight, one at a time, because they had been staring at it all "
     "week. Each child took it in both hands and passed it on very carefully, and the smallest asked if {A} used to "
     "hold it like that. {B} said yes and showed how. Then {B} had to get up from the table and go outside for a "
     "while. When {B} came back, the children had saved {B_his} bowl and put a cloth over it to keep it warm. I'm "
     "proud of those children, and I told them so."),
    ("*", "", "THE GIFT TABLE",
     "{B} put {A_item} on the common table tonight, and by morning it was back on {B}'s bunk. Once a week each "
     "bunkroom puts one thing on the long table in the mess for whoever needs it, and tonight {B} stood up in front "
     "of everyone, set it down and sat again. The room went quiet. After supper {cook} picked it up in both hands "
     "and carried it back to {B}'s bunk, with a bowl of oats beside it. {B} found both this morning and ate the oats "
     "sitting on the edge of the bunk with it in {B_his} lap. I think the whole camp agreed with {cook}, and so do "
     "I."),
    ("*", "", "A POCKET SEWN TO FIT",
     "{B} spent three evenings sewing a pocket for {A_item} inside {B_his} coat, and tonight wore the coat to supper "
     "for the first time. The first pocket came out too small, so {B} unpicked every stitch by lamplight and started "
     "again, because it had to sit flat over the heart and not show. At supper {B} kept one hand pressed over the "
     "place the whole meal and ate with the other. Nobody asked about it. I wanted to, but {B} looked up at me once "
     "while {B_he} {B_was} eating, and I understood that asking would only make {B} stop wearing the coat. If {B} is "
     "still eating one-handed in a week, I'll ask then."),
    ("*", "", "WHAT THE DOG DRAGGED OUT",
     "The camp dog dragged {A_item} out from under a bunk today, three weeks after {B} lost it and searched the "
     "whole camp for it. {B} had been sure someone took it, and had stopped speaking to two people in the bunkroom "
     "over it. The dog dropped it at {B}'s boots, covered in spit, and sat down to wait for praise. {B} knelt and "
     "held the dog's head in both hands for a long time. Tonight {B} went to the two from the bunkroom and "
     "apologised to each of them in turn. I'm saving that dog a bone from tomorrow's soup."),
    ("*", "", "LENT FOR ONE NIGHT",
     "{B} lent {A_item} to a scout on night watch today, after first saying no so fast that both of them jumped. The "
     "scout had asked because the night post is lonely, and {A} used to keep the scout company up there. At dusk {B} "
     "climbed up to the post and held it out, with a hot drink in the other hand. It came back in the morning with "
     "soot on it, and {B} cleaned it and said it was fine. I think {B} meant it."),
    ("*", "", "THE KNOCKING AT NIGHT",
     "{B} wrapped {A_item} in rags tonight, because it knocked against the bunk frame every time {B} turned over and "
     "three people had complained. Now it is silent, and {B} still can't sleep. Later {B} told me the knocking was "
     "the only sound in the room that made it feel like {A} was still around. Nobody is going to complain again, "
     "because I've told them why."),
    ("*", "", "THE DENT FOR A THUMB",
     "{B} has started holding {A_item} so that {B_his} thumb sits in the dent where {A}'s thumb rested for years. It "
     "started with finding the worn places one by one: the pale patch, the rubbed edge, and the small dent on one "
     "side. At every meal and every watch {B} holds it that way, and today {B} showed me how the thumb fits, as if "
     "it had been made for it. It hasn't. The thumb is a little too wide, and {B} pushes it in anyway. I didn't tell "
     "{B} that."),
    ("*", "", "A COPY, AND WHY NOT",
     "{B} turned down the smith's offer to make a copy of {A_item} today. The smith had seen {B} carry it on every "
     "raid since {A} died and was afraid it would be lost out there, so the idea was a copy for raids and the real "
     "one safe in the bunk. {B} thought about it for a whole day and then said no, because the copy would have been "
     "the one to go everywhere with {B}, and {A} never stayed behind in a bunk either. The smith put the "
     "half-finished copy in the scrap box and didn't argue. I would have taken the copy. If the real one gets lost "
     "out there, I'll blame myself for not ordering {B} to."),
    ("*", "", "A STRANGER ASKS THE STORY",
     "{B} told the story of {A_item} out loud for the first time today, to a stranger. A trader with a bad cough "
     "stopped at the gate, saw it on {B}'s belt and asked where it came from. {B} told it badly and in the wrong "
     "order, starting with how {A} died and ending with how {A} found it. The trader listened to all of it, said it "
     "was a good thing to have been given, and went on down the road. {B} stood at the gate a long while afterwards. "
     "I wasn't sure {B} could say it at all, and now I know."),
    ("*", "", "A WEEK IN THE DRAWER",
     "{B} put {A_item} in a drawer to see if the days would be easier without it, and for a few days they seemed to "
     "be. In that week {B} ate properly, laughed at supper and took extra watches. Tonight {B} opened the drawer "
     "only to check that it was still there, and then sat on the floor beside it for most of the evening, holding "
     "it. I found {B} there when I came round to put the lamps out, and sat down too. I don't think the drawer was a "
     "good idea."),
    ("*", "", "GREEN STRING",
     "{B} tied a loop of green string through {A_item} today so it can hang round {B_his} neck and never be dropped "
     "again. Last week it fell out of {B}'s pocket on the walk home, nobody noticed until the gate, and we had to go "
     "back two miles to find it in the ditch. The person who mends the nets saw the knot and handed over a longer "
     "piece without being asked, with a lot of advice about knots. {B} ignored the advice. It'll slip, and I'll be "
     "the one helping to look for it."),
    ("*", "", "LIKE STEALING",
     "{B} has been using {A_item} for its proper work this week, and today it stopped feeling like anything at all. "
     "The first day it felt like stealing from {A}, the second day like borrowing, and by the sixth day {B} was "
     "picking it up without thinking. That frightened {B} more than the stealing ever did, and tonight {B} sat up "
     "holding it, trying to make the feeling come back, the way you press on a bruise to see if it still hurts. I "
     "told {B} to go to sleep, and of course that didn't work. If it happens again tomorrow night, I'll sit up too."),
    ("*", "", "NOT JUNK",
     "{B} grabbed a teenager by the collar at the gate today for calling {A_item} junk. The kid had watched {B} pick "
     "it up out of the mud where it fell and laughed, loud enough for the whole gate to hear, asking why anyone "
     "would carry rubbish around. {B} had the collar twisted in one fist before the laugh was finished. The gate "
     "guard pried {B}'s fingers off one at a time and said the kid didn't know whose it was. {B} said nobody here "
     "knows any more, and walked off. Afterwards the kid came to me, white in the face, and asked who {A} was. I "
     "told the whole story, and I'm telling it again at the meeting tomorrow, so that the new people know who {A} "
     "was and why it matters to {B}."),
    ("*", "", "STITCHED SHUT, CUT OPEN",
     "{B} has cut open and stitched shut the same oilcloth wrapper around {A_item} every day for two weeks, and "
     "today the oilcloth finally tore along the seams. The wrapper was meant to keep the damp of the bunkroom off "
     "it, because it is all {B} has of {A}, but {B} couldn't leave it closed, so every morning the stitches came out "
     "for a look and every night they went back in. {Cook} owns that oilcloth and only said it had gone to a good "
     "cause. At supper {B} sat with the torn pieces in {B_his} lap and didn't eat. I traded my spare socks for a tin "
     "with a screw lid, and {B} gets it first thing tomorrow."),
    ("*", "", "THE CARVER'S COPY",
     "The carver finished a wooden copy of {A_item} tonight, after {B} sent it back twice. {B} wanted something to "
     "hang on the nail by the bunkroom door, where {A} always hung a coat, so that the first thing anyone sees "
     "coming in is something of {A}'s. The first copy was the wrong size and the second had the worn place on the "
     "wrong side, and both times {B} put a finger on the exact spot that was wrong. The carver sanded the third one "
     "by the stove with {B} watching every stroke. Tonight it went up on the nail, and {B} touched it on the way in "
     "to supper and again on the way out. I paid the carver with two of my own ration cards, because {B} had already "
     "given away {B_hers}."),
    ("*", "", "OUT OF THE DRYING SHED",
     "The drying shed caught fire this afternoon, and {B} ran in through the smoke to get {A_item} off the high "
     "shelf where {B} keeps it, because the bunkroom floor is damp and the shed shelf was the safest place {B} could "
     "find. {B} came out with it under one arm, a wet cloth over the mouth and the hair burned off one side of "
     "{B_his} head, and sat in the yard coughing and laughing while the bucket line carried on behind. {Medic} "
     "spread grease on a burn the size of a hand along {B_his} neck and says it will blister badly tonight. We lost "
     "the shed, every rack in it and half the dried fish, which is about a week of food for {camp}. {B} asked to "
     "rebuild the shed and starts tomorrow at first light. If {B} ever does something like that again I'm going to "
     "be very angry, and I told {B} so to {B_his} face."),
    ("*", "", "LEFT ON THE BUNK FOR A DAY",
     "{B} left {A_item} on the bunk for today's raid, to see if the work would be easier without it. It wasn't. On "
     "the walk home {B} kept stopping to put a hand on the empty pocket, and as soon as we reached the gate, {B} ran "
     "ahead to the bunkroom without unloading. I carried {B}'s share of the crates in myself, and tomorrow it goes "
     "out in {B}'s pocket again."),
    ("*", "", "WHAT IT IS FOR",
     "A child asked {B} today what {A_item} is for, and {B} could not answer at first. The child had watched {B} "
     "carry it everywhere since {A} died and wanted to know if it was a tool. {B} sat down on the step, thought "
     "about it, and said it was for remembering {A}, and that some days it was too heavy for that. The child weighed "
     "it in both hands, said it wasn't heavy at all, and gave it back. {B} laughed. That is the first laugh I've "
     "heard from {B} since the funeral."),
    ("*", "", "THE WEIGHT ON THE CHEST",
     "{B} has been sleeping with {A_item} on {B_his} chest, because feeling it rise and fall is the only thing that "
     "stops the panic at night. This morning {B} told {medic} about the panic, hoping to be given something for it. "
     "{Medic} listened, said we have nothing left for that, and told {B} to keep doing whatever works. That part was "
     "true: we have nothing. I'll make sure the next raid brings something back for sleeping."),
    ("*", "", "A STRIP OF RED CLOTH",
     "{B} tied a strip of red cloth round {A_item} so that anyone who sees it will ask whose it was. Lying on a "
     "shelf it looked like any other thing in camp, something anyone might pick up and trade, and {B} couldn't stand "
     "that. Now people ask, and {B} tells them about {A} every time, from the beginning, a little differently each "
     "time. I've heard it five times this week, and I'll gladly hear it again tomorrow."),
    ("*", "", "A ROUND OF THE WALL AT DUSK",
     "{B} walked {A}'s old round of the camp wall at dusk today, carrying {A_item}. {A} used to check the gate, the "
     "well, the garden and the dog run every evening before supper, and {B} did all four at the same slow pace, "
     "stopping at each one for a breath. The sentry on the wall thought it was an inspection and stood up straight. "
     "When the sentry understood, there was no laughing, only a hand raised from the wall as {B} passed underneath. "
     "I watched from the kitchen door. Tomorrow that round is {B}'s real duty, because I think {B} needs a reason to "
     "walk it."),
    # ---- W
    ("W", "", "RELEASED TO BEARER",
     "The armoury sergeant tagged {A_item} for the dead-effects locker this morning, and {B} stood at the counter "
     "until the tag came off again. Everything a dead soldier leaves at the FOB goes into that locker for a month, "
     "and the sergeant filled in the form the way the rules say. {B} read the form upside down, saw that the line "
     "for the next owner was blank, and didn't move. After a few minutes the sergeant crossed out the locker number, "
     "wrote \"released to bearer\" and handed it over. Isaac never sees those forms. If anyone asks, I know nothing "
     "about it, and neither does the sergeant."),
    ("W", "", "AN EXTRA ITEM IN THE LOCKER",
     "The captain found {A_item} in {B}'s locker at inspection this morning and let it stay. Anything that isn't "
     "regulation kit is supposed to be taken away and logged, and the captain had already taken two lighters and a "
     "bottle out of the lockers before {B}'s. The captain picked it up, turned it over, looked at {B}, and then put "
     "it back and squared it neatly with one finger. The next locker along was a mess and got shouted at for five "
     "minutes. {B} stood at attention through all of it with {B_his} jaw trembling and both fists clenched white. "
     "I'll thank the captain privately, because thanking the captain in front of the line would only cause trouble."),
    ("W", "", "WHAT THE SQUAD LEFT",
     "{B} laid out {A}'s effects on the bunk today for the squad to take what they needed, which is FOB custom when "
     "a soldier dies. The whole squad filed past. They took socks, a belt, two boxes of ammunition and a tin of "
     "peaches, and nobody touched {A_item}, though it was lying right in the middle of the blanket. People reached "
     "around it as if it were asleep. When the last of them had gone, {B} put it in a pocket and folded the empty "
     "blanket into a square. I was the one who took the peaches. I wasn't even that hungry, and I've felt like shit "
     "about it all evening."),
    ("W", "", "THE GUARD IN THE TUNNEL",
     "The guard on the stadium tunnel has started checking for {A_item} every night when {B} comes through. It began "
     "last week, when the guard spotted it on {B}'s belt and asked where it came from, and {B} said it was {A}'s. "
     "The guard knew {A} from the old patrols and gave a crooked salute, nothing regulation about it. Since then the "
     "guard looks for it at every shift change and nods, and {B} nods back. I think that nod matters more to {B} "
     "than anything anybody has said since the funeral."),
    ("W", "", "ONE IN EACH HAND",
     "{B} fell asleep on the roof post last night with the handset in one hand and {A_item} in the other. The relief "
     "found {B} sitting up against the parapet, both hands still closed tight, and kicked {B}'s boot and shouted. "
     "Sleeping on watch is a serious thing at the FOB, and the relief was right to report it. I went to the "
     "sergeant, because {B} had stood three watches in a row since the funeral, and {B} got a warning instead of "
     "punishment duty. Tonight {B} sleeps in a bed, and I'm taking the watch."),
    ("W", "", "THE KENNEL MASTER'S TEST",
     "{B} let {A}'s old dog smell {A_item} today, because the kennel master says a dog never forgets a smell. The "
     "dog had been off its food since {A} died. It sniffed for a long time, looked up at {B} and lay down with its "
     "chin on {B_his} boot, and it stayed there for an hour. Tonight it ate its whole bowl for the first time in "
     "five days. Tonight I moved that dog's blanket next to {B}'s bunk, and the kennel master agreed to it."),
    ("W", "", "SIGNED FOR IN BLOCK CAPITALS",
     "{B} signed for {A_item} at the quartermaster's window this morning, which makes it {B}'s by FOB rules. The "
     "quartermaster holds a dead soldier's things for three days before handing them on, and months ago {A} had "
     "written {B}'s name on the next-of-kin form, the way all of us are told to. The clerk had to turn the ledger "
     "round twice, because {B} kept stopping halfway through the signature and staring at the column of names above "
     "it. In the end {B} printed the name in block capitals, slowly, pressing so hard that the pen tore the page. "
     "The clerk stamped it and pushed {A_item} across the counter without hurrying. I filled in my own form tonight, "
     "because I'd been putting it off for weeks."),
    ("W", "", "WHAT THE NEW SERGEANT SAID",
     "The new sergeant ordered {B} at inspection this morning to leave {A_item} in the bunk, because loose things "
     "snag on wire and get people killed out there. {B} has carried it on every patrol since {A} died. Instead of "
     "arguing, {B} put it down on the sergeant's table and said, \"Then you keep it safe until I'm back.\" The "
     "sergeant looked at it for a long time, then handed it back and showed {B} how to tie it down inside the jacket "
     "where nothing could catch on it. {B} did it with two knots and a strip of tape and showed the sergeant before "
     "the patrol left the gate, and the sergeant tugged on it twice to make sure it held. I was ready to dislike "
     "that sergeant, and now I can't."),
    ("W", "", "READING THE OLD THING IN DAYLIGHT",
     "{B} took {A_item} up to the top row of the stadium stands at noon today to look at every mark on it in good "
     "light. There was a scratch from the fence at the river crossing, a strip of old tape and a tooth mark from one "
     "of the training dogs, and {B} knew the story behind each one, because {A} told them all. {B} went over it the "
     "way the clerks go through a ledger, line by line, and I sat two steps below and listened to every story again. "
     "Then {B} found a thin crack down the middle that wasn't there when {A} was alive. Neither of us knows when it "
     "happened. {B} thinks it was the night {B_he} slept on it, and hasn't forgiven {B_himself}. I'm going to tell "
     "{B} it was me, because I dropped it once on the stairs, and that part is true."),
    ("W", "", "A POCKET IN THE SLEEVE",
     "The tailor sewed a pocket for {A_item} into the left sleeve of {B}'s uniform today and wouldn't take anything "
     "for it. {B} wanted it high up by the shoulder, where nobody would think to look and where it couldn't fall out "
     "in a fight, because {B} lost it once already crawling under a fence on patrol and spent an hour in the mud "
     "finding it. The tailor added a flap and a button without being asked, then bit off the thread. Regulations say "
     "no pockets there, and the sergeant will see it at the next inspection. When that happens I'll say I ordered "
     "it."),
    ("W", "", "THE BARREL FIRE IN THE YARD",
     "{B} has stood by the barrel fire in the FOB yard every night this week, turning {A_item} in both hands in the "
     "heat, the way {A} used to stand there after patrols. People come out for a light or a minute of warmth and "
     "then leave {B} the space. Tonight a corporal carried out a plank and set it across two crates beside the "
     "barrel so that {B} could sit, and went straight back inside. {B} sat on it until the fire was down to coals, "
     "and then came in and slept. I'm going to see that the corporal gets an extra ration on Friday."),
    # ---- S
    ("S", "", "ALLOWED, IF PUT TO USE",
     "{B} took {A_item} down to the shore today and used it for the work it was made for, because the Elders teach "
     "that a keepsake should serve and not lie hidden in a bunk. The work came slow and clumsy to {B}, since it was "
     "always {A}'s and never {B}'s, and the whole shore politely looked the other way. By the afternoon one of the "
     "net-menders had come over, taken {B}'s hands and shown a better grip, and after that {B} kept at it until dark "
     "without stopping to eat. Tonight {B} fell asleep sitting up at the table with it still in {B_his} lap. I think "
     "it was the first day since {A} died that {B} was too busy to think, and I will find work like that for "
     "tomorrow too."),
    ("S", "", "SEWN INTO SAILCLOTH",
     "{B} has sewn {A_item} into a square of old sailcloth and hung it on a peg above {B_his} mat. It is sewn with "
     "the tide-line stitch we keep for holy things, and the stitches came out crooked because {B}'s hands kept "
     "shaking. Every evening after prayer {B} touches the peg with two fingers before lying down. The Elders have "
     "let it be. I think Her Light understands it better than I do."),
    ("S", "", "THE SHORE BLESSED IT",
     "{B} whistled the short blessing over {A_item} on the shore this evening, and by the end the whole beach had "
     "joined in. It is three notes down and three notes up, and we whistle it over the things of the dead before "
     "they are used again. {B} held it out at arm's length and whistled alone at first, and a child at the water's "
     "edge whistled it back, thin and off key. Then three more children did, and then the fishermen pulling up the "
     "boats. {B} stood there with tears running and could not finish the last round, so I finished it. Her Light "
     "does not mind if it is off key, and mine was worse than the child's."),
    ("S", "", "ON THE PRAYER HOUSE STEP OVERNIGHT",
     "{B} left {A_item} on the step of the prayer house overnight, so that Her Light could look at it and know {A}. "
     "The Elder with the reed broom found it there at dawn with a moth sitting on it, and swept carefully around it "
     "rather than move it. {B} came for it before breakfast and asked the Elder if it had been wrong to leave it "
     "there. The Elder said Her Light does not mind what we leave on the step. I think {B} slept last night for the "
     "first time this week."),
    ("S", "", "A CORD UNDER THE SHIRT",
     "{B} wears {A_item} on a cord under the shirt now, against the skin, the way the faithful carry the Prophet's "
     "words. At prayers tonight, when {B} knelt, it swung out of the collar and knocked twice on the floor of the "
     "prayer house, loud in the quiet. Heads turned. {B} went red and reached to push it back in, but the Elder "
     "leading the prayer lifted a hand to stop {B}, so it stayed hanging there in the open until the last amen. "
     "Afterwards the Elder told {B} that {A} is welcome at prayer like everyone else. I did not know the Elders "
     "would allow that, and I am glad they do."),
    ("S", "", "NOT IN THE SKIFF",
     "{B} nearly turned the supply skiff over this morning by standing up halfway across to look for {A_item}, which "
     "had slid under the seat. It is all {B} has left of {A}, and when {B}'s hand found the pocket empty, {B} stood "
     "up without thinking in the middle of open water. The skiff rolled hard and took in water up to our ankles. The "
     "Elder at the tiller pulled {B} down by the belt and held on until we were level again. We found it under the "
     "seat, wet. At the landing the Elder told {B}, kindly, that the things of the dead stay tied on in a boat, and "
     "then sent {B} to help bail the water out of the bottom. I should have checked it was tied before we left, and "
     "tomorrow I will."),
    ("S", "", "WHAT THE KNOT-TELLER READ",
     "The old knot-teller held {A_item} today and said it had belonged to somebody good for a long time. Among the "
     "faithful the knot-teller reads a life from the knots on a person's belt cord, and {B} brought it to the drying "
     "sheds because {A} never wore a cord and {B} wanted something read for {A} too. The knot-teller turned it over "
     "in both hands for a long while and spoke of patience, and of a person who carried others. {B} offered bread in "
     "thanks, and the knot-teller would not take it, saying that bread is for the living and this reading was for "
     "the dead. That hurt {B} at first. I explained the custom on the walk home, and by supper {B} was telling "
     "everyone what the reading said."),
    ("S", "", "SAND AND SEAL FAT",
     "Salt has got into {A_item}, and {B} has spent a week trying to scrub it clean. On the island the sea gets into "
     "everything, and green and white spots came up at every edge. {B} scrubbed with sand and seal fat every "
     "evening, and every morning the spots were back. Today the net-mender told {B} that the sea takes what it "
     "wants, and {B} kept scrubbing anyway. I took a turn myself tonight so {B} could eat. It is quiet work, and I "
     "understand now why {B} keeps doing it."),
    ("S", "", "THE TEACHER'S ANSWER",
     "A child at the morning school asked today whether the Prophet would mind us carrying a dead person's things, "
     "while {B} sat at the back with {A_item} in a pocket. The teacher said that the Prophet kept a button from "
     "every person lost on the road, and that carrying them was a way of carrying their names. {B} got up and left "
     "halfway through the answer. But {B} came back for the evening lesson and sat in the front row, with {A_item} "
     "on the bench in plain sight. I had never heard that story about the buttons, and I do not know if it is true, "
     "and I am grateful for it either way."),
    ("S", "", "THE STORY GROWS",
     "{B} tells the little ones the story of {A_item} in the evenings, and it gets bigger every time. In the first "
     "telling {A} found it on the beach. Last night it came out of the belly of a fish as big as the island, and {A} "
     "had fought the fish for a day and a night to get it. {B} doesn't correct any of it, even when the children add "
     "their own parts. They ask for it every night, and I think {A} would have liked the fish."),
    ("S", "", "A NOOK UNDER THE THWART",
     "{B} has cut a place for {A_item} under the thwart of the old boat, so that it can come out with us every day "
     "without being lost over the side. It is a shallow nook where two planks meet, lined with dried moss, and it "
     "took {B} two evenings, because the wood is old and splits easily. Now {B} touches the plank above it at every "
     "launch and every landing, and this week the rest of the crew began doing the same. Nobody asked them to. I "
     "touched it this morning too and said a short prayer for {A}, and I meant every word of it."),
]

# ---------------------------------------------------------------- grief.ritual
POOLS["grief.ritual"] = [
    ("*", "", "THE LOAF WITH A NAME",
     "{Cook} scratched {A}'s name into the crust of tonight's loaf with a nail, and we passed it round the mess and "
     "each tore off a piece standing up. The heel was saved for {B}, because {A} always fought everybody for the "
     "heel, and {cook} waited by the table until {B} had eaten every crumb of it. It was the first solid food {B} "
     "has eaten since the funeral. That loaf used a third of our flour, and I would have given the rest of the sack "
     "to watch {B} eat."),
    ("*", "", "A HAND DEALT FACE DOWN",
     "At the card table tonight we dealt {A} in for one more hand, face down. Each turn a different player picked up "
     "{A}'s cards and played them the way {A} always did, badly and with total confidence. {A}'s hand won. Nobody is "
     "saying the deck was fixed, but {cook} dealt it and took a very long time over the shuffle. I want to see that "
     "deck."),
    ("*", "", "A ROW NOBODY WEEDS",
     "We planted {A}'s seeds today. {B} found them in a twist of paper in {A}'s coat pocket, with no label, and we "
     "gave them a row at the end of the garden. {B_He} dug the row alone and would not let anyone help, and then "
     "knelt there pressing the earth down over each seed with a thumb. The gardener thinks they are beans. If they "
     "come up, they'll be ready to pick before our twelve weeks are over. Keeping all of us alive long enough to eat "
     "them is my job, and right now I'm not doing it well enough."),
    ("*", "", "THE SHUTTER PROPPED OPEN",
     "Every evening since {A} died, somebody has propped the shutter of {A}'s old window open a hand's width, the "
     "way {A} always did for the night air, and every morning somebody closes it again. Nobody arranged this. "
     "Tonight I stayed up to see who it was, and it was three different people, one after the other, each of them "
     "checking the shutter and finding it already open. Their names stay with me."),
    ("*", "", "THE RUDE RHYME STAYS",
     "{A}'s rude rhyme about the stores keeper is staying on the latrine door, by the stores keeper's own ruling. It "
     "was painted over once by mistake, and today the stores keeper painted it back on in bigger letters with a "
     "border round it. {B} stood and read it for a long minute and nearly smiled. I'd have scrubbed it off a week "
     "ago if anyone had asked me, and I'm glad nobody did."),
    ("*", "", "A BIRTHDAY WE CHOSE",
     "Nobody knew {A}'s birthday, so {B} picked today, and we held it for {A} in the mess at supper. {Cook} baked a "
     "pie out of dried apples and the last of the flour, and we sang a birthday song that half of us got the words "
     "wrong to. The biggest slice went to {B}, and {cook} stood over the table until {B} had eaten all of it. That "
     "was the last flour in the stores, I signed it out myself, and I'd sign it out again."),
    ("*", "", "TEN PAST FOUR",
     "{A}'s wristwatch stopped at ten past four on the day {A} died, and nobody will wind it. It hangs on a nail by "
     "the common room door. A newcomer said today that it was broken and offered to fix it, and {cook} told the "
     "newcomer that it shows the right time twice a day and that is enough for us. I check it every time I walk "
     "past, and I don't know what I'm hoping to see."),
    ("*", "", "THE FIRST CUP TO THE GATEPOST",
     "Since {A} died, the first cup from every pot of tea has gone on the ground by the gatepost, where {A} always "
     "stood to drink it, and only then do the rest of us pour. A weed has come up in the wet patch there. {B} has "
     "been watering it with the dregs of {B_his} own cup, and today it put out a small yellow flower. It's a stupid "
     "little weed and I'm glad of it, and if anybody pulls it up I'll break their fingers."),
    ("*", "", "A DAY OF {A}'S CHORES",
     "Today four of us did {A}'s chores, every one of them, so we would finally understand how much {A} did that "
     "nobody ever saw. We did them badly. The well bucket came up half full, the lamps smoked, the dogs got fed "
     "twice, and the stove went out before supper because nobody knew it had to be banked at four. {A} used to have "
     "all of it finished by noon and never once mentioned it. I had the lamps, and I trimmed every wick wrong, "
     "though I watched {A} trim them a hundred times, because I was always too proud to ask how it was done. "
     "Tomorrow I'll ask {cook} to show me properly."),
    ("*", "", "CUTTINGS FROM {A}'S SILL",
     "{Cook} took cuttings from the green plant on {A}'s windowsill today, and every bunk room got one in a jam jar "
     "of water. {A} kept that plant alive through everything, watering it from {A_his} own cup on the days the water "
     "was rationed. Now there is a small green cutting on almost every sill in the camp. Ours is on the shelf above "
     "my bunk, and I've already knocked it over once and refilled the jar from my own cup. I don't even like plants."),
    ("*", "", "THE RUNT AND THE NAME",
     "The runt of the cat's litter was given {A}'s name today, because it is small and bad-tempered and steals food, "
     "and {A} would have loved that. It answered to the name at once, or at least it came running when {cook} said "
     "it with a bowl in hand. It sleeps in an old boot by the stove. Saying the name to a cat is easier than saying "
     "it anywhere else, and I've said it more times today than in the whole week since {A} died."),
    ("*", "", "A STORY, ONE SENTENCE EACH",
     "On the third night after {A} died we went round the fire telling one story about {A}, one sentence each, and "
     "the sentences did not agree. One person had {A} catching a fish that grew bigger every time it was mentioned, "
     "and the next had {A} losing a boot in a river and walking home in one. Everyone knew it could not all be true, "
     "and nobody minded. When it came round to {B}, the fire went quiet, and {B} told the last piece, the one that "
     "really happened: {A} carrying a stranger's child for two miles on the walk to this camp because the child's "
     "feet were bleeding. My sentence was about {A} snoring straight through the alarm bell, and it got the biggest "
     "laugh. I had never heard the true piece before, and I'm ashamed that I never once asked {A} how {A} got here."),
    ("*", "", "FOUR BRICKS AND A PLANK",
     "There's a bootprint of {A}'s in the dried mud by the well, with a notch in the heel where {A} cut the sole on "
     "wire. Somebody laid four bricks round it and a plank over the top so nobody would tread on it. Today I watched "
     "the children step round it the way you step round a sleeping person, and then I did the same."),
    ("*", "", "WALKING THE POSTS",
     "At dawn the whole camp walked the perimeter once for {A}, slowly and in a line, past every post and gate and "
     "corner where {A} ever stood watch. At the last corner {B} stopped, and the whole line stopped behind {B}, and "
     "nobody pushed. We stood there long enough that the patrol coming off night duty joined the end of the line. "
     "Then {B} walked on, and we followed {B} back to the gate. The walk was my idea, and it's the only thing I've "
     "got right this week."),
    ("*", "", "WHAT {A} SHOUTED UP THE STAIRS",
     "Every morning since {A} died, the bunk keeper has shouted up the stairs the same thing {A} used to shout at "
     "first light, word for word and in the same flat voice, and the whole bunkhouse groans the way it always did. "
     "This morning a new arrival asked what the words meant, and ten people answered at once and no two of them "
     "agreed. {A} never explained it to anybody, and now nobody can. I gave my own answer with the others, and I'm "
     "fairly sure mine was wrong too."),
    ("*", "", "RIBBON AND SWEETS",
     "At the trading today every household gave a handful of what it had, and the whole lot was set aside as {A}'s "
     "share, to be traded next week for something small and useless for the children: ribbon, a tin whistle, boiled "
     "sweets. {A} used to do that out of {A_his} own share every trading day and pretend it had been a mistake. We "
     "aren't going to tell the children whose gift it is. They'll work it out, and I want to be there when they do."),
    ("*", "", "CHALK STARS",
     "Somebody climbed up on a bunk last night with a stub of chalk and drew a star on the rafter over {A}'s bed. By "
     "this morning someone else had drawn a star over every bunk where one of our dead used to sleep. The children "
     "lay on their backs tonight and counted them out loud. There are more than there should be, and I'm the one who "
     "sends people out."),
    # ---- W
    ("W", "", "NAMES ON THE SCOREBOARD",
     "The clerks chalked {A}'s name on the old stadium scoreboard today, under the list of our dead, at the top of a "
     "new column because the first one was full. {B} held the ladder and kept looking at the ground. I don't like "
     "that we needed a new column, and I like even less how fast we filled the first one."),
    ("W", "", "THE RED SEAT IN ROW TWELVE",
     "{A}'s seat in the lower stands was painted red today, row twelve, ninth from the aisle, which is how the FOB "
     "marks the seats of its dead. {B} brought a cushion from the bunks and set it on the seat, which is against "
     "regulations, and the duty officer walking past suddenly found something very interesting to look at on the far "
     "side of the field. {B_He} sat beside the red seat through the whole evening meal and ate there with the bowl "
     "on {B_his} knees. I took my own bowl up and sat on {B}'s other side, and the duty officer didn't see me "
     "either."),
    ("W", "", "A TRAY AT THE HEAD OF THE TABLE",
     "We set a full tray at the head of the squad table tonight for our dead, as the FOB does on the night after a "
     "funeral, and nobody touched it. At midnight a stray from the kennels got in and ate the whole tray, and nobody "
     "drove the dog off. {Cook} came in, saw the empty tray and said that at least it had gone to somebody. That "
     "tray was a full day's rations for one of us, and we have come home light from the last raids, so half the "
     "squad went to bed hungry tonight. I'd still rather a hungry dog ate it than throw it out in the morning, but "
     "I'm the one who brought home too little to fill the other trays."),
    ("W", "", "THE GAP IN THE LINE",
     "At morning formation today the squad left a gap a pace wide where {A} used to stand, on the sergeant's order, "
     "and stood eyes front across it for the whole inspection. Isaac walked the line himself and stopped at the gap "
     "for a moment before moving on. The recruit who was supposed to fill {A}'s place stood behind the gap instead, "
     "staring at the back of the next person's head and turning red to the ears. That recruit had been issued {A}'s "
     "helmet that morning and kept it tucked under one arm instead of wearing it. Tomorrow the line closes up again, "
     "because the sergeant says one morning is what the FOB gives. I'd have kept the gap for a week, and I'd have "
     "been wrong, because we need that recruit in the line more than we need the space."),
    ("W", "", "RED OVER THE ROOFTOPS",
     "A red flare went up from the stadium roof at midnight for {A} and hung over the rooftops for most of a minute "
     "before it burned out. Isaac doesn't allow flares to be wasted, so the quartermaster signed it out as used in "
     "training. Everybody knows that's a lie, and I'd bet Isaac knows it too. I watched it from the east post, and "
     "I'm glad somebody took the risk."),
    ("W", "", "THE KENNELS LET OUT",
     "The handler let the dogs out at dusk tonight for {A}, which is how the FOB marks its dead, and the whole pack "
     "stood in the yard and howled. It was an ugly, honest noise. {B} walked into the middle of the pack and stood "
     "there with the dogs pressing against {B_his} legs until they quieted, and then sat down in the dirt and pulled "
     "{A}'s dog into {B_his} lap. The dog let {B} hold it there for half an hour, which it has never done for anyone "
     "but {A}. Afterwards {B} told me it was the first time since {A} died that the noise outside had matched the "
     "noise inside. It was the same for me, and I didn't say so."),
    ("W", "", "A CASING FOR {A}",
     "The squad hung one spent casing on the perimeter fence tonight for {A}, a brass loop on a twist of wire beside "
     "the others for our dead. {A} was the one who always picked up casings after practice so they could be "
     "reloaded, so the sergeant took one of {A}'s own out of the bucket. When the patrols pass that stretch of "
     "fence, they flick the brass with a finger and it rings against the wire. The sergeant hasn't told them to "
     "stop, and I've done it myself four times tonight."),
    ("W", "", "{A}'S WALK",
     "The sergeant wrote \"{A}'s Walk\" next to the north patrol route on the duty board this morning, because that "
     "was the route {A} asked for every time and walked better than anybody. By night the name was on the radio too. "
     "\"Patrol on {A}'s Walk, all quiet,\" the operator said at every check, a dozen times before midnight, and nobody "
     "on the net corrected it. I was on the south post and heard every call. I thought the name would make the night "
     "harder, and it made it easier, and I still don't understand why."),
    ("W", "", "THE LAST PACK IN THE STORES",
     "The sergeant opened the last pack of cigarettes in the FOB stores tonight for {A}, who smoked on every night "
     "watch and was always cadging one off somebody. We each lit one in the yard and let it burn down without "
     "smoking it, so for a few minutes there was a line of small red lights along the fence. The quartermaster wrote "
     "the pack off as spoiled stock. Half the squad would have traded a day's food for one of those cigarettes, and "
     "not one person put theirs to their mouth. I'd have smoked mine any other night, and tonight I couldn't."),
    # ---- S
    ("S", "", "A WHITE SHELL FOR {A}",
     "A white shell sits on the ledge of the long house for each of our dead, and {A}'s is the new one at the "
     "corner. {B} has polished it every morning and evening since the prayers for {A}, until today an Elder gently "
     "pointed out that it was white to begin with. {B_He} put the cloth down and cried with both hands over {B_his} "
     "mouth so the children would not hear. That evening the Elders themselves moved {A}'s shell nearer the lamp, "
     "where it shows best. I took the polishing cloth away while {B} was at prayer and hid it in my own chest, and I "
     "will give it back the moment {B} asks for it."),
    ("S", "", "{A}'S NAME TO THE TIDE",
     "At the turn of the tide this evening we stood in the shallows and each said {A}'s name to the water, as the "
     "island does for its dead. When it came to {B}, the water was up to {B_his} knees, and {B} shouted the name so "
     "loud that the fishermen on the jetty turned round. I could not get mine above a whisper, and I am ashamed of "
     "that."),
    ("S", "", "A STONE FOR EVERY YEAR",
     "We built a cairn for {A} on the headland today, one stone for every year {A} lived, and each stone was carried "
     "up by somebody who knew {A}. It took the whole day, because the path is steep and the children insisted on "
     "carrying the biggest stones they could lift, and one of them dropped a stone on a foot and had to be carried "
     "down. By evening the cairn stood higher than my shoulder. The Elder said the prayer for the dead over it, and "
     "the fishermen stood at the back with their caps in their hands. I carried three stones up myself. When the "
     "Elder counted the years out loud at the end, there were far too few of them for a person who worked as hard as "
     "{A} did, and I had to walk down the path before the prayer was finished."),
    ("S", "", "THE ANSWER AT ROLL",
     "At the dawn roll the watch whistled each name, and whistled {A}'s with the others, though everyone knew no "
     "answer would come. In the silence after it, the whole shore whistled the answer back together, softly, once, "
     "for {A}. Nobody had planned it. The Elder said afterwards that it is not in the teaching, but did not forbid "
     "it. I was the one who started it, and I did not know I was going to until I had already done it."),
    ("S", "", "CRUMBS AT THE ROOT OF THE TREE",
     "At the evening meal each of us broke a crumb off our bread for {A}, and afterwards the crumbs went into the "
     "earth at the foot of the Prophet's tree with the evening prayer. It was a small dark handful, and the birds "
     "will get most of it. The Elders say nothing given in love is wasted. I had the heel of the loaf tonight, the "
     "part I would normally keep for myself, and for a moment I held on to it, because our raids have come home "
     "light all week and there has been very little bread. Then I thought about how {A} gave {A_his} bread to the "
     "children almost every night, and I put the whole heel in the ground. I'm still hungry, and I'd do it again "
     "tomorrow."),
    ("S", "", "ONE NOTE FROM THE BUOY BELL",
     "We rang the old buoy bell for {A} all through the night, one note out over the water on every quarter hour, in "
     "shifts of an hour each. {B} took the hour before dawn. Each time, {B} counted the seconds between the strike "
     "and the end of the echo, and then struck again exactly on the quarter, without missing one. The Elder says the "
     "sound carries to the far shore, and I believe it. I took the hour before {B}, and then I stayed on the jetty "
     "through {B}'s hour too, because I did not want {B} out there alone at the end of it."),
    ("S", "", "A HANDSBREADTH OF CLOTH",
     "The weavers wove {A}'s colours into the long cloth today, a handsbreadth of red-brown and grey in the pattern "
     "of the hills, between the bands for our other dead. The Elders let {B} pull the last thread tight. {B}'s hands "
     "were shaking so badly that it took three tries, and nobody offered to help, because that thread is pulled by "
     "the one closest to the dead. I stood behind {B} so the others could not see {B}'s face, and I prayed that Her "
     "Light keeps that thread and keeps {B} with it."),
    ("S", "", "LISTENING FOR {A}",
     "At first light we stood on the shingle in silence until the sun was clear of the water, listening for the "
     "Prophet's word, as we do each morning. Afterwards {B} told me that {B_he} had been listening for {A} instead "
     "the whole time, and was afraid it was a sin. I asked the Elder about it, and the Elder said there are much "
     "worse prayers than that one and to let it be. {B} was the first one out on the boats today and the last one "
     "in, and brought in more fish than anybody. Tonight I'll tell {B} exactly what the Elder said, word for word, "
     "because {B} spent the whole day out there thinking it was a sin."),
    ("S", "", "SEAWATER UP THE STEPS",
     "We climbed the chapel steps barefoot for {A} today, one at a time through the whole day, each of us carrying a "
     "handful of seawater from the shore to pour on the top step. Some of the children made the trip a dozen times "
     "and spilled most of it on the way. By evening the stone was dark and wet from bottom to top. {B} went last, "
     "poured the water and then sat on the top step until the stars were out, with {B_his} feet cut and bleeding "
     "from the shells on the path. I brought a blanket up after dark, and {B} let me put it round {B_his} shoulders "
     "and even leaned on me for a while. That is more than {B} has let anybody do since the prayers for {A}, and I "
     "am going to wash and bind those feet before {B} sleeps."),
]

# ---------------------------------------------------------------- grief.vow
POOLS["grief.vow"] = [
    ("*", "", "THE CHARCOAL PLANK",
     "{B} has drawn every nest, den and sleeper's hole anyone has ever reported onto a long plank in charcoal and "
     "hung it in the gatehouse. It took four nights and a lot of arguing, because half the scouts remember the same "
     "street differently. Now everyone who comes in with a new place finds {B} waiting at the gatehouse with a stub "
     "of charcoal, and the plank is slowly going black. Yesterday the water crew changed their route because of a "
     "mark {B} put there the day before. I told {B} it's the most useful thing in {camp}, and {B} said, \"Not yet,\" "
     "so tonight I sent every scout to the gatehouse before supper."),
    ("*", "", "THE BELL ON A STRING",
     "{B} spent today teaching the recruits to cross a dark room without a sound, the way {A} once taught {B}. {B} "
     "strung a bell across the middle of the storeroom, put out the lamp and sent them through one at a time, "
     "because a Clicker finds you by the noises you don't notice you are making: a boot scraping, a pack strap, "
     "breathing through the nose. Three of them rang the bell in the first hour, and {B} sent each one back to the "
     "door to start again. When one recruit asked why we were doing this now, so soon after {A} died, {B} said that "
     "{A} would have been teaching it today, so somebody has to. By evening the last recruit crossed the whole room "
     "without touching the string, and when the lamp went back on, {B}'s hands were shaking so badly that {B} had to "
     "sit down on the floor. {B} hasn't slept a full night since {A} died, so I'm taking {B}'s watch tonight, and "
     "I've told the sentries not to wake {B} unless the camp is attacked."),
    ("*", "", "NOBODY GOES OUT ALONE",
     "{B} stood at the gate all day today and would not let anyone go out alone, not even to the well. {B_He} had "
     "chalked it on the gate board in letters a hand high, NOBODY GOES OUT ALONE, and when a scout tried to go for "
     "firewood without a partner, {B} stood in the gateway and would not move until a second scout was fetched. The "
     "stores keeper complained that half the day's work did not get done, because every job now took two people. By "
     "evening {B}'s voice had gone hoarse from arguing, and {B} was still standing there when the gate was shut. I "
     "didn't overrule {B} today, and tomorrow I'll find {B} a partner for the gate too."),
    ("*", "", "A DOOR GOES SECOND",
     "{B} will only go through a doorway second now, with a hand on the shoulder of whoever goes first. When a scout "
     "asked why, {B} said, \"So someone has a hand on me, and I have a hand on someone.\" Half the salvage crew are "
     "doing it too, and it slows us down at every door. A few lost minutes are worth it if it keeps {B} coming out "
     "with us at all."),
    ("*", "", "CHARCOAL BETWEEN THE LAYERS",
     "{B} has sewn eight masks out of layered cloth with crushed charcoal packed between the layers, and tested "
     "every one by holding {B_his} face over a barrel of burning rags. Five of them failed, and {B} coughed for an "
     "hour after each one. The three that passed went to the salvage crew with one instruction, said every time: put "
     "it on before the door, not after. {B} started on them after the funeral and has hardly slept since. We have "
     "three masks for {n} of us, so tomorrow I'm trading for more cloth and charcoal."),
    ("*", "", "SO YOU WILL KNOW IT",
     "{B} told the recruits today exactly how {A} died, with nothing softened, because {B} wants them to know what "
     "this work costs before they go out on it. One recruit at the back was sick on the floor halfway through. {B} "
     "handed over a cloth, waited, went on to the end, and then said, \"So you will know it,\" and walked out. Tonight "
     "two of the recruits came to me and asked to be taken off the next raid, and I said no."),
    ("*", "", "A HAND HIGHER",
     "The fence on the weak side of {camp} stands a hand higher tonight, because {B} has dug post holes there every "
     "morning before dawn this week. The ground is packed hard with stones, so each hole took most of an hour with a "
     "spade and an iron bar, and {B} set every post true with a stone tied to a string. Both of {B}'s palms are open "
     "and weeping, and {B} says it still isn't enough. I've wrapped those hands twice, and tomorrow I'm taking the "
     "spade away and digging the last ten holes myself."),
    ("*", "", "FOUR IN THE MORNING",
     "Since the funeral {B} has been getting up at four every night to walk the fence alone, learning every sound "
     "the camp makes at that hour: the loose shutter, the drip from the gutter, the gate chain knocking against the "
     "post. Tonight {B} told me that nothing is getting over that fence while {B} is awake to hear it. Three hours "
     "of sleep a night is all {B} gets now, and {B_his} eyes have gone red at the rims, and at supper {B} fell "
     "asleep sitting up with the spoon in hand. The night sentries have started leaving a hot cup on the corner post "
     "for {B} at four, which was their own idea. I'm making {B} sleep through tomorrow night, even if I have to walk "
     "that fence at four myself."),
    ("*", "", "TIN BELLS ON THE OUTER WIRE",
     "{B} hung tin bells along the outer wire yesterday and tested them from three sides by throwing stones. At two "
     "this morning a fox set them off, and half the camp was up with lamps and knives before anyone saw what it was. "
     "Nobody complained at breakfast, because every one of us has lain awake listening to the dark since the "
     "funeral. I'm leaving the bells up."),
    ("*", "", "THE MORNING ROUND OF WRISTS",
     "Every morning now {B} walks the bunk rows with a lamp and checks every wrist and neck for bites, quick and "
     "firm, while {cook} follows with a bucket of water for washing. {B} started the morning after the funeral, "
     "because one hidden bite can kill everyone in a bunkroom before morning. People complain, and {B} gives them "
     "the same answer every time: \"Hold out your arm.\" Yesterday one of the older sentries refused, and {B} stood in "
     "front of the bunk without moving until the sentry gave in. {B}'s own wrists are rubbed red, because {B} checks "
     "them again every night before lying down. We grumble about it at breakfast. I make sure {B} checks my wrists "
     "first, so the others can see me do it and stop arguing."),
    ("*", "", "THE FLAT LIGHT",
     "{B} asked for the dusk watch today, the worst hour, when the light goes flat and the shapes beyond the fence "
     "stop being shapes. {B_He} stood at the same gap in the fence through the whole of it with a cup of tea that "
     "went cold untouched, and at the change of watch told me that nothing was getting in at that hour while {B} was "
     "the one looking. {B}'s fingers had gone stiff from gripping the rail, and I had to rub them before {B} could "
     "let go. I'll stand the dusk watch with {B} tomorrow, because nobody should face that hour alone two nights "
     "running."),
    ("*", "", "A CARPET OF BOTTLES",
     "{B} covered the floor of the storage shed with bottles and tin cans and has made every raider cross it in "
     "socks, one at a time, for an hour a day. Most of them broke something on the first try, and two cut their feet "
     "badly enough that {medic} came to complain to me about it. {B} only swept the glass into a corner, laid out "
     "new bottles and said, \"The floors out there are worse.\" This evening {B} crossed it eleven times in a row "
     "without a sound. I tried it myself after supper and broke two bottles before the halfway mark, so I'm going "
     "back tomorrow until I can do it."),
    ("*", "", "THE ROPE ON THE STAIRS",
     "The rope {B} ties around the salvage crew saved a recruit today, when a stair gave way in the old apartment "
     "block and the recruit dropped through to the waist. {B} has tied the crew together on every stairwell since "
     "the funeral, waist to waist with ten feet of rope between each of us, and we have cursed it on every corner. "
     "Today the recruit hung there with legs kicking over the dark of the stairwell, and {B} and I held the weight "
     "on the rope until the others could pull the recruit out. {B}'s palms are burned raw where the rope ran through "
     "them, and the recruit has a gash down one thigh from the broken stair that took {medic} fourteen stitches to "
     "close. Nobody cursed the rope on the walk home, me included, and I curse everything."),
    ("*", "", "EVERY WAY OUT",
     "{B} has walked every building in {camp} and written every exit on a slate, with where to run from each one, "
     "and now tests us at night with a bell. When the bell rings you have to name your two nearest ways out and run "
     "to one of them before {B} counts to ten. \"A second way out is the one somebody will need,\" {B} says. Last "
     "night I named a door that was nailed shut weeks ago, and {B} made me walk the building three times before I "
     "was allowed back to bed."),
    # ---- W
    ("W", "", "A POST AT THE RIVER",
     "{B} asked for the post at the river border, where the Scars cross at night, and carried a cot and a flask down "
     "there the same evening. The sergeant signed for it on the spot, because that post has been quiet for months "
     "and nobody wants it. On the second night it was not quiet: {B} fired the flare at two in the morning, and the "
     "patrol caught three Scars halfway across the water. {B} has not come back up to eat since. I'm going down "
     "there tomorrow with food and a relief, and I'm bringing {B} back up whether {B} likes it or not."),
    ("W", "", "HOLD STILL",
     "{B} has spent four hours a day on the range with the long rifle since the funeral, learning to hold still. The "
     "armourer said a quarter inch off at that distance is good enough, {B} said it is not, and today the armourer "
     "gave up arguing and handed over a full box of practice rounds. Those rounds were meant to last the whole squad "
     "two weeks, and I signed for them anyway."),
    ("W", "", "THE ISLAND CROSSING ON THE TABLE",
     "{B} spent the whole afternoon in the intelligence tent bent over the chart of the water route to the Seraphite "
     "island, until the duty officer brought over a chair. {B} took notes in a hand that would not keep still and "
     "traced the crossing twice in pencil, from our boathouse to the island's south rocks, pressing so hard that the "
     "pencil tore through the paper at the shore. \"You will get your turn,\" the officer said. {B} said, \"I know,\" "
     "and folded the chart into a pocket before anyone could stop it. {B} has not been in a boat since the funeral "
     "and has never crossed open water at night. I'm asking the sergeant to keep {B} off every crossing list this "
     "week, and {B} is going to be furious with me."),
    ("W", "", "THE FLARE CARRIER",
     "{B} volunteered today to carry the flares on the night patrols, six to a satchel, which is the heaviest and "
     "slowest job on the squad and the one nobody wants. {B_He} told the sergeant why: from the back of the line, "
     "with the light in hand, a person can see every back in front and count them. The sergeant didn't like it, "
     "because it puts {B} last through every door, but signed it for this week. {B} went out tonight with the "
     "satchel and came back with every flare unused and the whole patrol accounted for, and stood at the gate "
     "counting them in a second time. The satchel strap has rubbed {B_his} shoulder raw already. I'm letting {B} "
     "carry it anyway, because counting heads is the thing {B} needs to do right now."),
    ("W", "", "A BOOK OF WHISTLE CODES",
     "{B} has spent every night since the funeral up on the roof with a book of Scar whistle codes that the "
     "quartermaster bought from a trader for two tins of beans. It is a bad copy with half the pages torn out, so "
     "{B} works out the missing calls by whistling them under {B_his} breath and writing down what each one probably "
     "means. The dogs hear it through the roof and bark, and the kennel handler has been up twice to complain. {B} "
     "says that the next time Scars are whistling in the trees near one of our patrols, somebody on that patrol is "
     "going to understand what they are saying. Last night {B} came down and taught me the calls for one coming, two "
     "coming and fall back, and made me repeat them until I had them right. Most of the other codes are only "
     "somebody telling the others where they are. I'm taking that book to the sergeant in the morning, because if "
     "{B} is right, the Scars have been telling each other where our patrols are for months, and none of us were "
     "listening."),
    ("W", "", "WHAT THE NORTH WALL HEARD",
     "{B} stood on the north wall last night and shouted at the Scars across the dark for an hour, everything {B} "
     "had been holding in. The guard let {B} finish and then handed over a canteen. The Scars probably heard "
     "nothing, but every dog in the kennels barked until dawn. The sergeant wants {B} on report for waking the camp, "
     "and I'm going to talk the sergeant out of it before breakfast."),
    ("W", "", "SILENT BIRDS AND NEAT ROOFS",
     "{B} has been taking the recruits out on the stadium ramps every afternoon this week to teach them the signs of "
     "a Scar ambush: birds that have gone quiet, the scrape of a bone whistle, a rooftop that looks too neat. Two "
     "recruits quit in the first three days, because {B} made them lie still on the concrete for an hour at a time. "
     "{B} didn't argue with them. Today one of the ones who stayed stopped the whole patrol at the second ramp "
     "because the pigeons had gone quiet, and there was a Scar lookout behind the old billboard. I've been out on "
     "those ramps for weeks, and I walked right past that spot."),
    ("W", "", "THE LEAVE CHIT IN FOUR",
     "{B} tore up the leave chit the sergeant offered this morning, first in half and then in four, and signed on "
     "for the next three raids instead. The sergeant had offered the leave because {B} has not taken a day off since "
     "the funeral and is down to skin and bone. \"Rest is for after,\" {B} said. The sergeant said that is what people "
     "say until they fall over, then thought about it and signed on for the same three raids. I signed on too. "
     "Somebody has to carry the first aid on those raids, and I would rather it was somebody who can tell when {B} "
     "is about to fall over."),
    # ---- S
    ("S", "", "THE EDGE BLESSED AT LOW TIDE",
     "{B} brought a machete down to the flats at low tide and knelt in the wet sand while the Elder blessed the "
     "edge. The blade was sharp already. {B} told the Elder that {B} wanted the old words on it, so that the Wolves "
     "would hear them in the dark before the blade reached them. The Elder looked at {B} for a long time before "
     "saying the words, and afterwards held {B}'s head for a moment, the way you hold a child's. I don't think the "
     "Elder should have agreed, and I'm going to ask at evening prayer whether a blessing can be given for that."),
    ("S", "", "A VOW FOR THE WIND",
     "{B} climbed to the headland at dusk and whistled a vow into the wind, the way we do for the things we cannot "
     "say aloud, a long fall of notes that ended on one hard note. The Elder listening from the path told me "
     "afterwards that it was not a prayer but something older, something the Prophet also knew. {B} came down after "
     "dark and ate a full bowl for the first time since the last burial, and then slept straight through until "
     "morning prayer. I don't know what {B} promised up there, and I'm going to stay close to {B} until I do."),
    ("S", "", "WAX AND A NAME",
     "{B} waxes a new bowstring every night after prayers and says the same name under {B_his} breath at every pass "
     "of the wax. I know whose name it is, and I won't write it here. At that rate a string lasts a few weeks, and "
     "the ropemaker has started complaining about the wax. I'll bring {B} more wax from the next raid before I ask "
     "{B} to stop."),
    ("S", "", "ON THE STONE TILL THE LAMP WENT OUT",
     "{B} knelt on the stone floor of the chapel from dusk until the lamp burned dry, with both hands open on "
     "{B_his} knees, and the Elder who came in at dawn found {B} still there, grey in the face and unable to "
     "straighten up. {B_He} said one thing to the Elder: that {B} would go on the next raid against the Wolves and "
     "would not come back to the island with an empty boat. The Elder agreed to let {B} go and said a blessing over "
     "{B_his} hands, because {B} asked for one. Two of the fishermen had to lift {B} to {B_his} feet, because both "
     "knees had locked from the cold stone. I took {B} a cup of hot tea afterwards and left it by the door, and when "
     "I came back the cup was empty and {B} was in the long house eating a full bowl. I will put {B} beside me on "
     "that raid, where I can see {B} the whole time."),
    ("S", "", "THE OLD WAR CHANT",
     "{B} has learned the old war chant from the oldest of the Elders, who last sang it before the island had a "
     "wall, and has sung it on the shore every night this week until {B_his} voice gave out. It is a slow, rough "
     "thing sung deep in the throat. On the second night the young people at the fires started hushing each other to "
     "listen, and today two of them asked {B} to teach them. {B} wants to start tomorrow. I don't know if it is "
     "right to put a war chant in the mouths of children, so I'm going to the Elder in the morning before {B} "
     "begins."),
    ("S", "", "THE PIT IN THE REEDS",
     "{B} has dug a pit in the reeds along the shore path where Wolf scouts come ashore, with sharpened stakes at "
     "the bottom and sedge laid across the top, all of it done at low tide in the dark over five nights. {B_He} told "
     "nobody but the Elder, who did not forbid it and said a prayer over {B_his} hands. I only found out because I "
     "followed the mud on {B}'s boots. I went down at low tide this evening to look, and I could not see it even "
     "standing next to it. It is good work, and it is twenty steps from where our children dig for clams. I am "
     "telling the boat crews and the children's keepers where it is tomorrow morning, whether {B} likes it or not."),
    ("S", "", "COUNTING THE LIGHTS",
     "{B} brought the Elders a count today that may tell us when the Wolves are coming. Every night since our loss "
     "{B} has climbed the cliff to count the white lights of the Wolves' camp across the water and written the "
     "number on the rock in charcoal. The number changes, and {B} noticed that it drops on the nights before their "
     "boats come near the island. {B} thinks those are the barracks where their raiding crews sleep, and the lights "
     "go out because the crews are already on the water. The Elders listened for a long time and then sent two "
     "scouts up the cliff with {B} tonight to learn the count. If {B} is right, we will know a night ahead when they "
     "are coming, and that is worth more than anything our raids brought home this week."),
    ("S", "", "THE TILLER, NOT THE OAR",
     "{B} asked the Elders for the front oar on last night's crossing to the mainland, the most dangerous seat in "
     "the boat, and the Elders gave {B} the tiller instead. The crossing had to be made before dawn with muffled "
     "oars and no light, and the front oar is the first to be shot at if a Wolf patrol is waiting on the far shore. "
     "The scouts told me {B} steered the whole way there and back without speaking and brought the boat home by "
     "first grey with every scout in it. {B} knows why the Elders chose that seat, and this morning {B} went to the "
     "prayer house and stayed on {B_his} knees through two prayers. I think the Elders want {B} alive more than {B} "
     "does right now, and I'm going to ask them to give {B} the tiller again on the next crossing."),
]

# ---------------------------------------------------------------- grief.end.ok
POOLS["grief.end.ok"] = [
    ("*", "", "OPENING THE SHUTTERS",
     "{B} opened the shutters on {A}'s side of the long room today, for the first time since {A} died. The room had "
     "been shut up so long that it smelled of damp blankets, and the whole row of bunks was grey with dust. {B} "
     "stood at the window breathing for a while, then swept the floor and shook out every blanket, {A}'s too. It's "
     "only a window, and I was glad to see it open."),
    ("*", "", "TWO GREEN SHOOTS",
     "The beans {A} planted before {A_he} died have come up, and {B} has taken them over. {A} pushed the seeds into "
     "a cracked pot on the windowsill, and after the burial nobody remembered they were there. This morning {Cook} "
     "shouted across the room and {B} came over to look: two green shoots, bent double, just starting to open. {B} "
     "watered them with a whole cup and then went and fetched a second one, and has moved the pot twice since to "
     "keep it in the light. If they live, we'll get a handful of beans from that pot, and I'm going to eat mine "
     "slowly."),
    ("*", "", "A LULLABY ACROSS THE GAP",
     "{B} taught a newcomer who couldn't sleep the lullaby {A} used to hum at night, one line at a time across the "
     "gap between their bunks. The newcomer came to us half starved and has woken up shouting every night since. By "
     "the third night the newcomer sang it back, flat and off key, and fell asleep halfway through. So did {B}, for "
     "the first full night since {A} died. The whole room slept till morning, me included."),
    ("*", "", "A BABY NAMED FOR {A}",
     "A baby born in the south hut this week was given {A}'s name, and the parents asked {B} to hold the baby at the "
     "naming. {B} held it very carefully in both arms, the way you carry a full pot across a crowded room. The baby "
     "got hold of {B}'s finger and wouldn't let go, so {B} stood through the whole naming with one hand trapped. "
     "Afterwards {B} told the parents three stories about {A} that I had never heard, and they laughed until they "
     "cried. I had to step outside for a minute, and it was still a good day."),
    ("*", "", "TAR TO THE ELBOWS",
     "{B} fixed the leak above {A}'s old bunk today, the one {A} kept meaning to fix. All morning {B} was up on the "
     "roof with a bucket of hot tar, hammering and grumbling, and the dripping stopped by noon. Down came {B}, "
     "tarred to the elbows, and ate two bowls of soup. It's the first job {B} has finished since {A} died, and I "
     "made sure everyone saw the roof."),
    ("*", "", "RESOLED WITH TYRE RUBBER",
     "{B} resoled a newcomer's boots today with a strip of tyre rubber, the way {A} once resoled {B_hers}. The "
     "newcomer walked in last week with both soles worn through, and {B} spent the whole evening by the stove "
     "cutting, gluing and stitching, with the boots clamped between {B_his} knees. {B} didn't mention {A} once. When "
     "the newcomer said thank you, {B} said it was nothing. It was what {A} did for {B} the day they met, and I'm "
     "glad {B} has somebody to look after again."),
    # ---- W
    ("W", "", "THE ORDER OF THE PARTS",
     "{B} taught the new recruit to clean a rifle today, exactly the way {A} taught {B}. The recruit has been here a "
     "week and still shakes when holding a weapon, so the sergeant asked {B} to sit with the recruit after supper. "
     "{B} laid the parts out on a cloth in {A}'s order, brush, oil, the patch through the barrel once and only once, "
     "and made the recruit do it six times until the shaking stopped. Halfway through, {B} realised it was {A}'s "
     "routine down to the jokes, and kept going anyway. The recruit can strip that rifle with eyes closed now, so "
     "I'm putting the two of them on the same patrol."),
    ("W", "", "A ROUND ON {A}",
     "{B} stood the whole squad a round in {A}'s name tonight with the last of the barley beer. {A} always said "
     "{A_he} owed everyone a drink for the time {A_he} dropped the squad's cards in the river, and never paid it, so "
     "{B} stood up in the mess and announced that {A} was paying now. The squad cheered so loud the sergeant came to "
     "see what was wrong. There was enough for two small cups each. The barrel is dry now, and I'd say it was worth "
     "every drop."),
    ("W", "", "ALL FOUR VERSES",
     "{B} sang on the walk back from the river post today, for the first time since the funeral. It was the patrol "
     "song, the dirty version, all four verses, and by the second verse the whole squad was singing along. The "
     "corporal pretended not to hear and was caught mouthing the third. We came through the gate still singing, and "
     "I didn't tell anyone to stop."),
    # ---- S
    ("S", "", "THE FIRST NET BOAT",
     "{B} went out in the first net boat this morning, the place that was always {A}'s, and hauled up the best catch "
     "we have had in weeks. The net came up heavy and silver at dawn, and one big fish flapped on the planks longer "
     "than all the rest. {B} held it up and said it was for the table, and the whole boat cheered as if an Elder had "
     "blessed it. We ate it at supper with the last of the salt. {B} said the grace and put {A}'s name in it, and "
     "{B}'s voice did not shake once."),
    ("S", "", "TEACHING THE LONG CALL",
     "{B} taught a small child the long whistle today, the call {A} was known for across the whole island. The child "
     "had been tugging at {B}'s sleeve for days asking for it, and this morning {B} finally knelt on the shingle and "
     "showed the shape of the lips and the breath. The child could only manage a squeak. Then {B} stood up and "
     "whistled the whole call the way {A} taught it, and the fishermen on the landing stopped mending and turned to "
     "listen. It is the first time that call has been heard on this beach since {A} died. The child has been "
     "squeaking at the gulls all afternoon, and I have not had the heart to ask for quiet."),
    ("S", "", "A LAUGH AT EVENING PRAYER",
     "{B} laughed out loud during evening prayer tonight, and then the whole hall laughed with {B}. An old Elder "
     "stumbled over a word in the reading and got it wrong three times running, and {B} let out a loud, helpless "
     "bark of a laugh before {B_he} could stop it. For a moment everyone froze. Then the Elder started laughing too, "
     "and then the whole room, row by row, until the reading had to wait. {B} has not laughed since the burial. I "
     "believe Her Light was pleased, and so was I."),
]

# ---------------------------------------------------------------- grief.kid
POOLS["grief.kid"] = [
    ("*", "Bkid par", "THE BENT SPOON",
     "{B} eats every meal with {A}'s bent tin spoon, soup, porridge and even bread. On the first day {cook} offered "
     "a clean spoon, and {B} looked at it like a stranger and held on tighter to the bent one. Since then {cook} "
     "hasn't offered again. Tonight I came into the kitchen late and found {cook} polishing that bent spoon by the "
     "lamp, carefully, after {B} had gone to sleep. I wasn't meant to see that, and I'm not telling anyone."),
    ("*", "Bkid par", "THE SLATE",
     "{B} keeps a slate of questions for {A} by the stove, and every morning there are new ones. Is it dark there? "
     "Does it hurt? Can {A} see the camp? The slate was {A}'s, and {B} writes on it in chalk after everyone has gone "
     "to bed. {Cook} wipes it clean every night before banking the stove, and every morning the questions are back, "
     "written slowly, with the tongue between the teeth. Nobody here is cruel enough to answer with the truth, and "
     "all of us read them. I read them over breakfast and can't get anything else done until noon. {Cook} thinks we "
     "should answer one question at a time, honestly, in small pieces. I think that's right, and I have no idea how "
     "to start."),
    ("*", "Bkid sib", "A FORT WITH TWO DOORS",
     "{B} built a fort behind the stove today out of blankets and chairs, with two doors, and the second door is for "
     "{A}. Anyone who tries to crawl in through that one gets a stern look, so the rest of us go in by the first "
     "door, one at a time, sit on the floor and say it's a fine fort. {B} served us water in thimbles and kept the "
     "space by the second door empty the whole time. It is a fine fort, and warm on the stove side. I'm too old to "
     "sit on that floor for an hour, but I'll be back in there tomorrow."),
    ("*", "Bkid", "THE ANGRY KIND",
     "{B} kicked {cook} in the shin today, hard, after kicking the fence and the water bucket first. Since the "
     "burial {B} hasn't cried once, and today it all came out as kicking, in boots much too big, and then {B} stood "
     "there waiting to be punished. {Cook} didn't shout, but picked {B} up like a sack of flour, carried {B} into "
     "the pantry, where there is nothing breakable, and sat down on the floor there until the kicking turned into "
     "crying. Now {cook} has a bruise the size of a fist, is limping, and says it doesn't hurt. I'm doing {cook}'s "
     "supply run tomorrow so that leg can rest."),
    ("W", "Bkid par", "A SMALL STIFF SALUTE",
     "{B} saluted every soldier who walked past the bunkhouse today, small and stiff and with the wrong hand, "
     "because that is how {B} saw them salute {A} at the burial. The soldiers saluted back properly, with straight "
     "faces, and one sergeant saluted twice. By evening the whole yard had come past to salute {B}. At supper {B} "
     "fell asleep with the arm still half raised. I'm teaching {B} the right hand tomorrow."),
    ("W", "Bkid sib", "COPY THAT",
     "{B} reports the day every night into an old radio with no insides, under the blanket, the way the patrols "
     "report in. It came out of the supply room after the burial, and {B} has used it every night since, listing "
     "what {B} ate, who was kind and which dog had puppies. Last night the sentry on the other side of the wall "
     "heard it and, when the report was finished, said \"Copy that\" into the dark. {B} slept through the night for "
     "the first time. I've asked the sentry to keep that post all week."),
    ("S", "Bkid par", "THE SHELL",
     "{B} sat on the shingle all afternoon with a big shell held to one ear, listening for {A}'s voice in the sound "
     "of the sea. The older children told {B} it was only the water. {B} said that {A} was in the water now too, a "
     "little, so that was all right, because we gave {A} to the sea at the turn of the tide. The Elder who minds the "
     "little ones came and sat down on the shingle, and after a while held out a hand for a second shell. They "
     "listened together until the evening bell. I did not ask what they heard, and I will not."),
    ("S", "Bkid sib", "WHISTLING FOR TWO",
     "{B} whistled both halves of the call on the shingle today, the half that asks and the half that answers. {A} "
     "and {B} had a call of their own, a rising one that waits for a reply, and {A} always whistled the answer gruff "
     "and a little flat. Today {B} whistled the question and then {A}'s answer too, in a lower voice, over and over. "
     "The other children did not tease. After a while one of them whistled the answer instead, flat in just the same "
     "way, and then they took turns until supper. I would not have known how to join in, and I am grateful to that "
     "child."),
]
