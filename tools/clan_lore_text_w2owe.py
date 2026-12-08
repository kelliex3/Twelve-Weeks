"""Wave-2 clan lore text: owe (B saved A's life) and raid.first (first raid on a map)."""
POOLS = {}

POOLS["owe"] = [
    # ------------------------------------------------------------ "*" with a relation
    ("*", "sib", "{B} CAUGHT {A} ON THE LADDER",
     "{B} broke {A}'s fall at {site} today and paid for it with a knee. {A} was halfway down a rusted ladder with a "
     "full pack when the top bolts tore out of the wall, and {B}, who was standing underneath, didn't step back. {A} "
     "landed across {B_his} shoulders and they went down together, and {B_his} right knee bent sideways under all "
     "that weight. Tonight the knee is swollen tight and purple, and {medic} thinks something inside it is torn. On "
     "the walk to the trucks {B} said {B_his} {A_rel} had never been that heavy when they were kids. {A} carried "
     "both packs all the way home and wouldn't give either one back, and tonight {A} did {B}'s washing as well. That "
     "knee keeps {B} off the next two raids at least, and we were already short of people."),
    ("*", "sib", "WHO TOOK THE WINDOW BUNK",
     "{B} took a blade through the palm at {site} today stopping it from reaching {A}'s throat, and tonight {A} gave "
     "up the window bunk. {A} has always slept by the window and always said it was for the air, and nobody has ever "
     "been allowed to so much as sit on it. After supper {B} found it made up with a clean blanket and {A} very busy "
     "with a boot across the room. By lights out {A} was snoring on the bunk by the wall, and the window was {B}'s. "
     "I've wanted that window bunk for a year, and I didn't complain once."),
    ("*", "sib", "THE TEMPER",
     "{B} saved {A} at {site} today with a length of pipe and a temper none of us knew {B} had. One of the {enemy} "
     "had {A} down on the ground with a knife at {A_his} throat, and {B} didn't stop to call for help. {B} swung the "
     "pipe two-handed and kept swinging, and on the first swing the knife went through {B_his} own palm without {B} "
     "even noticing. {Medic} spent an hour tonight stitching that hand front and back, and says two of the fingers "
     "may never close properly again. {A} sat on the other side of the table holding {B}'s good hand the whole time, "
     "and told {B} that {B_he} had their mother's temper. They had been fighting for a week over who gets the top "
     "bunk, and tonight {A} moved {A_his} things to the bottom one without being asked. I could hear them laughing "
     "from the kitchen, and I haven't heard that from either of them since the fight started."),
    ("*", "sib", "THE SYRUP IN THE SPOON",
     "{B} ran into the open at {site} today to drag {A} behind a wall, and a bullet broke {B}'s shin on the way "
     "back. {A} had been knocked out by a blast and was lying face down where everyone could see, and {B} is {A}'s "
     "{B_rel}, so nobody could have stopped {B} anyway. {B} dragged {A} the last ten yards on one good leg. {Medic} "
     "set the shin tonight and says six weeks in a splint. At supper {A} spooned {A_his} half tin of pears across "
     "onto {B}'s plate, slow and careful, which is how {A} has paid {B} back for things since they were small. {B} "
     "ate the pears, drank the syrup off the spoon and called them a disappointment, and {A} laughed for the first "
     "time today. I'm going to find them another tin tomorrow, because one half tin is not enough for this."),
    ("*", "par", "WHAT A CHILD MAY DO",
     "{B} saved {A}'s life at {site} today, after a lifetime of {A} doing the saving. One of the {enemy} had {A} "
     "pinned on the ground with both hands trapped, and {B} got there first and dragged the attacker off, and took a "
     "knife into the meat of the shoulder before it was over. {A} has been the one who carried {B}, fed {B} and "
     "pulled {B} out of trouble since {B} could walk, and today {A} sat in the dust watching {B} bleed for {A_him} "
     "and couldn't decide whether to be proud or sick. In the end {A} was both, behind the water tank where {A_he} "
     "thought nobody could see. I saw, and I walked away to give {A} the time. Tonight {A} has insisted on changing "
     "{B}'s dressing {A_himself} every two hours, and {medic} let {A}, because {A_his} hands are steadier at it than "
     "{medic}'s."),
    ("*", "par", "THE KNIFE WITH THE BONE HANDLE",
     "Tonight {A} gave {B} the knife with the bone handle, because {B} saved {A}'s life at {site} today, and it is "
     "the one {A} has refused to lend anyone for ten years. {A} had gone down with a bullet through {A_his} shoulder "
     "and was trying to crawl to cover, and {B} ran out and dragged {A} the last stretch by the collar, and a second "
     "bullet went through the meat of {B_his} upper arm. {Medic} says neither wound touched bone, and both will be "
     "stiff for weeks. At supper {A} put the knife in {B}'s good hand and said it was going to be {B_hers} one day "
     "anyway, which is the closest {A} has ever come to saying thank you. {B} slept with it under the pillow like a "
     "small child, and nobody in the bunkroom is going to tease {B} about it while I'm there."),
    ("*", "chi", "{B} GOT {A} BACK FROM THEM",
     "{B} fought two of the {enemy} at {site} today to get {A} back from them. {A} is {B}'s {A_rel}, and {A} had "
     "been knocked out cold, and the two of them were dragging {A} away by the ankles when {B} saw them. {B} went at "
     "them with a length of pipe and no plan at all. One of them smashed {B}'s cheekbone with the butt of a weapon, "
     "but {B} kept swinging until they let go of {A}, and then carried {A} down three flights of stairs, half blind "
     "with blood. {Medic} says the cheekbone is broken in two places and the eye may sit lower for good. {A} woke up "
     "in the infirmary with only a headache, and when {A_he} saw {B}'s face {A_he} cried like a small child and "
     "couldn't stop. Later {A} washed {B}'s boots by the stove and set them under the bed very carefully, so as not "
     "to wake {B}. I don't know what they would have done with {A}, and I don't want to find out."),
    ("*", "chi", "{A} WOULDN'T SIT DOWN",
     "{B} took a blade across the forearm at {site} today to keep it off {A}, and only tonight did we learn that {A} "
     "had been cut too. {A} wouldn't sit down to be looked at and kept saying {A_he} {A_was} fine, until the lamp "
     "showed the back of {A_his} coat sliced open and the shirt under it black with blood. {B}, with eleven fresh "
     "stitches in {B_his} own arm, sat {A} down and stitched {A_his} back until the thread ran out. I should have "
     "checked them both at the trucks, and I didn't."),
    ("*", "love", "{A} WON'T LET GO OF {B}",
     "{B} grabbed a knife by the blade at {site} today to keep it out of {A}'s chest. {A} was on {A_his} back with "
     "one of the {enemy} kneeling on {A_him}, and {B} had already lost {B_his} own weapon, so {B} took hold of the "
     "blade with a bare hand and pulled. It cut {B}'s palm open across all four fingers, right down to the bone. "
     "That gave {A} a hand free, and between them they got the fighter off. {Medic} stitched the hand tonight and "
     "says two of the fingers may never straighten again. {A} and {B} have been together a long time, but I have "
     "never seen {A} like this: {A_he} {A_has}n't let go of {B}'s sleeve since we got back, not to eat and not to "
     "wash, and {A_he} fell asleep sitting up beside the cot with the cloth still in {A_his} fist. I'm putting them "
     "both on rest for two days, because neither of them would go out without the other anyway."),
    ("*", "love", "THE LAST SWEET",
     "{B} took a knife across the ribs at {site} today when {B} pulled {A} away from it. {A} had one boiled sweet "
     "left and had been saving it for months, and tonight it went into {B}'s good hand. \"For the stitches,\" {A} "
     "said. {B} ate it slowly, sitting very close to {A}, and I made sure nobody went into that room for an hour."),
    ("*", "love", "NAILS IN {B}'S BACK",
     "{B} threw {B_himself} on top of {A} at {site} today when a nail bomb went off, and took the nails in {B_his} "
     "own back. {A} had been hit already and was down, and there was no time to drag {A_him} anywhere, so {B} lay "
     "across {A} and covered {A}'s head with both arms. Tonight {Medic} took out the deep ones, fourteen nails from "
     "{B}'s back and shoulders, one of them an inch from the spine. {A} asked to do the small ones, and spent two "
     "hours bent over {B} with tweezers and a lamp, and kissed the skin beside every hole once the nail was out. {A} "
     "has never done anything like that in front of the camp before. We all found something else to look at, and I'm "
     "writing it down because I want to remember that it happened."),
    ("*", "love", "A COLD FOOT",
     "{B} took a knife in the shoulder at {site} today to keep it out of {A}'s back, and tonight both of them were "
     "awake at three. \"I keep seeing the knife,\" {A} said. {B} put a cold foot against {A}'s calf, their old signal "
     "for \"it's all right\", and {A} slept. I heard it all through the wall, and I'm glad that wall is thin."),
    ("*", "fri", "{A} OWES {B} AGAIN",
     "{B} came back for {A} at {site} today when {A} went down with a twisted knee in the open, and it cost {B} a "
     "broken arm. A bullet hit {B} above the elbow just as {B} was lifting {A}, and broke the bone, and {B} still "
     "got {A} to cover with the other arm. The two of them have owed each other small things for twenty years, a "
     "coat here, a lie there, a bed for a night. Tonight {A} took out {A_his} last twist of real tobacco, cut it in "
     "two by eye and pushed the bigger half across to {B}. \"That's a start,\" {A} said. {B} can't roll a cigarette "
     "with one arm, so {A} is rolling them for {B}, and I'm counting how many {A} smokes along the way."),
    ("*", "fri", "THE ONE WHO CAME BACK",
     "{B} turned back for {A} at {site} today, when the rest of us had already moved on to the next street and "
     "nobody would have blamed {B} for going on. {A} was lying in a doorway with a broken ankle, and {B} crossed "
     "thirty yards of open street to get {A} up. A bullet took off the last two fingers of {B}'s left hand while {B} "
     "was lifting {A}, and {Medic} had to trim the stumps and close them tonight. The two of them have been friends "
     "for twenty years. Over tea {A} said, \"I thought you'd run,\" and {B} said, \"So did I. Drink your tea.\" I left "
     "them alone after that, because I was the one who moved us on without counting heads, and I couldn't look at "
     "either of them."),
    ("*", "men", "{A} SAID \"GOOD\"",
     "{A} taught {B} to keep one eye on the ceiling, and at {site} today {B} saw a beam start to drop after a blast "
     "and shoved {A} out from under it. The beam caught {B} across the shoulder instead and broke {B_his} "
     "collarbone, and {Medic} has the arm strapped tight to {B_his} chest. \"Good,\" {A} said, and then sat with {B} "
     "until {B_he} fell asleep. I've never heard {A} say anything warmer to anyone."),
    ("*", "men", "THE STUDENT TAKES THE PACK",
     "{B} saved {A}'s life at {site} today and lost the top of {B_his} ear doing it, and on the walk back across "
     "{map} {B} carried {A}'s pack, then {A_his} water, then took {A_his} place at the front. The teacher always "
     "walks in front, and {A} has never let anyone change that. Today {A} walked behind {B} the whole way and didn't "
     "say one word against it, so I knew how close it had been."),
    # ------------------------------------------------------------ "*" no relation
    ("*", "", "{B} WAS SHOT IN THE BACKSIDE",
     "{B} pulled {A} out of a window frame at {site} today and took a bullet in the backside for it. {A} had tried "
     "to climb through a window with {A_his} pack still on and got stuck halfway, both legs kicking outside, unable "
     "to go forward or back while the shooting got closer. {B} came up behind, grabbed {A}'s belt and heaved, and as "
     "{A} came loose a bullet went through the meat of {B}'s left buttock. {Medic} cleaned it out tonight with {B} "
     "lying face down on the table, cursing the whole time. {A} brought a cushion over from the common room and has "
     "spent the evening trying to get {B} to sit on it, and {B} keeps saying that sitting is over for good. I told "
     "everyone not to laugh about it until {B} can walk properly, and then I was the first one who laughed."),
    ("*", "", "{B} CUT {A}'S SLEEVE OFF",
     "{B} cut {A}'s sleeve off at {site} today to get to a knife wound that was pumping blood, and tied it off "
     "before {A} could bleed out. One of the {enemy} had caught {A} on the inside of the elbow with a long blade, "
     "and {B} slashed the cloth away from the shoulder in one pull, tied a strap above the cut and held it there "
     "while dragging {A} out with the other hand. In the struggle the same blade caught {B} along the jaw, and that "
     "cut needed ten stitches. When we stopped at the edge of {map}, {B} turned {A}'s hand to the light and made {A} "
     "move each finger, one at a time, checking that the cut hadn't taken the nerves. All five moved, and {A} cried "
     "a little, and so did {B}, and both of them said it was the dust. I was ready to tell {A} that arm was lost, "
     "and I'm ashamed of how quickly I believed it."),
    ("*", "", "{A} WALKED THE WRONG WAY",
     "{B} ran after {A} at {site} today when a blow to the head left {A} dazed and walking straight toward the "
     "{enemy} with empty hands. {B} tackled {A} into a ditch from behind, and as they went down a bullet took the "
     "little toe off {B}'s right foot, boot and all. {A} doesn't remember any of it. Tonight {Medic} told {A} the "
     "whole story while stitching the cut on {A_his} scalp, and {A} went straight to {B}'s cot and stood there not "
     "knowing what to say, so {A_he} unwrapped the bandage on {B}'s foot and wrapped it again, tighter and neater "
     "than before. {Medic} won't let {A} go out for a week because of the head. I didn't see {A} walk off, and I was "
     "twenty yards away."),
    ("*", "", "{B} WENT INTO THE SMOKE",
     "{B} went into a burning room at {site} today and came out carrying {A}, and {B} has been coughing up black "
     "spit ever since. A firebomb set the place alight while {A} was inside, and the smoke dropped {A} to the floor "
     "before {A_he} could find the door. {B} tied a wet rag over {B_his} face, crawled in low where the air was "
     "clearer and dragged {A} out by the straps of {A_his} pack. {A} was blue around the mouth when they reached us, "
     "and {Medic} pushed on {A_his} chest until {A_he} started coughing. Tonight they are lying in the infirmary "
     "side by side, both of them wheezing. {A} keeps waking up to check on {B}, and twice I watched {A_him} lay a "
     "hand flat on {B}'s chest and leave it there until {A_he} felt it rise. {Medic} says {B}'s lungs took the worst "
     "of it, and nobody knows yet whether {B} will be able to run again."),
    ("*", "", "THE WIRE ON THE THIRD STEP",
     "{B} saw the wire across the third step at {site} today and yanked {A} back by the collar, but {B}'s own boot "
     "caught the end of it as they fell. The bomb under the stairs went off behind them and drove pieces of metal "
     "into the backs of {B}'s legs. {Medic} took out seven pieces tonight, the biggest the size of a thumbnail. {A} "
     "left a tin of peaches on {B}'s bunk, the last one {A} had been saving, and went to bed early so nobody could "
     "thank {A} for it. I'm checking every step myself on the next raid."),
    ("*", "", "THE SHELF ON {A}'S BACK",
     "{B} lifted a fallen steel shelf off {A} at {site} today, and {A} was turning grey underneath it by the time "
     "{B} got there. A blast in the fighting knocked a whole rack over, and {A} ended up face down under it with the "
     "edge across {A_his} back, unable to breathe in. {B} got both hands under the rail and lifted it alone, high "
     "enough for {A} to wriggle out, and when {B} let go the rail came down on {B}'s left hand and broke three "
     "fingers. {A} has a long purple bruise across the back and coughs every time {A_he} laugh{A_s}. {B}'s fingers "
     "are splinted together tonight, and {Medic} says one of them may stay crooked. At supper {A} cut {B}'s meat "
     "into small pieces, and then cut up half the table's meat too, because it was easier than saying thank you. I "
     "need both of them back within a week, and right now neither of them can hold a knife."),
    ("*", "", "THE FIRE ON {A}'S BACK",
     "{B} put out the fire on {A} at {site} today, and {B} paid for it with the skin of both hands. One of the "
     "{enemy} threw a firebomb that broke on the wall beside {A}, and the burning fuel ran down {A_his} back and "
     "into {A_his} hair. {A} ran, which is the worst thing to do, because the moving air only made it burn higher. "
     "{B} caught {A} by the collar, threw {A_him} down in the dirt and beat out the flames with bare hands until {A} "
     "stopped screaming. Tonight {Medic} cut {A}'s coat off in strips; the burns on {A_his} back are red and "
     "blistered but not deep. {B} is the bad one: the skin on both palms came away like wet paper, and {Medic} has "
     "them wrapped in boiled cloth and says nothing can touch them until new skin grows. {A} has fed {B} every "
     "spoonful of supper and held the cup to {B_his} mouth for every sip. I've taken {B} off every duty until those "
     "hands close up, and {B} has already argued with me about it twice."),
    ("*", "", "THE SHELF AND THE JACK",
     "A steel shelf came down on {A}'s legs at {site} today, and {B} jacked it off one inch at a time, while {A} "
     "talked and talked to stay awake. {B} had gone through three rooms to find the jack, and halfway through the "
     "job it slipped and came down on {B}'s fingers, breaking two of them. {B} straightened the jack with the other "
     "hand and kept going until {A} could slide out. The jack came home on {B}'s belt, and tonight {A} has been "
     "cleaning and oiling it on the bunk next to {B}, because {B} can't do it with that hand. We'll take that jack "
     "on every raid this week."),
    ("*", "", "FIRE IN THE STOREROOM",
     "{A} would have burned to death near {site} today if {B} hadn't gone into the smoke and hauled {A} out by the "
     "ankles, and tonight {B} is coughing up black spit and can barely talk. {A} had gone in after a crate while the "
     "fire was spreading, the door swung shut behind {A_him}, and by the time we forced it open the smoke was down "
     "to the floor. {B} wrapped a wet blanket round {B_his} head, crawled in on hands and knees and found {A} by "
     "touch. The crate burned with everything in it. {B}'s palms are blistered from the door handle, and {B_his} "
     "eyes are so red and swollen that {medic} has bandaged them shut for the night. {A} keeps saying it was worth "
     "it, which is a lie, and {B} laughed at that and then coughed for five minutes. I want a list of what was in "
     "that crate before I decide how angry to be with {A}."),
    ("*", "", "LEFT, STEP DOWN, STOP",
     "{A} came out of {site} today holding {B}'s hand, because a blast had thrown dust and grit into {A}'s eyes and "
     "{A} couldn't see anything at all. {B} walked {A} through the whole way out, whispering every turn, \"left\", "
     "\"step down\", \"stop\", while the {enemy} were still close enough to hear. On the way a second blast threw a "
     "piece of metal into the back of {B}'s leg, and {B} kept walking and kept whispering. {Medic} washed {A}'s eyes "
     "out for an hour tonight, and {A} can see again, though everything is still blurred and red. The metal in {B}'s "
     "leg was as long as a thumb, and it came out with a sound I don't want to hear again. When we reached the "
     "trucks, {A} didn't let go of {B}'s hand, and {B} didn't ask {A} to. I was the one who said we'd leave by that "
     "way, and tomorrow I'll pick the way out myself and walk it first."),
    ("*", "", "THE BEAM AND THE DUST",
     "{B} shoved {A} out from under a falling beam at {site} today, and the beam caught {B}'s forearm on the way "
     "down and broke it. When the dust settled, {B}'s hair was white with plaster, and {A} started laughing and "
     "couldn't stop and had to sit down on the ground. {Medic} set the arm tonight, and {B} says it wasn't funny. It "
     "was a little funny, and I'm glad {A} was alive to laugh."),
    ("*", "", "ROPE AND GLOVES",
     "{A}'s harness failed forty feet up at {site} today, and {B} caught the fall by grabbing the rope with both "
     "hands. The rope ran through {B}'s gloves so fast that the leather smoked and wore through, and then it ran "
     "through the skin of both palms, until {B} got a turn round a post and lowered {A} down like a bucket. Tonight "
     "{B}'s palms are open wounds, and {medic} has them wrapped in clean rags and soaked in salt water every hour. "
     "{A} came back from the stores this evening with a new pair of gloves and said {A_he} found them lying around. "
     "They were mine, and I let {A} have them."),
    ("*", "", "{A} WALKED INTO BAD AIR",
     "{A} passed out in a cellar full of bad air near {site} today, and {B} dragged {A} out and split {B_his} own "
     "head open doing it. The air down there was thick with gas from something rotting, and {A} went down the steps "
     "after a crate, sat down at the bottom and smiled up at us like a drunk. {B} knew what that meant, took one "
     "deep breath at the top, went down without stopping and hauled {A} up the steps by the pack straps. At the top "
     "{B} fainted too and hit {B_his} head on the door frame, and the cut along {B_his} hairline needed nine "
     "stitches and bled all over the truck. {A} woke up with a headache and threw up twice, and tonight {A} has been "
     "sniffing every doorway in camp out loud before going through it. I'm the one who sent {A} after that crate, "
     "and I didn't check the cellar first."),
    ("*", "", "A HATCHET IN THE BACK",
     "A thrown hatchet meant for {A} went into {B}'s back below the shoulder at {site} today, because {B} stepped "
     "into its path. {A} had turned to look for the rest of us and never saw it coming, and {B} saw it leave the "
     "thrower's hand and threw {B_himself} across the gap. The blade went in two fingers deep and stuck there, and "
     "{B} told us not to pull it out, so we carried {B} back to the trucks face down with the hatchet still in. "
     "{Medic} took it out tonight, sewed the muscle and the skin in two layers, and says if {B} had been an inch to "
     "the left the blade would have gone into the lung. {A} hasn't been out of the infirmary all evening. {A_He} sat "
     "on the floor with {A_his} back against the wall and kept refilling {B}'s water cup before it was empty, and "
     "when {B} fell asleep, {A} fell asleep sitting up. I sent the two of them to that corner together, and I'll put "
     "them together again tomorrow, because I've seen what they do for each other."),
    ("*", "", "{A} LOST A BOOT",
     "{B} cut {A} out of {A_his} own boot near {site} today, because {A_his} foot was wedged in a crack in some "
     "broken concrete and the {enemy} were close enough to hear. {B} sawed through the laces so fast that the knife "
     "slipped and opened {B_his} palm, and then dragged {A} to cover in one sock. The boot is still in that crack, "
     "and we have no spare boots in the stores, so tomorrow {A} goes out in my old pair."),
    ("*", "", "{A} WENT INTO THE WIRE",
     "{B} cut {A} out of a tangle of old barbed wire near {site} today with {B_his} bare hands, because {A} had run "
     "straight into it in the open and every move was dragging {A} deeper. {B} had no cutters, so {B} pulled the "
     "strands apart one at a time, and by the time {A} was free {B_his} palms and forearms were torn in more than "
     "thirty places and {B_his} coat was hanging off {B_him} in strips. {Medic} spent the evening picking rust out "
     "of the cuts with tweezers, and {B} has a fever starting already. {A} gave {B} {A_his} own coat on the truck "
     "and hasn't asked for it back, even though {A} is the one shivering tonight. If that fever climbs, we have "
     "nothing to give {B} for it, and I'm the one who sent the two of them across that ground."),
    ("*", "", "TWENTY-THREE PIECES IN A TIN",
     "When a bomb landed beside {A} at {site} today, {B} threw {B_himself} on top of {A} and took the whole blast in "
     "the back. {Medic} spent three hours tonight picking metal out of {B} with tweezers, from the back of {B_his} "
     "neck down to {B_his} thighs, and dropping every piece in a tin. There were twenty-three pieces, and one of "
     "them was so close to the spine that {medic} stopped and washed {B_his} hands twice before going after it. {A} "
     "came out of it with a cut chin and nothing else. {A} sat on a stool by the table and counted every piece out "
     "loud as it hit the tin, and when {medic} said that was the last one, {A} asked to keep the tin. I would have "
     "been the one standing next to {A} if I hadn't stopped to tie my boot, and I can't decide what to do with that."),
    ("*", "", "{B} USED A ROCK",
     "{B} hit one of the {enemy} with a rock at {site} today to get the fighter off {A}, who was pinned in a ditch "
     "with a jammed weapon. The fighter kicked out as {B} came in and caught {B} full on the knee, and the kneecap "
     "slid out to the side. {B} swung the rock anyway, three times, until {A} could crawl clear. {Medic} pushed the "
     "kneecap back into place tonight. {A} sat beside {B} for an hour trying to find words and finally said, \"I "
     "wanted to say something good, and I can't think what.\" I told {A} that sitting there was enough, and I meant "
     "it."),
    ("*", "", "{B} COUNTED THE STEPS",
     "{B} talked {A} across a broken ledge near {site} today, counting every step out loud, because {A} freezes at "
     "heights and the ledge was the only way out. Halfway across, the edge crumbled under {A}'s boot, and {B} "
     "grabbed {A}'s belt and held on while {B_his} own shoulder came out of its socket. {Medic} put it back on the "
     "mess table tonight with two of us holding {B} down. {A} keeps telling everyone that {B}'s voice is worth more "
     "than any weapon we own, and I think {A} means it."),
    ("*", "", "A CUP BY THE BEDROLL",
     "{B} pulled one of our new recruits out of the open at {site} today and took a bullet through the hand doing "
     "it. Tonight a cup of hot water with a pinch of the good tea in it appeared beside {B}'s bedroll, and {B} asked "
     "{cook} who had left it, and {cook} only shrugged. I know whose tea it is, because I saw the recruit's tin "
     "going down, and I'm not telling."),
    # ------------------------------------------------------------ W with a relation
    ("W", "sib", "THE SERGEANT'S STRIPE",
     "{B} lost a stripe tonight for breaking the line at {site} today against the sergeant's orders. {B_He} ran into "
     "the open to haul {A} out of the crossfire, and a bullet tore through {B_his} side, below the ribs and out the "
     "back. {A} had gone down with a shattered knee and would not have lasted another minute where {A_he} lay. "
     "Tonight {medic} stitched both holes and says it missed the gut by the width of a thumb. The sergeant took "
     "{B}'s stripe off {B_his} sleeve at the evening muster, while {B} stood in the rank grey-faced and leaning on a "
     "rifle. An hour later {A} hopped up to the sergeant's tent on one leg and a crutch and offered {A_his} own "
     "stripe in place of {B}'s, which is not allowed. The sergeant put them both on latrine duty for when they can "
     "walk, and neither of them would swap. I'd have broken the same line for either of them, and tomorrow I'm going "
     "to tell the sergeant so."),
    ("W", "par", "{A} GAVE {B} THE RIFLE",
     "{B} pulled a Scar off {A} at {site} today and took the Scar's knife in the upper arm doing it. {A} is {B}'s "
     "{A_rel}, and the Scar had {A} pinned on the ground with a blade at {A_his} neck when {B} reached them. {B} "
     "wrenched the Scar's arm back, and the knife came round and went into {B}'s arm instead, deep enough to scrape "
     "the bone. {Medic} stitched it tonight and says {B} will be weak on that side until the muscle heals. "
     "Afterwards {A} took down the rifle {A_he} {A_has} cleaned every Sunday for fifteen years and never let anyone "
     "touch, oiled the sling and laid it across {B}'s bunk with the bolt wrapped in a clean rag. \"You've earned it,\" "
     "{A} said, and went out to the yard before {B} could answer. The quartermaster wants the rack tag changed, and "
     "I told the quartermaster to do it tomorrow, before {A} has time to think better of it."),
    ("W", "love", "A MATTER OF RANK",
     "{B} took a Scar arrow through the thigh at {site} today while covering {A}, so tonight {A} took {B}'s watch at "
     "the gate. When the sergeant asked why, {A} said, \"A matter of rank,\" and the sergeant wrote it in the log as a "
     "swap and asked nothing more. I'll cover {A}'s own watch tomorrow so {A} can sleep too."),
    # ------------------------------------------------------------ W no relation
    ("W", "", "THE WOUND NOBODY MAY JOKE ABOUT",
     "{B} dragged {A} out of the open at {site} today and took a bullet in the backside on the way, a clean hole "
     "through the fat of the left cheek. {A} had gone down with a gash across {A_his} scalp and was too dazed to "
     "crawl, and {B} pulled {A} the last ten yards by the collar, bent double, which is why the bullet found what it "
     "found. {Medic} dug it out tonight with {B} lying face down on the infirmary table and swearing at the ceiling. "
     "Half the barracks has been trying not to laugh all evening, and {A} has threatened every one of them, loudly, "
     "with a knife in {A_his} hand. {B} can't sit for two weeks, and I'm going to make damn sure nobody says a word "
     "about it while {A} is in the room."),
    ("W", "", "THE DOG THAT SAT DOWN",
     "The patrol dog and {B} kept {A} from walking into a Scar tripwire at {site} today, because the dog sat down in "
     "front of the door and refused to go through. {A} swore at the dog for being slow and reached for the door, and "
     "{B} saw the wire across the bottom of the frame and grabbed {A} by the belt a moment before {A}'s boot touched "
     "it. They went over backwards onto a pile of broken glass, and {B} got the worst of it, a long shard in the "
     "back of {B_his} arm that {medic} dug out tonight and closed with fourteen stitches. After supper {A} took "
     "{A_his} whole meat ration down to the kennels and gave it to the dog, and the handler let {A} sit in the pen "
     "with it until lights out. If {A} had gone through that door, we'd have lost the two of them and the dog as "
     "well."),
    ("W", "", "READ OUT TWICE AT MUSTER",
     "{B} dragged {A} back to the trucks from {site} today with a Scar machete cut across {A_his} back, and that is "
     "the only reason {A} was standing at evening muster. {A} had gone down in the open and was bleeding hard, and "
     "when {B} ran out to pull {A} behind cover, the same Scar caught {B} in the face on the back swing and broke "
     "{B_his} nose and two front teeth. The clerk at the trucks had already written {A} down as lost, so at muster "
     "the name was read out twice, once crossed out and once again, and {A} stood in the rank with a red face and "
     "{B}'s blood still on {A_his} collar. Tonight {A} sat beside {B} in the infirmary cutting {B_his} bread into "
     "small pieces, because {B} can't bite with those teeth. I'm keeping {B} off tomorrow's crew, whatever {B} says "
     "about it."),
    ("W", "", "{A} GAVE UP THE BEST SCOPE",
     "{B} dragged {A} out of a ditch at {site} today with a Scar arrow in {B_his} own calf, and tonight {A} gave {B} "
     "the best scope in the FOB. {A} had gone down in the open with a broken ankle, and {B} ran to {A} through the "
     "arrows, took one through the calf on the way and still carried {A} out of there on {B_his} back. {Medic} cut "
     "the arrow out tonight and says {B} will be limping until the wound closes. That scope came off a dead FEDRA "
     "marksman and {A} won it at dice three years ago, and {A} has never let anyone else look through it. After "
     "supper {A} unscrewed it, wrapped it in an oily rag and left it on {B}'s rifle rack with a note that said, \"It "
     "sees better than I do.\" The quartermaster has the serial number logged and will want to know why it moved, and "
     "I'll be the one who explains it."),
    ("W", "", "OVER THE WALL",
     "{B} threw {A} over a wall at {site} today when {A} froze halfway up with Scar arrows hitting the stone around "
     "{A_his} hands. {B} took the back of {A}'s belt and heaved {A} over, then took an arrow in the lower back "
     "climbing after. {Medic} cut it out tonight and says it stopped a finger short of the kidney. {A} has spent the "
     "evening telling everyone at the post that {B} threw {A_him} like a sack of potatoes. I'm glad one of them can "
     "still laugh about it."),
    ("W", "", "A CHAIR AT THE TOP OF THE STAIRS",
     "{B} took a bullet in the thigh at {site} today while dragging {A} out of the open, and that is why there is a "
     "chair at the top of the east stand stairs tonight. {A} had gone down with a hole in {A_his} arm, and {B} ran "
     "out, grabbed {A_his} collar and pulled {A} behind a wall, and the bullet went through the outside of {B_his} "
     "thigh, in one side and out the other. {Medic} says it missed the bone and the big vessel by about a finger's "
     "width. Our bunks are four flights up and {B} has to climb them on one leg, so {A} carried a chair from the "
     "mess and set it on the top landing with a mug of hot water on the seat. Then {A} stood nearby polishing a lamp "
     "that didn't need it until {B} came up and sat down. I watched {A} polish that lamp three times tonight, and I "
     "didn't tease {A} about it once."),
    ("W", "", "WHO DID THE DRESSING",
     "{B} came home from {site} today with a splinter of brick the size of a thumb in {B_his} shoulder, from a shot "
     "that hit the wall beside {A}'s head while {B} was pulling {A} down behind it. Tonight {medic} dug the splinter "
     "out and then asked who had done the field dressing. {A} looked at the floor. It had been quick work in a "
     "doorway with shaking hands, and it held all the way home and kept {B} from losing more blood than {B} could "
     "spare. {Medic} gave {A} a tin of bandages to carry on the next raid. I've seen worse dressings from people "
     "who've done it for years, and tomorrow I'm asking {A} to teach two of the recruits."),
    ("W", "", "{B} USED THE BAYONET",
     "{B} saved {A} with a bayonet at {site} today, and the Scar's hammer came down on {B}'s left hand instead of on "
     "{A}'s head. {A} was flat on {A_his} back, and the Scar already had the hammer raised. {B} came in from the "
     "side with the bayonet fixed, and it was ugly and quick, but the hammer still fell and crushed three of {B}'s "
     "knuckles. {Medic} says the hand will heal crooked, and {B} won't hold a rifle with it the old way. At supper "
     "{A} tore {A_his} bread in half and put the bigger half in front of {B}, then did the same with {A_his} meat. "
     "Isaac came down to look at the hand and said the Scars would be telling that story for a while. I'd rather "
     "they were telling it about somebody whose hand still worked."),
    ("W", "", "A STRIPE NOBODY ASKED FOR",
     "{B} ran out under fire at {site} today to drag {A} back behind the trucks, and took a bullet through the top "
     "of the shoulder that chipped the bone on the way out. Tonight {A} went to the sergeant's tent with {A_his} arm "
     "in a sling and asked for {B} to be put up for a stripe, and when the sergeant said those come from Isaac, {A} "
     "asked for a pen and paper and wrote to Isaac then and there. {B} doesn't know yet. {A} made me promise not to "
     "tell {B}, and I'll keep the promise, but I put my own name under {A}'s at the bottom of that letter."),
    ("W", "", "SHOULDER TO SHOULDER",
     "{B} took a Scar arrow in the hip at {site} today, because {B} pushed {A} out of its way at the last moment, "
     "and on the walk home across {map} the two of them did not leave each other's side once. {Medic} had the "
     "arrowhead out before we reached the trucks, and {B} limped the rest of the way with a bandage soaked through "
     "and {A} under {B_his} arm like a crutch. {A} said thank you so many times that {B} finally told {A} to say it "
     "once more and then stop for the night. {A} said it once more. I sent {A} to that corner of {site}, so I'm the "
     "one who owes {B} the most tonight."),
    ("W", "", "THE LEAD WOLF",
     "{B} took a bullet in the shoulder at {site} today while pulling {A} into cover, and tonight {A} turned that "
     "bullet into a wolf. {Medic} dug the bullet out of {B} in the infirmary with {A} holding the lamp, and {A} "
     "asked to keep it. {A} spent the evening in the armoury filing the soft lead into a small wolf's head, and then "
     "bored a hole through it and hung it on a bootlace. When {A} gave it to {B}, {B} put it round {B_his} neck "
     "straight away, even though the shoulder is so stiff that {B} had to ask {A} to tie the knot. The quartermaster "
     "saw it and pretended to check the rule book, and then said it was regulation. I'll make sure the quartermaster "
     "keeps saying that."),
    ("W", "", "THE FLASK WAS STILL FULL",
     "{A} would be dead tonight if {B} hadn't dragged {A_him} behind cover on today's raid to {map}, and {B} got a "
     "bullet across the ribs for it. On the truck home {A} held out the flask {A_he} had been saving for one bad "
     "hour, and when {B} tried to hand it back after one swallow, {A} pushed it into {B}'s coat and told {B} to keep "
     "it. I could have used a drink myself, and nobody offered me one."),
    ("W", "", "ABSOLUTELY NOT",
     "{B} is missing the top of a finger tonight, because {B} yanked {A} back by the collar at {site} today a moment "
     "before a Scar machete came down, and the blade took the tip of {B_his} little finger instead of {A}'s head. "
     "{Medic} trimmed the bone and sewed the skin over the stump tonight, and {B} joked the whole time that {B_he} "
     "never used that finger anyway. Afterwards {A} asked what {A_he} owed, and {B} said it was free. \"Absolutely "
     "not,\" {A} said. \"You don't get to leave me owing.\" {A} spent the evening walking up and down past the kennels "
     "trying to think of a price, while the dogs watched. I offered to help think of one, and {A} told me to go and "
     "do my own work."),
    ("W", "", "{B} PUT AN ARM IN THE WAY",
     "{B} blocked a Scar machete with {B_his} own forearm at {site} today, because the blade was coming down on "
     "{A}'s neck and there was no time to do anything else. The edge bit through the muscle and stopped against the "
     "bone, and {B} still knocked the Scar down with the other fist. {Medic} spent two hours on that arm tonight, "
     "tied off the bleeding inside it with thread and closed it with twenty-eight stitches, and says that if it "
     "swells and turns hot in the next three days it will have to come off. {A} hasn't left the infirmary. {A_He} "
     "fetched boiled water, held the lamp and wiped the sweat off {B}'s face, and when {medic} told {A} to go and "
     "sleep, {A} lay down on the floor beside the cot. If that arm goes bad, it's because we came home from the last "
     "raids without antibiotics, and I led them."),
    # ------------------------------------------------------------ S with a relation
    ("S", "love", "THANKS BEFORE THE WHOLE VILLAGE",
     "{B} threw {A} clear of a falling wall near {site} today, and tonight {A} asked the Elders for leave to give "
     "thanks before the whole village. The wall was already cracked, and when it started to lean {B} pushed {A} out "
     "of the way, and a block caught {B} across the lower back as it came down. {B} cannot bend or sit up straight, "
     "and {medic} says a bone in {B_his} spine may be chipped and only rest will tell. The Elders gave {A} leave to "
     "speak at the evening meal. {A} stood up shaking and thanked Her Light and {B} in the same breath, while {B} "
     "lay on a mat at the side of the hall with both hands over {B_his} face. It was the shortest prayer anyone has "
     "said in that hall, and I am glad {A} said it."),
    ("S", "fri", "THE CARVED BIRD",
     "{B} got {A} away from two Wolves at {site} today, and one of them cut the cord at the back of {B}'s heel as "
     "they ran. {A} had been shot in the shoulder and could not climb, so {B} lifted {A} over a fence and then went "
     "over after, and the knife caught {B} on the way. {Medic} says the cord is cut through and had to be stitched "
     "back together, and {B} will not walk without a stick for months. Tonight {A} sat by {B}'s bed and carved a "
     "small bird from a splinter of the old boat, and set it on the sill where {B} could see it. \"The Prophet "
     "teaches that love is paid back in kind,\" {A} said, \"and I have not much else to give.\" I will ask the Elders "
     "for a good walking stick for {B} tomorrow."),
    ("S", "men", "THE HAMMER GRIP",
     "{B} saved {A}'s life at {site} today with the hammer grip {A} taught {B_him}. {A} spent months teaching {B} to "
     "hold the hammer low on the handle and swing from the hip, and {A} was never sure the lessons had taken. Today "
     "a Wolf had {A} on the ground with a knife at {A_his} throat, and {B} hit the Wolf twice, the way {A} taught "
     "it, and the Wolf rolled away. The knife caught {B} on the way past and cut {B_his} cheek open from the ear to "
     "the corner of the mouth. {Medic} closed it with nineteen stitches, and {B} will carry that line on {B_his} "
     "face for good. Tonight {A} gave {B} {A_item}, which {A} has carried for as long as I have known {A_him}, and "
     "walked out of the hall before {B} could answer. I have watched {A} be hard on {B} for a long time, and this is "
     "the first thing {A} has ever given away."),
    # ------------------------------------------------------------ S no relation
    ("S", "", "THE LAUGH BEFORE THE BULLET",
     "{B} knocked {A} flat behind a cart at {site} today a moment before a Wolf's bullet went through the place "
     "where {A} had been standing. {A} had stopped in the open to laugh at something {B} said, of all the moments to "
     "laugh. They landed in a heap of broken glass, and {B} took most of it: a long sliver went into {B_his} knee "
     "and snapped off under the skin. {A} lay in the mud underneath {B} and started thanking Her Light in a high "
     "cracked voice, and that set {B} laughing too, glass and all. {Medic} spent an hour tonight digging the sliver "
     "out with a needle and tweezers while {A} held the candle. {B} cannot kneel for a week, so {B} will not be at "
     "the nets, and I am going to take {B_his} place there myself."),
    ("S", "", "THE WHISTLE ANSWERED",
     "{A} gave the whistle for help at {site} today, two short notes, and {B} was the one who came. {A} was down "
     "behind a low wall with a bullet in the hip and could not crawl, and the street between them was open. {B} ran "
     "it bent double, took a bullet through the left hand on the way, and still got {A} up and back to the rest of "
     "us. {Medic} says {B} will lose some of the feeling in two fingers. Tonight {A} sat outside {B}'s window and "
     "whistled the answer, one long note, again and again, until {B} called out that it was enough and the rest of "
     "us could sleep. I'm glad it was {B} who heard, because I'm not sure I would have run across that street."),
    ("S", "", "THE NEW CUT ON THE CHEEK",
     "{B} took a Wolf's blade across the cheek near {site} today while pushing {A} out of its way. The cut runs from "
     "under the eye to the jaw, deep enough that {medic} could see {B_his} back teeth through it before stitching, "
     "and it will leave a scar. Tonight after evening prayer {A} touched the stitches with two fingers and said the "
     "faithful carry the Prophet's marks on their faces, and now {B} carries {A_hers} as well. {B} laughed and then "
     "winced. I thank Her Light that {A} is alive, and I am sorry that it was {B}'s face that paid for it."),
    ("S", "", "{B} HELD THE ROPE",
     "{B} held the rope at {site} today while {A} hung from it, shot through the leg, with nothing below but a long "
     "drop. {A} had been halfway up the broken wall when the bullet hit, and lost {A_his} grip, and the rope round "
     "{A_his} waist was the only thing that stopped the fall. {B} was at the top with the other end. {B} wrapped it "
     "once round {B_his} back and pulled {A} up hand over hand while the rope burned through both gloves and into "
     "the palms. When we got back to the landing, {A} knelt and kissed the stone, and then kissed {B}'s hands, raw "
     "as they were. {Medic} has wrapped those hands in oiled cloth, and {B} cannot hold a spoon, so {A} has been "
     "feeding {B} at the long table in front of everyone. I have written to the Elders that {B} did not let go, and "
     "asked that {B}'s name be spoken at evening prayer tomorrow."),
    ("S", "", "{A} SPOKE AT THE FIRE",
     "{B} pulled {A} into cover at {site} today and took a Wolf bullet through the forearm while doing it. After "
     "evening prayer {A} stood at the fire and said to the whole village, \"{B} stood for me today,\" and then sat "
     "down red in the face. {B} said it was nothing, only a raid. The Elder said that is exactly what the faithful "
     "say, and I think the Elder is right about {B}."),
    ("S", "", "{A} TOOK THE WALL WATCH",
     "Tonight {A} stood {B}'s watch on the wall without asking anyone, because {B} took a Wolf bullet along the ribs "
     "at {site} today while pulling {A} out of the open. The bullet ploughed a groove across {B_his} side that "
     "{medic} closed with sixteen stitches, and every breath pulls at them. {B} was meant to stand watch from "
     "midnight, and {A} went up in {B_his} place with the bow on {A_his} shoulder so that {B} could sleep. The Elder "
     "who found {A} there did not send {A} down. I'm going to let {B} sleep until noon, and I'll make sure {B} knows "
     "who stood the watch."),
    ("S", "", "A STONE FROM THE BEACH",
     "{B} threw {A} flat on today's raid when the Wolves opened fire, and a bullet tore away the top of {B_his} ear "
     "on the way down. {Medic} stitched what was left of the ear back together tonight. Before supper {A} walked "
     "down to the beach, cut the sign for a thing given into a flat stone, and carried it up the hill to {B}'s door. "
     "It is too heavy for a pocket, so {B} is using it to hold the door open, and {A} was pleased about that. I want "
     "that stone where I can see it, so I'll pass that door every morning this week."),
    ("S", "", "A NAME ON THE SHRINE WALL",
     "{B} carried {A} away from {site} today with a Wolf bullet in {A_his} hip, and broke {B_his} own wrist when "
     "they fell together on the slope down to the boats. {B} got up and carried {A} the rest of the way with the "
     "broken wrist under {A}'s knees. Tonight, before {A} would let {medic} look at the hip, {A} made two of us "
     "carry {A_him} to the shrine, where {A} said a prayer for {B} by name, which the faithful do not do lightly. "
     "The Elder at the shrine wrote {B}'s name on the wall with the others, and the Elder's hand shook while writing "
     "it. {B} sat at the back with the wrist bound to a board and pretended not to listen. I'm glad that name is on "
     "the wall, and I'm going to make sure {B} looks at it in the morning."),
    ("S", "", "THE KNIFE HILT FIRST",
     "{B} pulled a Wolf off {A} near {site} today with nothing but {B_his} hands, and the Wolf's knife went through "
     "{B_his} forearm. The Wolf had {A} down with the blade already against {A_his} ribs, and {B} jumped on the "
     "Wolf's back and dragged the knife arm away, and in the struggle the blade went in between the two bones of "
     "{B_his} arm and out the other side. Tonight {medic} stitched both holes while {B} gripped the edge of the "
     "table, and says the hand will be weak for months. {A} brought the Wolf's knife home and cleaned it, and after "
     "evening prayer {A} gave it to {B} with the hilt toward {B_his} good hand, which is how the faithful give a "
     "thing that cannot be taken back. {B} took it and couldn't look up. It was my idea to split up near {site}, and "
     "I will tell the Elders so in the morning."),
    ("S", "", "THE HONEY JAR MOVED",
     "{B} dragged {A} out of the open at {site} today with a bullet in {A_his} shoulder, and took one through "
     "{B_his} own upper arm doing it. {A} had gone down in the middle of the street where every Wolf could see "
     "{A_him}, and nobody else would go out there. {B} crawled out on {B_his} stomach, took {A} by the collar and "
     "pulled backwards one arm's length at a time until they were behind the wall. {Medic} dug {A}'s bullet out "
     "tonight, but {B}'s had gone clean through, which {Medic} calls the lucky kind. The jar of honey {A} has been "
     "guarding for weeks moved from {A_his} shelf to {B}'s bed this evening with the seal unbroken. The Elder over "
     "the stores wrote it down as a gift and not a theft. I would have wanted to go out for {A} like that, but I "
     "know I would not have been fast enough."),
    ("S", "", "FOUR TRIPS TO THE DOOR",
     "{B} dragged {A} away from a Wolf near {site} today and took a rifle butt in the mouth for it, which cost {B} "
     "two teeth and a split lip. Three times tonight {A} went to {B}'s door to say thank you, and three times {A} "
     "stood outside until {A_he} lost {A_his} nerve. The fourth time {B} opened the door first, said \"Come in, "
     "then,\" and pulled out the only stool. I saw all four trips from the prayer house steps, and I kept it to "
     "myself."),
    ("S", "", "THE PRAYER BEADS",
     "{B} pulled a Wolf off {A} at {site} today, just as {A} stopped fighting. The Wolf had a cord round {A}'s "
     "throat from behind, and {A}'s face had already gone dark when {B} reached them. {B} struck the Wolf with the "
     "hammer until the cord went loose, and the Wolf's elbow came back into {B}'s mouth and broke two of {B_his} "
     "front teeth off at the gum. {A} has a purple ring round {A_his} neck tonight and can only whisper. After "
     "evening prayer {A} took off the seed beads {A_he} {A_has} worn since childhood, tied them round {B}'s wrist "
     "and would not let {B} give them back. I will ask the Elders tomorrow whether anyone in the village knows how "
     "to make a tooth."),
    ("S", "", "{A} RESTRUNG {B}'S BOW",
     "{B} saved {A} from a Wolf near {site} today, first with arrows and then with {B_his} bare hands when the "
     "bowstring snapped, and the Wolf's knife went into {B_his} thigh before it was over. {Medic} stitched the thigh "
     "tonight and says the knife missed the big vessel by the width of a finger. After evening prayer {A} sat down "
     "with {B}'s bow and twisted a new string from {A_his} own spare hair-cord, waxed it and tested it against the "
     "doorpost twenty times before laying it on {B}'s mat. {B} did not ask where the cord came from. That is how the "
     "faithful say thank you here, and I am going to say mine to {B} out loud in the morning."),
    ("S", "", "AN OATH AT LOW TIDE",
     "{B} took a Wolf bullet through the calf on today's raid while dragging {A} out of the open, and tonight {A} "
     "swore an oath to {B} on the wet stones at low tide. {A} swore by the Prophet to do {B}'s share of the work "
     "until the leg can carry {B} again. {B} said the water was cold, and {A} said that was the point. I have "
     "already given {A} {B}'s nets to mend tomorrow."),
]

POOLS["raid.first"] = [
    # ------------------------------------------------------------ "*" (25)
    ("*", "", "THE SMELL AT THE DOOR",
     "The first thing that met us at {map} was the smell: damp plaster, old smoke, and under both of them the "
     "sweetness of bodies left too long somewhere nobody would ever find them. {A} threw up before we were through "
     "the door and went in anyway with a wet cloth tied over {A_his} face. {B} went first and called back that "
     "{site} was clear. In the raid {A} took a blow to the mouth that knocked out a front tooth, and the cloth was "
     "still tied on when we got back, soaked red. I can smell that place on my own hands while I write this, and "
     "I've washed them twice."),
    ("*", "", "{A}'S BAD KNEE",
     "{A}'s bad knee gave out at {site} on our first raid at {map}, the old injury from before {A} came to us, and "
     "{A_he} went down in a heap on the stairs. {B} got {A} up and half carried {A} the rest of the way, with the "
     "kneecap sliding sideways at every step. Tonight {Medic} strapped it tight and says the knee needs a month of "
     "rest, which {A} will not take. I knew about that knee, and I still put {A} on the list for a place none of us "
     "had seen."),
    ("*", "", "THE PLAN ON THE CRATE LID",
     "On the way home from our first raid at {map}, {B} scratched a plan of the place into a crate lid with a nail, "
     "door by door, while it was still fresh. {A} corrected it from the other side: the stairs at {site2}, the blind "
     "corner, the window that looks like a door. They argued the whole way home. Whoever goes back there next gets "
     "that lid, arguments and all."),
    ("*", "", "LEFT OR RIGHT AT THE FORK",
     "{A} and {B} argued at the first fork on the road to {map}, and because {A} was carrying the lamp, we went "
     "left. Left was wrong, and it added an hour to the way. {B} was still so angry when we got to {site} that {B} "
     "walked straight into a low beam and split {B_his} forehead to the bone. {Medic} closed it with nine stitches "
     "tonight. It was my place to settle it at the fork, and I left it to whoever had the lamp."),
    ("*", "", "A SUN IN CRAYON",
     "At {site}, on our first raid at {map}, {A} found a crayon drawing on the wall: a house, a sun with a face, and "
     "four small figures holding hands. {A} stood in front of it so long that {B} had to pull {A} away by the "
     "sleeve. Afterwards {A} told us there had been a drawing like that on {A_his} own kitchen wall before the "
     "outbreak. I want to know who drew it and whether they got out, and I never will."),
    ("*", "", "THE LUCKY STONE",
     "{A} lost {A_his} lucky stone somewhere in {map} on our first raid there, and an hour later {A} went down with "
     "a bullet through the side of the knee. That stone has been in {A}'s pocket since the outbreak, and {A} rubs it "
     "with a thumb before every raid. Tonight, with the knee packed in wet cloth, {A} told everyone who came near "
     "that losing the stone was the reason. {B} turned out {A}'s trouser pocket to show the hole it had fallen "
     "through, and that only made it worse. I don't believe in lucky stones, but I'm going to find {A} another one "
     "before the next raid, because I need {A} to believe in something when we go."),
    ("*", "", "{B} HID THE FEVER",
     "{B} went into {map} on our first raid there with a fever and told nobody. For two days {B_he} had been hot and "
     "shivering and hid it, because {B_he} did not want to miss the first raid at a new place. At {site} {B} "
     "collapsed against a wall, and {A} had to carry {B} out over one shoulder while {B_he} mumbled about nothing "
     "that made sense. Tonight {Medic} found the cause, a tooth rotted down to the root with a pocket of pus under "
     "it, and pulled it with pliers while {A} held {B}'s head still. I saw {B} sweating at breakfast and decided it "
     "was nerves, because I needed {B} out there."),
    ("*", "", "THE DRAIN WITH NO COVER",
     "{A} broke {A_his} ankle on the walk home from our first raid at {map}, two miles from camp, in the dark. We "
     "had stayed near {site} too long seeing to the wounded, so the light was gone before we were halfway home, and "
     "{A} stepped into a drain with no cover on it. The bone came through the skin on the inside of the ankle. {B} "
     "and I carried {A} the rest of the way between us, and {A} fainted twice. {Medic} set it tonight and says six "
     "weeks at the least. Next time we start home while there is still light, and I see to the wounded on the road."),
    ("*", "", "RUST IN THE CUT",
     "{B} tore {B_his} hand open on a rusted sheet of metal at {site2} on our first raid at {map}, a ragged cut "
     "across the whole palm with flakes of rust left in it. {A} poured our drinking water over it on the spot and "
     "scrubbed the cut with a rag while {B} cursed through clenched teeth. Tonight {Medic} cut away the torn edges "
     "and told us the danger with rust is the sickness that stiffens the body and locks the jaw, and that if it "
     "starts we have nothing in the stores to stop it. So now we wait ten days to find out. The next time we come "
     "home with supplies, medicine is the first thing we carry."),
    ("*", "", "PIGEONS IN THE RAFTERS",
     "A flock of pigeons burst out of the rafters at {site} on our first raid at {map}, and {A} threw {A_himself} "
     "flat so hard that {A_his} knee hit the concrete first. {B} stood over {A} with a hammer raised until we all "
     "saw what it was, and then laughed until {B} had to sit down. The knee is purple from the thigh to the shin "
     "tonight. I laughed too, and I'm sorry for it now that I've seen it."),
    ("*", "", "THE WRONG WAY AT {A}'S SIDE",
     "{A} got turned round at {site2} on our first raid at {map} and ended up alone on the wrong side of the place "
     "with a hole in {A_his} thigh. {B} saw {A} go the wrong way and went after {A_him}, and found {A} sitting "
     "against a wall with both hands pressed on the wound. On the way back {B} took {A} the long way round with "
     "{A}'s arm over {B_his} shoulders. {Medic} says the bullet missed the bone by a finger's width. Neither of them "
     "had ever seen the place before, and I sent them in without telling them where to meet."),
    ("*", "", "THE BED WAS STILL MADE",
     "Near {site}, on our first raid at {map}, we found a bedroom where the bed was still made, the blanket square "
     "and the pillow smooth, with a pair of slippers set at the foot. {A} said the people must have left in good "
     "order. {B} said that was worse, because people who leave in good order expect to come back. We took the "
     "blanket for {A}, who has been sleeping under a coat since {A_his} own was torn up for bandages. I'm glad {A} "
     "has it, and I still felt like a thief carrying it out."),
    ("*", "", "{A} FROZE AT THE START",
     "Our first raid at {map} was also {A}'s first raid anywhere, and {A} froze at the start. {A} stood behind the "
     "others with {A_his} weapon held in both hands and could not make {A_his} legs move, until {B} took {A} by the "
     "back of the collar and walked {A_him} forward to the first cover. After that {A} did well, right up until "
     "{site2}, where a bullet went through the fat of {A_his} upper arm. {A} came home pale and proud and showed the "
     "hole to everyone at supper. {B} says freezing happens to everybody once. I froze on my first raid too, and "
     "nobody walked me forward, so I'm glad {B} was there for {A}."),
    ("*", "", "SOMEONE WAS HERE BEFORE US",
     "Someone had been through {map} long before our first raid there and left arrows in black marker on the "
     "plaster, with a date beside each one and a name with a line under it. The last date was four years old. {A} "
     "scratched a small mark of ours below it with a nail. Later in the raid {B} was cut across the shin to the "
     "bone, and tonight, with the leg up on a crate, {B} kept asking whether the one who drew those arrows ever got "
     "out. I hope they did."),
    ("*", "", "LOOKING DOWN FROM THE ROOF",
     "{A} and {B} spent the morning before our first raid at {map} lying on a roof above {site}, drawing what they "
     "could see so the rest of us would not go in blind. While {A} drew, {B} called out the turns, the gaps and the "
     "way through toward {site2}. Climbing down, the drainpipe came away from the wall and {B} fell ten feet onto "
     "{B_his} back. {B} went into the raid anyway and told nobody until the walk home, when {B} could no longer "
     "straighten up. {Medic} says the bone at the base of {B}'s spine is cracked, and {B} can only sit on a folded "
     "blanket. The drawing was my idea, and I never once asked how they planned to get down."),
    ("*", "", "SEEDS IN A KITCHEN DRAWER",
     "{A} found a drawer of seed packets in a kitchen at {site} on our first raid at {map}: tomato, bean, carrot, "
     "the paper gone soft as cloth. Tonight {A} counted them out on the table like money, forty-one packets. {B} had "
     "carried them home inside {B_his} shirt so they would stay dry, even with a fresh cut down {B_his} ribs that "
     "bled onto half of them. {Cook} has already asked for the beans. If even a few of them come up, the camp will "
     "have something growing that no raid had to bring home, and I want to put them in the ground myself tomorrow."),
    ("*", "", "THE HOUR OF WAITING",
     "We waited an hour at the edge of {map} before our first raid there, and by the end of that hour the quiet of "
     "the place had got into all of us. {A} chewed at {A_his} thumbnail until it bled. {B} kept getting up to look "
     "toward {site} and sitting down again, eleven times by my count. Once the raid began, it took less than five "
     "minutes for {B}'s ear to be half torn off, and {B} came back to where the rest of us waited holding it on with "
     "one hand. {Medic} sewed it back tonight with fourteen stitches and says it may not take. That hour of waiting "
     "was my idea, and all it did was give everyone more time to be afraid."),
    ("*", "", "THE FLOOR GAVE WAY",
     "The floor at {site2} gave way under {A} on our first raid at {map}, and {A} went through it up to the hip. The "
     "broken boards tore the inside of {A_his} thigh open on the way down, and {B} had to pull {A} out by the "
     "armpits while the splinters dragged through the wound a second time. {Medic} spent most of the evening picking "
     "pieces of rotten wood out of the cut, some of them as long as a finger. If even one is left in there, the leg "
     "will go bad within the week. Nobody had told us the floors in that place were rotten, and none of us had "
     "thought to ask."),
    ("*", "", "FRESH BOOT PRINTS",
     "There were fresh boot prints in the mud outside {site} when we arrived for our first raid at {map}, a size "
     "smaller than {B}'s, with a heavy drag on the left side. {A} followed them a hundred yards to a wall with a "
     "rope hanging down it, and there they stopped. Somebody else uses that place besides us and the {enemy}, and I "
     "don't like not knowing who."),
    ("*", "", "WATER AT LAST",
     "The tap at {site} coughed and spat brown water on our first raid at {map}, and then it ran clear. {B} cupped a "
     "handful, tasted it and stood there with {B_his} eyes shut. {A} filled every bottle we had and carried them "
     "home with a broken finger strapped to the next one. Clean running water is worth more to this camp than half "
     "of what we fight over, and I want to know who else knows about that tap."),
    ("*", "", "WHAT THE FIRST RAID COST",
     "{A} stood up at the fire tonight and read out what our first raid at {map} cost us, because {A} thinks we "
     "should know the price of a place before anyone decides to go back. Six of us hurt, ninety-one stitches between "
     "us, one thumb pulled out of joint, and one ear torn at {site2} that {Medic} had to sew back on at the top. {B} "
     "called out that it was ninety-four, because three of those stitches were {B}'s own and {B_he} had counted "
     "every one going in. Nobody laughed. Tomorrow I'm letting {A} lead the talk about how we come home from there "
     "with fewer, because {A} has thought about it more than I have."),
    ("*", "", "THE DOOR ON A SPRING",
     "{A} lost the tip of {A_his} middle finger in a door at {site} on our first raid at {map}. It was a heavy door "
     "on a spring, and it slammed on {A}'s hand as {A} pushed through after me. {B} heard the scream, forced the "
     "door open with a shoulder, and the fingertip stayed on the frame. Tonight {Medic} trimmed the bone and folded "
     "the skin over it, and {A} kept asking whether {A_he} would still be able to sew. {A} will, more slowly. I went "
     "through that door first and let it swing shut behind me without looking back."),
    ("*", "", "COUNTING THE FLIGHTS",
     "{A} and {B} spent supper tonight arguing about how many flights of stairs there are between the street and "
     "{site2}, after our first raid at {map}, and in the end {A} bet a ration of bread on it. We asked the five of "
     "us who had been up those stairs, and {A} lost by two. {B} took the bread and gave it straight to {Cook} for "
     "the soup for the wounded. I'm glad that tonight they argued about stairs and not about who got hurt."),
    ("*", "", "LATE BACK THROUGH THE GATE",
     "{A} and {B} came through the gate two hours after the rest of us tonight, grey with dust from {map}, because "
     "they had walked the whole way home. At the end of our first raid there I counted heads, got the number wrong, "
     "and we left without them. {B}'s knee had swollen so badly at {site} that it would not bend, and {A} half "
     "carried {B} the last few miles. The guard would not let either of them talk until they had eaten, and {A} fell "
     "asleep at the table with the spoon still in {A_his} hand. I counted wrong because I was in a hurry to get "
     "home, and they paid for it with their feet."),
    ("*", "", "THE ROAD RAN INTO WATER",
     "The road we planned to take to {map} ran straight into floodwater, so our first raid there began with a wade "
     "up to the chest that cost us an hour. {A} cannot swim and held on to {B}'s pack strap the whole way across, "
     "white in the face, while {B} talked about nothing at all to keep {A} moving. We went in soaked, and {A}'s "
     "hands were shaking so badly that {A} dropped {A_his} weapon at {site} and cut {A_his} palm open on broken "
     "glass picking it up. {Medic} took out two slivers of glass tonight and put in six stitches. Next time we go "
     "round by the long road, even if it adds two hours, because I'm not putting {A} through that water again."),
    # ------------------------------------------------------------ W (10)
    ("W", "", "ISAAC WANTED A REPORT",
     "Isaac came on the radio as we were leaving {map} after our first raid there and asked for {A} by name. \"What "
     "does it look like?\" he said. {A} told him a road, a roof and a lot of doors, and {B} took the radio and added "
     "that {site} was worth knowing. Isaac said that would do for a start. {A} has been walking round the yard all "
     "evening looking pleased, even with seven stitches in {A_his} split lip. I wish he had asked for {B}, who saw "
     "more of that place than any of us."),
    ("W", "", "A PLAN IN PENCIL ON THE QM'S TABLE",
     "By morning there was a new sheet pinned to the quartermaster's table: a plan of {map} in pencil, drawn from "
     "memory by {A} after our first raid there and corrected with a ruler by {B}. {A} drew it with a bandaged hand, "
     "a blade cut across all four knuckles, and would not stop until it was finished. I'm making sure the "
     "quartermaster knows whose work it is."),
    ("W", "", "THE DOGS WOULD NOT GO IN",
     "The patrol dogs would not go into {map} on our first raid there. The lead hound walked along the kerb at "
     "{site} with its hackles up, then sat down and refused to move, and nothing the handler did could shift it. {A} "
     "wanted to go round by the back. {B} laughed and went in at the front, and came out at the end with a bullet "
     "through the shoulder and two fingers broken. {Medic} had to cut {B}'s jacket off to get at the shoulder, and "
     "the bullet is still in there, too close to the joint to dig for tonight. Next time that damn dog sits down, "
     "I'm listening to it."),
    ("W", "", "NEW HAND SIGNALS",
     "{A} taught the patrol new hand signals at the edge of {map} before our first raid there: a closed fist for "
     "halt, two fingers for stairs, a flat palm for stay back. At {site} {B} mixed up the flat palm and the fist and "
     "walked three of ours straight into the open, and one of them came back with a bullet through the forearm. {B} "
     "apologised to that one four times before supper and then sat on the steps outside the infirmary until {Medic} "
     "had finished. The sergeant says every patrol learns its signals by getting them wrong once in front of "
     "everybody. I'd rather we learn them in the yard, so tomorrow we practise there until nobody gets them wrong."),
    ("W", "", "THE WOLF'S HEAD IN CHALK",
     "{B} chalked the WLF wolf's head on a wall at the edge of {map} before our first raid there, big enough to read "
     "from across the street. {A} said it was the same as asking the Scars to come and find us. Half an hour later "
     "an arrow went through {A}'s forearm between the two bones, and {B} snapped the shaft and pulled it out the "
     "back while {A} cursed {B}, the wolf and the chalk. {Medic} says the arrow missed everything that matters, and "
     "{A} will have a full grip back in a few weeks. I don't believe a drawing on a wall had anything to do with it, "
     "but I made {B} wipe it off before we left."),
    ("W", "", "NO SHOOTING UNLESS WE HAD TO",
     "The sergeant ordered us to save ammunition on our first raid at {map}, because the armoury is down to its last "
     "few boxes, so most of us went in with knives and hatchets. At {site} {A} got close to a Scar and came away "
     "with a machete cut across the scalp and a flap of skin hanging over one eye. {B} pressed the flap back into "
     "place and held it there with a cap jammed down tight. Tonight {Medic} closed it with twenty-six stitches. The "
     "armoury is that low because our raids keep coming home light, and I'm the one who should be paying for that, "
     "not {A}."),
    ("W", "", "FIRST NIGHT WATCH",
     "We slept out near {map} the night before our first raid there, because it was too far to reach and fight in "
     "one day, and I put {A} and {B} on watch at {site}. When I went round before dawn, the two of them were asleep "
     "back to back with the patrol dog lying across their feet, and all three were snoring. Anything could have "
     "walked up on us. I let them sleep five more minutes, because they would be fighting in a few hours, and then "
     "woke them by kicking their boots. They're both on the next watch, and this time I'm sitting it with them."),
    ("W", "", "THE LIEUTENANT WANTED DETAILS",
     "We raided {map} for the first time today, and the lieutenant who took our report afterwards got almost nothing "
     "useful out of us. {A} answered every question with \"Big,\" because {A} had spent most of the raid with blood "
     "running into one eye from a cut across the forehead and had seen very little of the place. {B} said the only "
     "part worth remembering was {site}, and then could not explain why. The lieutenant wrote two lines and sent us "
     "to eat. {Medic} closed {A}'s forehead with seven stitches and says the eye underneath is fine. I'm going back "
     "to the lieutenant in the morning with a proper report, because the next crew sent to {map} should get more "
     "than two lines from us."),
    ("W", "", "THE SCARS WERE HERE",
     "On our first raid at this place we found the Scars' sign carved into the plaster at {site}, a rough sunburst "
     "with a date under it and a strip of cloth nailed beneath like an offering. {A} stared at it with the hair "
     "standing up on {A_his} arms, because the last time {A} saw that sign, it was painted on the gate of a farm the "
     "Scars had burned with the family still inside. {B} scratched the sunburst out with a bayonet and cut the WLF "
     "wolf over it. I didn't stop {B}, and I should have, because that is exactly the kind of thing the Scars will "
     "want to answer."),
    ("W", "", "TWO HOURS ON THE TRUCK FLOOR",
     "The drive home from our first raid at {map} took two hours, and {A} spent all of it on the floor of the truck "
     "with a bullet in the thigh, screaming at every pothole. {A} had been hit at {site} early in the raid. {B} lay "
     "beside {A} and wedged {A}'s leg between {B_his} own knees to stop it bouncing, and by the gate {B}'s trousers "
     "were soaked through with blood. {Medic} got the bullet out of the muscle and says the bone is whole. Two hours "
     "is too long for anyone hurt like that, so the next time we go there, I want {Medic} riding in the truck with "
     "us."),
    # ------------------------------------------------------------ S (10)
    ("S", "", "THE ELDER BLESSED US AT THE LANDING",
     "Before our first raid at {map}, an Elder blessed each of us at the landing with two fingers on the forehead, "
     "and {B} stepped back from the blessing. {B} said a new place needed eyes open, not heads bowed, and the Elder "
     "let it pass. {A} bowed low and stayed down long enough for both of them. At {site} a blade opened {B}'s "
     "forearm from the wrist to the elbow, so deep that {Medic} could see the tendons move when {B} closed {B_his} "
     "fist. Tonight, after the stitches, {B} went to the Elder alone and asked for the blessing. I don't know "
     "whether a blessing would have turned that blade, and I'm not going to be the one who asks."),
    ("S", "", "KNOTTED CORDS ON THE FIRST DOOR",
     "We raided {map} for the first time today, and the cords we tied on the way in are the reason {A} is home. {A} "
     "tied a knotted cord to the first doorframe so anyone coming after would know the faithful had been there, and "
     "{B} tied a longer one beside it to show the way back. A third went up at {site2}, where {A} later went down "
     "with a bullet through the foot, and {B} followed the cords back out with {A} on {B_his} back. An Elder "
     "grumbled tonight that the Prophet never asked for this much string. I'm grateful for every knot, because "
     "without them {B} would have been carrying {A} through a place none of us knew."),
    ("S", "", "ASHES AND A STICK",
     "After supper {B} spread the ashes of the fire on the longhouse floor and drew {map} in them with a stick: the "
     "doors, the stairs, the dark part around {site}. It was our first raid there, and {B} wanted it drawn while "
     "everyone still remembered. {A} rubbed out a line with a foot where it was wrong and drew it again, then {B} "
     "rubbed out one of {A}'s, and they went on like that until the fire was cold. The ashes will be swept away by "
     "morning. I made every one of us stand and look at it until we knew it, because I don't want to lose anyone in "
     "there the next time we go."),
    ("S", "", "NEW WHISTLES FOR A NEW PLACE",
     "We made new whistle calls for {map} after our first raid there, because the old ones bounced between the walls "
     "and half of us could not tell which way a call came from. Today two of ours went down and lay there calling, "
     "and nobody reached them until the end. On the boat home {A} worked out a new call for a carry and {B} one for "
     "danger behind, and the two of them argued about the notes all the way across until the whole party could "
     "whistle them without thinking. By evening the landing sounded like a flock of lost birds. An Elder told us "
     "that a people is the sound it agrees on. I'd rather we agree on these before the next raid there, not after "
     "two more of ours lie calling and nobody comes."),
    ("S", "", "A PRAYER CUT IN THE PLASTER",
     "When our first raid at this place was over, {A} stayed behind to cut a short prayer into the plaster at "
     "{site2} with a knife, to bless it, and {B} stayed to guard {A} while it was done. The rest of us waited at the "
     "boats for half an hour with three wounded lying in the bottom of them, one with a bullet still in the hip. In "
     "the end I went back up for them myself and found {A} still cutting the last word. I understand why {A} wanted "
     "the place blessed, but that was half an hour our wounded spent bleeding in the boats, and I told {A} so in "
     "front of everyone."),
    ("S", "", "A SUNBURST OVER THE WOLF'S DOG",
     "On the path to {site}, on our first raid at this place, we found a Wolf sign painted on a wall, a dog's head "
     "with a number under it in red. {A} spat on it. {B} drew Her Light over it in charcoal, a sunburst as wide as "
     "both arms, and we went on. An hour later a bullet went into {B}'s thigh, and tonight {B} asked me whether "
     "drawing over the sign had brought it on. I told {B} no, and I hope I'm right, because I would have drawn it "
     "too."),
    ("S", "", "THE STRING SNAPPED",
     "{A}'s bowstring snapped at {site} on our first raid at {map}, and the loose end whipped across {A_his} face "
     "and laid the cheek open to the teeth. {B} held the cheek together with two fingers all the way back to the "
     "boats while {A} tried not to move {A_his} mouth. Tonight {Medic} sewed it with eleven stitches inside the "
     "mouth and nine outside. The string had worn thin, and none of us had checked it before we left. {A} will carry "
     "a mark from the ear to the lip, and the Elders say we should give thanks that it missed the eye. Tomorrow I'm "
     "checking every bowstring in the village myself before anyone carries a bow out."),
    ("S", "", "THE ELDER MADE US SPEAK",
     "After our first raid at {map}, the Elder made each of us say what we had seen, oldest first. {A}, with {A_his} "
     "arm bound across {A_his} chest for a broken collarbone, said the doors. {B} said the dust. The youngest in our "
     "party said the quiet at {site}, and the Elder bowed and said that was the truest thing anyone had said. When "
     "my turn came I had nothing, because I had spent the whole raid watching our own people go down and none of it "
     "looking at the place."),
    ("S", "", "THE LONG HOUSE",
     "There is no name for {map} in the teachings, so after our first raid there {A} gave it one: the Long House, "
     "for the way {site} runs on and on. {B} said it was a poor name. An Elder said the Prophet had named worse, and "
     "by supper half the village was using it. {A} named it from a mat in the healing house, with a bandage round "
     "the shin where a blade went in to the bone. I'm glad the place has a name of ours now, because I want us to go "
     "back there and come home whole."),
    ("S", "", "SICK ALL THE WAY ACROSS",
     "The crossing to {map} for our first raid there took twice as long as the Elders had said, and {A} was sick "
     "over the side the whole way. When we landed {A} could hardly stand, so {B} gave {A} {B_his} own water and held "
     "{A_him} up by the belt until {A_his} legs steadied. {A} went in anyway, because we were short of people, and "
     "at {site2} a blade cut {A} across the ribs. {Medic} closed it with twelve stitches tonight while {A} kept "
     "apologising for being sick in the boat. Next time we leave earlier, so that nobody has to fight straight off "
     "the water."),
]
