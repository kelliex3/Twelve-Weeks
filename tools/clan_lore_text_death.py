"""Death pools for the clan journal (lore v2): the day someone does not come back, the search, what is found, what is done
with the body, the camp attacked, bites hidden and ended, sickness, hunger, the old and the young, and deaths nobody was bound
to. A is always the dead, B the one bound to A, C a third camp member. Rows are (scope, req, HEADLINE, body); placeholders
are listed in re/clan-lore-1208/SPEC.md. Every row is a small scene: hands, one sharp detail, and the bond between A and B."""

POOLS = {}

POOLS["gone.missing"] = [
    # ---- par: A is B's parent
    ("*", "par Anokid", "TWO BOWLS",
     "{A} didn't come home from {map} tonight, and {B} set out two bowls at supper anyway, the way {B_he} {B_does} "
     "every raid night, and ate from one. On the way home {A} stayed in a house by the road with a raider whose leg "
     "was gashed open, so the raider would not be alone while the cart came back for them. When the cart came back, "
     "the raider was alone, with {A}'s coat folded under the raider's head, and said {A} had gone out to the road to "
     "wave the cart down. {B} told {cook} that {A} was waiting out the dark somewhere and would be in by morning. "
     "{Cook} nodded and left the second bowl where it was. That raider is in the infirmary tonight because of {A}, "
     "and I made sure {B} knows it."),
    ("*", "par Anokid", "COUNTING THE GAPS",
     "{A} is overdue from {map}, and {B} has been standing at the gate since dusk counting the gaps between the dogs "
     "barking out on the road. It was {A} who taught {B_him} that the length of the gaps tells you whether something "
     "is moving out there. After we pulled out, {A} stayed at the raid site to dig a fresh dressing out of the "
     "bottom of the medicine bag for a raider who was bleeding through the first one, and said {A_he} would catch up "
     "with us at a run. The gaps have been long all night. Every time the watch tells {B} to go inside, {B} takes "
     "two steps back and keeps counting. I'll let {B} count until morning, and then I'll go out and look."),
    ("*", "par Anokid", "{A}'S BOOTS WEREN'T BY THE DOOR",
     "{A} didn't come home from {map} tonight, and {B} found out at four in the morning, when {B_he} woke and saw "
     "that {A_his} boots were not by the door. The cart was too full of wounded on the way back, so {A} gave up "
     "{A_his} seat and said {A_he} would walk the last few miles with two others. The other two came in at midnight. "
     "They say {A} went into a house by the road to look for bandages and told them to keep going, and that was the "
     "last they saw of {A_him}. {B} went up on the wall to ask the watch, and the one on duty couldn't look {B} in "
     "the face. I'm the one who filled that cart with wounded, and I'll be on that road at first light."),
    ("*", "par Anokid", "TWO PEOPLE HELD {B} BACK",
     "{A} is overdue from {map}, and tonight {B} tried to go out after {A_him} in the dark and had to be held back "
     "by two people at the gate. The cart lost a wheel pin on the way home, and {A} walked back up the road with a "
     "lantern to find it, because without it the cart could not carry the wounded. The crew waited an hour, then "
     "lashed the wheel with rope and came home without {A_him}. While the two of them held on to {B}, {B} kept "
     "telling them that {A} walked out of {A_from} with a bad hip and no shoes, so a dark road is nothing. It's all "
     "true, and it's why nobody let go of {B}. We go at first light."),
    ("*", "par Anokid", "THE GEAR CAME BACK WITHOUT {A}",
     "{A}'s gear came home from the raid tonight, but {A} didn't. On the way back {A} handed {A_his} pack, canteen "
     "and {A_item} to the crew so {A_he} could run lighter, because {A_he} wanted to scout the side road ahead of "
     "the cart and make sure it was clear. The cart took the main road in the end, and {A} never came back to it. "
     "{B} hung {A}'s things on the hook by the door, hung {B_his} own beside them, and then wiped the dust off the "
     "empty nail above for no reason {B_he} could give me. I sent {A} up that side road, so the first search at dawn "
     "is mine."),
    # ---- chi: A is B's child (A is grown: Anokid)
    ("*", "chi Anokid", "A NIGHT ON THE WALL",
     "{A} didn't come home from {map}, and {B} spent the whole night on the wall watching the road. At the raid site "
     "{A} had twisted a knee and could not keep up with the cart, so {A_he} told the others {A_he} would follow "
     "slowly behind. Nobody saw {A_him} after the second bend. {B} did this once before, when {A} was ten and went "
     "missing for a night in {A_from}, and it ended with shouting and then a hug. Tonight {B} stood up there "
     "rehearsing the shouting under {B_his} breath. I brought tea and a coat up at two, and {B} took both without "
     "looking at me. I should not have let the cart leave anyone behind on a bad knee, and I told {B} so."),
    ("*", "chi Anokid", "THE CHAIR WITH THE SHORT LEG",
     "{A} didn't come back from today's raid. On the way home {A} went back for {medic}'s bag of instruments, which "
     "fell off the cart at the last crossing, because without it {medic} has nothing to stitch with. At supper {B} "
     "kept looking at the chair {A} always takes, the one with the short leg {A} never fixed because the wobble "
     "keeps {A_him} awake after a long day. Somebody pushed a bowl across to that chair out of habit and then pulled "
     "it back. {B} finished {B_his} food and stayed at the table until every bowl was cleared, the way {B_he} used "
     "to wait for {A} to finish supper when {A} was small. We go out at first light, and I'm telling everyone "
     "tonight so nobody is surprised when I knock on their door."),
    ("*", "chi Anokid", "{A}'S BLANKET ROLL",
     "{A} didn't come back from {map}, and {B} spent the evening on the edge of {A}'s bunk going through the blanket "
     "roll, the way {B_he} used to go through {A_his} school pockets looking for trouble. There were spare socks, "
     "{A_item} and a drawing of the gate, and nothing that said where {A} was. After we pulled out, {A} went back to "
     "look for a young raider who had fallen behind, and told the rest of us to keep the cart moving. The young "
     "raider walked in an hour later by another road, unhurt. {A} didn't. {B} told the wall that {A} would be in by "
     "midnight, and didn't look up when the others came in to sleep. That young raider has been sitting outside the "
     "bunkroom all evening, and I haven't sent that raider to bed, because I don't know what to say."),
    ("*", "chi Anokid", "SOUP ON THE SILL",
     "{B} made {A}'s favourite soup today for when {A} came home from {map}, and {A} didn't come home. The crew says "
     "{A} went back for the camp's tracking dog, which bolted from the cart when the shooting started, because it is "
     "the only dog we have that can follow a trail. {B} set the pot on the windowsill to keep warm, and it went "
     "cold. When the last of the crew had come in, {B} said, \"I'll keep it a bit longer,\" and carried the pot back "
     "inside. I said yes to going back for that dog, and I didn't send anyone with {A}."),
    ("*", "chi Anokid", "WHAT THE SCOUT CARRIED IN",
     "The last scout in tonight carried {A_item} through the gate in both hands, and it was {A}'s, and {A} is still "
     "missing. {B} saw it from across the yard and knew what it meant before the scout reached {B_him}. We were out "
     "of clean water after the raid at {map}, so on the way home {A} went into the trees to fill the cans at a "
     "stream, and the scout found {A_item} lying beside the cans at the water's edge. There was nothing else there, "
     "no blood and no pack. {B} took {A_item} and held it against {B_his} chest. I couldn't think of anything useful "
     "to say, so I sent for {medic} and for tea, because those were the two things I could do. We go to that stream "
     "at first light."),
    # ---- sib
    ("*", "sib Anokid", "THE SPOON ON THE CORD",
     "{B} ate supper with {B_his} fingers tonight, because {A} didn't come back from the raid, and the one spoon "
     "they have shared since {A_from} hangs on a cord round {A}'s neck. The crew says {A} went back alone for "
     "{A_item}, which fell out of {A_his} pocket on the walk home, because {A} has carried it since {A_from} and "
     "would not leave it. After supper {B} sat by the gate and talked to the empty space beside {B_him} about the "
     "raid, as if {A} were only late, and the watch let {B} talk. {A} isn't dead, only late, and I'm putting that in "
     "here so it's on record."),
    ("*", "sib Anokid", "{B} IS WRITING AN APOLOGY",
     "{A} didn't come home from {map}, and {B} has been putting together an apology all evening, word by word. This "
     "morning they fought over a pair of boots, a stupid fight, and {B} called {A} lazy in front of everybody. On "
     "the way home {A} split off from the crew to take a different road, because {A_he} {A_was} still angry and "
     "didn't want to walk next to {B}. I saw {A} take that road and let {A_him} go, because I thought a walk alone "
     "would cool {A_him} down. If anybody owes {B} an apology, it's me."),
    ("*", "sib Anokid", "A RED SCARF",
     "{A} didn't come back from {map}, and {B} went down the line of returning raiders at the gate lifting hoods, "
     "looking for {A}'s red scarf. {B_He} lifted every hood twice. The last raider in took {B}'s wrist and said, "
     "\"{A} isn't with us, {B}. We'd have seen the red.\" On the way home two of the {enemy}'s scouts were trailing "
     "the cart, and {A} ran back toward them to drive them off before they could follow us all the way to {camp}. "
     "{B} went to ask the next patrol anyway. It worked, because nobody followed us home, and I'd give back every "
     "tin on that cart to have {A} here instead."),
    ("*", "sib Anokid", "THE QUIET WHERE THE SNORING WAS",
     "{A} didn't come back from the raid today, and it's the quiet that's keeping {B} awake. For years {A} snored "
     "like a saw going through wet wood, and {B} threw boots at {B_his} {A_rel} about it most nights. {A} lagged "
     "behind on the way home with a bleeding hand and told the others not to wait. Tonight {B} lay there with a boot "
     "in {B_his} hand and nothing to throw it at. I'm going out at first light, and so is {B}."),
    ("*", "sib Anokid", "THE RAID SITE IN CHALK",
     "{A} didn't come home from {map}, and tonight {B} drew the whole of {map} from memory in chalk on the stable "
     "wall: the road in, the buildings, and the dark corner where {A} said {A_he} {A_was} going to look for our "
     "spare water cans after we pulled out. By midnight half the camp had come to stand in front of it. Somebody "
     "left a canteen on the ground under it. Somebody else rubbed out a stretch of the road and drew it again, "
     "closer to where it really runs. {B} stood beside it the whole time and answered every question about it, "
     "because it was the only thing {B} could do for {A} tonight. It's better than the drawing in our raid book, so "
     "I'm copying it onto paper before the chalk smudges, and we search that corner first."),
    # ---- love
    ("*", "love Anokid", "A LAMP IN THE WINDOW",
     "{A} is out there somewhere tonight, late back from {map}, and {B} has kept a lamp burning in the window past "
     "curfew, turned up high so anyone on the road can see it. After the raid {A} stayed behind with two others to "
     "load the last of the supplies, and the two came back at dusk without {A_him}. They say {A} went to check a "
     "noise behind the building and told them to start walking. {B} tells everyone who passes the window that {A} is "
     "only late. I've let the lamp burn, and I've told the watch to keep an eye on the road as well as the window. "
     "That lamp is burning oil we can't spare, and I'll answer for it in the morning."),
    ("*", "love Anokid", "THE OTHER HALF OF THE BUNK",
     "{A} didn't come back from the raid today, and tonight {B} lay on {B_his} own half of their bunk with {B_his} "
     "back to the wall, so the other half stayed ready. Near the end of the walk home {A} had dropped back with a "
     "sprained ankle and told the others {A_he} would catch up. Around three {B} reached over and touched the "
     "blanket, and it was cold. I heard {B} get up and sit by the door until morning, and I didn't sleep either."),
    ("*", "love Anokid", "NOBODY MET {B}'S EYES",
     "{A} didn't come home with the crew from {map} tonight, and {B} knew it before anyone spoke, because not one of "
     "them would meet {B_his} eyes at the gate. {B} counted the heads anyway, twice, out loud, looking for {A}'s "
     "face. An hour out of {map}, {A} had turned back on a cut leg to fetch the sack of tins that fell off the cart, "
     "because those tins were half of everything we won today, and the others thought {A} would catch up within the "
     "hour. {B} stopped counting halfway through the third time and asked which road they had been on. I was "
     "standing at that gate with nothing ready to say, and that's on me, because I knew before {B} did."),
    ("*", "love Anokid", "THE RING IN {B}'S POCKET",
     "{A} didn't come back from {map} tonight, and {B} had a ring in {B_his} pocket for {A_him}. {B} spent a week "
     "bending a nail into that ring and meant to give it to {A} tonight, in the quiet after supper. On the way home "
     "{A} had gone off the road after a dog that kept barking at a ditch, because {A_he} thought someone was lying "
     "hurt in it, and nobody saw {A_him} come back out. The crew came in at dusk without {A}. When they told {B}, "
     "{B_he} closed {B_his} fist round the ring and asked which road and which ditch. We go back out at first light, "
     "and {B} is coming whether I say so or not."),
    ("*", "love Anokid", "THE WRONG WHISTLE",
     "Near midnight {B} heard a whistle from the east fence that sounded almost like {A}'s, and was over the wire "
     "before the watch could grab {B_him}. {A} has been missing since the raid crew came home without {A_him}. On "
     "the way back {A} split off to check on the old trapper who trades with us, because there was no smoke coming "
     "from the trapper's chimney. The whistle was a scavenger's kid calling a dog. {B} sat down in the mud, not "
     "hurt, only emptied, and the kid stood there holding the leash and saying sorry until {B} sent the kid home. "
     "Nobody did anything wrong, and I told the watch so, and I told {B} too."),
    # ---- fri
    ("*", "fri Anokid", "THE SECOND CUP WENT COLD",
     "{A} didn't come back from {map} today, and {B} is still sitting on the wall steps with two cups. They had a "
     "bet every raid day: whoever got home last bought the other the first cup of whatever the kitchen had. {A} was "
     "the last of us on the road home because {A_he} stopped at a farmhouse by the road to look for tins, and {A_he} "
     "sent the rest of us on so that the cart would not have to wait in the open. {B} sat down at dusk with the two "
     "cups and watched the road until the second one went cold in {B_his} hand. By dark {B} was angry at {A} for "
     "losing the bet by so much. I'm letting {B} be angry, because it's easier than the other thing, and if {A} "
     "isn't back by morning I'll go and look myself."),
    ("*", "fri Anokid", "THE HAND DEALT TO THE EMPTY SEAT",
     "{A} didn't come home from {map}, and the card game in the mess went on without {A} tonight, with {B} dealing a "
     "hand to the empty seat every round. On the way home {A} took the shortcut through the back streets, because "
     "{A_he} wanted to be at the gate before us to win the dealer's seat, the way {A} always does. That shortcut "
     "takes twenty minutes, and {A} has been gone six hours. When the last raider came in without {A}, {B} swept the "
     "cards up so hard that the deck split. I've walked that shortcut a dozen times myself, and tomorrow I'll walk "
     "it again and look in every doorway."),
    ("*", "fri Anokid", "SEARCHING THE WRONG PACKS",
     "{A} didn't come home from {map}, and {B} went through every pack the crew carried back, one by one, as if one "
     "of them could tell {B_him} where {A} was. {B_He} found a stranger's lighter, three tins and a pair of "
     "child-sized gloves, and nothing of {A}'s. The raider who owned the last pack told {B} quietly that {A} had "
     "left the crew on the way home to check a burned-out shop for rope, and nobody went with {A_him}. {B} put the "
     "pack down and walked off without a word of sorry, so I said sorry to the raider for {B}, because somebody had "
     "to. Tomorrow we search that shop first."),
    ("*", "fri Anokid", "THE JOKE {A} NEVER FINISHED",
     "{A} didn't come home from {map}, and {B} can't stop thinking about the joke. This morning at the gate {A} was "
     "halfway through a long joke about a priest and a horse, and {B} cut {A_him} off to check the straps on {A_his} "
     "pack. On the way home {A} went to scout a cut-through ahead of the crew, because a collapsed wall was blocking "
     "the main road, and {A} never came out the other end. Tonight {B} stood at the gate telling the first half of "
     "the joke to anyone who would listen, hoping someone knew how it ended. I don't know the end either, and I'm "
     "the one who sent {A} to check that cut-through."),
    ("*", "fri Anokid", "TWENTY MINUTES, {A} SAID",
     "{A} isn't back, and {B} has been walking the yard since the crew came back from {map} three hours late without "
     "{A_him}. On the way home {A} split off to check a pharmacy two streets over, because the sign was still up and "
     "nobody had been through it yet. {A_He} said {A_he} would be twenty minutes. {B} has been walking circles past "
     "{A}'s bunk all evening, and when I told {B} to sit, {B} said a friend doesn't sit and kept walking. If {A} "
     "isn't here by dawn, I'm sending a search out, and {B} can lead it."),
    # ---- any relation
    ("*", "Anokid", "THE BAR CAME DOWN AT DUSK",
     "The gate was barred at dusk tonight with {A} still out there. {A} had been walking slowly behind the raid crew "
     "with a deep cut in the thigh, waving the others on, and somewhere after the last bend nobody could see {A_him} "
     "any more. {B} stood by the gate to watch it shut and flinched when the bar fell. I gave the order to bar it, "
     "because the gate is always barred at dusk, and I hated every word of that order."),
    ("*", "Anokid", "THE DOGS AT THE GATE",
     "{A} didn't come back from the raid today, and the dogs seemed to know before we did. On the way home {A} "
     "turned back alone for the knife {A_he} dropped by the cart, and nobody has seen {A_him} since. {A} fed the "
     "dogs from {A_his} own bowl when {A_he} thought nobody was looking, and tonight they would not settle. They "
     "stood at the gate with their noses to the crack, and {B} sat with them because it was easier than sitting with "
     "people. I'm taking the dogs out on the search in the morning."),
    ("*", "Anokid", "{B} ASKED EVERY COT",
     "{A} didn't come back from {map} today, and {B} has spent the evening going from cot to cot in the infirmary, "
     "asking every wounded raider when they last saw {A}. {B} wrote each answer on the wall by the door with a bit "
     "of charcoal, with the time next to it. Put together, the answers say {A} was helping a limping raider along at "
     "the back of the line, handed that raider over to the cart at the crossroads, and then turned back alone to "
     "fetch the raider's pack, because it held the crew's water. The answers stop there, and so does the charcoal. "
     "I'm taking {B}'s list with me when we go out at first light, because it's better than anything I worked out on "
     "my own."),
    ("*", "Anokid", "ONE BOWL TOO MANY",
     "{Cook} counted out the bowls at supper and had one too many, because {A} never came home from today's raid. "
     "{A} had gone ahead of the cart to scout the road and never turned up at the meeting point. \"Leave it out,\" {B} "
     "said, though nobody had asked. \"{A} will want it.\" {Cook} put the bowl on the shelf with the chip turned to "
     "the wall. It stays there until we know."),
    ("*", "Anokid", "A BAG PACKED BY THE DOOR",
     "{A} didn't come home from {map}, and tonight {B} has a bag packed by the door to go and find {A_him}: water, a "
     "roll of bandage, a knife and a heel of bread. The crew last saw {A} limping off the road with a gashed calf to "
     "rest in a barn while they walked on, because {A} didn't want to slow the cart down. {B} sat down next to the "
     "bag in {B_his} coat and boots and has not taken either off. If the scouts find nothing at the barn by noon "
     "tomorrow, I'm going out with {B} myself."),
]

POOLS["gone.walkout"] = [
    ("*", "Anokid", "A BED MADE TIGHT",
     "{A} walked out of {camp} around three this morning, and the gate guard let {A} through, thinking it was a "
     "patrol going out early. {B} woke to find {A}'s bunk made as tight as a drum, the corners tucked, and {A_item} "
     "laid square in the middle of the pillow. {A} has never made a bed like that in {A_his} life. That one was made "
     "so we would know it was a choice and not an accident. The guard says {A} walked steadily, carrying nothing but "
     "a water bottle, and nodded on the way past. {B} put {A_item} inside {B_his} shirt and went straight out to the "
     "road, and I sent two people after {B_him}, who only got {B_him} home at dark because {B_he} lost the tracks. "
     "The guard did nothing wrong, because patrols do leave at three. I'm angry anyway, and most of it is at myself."),
    ("*", "sib Anokid", "TOO MANY MOUTHS",
     "{A} left {camp} in the night and left {A_his} ration cards behind, tied together with a bootlace, on the shelf "
     "above {B}'s bunk. With them was a note in big block letters: THERE ARE TOO MANY MOUTHS IN THIS ROOM. {B} ran "
     "the length of the fence in socks, shouting {A}'s name, and found one line of footprints going out through the "
     "cut wire toward the west road. Nobody in that room ever said such a thing to {A}. But we have been splitting "
     "four bowls of soup between six people for a week, and everyone in that room watched the pot go round, and {A} "
     "was the youngest of them. If anyone made {A} feel like one mouth too many, it was me, because I'm the one "
     "bringing home too little."),
    ("*", "par Anokid", "A COAT, A LOAF, A NOTE",
     "{A} left {camp} in the night after laying {A_his} own coat over {B} while {B} slept. On the windowsill were "
     "half a loaf, {A}'s bread for the next two days, and a note that said only: Eat. The coat was still warm in the "
     "middle when {B} woke. {A} is {B_his} {A_rel}, and {A_he} walked out into the dark in a shirt so that {B} would "
     "have a little more. {B} ate the bread because I stood there until it was gone."),
    ("*", "love Anokid", "EVERY KEY ON THE TABLE",
     "{A} left {camp} last night and put every key {A_he} carried on the table first: the storeroom, the tool cage, "
     "and the little brass one for the box under the bunk. Ever since we arrived {A} has run the storeroom, and all "
     "week {A} has had to tell people no, because there was almost nothing left to give them. {B} woke to find the "
     "keys in a pile beside {A}'s empty cup and knew at once {A} was not coming back to that job. All day {B} lay on "
     "the bunk with the keys in {B_his} fist and wouldn't open {B_his} hand when people came asking for them. "
     "Somebody has to open the storeroom tomorrow, and it will be me, because those empty shelves are the ones my "
     "raids failed to fill."),
    ("*", "fri Anokid", "THE WOODEN BIRD",
     "{A} left {camp} sometime before dawn, the night after {B} said they could talk tomorrow. Late last night {A} "
     "had come to {B}'s bunk wanting to talk, and {B} was worn out from the raid and rolled over. This morning {A}'s "
     "blanket was folded on the bunk, and on top of it was the little wooden bird {A} had been carving all week, "
     "with {B}'s name cut into the base. {B} has carried it all day and asked everyone in camp what {A} said to them "
     "last. I had my own chance yesterday, when {A} asked me how many days of food we had left. I gave a number and "
     "walked off."),
    ("*", "Anokid", "THE DROPPED MEDICINE BAG",
     "{A} walked out of {camp} last night, and I think it's because of the raid at {map}. It was {A} who dropped the "
     "medicine bag on the way back to the trucks there, and by the time we noticed, it was too late to go back for "
     "it. Since then two of our sick have got worse, and {A} stopped eating at the common table and started taking "
     "every night watch so nobody would have to look at {A_him}. Nobody blamed {A} out loud, but nobody had to. This "
     "morning {B} found {A}'s bunk empty, {A_his} water ration untouched, and a line of flattened grass going toward "
     "the old road, straight and steady. {B} ran down that road until the grass ended and then shouted {A}'s name "
     "until {B_his} voice gave out. It was my call to leave without the bag, and I never told {A} that."),
    ("W", "Anokid", "THE RIFLE ON THE RACK",
     "{A} walked out of the FOB at ten past two this morning and left {A_his} rifle behind on the rack, cleaned and "
     "oiled, with two full magazines laid beside it. Before going, {A} even signed the armoury log in steady "
     "handwriting, and under destination wrote one word: out. {B} read that line three times and then searched every "
     "place {A} might be sitting, the roof, the kennels, the old dugout, before believing it. A soldier who leaves "
     "the rifle has decided not to fight anything on the road, and that scares me more than if {A} had taken it. "
     "We've been losing raids, and {A} came home hurt from them and blamed {A_himself} every time. The dogs didn't "
     "bark, because they knew {A}. I'm asking Isaac for one patrol, and if the answer is no, I'm going anyway and "
     "taking {A}'s rifle with me."),
    ("S", "Anokid", "THE WHISTLE LEFT ON THE PEG",
     "{A} left the village during the night and left {A_his} bow on its peg with the string slackened, the way the "
     "Elders teach us to rest a bow. {A_His} whistle was hanging beside it on its cord. We each carry a whistle so "
     "we can call for help anywhere on the island, and leaving it behind means {A} did not want to be found. {B} saw "
     "the empty peg first, then the empty mat, then the prayer cord {A} always wore, untied and laid out straight on "
     "the blanket. {A} had blamed {A_himself} for the boat we lost last week and confessed it to the Elders twice, "
     "and twice they told {A} it was forgiven. Tonight we prayed for {A} in the hall, and {B} held the whistle "
     "through the whole prayer. I should have listened to what {A} was really confessing."),
    ("*", "sib Anokid", "THE HOUSE WITH THE PORCH SWING",
     "{A} left {camp} before first light to walk back to {A_from}, and {B} found {A_his} bunk stripped bare. For "
     "weeks {A} had been talking about their old house there, the swing on the porch and the apple tree in the yard, "
     "and {B} had stopped listening because it was the same story every night. Last night {A} asked {B} to come "
     "along, and {B} laughed it off. This morning there was an apple core on the windowsill, from the last apple in "
     "the stores, and {A}'s boots were gone. {B} walked to the gate and stood looking at the road, then went back "
     "inside and packed a bag, and I took the bag away. It is weeks of walking through country full of infected and "
     "worse, and I'm not losing both of them. {B} can hate me for it tomorrow."),
    ("*", "chi Anokid", "THE GOOD PACK IS GONE",
     "{A} left {camp} sometime after midnight and took the good pack, the one {B} had filled with spare socks, a "
     "water bottle and two tins for emergencies. {B} heard a boot scrape on the wire in {B_his} sleep and thought it "
     "was a dream. This morning {B} stood in {A}'s empty corner with both hands open and then blamed {B_himself} out "
     "loud: too careful, too much fussing, a {B_rel} who never let {A} take a single risk. I don't believe that. {A} "
     "had been jumpy and sleepless since the last raid, and kept asking how much food was left in a voice that "
     "didn't sound like {A}. Two tins will last {A_him} three days at most, and then {A_he} {A_has} to find food or "
     "come home. I've told the gate guards to let {A} in at any hour, no questions asked."),
    ("*", "Anokid", "THE ROPE OVER THE FENCE",
     "{A} left {camp} last night over the east fence on a rope, and {B} found the empty bunk at dawn. Since we lost "
     "the last raid, {A} has been eating less than a kid's share and giving the rest away, and two nights ago {A} "
     "told {B} that one mouth fewer would make the food last longer. {B} thought it was the hunger talking. The "
     "night guard saw {A} at midnight by the fence coiling a rope and thought {A} was mending something. By morning "
     "the rope was knotted round a post and hanging down the outside. {B} climbed over and followed the boot prints "
     "as far as the trees, where they turned onto the road and faded out. That guard fell asleep, and I chose that "
     "guard because everyone else was worn out from the raid. Tomorrow {B} and I go after {A}, two days out and two "
     "days back, and no further."),
    ("*", "fri Anokid", "EVERY SPOON COUNTED",
     "{A} left {camp} last night after counting every spoon, bowl and blanket we own and writing the totals on a rag "
     "for {B}. Since we got here {A} has kept our stores list, and lately we've come home short so often that {A} "
     "kept saying the list was the only thing still adding up. {B} found the rag on {A}'s pillow and the bunk "
     "stripped bare. I checked the count this morning, and it's right to the last spoon. Now {A} is gone and I'm the "
     "one keeping the list."),
    ("*", "love Anokid", "TAKE MY SHARE",
     "{A} walked out of {camp} in the night and left {B} a message scratched into the bunk slat: TAKE MY SHARE. For "
     "a week {A} had been scraping half of {A_his} bowl into {B}'s whenever {B} looked away, and {B} only worked it "
     "out when {A}'s belt needed a new hole. They argued about it last night, loud enough for the whole room to "
     "hear, and {B} made {A} promise to eat. {A} promised and then left before breakfast, so the promise would never "
     "have to be kept. This morning {B} sat on the bunk running a thumb along the scratched words until the skin was "
     "red. I will make sure {B} eats {A}'s share, because that's what {A} wanted. We have come home short day after "
     "day, and that is why {A} is out there alone with nothing to eat."),
    ("*", "Anokid", "THE GAP BETWEEN WATCHES",
     "{A} walked out of {camp} in the half hour between the night watch and the dawn watch, when nobody is on the "
     "gate. Having stood both of those watches, {A} knew exactly when the gap was. {B} found the latch lifted and "
     "one set of heel marks in the mud on the step, going out. I asked around all morning. Nobody had seen {A} cry "
     "or argue, but {A} had been giving away food for days and had got so thin that {A_his} hands shook holding a "
     "cup. I knew about that gap in the watch. Tonight I'm standing it myself."),
    ("*", "sib Anokid", "THE NOTE IN THE BOOT",
     "{A} left {camp} in the night and put the note in {B}'s left boot, the first place {B} would reach for in the "
     "morning. It said that somebody out there needs {A} more than we do, and not to follow. {B} followed anyway, as "
     "far as the gate, then sat on the ground with the boot in {B_his} lap until the watch changed. Nobody in {camp} "
     "knows who that somebody is. {B} went through {A}'s things all afternoon looking for a name and found nothing "
     "but an old letter from {A_from}, with half the words washed out. I want to know who is worth that much to {A}, "
     "and I want {A} to have told {B} before going."),
    ("*", "par Anokid", "THE LAST VERSE",
     "{A} walked out of {camp} during the night, and {B} found {A_his} side of the room empty at first light. Since "
     "the stores ran down, {A} had been giving {B} half of every meal and lying awake counting the days of food "
     "under {A_his} breath. Last night {A} sang {B} the old song from {A_from}, all of it, for the first time in "
     "years, and {B} took it as a sign that {A} was feeling better. Now {B} remembers every verse except the last "
     "one, and has been humming the start over and over all day and stopping at the same place. {A} is {B_his} "
     "{A_rel}, and {A_he} left so that {B} would have more to eat. I'd give back every bowl {A} saved for {B} to "
     "have {A} here tonight."),
    ("*", "fri Anokid", "THE MISSING ROWBOAT",
     "{A} left {camp} by boat in the night, and {B} followed {A}'s tracks this morning down to the water, where a "
     "rowboat was missing from the bank. For days {A} had been saying there must be somewhere across the water with "
     "more food than here. Whoever has rowed out that way before never came back to tell us what was there. {B} is "
     "still standing on the bank, so I'm taking food down, because {B_he} won't come up for it."),
    ("W", "Anokid", "KIA CROSSED OUT",
     "{A} deserted last night, and {B} found the duty roster pinned to {A}'s bunk with {A_his} own knife. The week "
     "the rations were cut, somebody wrote KIA next to {A}'s name on the FOB roster as a joke, because {A} had lost "
     "so much weight, and {A} laughed along with everybody. This morning KIA was crossed out and AWOL was written "
     "over it in {A}'s handwriting, neat and careful. {B} carried the roster to the sergeant with both hands "
     "shaking. The captain wants it logged as desertion, which means a patrol with orders to bring {A} back under "
     "arrest. I talked the captain into waiting two days, and I'm going to use them to find {A} first. Whoever wrote "
     "KIA can stand the next ten night watches, and I'll know if they skip one."),
    ("S", "Anokid", "HALF A HYMN ON BARK",
     "{A} left the village in the night, and all {A} left behind was half a hymn copied out in charcoal on a strip "
     "of bark and pinned to the blanket. For three evenings {A} had sat through prayer without singing, staring at "
     "the floor, and the Elders let it be, because grief takes people that way. {A} had been fasting as well, giving "
     "{A_his} fish to the children, and the fishermen said {A} moved like a person walking in a dream. {B} found the "
     "bark at dawn and read the first lines aloud to the empty mat, and {B_his} voice broke on the third. It is the "
     "traveller's hymn, the one we sing for people setting out on a long road. We should have asked {A} what was "
     "wrong instead of waiting to be told. Tomorrow I am asking the Elders for a boat to search the coast."),
    ("*", "Anokid", "EVERY JOB FINISHED",
     "{A} left {camp} during the night after finishing every job {A_he} had left half done. Yesterday {A} fixed the "
     "cart wheel that has stuck for a week, oiled the harness, patched the water barrel and sharpened all the "
     "kitchen knives, and {B} went to bed thinking {A} was finally feeling better. This morning {A}'s bunk was "
     "empty, and {B} went round the camp finding the finished jobs one after another until there was nothing left to "
     "find. {A} lost {A_his} closest friend to a fever and has hardly eaten since, and I put {A} back on full duties "
     "anyway because we needed the hands. I thought the work would help, and I was wrong."),
]

POOLS["gone.search"] = [
    ("*", "Anokid Bnokid", "ONE BOOT, LACES TIED",
     "{B} and I went back to {map0} at first light to search {site0}, the last place anybody saw {A}, and we found "
     "one of {A_his} boots. The laces were still done up in {A}'s double knot, so the boot didn't come off by "
     "itself; something pulled it off while {A} was wearing it. A long smear led away from it across the ground "
     "toward the back. {B} followed the smear with {B_his} knife out and found a dead Clicker at the end of it, its "
     "head split open with something heavy. {A} killed that thing with one boot on and got away from it, because "
     "there was no other body anywhere. {B} carried the boot home under {B_his} arm and set it beside {A}'s bunk "
     "next to its pair. {A} is out there somewhere with one bare foot, and every hour we sit in camp makes that "
     "worse."),
    ("*", "Anokid Bnokid", "SOMEONE FOUGHT BACKWARD",
     "Someone fought a long way backward at {site0}, and {B} and I spent today trying to work out whether it was "
     "{A}. There was a dead infected with a hatchet wound in the neck, then a few steps on another one, then a third "
     "against a wall, each further from where {A} was last seen than the one before. {A} carries a hatchet. So do "
     "half the people who scavenge out here, and {B} knows it. {B} followed the bodies like a path until they "
     "stopped at a drain grate too narrow for anyone to fit through, and there the trail ended. Whoever it was "
     "killed three of them and was still on their feet. I'm choosing to believe it was {A}, because the other choice "
     "is that it was somebody else and we learned nothing today."),
    ("*", "Anokid Bnokid", "SOMEBODY ELSE'S BLOOD",
     "We found blood at {site0} today, but it wasn't {A}'s. There was a handprint on a post, dried brown, and when "
     "{B} laid {B_his} own hand over it, the print was a full finger longer than {A}'s hand ever was. {B} let out a "
     "long breath and then covered {B_his} face, because it meant someone else had been hurt there and nobody was "
     "looking for them. We searched until dark and found nothing of {A}. I'm running out of reasons to keep coming "
     "back, and the only one left is that {B} won't stop."),
    ("*", "Anokid Bnokid", "WHAT {A} LEFT BEHIND",
     "We found {A_item} at {site0} today, so {A} was there after the raid, but {A} was gone. {B} and I went back at "
     "first light because that was the last place anybody saw {A}. Tucked out of sight there was a blanket laid on "
     "the ground, a water bottle half full, and {A_item}, lying on its side. The blanket was stiff along one edge "
     "with something dark, and the place smelled sour and wet. {B} picked up {A_item} and went through every corner "
     "fast, calling {A}'s name, until I made {B_him} stop because of the noise. {A} would never leave {A_item} "
     "behind, and nobody walks away from half a bottle of water when we're this short. Something made {A} get up and "
     "go in a hurry. I don't know if {A} walked away from that blanket or was dragged, and we couldn't find a single "
     "track to tell us."),
    ("*", "Anokid Bnokid", "HURT LEG, GOING UP HIGH",
     "{A} was still alive after the raid, because {A_he} left us a message at {site0}. Three of us went back today "
     "to search, and scratched into a board there, in {A}'s capitals, were the words HURT LEG, GOING UP HIGH. That's "
     "what we tell everyone to do when infected are close and you can't run: get above them and wait. We checked "
     "every roof, ladder and upper floor we could reach before dark, and found a smear of blood on one ladder rung "
     "and nothing else. {A} was scratching those words while we sat in camp arguing about whether it was worth the "
     "risk to go back. We're going back tomorrow with ropes and a longer ladder."),
    ("*", "sib Anokid Bnokid", "THE OLD SIGNAL",
     "{B} called for {A} at {site0} today with the signal the two of them made up as children in {A_from}, two "
     "clicks of the tongue and a low hum, and something clicked back. At first {B} had shouted {A}'s name, and when "
     "nothing answered, {B_he} switched to the old signal, because only {B_his} {A_rel} would know it. The answer "
     "came from somewhere close in the dark: two clicks, then more, faster, and coming nearer. It was a Clicker. "
     "They hunt by sound, and {B} had just told it exactly where we were standing. We ran with it right behind us, "
     "and I put my knife into its neck at the doorway. Back in camp {B} sat on the bunk making the hum under {B_his} "
     "breath, over and over, as if checking that it still belonged to the two of them. Next time we go back with "
     "more people and keep our mouths shut."),
    ("*", "par Anokid Bnokid", "{A}'S CAP",
     "We found {A}'s cap at {site0} today, still dented in the shape of {A_his} head, and that was all we found. {B} "
     "sat down on the ground with it in {B_his} lap and turned it round and round until the light went. {A} is "
     "{B_his} {A_rel}, and the cap is the first thing of {A}'s we've held in three days. I carried the lamp and "
     "{B}'s pack home, because {B} wouldn't let go of the cap with either hand. We go back with more people."),
    ("*", "chi Anokid Bnokid", "THE PACK CUT OPEN",
     "We found {A}'s pack at {site0} today, slit open and emptied, but no sign of {A}. {B} insisted on coming to "
     "{map0} with me, because {A} is {B_his} {A_rel} and nobody was going to keep {B} home. Someone had cut the pack "
     "along the bottom with a knife and taken the food and the water bottle, and left {A}'s spare socks lying in the "
     "dirt. Infected don't use knives, so a person did that, and recently, because the socks were still dry. {B} "
     "folded the socks, put them in {B_his} own pocket, and went through every corner in reach with the lamp. Either "
     "a stranger found the pack after {A} dropped it, or a stranger took it off {A}. I told {B} it was the first "
     "one, and I'm not sure I believe it myself."),
    ("*", "love Anokid Bnokid", "THE CUT BELT",
     "We found {A}'s belt at {site0} today, cut through, with the empty knife sheath still on it. {B} and I had been "
     "searching since first light, and it was lying out in the open where anyone would see it, so whoever cut it off "
     "either wanted it found or left in a hurry. The cut was clean, a blade, not teeth. Infected don't cut belts, so "
     "people were here, close enough to {A} to put a knife between {A} and {A_his} own belt. {B} held it in both "
     "hands and then buckled it round {B_his} own waist, over {B_his} own belt, and kept searching like that until "
     "dark. Tonight I heard {B} telling the empty half of their bunk that we're coming. I'm asking for six people "
     "tomorrow instead of two."),
    ("*", "fri Anokid Bnokid", "THE STRANGER BEHIND THE WALL",
     "{B} dug a stranger out from under a collapsed wall at {site0} today while we were searching for {A}, and the "
     "stranger had seen {A}. We heard tapping behind the bricks, slow and steady, and {B} tore into the rubble with "
     "bare hands, sure it was {A}. It was a scavenger from another camp, pinned by the legs for two days and nearly "
     "dead of thirst. Once we got some water into the stranger, we heard that on the first night someone had limped "
     "past the gap with a bandaged hand and a bow on their back, heading away from the river. {A} cut {A_his} hand "
     "open on the raid, and {A_he} had {A_his} bow with {A_him}. {B} asked for every detail three times over. Then "
     "{B} gave the stranger {B_his} own water and most of {B_his} food, and I let it happen even though we're short "
     "ourselves, because that stranger just gave us a direction."),
    ("W", "Anokid Bnokid", "A FRESH ARROW IN THE DOORFRAME",
     "There was a fresh Scar arrow in the doorframe at {site0} today, and that changes how we look for {A}. {B} and "
     "I went back at first light, because that is where {A} was last seen after the raid. The arrow had grey "
     "fletching and a notched shaft, and the wood round the head was still pale where it split, so it was shot in "
     "the last day or two at somebody running through that door. {B} pulled it out, counted the notches twice, and "
     "wrapped it in {B_his} sleeve to show the sergeant. If the Scars were chasing {A}, then {A} either got away or "
     "is with them now, and everybody here knows what they do to WLF they catch. I want a patrol and the dogs out "
     "there tomorrow, and if the sergeant says no, I'll go to Isaac myself."),
    ("S", "Anokid Bnokid", "THE ARROW UNDER THE PAINT",
     "The Wolves have been at {site0} since we lost {A} there, and {A} may have been just ahead of them. {B} and I "
     "went back at dawn to search, and on a wall we found the wolf's head they paint on everything, in red, so fresh "
     "it came off on {B}'s fingers. Under it were the prints of a lot of boots, all going out. Behind the wall {B} "
     "found one of our arrows stuck in a post, one that {A} fletches with gull feathers, and its point was turned "
     "away from the paint, along a path the Wolves had not taken. {A} left it there for us. {B} gave the danger "
     "whistle once, softly, and we went the way the arrow pointed until the light failed. Tonight the whole village "
     "prays for {A}, and tomorrow {B} and I follow that arrow again."),
    ("*", "Anokid Bnokid", "A GLOVE ON A NAIL",
     "The only thing {B} and I found at {site0} today was a glove, left hand, torn through the palm, hanging on a "
     "nail. {A} wears gloves like that, and so do half the people who scavenge out here. {B} turned it over looking "
     "for the burn mark {A} got from the stove, and the leather was too filthy to tell. So {B} can't stop hoping, "
     "and I can't make {B} stop, and we go back tomorrow."),
    ("*", "Anokid Bnokid", "SPORES ON THE STEPS",
     "We couldn't finish searching {site0} for {A} today, because the cellar there is full of spores. {B} and I had "
     "gone through everything above ground by noon and found {A}'s trail going down: drag marks in the dust and a "
     "bloody handprint on the cellar door. The air coming up the steps was thick and sweet, and in the lamplight it "
     "hung like flour. {B} tied a wet shirt over {B_his} mouth and nose and got four steps down before the coughing "
     "started, and I had to haul {B} back up by the belt. A wet shirt doesn't stop spores, and we don't have one gas "
     "mask in the whole camp. If {A} went down there days ago, there is nothing left to save. If {A} went through "
     "and out the other side, we are wasting time up here. I can't tell which, so tomorrow I'm trading for a mask, "
     "whatever it costs us."),
    ("*", "Anokid Bnokid", "THREE DAYS ALONE",
     "{B} came back today after three days alone at {map0} looking for {A}, and found nothing. Nobody knew {B} had "
     "gone until {Cook} noticed the empty place at breakfast, the morning after we came home without {A}, and by "
     "then {B_he} {B_was} long out of sight. Out there {B} slept in doorways, ate cold tins, searched {site0} twice "
     "and then every street between it and the edge of {map0}. Everything {B} found had belonged to somebody, and "
     "none of it to {A}. When {B} walked back in through the gate, both feet were blistered raw, and {Medic} spent "
     "an hour cleaning them while {B} fell asleep sitting up. Three days alone out there should have killed {B}. I "
     "should have gone along or stopped {B} from going, and I did neither. I'm leading the next search myself, in "
     "two days, and {B} stays in bed for both of them."),
    ("*", "Anokid Bnokid", "THREE NOTES IN A BROKEN PIPE",
     "{B} spent ten minutes at {site0} today chasing a whistle that turned out to be air moving through a broken "
     "pipe. It was three thin notes, over and over, the same three {A} uses to call the dogs, and there are no birds "
     "left in {map0} to make that sound. {B} climbed through the ruins toward it, calling softly, while I watched "
     "the street. At the top there was only a cracked pipe with a draught going through it. {B} sat down next to it "
     "and told me that finding nothing all day was easier than that. We have searched {site0} three times now. One "
     "more day, and then I have to tell {B} we stop."),
    ("*", "par Anokid Bnokid", "RAT BONES AND A BANDAGE",
     "Someone made a small fire at {site0} in the last two days, and {B} is sure it was {A}. The ashes were cold but "
     "fresh inside a ring of stones, and next to them lay the bones of two rats picked clean and a strip of bandage "
     "soaked brown. {A} was hurt in the leg on the raid, and the bandage was tied off with a double loop, the knot "
     "{A} taught {B} when {B} was small. {B} recognised it from three steps away. The tracks went from the fire out "
     "to the road, where too many other tracks crossed them to follow. So {A} was alive, hurt and eating rats out "
     "here while we were eating supper at home. I'm the one who said we couldn't wait any longer at the trucks."),
    ("*", "chi Anokid Bnokid", "THE RAFT CAME APART",
     "{A}'s trail from {site0} ended at the water today, at a raft that had come apart. {B} and I followed "
     "footprints and a drag mark from the place {A} was last seen down to the shore, where someone had lashed crates "
     "together with rope and pushed off. Broken slats and a loose end of the rope were floating a short way out. {B} "
     "waded in up to the chest to pull the rope in, and found it cut, not snapped. Then {B} stood in the water "
     "calling {A}'s name toward the far bank for an hour while I stood on the shore watching the buildings behind us "
     "in case the noise brought anything out. {B} kept telling me that {A} swims better than anyone in camp. I kept "
     "agreeing, because {A} is {B_his} {A_rel} and there was nothing else I could say."),
    ("*", "sib Anokid Bnokid", "THE WIRE AND THE FLARES",
     "{A} made a stand at {site0}, and {B} and I found the place today. There were two burned-out flares on the "
     "ground and a line of wire strung between two posts at ankle height, the trick {A} learned for tripping "
     "infected back in {A_from}. On the far side of the wire lay three dead infected, two with their heads caved in, "
     "and a board chewed through and soaked in blood. {B} walked the whole place with the lamp held low, and every "
     "track leading away was bare infected feet. There wasn't a single boot print. Either {A} went out over the "
     "roofs or didn't walk out at all, and {B} says the roofs. {B} sat down by the wire and held {B_his} head in "
     "both hands for a long time before we went home. I want to believe the roofs too, so tomorrow we climb every "
     "one of them."),
    ("*", "love Anokid Bnokid", "THE MUSIC BOX WAS STILL PLAYING",
     "Someone wound a music box at {site0} not long before we got there today, and the only person I can think of "
     "who would do that is {A}. {B} and I were searching through the afternoon when {B} stopped dead, because "
     "somewhere close a tune was playing, the old song {A} hums when {A_he} cook{A_s}. Then {B} ran toward it "
     "calling {A}'s name, loud enough that I had to grab {B_his} coat. It was a cracked music box lying in the "
     "rubble, still turning out its last few notes. Nobody stops to wind a music box out there unless it means "
     "something to them, and that song meant something to {A}. {B} searched every corner within shouting distance "
     "and {A} wasn't in any of them. I let {B} make that much noise in a place infected come back to, and we were "
     "lucky. Tomorrow we go again, and this time I do the calling, quietly."),
    ("*", "fri Anokid Bnokid", "TWO SETS OF PRINTS",
     "We found {A}'s footprints at {site0} today, and a bigger set following right behind them. {B} knelt in the "
     "dust and measured the small ones against {B_his} hand: {A}'s worn-down left heel, no question. The big prints "
     "followed so close that whoever made them was within arm's reach the whole way. Both sets went in through a "
     "doorway, and neither came out. I told {B} a person can leave by a window. {B} looked at me as if I had said "
     "something stupid, and I had."),
    ("*", "Anokid Bnokid", "CHALK ARROWS TO A LOCKED DOOR",
     "{A} left a trail of chalk arrows from {site0} into the streets of {map0}, and {B} and I followed it today "
     "until it stopped at a locked door. The first arrows were big and clear, the way {A} marks routes for the "
     "scouts, and every one after that was smaller and fainter, as if the chalk was running out or {A}'s hand was "
     "getting weaker. The last mark was a single dot on a doorstep. The door was barred from the inside. {B} knocked "
     "{A}'s knock, three and one, and nothing came back, not a voice, not a footstep. We couldn't break that door "
     "down without bringing every infected in the street, and there were only two of us. I made {B} walk away from "
     "it, and I could see {B} hating me all the way home. We go back tomorrow with four people and a crowbar."),
    ("*", "Anokid Bnokid", "THE DOG WOULD NOT GO IN",
     "We took a camp dog to {map0} today to help find {A}, and it would not go into {site0}. It had taken {A}'s "
     "scent from {A_his} blanket and pulled us straight there across half of {map0}, and then it stopped short, "
     "hackles up, and sat down shaking. {B} pulled on the lead and talked to it, and when that failed {B} tied it to "
     "a post and went in alone before I could stop {B_him}. Inside were four infected, asleep in a heap against the "
     "far wall, and {B} backed out one step at a time, barely breathing. {A}'s trail goes in there, and we can't "
     "follow it without waking them. {B} wants to go back with fire. I'm thinking about it, and I don't like that "
     "I'm thinking about it."),
    ("*", "Anokid Bnokid", "A MEAL FOR ONE",
     "Somebody laid out a meal for one at {site0} and ran before eating it, and I think it was {A}. {B} and I found "
     "a board across two crates with a tin plate, a spoon, a bottle of water with the cap still on, and a tin of "
     "beans opened the way {A} opens them, cut three-quarters round and bent back. {A} was carrying beans when we "
     "went out to the raid. {B} sat down on the crate in front of the plate and looked at the doorway, the way {A} "
     "must have, and said that whoever sat there saw something coming through it. The beans were untouched, and {A} "
     "would only leave food behind for one reason. We searched until dark and found no blood anywhere, and that's "
     "the best news we've had in three days."),
]

POOLS["gone.found.inf"] = [
    ("*", "sib Anokid Bnokid", "THE JAW IN THE GARAGE",
     "We found {A} today at the back of a garage near {site0}, out at {map0}, killed by Clickers. {A}'s jaw had been "
     "torn loose on one side, and {A_his} hands were still locked round a wrench, so {A} had fought with whatever "
     "was hanging on the wall. {B} knelt in the oil on the floor and pressed the jaw shut with both palms, very "
     "gently, and held it there for a long time. Then {B} wiped {B_his} hands on {B_his} trousers and said that was "
     "enough. We brought the wrench home with {A}. It's on the bench by the door now, and I'm not going to let "
     "anyone move it."),
    ("*", "sib Anokid Bnokid", "TWO CLICKERS AND A JACKET",
     "We found what was left of {A} today in a corner at {site0}, between two Clickers that stood facing the wall "
     "and rocking. {B} and I waited an hour in a doorway, barely breathing, until they drifted off down the "
     "corridor. Then {B} crawled in and took {A_item} and nothing else. {A} was still wearing the jacket {B} had "
     "stitched for {A_him}, and {B} wouldn't take it, even though it's a good jacket and we're short of warm "
     "clothes. I said so on the way back, and {B} hasn't spoken to me since. I shouldn't have said it, and tomorrow "
     "I'll tell {B} that."),
    ("*", "par Anokid Bnokid", "A RUNNER ON THE STAIRS",
     "We found {A} today in a room at the top of the stairs at {site0}, killed by Runners. One of them was still on "
     "the stairs when {B} came up, and {B} put a hatchet through its skull with one swing, and only then saw the "
     "strip of {A}'s coat caught in its teeth. {B} sat down on the landing as if {B_he} had been shot. The rest of "
     "{B_his} {A_rel} was in the room above. I sat on that landing with {B} until it got dark, and then we carried "
     "{A} down past the Runner together. I'm taking {B}'s watch tomorrow so {B_he} can sleep, and {B} said no, and "
     "I'm doing it anyway."),
    ("*", "chi Anokid Bnokid", "WHAT A STALKER LEAVES",
     "We found {A} today in a pantry at {site0}, out at {map0}, killed by a Stalker and pushed behind sacks of "
     "flour. Stalkers drag what they kill somewhere dark and come back to it later, and {B} knew that before we went "
     "in, and went in first anyway with the knife out. {A}'s face was gone from the cheekbones down. {B} wrapped "
     "{B_his} {A_rel} in the flour sacks, went out to the stairs and was sick, then came back and finished the "
     "wrapping without letting me help. I'm proud of {B}, and I'll say it to anyone who asks."),
    ("*", "love Anokid Bnokid", "LAID OUT ON THE BED",
     "We found {A} upstairs at {site0}, dead, laid out on a bed with {A_his} arms crossed. Somebody had done that "
     "after {A} died, maybe a scavenger passing through, but the Clickers came afterwards, and the sheet was stiff "
     "and brown when {B} pulled it back. {B} pulled it straight again and lay down on the bed beside {B_his} {A_rel} "
     "until the shaking stopped, while I stood at the door listening for clicks. It took twenty minutes. I'd like to "
     "think whoever crossed {A}'s arms stayed with {A_him} at the end, because we didn't."),
    ("*", "fri Anokid Bnokid", "TWENTY BLOCKS HOME",
     "We found {A} today at {site0}, out at {map0}, at the end of the trail {A} left crawling toward home. {A} had "
     "crawled twenty blocks with both legs torn open below the knee, leaving a smear of blood every few yards, and "
     "{B} followed it the whole way. The Clickers caught up with {A} against a radiator in the last building. {A}'s "
     "grip on {A_item} was so tight that {B} had to break two of {A_his} fingers to get it out. Twenty blocks with "
     "those legs, heading back to us. If anybody here ever says we don't look after our own, I'll walk them to that "
     "radiator myself."),
    ("*", "Anokid Bnokid", "SPORES IN THE STOREROOM",
     "We found {A} today in a storeroom at {site0}, dead among the tipped-over shelves, with the cordyceps already "
     "growing out of {A_his} chest. The air in there was thick with spores. {B} stood in the doorway with a wet "
     "cloth over {B_his} mouth and looked at {A} until the air made {B_him} dizzy, and then took one step back, and "
     "another. Carrying {A} home would have meant carrying the spores home with us, so I said we leave {A} there and "
     "nail the door shut. {B} held the boards while I hammered. That was my call, and {B} hasn't told me whether "
     "{B_he} hate{B_s} me for it."),
    ("*", "Anokid Bnokid", "WHAT THE BLOATER LEFT",
     "We found {A} today in the courtyard at {site0}, killed by a Bloater. {B} could see the whole fight from what "
     "was left: the railing torn out of the wall, a ring of burst spore sacs on the stones, {A}'s pack split open. "
     "{A} had been thrown against the wall hard enough to crack the plaster. {B} put a hand against the crack for a "
     "long time and then went to find a door we could carry {A} on. Everything in {A}'s pack was gone, so whatever "
     "{A} went back for, {A} never got it out of there. I'm keeping everyone away from {site0} for the next few "
     "days, until that Bloater moves on."),
    ("*", "sib Anokid Bnokid", "MARKS ON THE CLOSET DOOR",
     "We found {A} today in a closet at {site0}, where {A} had pulled the door shut, and the Runners had got through "
     "it anyway. There were scratches on the inside of the door at the height of a hand. {B} opened it slowly, "
     "because {B} had heard those marks described by other crews and knew what was behind them, and then looked only "
     "as long as it took to be sure it was {A}. I looked longer than that, and I wish I hadn't."),
    ("*", "par Anokid Bnokid", "BACK TO THE STOVE",
     "We found {A} today in a kitchen at {site0}, back against the stove and facing the door, with a length of pipe "
     "still in {A_his} hands. Three infected lay at {A_his} feet, two of them Clickers, and one was still twitching "
     "when we came in, so {B} finished it first. Whatever came through that door after them was too many for one "
     "person with a pipe. {B} wiped the pipe clean on {B_his} sleeve and brought it home, and it's leaning against "
     "{B_his} bunk tonight. If anybody asks, {B} tells them that {A} took more than a fair share down along the way, "
     "and I'm not about to argue."),
    ("*", "Anokid Bnokid", "THE SHAMBLER IN THE WALL",
     "We found {A} today at {site0}, or what a Shambler had left of {A}. It was standing in a gap in the wall like a "
     "swollen coat on a hook, and round its feet was a dark smear with {A_item} lying in it. A Shambler bursts when "
     "it dies and the cloud burns whatever it touches, so {B} backed out with both hands up, even though the thing "
     "never moved. We can't get close enough to bring {A} out until that Shambler is dead, and killing it up close "
     "would burn whoever does it. Tomorrow I'm going back with {B} and a bow to put it down from the far end of the "
     "yard."),
    ("*", "chi Anokid Bnokid", "LISTENING FOR A STEP",
     "We found {A} today sitting against a wall at {site0}, killed by Runners, with {A_his} head tilted as if "
     "listening for somebody coming. There were only a few bites on {A}, so it was over quickly. {B} sat down next "
     "to {B_his} {A_rel} and told {A_him} the camp news for an hour: who's on kitchen duty, whose boots got stolen, "
     "what the dogs did this week. I kept watch at the door, and I didn't hurry {B}, even when it started getting "
     "dark. That was the only thing I could give {B} at {map0} today."),
    ("*", "love Anokid Bnokid", "THE CAKE TIN",
     "We found {A} today in a back room at {site0}, killed by a Clicker, next to an old cake tin with its lid off. "
     "There were crumbs of something sweet in the corner of the tin, so {A} had been hungry enough to stop and eat "
     "in a building {A} knew wasn't safe. {B} could read the rest in the dust on the floor: the Clicker's tracks "
     "circling the tin, and {A}'s boot prints going round in the wrong direction. Before we left, {B} put the lid "
     "back on and brought the tin home with us, and it's on the shelf in the mess now. {A} had been giving half of "
     "{A_his} bowl to the kids all week because our raids kept coming home short. I knew about it and let it happen, "
     "and that is why {A} stopped to eat."),
    ("*", "fri Anokid Bnokid", "{A}'S MASK WAS OFF",
     "We found {A} today under a fallen shelf at {site0}, dead from the spores, with {A_his} mask knocked off. {B} "
     "tied a wet cloth over {B_his} face, went into the haze with {B_his} eyes streaming, dragged the shelf off and "
     "pulled {A} out by the armpits, already knowing. Outside, {B} coughed so hard that {B_he} threw up in the "
     "street. {Medic} told us tonight that with that much in the air it would have been quick, a few minutes, and "
     "that {A} was probably unconscious before the end. I don't know if that's true. I'm going to tell everyone it's "
     "true."),
    ("*", "Anokid Bnokid", "A TRAIL OF TINS",
     "We found {A} today at {site0}, at the end of a trail of tins. {A} had rolled them one by one along the floor "
     "to draw the Clickers away, and it worked for about the length of a hall. {B} found {A} where the tins ran out. "
     "The last one, a sealed tin of peaches, is in {B}'s pocket now. I told {B} to eat it, and {B} looked at me as "
     "if I had said something filthy. It's still sealed, and I'm not bringing it up again."),
    ("*", "sib Anokid Bnokid", "THE GATE ON THE SWITCHBACK",
     "We found {A} today on the road just past {site0}, out at {map0}, killed by infected while trying to get home. "
     "The gate there was hanging off one hinge with the bars bent apart. {A} lay a few steps up the road on {A_his} "
     "side, with one arm stretched toward camp and the other torn away at the shoulder. {B} lay down in the mud next "
     "to {B_his} {A_rel} and would not get up. At dark I sent two people out to bring {B} in, and they ended up "
     "lying down in the road beside {B_him} for a while too. I should have gone out myself instead of sending them."),
    ("*", "par Anokid Bnokid", "{A}'S HANDS ON THE COUNTER",
     "We found {A} today slumped over a shop counter at {site0}, killed by a Stalker that had come at {A_him} from "
     "the back room. {A}'s hands were flat on the wood, the way {B} had seen them on our kitchen table a thousand "
     "times. Under the glass of the till lay {A_item}, as if {A} had put it there to keep it safe. {B} took it out, "
     "shut the till drawer carefully, and walked out without looking back. I made {B} tea when we got home, and {B} "
     "didn't touch it. Tomorrow I'll sit with {B} through breakfast and make sure {B_he} eat{B_s} something."),
    ("*", "Anokid Bnokid", "A COAT LAID OVER {A}",
     "We found {A} today at {site0} under a coat that somebody had laid over {A_him} after the Runners were done. It "
     "wasn't ours, so it was a stranger, maybe even one of the {enemy}. {B} lifted the coat by the collar, saw what "
     "the Runners had done underneath and laid it back down. Then {B} said thank you out loud to the empty building, "
     "twice. We carried {A} home under that coat. Whoever you are, thank you from me too."),
    ("*", "chi Anokid Bnokid", "THE NURSERY",
     "We found {A} today in a room at {site0} that had been a nursery, under a mobile of paper stars still hanging "
     "from the ceiling. The walls were furred with pale growth, so {B} and I went in with our masks tight. {A} lay "
     "on the floor with {A_his} mask torn off, and the bites on {A_his} neck and arms were already going grey. {B} "
     "kept {B_his} mask on, took {A_item}, and started singing a lullaby {B_he} had not sung in twenty years. After "
     "the first line {B} stopped, because the rest wouldn't come. I know most of that song, and tonight I'm going to "
     "sing the rest of it to {B} until {B_he} fall{B_s} asleep."),
    ("*", "love Anokid Bnokid", "A HAND STILL ON THE LOCK",
     "We found {A} at {site0} today with {A_his} fingers still curled round the turn of a door lock. {A} had been "
     "trying to get through that door with the Runners right behind, and they caught {A} there. {B} opened the "
     "fingers one at a time, and the lock turned easily, as if it had never been stuck at all. {A} was one turn of "
     "the wrist from getting out, and I can't stop thinking about it."),
    ("*", "fri Anokid Bnokid", "FIVE NAILS IN THE FLOOR",
     "We found {A} today at the bottom of a stairwell at {site0}, killed by Clickers after {A_his} grip gave out on "
     "a rope. {A} had driven five nails into the floor above to tie it off and climbed out over the open stairwell, "
     "too high for the Clickers below to reach. The rope held, and the nails are still in the boards. From the skin "
     "torn off {A}'s palms, {A} hung there for hours before {A_his} hands gave out. {B} cut the rope down and "
     "carried {B_his} {A_rel} up the stairs carefully, the way you carry a sleeping child to bed. The noise of our "
     "raid that afternoon is what drew those Clickers into the building in the first place."),
    ("*", "Anokid Bnokid", "TWO FIRES BEHIND THE YARD",
     "We found {A} today in the yard at {site0}, dead beside a Runner with {A}'s knife still in its neck. The Runner "
     "had bitten {A} twice on the arm before {A} killed it, and {A} must have known what the bites meant, because "
     "{A} had sat down against the wall to wait instead of trying to walk home. There was growth on both bodies, and "
     "we couldn't carry {A} home without bringing the spores into camp. {B} burned the Runner first, out behind the "
     "yard, and then {A}, and stayed until both fires were out, feeding {A}'s fire with broken fence boards for four "
     "hours so it would burn all the way. I agreed to the burning before {B} had to ask, and it was the right call, "
     "and I hated every minute of it."),
    ("*", "sib Anokid Bnokid", "THE PATCHED BOOTS",
     "We found {A} today in the yard at {site0}, killed by Runners. {B} knew it was {A} from fifty paces away, by "
     "the boots with the patched toes that {B} had mended. {A} lay on {A_his} back with {A_his} eyes open, and {B} "
     "closed them with two fingers and kept the fingers there for a long time. I found {A}'s pack by the gate, "
     "already emptied by somebody else. That pack held two days of food, and now strangers are eating it."),
    ("*", "par Anokid Bnokid", "CLEAR, THEY SAID",
     "We found {A} today in a bathroom at {site0}, dead in the bath behind the shower curtain, which was the last "
     "thing {A} could put between {A_himself} and the Runners. The building had been called clear on our last sweep, "
     "and {A} went in on that word. It wasn't clear. {B} found a tripwire across the hallway, a string of cans "
     "spilled on the floor and {A_item}, before finding {A}. The tripwire was one of ours, set on that sweep and "
     "never taken down, and the noise of the cans brought the Runners straight to {A}. {B} cut the wire down with "
     "shaking hands and stuffed it into {B_his} pocket to show at the gate. Whoever called that building clear and "
     "left that wire up is going to answer to me tomorrow."),
    ("*", "fri Anokid Bnokid", "CAUGHT IN THE SPORE LIGHT",
     "We found {A} today at {site0}, caught high on a wall where the floor had fallen away, held there by the growth "
     "that had spread over {A_him}. The spores were thick in that room, so {B} and I went in with our masks taped at "
     "the edges. {B} couldn't reach {A} from below, so {B} climbed the rubble, cut the growth away with a knife and "
     "caught {B_his} {A_rel} on the way down. Afterwards {B} said that {A} was much lighter than {B} expected, and I "
     "think {B} meant that {A} had been there longer than either of us wanted to believe. We wrapped {A} in two "
     "blankets so none of the growth would touch our skin on the way home. When we started looking, we spent a whole "
     "morning in the building next door."),
    ("*", "Anokid Bnokid", "THREE THINGS TO CARRY",
     "We found {A} today at {site0}, out at {map0}, too torn apart by the infected to carry home. So {B} had to "
     "choose what to bring back instead. {B} took {A_item}, a lock of {A}'s hair cut with {B_his} knife, and {A}'s "
     "name, which {B} said out loud three times over the body so that it wouldn't stay behind out there. We'll paint "
     "the name on the wall in the mess tomorrow. The hair is in an envelope in my drawer, and I've told everybody "
     "the drawer belongs to {B} and to leave it alone."),
]

POOLS["gone.found.turned"] = [
    ("*", "sib Anokid Bnokid", "THE ANTIBIOTICS IN THE COAT",
     "{B} found {A} at {site0} today, four days after {A_he} went missing, and {A} had turned. Even from the far end "
     "of the hall {B} knew {A} by the patched coat and by the walk, left shoulder low, the way {A} had walked since "
     "{A_he} broke that collarbone in {A_from}. {B} said {A}'s name once, hoping, and when {A} came at {B_him} at a "
     "run, {B_he} swung the hatchet with both hands. Afterwards {B} took {A_item} out of the coat pocket, and under "
     "it were the two packets of antibiotics {A} had gone back for after the raid. {Medic} has them now, and there "
     "are three people in the infirmary who need them. {A} died bringing those home, and tonight I have to decide "
     "which of the three gets them."),
    ("*", "par Anokid Bnokid", "THE SHOES {A} RESOLED",
     "{B} found {A} at {site0} today, turned, and recognised {A_him} by the shoes before anything else. {A} had "
     "resoled them with strips of tyre rubber last year, and {B} used to laugh at how they squeaked. The thing "
     "wearing them had a swollen neck and one eye bright with fever, and when it heard {B}'s boots on the floor it "
     "turned its head toward the sound the same way {A} always did when someone came into a room. {B} used the pipe, "
     "because any louder way would have brought every infected in the street down on us, and {B_he} cried through "
     "the whole of it. On the way home {B} carried the shoes, tied together by the laces. I'm not going to rush {B} "
     "back onto the raids after this, whatever the camp needs."),
    ("*", "chi Anokid Bnokid", "ONLY A SCRAPE",
     "{B} put down {B_his} {A_rel} near {site0} today, and came away with a long scrape down the arm that {medic} "
     "swears is from nails and not teeth. We went back to {map0} because a scout had seen someone moving near "
     "{site0}, and it was {A}, crouched over a dead dog with the back of {A_his} neck veined with black. {A} looked "
     "up when {B} called and made a sound that was almost a word. {B} waited too long for the rest of the word, and "
     "{A} was on {B_him} before {B_he} got the knife up. {Medic} washed the scrape with alcohol until {B} shouted, "
     "and checks it every few hours. I'm choosing to believe {medic}, and I'm sleeping outside the infirmary door "
     "anyway."),
    ("*", "love Anokid Bnokid", "{B} SAID IT WAS ME",
     "{A} had turned into a Stalker, the kind that hides and waits, and {A_he} nearly took {B} with {A_him} at "
     "{site0} today. {A_He} {A_was} crouched in the shadow behind a door, still and watching, and when {B} saw "
     "{A_his} face {B_he} dropped the pipe. {B_He} stepped toward {A} with open hands and said, \"It's me.\" {A} "
     "jumped at {B_him} anyway, knocked {B_him} flat and went for the throat, and only the thick collar of {B_his} "
     "coat stopped the teeth. {B} pushed {A_his} head away with one forearm, found the pipe with the other hand and "
     "finished it there on the floor. {Medic} checked {B_his} neck twice tonight and found no break in the skin. I "
     "made {medic} check a third time while I held the lamp."),
    ("*", "fri Anokid Bnokid", "THE TUNE {A} USED TO HUM",
     "{B} put {A} down at {site0} today with the help of the tune {A} always hummed while fiddling with {A_item}. "
     "{A} had turned and was standing at the far end of a dark room, and {B} did not want to walk in after {A_him} "
     "blind. So {B} hummed the first lines from the doorway, the head turned, {A} came at the sound, and {B} was "
     "ready. I keep wondering if any part of {A} heard it. I hope not."),
    ("*", "Anokid Bnokid", "{B} WENT IN AND WE WAITED",
     "{A} had turned, and {B} put {A_him} down at {site0} this afternoon while the rest of us waited outside. We "
     "heard {A} before we saw anything, the rough breathing of a Runner standing still in the dark. {B} tied a cloth "
     "over {B_his} mouth and asked us to stay out, because {B_he} did not want anyone else to see {A} like that. It "
     "was quiet for a long time, then there was one scream and a crash, and then it was quiet again. {B} came out "
     "with a long bleeding scratch across {B_his} cheek from {A_his} nails, and {medic} cleaned it twice tonight and "
     "says there are no teeth marks. {B_He} went straight to the trough when we got home and washed {B_his} hands "
     "and face until the water ran clear. Nobody is going to ask {B} what happened in there, because I've told them "
     "not to."),
    ("*", "sib Anokid Bnokid", "THE BREATHING IN THE DARK",
     "{B} heard {A} before finding {A_him} at {site0} today: wet, rough breathing from the dark at the back of the "
     "room. When {B} lit the lantern, {A} was sitting in the corner with {A_his} mouth black and clotted and {A_his} "
     "eyes gone cloudy, lifting one hand slowly toward the light. {B} talked to {B_his} {A_rel} for a long minute "
     "and told {A_him} everything {B_he} had never said. Then {B} did what had to be done. I waited at the door "
     "because {B} asked me to, and I should have gone in anyway."),
    ("*", "par Anokid Bnokid", "WAITING FOR {A} TO KNOW {B}",
     "{B} found {A} at {site0} at the end of the search, already turned. The bite on {A_his} wrist was wrapped in a "
     "strip of {A_his} own shirt, so {A} must have been bitten soon after the raid at {map0} and crawled in there "
     "when the fever took hold. {A} was sitting against a wall, rocking. {B} set {A_item} on the floor between them, "
     "close enough for {A} to see it, and waited for any sign that {A} knew {B_him}. None came, and when {A} lunged "
     "I put {A_him} down with the bow, because {B} hadn't moved. {B} told everyone at supper that it was fine, four "
     "times. I'm sitting up tonight in case {B} stops saying it."),
    ("*", "chi Anokid Bnokid", "ONE WEEK",
     "{B} put down {B_his} own {A_rel} today at {site0}, one week after {A} went missing. We heard the scream before "
     "we found anything, thin and cracked, in a voice that had been {A_hers} a week ago. {A} was on the landing, "
     "bent double, gnawing at the doorframe until {A_his} mouth bled, and {A_he} turned and came the moment {B} "
     "stepped onto the stairs. {B} swung the pipe wrench before I could get the bow up. Afterwards {B_he} sat on the "
     "stairs with the wrench across {B_his} knees and would not let go of it, and {B_he} carried it all the way "
     "home. Tonight I asked {B} to put it down, and {B} said soon. A week ago {A} was eating breakfast next to me, "
     "and I'm the one who sent {A_him} out on that raid."),
    ("W", "Anokid Bnokid", "ONE ROUND AND THE TAGS",
     "{B} put {A} down at {site0} this morning with a single round to the back of the head, against standing orders. "
     "The orders say anything infected at a raid site is left where it is, but {A} still had {A_his} tags round "
     "{A_his} neck and the WLF armband on {A_his} sleeve, black with dried blood, and {B} could not walk away from "
     "that. {B} said sorry to {A} out loud before firing, loud enough for the whole patrol to hear. Then {B_he} cut "
     "the tags free with {B_his} knife and carried them home in {B_his} fist. The sergeant asked me tonight if I "
     "wanted it written up as wasted ammunition. I said no, and if anybody above the sergeant wants it written up, "
     "they can write me up instead."),
    ("S", "Anokid Bnokid", "THE PRAYER FOR THE UNCLEAN",
     "{B} found {A} at {site0} today, turned, and the cuts on {A_his} cheeks had split open along their old lines "
     "with grey growth coming out of them. {A} went back after the raid for the net of dried fish we had to leave "
     "behind, and by then the Wolves' shooting had drawn the infected to that place. There is a prayer the Elders "
     "teach for the unclean dead, and {B} began it as soon as {B_he} saw {A_his} face. {B_He} said it through the "
     "first strike of the machete and through the second, and {B_he} {B_was} still saying it after {A} had stopped "
     "moving. On the walk home {B} would not let anyone else carry the machete. I asked the Elders tonight whether "
     "{A}'s name may be spoken at the evening prayer, since {A} died unclean. They have not answered yet, and I will "
     "ask again in the morning."),
    ("*", "love Anokid Bnokid", "THE PROMISE ABOUT TURNING",
     "{B} kept {B_his} promise to {A} today at {site0}. A long time ago they had promised each other that if one of "
     "them turned, the other would be the one to end it and would not leave it to a stranger. {A} had been missing "
     "ten days. Something crawled out of a closet at {site0} on its hands, and on its left hand was the ring {B} "
     "bent out of a nail for {A} last year. {B} told the rest of us to stay back, waited until it came close, and "
     "kept the promise with the knife. On the walk home {B} told me about the promise, because {B_he} wanted someone "
     "to know it was {B}'s choice and nobody else's. I'm putting it in here so that the camp knows it too."),
    ("*", "Anokid Bnokid", "{B} SAID A PRAYER FIRST",
     "{B} found {A} on {A_his} knees at {site0} this morning, facing the wall with {A_his} head bowed, and for a "
     "moment {B} thought {A_he} {A_was} alive and praying. {B_He} took two steps forward and said {A}'s name. Then "
     "the body shuddered, the neck bent sideways further than a living neck can bend, and something dark dripped "
     "onto the floor in front of {A_him}. {B} stopped and said a short prayer of {B_his} own out loud, and then "
     "{B_he} did what had to be done with the pipe. I've known {B} for six years and never once heard {B_him} pray. "
     "I'm not going to ask about it."),
    ("*", "sib Anokid Bnokid", "{B} CARRIES THE HATCHET NOW",
     "{B} found {A} at {site0} this morning, turned, and knew {A_him} from across the room by the hatchet still "
     "hanging from {A_his} belt. {A} once traded a week of rations for that hatchet, and {B} never stopped being "
     "jealous of it. {A} came at {B} fast, the way Runners do, and {B} ducked and put {A_him} down with {B_his} own "
     "knife. Then {B} unbuckled the belt and took the hatchet, because there is no better blade in camp and leaving "
     "it there would have been a waste. {B} carries it now and sharpens it every night. I would have left it on "
     "{A_his} belt, and I'm glad {B} didn't ask me."),
    ("*", "par Anokid Bnokid", "THE LULLABY ON THE STAIRS",
     "{B} put {B_his} {A_rel} down at {site0} today, and {B_he} did it singing. {A} had turned and was shut in a "
     "room upstairs, throwing {A_himself} against the door. {B} wanted {A} to come out to a sound {A_he} knew, so "
     "{B} stood on the landing and sang the lullaby {A} used to sing over {B_his} bed in {A_from}. The door gave on "
     "the second verse, and {B} kept singing while {B_he} used the knife. When it was over {B} sat down and finished "
     "the song to the end, quietly, with {A}'s head in {B_his} lap. I heard all of it from the bottom of the stairs, "
     "and I didn't go up, because {B} had asked me not to."),
    ("*", "Anokid Bnokid", "{B} WENT IN ALONE",
     "{B} put {A} down at {site0} today with one blow of the hatchet, and the noise nearly got all of us killed. We "
     "were still in the street at {map0} checking doors when {B} heard {A} moving inside and went in alone, because "
     "{B_he} could not stand to wait another minute. {A} had turned and was lying at the bottom of the stairs, "
     "trying to get up, and {B} did it before {A_he} could. The crack rang through the empty building, and within a "
     "minute Clickers were answering from the next street, drawn by the sound. We ran, and we had to leave {A} lying "
     "there. {B} has not cried yet, and {B_he} {B_has} not let go of the hatchet either. I'm angry at {B} for going "
     "in alone, and angrier at myself, because I let {B} walk ahead of us."),
    ("*", "love Anokid Bnokid", "I DID IT FROM THE DOORWAY",
     "I put {A} down myself today at {site0}, from the doorway, while {A_he} {A_was} on top of {B}. {A} had turned "
     "and was sitting on the edge of a bed with a sheet round {A_his} shoulders, rocking, and {B} went in and sat "
     "down next to {A_him} with no weapon in {B_his} hand, because {B_he} wanted one last minute with {A_him}. "
     "Before the minute was up, {A} went for {B}. The teeth went into the sleeve of {B_his} coat and stopped at the "
     "lining, and by then I had an arrow on the string. {Medic} found a bruise the shape of a mouth on {B_his} "
     "forearm and no broken skin. {B} has not looked at me since we got home. I would do it again tomorrow."),
    ("*", "fri Anokid Bnokid", "IT SAID {B}'S NAME",
     "{B} swears that {A} said {B_his} name at {site0} today, right before {B_he} put {A_him} down. {A} had turned "
     "and was coming down the stairs at {B}, and {B} says a wet, broken shape of a word came out of {A_his} throat, "
     "and that the word was {B}. {B} stopped dead on the bottom step, which is the worst thing you can do with a "
     "Runner coming at you, and I had to drag {B_him} back by the collar so that {A} missed. Then {B} did it with "
     "the pipe. Afterwards {B} sat on the stairs for half an hour and asked me three times whether I heard it. I "
     "heard a wet noise and nothing more. I told {B} I heard the name too, and I'm going to keep telling {B} that."),
    ("*", "Anokid Bnokid", "{A} BOLTED THE DOOR",
     "{A} was bitten at {site0} after the raid and bolted {A_himself} into a small room there, so that {A_he} could "
     "not hurt anyone when {A_he} turned. On the door {A} had scratched one word with a nail: BITTEN. Two days later "
     "{B} found the door bulging and the bolt bent half out of the frame by the thing behind it, and {B} opened it a "
     "hand's width and swung the hatchet through the gap. I wish {A} had walked home and trusted us with it."),
    ("*", "sib Anokid Bnokid", "TWO DAYS ON A BITE",
     "{A} had turned by the time {B} found {A_him} at {site0} today, and the bite on {A_his} ankle was at least two "
     "days old. The bite happened when {A} went back for the bag {A_he} dropped after the raid. {A_He} wrapped the "
     "bite in a strip of curtain and kept walking on it, but away from home, and went down into the dark at {site0} "
     "so that we would never have to see it. {B} found the strip of curtain on the stairs first, black and stiff, "
     "and then {A} at the bottom, already a Runner, and {B} used the hatchet. Afterwards {B_he} took the boots off "
     "{B_his} {A_rel}, because {B_his} own had split at the sole and {A_his} were the better pair, and {A} would "
     "have told {B_him} to. Two days with that bite, and {A} chose a dark room over walking home and letting us see "
     "it. I want to know what we did to make hiding look better than telling us."),
    ("*", "chi Anokid Bnokid", "THE TILT OF THE HEAD",
     "{B} put down {B_his} {A_rel} today at {site0}, and {B_he} nearly died doing it. {A} had turned and was coming "
     "down the hall at a run when {A_he} stopped three paces from {B} and tilted {A_his} head to one side, exactly "
     "the way {A} used to as a child when {A_he} didn't understand something. {B} froze and lowered the knife, and "
     "in that second {A} was on {B_him}. They went down together, and {B} held {A} off with one arm and drove the "
     "knife up under {A_his} ribs with the other. When I got there {B} had blood all over {B_his} mouth and chin and "
     "could not say whose it was. {Medic} washed {B_his} face in the infirmary and found no bite, so the blood was "
     "{A}'s. {B} hesitated because of the way {A} tilted {A_his} head, and that one second nearly cost us two people "
     "instead of one."),
    ("*", "par Anokid Bnokid", "THE STONE AT THE SHED",
     "{B} put down {B_his} {A_rel} today at {site0}, and {B_he} did it so quietly that nothing else in the street "
     "woke up. {A} had turned into a Stalker and was standing still in the weeds near {site0}, face to a wall, "
     "waiting for a sound. {B} threw a stone at a shed on the far side to turn {A_his} head, walked up behind "
     "{A_him} over the soft dirt and used the knife. Then {B} sat beside the body until dark and refused water every "
     "time I offered it. We had to help {B} part of the way home, because {B_his} legs had gone stiff from sitting. "
     "{B} needs a few days off the raids, and I'm giving them, even though we can't spare anyone."),
    ("*", "love Anokid Bnokid", "THE TUNE FROM THE KITCHEN",
     "{B} put {A} down today at {site0}, four days after {A_he} went missing. {A} had turned and was standing at the "
     "top of the stairs, swaying the way Runners do when nothing is moving near them, with {A_his} face turned up to "
     "a hole in the roof. {B} asked me to stay at the bottom with the bow, because {B_he} wanted to do it "
     "{B_himself}. {B_He} hummed the tune they used to dance to in the kitchen after the dishes, so {A} would turn "
     "toward the sound and come to {B_him} and not to me. When {A} reached the landing, {B} put the knife in under "
     "the jaw and held {A_him} until {A_he} stopped moving. Later I asked {B} what the tune was called, and {B} said "
     "it was just something {A} made up. I stood at the bottom of those stairs with an arrow on the string and let "
     "{B} risk {B_his} life for that, and I'm still not sure it was a kindness."),
    ("*", "fri Anokid Bnokid", "THE DOG FOUND {A} IN AN HOUR",
     "The handler's dog found {A} at {site0} in less than an hour this morning, after so many days of us searching "
     "without it, and {A} had turned. The dog didn't bark at the door. It whined, lay down flat on its belly and put "
     "its nose between its paws, because it knew {A}'s smell and it knew the smell of the infected, and today they "
     "were the same. {B} handed me the lead and went in with the pipe, and came out a few minutes later with blood "
     "up to the elbow and {A_item} in {B_his} other hand. The dog ate when we got home, and I gave it my crust "
     "because it had earned more than any of us. We searched for three days before anybody thought of the dogs, and "
     "I was the one in charge of that search."),
    ("*", "Anokid Bnokid", "IN {B}'S OWN BLANKET",
     "{B} put {A} down at {site0} this morning and then wrapped {A_him} in {B_his} own blanket, though the blood "
     "soaked through it at once. It was the only blanket {B} had. {B_He} carried {A_him} out on {B_his} back one "
     "slow step at a time, because the floor was covered in broken glass and any noise would bring more of the "
     "infected out of the walls. {B} put {A_him} down only once, at the road, to get {B_his} breath back. Tonight "
     "{B} is sleeping under {B_his} coat, and tomorrow I'm going to trade for a blanket even if it costs me my "
     "boots."),
]

POOLS["gone.found.old"] = [
    ("*", "sib Anokid Bnokid", "NINE DAYS TO FIND {A}",
     "It took us nine days to find {A}, and by then {A} had been dead for most of them. A scout swore {A} had been "
     "seen heading north after the raid, so we searched the north streets for six days before anybody tried {site0}, "
     "which is to the south. {A} was sitting against the wall there with the growth coming out of {A_his} shoulders "
     "and into the plaster. {B} wore the good mask, but the strap snapped as {B_he} leaned in, so {B_he} held it on "
     "with one hand and cut {A_item} loose with the other. Now {B} is in the infirmary on a watch for spore "
     "sickness, and {medic} checks {B_his} eyes and temperature every four hours. {B_He} {B_is} angrier about the "
     "watch than about anything else, and this afternoon {B_he} asked me for something to read. I sent us north for "
     "six days on the word of one scout, and I never asked how sure that scout was."),
    ("*", "par Anokid Bnokid", "THE BOOT WITH THE RED LACES",
     "{B} found {A} under a mound of pale growth at {site0} today, and the only part still showing was one boot with "
     "red laces. A month ago {B} had swapped those laces in for {A}, so there was no doubt. The growth sheds spores "
     "if anyone touches it, so we could not dig {A} out or carry {A_him} home. {B} knelt ten paces away, said "
     "goodbye to {B_his} {A_rel} and walked out. I'm the one who told {B} we had to leave {A} there."),
    ("*", "chi Anokid Bnokid", "TWELVE DAYS",
     "We found {A} today on the floor of a room at {site0}, twelve days after {A} went missing. The cordyceps had "
     "grown out of {A} into the floorboards, so we couldn't tell where {A} ended and the floor began. {B} cut a lock "
     "of hair from the part that was still free, then sat in the empty room for an hour with {B_his} mask on while "
     "the spores settled. We spent those twelve days looking in the wrong places, and starting on the east side was "
     "my idea. Nobody has blamed me for it yet, which is worse."),
    ("*", "love Anokid Bnokid", "{A} WOULD HAVE HATED THE COLOUR",
     "{B} and I found {A} today at {site0}, five days after {A_he} went missing, and a pale bloom of fungus the size "
     "of a plate had opened out of {A_his} chest. {A} must have been bitten on the way back for the water filter "
     "{A_he} dropped, and the infected crawl into corners near the end, so that is where we found {A_him}, folded "
     "into the angle of two walls. {B} knelt in front of {A_him} with the mask pressed tight and tears running down "
     "inside the glass, and said {A} would have hated the colour, because {A} complained about anything grey or "
     "beige. Then {B} cut {A_item} free of the roots and walked out without turning round. At supper {B} told the "
     "joke about the colour again and laughed until it turned into crying, and {cook} took {B_his} bowl away before "
     "it went on the floor. That water filter is the reason {A} went back, and I'm the one who told the crew we "
     "couldn't do without it."),
    ("*", "fri Anokid Bnokid", "ONE TOUCH AND A CLOUD",
     "{B} found {A} at {site0} this morning, and now {B} is on a ten-day watch for spore sickness. {A} had been dead "
     "for days and was half grown into the floor, and when {B} put a hand on {A_his} shoulder to turn {A_him} over, "
     "the whole upper body let out a cloud of spores thick enough to turn the lamplight orange. {B} had only a cloth "
     "over {B_his} face. {B_He} stumbled out coughing and kept coughing most of the way home. {Medic} has put {B} in "
     "the storeroom on {B_his} own, checks {B_his} eyes morning and night, and leaves the food at the door. {B} "
     "wanted to touch {A} once because they had been friends since before the outbreak, and that is the only reason "
     "{B_he} took the risk. The one good mask was on my face, because I went in first, and I didn't think to hand it "
     "back."),
    ("*", "Anokid Bnokid", "THE DOOR WE LEFT SHUT",
     "We found {A} at {site0}, but we could not bring {A_him} home, because {A} is behind a door sealed shut with "
     "grey threads as thick as rope. Through the glass in the door {B} could see {A} sitting against the far wall "
     "with {A_his} arms folded and a pale veil of growth over the face. Opening that door would have filled the "
     "building with spores, and we had two masks for six people. {B} put a gloved hand flat on the glass and spoke "
     "to {A} for a while, too quietly for the rest of us to hear, and then stepped back and nodded. I wrote down "
     "which door it is in the raid book, so nobody from our camp opens it by mistake. Tonight I have to tell the "
     "camp why there is no body to bury."),
    ("*", "sib Anokid Bnokid", "THE STALK IN THE WINDOW",
     "We found {A} at {site0} today, eleven days after {A_he} went missing, crouched under a broken window with a "
     "single stalk of fungus growing out of {A_his} back and up through the glass toward the light. The roots had "
     "spread across the floor around {A_him} in a neat pattern, like the veins on a leaf. {B} stood looking at it "
     "for a long time and then went outside and was sick in the weeds. On the way home {B_he} said the worst part "
     "was that it was beautiful. {A} had gone back to {site0} for a sack of seed potatoes we left behind in the "
     "hurry to get out, because without them there would be nothing to plant. I was the one hurrying everyone out of "
     "there."),
    ("*", "par Anokid Bnokid", "THREE MARKS ON THE DOORFRAME",
     "We found {A} today at {site0}, days after {A_he} went missing, and the cordyceps had already grown out of "
     "{A_him} and into the wall. {A_His} ankle was broken and splinted with a chair leg, so {A_he} could not walk "
     "out, and {A_he} had crawled into the darkest room in the building to hide from the infected that the shooting "
     "had drawn in. That room was thick with spores, and {A} had no mask. Scratched into the doorframe with a nail "
     "were three marks, one for each day {A} was still alive in there. We had one mask with filters between us, and "
     "{B} took it because {A} was {B_his} {A_rel}. {B_He} went in, cut {A_item} out of the pale growth with a knife "
     "and carried it out at arm's length until we had washed it in the trough. Early in the search we went down the "
     "street right outside that building, and I turned us back at noon because I wanted everyone home before dark. I "
     "made that call while {A} was still alive in there."),
    ("*", "love Anokid Bnokid", "THE RING UNDER THE FUR",
     "We found {A} today at the top of the stairs at {site0}, gone to the cordyceps after days lying there. The "
     "growth had spread down the banister in a long white fringe, and {B} followed it up step by step, knowing what "
     "was at the top. {A}'s hair was tangled in it, and {B} could see {A}'s ring still shining on {A_his} finger "
     "under the growth. {B} left it there. When I asked why, {B} said you don't take a ring off somebody who is "
     "still wearing it. We couldn't carry {A} down without breaking what was left, so we said the words on the "
     "stairs and boarded up the door at the bottom. I thought about what {B} said all evening and couldn't argue "
     "with it, so the ring stays, and tomorrow I'm telling everyone to stay away from {site0} so nobody goes back "
     "for it."),
    ("*", "fri Anokid Bnokid", "FOOTPRINTS IN THE MOULD",
     "We found {A} at {site0} two weeks after {A_he} went missing, and {A_he} had walked in there on {A_his} own "
     "feet. {B} found the footprints first, a line of them pressed into the pale mould on the stairs, the left heel "
     "dragging in every one because {A} hurt that leg the day {A_he} disappeared. The prints led up to a door, and "
     "behind it, in the corner, was {A}, rooted to the floor and grown over. On the way home {B} said the footprints "
     "were the only part of it that still looked like {B_his} {A_rel}. The mould only takes a print while it is "
     "fresh, so {A} was still walking around in there after we had already gone back to the raids. I called the "
     "search off after three days because we needed every pair of hands out on the raids, and I told {B} so to "
     "{B_his} face. I still think we needed them, and I hate that I still think it."),
    ("*", "Anokid Bnokid", "THE BOOTS WERE EMPTY",
     "We found {A} today at {site0}, so long gone to the cordyceps that there was almost nothing left to bring home. "
     "{A}'s boots stood upright in the corner with pale threads growing out of them, and {A_his} coat hung on a hook "
     "above them, stained through. The rest of {A} had grown into the wall and was a dark stain spread across the "
     "plaster. {B} picked up the boots, held them against {B_his} chest and would not put them down for the whole "
     "walk home. Boots are what we have to bury. I've told everyone there will be no jokes about it, and so far "
     "there haven't been any."),
    ("*", "chi Anokid Bnokid", "GARDEN IN THE ATTIC",
     "We found {A} today in an attic at {site0}, days dead, with grey fungus growing up out of the floorboards and "
     "out of {A}. {B} saw it from the hatch and didn't climb the last rung, because the spores were thick in there. "
     "For an hour {B} stayed on the ladder with {B_his} head and shoulders through the hatch, talking to {B_his} "
     "{A_rel} until the lamp oil ran out. We had to leave {A} there. I'll be the one to tell the others tomorrow, so "
     "{B} doesn't have to."),
    ("*", "sib Anokid Bnokid", "ONE BISCUIT ACROSS THE FLOOR",
     "{B} found {A} today, sitting under a window at {site0}, dead for days and grown over with fungus from the head "
     "down. When they were kids in {A_from}, {A} and {B} used to hide under a window like that with a tin of stolen "
     "biscuits whenever the grown-ups were fighting, so {B} knew it was {A} before seeing the face. The spores were "
     "too thick for {B} to get close, even in the mask. {B} had saved the biscuit from {B_his} morning ration for "
     "the search, and {B_he} knelt and slid it across the floor until it stopped against {A_his} boot. Then {B} came "
     "out and threw up in the street. {B_He} went hungry all day to give {A} that biscuit, so tonight I gave {B} "
     "mine."),
    ("*", "par Anokid Bnokid", "THE MASK THAT CAME TOO LATE",
     "{B} had saved for a year to trade for a real mask with filters, and it was for {A}, who went out on raids with "
     "a wet rag tied over {A_his} face. Before the raid {B} finally got it from a trader and meant to give it to {A} "
     "afterwards, and that is the raid {A} did not come home from. Today we found {A} at {site0}. The spores in "
     "there were thick enough to see in the lamplight, and a rag does nothing against them. {A_He} had been dead for "
     "days, and the growth had rooted {A_him} to the floor so firmly that there was nothing left to carry home. {B} "
     "wore the new mask to go in and stand next to {A_him}, and when {B_he} came out {B_he} took it off and held it "
     "in both hands for a long time. It's on the shelf above {B_his} bunk now, and {B} says the next person who "
     "needs it can have it. A month of {B_his} tobacco and two weeks of evening bread went into that mask. I told "
     "{B} the mask could wait until after the raid, because I wanted the filters checked first, and {A} went out "
     "with the rag."),
    ("*", "Anokid Bnokid", "THE WALL THAT BREATHES",
     "We found {A} today at {site0}, grown into the wall behind a coat of grey bloom, and the wall breathes. Every "
     "few seconds a fine haze of spores comes off it, slow and soft, and in the middle of it is the shape of {A}'s "
     "head and shoulders. {B} stood in the doorway in a mask and counted ten of those breaths before {B_he} could "
     "speak, and then {B_he} said that {A} will go on doing that for years. There is no way to cut a body out of a "
     "wall without filling the street with spores, so we left {A} where {A_he} {A_is}. On the walk home I caught "
     "myself thinking that this is not the worst way to end up. I'm writing it down because I'm ashamed of how "
     "relieved I was not to have to carry {A} home."),
]

POOLS["gone.found.enemy"] = [
    # ---- W: our clan is the WLF, the enemy is the Scars
    ("W", "sib Anokid Bnokid", "{B} CUT {A} DOWN FROM THE SIGN",
     "We found {A} at {site0}, out at {map0}, hanging by the ankles from the sign out front. The Scars had opened "
     "{A_him} from throat to belt, the way they do to the Wolves they catch. {B} cut the rope and caught {B_his} "
     "{A_rel} before {A_he} hit the ground, and told me afterwards that {A} weighed almost nothing. We had just laid "
     "{A} on the grass when the whistling started in the hedges behind us, so we lifted {A} between us and ran for "
     "the truck, and two arrows hit the tailgate as we pulled away. Since we got back {B} has asked for water twice "
     "and has not spoken otherwise. Nobody from this crew goes near that sign tomorrow without a full squad behind "
     "them."),
    ("W", "par Anokid Bnokid", "FOUR ARROWS",
     "We found {A} nailed to the door of {site0} with four Scar arrows. {B} pulled the shafts out one at a time and "
     "laid them in the dirt in a row. The last one had gone through the WLF patch on {A}'s shoulder, and from the "
     "angle somebody put it there after {A} was already dead, for us to find. I'd like five minutes alone with "
     "whoever thought that was funny."),
    ("W", "chi Anokid Bnokid", "THE WHISTLE FROM THE TREES",
     "We found {A} at {site0} today, tied to a table and dead, and the Scars who did it were still close enough to "
     "whistle at us. Two short notes and one long came out of the dark beyond the building while {B} was cutting the "
     "ropes. {B} didn't reach for {B_his} rifle. Instead, {B} picked up {B_his} {A_rel} in both arms and walked the "
     "whole length of the street back to the truck under their eyes, and nobody fired. I walked behind {B} with my "
     "rifle up the whole way, and it took everything I had not to shoot into those trees. If I had, we would be "
     "burying two people tomorrow instead of one."),
    ("W", "love Anokid Bnokid", "THE DOG TAG BETWEEN THE TEETH",
     "We found {A} in a loading bay near {site0}, gutted by the Scars, with {A_his} WLF dog tag pushed between "
     "{A_his} teeth. That is how the Scars mark a Wolf they have caught, and they had left the bay door open so we "
     "would see it from the street. {B} took the tag out, wiped it clean on {B_his} sleeve and hung it round {B_his} "
     "own neck beside {B_his} own tag. Then the two of us rolled {A} into a tarp and carried {A_him} out between us, "
     "because the truck couldn't get into the bay. The blood on the floor was still tacky, which means it happened "
     "last night and not on the first night. One more day of looking in the right place and {A} would be in the "
     "infirmary now, and I'm the one who chose where we looked."),
    ("W", "fri Anokid Bnokid", "THREE ON ONE ROPE",
     "We found {A} at {site0} today, hanged by the Scars on one rope with two other Wolves from another crew. The "
     "Scars had cut the faces off the other two but not {A}'s, and {A} was still wearing the boots {B} once traded a "
     "rifle sling for. {B} cut {A} down first and then the two strangers, because nobody was going to leave them "
     "hanging there, and carried all three out to the truck one at a time. On the radio {B} gave the report twice in "
     "exactly the same words, like reading it off a card. Isaac wants the other two named, and I have no idea how we "
     "do that without faces. Their crew is out there somewhere looking for them right now, the same way we were "
     "looking for {A}."),
    ("W", "Anokid Bnokid", "A KNIFE IN THE FLAG",
     "We found {A} at {site0} today under a WLF flag that the Scars had pinned to the wall above {A_him} with one of "
     "their knives. {A} was a long way from the road, so {A_he} had been chased there, and there were three Scar "
     "arrows in {A_his} back. Three dead Scars lay in the rubble between {A} and the street, and {A}'s knife was "
     "still in the last of them. {B} pulled the Scar knife out of the wall, folded the flag, and put it under {A}'s "
     "head in the back of the truck. On the drive home {B} pulled the arrows out one by one and dropped them over "
     "the side, because {B_he} didn't want {A} carried through the gate with Scar arrows in {A_him}. Isaac will log "
     "it as three for one. I don't want three for one, I want {A} back in {A_his} bunk, and nobody in this FOB can "
     "give me that."),
    ("W", "sib Anokid Bnokid", "WHAT THE HAMMER LEAVES",
     "We found {A} at {site0} this afternoon, killed by a Scar hammer to the side of the head. The left side of "
     "{A}'s skull was caved in, one eye open and one shut, and from the rope burns on {A_his} wrists the Scars had "
     "kept {A_him} tied up for a while before they did it. {B} turned {B_his} {A_rel} over, straightened {A_his} "
     "collar and said, \"You still owe me a rifle, you stupid bastard,\" and then started laughing and couldn't stop. "
     "I let {B} laugh until it turned into something else, and then I held {B_him} up while we waited for the truck. "
     "Those rope burns mean {A} was alive and tied up while we were searching the next street over. We were that "
     "fucking close."),
    ("W", "love Anokid Bnokid", "THE SCARS HAD BEEN KIND",
     "We found {A} at {site0} today, killed by a single Scar arrow and laid out by the Scars with {A_his} hands "
     "crossed, the way they lay out their own dead. {B} stood at the edge of the room shaking with anger at that "
     "kindness, because it meant they had stood over {A} after killing {A_him} and decided to be gentle. Then {B} "
     "lifted {A} down, spat on the floor where they had laid {A_him}, and put the arrow in {B_his} pocket. It's "
     "still there tonight, and {B} keeps touching it through the cloth. At supper {B} ate two spoons of soup and "
     "then pushed the bowl across to the kids, and nobody tried to stop {B_him}. I don't understand the kindness "
     "either, and I'd rather they had been cruel, because then at least I would know what to feel."),
    ("W", "chi Anokid Bnokid", "THE COLLAR OF A COAT",
     "We found {A} today behind {site0}, gutted by the Scars and left on the ground under {A_his} own coat, which "
     "they had hung on the fence post above {A_him}. {B} recognised the collar from fifty yards away, because {B_he} "
     "had sewn it back on for {A} the week before. The gate beside the post had been left open, and {B} wanted to "
     "run straight through it. I held {B} back for a full minute while two of ours checked the yard, because an open "
     "gate next to a body is how the Scars catch the next one of us. Then {B} cut the coat down, wrapped {A} in it "
     "and carried {B_his} {A_rel} out without letting anyone help. Holding {B} at that gate was the right call, and "
     "{B} still hasn't forgiven me for it."),
    ("W", "Anokid Bnokid", "THE HOWL ON THE RADIO",
     "{B} radioed in from {site0} this morning to say {A} was found, hanged and gutted by the Scars, and I was the "
     "one on the desk at the FOB. It came the way we give a supply count, flat and short, and {B} never once said "
     "{A}'s name. I didn't know what to say back, so I carried the handset out to the kennels and held it up while "
     "the handler set the dogs off, the long howl we give when one of ours comes home dead. {B} stayed on the line "
     "until the howling stopped, said thank you, and went to cut the rope. When the truck came in, {B} was sitting "
     "in the back with {A} across {B_his} knees and wouldn't hand {A_him} down to anyone but me. I've logged the "
     "call as a courtesy call, because the book has no other line for it."),
    # ---- S: our clan is Seraphite, the enemy is the Wolves
    ("S", "sib Anokid Bnokid", "SCAR PAINTED ON A SIGNPOST",
     "We found {A} tied to a signpost on the road past {site0}, with a board hung round {A_his} neck that said SCAR "
     "in red paint. The Wolves had let their dogs at {A_him} while {A_he} {A_was} still tied there, and {A_his} legs "
     "were bitten to the bone below the knees. {B} cut the cord and knelt in the road saying the prayer for the "
     "dying over {B_his} {A_rel}, though it was far too late for it, and the whole time a Wolf rifle was somewhere "
     "in the ruins above us. We had heard it fire once that morning. It never fired at {B}, and we don't know why. I "
     "spent the whole prayer looking up at the windows instead of bowing my head, and tomorrow I'm going to ask the "
     "Elders whether that was a sin."),
    ("S", "par Anokid Bnokid", "SHOT IN THE BACK, FACING HOME",
     "We found {A} on the road home from {site0}, shot in the back three times by the Wolves. {A} had fallen face "
     "down and then crawled a few yards toward the island before {A_he} died. {B} turned {B_his} {A_rel} over and "
     "closed {A_his} eyes. The whistle, the prayer cord and the knife were all still on {A_him}, and {A_his} pack "
     "still held the dried fish {A} had brought out of the raid. So the Wolves did not do it for food or for "
     "anything {A} carried, only to kill one of us walking home alone. The Elders will ask for a reason tomorrow, "
     "and I have none to give them. I was the one who let {A} walk back alone, because {A} was faster than the rest "
     "of us."),
    ("S", "chi Anokid Bnokid", "DOG BITES AND A WOLF MASK",
     "We found {A} in the yard at {site0} this morning, killed by Wolf dogs, with a Wolf gas mask laid over {A_his} "
     "face as a joke. The dogs had torn {A_his} throat and both forearms, and {A} had fought them off with nothing "
     "but {A_his} arms, because {A_his} knife was lying ten feet away. {B} pulled the mask off and threw it into the "
     "ditch. Then {B} knelt and said every prayer for the dead {B_he} knew, got the order wrong, and made "
     "{B_himself} start again from the beginning. I knelt next to {B} and said the responses all the way through, "
     "twice. The Elders will ask me which Wolf crew brings dogs to {site0}, and I want to have an answer before they "
     "do."),
    ("S", "love Anokid Bnokid", "THE BOWSTRING STILL TIGHT",
     "We found {A} at {site0} today, shot dead by the Wolves before {A_he} could loose a single arrow. {A}'s bow lay "
     "beside {A_him} with the string still tight and an arrow on it. From the angle of the wound the shot came from "
     "above, so a Wolf had been waiting somewhere high while {A} came through alone. {B} and I walked under those "
     "same windows early in the search. Today {B} unstrung the bow, wound the string around {B_his} wrist and "
     "carried {A} out to the boats wrapped in {B_his} own cloak, praying under {B_his} breath the whole way. The "
     "Elders will decide tomorrow what we do about the Wolves. I was looking at the ground for tracks the whole time "
     "we were there, and I never once looked up."),
    ("S", "fri Anokid Bnokid", "LOCKED AT THE WRISTS",
     "{B} found {A} at {site0} this morning, dead beside a Wolf {A} had killed with {A_his} bare hands, the two of "
     "them still gripping each other by the wrists. {A} had gone back there alone, and the Wolf must have been alone "
     "too, because nobody else came for either body. The Wolf's knife was in {A}'s side up to the handle. It took "
     "{B} a long time to open {A}'s fingers one at a time, and {B_he} kept apologising to {A} while doing it. Then "
     "{B} dragged the Wolf aside, laid {B_his} {A_rel} out straight, and refused at first to pray for the Wolf, then "
     "knelt and prayed for both of them. We carried {A} home between us on a door. I'm angry at {B} for that second "
     "prayer, and I know I'm wrong to be."),
    ("S", "Anokid Bnokid", "ON THE CAUSEWAY ROAD",
     "We found {A} on the causeway road this morning, dead, with a Wolf patch pinned to {A_his} chest and the scars "
     "cut out of {A_his} cheeks. The Wolves take those cheeks as trophies, and they left {A} on the road where the "
     "village would be sure to find {A_him}. {B} stood over {B_his} {A_rel} for a long time, then took off {B_his} "
     "cloak and laid it over {A}'s face before anyone else could see it. On the way home {B} walked beside the cart "
     "with one hand on the cloak and prayed to the Prophet in a whisper. {A} was a mile from home, and the blood "
     "under {A_him} was still wet at the edges, so it had happened in the night. We searched the causeway last, and "
     "if we had searched it first, we might have found {A} still breathing."),
    ("S", "sib Anokid Bnokid", "THE WOLVES' ROPE",
     "We found {A} at {site0} today, where the Wolves had hanged {A_him} with a rope and a stool. We had gone back "
     "to {map0} again because {B} would not stop looking. The stool was kicked over, and there were dog tracks in "
     "the blood under {A}'s feet, so the Wolves had brought their dogs and let them at {A_him} while {A_he} hung "
     "there. {A}'s boots were gone, and {A_his} feet were torn where the dogs had jumped for them. {B} cut {A} down "
     "and carried {B_his} {A_rel} the whole way back to the boats on {B_his} back, singing a hymn under {B_his} "
     "breath because, {B} said, the singing was the only thing keeping {B_his} legs moving. Tonight the Elders asked "
     "how long {A} took to die. {B} answered before I could stop {B_him}, and I wish the Elders had never asked."),
    ("S", "love Anokid Bnokid", "A WOLF'S COAT ON {A}",
     "We found {A} at {site0} today, shot by the Wolves and then dressed in one of their grey coats, buttoned wrong "
     "and sat at a table with a spoon in {A_his} hand. The coat was there to mock us, so that whoever came looking "
     "would see one of ours dressed as one of them. {B} took the coat off, burned it in the stove in the corner, and "
     "washed {A}'s face and hands with water from {B_his} own flask before letting anyone else come near. That flask "
     "was all the water {B} had for the walk home. I gave {B} half of mine on the road, and I would give the rest "
     "without being asked."),
    ("S", "Anokid Bnokid", "{A} WAS NOT FINISHED",
     "We found {A} at {site0} this afternoon, half hanged by the Wolves and dead a few feet from the door. Something "
     "had driven the Wolves off before they finished, the infected or their own nerves, and the rope was slack "
     "enough for {A} to work free. {A} lived for a while after that. There were scrape marks along the wall where "
     "{A} had dragged {A_himself} toward the door with the noose still round {A_his} neck. {B} sat down where the "
     "marks ended and wouldn't move until I pulled {B_him} up by the arm. We buried {A} at dusk with the Elders' "
     "words. Afterwards {B} asked me whether the Wolves are afraid of anything, and I said the Clickers, because "
     "that was the only honest answer I had."),
]

POOLS["gone.found.fall"] = [
    ("*", "sib Anokid Bnokid", "THE ROTTEN FLOOR",
     "We found {A} today in the room under the rotten floor at {site0}, where {A} had lain alive for most of a night "
     "with a broken back after the boards gave way. {B} found {A} face up on the rubble with the hole above {A_him}. "
     "From the scratch marks in the dust around {A_his} hands, {A} had tried for hours to drag {A_himself} toward "
     "the door and moved about an arm's length. {A}'s fingernails were broken off from it. {B} read the whole night "
     "in those marks and told me all of it on the walk back, because {B} had to tell somebody, and twice {B_he} had "
     "to stop and sit down on the kerb before {B_he} could go on. We had stopped searching at dark the night before, "
     "two streets away. I'm not writing down the rest of what {B} told me."),
    ("*", "par Anokid Bnokid", "CHEST-DEEP IN THE BASEMENT",
     "We found {A} in a flooded basement near {site0}, drowned under a fallen beam. {A} had gone through the rotten "
     "floor above, and the beam came down after {A_him} and pinned {A_his} legs in water that was chest-deep and "
     "black. {B} went down on a rope while three of us held the other end, and found {A} under the stairs with both "
     "hands still pushing up against the beam. It took {B} two hours to saw through the beam underwater and float "
     "{A} out. {B} came up shaking so badly that it took three of us to pull {B_his} hands off {A}'s coat. On the "
     "first day of the search I sent {B} down there alone with a lamp for five minutes, when I should have sent two "
     "people for an hour."),
    ("*", "chi Anokid Bnokid", "UNDER THE CAR",
     "We found {A} today in a garage near {site0}, pinned across the chest by a car that had come off its jack. From "
     "the scratches on the concrete and the bent jack handle, {A} had spent hours trying to lever {A_himself} out. "
     "{A}'s pack was full of tools from the workbench, so {A} had crawled under that car for parts when it fell. Two "
     "people could have lifted it off {A} in a minute. That is the part {B} can't get past, and I can't get past it "
     "either, because I sent {A} out on that run alone to keep a second pair of hands free for the raid."),
    ("*", "love Anokid Bnokid", "THE SHELF IN THE CELLAR",
     "We found {A} today in the cellar of a house near {site0}, trapped under a steel shelving unit that had fallen "
     "across {A_his} legs. The rats had got to {A} before we did, and there was not much left of {A}'s face. {B} saw "
     "the shelf and the stains and then tried to lift the shelf anyway, even though there was nothing left under it "
     "to save, and held it up until {B_his} arms shook. Nobody stopped {B}, and I wouldn't have either. That shelf "
     "weighs as much as two people, so {A} must have lain there for a day or more before the end. For that whole "
     "time we were searching the other side of {site0}."),
    ("*", "fri Anokid Bnokid", "THE RAIL CAME AWAY",
     "We found {A} at the bottom of an open stairwell at {site0}, dead from a four-floor fall onto stone. The "
     "handrail had come away in {A}'s hand, and {A} was still holding the loose length of it when {B} found {A_him}. "
     "{B} had to open the fingers to take it. We all lean on rails like that without thinking, because they've held "
     "for twenty years. {B} carried the rail out too and threw it into the river on the way home, as hard as {B_he} "
     "could, with both hands. Tomorrow I'm going up every stair we use at {site0} and testing every rail myself "
     "before anybody else touches one."),
    ("*", "Anokid Bnokid", "THE FOOTBRIDGE RAIL",
     "We found {A} today in the flooded street under the footbridge near {site0}, drowned. The rail of the bridge "
     "had rusted through, and {A} went over with it, pack and all, into water deep enough to close over {A_his} "
     "head. {B} found {A_his} cap caught in the reeds first, then a glove, and then {A} at the edge of the water "
     "among the rubbish, with the pack straps still buckled across {A_his} chest. A full pack of tins weighs as much "
     "as a child, and {A} couldn't get out of the straps in time. {B} cut them loose with {B_his} knife after it no "
     "longer mattered. I was the one who told {A} to carry the heavy pack that day, and tomorrow I'm going to tell "
     "{B} so myself."),
    ("*", "sib Anokid Bnokid", "STUCK IN THE DUCT",
     "We found {A} dead in an air duct at {site0}, wedged at the shoulders where the duct narrowed. {A} must have "
     "crawled in to get away from Clickers, because they were still in the corridor below when we came, and the duct "
     "was too tight to go forward or back. {B} saw {A}'s boots through the grille, sat down under them and talked to "
     "{A} for a long time, so quietly that the Clickers couldn't hear, before accepting that {A} was not going to "
     "answer. We couldn't get {A} out without cutting the duct open, and cutting makes noise, so we had to leave "
     "{A_him} there for the night. {B} tore a strip off {B_his} shirt and tied it to the grille so we would find the "
     "right duct again. We're going back tomorrow with a saw and four people to hold the corridor, and I'm not "
     "coming home without {A}."),
    ("*", "par Anokid Bnokid", "A RUNG NOBODY TESTED",
     "We found {A} at the foot of the ladder to the roof at {site0}, dead from a fall of three floors. The third "
     "rung from the top was rotten and broke under {A}'s weight. {B} found the broken rung, then a long smear of "
     "blood down the wall, and at the bottom of it {B_his} {A_rel}, with the plain surprised face of someone who has "
     "missed a step. Twenty years of getting through everything out there, and then a rung. {B} sat at the bottom of "
     "the ladder holding the broken piece and kept turning it over to look at the rot, as if it might explain "
     "something. That ladder was on our list to check last week, and none of us did it, me included. I climbed it "
     "tonight with a lamp and found three more soft rungs, and I'm replacing them myself in the morning."),
    ("*", "chi Anokid Bnokid", "THE FIRST BEND",
     "We found {A} today in the storm drain under the street outside {site0}, drowned. A grate gave way under {A}, "
     "and the water carried {A} down into the drain and under the road. {B} spent the whole day in that tunnel in "
     "water up to the thighs, with a torch between {B_his} teeth, and found {B_his} {A_rel} caught on an iron bar at "
     "the first bend, forty yards from the grate. Since we got back, {B} keeps saying it to everyone who comes near, "
     "the first bend, forty yards, and nobody knows how to answer. Both of {B_his} legs are white and wrinkled from "
     "the water, and {medic} has wrapped both of them in dry blankets. We walked over that grate twice when the "
     "search began. {B} deserves to hear that from me, so I'll tell {B_him} tomorrow."),
    ("*", "love Anokid Bnokid", "{A} STEPPED INTO THE SHAFT",
     "We found {A} today at the bottom of an open elevator shaft at {site0}. {A} must have walked into it in the "
     "dark, because there were no marks at the edge, and in that building the shaft door looks like every other "
     "door. {B} looked down with a torch and saw the roof of the car at the bottom, and a coat on it. Then {B} "
     "climbed down the cable by hand, so that {A} wouldn't be alone while we worked out how to bring {A_him} up. It "
     "took an hour and three of us on a rope. I was on that rope, and my hands shook so badly that the other two had "
     "to take most of the weight."),
    ("*", "fri Anokid Bnokid", "THE GLASS ROOF",
     "We found {A} today under the glass roof of the building next to {site0}, dead from a fall of two floors. The "
     "roof was the only way across, and it had held for everyone who ever crossed it before, but it didn't hold for "
     "{A}. {B} found the hole first and then the drop under it, with glass all over the floor. Then, with bare "
     "hands, {B} picked a way through the broken pieces, wrapped {B_his} {A_rel} in a curtain and carried {A_him} "
     "out. Now {B_his} palms are cut open in a dozen places, and one sliver went in deep enough at the base of the "
     "thumb to show the white underneath, and {B} won't let {medic} touch them until {A} is buried. I crossed that "
     "same roof myself and it held me, and I keep coming back to that."),
    ("*", "Anokid Bnokid", "THE SKIFF WAS UPSIDE DOWN",
     "We found {A} today in the shallows below {site0}, drowned, a long way from the skiff {A} had taken out. The "
     "skiff was upside down in the reeds with one oar caught beside it. There was no wound on {A} and nothing "
     "broken, so the boat went over and the water did the rest. {B} walked the shore for three hours, turning over "
     "every dark shape at the waterline, before finding {A} among the rubbish with {A_his} coat full of sand. Then "
     "{B} sat down on the overturned skiff and let the water come in over {B_his} boots, and I let {B_him} sit there "
     "until it reached the knees. We bring {A} home on the low water tomorrow morning, because the skiff is too "
     "broken to carry anyone tonight."),
]

POOLS["gone.found.none"] = [
    ("*", "sib Anokid Bnokid", "ONE THING ON A SPLINTER",
     "We searched {site0} at {map0} for three days, and all we found of {A} was {A_item}, caught on a splinter on "
     "the stairs. There was no body, no blood, and no tracks in the dust. {B} sat on the stair holding it and tried "
     "to work out whether a person could vanish from a building that size, and decided, so that {B_he} could sleep "
     "tonight, that a person can. I think {B} is right. I think {A} walked out of there and is somewhere alive and "
     "furious with us for not looking harder, and that's what I'm going to believe until somebody shows me "
     "otherwise."),
    ("*", "par Anokid Bnokid", "A TORN SLEEVE",
     "We didn't find {A} today, only a torn sleeve from {A}'s shirt on a nail by the door at {site0}. {B} knew the "
     "pattern straight away. There was a ring of dried blood on it. {B} folded it in four and put it inside {B_his} "
     "coat, and on the walk back from {map0} {B} asked me twice to send somebody to look again and once to stop "
     "looking. I'm sending two people tomorrow, and I'm not telling {B} until they're back."),
    ("*", "chi Anokid Bnokid", "INTO THE SPORE TUNNEL",
     "We didn't find {A} today, only {A}'s boot prints going into the tunnel under {site0}, with none coming out. "
     "The tunnel is so full of spores that {B}'s lamp turned into a yellow smear a few steps in. {B} stood at the "
     "mouth with a wet cloth over {B_his} face and called {A}'s name three times, and the echo came back sounding "
     "wrong. I ordered that nobody goes in, because whoever goes in there will not come out either. {B} won't look "
     "at me tonight, and I would give the same order again tomorrow."),
    ("*", "love Anokid Bnokid", "{A}'S NOTEBOOK",
     "We didn't find {A} today, only {A}'s notebook in a gutter outside {site0}, soaked through and curling. {B} sat "
     "by a window and read it line by line. The last page has the list {A} made for the raid and a rough drawing of "
     "{B} with a crooked smile, and after that the ink has run and nothing more can be read. {B} kept the notebook "
     "and said the street could keep the rest. I told {B} it's the best portrait anyone has drawn in this camp, and "
     "{B} laughed for the first time in days. Tomorrow we search the other side of that street, because I can't stop "
     "yet."),
    ("*", "fri Anokid Bnokid", "THE FENCE AND THE WATER",
     "We didn't find {A} today, only a broken fence behind {site0} and a flattened track through the grass where "
     "something heavy had been dragged down to the water. {B} followed the track to the bank and found nothing at "
     "the end of it, no body and no blood, only churned mud. There {B} lit a candle stub for {A} and stood it in the "
     "mud, and every time it fell over {B} stood it up and lit it again, four times. We left it burning. I don't "
     "know what dragged what down to that water, and I'm not going to guess in this book."),
    ("*", "Anokid Bnokid", "THE CUP WITH THE NAME",
     "We didn't find {A} today, but we found {A}'s tin cup at {site0}, with {A}'s name scratched into the bottom and "
     "a little cold coffee still in it. A blanket lay beside it, and whoever had been sitting there left through the "
     "back door in a hurry. {B} drank the cold dregs, because {B} said that's what {A} would want, and then we "
     "waited a full day in that room for {A} to come back for the cup. Nobody came. Tomorrow we try the streets "
     "beyond that back door, and I'm bringing the cup with us."),
    ("*", "sib Anokid Bnokid", "THE SECOND BOOT",
     "We didn't find {A} today, only {A}'s second boot, in the yard behind {site0} out at {map0}. {B} found the "
     "first one a few days ago in the street outside, and the second one makes no more sense than the first. There's "
     "a path pushed through the long grass behind the yard and then nothing. Nobody walks out of there barefoot for "
     "any reason I want to think about. {B} set the two boots side by side on the back step and left them there, and "
     "wouldn't tell me why. I think {B} wants {A} to find them on the way home, and I didn't argue."),
    ("*", "par Anokid Bnokid", "TALLY MARKS",
     "We didn't find {A} at {site0}, only a tally {A} had chalked on the wall, one mark for each day {A} hid there, "
     "and then no more. {B} counted the marks twice and wrote the number on the back of {B_his} hand: six. There was "
     "a bucket, a blanket, and a door standing open, and nothing else. Somebody opened that door from the inside. I "
     "say it was {A}, walking out on {A_his} own feet on the seventh day."),
    ("*", "chi Anokid Bnokid", "TWO UP, ONE DOWN",
     "We didn't find {A} at {map0} today, but for a moment {B} thought we had. {B} called {A}'s name and then "
     "whistled the old whistle they share, two notes up and one down, and the same whistle came back from across the "
     "water. Then {B} rowed over as fast as {B_he} could and found a bird on a post, a bent nail, and nobody. On the "
     "way back {B} said it was {A}, and I said I believed it, because I wanted to."),
    ("*", "love Anokid Bnokid", "ONE FOOTPRINT",
     "We didn't find {A} today, only one footprint at the edge of a collapsed floor at {site0}, and under it a pile "
     "of rubble too heavy to move by hand. {B} dug at it for two days with a spade and found a pipe, a door, some "
     "cans and no {A}. Then {B} filled the hole back in and said it was for tidiness. Nobody believed that, and I've "
     "put the spade away so {B_he} won't start again tomorrow."),
    ("*", "fri Anokid Bnokid", "THE HALF-FINISHED LETTER",
     "We didn't find {A} today, only a half-finished letter at {site0} in {A}'s handwriting. It starts \"If you're "
     "reading this, don't come after me,\" and stops in the middle of the next line at a smear. {B} read it standing "
     "up, folded it into a shirt pocket, and asked me for three more days to keep looking. I gave {B} the days, "
     "because I would have asked for them too."),
    ("*", "Anokid Bnokid", "THE TIDE CAME IN OVER THE TRACKS",
     "We lost {A}'s trail today on the slipway behind {site0}, where the last of {A_his} tracks went down to the "
     "water and the tide had come in over them. {B} waded out to the waist and stood there looking along the shore, "
     "as if {A} might come walking up it. It was too dark to see by the time {B} turned back, and even then only "
     "because I kept calling. That was the last place there was anything to follow. I'm going to have to call off "
     "the search soon, and I don't want to be the one who says it."),
]

POOLS["gone.home"] = [
    ("*", "Anokid", "CARRIED HOME ON A DOOR",
     "We carried {A} home from {map0} today on a door, because we had no stretcher. {B} took the door off its hinges "
     "at {site0} and laid {A} on it with a coat over {A_his} face, and four of the crew carried it the whole way, "
     "changing sides at every corner so nobody's arms gave out. The dogs ran out to meet us when we were still a "
     "long way off, and the watch had the gate open before anybody called up. {B} walked beside the door with one "
     "hand on it the entire way and would not take a turn at carrying. Near the end I asked to take a corner and "
     "nobody would give me one, so I held the gate."),
    ("*", "Anokid", "THE SOUR APPLE TREE",
     "{B} dug {A}'s grave under the apple tree behind {camp} today, and the ground was so full of roots that it took "
     "until dark. Nobody offered to help, because everyone could see {B} needed to do it alone, but at the end three "
     "people came out with lanterns and stood round the hole so {B} could see to finish. {B} put {A_item} in with "
     "{A_him} and said it was a bad tree and the apples were always sour. They are sour. I've eaten them, and when "
     "they come again I'll eat them for {A}."),
    ("*", "Anokid", "UNDER THE BRICKS",
     "We buried {A} at {site0} today, because {A} had been dead too long to carry home. {B} dug a shallow trench "
     "beside the wall with the shovel we had carried along while two of us kept watch, laid {A} in it with {A_item} "
     "under {A_his} hands, and piled bricks over the earth so nothing could dig {A_him} up. On the top brick {B} "
     "scratched the first letter of {A}'s name with a nail. It took two hours, and nobody hurried {B}. I'm telling "
     "the whole crew which wall it is, so nobody takes those bricks."),
    ("*", "Anokid", "THE FIRE BY THE ROAD",
     "We burned {A} by the road outside {camp} tonight, because anything that has lain among the infected is burned, "
     "and {B} knew that before anyone said it. {B} built the pyre {B_himself} out of chair legs and an old door "
     "frame and lit it at dusk. When the smoke drove the rest of us back, {B} stayed where {B_he} {B_was}, eyes "
     "streaming, until there was only grey ash left and {A_item}, blackened. {B} took only that. I stood upwind with "
     "a bucket of water in case {B}'s coat caught, and {B} knew why I was there and let me stay."),
    ("*", "Anokid", "THE NAME OVER THE DOOR",
     "{B} carved {A}'s name into the wooden beam over the bunkroom door last night with a bent nail, and it took "
     "{B_him} half the night. The first letter looks like a tent and the last one runs off the edge of the wood. "
     "Everybody who walks through that door now reaches up and touches it, and I do it every time."),
    ("S", "Anokid", "GIVEN BACK TO THE WATER",
     "At dawn we took {A} out onto the water in a skiff, wrapped in sailcloth and weighted with stones from the "
     "island beach, and gave {A_him} to the sea. {B} rowed, and would not let anyone else take the oars even when "
     "{B_his} hands blistered. At the place where the faithful are given back, {B} shipped the oars, said the old "
     "words and tipped the sailcloth over the side. Then {B} sat a long while with the oars across {B_his} knees "
     "while the rest of us waited. That sailcloth was the last good piece we had for patching the nets, and the "
     "Elders gave it without being asked. May Her Light keep {A}. The next raid has to bring home cloth, because the "
     "nets cannot wait."),
    ("S", "Anokid", "A HYMN THE ELDERS DO NOT TEACH",
     "We laid {A} out on the shore this morning, and an Elder came down to put two fingers on {A_his} eyes and tell "
     "{B} that it was a death in faith. {B} bowed {B_his} head but did not answer. When the Elder had gone, {B} "
     "washed {A}'s hands, the cuts on {A_his} cheeks and {A_his} hair with water from the well, and then sang a hymn "
     "from {A_from} under {B_his} breath, one the Elders do not teach. {B} thought nobody could hear. I was mending "
     "nets behind the boats and heard every word, and I will not tell {B} that I did."),
    ("W", "Anokid", "THE FLAG IN THE GRAVE",
     "{A} was buried in the stadium yard today with the WLF flag, beside the others from this unit. A soldier who "
     "could barely play the bugle played it anyway, and {B} stood stiff at attention through all of it. When the "
     "officers had gone, {B} took the folded flag, put {A_item} inside the folds and laid the bundle in the grave "
     "with {B_his} own hands. Then {B_he} took the shovel from the burial detail and filled the grave in "
     "{B_himself}. Flags are supposed to go back to stores, and Isaac saw exactly what {B} did with that one and let "
     "it go. I'll give Isaac that much tonight."),
    ("*", "Anokid", "THE BOWL AT THE EMPTY PLACE",
     "At supper tonight {cook} set a bowl at {A}'s place out of habit, and nobody moved it. {B} sat across from it "
     "and ate with {B_his} eyes on the table until one of the kids pushed the bowl over and said it was going to "
     "waste. Then {B} took it and drank every drop of the thin soup. None of the grown-ups at that table would have "
     "dared do what that kid did, me included."),
    ("*", "Anokid", "THE GOOD BLANKET",
     "{B} wrapped {A} in the good blanket tonight and sewed it shut, and nobody stopped {B_him}. That blanket lived "
     "in the store chest and was never used, because it was the only wool one we had left and we were keeping it for "
     "the worst nights. {B} fetched it without asking. {B_He} washed {A} first, then wrapped {A_him} and tucked the "
     "edges under the way you would for a child, and sewed the shroud closed with small, tight stitches and bit the "
     "thread off at the end. {Cook} saw where the blanket went and only nodded. We'll need another one, so it's "
     "first on my list for the next trade."),
    ("*", "Anokid", "FIVE STONES FROM {A}'S LAST PLACE",
     "{B} set five stones along the wall over {A}'s grave today, one for every year {B} had known {A}. We have "
     "nothing here to mark a grave with, so {B} walked back to {map0} this morning and carried the stones home in "
     "{B_his} pack. {B_His} pack only held four, so {B_he} went back out alone in the afternoon for the fifth. I let "
     "{B} go alone, and I knew it was wrong while I was saying yes."),
    ("*", "Anokid", "{A} OWED {B} SOCKS",
     "Nobody at {A}'s grave knew what to say, so {B} stepped forward holding {A_item} in both hands. \"{A} was loud "
     "and funny,\" {B} said, \"and {A} still owes me a pair of socks.\" Somebody laughed, and then everybody did, {B} "
     "too, and for a minute it felt like {A} was standing there with us. I'm buying {B} a pair of socks at the next "
     "trade."),
    ("*", "Anokid", "THE WHOLE WALL WAS SINGING",
     "The night after we buried {A}, {B} stood on the wall and sang the same line of a song from {A_from} over and "
     "over, low, with half the words wrong. The watch let {B} sing and kept the dogs quiet. Near dawn somebody "
     "further along the wall picked up the tune, then somebody else, and by first light half the people up there "
     "were singing it. I was up there too. I didn't know a single word, so I hummed, and I would do it again "
     "tonight."),
    ("*", "Anokid", "WHAT {A} OWNED",
     "{B} went through everything {A} owned this morning, and it took a quarter of an hour. There was a coat, a tin "
     "of tacks, {A_item}, and a badly drawn picture of the camp. The coat went to a newcomer who had none, and the "
     "tacks went to whoever fixes the roofs. {B} kept the drawing and {A_item} and put them on the shelf by {B_his} "
     "bunk. That's fair, though if it had been anyone but {B}, I'd have fought for those tacks."),
    ("*", "Anokid", "THE CART IN THE YARD",
     "{B} burned the cart that brought {A} home today, three days after we buried {A}. It had stood in the yard all "
     "that time with the bloody blanket still in it, and nobody would touch it. This morning {B} dragged it to the "
     "burn pit alone, set it alight, and stood turning the embers with a stick until the wheels went too. We needed "
     "that cart for the water runs, and I'd wanted to save the wheels, but I kept that to myself."),
    ("*", "Anokid", "THE DOG ON THE GRAVE",
     "The dog that walked {A}'s watch with {A_him} lay down on the fresh grave the night we buried {A}, and it has "
     "not left since. {B} brings it water and scraps twice a day, and the handler has stopped trying to drag it back "
     "to the kennels. Tonight, the fourth night, {B} took a blanket out and lay down on the grave next to the dog. "
     "I've told the watch to leave them both alone for as long as they want."),
    ("*", "Anokid", "NINE NAMES INSIDE THE GATE",
     "{B} scratched {A}'s name into the inside of the gate tonight, low down, where whoever lifts the bar will see "
     "it every night. It took {B} an hour with a nail, and the letters lean to the right. The watch added the date "
     "under it in a clumsier hand. That makes nine names on that gate since we came here, and there are {n} of us "
     "left to read them. I remember the day each of those names went up, and on most of those days we had come home "
     "with less than we needed."),
    ("*", "Anokid", "A FULL BOWL FOR A CROW",
     "{Cook} made {A}'s favourite meal out of almost nothing tonight, the last dried apple and the smallest "
     "potatoes, and set a bowl of it on {A}'s grave before the rest of us ate. {B} stood over the grave while it "
     "cooled. When a crow came down to it, {B} waved {cook} back and let the bird eat. It was a full, honest "
     "portion, and the crow finished every bit of it. Our own bowls have been getting smaller all week, and I kept "
     "quiet about the crow, because {B} needed that more than we needed the food."),
    ("*", "Anokid", "TOLD TO THE YOUNGEST",
     "After we buried {A}, {B} sat the youngest child in camp down on the step and told the child who {A} had been: "
     "the jokes, {A_item}, the years in {A_from}. The child listened to all of it and then asked whether {A} had "
     "been afraid at the end. {B} thought about it for a long time and said, \"A little. Not of the right things.\" "
     "I've turned that answer over all evening, and I still can't tell whether {B} meant {A} or {B_himself}."),
    ("*", "Anokid", "THE WORK OF THE HANDS",
     "{B} washed {A}'s body alone tonight and would not let anyone help. {B_He} used a rag and a basin of warm water "
     "from the kitchen and went over every part of {A}: the cuts and bruises from the last raid, the old burn on the "
     "knee, the cracked thumbnail that never healed. {B} worked slowly and steadily, the way a mechanic goes over an "
     "engine, until there was nothing left to wash. I offered to help twice, and twice {B} said no, this was {B}'s "
     "to do. I carried the water out afterwards, because that was the one thing {B} let me do."),
]

POOLS["atk.fall"] = [
    ("*", "sib Anokid", "A SWAPPED WATCH",
     "{A} was killed on the wall at dusk tonight, on a watch that was not {A_his}. A friend who was sick had asked "
     "to swap, so the friend could sleep. {B} was in the yard below loading the carts, and heard the first shout "
     "from the wall and the way it stopped. By the time {B} got up the ladder the fighting there was over, and {A} "
     "was sitting against the parapet with {A_his} hands in {A_his} lap. The friend came to {B} tonight and could "
     "not stop apologising, and {B} held on to that friend until the crying stopped. The swap was written on the "
     "board in my handwriting."),
    ("*", "par Anokid", "{A} HELD THE GATE",
     "{A} was killed at the gate tonight, after holding the bar in place with {A_his} whole weight while the {enemy} "
     "hacked through the planks. {B} had a shoulder under the beam right beside {A}. When an axe came through low "
     "down, {A} said \"Go\" in an ordinary voice, the way you would ask someone to pass the salt, and {B} went. By the "
     "time {B} came back with help, the gate was still shut and {A} was on the ground in front of it. I don't blame "
     "{B} for going, and I said so tonight at supper, in front of everyone, so {B} would hear somebody say it out "
     "loud."),
    ("*", "chi Anokid", "A WET BOARD ON THE WALL WALK",
     "{A} died tonight after falling from the wall walk during the attack. Nobody hit {A}. A board on the wall walk "
     "was wet from the water buckets, and when {A} turned to shout a warning, {A_his} foot went out from under "
     "{A_him} and {A} fell twelve feet onto the stones. {B} saw it from the gate, ran across the yard and knelt "
     "beside {A}, who was already gone. I walked along that wall an hour before and never noticed the water on those "
     "boards."),
    ("*", "love Anokid", "THE LATE WATCH ON THE BARRICADE",
     "{A} was killed at the north barricade tonight, standing up to shout the warning after pushing {B} down behind "
     "the cart. The two of them had the late watch together, and the others on the barricade had been teasing them "
     "all evening because they kept talking instead of watching. When the first of the {enemy} came over the ditch, "
     "{A} saw them first, shoved {B} flat behind the cart and stood up to call out. A blade caught {A} across the "
     "stomach and opened it. {B} dragged {A} under the cart and held the wound closed with a coat until {medic} "
     "came, but nobody could have fixed a wound like that, and {A} died before the fighting was over. At dawn {B} "
     "was still on the barricade and had to be ordered off it. I put those two on the same watch because I thought "
     "it would make the nights shorter for them."),
    ("*", "fri Anokid", "THE FIRE WAS THE TRICK",
     "{A} died in the bucket line tonight while we were putting out the fire the {enemy} had started in the stable. "
     "They lit the roof first so that we would all run to it, and then four of them came over the back fence while "
     "our hands were full of buckets. {A} was third from the well, next to {B}, and saw them first, and threw a full "
     "bucket into the face of the first one so the rest of the line had time to drop the buckets and grab tools. The "
     "second one opened {A_his} throat with a knife. {B} held the wound shut with both hands until {A} stopped "
     "moving, then went back to the line, because the fire was reaching the feed store, and passed buckets with "
     "bloody hands until it was out. We saved the feed and lost the stable and {A}. Their trick only worked because "
     "I sent every person we had to the fire and left the back fence empty."),
    ("*", "Anokid", "NAMES DOWN A LIST",
     "{A} died beyond the fence tonight, trying to cut our dogs loose from their run after the {enemy} came between "
     "the run and the camp. {B} was on the fence and heard {A} calling the dogs by name, one after another, to get "
     "them running for the gate, and then the names stopped halfway down. Four dogs made it inside. I put that dog "
     "run outside the fence so the barking would not keep people awake, and tonight the dogs we have left are "
     "sleeping inside."),
    ("*", "sib Anokid", "{B} KEPT TALKING",
     "{A} died against the water barrel in the yard tonight, while {B} talked to {A} about nothing. {B} dragged {A} "
     "by the collar out of the line of fire and sat {A_him} up against the barrel. \"Careful, you'll tear it,\" {A} "
     "said, meaning {A_his} coat. Then {B} saw the hole in {A}'s side, low, big enough for a fist. {B} pressed both "
     "hands into it and talked about the beans, about whose turn it was to cook, about anything, until {A} stopped "
     "answering. When I came by an hour later, {B} was still talking. I let {B} go on for another hour before I took "
     "{B_him} inside, because it was the last thing {B} could still do for {A}."),
    ("*", "par Anokid", "THE BELL ON THE SHED ROOF",
     "{A} was killed on the shed roof tonight, ringing the alarm bell until the {enemy} cut the rope and pulled the "
     "frame down. {B} ran across the yard through the falling timber and reached {A} while {A} was still breathing, "
     "and stayed until {A} stopped. In the morning {B} dug the bell's clapper out of the ash and has tied it round "
     "{B_his} neck on a cord. That bell hung too close to the road, and until we find another one I'm sleeping on "
     "the mess hall roof with a whistle."),
    ("*", "chi Anokid", "THE BLANKETS IN THE STORE SHED",
     "{A} died in the store shed fire tonight, after going back in for the children's blankets. The {enemy} burned "
     "the bunkhouse roof first, so the children had to sleep in the yard, and every blanket we own was in that shed. "
     "{A} came out twice with armfuls and went back in a third time, and a beam came down across the doorway behind "
     "{A_him}. {B} tried to lift it and burned both hands to blisters. Every child slept under a blanket tonight. "
     "{B} asked me twice whether it was worth it, and I couldn't say yes."),
    ("*", "love Anokid", "{B} FOUND THE HAND",
     "{A} was killed in the yard by the pump tonight, and {B} only found {A} by the burn mark on {A_his} left thumb, "
     "because {A} was lying face down under two of the {enemy}. After the {enemy} pulled back, {B} walked the yard "
     "among the bodies looking at hands, and found that one palm up beside the pump. Then {B_he} pulled the dead off "
     "{A}, turned {A} over, and sat down in the mud with {A}'s hand in {B_his} lap. I went to fetch {B} for the head "
     "count and came away again. I'll do the count myself tonight, name by name, and I'll read {A}'s name last so "
     "{B} doesn't have to hear it in the middle."),
    ("*", "fri Anokid", "THE WATER SKIN ON THE LADDER",
     "{A} was killed on the wall ladder tonight, carrying water up to us during the second attack. We had been on "
     "that wall since dusk without a drop. {A} threw the skin up to {B} from the top rungs, joking that {B} always "
     "drinks more than a fair share, and an arrow hit {A} in the throat before {B} caught it, and {A} fell back into "
     "the yard. I'm the one who forgot to send water up before the second attack."),
    ("*", "Anokid", "THE CUP OF TEA",
     "{A} was killed on the line tonight in the second wave of the {enemy}, a few minutes after handing {B} a cup of "
     "tea to hold. We had pushed the first wave back, so {A} poured the tea, and then the second wave came over the "
     "fence. {B} was still holding the cup when the line broke, and held it all night without drinking from it, "
     "because {A} had asked. I washed it out at dawn and put it back on the shelf by {A_his} bunk."),
    ("*", "sib Anokid", "CUT OFF AT THE GRANARY",
     "{A} was killed in the granary tonight, after pushing {B} into the grain bin and shutting the lid when the "
     "{enemy} broke the wall in. {B} lay in the dark in the grain and listened to the fight on the other side of the "
     "planks, and then to nothing. When {B} climbed out at dawn, grain was still running out of an arrow hole in the "
     "bin. The bin was big enough for two. I think {A} stayed outside it so the {enemy} would have no reason to look "
     "in."),
    ("*", "par Anokid", "THE SEED FROM HOME",
     "{A} died in the yard tonight after carrying a sack of seed grain out of the burning bunkhouse, the seed {A} "
     "brought from {A_from}. It is the only seed we have for planting, and {A} knew that, so when the {enemy} set "
     "the bunkhouse on fire, {A} went back in for it. {A_He} came out coughing with the sack on {A_his} shoulder and "
     "went down on one knee in the yard. The sack split and the seed ran out across the stones, and {B} saw {A}'s "
     "hand in it, still holding on. The smoke had burned {A}'s lungs, and {A} died before midnight. We swept up "
     "every grain we could find. I'm planting it with {B} the day we have a field ready, and I'm going to tell "
     "everyone whose seed it was."),
    ("*", "Anokid", "THE RUNNER GOT THROUGH",
     "{A} was killed in the twenty steps between the side door and the gate tonight, after sending our fastest "
     "runner out to bring help from {leader}. The {enemy} had us pinned at the main gate, so {A} opened the side "
     "door, sent the runner through and started back to help hold the gate. {B} had followed {A} to the door and saw "
     "it from there: a shape in the dark, a blade, and {A} folding at the middle. The runner got through, and help "
     "came within the hour. I want the runner to hear from me, gently, that {A} died for that run, and to hear it "
     "soon."),
    # ---- W
    ("W", "sib Anokid", "SCARS OVER THE STADIUM WALL",
     "A Scar who could not have been older than sixteen killed {A} on the stadium parapet at dusk tonight. They came "
     "up the old wall on ropes, and the dogs got three of them before the rest were over. {B} was ten yards away, "
     "saw the young one swing a hammer into {A}'s head, and shot that Scar before {A} had even fallen. I walked past "
     "the body afterwards on the steps, a thin kid with the cuts on the cheeks still pink. Isaac wants a count of "
     "the Scar dead for his report by morning. I'll give him the number, and I'm going to leave out how young some "
     "of them were."),
    ("W", "par Anokid", "BURNING KENNELS",
     "{A} died in the kennels tonight, after the Scars set them on fire and {A} went in to get the dogs out. The "
     "Scars always go for the kennels first, because a dog at the wall is worth five guards to us. {A} pulled a wet "
     "sack over {A_his} head and went in through the smoke, opening the cages one by one, and the dogs came out "
     "singed and howling, but {A} did not. {B} held the last dog by the collar while it pulled toward the smoke, and "
     "kept saying \"I know, I know\" to it until the roof fell in. Three of the dogs {A} let out went straight to the "
     "gate and helped hold it. Four are still missing. Tomorrow {B} and I are going out to look for them, because "
     "{A} would never have left a dog out there."),
    ("W", "love Anokid", "{A} HELD THE SCOREBOARD FOR AN HOUR",
     "{A} was killed on the old scoreboard tonight, after holding the Scars off the south ramp alone for most of an "
     "hour. The scoreboard looks straight down on the ramp, and once the Scars cut the ladder from the stands, "
     "nobody else could get up there. {B} was on the radio in the command post the whole time, and {A} talked to "
     "{B_him} the whole time too, calmly, counting rounds out loud. Then {A}'s voice changed, there was a crash, and "
     "then only the hiss. {B} would not let anyone turn the set off, and it was still hissing at dawn. That hour "
     "gave the sergeant time to build the second line and get the kids down into the tunnels. I sent {A} up there "
     "with four magazines because that was all I could spare, and {A} counted every one of those rounds out loud to "
     "the end."),
    ("W", "fri Anokid", "THE FLAG CAME DOWN",
     "The Scars killed {A} at the main gate tonight, while {A} was reaching for the WLF flag after one of their "
     "arrows cut its rope. {A} said the Scars would cheer if they saw it lying in the mud, so {A} went out from "
     "cover to catch it, and three arrows hit {A} before {A_he} reached the pole. Afterwards {B} pulled the flag off "
     "{A} and folded it the way {A} had taught {B_him}, and cried counting the folds. I told {A} to leave it, and I "
     "said it too quietly. {B} has asked me to find a new rope so the flag goes back up tomorrow, and I'll do it "
     "because {B} asked, not because of the flag."),
    ("W", "Anokid", "A RADIO WITH NO BATTERIES",
     "{A} was killed at the north outpost tonight, alone, with a radio whose batteries had been dead for two days. "
     "When the Scars came, {A} fired a flare, and we saw it from the stadium, but by the time {B} got the patrol out "
     "there it was over. The patrol found {A} behind the outpost wall with a machete wound across the neck and the "
     "flare gun still in {A_his} hand. {B} carried {A} back. Batteries were on every raid list this week. We came "
     "home without them three times, and {A} was out there with a dead radio because of it."),
    # ---- S
    ("S", "sib Anokid", "THE HAMMER AT THE WATERLINE",
     "{A} died at the waterline this morning, fighting the Wolves with a hammer as they came out of their boats. "
     "Their three boats landed at low tide, and {A} was first down the beach because {A} had been out checking the "
     "nets. {B} heard the fighting from the village, ran down through the surf with a machete, and got there as the "
     "Wolves pushed off again. {A} had held them on the sand long enough for the whistles to go round. {B} wants to "
     "go down to the nets alone tomorrow, and I am going to say no."),
    ("S", "par Anokid", "{A} PRAYED ON THE PALISADE",
     "The Wolves shot {A} on the palisade last night, where {A} had stood whistling the village awake while their "
     "dogs came up the bank. Between the whistles {A} prayed out loud, the same morning prayer {A} used to say over "
     "{B}'s bed every day when {B} was small, and {B} heard every word of it from the yard while running for a "
     "spear. The prayer stopped in the middle of the line about Her Light. When the Wolves pulled back, {B} climbed "
     "the ladder and stayed up there beside {A}, saying the rest of that line over and over, until two of the Elders "
     "came up and carried {A} down between them. Half the village was still asleep when the first dog came over the "
     "bank. I was one of the ones asleep, and I woke because of {A}."),
    ("S", "love Anokid", "THE FISH RACKS",
     "{A} was killed in the drying sheds last night, cutting the fish racks down after the Wolves set the thatch on "
     "fire. Those racks held most of the dried fish the village has to eat for the next month, and {A} wanted them "
     "out from under the roof before it fell. {A} pulled out four racks and was going back for a fifth when a shot "
     "through the shutters hit {A_him}. {B} went in through the smoke and dragged {A} out by the collar, and later "
     "wrapped {A} in a clean sailcloth. Four racks of fish were saved. That is a week of food for the village, and I "
     "cannot make that trade feel fair."),
    ("S", "fri Anokid", "THE RAM AT THE GATE",
     "{A} was killed at the main gate last night, when the Wolves broke it down with a ram. The gate split on the "
     "third blow. {A} stood in the opening with a spear, so the families behind could reach the prayer house. {B} "
     "saw the Wolves come through over the broken planks, and heard the rest. I saw it too, from the palisade, and "
     "I'm not going to write down what they did to {A}."),
    ("S", "Anokid", "THE ANSWERING WHISTLE",
     "{A} was killed beyond the fence last night, out setting snares when the Wolves came through the woods. The "
     "watch whistled three short, and {A}'s whistle answered once, then again, fainter, and then stopped. {B} wanted "
     "to go out after {A}, and the Elders would not open the gate until it was light. At sunrise {B} went out and "
     "found {A}. I helped hold {B} back at the gate, because two dead would not have been better than one."),
]

POOLS["bite.hidden"] = [
    ("*", "sib Anokid", "\"I WAS GOING TO TELL YOU TOMORROW\"",
     "{A} has kept {A_his} sleeves rolled down for {nd}, and today {B} saw the cuff stuck to {A_his} skin. The bite "
     "under it is on the forearm, a half circle gone black at the edges, with red lines running up the vein. {A} got "
     "it the night we raided {map0}, going back to {site0} for the cooking pot we had dropped in the street, because "
     "it is the only big pot we have. {B} soaked the cuff in warm water and peeled it off slowly, and {A} kept "
     "{A_his} eyes on the wall the whole time. \"I was going to tell you tomorrow,\" {A} said, and {B} understood that "
     "{A} had been telling {A_himself} that every day since. I understand why {A} kept quiet. Everybody here knows "
     "what happens to people who tell us, and I'm the one who makes it happen."),
    ("*", "par Anokid", "THE GLOVE",
     "{A} has been washing with a glove on {A_his} left hand for {nd}, and this morning {B} pulled it off. Every "
     "morning {A} used to sing at the wash basin, and {A_he} stopped the day {A_he} came back from {site0}, where "
     "{A_he} went after the raid to fetch a box of nails we had to leave. That is what made {B} look twice. Under "
     "the glove was a bite across the back of the hand, weeping and ringed in purple. {A} looked up at {B} and said "
     "{B}'s name, only that. {B} put the glove back on {A_his} hand very carefully and then went outside and was "
     "sick behind the wash house. I saw that glove at the basin every morning, and I didn't ask."),
    ("*", "chi Anokid", "THE NIGHT WATCH ALONE",
     "{A} has been hiding a bite on {A_his} calf for {nd}, and tonight {B} found it on the wall. After the raid at "
     "{map0}, {A} went back to {site0} alone for the water filter that had come loose from {A_his} pack, and the "
     "infected the shooting had drawn in were already there. Since then {A} has asked for the night watch every "
     "night, alone, so that nobody would see the sweating and the shaking. Tonight {B} carried a bowl of soup up to "
     "the wall, because {A} has hardly eaten since {A_he} came back, and found {A} with the trouser leg rolled up, "
     "picking at the bite with the point of a knife. It is swollen and shiny, with dark lines running up toward the "
     "knee. {A} begged {B} not to tell me, and {B} came down anyway with the full bowl still in {B_his} hands, gone "
     "cold. I put somebody else on the wall and sent {A} to the storeroom with a blanket and a lamp. I gave {A} that "
     "watch every night and never once went up to check."),
    ("*", "love Anokid", "HOT AS A STOVE",
     "{B} woke in the night next to {A}, felt the fever through {A_his} shirt, and found the bite on {A_his} ribs. "
     "It is {nd} old, from {site0} at {map0}, where {A} went back for the box of candles we could not carry the "
     "first time, and the teeth marks are as clear as the day it happened, with the skin around them dark and hot. "
     "{A} was awake and asked {B} not to get up. {B} lay there for a long time and then lay back down and held on "
     "until morning, because {B} knew it might be the last night they had. When I came round at dawn, neither of "
     "them had moved, and {B} asked me for one more hour. I gave them the hour, and then I took {A} to the locked "
     "room by the gate myself."),
    ("*", "fri Anokid", "{A} PASSED THE CHECK",
     "{A} hid a bite from {medic} for {nd}, and tonight {B} found it behind the wash house. After the raid at "
     "{map0}, {medic} checked everyone's arms and necks, and {A} was clean then, because the bite came later that "
     "evening, when {A} went back to {site0} alone for the coil of rope we had left there. Nobody checked {A} again, "
     "because nobody knew {A_he} had gone. {B} knows {A} better than anyone and saw {A} holding {A_his} left arm "
     "stiffly at supper. Tonight {B} found {A} pressing a rag to the bite and praying under {A_his} breath. In the "
     "morning {B} and I will tell {A} what happens next. {A} went back alone because I said at supper that we could "
     "have used that rope, and I said it loud enough for everyone to hear."),
    ("*", "Anokid", "THE SMELL IN THE ROOM",
     "{B} traced a smell to {A}'s bed today, and under the blanket was the bite {A} had been hiding for {nd}. The "
     "smell had been in the room since yesterday, sweet under the sweat, like fruit gone bad, and nobody could find "
     "where it came from. {A} got the bite at {site0}, where {A_he} went back alone for the sack of flour we could "
     "not carry out of {map0}. It was on the leg, wrapped in a strip of bedsheet, black and shining. {A} told {B} it "
     "didn't hurt anymore, and that scared us more than anything, because {medic} has told us what it means when a "
     "bite stops hurting. We moved {A} out of the room tonight. I slept three beds away from that smell and thought "
     "it was the food going off."),
    ("*", "sib Anokid", "\"JUST A SCRATCH\"",
     "\"It's only a scratch,\" {A} told everyone, and for {nd} {B} believed it. It happened at {site0} the evening we "
     "raided {map0}, when {A} went back for the bag of nails we had left in the rubble. This morning at breakfast "
     "{A} couldn't hold a spoon, and it rattled against the bowl until {B} took {A_his} wrist and unwound the "
     "bandage. The scratch is a bite with a ragged edge, hot and swollen, with grey lines running up the inside of "
     "the arm. {B} shouted at {A} that {A_he} should have been a worse liar, and then held on to {A_him} so hard "
     "that {cook} had to pull them apart. I looked at that bandage myself the night {A} came back and took {A_his} "
     "word for it, because I wanted it to be a scratch too."),
    ("*", "par Anokid", "{A} HID IT TO STAY WITH {B}",
     "{B} found the bite on the back of {A}'s knee this morning, {nd} after {A_he} got it at {site0}. {A} had gone "
     "back there after the raid for the pack {B} dropped in the fight, because that pack held every clean bandage we "
     "had. The shooting had drawn infected to the place, and one caught {A} by the leg on the way out. {A} tied a "
     "sock over the wound and told nobody, because anyone who is bitten gets taken away from the others, and {A} "
     "could not stand to be taken away from {B}. This morning the knee gave way on the stairs, and when {B} knelt to "
     "help, the sock had slipped down. {B} didn't shout. {B_He} rolled the sock back up over the bite with shaking "
     "fingers and came to find me. {A} is in the storeroom tonight with the door barred, and {B} is sitting on the "
     "floor against it. In the morning we decide what happens to {A}, and I think all three of us already know."),
    ("*", "chi Anokid", "{A}'S HAND SHOOK AT SUPPER",
     "{A}'s hand shook so badly at supper that the soup went over the rim of the bowl, and that is how {B} found the "
     "bite. {A_He} got it {nd} ago at {site0}, going back for a bag of tools once we had finished at {map0}, and "
     "kept it under {A_his} sleeve ever since. {B} took the spoon and fed {A} the rest of the bowl, one spoonful at "
     "a time, the way {B_he} did when {A} was small. Afterwards {B} pushed the sleeve up. The bite has not closed, "
     "the edges have gone grey, and the arm is hot all the way to the elbow. {A} told {B} {A_he} knew what it meant "
     "from the first night. I'm the one who said those tools were worth going back for."),
    ("*", "love Anokid", "THE RING ON THE BITTEN HAND",
     "{A} hid a bite on {A_his} ring hand for {nd}, and {B} found it tonight when {B_he} tried to turn the ring. The "
     "bite happened at {site0}, when {A} went back for a sack of potatoes after the raid there, and ever since then "
     "{A_he} {A_has} kept that hand in {A_his} pocket so that nobody would look at it. Tonight {B} saw the finger "
     "swelling around the band and reached over to loosen it, and {A} flinched and pulled away. The wound had "
     "swollen up around the metal, red and hot, and the finger had gone dark. {Medic} says the ring cannot come off "
     "now without cutting. {B} has been holding that hand all evening and won't let anyone near it with a knife. In "
     "the morning I have to take {A} away from {B}, and I don't know how I'm going to do it."),
    ("W", "Anokid", "{A} PASSED THE GATE CHECK",
     "{A} came through the gate check with a bite under {A_his} shoulder strap, and it took the dogs to find it. "
     "{A_He} {A_was} bitten at {site0} {nd} ago, going back after the raid at {map0} for the box of ammunition we "
     "had left on a ledge. The guards check arms and necks with a torch after every trip outside, and that night {A} "
     "showed them two clean wrists and walked through. Today {A} came back from a wood run, and two of the dogs "
     "pressed against {A_his} legs at the gate, whining low. {B} saw it and made {A} take the strap off right there. "
     "The bite is under the collarbone, dark and swollen, and it smells. The sergeant shouted at the guards, and the "
     "guards are standing at the gate tonight checking each other. I checked {A} myself the night of that raid, arms "
     "and neck, and I never looked under the fucking strap."),
    ("S", "Anokid", "THE PRAYER CORD",
     "{A} hid a bite under {A_his} prayer cord for {nd}, and {B} found it tonight at the evening washing. {A_He} had "
     "wound the cord three times around {A_his} forearm and told {B} it was for devotion, but it was holding a cloth "
     "over the bite {A} got at {site0} after the raid at {map0}. That was the evening {A_he} went back there for the "
     "bundle of arrows we left behind. {B} unwound the cord to wash the arm, and the cloth came away with it. {A} "
     "covered {A_his} face with {A_his} other hand and asked {B} to forgive {A_him}. We prayed with {A} in the "
     "prayer house tonight, all of us, but nobody touched {A_him}, and {B} wept through the whole prayer. The Elders "
     "will hear it in the morning. I sent {A} back for those arrows, and tonight I prayed for forgiveness and I do "
     "not feel forgiven."),
    ("*", "fri Anokid", "TWO NIGHTS WITHOUT SLEEP",
     "{A} has not slept for two nights, and at dawn {B} found out why. {B} went up to the roof and found {A} there "
     "with {A_his} shirt open and {A_his} teeth chattering, pressing a wet rag on a bite on {A_his} shoulder from "
     "{site0}, {nd} old. {A_He} had stayed awake because {A_he} {A_was} afraid of turning in {A_his} sleep next to "
     "the rest of us. {B} sat down beside {A} until I came up. Tonight {A} sleeps alone in the tool shed, and {B} "
     "asked to be the one at the door."),
    ("*", "Anokid", "{A} TALKS IN THE NIGHT",
     "{A} confessed to the bite in {A_his} sleep last night. {B} has heard {A} muttering for days, but last night "
     "the words came out clearly: \"I'm sorry, I was going to tell them.\" Then {B} lit the lamp, pulled back the "
     "blanket and found the bite on {A_his} forearm, {nd} old, from {site0}, where {A} went back after the raid to "
     "fetch the bolt cutters. {A} was awake by then and stared at the ceiling while {B} looked, and then asked for a "
     "cup of water as if nothing had happened. I sat with them both until it got light. I'm the one who sent {A} "
     "back for those bolt cutters, and tomorrow I have to decide what happens to {A_him}."),
    ("*", "sib Anokid", "THE SECOND SHIRT",
     "{A} burned a bloody shirt in the stove the night after the raid at {map0}, and {B} thought {A} was only being "
     "tidy. It was the shirt {A} wore when {A_he} went back to {site0} that evening for the tin of lamp oil we had "
     "left behind, and the blood on it was {A_his} own. Today {B} did the washing, and {A}'s other shirt was stiff "
     "under the left arm with dried blood and yellow crust. {B} went straight to {A}, lifted {A_his} arm and found "
     "the bite in the armpit, {nd} old, where nobody would ever look. {A} had been washing {A_his} own clothes at "
     "night so that nobody would see. {B} sat on the edge of the washtub and scrubbed that shirt until the skin on "
     "{B_his} knuckles came off, and then came to tell me. If {B} had not done the washing today, {A} would be "
     "sleeping next to the rest of us tonight."),
    ("*", "par Anokid", "THE SCARF AT SUPPER",
     "{B} pulled the scarf away from {A}'s neck at supper tonight, in front of everyone, and under it was the bite "
     "{A} got at {site0} at {map0}. For days {A} had kept that scarf up to {A_his} chin even indoors, and the veins "
     "on that side of {A_his} neck had turned dark blue. {A} got the bite going back after the raid for the sack of "
     "beans that had been left by a doorway. {B} had been watching {A} through the whole meal, and when {A} reached "
     "for the bread, {B} stood up and pulled the scarf down, gently. Nobody at the table moved. Then {cook} cleared "
     "the bowls away one by one, and people went out without being told. {A} is sleeping in the storeroom with the "
     "door barred, and {B} is on the floor outside it. I sat next to {A} at that table every night this week and "
     "never once looked at the scarf."),
    ("*", "love Anokid", "\"ONE MORE WEEK\"",
     "{A} told {B} about the bite last night on the roof, after hiding it for {nd}. A Runner caught {A} by the arm "
     "in the doorway at {site0}, when {A} went back after the raid for the bag of medicine {B} had dropped in the "
     "fight. {A} hid it because {A_he} wanted one more week with {B}, and {A_he} said exactly that: \"One more week. "
     "Of this. Of you.\" {B} sat with {A} on the roof until it got light, holding the bitten arm in {B_his} lap. This "
     "morning {B} came down alone, with {A}'s blood on {B_his} sleeve, and asked me to be the one who decides. I "
     "told {B} I would decide by tonight, and I already know it isn't going to be one more week."),
    ("*", "fri Anokid", "THE HANDKERCHIEF",
     "{A} showed {B} the bite this morning, after {B} saw black flecks in {A_his} handkerchief. {A_He} got it at "
     "{site0} {nd} ago, going back in for a box of medicine we had dropped during the raid at {map0}, and since then "
     "{A_he} {A_has} had a thin, wet cough at night. {B} caught {A} alone behind the wash house, and {A} opened "
     "{A_his} collar without arguing. The bite is on the collarbone, purple and weeping. \"Please don't make a "
     "scene,\" {A} said. So we didn't. {B} walked {A} across the yard to the empty hut by the gate as if they were "
     "going for water, and I brought a blanket and a jug. {A} asked me to wait until morning before telling the "
     "others, and I said yes, because it is the last thing {A} will ever ask me for."),
    ("*", "Anokid", "WHAT {B} SAW IN THE CLINIC",
     "{Medic} cut the bandage off {A}'s arm tonight, and the bite under it was from {site0}, {nd} old. {A} had come "
     "in with {B}, asking for something for a sprained wrist. After one look at the bite, {medic} looked at {A}, "
     "then at {B}, and put the scissors down. \"Sit with {A_him},\" {medic} told {B}. {B} is sitting with {A} now, and "
     "I'm writing this outside the door because I don't know how to go in."),
    ("*", "sib Anokid", "{A} LAUGHED TOO MUCH",
     "{A} has been hiding a bite on {A_his} hip for {nd}, and {B} found it tonight at the supper table. When the "
     "shooting at {map0} was over, {A} went back to {site0} for the sack of salt we had dropped by the door, and the "
     "noise had already drawn infected in. Since then {A} has laughed at everything, too loud and too long, and {B} "
     "was glad of it, because {A} hardly ever laughs. Tonight {A} fell asleep at the table halfway through the bowl, "
     "the shirt rode up, and there was the bite, purple and hot. {B} pulled the shirt back down, finished {A_his} "
     "own soup and walked {A} to bed, and only then came to find me. {B_He} wanted one more supper with {A} before I "
     "knew, and I'm not going to blame {B} for that."),
    ("*", "par Anokid", "{A} GAVE EVERYTHING AWAY",
     "{A} was bitten at {site0} {nd} ago, and today we found out that {A_he} spent every day since giving {A_his} "
     "things away. The evening after the raid at {map0}, {A} went back for the two water cans we had left on a "
     "windowsill, and an infected caught {A_him} in the side through {A_his} coat. That night {A} gave {B} {A_item}. "
     "The next day {A_his} boots went to {cook} and {A_his} good knife went to me, each with a short speech about "
     "taking care of it. I thought it was odd, and I said thank you. This morning {A} could not get up, and when {B} "
     "pulled back the blanket to check for fever, there was a wad of rags taped over {A_his} ribs, soaked through. "
     "{B} sat down on the floor next to the bed with {A_item} in both hands and would not get up. I wore that knife "
     "on my belt for {nd} and never once asked {A} why."),
    ("*", "chi Anokid", "\"I GOT BITTEN\"",
     "{A} told {B} at midnight that {A_he} had been bitten. {A_He} came to {B}'s bed, put a hot hand on {B_his} arm "
     "and said it plainly: an infected bit {A_him} at {site0} {nd} ago, when {A_he} went back for the tools, and "
     "{A_he} had been too frightened to tell anyone. {B} woke me, and the three of us sat in the storeroom until "
     "morning. I have to tell the whole camp at breakfast, and I still don't know how."),
    ("*", "love Anokid C", "{A} TOLD {C} FIRST",
     "{A} showed the bite to {C} before {B}, and {B} found out from {C}'s face at breakfast. {A_He} got it at "
     "{site0} {nd} ago, after the raid at {map0}, when {A_he} went back to look for the knife {A_he} had dropped, "
     "and every night since then {C} has been changing the dressing in secret, because {A} asked {C} to. According "
     "to {A}, {B} could never have stood it. This morning {C} could not look at {B} across the table, so {B} put "
     "down the spoon and asked {C} straight out. {B} has been sitting with {A} in the storeroom since noon, changing "
     "the dressing {C} used to change, and {B_his} hands are perfectly steady. {C} has been sitting on the step "
     "outside all afternoon, and nobody has told {C} to go. Tomorrow I have to decide about {A}, and this time I'm "
     "going to ask {B} first."),
]

POOLS["bite.end"] = [
    ("*", "sib Anokid Bnokid", "UNDER THE OLDEST TREE",
     "{B} ended it for {B_his} {A_rel} in the orchard at the end of the light, before the bite {A} took on the "
     "supply walk yesterday could turn. Walking slowly, the way you walk someone with a bad leg, {B} took {A} out "
     "there, and they sat under the oldest tree. {A} named the three dogs they had in {A_from}, in order, and then "
     "asked {B} not to look away. {B} didn't. It took one second, and {B} stayed under the tree until the stars came "
     "out. Afterwards {B} came in and ate a full bowl, and I was glad to see it, and ashamed of being glad."),
    ("*", "sib Anokid Bnokid", "ONE MORE HAND OF CARDS",
     "{B} ended it for {A} behind the stable this evening, before the bite on {A_his} neck could turn {A_him}. "
     "Yesterday {A} was clearing the old houses past the east fence, and a Clicker that had been standing still in a "
     "dark kitchen got {A} before anyone heard it. This evening the two of them played one last hand of cards at the "
     "gate, and {A} won, the way {A} always did. Then {A} unlaced {A_his} boots and handed them to {B}, because "
     "{B_his} own have holes in both soles. {B} came back from the stable carrying the boots and the cards. {A} "
     "cheated at cards for years, and I always knew, and I would give a month's rations to lose to {A} one more "
     "time."),
    ("*", "par Anokid Bnokid", "\"DON'T YOU SHAKE\"",
     "{B} ended it for {A} in the tool shed this morning, before the bite on {A_his} leg could turn {A_him}, and {A} "
     "had to help. {A} put the point of the knife in the right place with {B}'s own hand and said, \"Don't you "
     "shake.\" {B} shook. \"Then count to three with me,\" {A} said, and they counted together, and {B} only got as far "
     "as two. I heard it from the yard. Nobody is to bring it up with {B}, and I've told the whole camp so."),
    ("*", "par Anokid Bnokid", "THE DAY {B} WAS BORN",
     "{B} ended it for {A} late last night, after {A} told the story of the day {B} was born one more time. {A} was "
     "bitten on the wrist when the infected got into the root cellar, and by last night the fever had come. The "
     "story came with all the wrong details {B} has grown to love, and {B} listened with {B_his} head on the blanket "
     "and a knife under {B_his} hand. Halfway through, the fever turned the words into nonsense. {B} waited for the "
     "end of the sentence anyway, because {B} owed {A} that. I kept the others out of the room. Barring the cellar "
     "door was my job that night, and I forgot."),
    ("*", "chi Anokid Bnokid", "THE WHEELBARROW",
     "{B} ended it for {B_his} {A_rel} in the back field this afternoon, because {A} wanted it to be {B} and nobody "
     "else. The bite on {A}'s ankle had swollen so badly that {A} could not walk, so {B} pushed {A} out there in the "
     "wheelbarrow, talking the whole way about the crops and the leaking roof. At the end of the row {A} said, "
     "\"Good.\" {B} pushed the empty barrow home and then went straight up to fix the roof, and I held the ladder."),
    ("*", "chi Anokid Bnokid", "THE SPARROW",
     "{B} ended it for {B_his} {A_rel} at dusk, before the bite {A} took on the wood run could turn {A_him}. All "
     "afternoon {A} carried a stunned sparrow around in cupped hands, one {A} had saved from the camp cat that "
     "morning. At dusk {A} opened {A_his} hands and the bird flew off over the fence. Then {A} turned to {B} and "
     "said, \"Now.\" {B} held {A} by the shoulders, and it was quick. Afterwards {B} told me the sparrow sat on the "
     "fence for a long time. I don't believe it, but I'm writing it down because {B} needs it to be true."),
    ("*", "love Anokid Bnokid", "\"WHILE I'M STILL ME\"",
     "{B} ended it for {A} in the kitchen late last night, after the rest of the camp had gone to bed. {A} was "
     "bitten on the wood run, and by last night the fever was bad. The two of them danced in the kitchen first, "
     "slowly and badly, with no music, {A}'s hot forehead against {B}'s shoulder. \"Now,\" {A} said, \"while I'm still "
     "me.\" I was at the door, and I put out the lamp. When I lit it again, {B} was sitting on the floor with {A}'s "
     "head in {B_his} lap. I made soup afterwards, and nobody wanted any, and I left it on the stove all night "
     "because I didn't know what else to do."),
    ("*", "love Anokid Bnokid", "ONE MORE SUNRISE",
     "{B} ended it for {A} on the roof at sunrise, as {B} had promised, before the bite could turn {A_him}. {A} was "
     "bitten on the arm yesterday afternoon, clearing a house on the edge of camp, and asked to see one more "
     "sunrise. So we let the two of them go up to the roof in the night, wrapped in one blanket. By the time the sky "
     "went grey, {A} was shaking in bursts and coughing wet, and said {A_he} could feel it behind {A_his} eyes. When "
     "the sun cleared the roofline, {B} did it. It was the hardest thing anyone in this camp has done this month, "
     "and the house we were clearing was my choice."),
    ("*", "love Anokid Bnokid", "A PROMISE FROM A CELLAR",
     "{B} ended it for {A} in the kitchen garden this morning, and kept a promise the two of them made years ago in "
     "a cellar in {A_from}. They were hiding in the dark with Runners banging on the floor above, and {B} said that "
     "if one of them was ever bitten, the other would do it. It was almost a joke then. {A} was bitten on the hand, "
     "picking through a ruined house for tins, and today, among the bean rows, {B} held {A}'s face in both hands and "
     "said, \"It's me.\" {A} thanked {B}. {B} is still sitting in the bean rows, and I've told everyone to leave {B} "
     "alone out there until {B} comes in."),
    ("*", "love Anokid Bnokid", "THE RING ON A STRING",
     "{B} ended it for {A} in the back field tonight, before the bite {A} took at the creek yesterday could turn "
     "{A_him}. Neither of them spoke. {A} took off the ring and pressed it into {B}'s hand, and {B} closed {B_his} "
     "fingers over it. They walked out through the back gate and across the field together. Those of us on the wall "
     "turned our backs, all of us, without anyone telling us to. {B} came back alone and is wearing the ring on a "
     "string."),
    ("*", "fri Anokid Bnokid", "THE KNIFE ON THE LEFT",
     "{B} ended it for {A} down at the shore this afternoon, with the knife {A} chose, a day after {A} was bitten on "
     "the calf in the reeds. {A} asked for the knife on the left of the rack, the one that never slips, and asked to "
     "be buried facing the water. {B} said that was a strange thing to be fussy about, and {A} grinned and said "
     "{A_he} {A_was} fussy about all of it. They walked down to the shore together, and {B} used the knife on the "
     "left. We buried {A} facing the water before dark. Nobody ever had to guess what {A} wanted, and today I was "
     "grateful for that."),
    ("*", "fri Anokid Bnokid", "{A} SANG ALL EVENING",
     "{B} ended it for {A} at the far wall tonight, a day and a half after {A} was bitten on the hand pulling a "
     "Runner off one of the kids at the creek. {A} spent the whole evening on the bunkhouse steps singing every song "
     "{A} knew, badly and out of tune, and for once nobody in the camp complained about the noise. When {A} finally "
     "stopped, {B} stood up and said, \"I'll walk you.\" The two of them went along to the far wall slowly, still "
     "arguing about the last song. The kid {A} pulled out of the creek ate supper with us tonight and does not know "
     "yet. Tomorrow I am giving that kid {A_item}, because {A} asked me to, and I'm going to explain why myself."),
    ("W", "Anokid Bnokid", "\"MAKE IT CLEAN\"",
     "{B} shot {A} at dawn behind the dog run, the morning after {A} was bitten on the shoulder by a Runner in the "
     "drainage tunnel under the south stand. {A} wanted a soldier's end, standing up, so {B} borrowed the squad's "
     "good rifle and walked {A} out there before the camp was awake. Standing straight, {A} said, \"Make it clean.\" "
     "{B} answered, \"Yes, sir,\" though {A} was never an officer, because it was the only thing {B} could think of to "
     "say. It was clean. Afterwards {B} cleaned and oiled the rifle at the armory bench and put it back in the rack, "
     "and we all pretended not to see how {B_his} hands were shaking. Isaac will want to know why the good rifle "
     "left the rack without his say, and he can ask me."),
    ("S", "Anokid Bnokid", "DONE IN THE OLD WAY",
     "{B} ended it for {A} at the shrine this evening, two days after {A} was bitten in the flooded cellar under the "
     "old net store. The Elders ruled that it must be done in the old way, at the Prophet's stone, by the one who "
     "loved {A} best, and everyone knew that was {B}. {B} knelt in the grass with {A} before the stone and said the "
     "words, while the whole village stood at the edge of the field. When it was done, the village whistled one long "
     "note together and then stopped. {B} stayed kneeling until dark. The Elders have gone back to their houses, so "
     "I will sit with {B} tonight."),
    ("*", "sib Anokid Bnokid", "THE LAST OF THE FAMILY",
     "{B} ended it for {A} with the family knife this evening, before the bite on {A_his} shoulder could turn "
     "{A_him}, and now {B} is the last of their family from {A_from}. {A} was the one who said it first, and "
     "laughed. When {B} started crying, {A} said, \"Be useful and stop that,\" and {B} stopped. They went out behind "
     "the storehouse together. Tonight {B} is eating with us, slowly, a full bowl, because {B} says there is nothing "
     "else to do. That is true, and I hate it."),
    ("*", "par Anokid Bnokid", "A NAME FROM BEFORE",
     "{B} ended it for {A} in the tool shed this morning, in the last hour before the bite could turn {A_him}. All "
     "through that hour {A} said {B}'s name over and over, softly, like counting, and {B} sat on the floor and "
     "answered every time. Near the end the name changed to one {B} had never heard, someone from {A}'s life before "
     "the outbreak, and {B} answered to that one as well. I asked {B} afterwards if that was hard. {B} said no, the "
     "hard part came after."),
    ("*", "chi Anokid Bnokid", "HANDLE FIRST",
     "{B} ended it for {B_his} {A_rel} this evening with the small knife {A} handed over, handle first, like passing "
     "the salt. {A} had been bitten clearing the old pump house, and had hidden it for a day. \"Be quick,\" {A} said. "
     "But {B} wasn't quick, and was as gentle as I have ever seen anyone be, and then it was done. The knife is on "
     "the mess table tonight, and I can't make myself pick it up."),
    ("*", "love Anokid Bnokid", "\"IT'S QUIET HERE\"",
     "{B} ended it for {A} below the wall tonight, a day after {A} was bitten on the neck pulling a Runner off the "
     "gate. {A} said, \"It's all right. It's quiet here.\" {B} did it, and then stayed kneeling beside {A} for more "
     "than an hour, until I went out and brought {B} in by the arm. {B} has not slept, and neither have I."),
    ("*", "fri Anokid Bnokid", "TEA ON THE STEP",
     "{B} ended it for {A} this morning, the day after a Runner bit {A} in the hay barn. First {B} made tea the way "
     "{A} liked it, black and far too strong, and set it on the step. {A} drank half of it and said, \"Let's walk.\" "
     "This evening the cup was still on the step, and I moved it. {B} was angry with me for an hour, and then came "
     "and thanked me."),
    ("*", "sib Anokid Bnokid", "CLOSE ENOUGH",
     "{B} ended it for {A} in the field past the east fence tonight, before the bite could turn {A_him}. {A} wanted "
     "to die in the field behind the old house in {A_from}, which is much too far, so {B} took {A} to the nearest "
     "field and said it was the same one. It wasn't, and {A} knew it, and said it was close enough. We will bury {A} "
     "at the edge of that field in the morning, and {B} has already asked to dig."),
    ("*", "par Anokid Bnokid", "NOTHING CAUGHT",
     "{B} ended it for {A} by the flooded street this afternoon, after one last hour of fishing together. {A} had "
     "been bitten on the hand the day before, pulling a cart out of the mud. They fished with two lines and one "
     "hook, and caught nothing. Then {A} put the rod down and said, \"Good day,\" and {B} did what they had agreed. I "
     "carried the rods home myself, because {B} could not stop shaking."),
    ("*", "love Anokid Bnokid", "A TERRIBLE TAILOR",
     "{B} ended it for {A} out by the wall this evening, a day after {A} was bitten through the sleeve at the well. "
     "{A} wore the shirt {B} mended last week, with its uneven stitches, and kept running a thumb along the seam. "
     "\"You're a terrible tailor,\" {A} said, and {B} agreed. Then {A} said, \"Don't stop sewing.\" They went out to the "
     "wall together and only {B} came back. Tonight {B} is mending the sleeve where the bite went through, and I'm "
     "sitting with {B} while {B} does it."),
    ("*", "fri Anokid Bnokid", "THE CIGARETTE SAVED SINCE THE FIRST WEEK",
     "{B} ended it for {A} last night outside the gate, about a day after {A} was bitten on the wood run. A Runner "
     "came out of a collapsed shed and got {A} on the forearm before {B} could drag it off, and {A} showed us the "
     "bite the moment they were back inside. Last night {B} gave {A} the one cigarette {B} had been saving for a bad "
     "night, and they shared it on the wall. When it was finished, {A} ground it out, stood up and said it was time. "
     "{B} walked {A} out through the gate and came back alone twenty minutes later. Afterwards {B} went back up on "
     "the wall and stood the rest of the night watch, and I let {B} do it."),
    ("*", "Anokid Bnokid", "THE HORSE TROUGH",
     "{B} ended it for {A} in the grey light this morning, after sitting up with {A} all night through the fever "
     "from the bite. By the end they were both too tired to tell waking from sleep. {B} did it quietly, and then "
     "washed {B_his} hands in the horse trough for a long time. I stood next to {B} the whole time, and that was all "
     "I could do."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "THE COUGH FROM THE CELLAR",
     "{A} turned in the small hours, and {B} did what had to be done. {A_He} had been coughing for a week and swore "
     "it was the damp in the bunkroom. Yesterday the cough brought up something black, and {B} knew what that colour "
     "meant, and so did {A}. It had been in {A}'s chest since the cellar at {map0}, where {A_he} went back down "
     "after the raid to fetch the medical bag that got left behind. Last night {A} lay down and asked {B} not to "
     "leave, and {B} sat on the floor by the bunk holding {B_his} {A_rel}'s hand until something else looked out of "
     "{A}'s eyes. I was the one who said that bag was worth going back for."),
    ("*", "par Anokid Bnokid", "SIX NIGHTS",
     "{A} turned on the sixth night after breathing spores near {site0}, and {B} was already standing in the doorway "
     "with the pipe when it happened. {A_He} had gone back to {site0} after a raid to fetch a crate we had to leave "
     "behind, and had gone into a dark storeroom beside it when the crate wasn't there. For four nights nothing "
     "happened. On the fifth night the breathing in {A}'s bunk turned into a rattle, and {B} didn't sleep after "
     "that. On the sixth night it became a click, and {B} crossed the room to {B_his} {A_rel} with tears running "
     "into {B_his} collar and did it. I'd like to say I would have been braver than {B}, but I would have been in "
     "the next room with the door shut."),
    ("*", "chi Anokid Bnokid", "CLOSE YOUR EYES",
     "{B} ended it for {A} last night while {A} still had enough of {A_himself} left to close {A_his} eyes when "
     "asked. {B_He} had been sitting up watching {A} sleep, the way {B_he} used to when {A} was a baby, because {A} "
     "had been coughing since the search of the sealed rooms on Sunday. Near midnight {B} saw the first sign, a fine "
     "pale thread at the corner of {A}'s mouth, and said {A}'s name softly. {A} woke and looked at {B}, and the look "
     "was almost right but not quite. {B} told {B_his} {A_rel} to close {A_his} eyes, and {A} did. I'd like to "
     "believe that made it easier for {B}, and I can see from {B_his} face that it didn't."),
    ("*", "love Anokid Bnokid", "NOT A BITE",
     "{A} turned at about two this morning, and {B} ended it in their bunk. There was no bite on {A} anywhere. When "
     "{A} kissed {B} goodnight, {B} noticed that the breath was faint and sweet and wrong, and said so, and {A} "
     "laughed it off. By midnight the bunk was shaking with fever. By two {A} was crying out in a voice that wasn't "
     "{A_hers}, and when {B} lit the lamp there was a white fuzz at the corners of {A}'s mouth. It was the spores, "
     "breathed in somewhere none of us can name. {B} told it to me in four sentences this morning, and I've written "
     "down no more than that. We checked everyone else's breath before breakfast, and I'll check them all again "
     "tomorrow."),
    ("*", "fri Anokid Bnokid", "TWO HELPINGS AT SUPPER",
     "{A} was joking at supper tonight and turned before midnight, and {B} was the one who ended it. {A_He} ate two "
     "full helpings, because it was the first real meal in a week and I wanted the people who had been on the raid "
     "to eat first. By ten {A} was hot to the touch and shaking. {B} sat on the edge of the bunk with {B_his} "
     "{A_rel}, wiping {A}'s face and talking about nothing, and watched {A}'s eyes slowly lose their focus. When it "
     "came, it came all at once, and {B} already had the hammer in hand. {A} must have breathed the spores days ago, "
     "and none of us saw it. What I keep thinking about is the second helping, because I'm the one who put it in "
     "front of {A}."),
    ("*", "Anokid Bnokid", "A LIE ABOUT A LEAKING PIPE",
     "{B} cleared the bunkroom last night with a lie about a leaking pipe, then went back in alone and bolted the "
     "door behind {B_him} to end it for {A}. By the time {B} got there, {A} was on all fours in the corner, clicking "
     "against the plaster. {B} had a blanket in one hand and a hammer in the other, and used the blanket first. We "
     "only found out this morning, when {B} came to tell me and couldn't stop shaking. I wish {B} had told us the "
     "truth, because nobody should have to do that alone, and I would have gone in too."),
    ("*", "sib Anokid Bnokid", "THE OLD NAME, ONCE",
     "{B} killed {A} with a hatchet in the dark last night, a few minutes after {A} turned. A wet gurgle woke {B}, "
     "and across the room {A} was sitting up on the bunk with {A_his} head at a wrong angle and a fine gold dust "
     "falling from {A_his} mouth. {B} said the name they used for each other as children, once, and got no answer. "
     "Then {B_he} lit the lamp and picked up the hatchet. Nobody else could have done it fast enough, and I'm glad "
     "it wasn't me, which is a terrible thing to be glad about."),
    ("*", "par Anokid Bnokid", "THE GREEN BLANKET",
     "{B} ended it for {A} with a knife last night, holding {B_his} {A_rel} wrapped in the green blanket {A} brought "
     "all the way from {A_from}. The fever had been building for three days, since {A} went down into a flooded "
     "basement after the painkillers our raid hadn't brought home. Last night the shaking started, and {B} wrapped "
     "{A} in the blanket and held on while it went through, and when {A}'s breathing turned to a click, {B} did it "
     "close and quick. Afterwards {B_he} sat on the floor and cried into the blanket until morning. We need every "
     "blanket we have, and I've told the others that one belongs to {B} and nobody is to take it."),
    ("*", "love Anokid Bnokid", "THE CLICKING THROUGH THE WALL",
     "{A} turned in the stable last night, and {B} was the one who went in to {B_his} {A_rel}. Three nights ago, "
     "when the cough started, {A} had asked to sleep out there alone so that nobody else would breathe what {A_he} "
     "{A_was} breathing. {B} lay awake on the other side of the wall every night since, listening. Last night the "
     "cough stopped and a clicking started, and then something began throwing itself against the boards. {B} took "
     "the hatchet down from its nail, went out to the stable, and said {A}'s name in the doorway before going in. "
     "That is all {B} has told us. I was the one who agreed to let {A} sleep out there alone, and I'd agree again, "
     "and I hate that."),
    ("*", "chi Anokid Bnokid", "I'M HERE",
     "{B} opened the cold-store door at midnight and ended it for {A}, who had shut {A_himself} in there when the "
     "shaking began. {A} knew exactly what was coming and chose the cold-store because it has the thickest door in "
     "the camp. {B} sat outside with {B_his} back against that door for six hours. When the scratching started, it "
     "was soft at first, in a pattern, like a child knocking to be let in, and {B} kept saying \"I'm here\" through "
     "the planks, over and over, until the sound changed. Then {B_he} took the knife and opened the door. I offered "
     "to do it instead, and {B} wouldn't let me, because {A} was {B_his} {A_rel}."),
    ("*", "fri Anokid Bnokid", "THE RAG IN THE POCKET",
     "{B} ended it for {A} just before dawn, after {A} had hidden the cough from all of us for five days. Yesterday "
     "{B} found the rag {A} had been coughing into, stuffed in a coat pocket and speckled with gold, and confronted "
     "{A} with it in the yard. {A} admitted it straight away and said {A_he} hadn't told anyone because the camp was "
     "already short of hands for the next raid. They sat up together all night with the door shut. Near dawn {A}'s "
     "breathing turned to a rattle and then a click, and {B}, {A_his} oldest friend, did what {A} had asked. I'm the "
     "one who kept saying we were short of hands, loud enough for {A} to hear it."),
    ("*", "sib Anokid Bnokid", "WHAT WE CALLED THE DOG",
     "{B} had to end it for {A} last night, after {A} turned in the bunkroom. {A} breathed spores in the basement of "
     "a house we went back into for tins, after a raid came home light, and the cough started the next morning. Last "
     "night, when {A}'s breathing changed, {B} sat on the edge of the bunk and asked {B_his} {A_rel} the one "
     "question only the real {A} could answer: what they had called the dog they had as children. {A} said "
     "\"Biscuit,\" then said it again in a voice that was wrong, and again, and then made a sound that was not a word. "
     "{B} did it quickly with the hatchet. Afterwards {B_he} came out into the hall and said the dog's name out "
     "loud, once, to nobody. I'm the one who sent people back into that basement, because the raid had come home "
     "short and I wanted those tins."),
    ("*", "par Anokid Bnokid", "BELTS ON THE BEDPOSTS",
     "{B} ended it for {A} at three this morning, after {B_his} {A_rel} turned in the bed. At midnight {A} had asked "
     "{B} to strap both wrists to the bedposts with belts, and {B} did it gently and then sat at the foot of the bed "
     "holding {A}'s ankle. The belts held until three. {B} says {B_he} {B_does}n't remember much after that, only "
     "the weight of the hammer, and then it was morning. I should have taken that hammer from {B} and done it "
     "myself, and I didn't think of it in time."),
    ("*", "love Anokid Bnokid", "THE SONG THAT BROKE OFF",
     "{B} ended it for {A} before dawn, after {A} turned in the middle of a song. {A} had been singing to {B} all "
     "night through the fever, little songs from before, the ones that kept {A_him} awake. Some time after three the "
     "voice cracked and the song stopped halfway through a line. {B} finished the line in a whisper and then did the "
     "rest. I want someone with {B} every hour of today, and I'm taking the first one."),
    ("*", "Anokid Bnokid", "THE WALK PAST THE GATE",
     "{B} walked {A} out past the gate after midnight and ended it in the field, so the camp wouldn't have to hear. "
     "The fever had started at supper, and {A} knew what it was, because {A_he} had been coughing since the day "
     "{A_he} searched a dark cellar for anything we could eat. The two of them walked out into the long grass "
     "together. {A} walked straight for a while, then not straight, and then fell. {B} knelt down beside {A} and did "
     "it with a knife. I was on the gate, so I saw them go out and saw {B} come back alone. I'm not going to ask {B} "
     "about it, but I left a hot drink and my bread ration on {B_his} bunk."),
]

POOLS["mercy.end"] = [
    ("*", "sib Anokid Bnokid", "THE THIRD NIGHT OF ASKING",
     "{A} died last night, on the third night of asking {B} to end it. There had been a hard lump in {A_his} gut, "
     "and when {medic} pressed it once and then pulled the sheet back over it without a word, the pain became all "
     "{A} could talk about. The first two nights {A} asked in jokes, so {B} could pretend it was a joke. Last night "
     "{A} said {B}'s name plainly and asked properly, and {B} went out for water and came back with something else "
     "in {B_his} other hand. Afterwards {B} sat on the step outside until the first birds. This morning {medic} told "
     "{B} it was what a good {B_rel} does, and {B} walked into the yard and threw up. I don't know if {medic} is "
     "right, and I'm not going to pretend I do."),
    ("*", "par Anokid Bnokid", "THE LAST TIME TO TUCK {A} IN",
     "{A} died in the night, and {B} was the one who did it, because {A} asked. {A_He} had been coughing blood for "
     "three weeks, and on Sunday {medic} told us that without medicine from outside it would be another month of "
     "drowning slowly in {A_his} own bed. That evening {B} tucked the blanket in around {A} the way {A} used to tuck "
     "it around {B} as a child, and {A} held {B_his} wrist and asked {B} to finish it before the worst part came. "
     "{B} stayed until morning. At breakfast {B} ate a whole bowl without lifting {B_his} eyes, and then went out "
     "and split wood until {B_his} palms blistered. I keep counting the raids since Sunday, and not one of them "
     "brought home anything that could have helped."),
    ("*", "chi Anokid Bnokid", "A WHISPER THAT ASKED",
     "{A} died this evening, and {B} did what {A} asked, even though {A} was {B_his} own {A_rel}. Whatever was "
     "growing in {A_his} lungs had worn {A} down to a whisper over two months, and this afternoon the whisper asked "
     "{B} to end it. {B} pretended not to understand, twice, and talked about the garden instead. The third time {B} "
     "said yes, and held {A_his} hand until the light was gone from the window, and I don't know what happened after "
     "that and I won't ask. {B} is sitting by the bed now with {B_his} coat still on and won't let anyone take {A} "
     "away until morning. We haven't brought home a single packet of medicine in nine days, and I sent us out on "
     "every one of those days."),
    ("*", "love Anokid Bnokid", "THE NIGHT THE MORPHINE RAN OUT",
     "{A} died last night, because {A} asked {B} to end it and {B} did. A shard of metal went into {A_his} belly on "
     "a raid, and within days the wound had turned black and started to smell, and {medic} said there was nothing "
     "left to cut away that {A} could live without. The last of the morphine ran out on Tuesday, and after that {A} "
     "screamed whenever {A_he} {A_was} awake, loud enough to be heard through every wall in {camp}. Last night {B} "
     "sat in the corridor for an hour with {B_his} hands over {B_his} ears. Then {B} went in and shut the door, and "
     "it stayed shut until dawn. When {B} came out {B_his} sleeves were wet to the elbows, and {B} went straight to "
     "the washroom and didn't come out for breakfast. We came back from the last raids without a single ampoule, and "
     "I'm the one who called them off early."),
    ("*", "fri Anokid Bnokid", "A PROMISE FROM THE OLD DAYS",
     "{A} died before breakfast, and {B} ended it because of a promise the two of them made years ago, back in "
     "{A_from}: if one of them was ever dying slowly, the other would make it quick. {A} stepped on a rusty nail a "
     "fortnight ago, and by Monday {A_his} jaw had locked so tight that {A} could only drink through a gap in "
     "{A_his} teeth, and the cramps bent {A_his} back like a bow. Last night {A} called the promise in. {B} kept "
     "saying \"not yet\" until the lamp burned out, and then {B} stopped arguing. Some people here are angry with {B}. "
     "I'm angrier about the raid where we left the medical crate behind, because I'm the one who called the retreat."),
    ("*", "Anokid Bnokid", "THE DOSE ON THE TABLE",
     "{A} died this morning, and {B} gave {A} the dose that did it, because {A} asked for it and {medic} would not "
     "say no. Shrapnel in {A_his} spine had left {A} unable to move anything but {A_his} eyes and mouth for two "
     "weeks, and the sores on {A_his} back had opened down to the bone. Last night {medic} measured out the dose, "
     "set it on the table, and went to wash instruments in the yard, which took a very long time. {B} understood "
     "what that meant, and so did I, because I was standing in the corridor and watched {medic} go. If anyone in "
     "this camp wants to blame someone, they can come and blame me first."),
    ("*", "sib Anokid Bnokid", "WITH THE WINDOW OPEN",
     "{A} died this afternoon with the window open, and {B} ended it because {A} asked {B_him} to. A wall came down "
     "on {A} on the way back from a raid and broke {A_his} back, and since then {A} could not feel anything below "
     "the chest and could hardly breathe lying down. {Medic} had nothing to give for the pain except rags soaked in "
     "cold water. This morning {A} asked for the window open so {A_he} could hear the pump and the hens and the kids "
     "playing, and {B} sat on the sill with {A_his} head in {B_his} lap while they listened. Then {B} sent everyone "
     "out of the corridor. I took the kids to the mess the long way round so they wouldn't be under that window, and "
     "they still asked me why it had gone so quiet. I didn't know what to tell them."),
    ("*", "par Anokid Bnokid", "WHAT {A} WHISPERED",
     "{A} died last night after whispering something to {B}, and {B} has not told anyone what it was. {A} had been "
     "bleeding inside for three days, ever since the truck rolled on the way back from the raid, and every breath "
     "was a fight. Whatever {A} asked for, {B} did it alone, with the shutters closed, and came out at midnight to "
     "ask me for a shovel. I dug beside {B} until two in the morning, because I wasn't going to let {B} do that "
     "alone."),
    ("*", "chi Anokid Bnokid", "A LOAF BY THE BED",
     "{A} died before supper, and {B} was the one who ended it, because {A} could no longer swallow and asked {B} to "
     "stop it before the hunger did. This morning {B} baked a loaf for {B_his} {A_rel} from the last of {B_his} "
     "flour ration and set it on the stool by the bed while it was still warm, so {A} could at least smell it. They "
     "sat with it for an hour, and then {B} sent everyone away from the door. Nobody will touch that loaf now, so "
     "tomorrow I'm taking it to the kids."),
    ("*", "love Anokid Bnokid", "THE QUIET CAMP",
     "{A} died this afternoon in a quiet camp, because {A} had asked for quiet and {B} sent most of us out to the "
     "far field to give it to {A_him}. {A} had been sick with something that turned {A_his} skin yellow and swelled "
     "{A_his} belly hard, and {medic} had told us there was no medicine for it even if we found some. {B} drew the "
     "curtains, lay down beside {A}, and read aloud from the only book left in camp, a manual for farm engines, "
     "because {A} liked the sound of {B_his} voice more than the words. When {B} reached the last page, {A} asked, "
     "and {B} did it. I was angry about being sent to the field for a whole afternoon, and I'm ashamed of that now."),
    ("*", "fri Anokid Bnokid", "THE DEBT FROM THE OLD DAYS",
     "{A} died before dawn, because {A} asked {B} to end it, and {B} owed {A} more than anyone alive. Years ago, "
     "before either of them came to {camp}, {A} carried {B} for two days on {A_his} back with a broken leg, and {B} "
     "has told that story at every meal since. This week {A} had a fever that would not come down and a hand gone "
     "black from a cut that went bad, and {medic} said the arm would have to come off at the shoulder with nothing "
     "to make {A} sleep through it and no medicine for afterwards. {A} refused and asked {B} for the other thing "
     "instead. This morning {B} told {leader} what {B_he} had done, and {leader} did not punish {B} for it. We left "
     "the last antibiotics behind at a raid site on Thursday because the crate was too heavy to run with, and I gave "
     "that order."),
    ("W", "Anokid Bnokid", "BEHIND THE KENNELS",
     "{A} died behind the kennels tonight, because {A} asked {B} to do it and {B} gave {A_him} {B_his} word. A Scar "
     "arrow went through {A_his} hip on a raid, and the wound went rotten from the inside until {A} could smell it "
     "{A_himself} and could not stand up. The dog handler let {A} lie in the kennel office, because {A} had worked "
     "those dogs for three years and wanted them close. This afternoon {A} put a hand on {B}'s wrist and asked, and "
     "{B} said yes. After dark {B} carried {A} out behind the kennels, and one of the old dogs followed and lay down "
     "at {A_his} feet. When it was over the handler came and led the dog away, and {B} sat in the yard until the "
     "sergeant made {B_him} go inside. Isaac signed for the antibiotics we asked for a week ago and they never came, "
     "and tomorrow I'm going to ask him where the fuck they went."),
    ("S", "Anokid Bnokid", "{B} ASKED THE PROPHET FIRST",
     "{A} died tonight by {B}'s hand, because {A} begged for it and {B} could not refuse any longer. {A_His} leg was "
     "crushed under a boat on the landing, and the rot set in above the knee, and {medic} had nothing for the pain "
     "but willow bark. The Elders said pain is a path the Prophet walked too, and {A} walked it for a full week "
     "without complaint. Then {A} began to beg, every hour, loud enough to be heard in the prayer house. {B} went to "
     "the shrine and asked the Prophet's forgiveness before, and went back and asked again after, and was still "
     "kneeling there when I went to bed. If I had brought home the medicine the Wolves took from us at the last "
     "raid, {A} would not have needed to beg. I pray She forgives {B}, and I pray She forgives me."),
    ("*", "sib Anokid Bnokid", "LOOK AFTER THE DOG",
     "{A} died this morning, after asking {B} to end it. The sickness in {A_his} gut had gone on for five weeks, and "
     "by the end {A} could not keep down water. Last night {A} told {B} to look after the dog, and {B} promised, and "
     "they both knew that was not what {A} was really asking. The dog lay outside the door until it was over. I know "
     "one raid with medicine in it would probably not have saved {A}, and I still wish we'd had one."),
    ("*", "par Anokid Bnokid", "YOU WERE A GOOD ONE",
     "{A} died last night, and {B} helped {A} go, because the burns from the fire in the stores had gone bad and {A} "
     "could not stand to have the dressings changed one more time. {B} pulled the sheet up to {A_his} chin and "
     "smoothed it flat, and {A} said, \"You were a good one to me.\" {B} remembers nothing after that until morning. "
     "We had no burn salve to give {A}, because we keep coming home short."),
]

POOLS["fade.ill"] = [
    ("*", "sib Anokid", "{B} CHALKED THE FEVER",
     "{A} died at dawn, between one drop of water and the next. Nobody in {camp} has a thermometer, so {B} had been "
     "chalking {A}'s fever on the wall above the bed, one line a night, and the line kept climbing until on the "
     "sixth night it ran off the top of the plank. {A} lay there with cracked lips while {B} dripped water into "
     "{A_his} mouth from a rag, a drop at a time, talking quietly about {A_from}. {Medic} says fever tablets would "
     "have held the fever down until the body won, and we haven't had fever tablets for a long time. I asked {B} if "
     "{B_he} wanted the wall washed, and {B} said no, so it stays as it is."),
    ("*", "par Anokid", "{A} COULD NOT BREATHE",
     "{A} died this afternoon, after a week in which every breath was like pulling a full bucket up a well. It "
     "started as a cough and turned into a rattle, and {medic} had nothing to give for it, because our raids kept "
     "coming home without antibiotics. {B} propped {A} on three pillows and held a bowl of steaming water under "
     "{A_his} chin. It didn't help, but it gave {B} something to hold. In the last hour {A} said {B}'s name and one "
     "word after it: \"warm.\" Tonight I put an extra blanket on every bed where someone is coughing, and tomorrow "
     "somebody goes up to fix the chimney, because the smoke has been blowing back into that room for weeks."),
    ("*", "chi Anokid", "A NAIL IN A DOORFRAME",
     "{A} died this morning from a cut on the thigh that nobody took seriously. Not long ago {A} caught {A_his} leg "
     "on a nail sticking out of the storeroom doorframe, and it bled a little, and {A} laughed about it. By the end "
     "of the week the leg was swollen tight and shining, red lines ran up toward the groin, and the smell filled the "
     "room. {Medic} opened it twice to drain the pus while {B} held the lamp and did not look away. After the second "
     "time there was nothing left to try without antibiotics, and our raids haven't brought any home. I pulled that "
     "nail out tonight, after walking past it every day since we got here."),
    ("*", "love Anokid", "{B} MOVED INTO THE BED",
     "{A} died before dawn with {B} lying beside {A_him}. When the sickness went into {A}'s lungs, {B} moved into "
     "{A_his} bed and slept with {B_his} cheek on the pillow, breathing in time with the rattle in {A}'s chest. When "
     "the rattle stopped, {B} woke, and lay there until the bed went cold. We left the two of them alone for most of "
     "the morning. Afterwards {medic} told me one course of antibiotics would have done it, and we keep coming home "
     "from our raids without one."),
    ("*", "fri Anokid", "BEAN BROTH AND A BASIN",
     "{A} died this evening, a few minutes after {B} emptied the basin for the last time. For four days {B} spooned "
     "bean broth into {A}, wiped {A_his} face, emptied the basin and talked about nothing at all, the next supply "
     "run and who was courting whom. {A} laughed once, a weak copy of the old laugh, and then slept. It was a "
     "stomach sickness from bad water, and {medic} says that with clean water and the right tablets {A} would be on "
     "{A_his} feet by now. We came home from the last raid without water tablets because I decided the food mattered "
     "more, and {B} emptied that basin twenty times because of it."),
    ("*", "Anokid", "EVERY LINE CROSSED OUT",
     "{A} died tonight of an infection in the chest that {medic} could not treat, because there was nothing left to "
     "treat it with. This afternoon {medic} brought {B} the clipboard where the clinic's stores are written down. "
     "Every line on it had been crossed out. {B} took the clipboard, sat down next to {A} and read the crossed-out "
     "names aloud one by one, as if reading them could bring something back, and then put it under {A}'s hand. We "
     "came home from the last raids with no medicine at all, and more than once I sent us after food instead."),
    ("*", "sib Anokid", "THE ROAD FROM THE WINDOW",
     "{A} died tonight of an infection that started with a splinter. The splinter went into {A_his} side on one of "
     "our raids, and {A} kept working, because we were short of hands, and it went in deep without anyone seeing it. "
     "The infection came up from underneath, slow and steady, the skin gone purple, and by the time {A} showed "
     "{medic} it was in {A_his} blood. {B} dragged the bed over to the window so {A} could see the road, and {A} "
     "watched it right to the end. I asked {B} who {A} was waiting for, and {B} said nobody, it was just the road. "
     "{A} kept working with that splinter because I said we couldn't spare anyone this week."),
    ("*", "par Anokid", "THE LAST OF THE HONEY",
     "{A} died this afternoon, and the last thing {A} said clearly was \"That's good,\" about a cup of tea. {B} had "
     "stirred the last of our honey into willow bark tea, because willow bark is all we have for a fever now that "
     "the tablets are gone, and held the cup to {A_his} mouth. {A} swallowed a little and smiled. Then {B} put the "
     "cup down and sat on the floor with {B_his} head against the bed frame until {A} stopped breathing. We have no "
     "honey now and no tablets, and three times this month I chose food over medicine when we packed up after a "
     "raid."),
    ("*", "love Anokid", "BLANKETS ON, BLANKETS OFF",
     "{A} died in the night while the fever swung between burning and shaking. {B} piled the blankets on when {A} "
     "shook and pulled them off when {A} burned, back and forth in the dark for hours. The last time {B} pulled them "
     "off, {A} didn't need them anymore. {B} folded the blankets and put them on the shelf, very neatly, before "
     "coming to wake me. {Medic} asked for fever tablets before the last raid, and we came back without any."),
    ("*", "chi Anokid", "THREE LETTERS",
     "{A} died this morning, and in {A_his} last week {A_he} dictated three letters to people in {A_from} who are "
     "almost certainly dead. {B} wrote them out in careful block capitals and read each one back, and {A} nodded at "
     "every line. Today {B} put the letters with {A_item} and has carried them around all day, knowing they will "
     "never be sent. It was an infection in the blood that started with a small cut on {A_his} hand, and {medic} "
     "could have cleared it in a week with the right tablets. We haven't brought those tablets home since the start "
     "of the month, and I have stopped pretending it was bad luck."),
    ("*", "fri Anokid", "FOUR NIGHTS ON A STOOL",
     "{A} died at dawn, at the end of the fourth night {B} spent on a stool beside the bed. {B} slept only in the "
     "gaps, chin on chest, and got up every time {A} moved. On the fourth night {A} woke up clear-eyed and asked for "
     "water, and for a moment {B} thought the fever was finally going down. It wasn't. {Medic} says that clear hour "
     "often comes near the end, when the body has used up everything it has. {B} held the cup while {A} drank, and "
     "{A} was gone before it got light. Four days of antibiotics would have stopped it, if we had brought any home."),
    ("*", "Anokid", "CAMPHOR",
     "{A} died this afternoon in the middle of a sentence about nothing, with {A_his} hand on {B}'s sleeve. The "
     "sickness had been in {A_his} lungs for a week, and we burned the last of the camphor in a tin at the foot of "
     "the bed to help {A_him} breathe. The sharp smell is still in the room, and {B} keeps going out into the yard "
     "to get away from it and then coming straight back in. {Medic} asked for camphor and antibiotics before the "
     "last raids, and we brought home neither. If anyone in {camp} has camphor put away, bring it to me tonight, "
     "because two more people in that room are coughing the same way."),
    ("*", "sib Anokid", "FORTY PACES TO THE PUMP",
     "{A} died last night, a few hours after walking to the pump one last time. In the afternoon {A} asked for it, "
     "and {B} held {A_him} up for the whole forty paces, nearly carrying {A_him} by the end. At the pump {A} drank "
     "straight from the spout, spluttering, and said, \"That's better.\" {B} had to carry {A} back, and {A} never "
     "stood up again. {Medic} says the infection in {A}'s blood needed antibiotics, and we have had none for weeks. "
     "I nearly stopped that walk, because I still thought {A} should save {A_his} strength."),
    ("*", "par Anokid", "{B}'S BIRTHDAY",
     "{A} died this evening, on {B}'s birthday. For two days {A} hadn't been awake, but this morning {B} found a tin "
     "of peaches under {A_his} pillow with a string bow tied around it. {A} must have kept it back for weeks, "
     "through all the short days, to give it today. {B} ate one slice sitting by the bed and held another to {A}'s "
     "lips, which didn't move. I didn't even know it was {B}'s birthday."),
    ("*", "love Anokid", "THE MOTH AT THE LAMP",
     "{A} died at dawn, after a night of laughing at a moth. A cut on {A_his} hand had gone bad and the fever was in "
     "{A_his} blood, and without antibiotics {medic} could only keep it clean and wait. On the last night a moth "
     "kept knocking against the lamp, and {A} watched it and laughed, and {B} laughed too until it hurt. {A} gripped "
     "{B}'s hand very hard. \"Look at that,\" {A} said. \"Tough little bastard.\" The moth was still at the lamp when "
     "{A} died, and {B} asked me to leave it alone. Before the last raid I said we could manage without antibiotics "
     "for one more week."),
    ("*", "chi Anokid", "{B}'S ROUTINE",
     "{A} died early this morning while {B} was combing {A_his} hair. For nine days {B} kept the same routine every "
     "few hours, wash, water, turn, comb, because the routine kept {B} on {B_his} feet. This morning the hair was "
     "still warm when {B} finished, so {B} washed {A}'s face again, because the routine has no last step. The "
     "infection needed antibiotics we haven't carried home since our last good raid."),
    ("*", "fri Anokid", "TOO LATE FOR THE MEDICINE",
     "{A} died yesterday, a day before {B} came back with the medicine. Someone swore that a trader two towns away "
     "had antibiotics, and our raids had brought home none, so {B} walked two days there and two days back while "
     "{A}'s fever got worse. This afternoon {B} came through the gate with the bottle and was told before {B_he} "
     "reached the door. {B} sat in the yard turning the bottle over and over in {B_his} hands until {cook} took it "
     "away. I never believed in that trader, and I should have said so before {B} left, but I wanted it to be true "
     "as much as anyone. I should also have been the one sitting with {A} at the end, and I was at the gate waiting "
     "for {B} instead."),
    ("*", "Anokid", "{A} BY THE STOVE",
     "{A} died in the middle of the night, by the stove, where we had moved {A_his} bed for the warmth. Once the bed "
     "was there, the whole room changed around it without anybody asking: people talked quietly, boots came off at "
     "the door, and one of the kids went out for wood every hour. Only {B} woke when {A} stopped breathing, and {B} "
     "sat there until morning so the others could sleep. {Medic} says ten days of antibiotics would have cured {A}, "
     "and raid after raid we came home without a single tablet."),
    ("*", "sib Anokid", "{A} DREW THE ROAD",
     "{A} died in the night, halfway through drawing the road home. With one finger {A} drew the road to {A_from} in "
     "the dust on the floor, and {B} sat on the other side of the drawing and answered {A}'s questions: left or "
     "right, how many bridges, where they stopped to sleep. The finger stopped halfway down. {B} finished the road "
     "for {A} and then sat with {A_him} until morning. I know {B} didn't sleep, because I didn't either, and we "
     "could hear each other lying awake. It was a lung sickness, and raid after raid I've brought home everything "
     "except the antibiotics {medic} kept asking for."),
    ("*", "par Anokid", "\"YOU'LL DO\"",
     "{A} died tonight, and the last full thing {A} said to {B} was \"You'll do.\" The fever had cracked {A}'s lips, "
     "so {B} rubbed kitchen grease into them and held {A_his} head up to make breathing easier. {A} looked at {B} "
     "for a long time, as if trying to remember {B}'s face, and then said it, and that was the whole speech. {B} "
     "told me tonight that it was the nicest thing {A} ever said to {B_him}, and then said {A} was never one for "
     "long speeches, and we both laughed for the first time in days. {Medic} says the infection was in {A}'s lungs "
     "and needed antibiotics we don't have, and the next raid is coming home with some."),
    ("*", "love Anokid", "THE SPOON IN THE BOWL",
     "{A} died last night, and after the burial this morning {B} found {A}'s bowl on the shelf with a spoon still "
     "standing in it. It was the last meal {A} tried to eat before the fever took {A_his} appetite. {B} washed the "
     "bowl carefully, put the spoon back in it and put it back on the shelf. That fever is the kind that tablets "
     "clear in three days, and that week we came home with bandages and no tablets."),
]

POOLS["fade.ill.kid"] = [
    ("*", "Akid kin", "PAPER BOATS",
     "{A} died yesterday, and this morning {B} carried {A}'s paper boats down to the water and let them go. In "
     "{A_his} last week {A} folded boats out of ration labels and the backs of old posters and lined them up on the "
     "windowsill, one or two more every morning, until there was a whole fleet. {B} sat by the bed every night and "
     "counted them. The morning there were no new boats, {B} sat with the fleet for a long time before calling "
     "anyone. It was a lung fever, and {medic} could have treated it with the medicine our raids kept failing to "
     "find. I walked down to the water with {B}, and on the way back I promised {B} that the next raid would bring "
     "medicine home. I have to keep that promise."),
    ("*", "Akid kin", "THE ONE SONG {B} KNEW",
     "{A} died this afternoon in {B}'s arms, while {B} sang the only song {B_he} know{B_s} all the words to. For two "
     "days {A} couldn't keep anything down, not broth, not water, not the sugar cube {cook} brought up from the "
     "stores. {B} sang the song over and over, and {A}'s lips moved along with the chorus until the end. Clean water "
     "and tablets would have stopped that sickness in a day or two, and I brought home neither."),
    ("*", "Akid chi", "THE LOOSE TOOTH",
     "{A} died in the night, and the loose tooth {A} had wiggled all week came out the evening before. The whole "
     "camp had been asking about that tooth at every meal. {B} found it in {A}'s palm this morning, small as a grain "
     "of rice, and has put it in a matchbox with {A_item}. Three days of antibiotics would have stopped the fever, "
     "and I was the one who chose what we carried home."),
    ("*", "Akid sib", "{A} LIED, {B} LIED BACK",
     "{A} died at first light, after a night of the two of them lying to each other. All night {A} told {B} the "
     "fever was getting better, that {B} should go to sleep, and that tomorrow they would go down to the river "
     "together. {A} was a bad liar, and {B} is a worse one, and {B} said \"Okay.\" They both lay awake pretending "
     "until it got light. Last week I told {B} we would have medicine soon, so I'm a liar too."),
    ("*", "Akid kin", "THE DOG ON THE BED",
     "{A} died this morning with the camp dog lying along {A_his} legs. We don't let dogs on the beds, but {A} "
     "asked, and by then nobody could say no to {A}. The dog lay there for three days, hardly eating, breathing in "
     "time with {A}, and {B} never once moved it. The fever went into {A_his} chest, because there were no "
     "antibiotics in {camp}, and there haven't been since our raids started coming home short. When it was over, the "
     "dog got up, walked out of the room and lay down outside the gate, and it is still there tonight. {B} took a "
     "bowl of water out to it, which is more than I have managed to do for anyone today."),
    ("*", "Akid kin", "THE COUNTING GAME",
     "{A} died tonight while {B} was playing the counting game with {A_him}. By the end {A} was too weak to talk, so "
     "{B} asked questions that {A} could answer by blinking: how many windows in the old school, how many steps down "
     "to the cellar, how many people at our table. {A} blinked the answers, slower and slower. The last question {B} "
     "asked had no answer, and {B} asked it softly anyway. The sickness was in {A}'s chest for a week, and there was "
     "no medicine for it, because our raids came home without any. I was in the doorway for the end, and I don't "
     "think {B} knew I was there."),
    ("*", "Akid chi", "{A}'S DRAWINGS",
     "{A} died this morning, and {B} has pinned all of {A}'s drawings over the bed. Right up until the pencil fell "
     "out of {A_his} fingers, {A} kept drawing: the camp, the wall, and a long line of stick figures, everybody in "
     "{camp}, each one with big careful hands. People stop at the drawings all day and count the stick figures to "
     "find themselves. I found myself near the end of the line, holding something that might be a bag of supplies. "
     "{A} died of a fever that needed medicine I didn't bring home, and {A} drew me carrying a bag anyway."),
    ("*", "Akid sib", "{B} CREPT IN",
     "{A} died in the night with {B} lying beside {A_him}, even though we had told {B} to sleep in the other room. "
     "The fever was high, and {medic} was worried that {B} would catch it. {B} waited until the lamps were out, "
     "crept into {A}'s bed and put an arm around {A_him}. Afterwards {B} told me the fever made {A} feel like a loaf "
     "of bread straight from the oven. In the morning it was {B} who had to call for help. {Medic} says the sickness "
     "would have passed in a few days with medicine, and we had none. Tomorrow I'm going to find out why nobody was "
     "sitting with {A} that night, and I already know part of the answer is that I had everyone out on the raids."),
    ("*", "Akid kin", "SOUP WITH A FACE",
     "{A} died in the night, and the last time {A} laughed was at a bowl of soup with a face in it. {B} made the "
     "face with a carrot nose, two beans for eyes and a smile of oil, because {A} had stopped eating and {B} was "
     "trying anything. {A} laughed once, the old laugh, and ate two spoonfuls. I was out on the raid that came home "
     "without medicine, so I missed that laugh."),
    ("*", "Akid chi", "THE FOX STORY",
     "{A} died before dawn, while {B} was telling the fox story for the sixth time. First {A} asked for it, then "
     "asked for it again, and every time {B} told it the fox did something new, until by the sixth telling the fox "
     "had learned to fly and gone off to live on the moon. {A} was asleep by then, and {B} kept going quietly to the "
     "end anyway, and when {B_he} finished, {A} was gone. It was a chest sickness that {medic} could have stopped "
     "with antibiotics, and we didn't have any. {B} wants the flying fox written down for the other kids, so "
     "tomorrow I'm going to sit with {B} and write it."),
    ("*", "Akid kin", "A SPARROW ON THE SILL",
     "{A} died this morning, a day after a sparrow landed on the windowsill by {A_his} bed. When {A} saw it, {A_he} "
     "said, \"It's come to see me,\" and {B} agreed that it must have. It stayed for most of an hour, and {A} watched "
     "it the whole time, too weak to lift {A_his} head off the pillow. The fever lasted six days, and {medic} treats "
     "that kind with a few days of antibiotics, but we had none, because the last raids came home without them. {B} "
     "says {B_he} will remember every feather of that bird. I'm putting crumbs on that sill, and I don't care who "
     "calls it a waste of food."),
    ("*", "Akid sib", "TO THE WINDOW",
     "{A} died this morning at the window, in {B}'s arms. {B} carried {A} there so {A} could see the yard one more "
     "time: the washing line, the open gate, the road going out. \"Big,\" {A} whispered, meaning all of it. {B} held "
     "{A} there until {A_his} weight changed, and kept holding {A_him} after that. A week of antibiotics would have "
     "cured that fever, and I haven't brought one tablet home this month."),
]

POOLS["fade.starve"] = [
    ("*", "sib Anokid", "HALF A RATION A DAY",
     "{A} died this morning, nine days after {A_he} fainted at the water pump. Day after day {A} had been tipping "
     "half of {A_his} ration into {B}'s bowl, because {B} works the heavy details and {A} thought {B} needed it "
     "more. {B} noticed the extra food and chose not to ask where it came from. When {A} fell at the pump, {cook} "
     "pushed back {A_his} sleeve, and {A_his} wrist was thinner than a child's. {A} lived nine more days and refused "
     "every spoonful unless {B} ate one first. Tonight {B} went through {A_his} things and found {A_his} ration card "
     "with every day of the month ticked off in pencil, and {B_he} {B_has} not eaten since. Half of this is on {B} "
     "for not asking. The other half is on me, because my raids are the reason there was only half a ration to give."),
    ("*", "par Anokid", "THE BIGGER HALF",
     "{A} died last night, and {B} cannot stop blaming {B_himself}. Since we started losing raids, {A} had split "
     "every ration with {B}, handed over the bigger half and said {A_he} had already eaten at the stove. {B} "
     "believed it until the other day, when {A} stood up from the stove and {A_his} knees folded under {A_him}. "
     "After that every meal began with a fight over the spoon, and {A} won most of them. Feeding {A} was my job, not "
     "{B}'s, and I left it to {B}."),
    ("*", "chi Anokid", "THREE TINS UNDER THE BUNK",
     "{A} died this morning, and when {B} went to fold {A_his} blanket, {B_he} found three tins of meat under the "
     "bunk that {A} had never opened. They were {A_his} shares from the last raids we won, the only meat anyone got "
     "lately, and {A} had kept every one for {B}, because {B} had a cough that would not go away and {A} was afraid "
     "{B} would not get through the hungry stretch. {A_He} had told us {A_he} ate {A_his} share at the trucks on the "
     "way home. {B} sat down on the floor with the tins in {B_his} lap and couldn't get up again, and {Medic} and I "
     "had to lift {B} onto the bunk. Tonight I opened one of the tins and fed {B} myself, a spoonful at a time, "
     "because {B} wouldn't touch it otherwise. If my raids had brought home more than three tins in a month, {A} "
     "would not have had to choose."),
    ("*", "love Anokid", "ONE POTATO BETWEEN THEM",
     "{A} died in the early hours, while {B} was asleep beside {A_him}. Last night the two of them had one potato "
     "between them, all that was left of their share after another raid that came home short. {A} cut it in two, "
     "pushed the larger piece across to {B} and claimed to have eaten earlier while helping {cook}. {A_He} hadn't. I "
     "watched {A} drink the cooking water instead, and I saw {B} notice and keep quiet, because {B} was too hungry "
     "to argue. This morning {B} woke up with {A}'s arm cold across {B_his} chest. Since then {B} has sat on the "
     "edge of the bunk rocking forward and back, and nobody can get {B_him} to lie down. I watched that potato get "
     "cut in half and did nothing, and I'm the one who sets the rations."),
    ("*", "fri Anokid", "BOOTS FOR A LOAF",
     "{A} died of hunger this morning, a week after trading {A_his} good boots for a loaf and giving the whole loaf "
     "to {B}. {B} had been on watch through two short weeks and was weaker than anyone, so {A} decided {B} needed it "
     "more. After that {A} went barefoot, telling everyone the boots were being mended, and the soles of {A_his} "
     "feet split open on the concrete. {B} didn't know where the boots had gone until the trader walked into the "
     "yard wearing them. I'm angry at the trader, which isn't fair, because the trader paid what boots are worth. "
     "Mostly I'm angry at {A} for not telling anybody, and at myself, because my raids are what left {A} that "
     "choice."),
    ("*", "Anokid", "LAST IN THE QUEUE",
     "{A} died this afternoon, and nobody noticed until the evening count. For weeks {A} had taken the last place in "
     "the meal queue, because the last bowl is the one that comes up thin when the pot runs low, and {A} wanted the "
     "people in front to have full ones. With the raids we've had this month, the last bowl was often just hot "
     "water. {Cook} scraped the bottom of the pot for {A} every evening and never once brought up a full ladle. I "
     "walked past {A} in that queue every night and never asked why {A_he} always stood at the back."),
    ("*", "sib Anokid", "THE LEATHER STRIP",
     "{A} died at dawn with {B} beside {A_him}, holding {A_his} hand. For days {A} had been chewing a strip of "
     "leather between meals, the way {A_he} did on the road from {A_from}, because the chewing kept the hunger quiet "
     "when there was nothing else, and there has been nothing else since our raids started coming home short. The "
     "other day {B} took the leather away and made {A} drink a full cup of broth. {A} was so angry that {A_he} threw "
     "the cup at the wall, and then cried and drank the second one. It was already too late, because {A_his} body "
     "could no longer use the food. Before we wrapped {A}, {B} put the leather strip back into {A_his} hand. {B} "
     "should never have had to watch {B_his} {A_rel} chew leather to stay alive, and it was my four bad raids that "
     "made {B} watch it."),
    ("*", "par Anokid", "THE SEED CORN",
     "{A} died of hunger last night with a jar of seed corn on the shelf above {A_his} bed. That jar is our planting "
     "stock, and {A} was the one who filled it, a cob at a time, from every raid that brought anything home at all. "
     "When the stores ran out, {B} took it down to grind for {A}, and {A} took it out of {B}'s hands and put it "
     "back. {A_He} said that if we eat the seed there is nothing to plant, and then everybody starves instead of one "
     "old fool. Every night after that {B} lay beside {A} listening to {A_his} breathing get thinner, and the jar "
     "stayed where it was. This morning {B} carried it to the stores and handed it to {cook} without looking at it. "
     "I could have overruled {A}, and I didn't, because I knew {A} was right about the seed. I'm still not sure that "
     "was a good enough reason."),
    ("*", "chi Anokid", "NOT HUNGRY",
     "{A} died this morning, and {B} has lost the only child {B_he} had left. For days now we have eaten bark soup "
     "with one onion in the pot, because the last raids came back with nothing worth cooking. Every night {A} served "
     "{B}'s bowl first, fished out the onion and gave it to {B}, then said {A_he} {A_was} not hungry and sat with an "
     "empty cup. {B} believed it, because {A} had always been the one who ate least at any table. Yesterday {A} "
     "could not get up off the sleeping mat, and {Medic} said {A_his} heart was giving out. {B} sat beside {A_him} "
     "all night with that evening's onion in {B_his} fist, trying to make {A_him} eat it. I am the one who decided "
     "we could live on bark soup for a week, and {A} paid for it."),
    ("*", "love Anokid", "HOLLOW",
     "{A} starved to death in the night, and {B} only understood how hungry {A} was the night before. {B} put a hand "
     "on {A}'s belly in the dark and it was hollow, the skin pulled tight. \"You said you ate,\" {B} whispered. \"I "
     "did,\" {A} said. \"Yesterday.\" For weeks {A} had been giving half of {A_his} bowl to {B}. Tomorrow I'm sitting "
     "with {B} at supper until {B} eats."),
    ("*", "fri Anokid", "THE GOOD GRAINS",
     "{A} died in the storeroom tonight, at the table, with a little heap of sorted grain in front of {A_him}. The "
     "last sack in the store was half rotten, green at the edges, and it was all our last raid brought home. {A} "
     "spent the evening sorting it grain by grain with a knife tip and pushing the good ones across the table to "
     "{B}, {A_his} oldest friend, and {B} kept pushing them back, the same way they had been fighting over their "
     "bowls all week. Around midnight {A} laid {A_his} head on {A_his} arms and stopped answering. {B} shouted for "
     "{Medic}, but it was over before anyone got there. Afterwards {B} swept the good grains into a cup, gave the "
     "cup to {cook} for the children, and then went out into the yard and threw up. I let one rotten sack be the "
     "whole return from a raid, and that is why two friends were fighting over green grain at midnight."),
    ("*", "Anokid", "THE LAST WATCH ON THE WALL",
     "{A} died on the wall last night, sitting against the parapet with the signal horn across {A_his} knees. Even "
     "though {A_he} could barely climb the ladder, {A} had asked for a night watch, because three raids that brought "
     "home almost nothing have left us short of food and short of hands, and {A_he} said a hungry person on the wall "
     "is still better than an empty post. {B} came up to relieve {A} at four and found {A_him} with {A_his} eyes "
     "closed, and thought {A_he} had fallen asleep on duty and shook {A_him} hard by the shoulders. Since then {B} "
     "has told me over and over that the last thing {B_he} did for {A} was shake {A_him}. I wrote {A} onto that "
     "roster myself. I should have taken {A_him} off it a week ago, when {A_he} first needed two tries to get up the "
     "ladder."),
    ("*", "sib Anokid", "LOGS FOR THE STOVE",
     "{A} died of hunger out at the woodpile this morning, and {B} found {A_him} lying among the logs. Every day {A} "
     "had gone out gathering wood on legs that could hardly carry {A_him}, because {A} said it was the one job "
     "{A_he} could still do, and nobody wanted to take it away. Our raids have come home short for days now, and {A} "
     "was eating less than anyone. {B} carried {A} in, then went back out and brought in every piece of wood {A} had "
     "cut before letting anyone comfort {B_him}. We burned that wood tonight, and tomorrow nobody goes out to the "
     "woodpile alone."),
    ("*", "par Anokid", "THE CANDLE BEFORE THE BREAD",
     "{A} died of hunger two days after we ate the last of the bread. Before that last loaf, {A} lit a candle the "
     "way {A_his} family did in {A_from} and said grace in a language {B} doesn't speak, and {B} said \"Amen\" anyway. "
     "Tonight {B} lit the candle again over an empty plate. Tomorrow I'm not coming home without flour."),
    ("*", "love Anokid", "WATER AND SALT",
     "{A} died of hunger in the night. For the last week {A} and {B} had been eating boiled water with a pinch of "
     "salt and calling it porridge, and laughing about it, because our raids were bringing home almost nothing and "
     "the joke was all there was in the bowl. By the end of the week neither of them was laughing. They were joking "
     "about my raids, and I laughed along."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "A TIN CUP AT EVERY DOOR",
     "{A} died this morning with a tin cup still in {A_his} hand. Since the start of the month {A} had carried that "
     "cup everywhere and held it out politely at every door in camp, and everybody put something in it, mostly "
     "water, sometimes a spoonful of broth, because our raids have brought home so little that nobody had more to "
     "give. {B} followed {A} from door to door and watched the line in the cup go down as {A} sipped. Last night {A} "
     "fell asleep holding it, and {B} sat up beside {A_him} until dawn. Every door in camp opened for that cup. None "
     "of us had enough to fill it, and filling it was my job."),
    ("*", "Akid kin", "BARK SOUP CALLED STEW",
     "{A} died at dawn, and {B} was still telling {A_him} it was stew. For three weeks the only thing in the pot was "
     "boiled bark with a little salt, because our last raids brought home nothing we could cook, and {B} called it "
     "stew every night so {A} would eat it. {A} played along and ate it very seriously with the big spoon. By the "
     "third week {A} was too weak to hold the spoon, so {B} fed {A_him} and went on calling it stew to the end. I "
     "would have told the same lie, and I'm the reason {B} had to."),
    ("*", "Akid chi", "THE RING FOR TWO TINS",
     "{A} died this evening, ten days after {B} traded {B_his} wedding ring for two tins of meat. Our raids came "
     "home empty three times that week, so {B} took the ring to a trader at the gate, because {A} had stopped asking "
     "for food, and that frightened {B} more than the crying had. The two tins lasted ten days, a spoonful at a "
     "time, all of it for {A}. When they ran out, {A} lay in the bunk very light and very quiet, and {B} lay beside "
     "{A_him} and sang to {A_him} every hour until {A} stopped breathing. Tonight {B} asked me if {B_he} should have "
     "traded the ring sooner. I told {B} the truth: two more tins would not have saved {A}, but two good raids would "
     "have, and the raids are my job."),
    ("*", "Akid sib", "THE LAST SLIVER OF BREAD",
     "{A} died last night, and the last piece of bread in the bunk room was still lying on the blanket between {A} "
     "and {B}. After a week of raids that came home short, that half slice was all the two of them had left. {A} "
     "held it out to {B}, and {B} said {B_he} {B_was} full, and both of them knew it was a lie. They tore it in half "
     "again and again until one sliver was left that neither would touch. In the end I put it in {A}'s mouth myself, "
     "and it was not enough, and I knew it would not be."),
    ("*", "Akid kin", "PANCAKES IN THE DARK",
     "{A} died last night while {B} was telling {A_him} about pancakes. All that week {A} had been too weak to get "
     "up, and every night after lights out {A} asked {B} to describe a meal, because hearing about food was the only "
     "thing that let {A_him} fall asleep. Eggs, bacon, sugar, and then {A} would ask, \"What else?\" Last night {B} "
     "got as far as a mountain of pancakes with syrup, and {A} stopped asking. {B} didn't move from the bunk until "
     "morning. We came back again and again with nothing for the kids, and {A} fell asleep for the last time "
     "listening to food I couldn't bring home."),
    ("*", "Akid chi", "THE PLATE ON THE SHELF",
     "{A} has been dead a week now, and every night {B} still sets out a plate for {A_him} on the shelf above the "
     "bunk with a crust of bread on it. The mice take the crust and {B} puts out a new one. Nobody has asked {B} to "
     "stop, because we all remember that {A} died asking for bread at the end of a week when our raids brought none "
     "home. I've started saving my own crusts so {B} doesn't go without to fill that plate."),
    ("*", "Akid sib", "THE EMPTY HONEY JAR",
     "{A} died this afternoon, a few hours after {B} found {A_him} something sweet. All morning {A} had asked for "
     "something sweet, because {A_he} remembered honey from before, and there was none in camp, since our raids have "
     "brought back nothing but beans and flour for weeks. {B} dug out an old honey jar from the storeroom that had "
     "been empty for a year, warmed it in hot water, scraped the inside with a spoon and held the spoon to {A}'s "
     "mouth. \"It tastes like nothing,\" {A} said. {B} told {A_him} that is how you know it's the good kind, and {A} "
     "smiled and went to sleep. The jar is on {B}'s shelf now. There was honey in the back rooms of a raid site we "
     "left early last week, and I called the crew back to the trucks before anyone had searched them."),
    ("*", "Akid kin", "FIVE APPLE PIPS",
     "{A} died this week, and two of the five apple pips {B} planted for {A_him} have come up behind the stable. The "
     "last apple in camp came home from a raid a month ago, and {A} chewed the core down to the pips because there "
     "was nothing else, and {B} saved them. After that our raids brought home flour and little else, and {A} never "
     "got another apple. {B} waters the seedlings every morning before work. I'm keeping the goats off them myself, "
     "and the next time a raid site has apples, every one of them comes home."),
]

POOLS["fade.elder"] = [
    ("*", "Aelder", "{A}'S TWEED COAT",
     "{A} died this morning in the tweed coat {A_he} had worn since before the outbreak, the one with leather "
     "patches on the elbows. For days {A} had been sick with a chest we had no medicine for, because the last raids "
     "brought none home. On the last night {B} tucked the coat around {A}'s knees and listened to stories about the "
     "old days, trains and radios and a woman in {A_from} who sold peaches from a cart. {B} asked to keep the coat, "
     "and at first I said no, because it is the warmest coat in {camp} and the night watch needs it. Then I watched "
     "{B} fold it on the bed, smoothing the sleeves flat, and I changed my mind. The watch will have to manage."),
    ("*", "Aelder", "{A} TALKED ABOUT TRAFFIC LIGHTS",
     "{A} died before morning, and {A} was the last person in {camp} who remembered traffic lights. The cough had "
     "been in {A_his} chest for a week, and the medicine {medic} needed for it was never in the packs we carried "
     "home. On the last night {A} talked to {B} about traffic lights in a thin, happy voice: red, then green, then "
     "amber, and everyone waiting at the corner for no reason at all. {B} turned the lamp down and asked what they "
     "were all waiting for. \"Nothing,\" {A} said. \"That was the wonder of it.\" {B} held {A_his} hand until it went "
     "cold. We came home from raid after raid without a single packet of medicine, and now nobody here can tell me "
     "what a traffic light looked like."),
    ("*", "Aelder", "THE BOOT MENDER",
     "{A}, who mended every boot in {camp}, died yesterday. The fever came after so many days of thin soup, because "
     "our raids kept coming home with half of what we need, and {A}'s old body had nothing left to fight it. In the "
     "morning {A_his} hands lay still on the blanket, spotted, with swollen knuckles, and {B} picked one up and said "
     "{B_he} could tell {A_his} stitches from anyone else's in the dark. After {A} died, people came to the door one "
     "after another, each holding a pair of boots, to show {B} the stitches {A} had put in them, and {B} looked at "
     "every pair. My own boots are coming apart at the heel, and nobody else here knows how to fix them, so tomorrow "
     "{B} and I are sitting down with {A}'s awl to work it out."),
    ("*", "Aelder", "{A} COUNTED THE YEARS",
     "{A} died a little after midnight, a few hours after asking to be carried outside one more time. For a week {A} "
     "had been failing, eating less every day so that there would be more for the younger ones, because our raids "
     "kept coming home short. In the afternoon {B} and I carried {A} out in a chair and set {A_him} down by the "
     "gate, where {A_he} could see the road. {A} counted the years since the outbreak on the fingers of {A_his} good "
     "hand, lost count twice, laughed at {A_himself} and started again, and got to twenty-five. {B} carried {A} back "
     "in alone and sat with {A_him} until {A_he} stopped breathing. {A} gave away half of every meal for a week, and "
     "I let {A_him} do it, because it meant one less bowl for me to find."),
    ("*", "Aelder", "FORTY-ONE PEBBLES",
     "{A} died this morning, and in {A_his} coat pocket {B} found a bag of grey river pebbles, one for every person "
     "{A} had buried since the outbreak. There were forty-one. {A} had a cough for days that settled into a fever in "
     "the chest, and {medic} had nothing left to give for it, because our raids kept coming home without medicine. "
     "{B} laid the pebbles out in a row on the floor and counted them over and over, and then went out to the yard "
     "and picked up one more. We will bury {A} with the bag tomorrow. I know where most of those forty-one came "
     "from, and I know that the forty-second is partly mine."),
    ("*", "Aelder", "THE CHILDREN SAID GOODBYE",
     "{A} died this evening, after the children came in one by one to say goodbye. They asked what children ask, if "
     "it hurts and where you go. {A} answered each of them slowly and seriously and closed {A_his} eyes after the "
     "last one left. {B} swears {A} had been practising those answers all week. The fever took {A} in four days, "
     "because we had nothing to give for it. I hope {B} is right about the practising, because it means {A} knew and "
     "chose to spend the end on them."),
    ("*", "Aelder", "THE BREAD RECIPE",
     "{A} died last night, still correcting the bread recipe {A_he} {A_was} dictating to {cook}. Until {A_his} hands "
     "got too stiff, {A} had done the baking for {camp}, and {A_he} wanted the recipe written down properly before "
     "the end. Every few lines {A} made {cook} read it back, and stopped {cook} with \"Too much salt\" and \"Not that "
     "long in the oven.\" {B} sat by the bed and held the lamp so {cook} could see the page. It was a fever {medic} "
     "could have treated with the antibiotics we didn't bring home this week. The recipe is pinned over the oven now "
     "with the salt cut by half, and tomorrow we bake it, if I come home with flour."),
    ("*", "Aelder", "{A} AND THE OLD DOG",
     "{A} died this morning, a day after {A_his} old dog. They were the two slowest members of {camp}, and the short "
     "rations hit them both hard, because {A} kept sharing {A_his} bowl with the dog. The dog died yesterday "
     "afternoon in its basket, and {A} looked at it for a long time and said, \"Well, that's that,\" to the empty "
     "room. This morning {B} found {A} dead in the bed beside the basket. We buried them together in the afternoon, "
     "and when some people said a dog should not lie next to a person, I told them it was my decision. If our raids "
     "had brought home enough, {A} would never have had to choose between feeding {A_himself} and feeding the dog."),
    ("*", "Aelder", "{A}'S CHAIR",
     "{A} died this week in the chair by the window, where {A_he} had sat every day since we came here, watching the "
     "yard. Too old for the raids, {A} counted us out and counted us back in, and always knew who was missing before "
     "anybody said it. Whenever we came home short, {A} ate half a bowl so that the kids could have whole ones, and "
     "when the fever came, {A_his} body could not hold out. {B} won't let anyone move the chair. Somebody needs to "
     "sit in it and count us back in, so tomorrow I'm asking {B} to do it."),
    ("*", "Aelder", "{A} TOLD IT ALL IN ORDER",
     "{A} died in the night, and on {A_his} last evening {A_he} told {B} the story of {A_his} whole life, in order. "
     "It started in {A_from} and went through the outbreak, the quarantine zone, the long walk here, the children "
     "{A} lost and the ones {A} kept alive. It took until the lamp burned out, and {B} sat on the floor and didn't "
     "interrupt once. The cough had been in {A}'s chest for ten days, and {medic} could do nothing without the "
     "medicine we kept failing to bring home. This morning {B} tried to write it all down and gave up after a page, "
     "because {B_he} could not remember how it started. I should have been there to hear it too, but I was at the "
     "gate counting what we had brought back, which was almost nothing."),
]

POOLS["lone.lost"] = [
    ("*", "C Anokid", "NOBODY WAITED UP",
     "{A} didn't come back from {map} today, and none of us noticed until supper. We got back at dusk, tired and "
     "loud, and it wasn't until the bowls were going round that {C} asked where {A} was and nobody could say. "
     "Everybody thought {A} had been on the other truck. {C} went to {A}'s bunk by the door, the one with {A_item} "
     "hung beside it, and sat down on it so that at least somebody was waiting. I sat with {C} until midnight. I'm "
     "supposed to count everybody onto the trucks before we leave, and today I didn't do it."),
    ("*", "C Anokid", "THE LIST UNDER THE PILLOW",
     "{A} didn't come home from {map} today, and tonight {C} found a list under {A}'s pillow of everything {A} had "
     "ever borrowed in camp. Every item has the name of its owner and a tick when it went back: a saw, two needles, "
     "a lantern, {C}'s good knife. Three things have no tick yet. {C} wanted to take them back to their owners "
     "tonight, and I said no, because returning them means we've decided {A} is not coming back. {C} put the list "
     "back under the pillow. Nobody touches {A}'s things until we've searched {map}, and that starts at first light."),
    ("*", "C Anokid", "THE BLANK LINE ON THE ROLL",
     "{A} didn't come home from {map} today, and nobody saw what happened. {C} read the roll at supper and stopped "
     "at {A}'s name, because there is a mark for present, a mark for hurt and a mark for dead, and none of them fit. "
     "Somebody at the back said to put {A} down as dead, and {C} put the pen down instead and said nobody had seen "
     "{A} fall. The line is blank for tonight. Tomorrow {C} and I are going back to {map} to find out which mark it "
     "should be."),
    ("*", "C Anokid", "CARRY THIS, I'LL CATCH UP",
     "{A} didn't catch up today. As we pulled out of {map}, {A} pushed {A_his} pack into {C}'s arms, said \"Carry "
     "this, I'll catch up,\" and went back in, because one of the water filters had been left behind and we have only "
     "two. {C} has had that pack at the foot of {C_his} bunk all evening, with {A_item} sticking out of the flap, "
     "and keeps getting up to check the gate. No filter is worth {A}, and I let {A} go back for it alone."),
    ("*", "C Anokid", "A PORTION BY THE STOVE",
     "{A} didn't come back from {map} today. On the way out to the trucks {A} was at the back of the line, and when "
     "we counted at the trucks, {A} wasn't there. We waited until the light started to go and then had to leave. "
     "{Cook} kept {A}'s portion warm at the side of the stove all evening, and at midnight {C} ate it so it wouldn't "
     "spoil and said sorry to the empty bunk while doing it. We go back at first light, and I'm the one who counted "
     "too late."),
    ("*", "C Anokid", "THE HOUR IN THE ORCHARD",
     "{A} didn't come back from {map} today, and at dusk {C} went to the orchard anyway. Every evening {A} sat under "
     "the third tree from the wall for an hour, eating {A_his} bread slowly to make it last, and laughed at anyone "
     "who tried to sit too close. {C} went there tonight at that hour, because if {A} had found a way home, that is "
     "where {A} would go first. I went with {C}, and we stood there until it was too dark to see the wall, and then "
     "I made {C} come in."),
    ("*", "C Anokid", "THE DOG AT THE GATE",
     "{A} hasn't come back from {map}, and the dog {A} always fed from {A_his} own bowl has been sitting at the gate "
     "since the trucks came in. It won't eat and won't come in when it's called. After supper {C} took a blanket out "
     "and sat beside it. I let them both stay out past curfew, and I took the gate watch myself so that nobody would "
     "make them come in."),
    ("*", "C Anokid", "THE STORY WITH NO END",
     "{A} didn't come back from {map} today, halfway through a story. Last night at the fire {A} was telling the "
     "kids about {A_from}, about the night the whole street flooded and the neighbours rowed to each other's houses "
     "in bathtubs, and {A} stopped at the best part and promised to finish it tonight. The kids came to the fire "
     "tonight and asked {C} where {A} was. {C} told them the truth, that {A} hadn't come back with the trucks, and "
     "one of them asked if {C} knew the ending. {C} said they would wait for {A} to tell it. I hope {C} is right, "
     "and tomorrow we go to look."),
]

POOLS["lone.walkout"] = [
    ("*", "C Anokid", "A BUNK STRIPPED CLEAN",
     "{A} left in the night and took nothing with {A_him}, not even a blanket. {C} found the bunk stripped to the "
     "boards and the floor beneath it swept. {A} had stopped eating more than half of {A_his} bowl a week ago and "
     "gave the rest to the kids, and when {C} asked why, {A} said that {A_he} {A_was} no use on the raids and the "
     "food should go to people who were. {A} walked out in the clothes {A_he} had on, without even a coat. I put {A} "
     "on the trucks only once last week, and I think that is when it started."),
    ("*", "C Anokid", "THE GATE LEFT OPEN",
     "The gate was a hand's breadth open this morning, and {A}'s bunk was empty. {C} followed the footprints in the "
     "mud down the road as far as the first bridge, and they were {A}'s, with the worn-down left heel, and they did "
     "not turn back once. {A} had been saying for days that {A_he} could not face another week of half rations and "
     "another raid coming home short. {C} came back, told the watch to shut the gate, and then asked them to leave a "
     "lamp burning beside it. We can't spare the oil, but I'm letting it burn tonight."),
    ("*", "C Anokid", "THE LAST SHARE OF BREAD",
     "{A} left in the night and left {A_his} whole share of bread on the shelf with a scrap of rag on top, which "
     "here means it is for whoever finds it. {C} found it at dawn and took it, and later wished {C_he} hadn't. We've "
     "been on short rations for days because the raids keep coming home light, and {A} said more than once that one "
     "less mouth would help. {C} split the bread with me, and I ate it, and I'm writing down that I ate it."),
    ("*", "C Anokid", "{A} PUT EVERYTHING IN ORDER",
     "{A} left the camp in the night, and {C} saw it coming and told no one. Yesterday {A} gave {A_item} away, paid "
     "back the two cigarettes {A} owed the gate guard and fed the dog twice. {C} noticed all of it and thought {A} "
     "was only having a good day. {A} has been eating less and less since the hunger started, and twice last week "
     "said out loud that the camp would do better with one mouth fewer. This morning the bunk was empty and the "
     "blanket folded. I'm angry that {C} didn't say anything, and angrier that I heard {A} say those words and "
     "walked past."),
    ("*", "C Anokid", "{A} WALKED OUT IN THE NIGHT",
     "{A} walked out of {camp} last night, and nobody knew until {A_his} name got no answer at the morning count. "
     "{C} had the last watch at the gate and saw {A} go, a little after two, with a water bottle and nothing else, "
     "and let {A_him} through because {A} said {A_he} {A_was} going to check the snares by the road. {A} had not "
     "eaten a full meal in days. Ever since the raids started coming home short, {A_he} had been sliding the bread "
     "from {A_his} plate onto the kids' plates, and two nights ago {A_he} told {C} that one less mouth would help "
     "the camp more than anything {A_he} could carry home. {C} only remembered that this morning, standing at the "
     "empty bunk with {A_his} blanket folded square on it. {C_He} walked the road outside the gate twice before noon "
     "and found the snares untouched. We stopped looking at dark because I can't spare more people out there. I sent "
     "us home short day after day, and {A} left so the rest of us could eat."),
    ("*", "C Anokid", "A SONG ON THE ROAD",
     "{C} heard {A} humming on the road last night, walking away from the camp, and did not call out. {C} was on the "
     "wall and knew the tune, and stood there listening until it was gone. This morning {A}'s bunk was empty. {C} "
     "says {A} had the right to go. I think {C} was wrong, and I said so, and now neither of us is speaking to the "
     "other."),
    ("*", "C Anokid", "SOMEONE IN {A}'S PLACE",
     "{A} walked out of the camp last night, and tonight a newcomer sat down in {A}'s place at the fire as if it "
     "were any other place. {A} left because {A} could not stop blaming {A_himself} for the people we lost last "
     "week, and nothing any of us said made it better. Nobody told the newcomer whose place it was. I almost did, "
     "then looked at {C}, who sat next to {A} every night for weeks, and {C} looked tired, not angry. Later {C} told "
     "me {C_he} had expected to mind much more, and that not minding was worse. I don't know what to say to that."),
    ("*", "C Anokid", "THE KNIFE BY {C}'S BOWL",
     "{A} left in the night, and the good knife {A} always carried was lying beside {C}'s bowl at breakfast. {C} had "
     "stopped {A} from walking into the river once before, and the knife was {A_his} way of saying thank you. {C} "
     "cut the bread with it this morning and then had to go outside. We needed another pair of hands far more than "
     "another knife, and I should have seen how low {A} had sunk."),
]

POOLS["lone.attack"] = [
    ("*", "C Anokid", "SAYING THE NAMES",
     "The {enemy} came over the east wall at first light today, and {A} was one of the four we lost. {A} was on the "
     "walkway when the first of them reached the top, and took a blade under the collarbone before {C}, two posts "
     "along, could get there. We drove them back over the wall within the hour. Tonight {C} walked the whole length "
     "of the wall with a lamp and said the names of our dead at each place where one of them fell. {A} had nobody "
     "here close enough to say it, so {C} said {A}'s name twice, once for us and once for whoever should have been "
     "there to say it. I put {A} on that stretch of wall myself, because I thought the east side was the quiet one."),
    ("*", "C Anokid", "A NOTCH IN THE GATEPOST",
     "{A} died at the gate this morning, holding it shut with {A_his} shoulder while two others dropped the bar. The "
     "{enemy} were firing through the gap, and {A} was hit twice and kept pushing until the bar was down. Tonight "
     "{C} cut a notch in the gatepost at the height of {A}'s head. I walked past {A} at that gate every day and "
     "never once asked where {A} came from."),
    ("*", "C Anokid", "NOBODY CAME FOR {A}",
     "{A} died this afternoon in the doorway of the store, keeping the {enemy} away from our food until the rest of "
     "us got there. Tonight the dead were laid in a row in the yard, and every one of them had somebody kneeling "
     "beside them except {A}. {C} saw it and went over. {C} closed {A}'s eyes, folded {A_his} hands on {A_his} "
     "chest, washed the blood off {A_his} face with a rag, put {A_item} in {A_his} hands and then sat down beside "
     "{A} for the night. I took the second half of the night so that {C} could sleep, but {C} stayed sitting up "
     "against the wall with {C_his} eyes open. The food {A} saved is enough for eight days, and I'm making sure the "
     "whole camp knows who saved it."),
    ("*", "C Anokid", "{A} HELD THE DOOR",
     "{A} died tonight holding the door of the bunkroom where the kids were hiding while the {enemy} were inside our "
     "walls. {A} was one of the quiet ones who ate at the end of the bench and went to bed early, and {C} says "
     "{C_he} never exchanged more than a hundred words with {A} in all the weeks {A} was here. When they came down "
     "the corridor {A} stood in the doorway with a crowbar and would not move, even after the first cut opened "
     "{A_his} arm from the shoulder to the elbow. All eleven kids came out alive. Since then {C} has told everyone "
     "who walks past what {A} did, over and over. I had {A} down as someone who would run, and that is why I never "
     "gave {A} a post on the wall."),
    ("*", "C Anokid", "A BOWL FOR {A}",
     "We buried {A} behind the stables this evening with the others who died when the {enemy} attacked us this "
     "morning. {A} was killed in the stable yard, trying to get the animals inside before the fighting reached them. "
     "Every other grave had someone from their family standing over it, and {A} had nobody, so {C} brought a bowl of "
     "the evening stew and set it on the earth, still hot. One of the camp dogs came and ate it while we stood "
     "there, and {C} said that was fine, because {A} always saved scraps for the dogs. That bowl was {C}'s own "
     "supper, so I gave {C} half of mine."),
    ("*", "C Anokid", "THE PLACE IN THE LINE",
     "There was a gap in the line at roll call tonight where {A} used to stand, because {A} died on the north wall "
     "this afternoon when the {enemy} hit us. {A} was cut down at the top of their ladder, after keeping them off "
     "the walkway long enough for the rest of us to get there. At roll call one of the young ones who has only been "
     "here three weeks stepped into the gap, and {C} opened {C_his} mouth to stop it, and then let it go. I would "
     "have stopped the kid, and I would have been wrong, because tomorrow we need every place in that line filled."),
    ("*", "C Anokid", "THE HANDPRINT ON THE BARREL",
     "{A}'s bloody handprint was on the rim of the water barrel by the gate after the attack today, three fingers "
     "and a thumb. {A} was hit in the stomach by the gate, staggered as far as the barrel and held on to it until "
     "{A_his} legs gave out, and that is where {C} found {A} when the {enemy} had gone. Tonight {C} filled a bucket "
     "to wash the print off before the kids came out for water in the morning, then stood there holding the bucket "
     "and could not do it. I scrubbed it off myself an hour later, and I'm not sorry, because the kids drink from "
     "that barrel."),
    ("*", "C Anokid", "THE HORN ON THE WALL",
     "{A} died on the wall at dawn, still holding the alarm horn. {A} was the only one in camp who could get a "
     "proper blast out of it, and when the {enemy} came out of the trees, {A} blew it again and again until the "
     "whole camp was awake and on the walls, and kept blowing it after they started shooting at the sound. {A} was "
     "hit three times on the walkway, and only the third one stopped the horn. Afterwards {C} picked the horn up off "
     "the walkway, wiped it on {C_his} sleeve and tried to blow one note. It came out as a thin, ugly squeal. "
     "Without that horn we would have woken up with them already inside, so tomorrow {C} starts practising, and I'm "
     "going to stand there and listen until {C} gets it right."),
]

POOLS["lone.bite"] = [
    ("*", "C Anokid", "A DEED DONE AT DAWN",
     "{C} ended it for {A} at dawn today, behind the stable, before {A} could turn. {A} was bitten yesterday "
     "afternoon on the shoulder while clearing the pump house outside the fence, and spent the night in the stable "
     "with {C} sitting on a bucket by the door. {A} talked for most of the night about {A_from}, the street {A} grew "
     "up on and the neighbour's dog that bit {A} as a child, until the talk turned to mumbling and the sweating "
     "started. The two of them were never friends, and {C} did it because somebody had to and {C} was awake. By dawn "
     "{A} could hardly stand, and {C} had to hold {A_him} up on the walk to the wall. {C} kept {A_item}. I'm the one "
     "who sent {A} to that pump house, so the next job outside the fence is mine."),
    ("*", "C Anokid", "THE HOUR {C} WAITED",
     "{C} saw the bite on {A}'s arm at supper today and waited an hour before telling anyone. {A} reached across the "
     "table for the bread, the sleeve rode up, and there it was, a day old, swollen and dark round the teeth marks. "
     "{A} pulled the sleeve down and looked at {C} across the table, and {C} looked away. For an hour {C} sat on the "
     "bench outside the mess, and then went and told {medic} quietly. {C} asked to be the one to do it, because {C} "
     "was the one who had told. {A} didn't fight it, and it was over before midnight. If {C} had kept quiet one more "
     "night, {A} would have turned in the bunkroom with our kids asleep around {A_him}. {C} did the right thing, and "
     "I've told {C} so, but {C} has thrown up twice since."),
    ("*", "C Anokid", "A FEVER NOBODY WANTED TO NAME",
     "{A} came home from {map} today with a bite, and it was {C} who first said out loud that the fever might be "
     "more than a fever. On the walk back the shooting had drawn infected out onto the road behind us, and {A} fell "
     "behind for a few minutes with a twisted ankle. By supper {A} was shaking and sweating, and nobody wanted to be "
     "the one to ask to see {A_his} arms. {C} asked. {A} rolled up {A_his} sleeve without arguing, showed us the "
     "bite and asked for it to be done before dark. I never saw anyone face it so calmly, and I didn't count heads "
     "on that road."),
    ("*", "C Anokid", "TO THE FIELD",
     "{C} walked {A} out to the field behind the camp at dusk today, and we heard one shot. {A} had been bitten on "
     "the forearm that morning while clearing a cellar outside the fence, and showed us straight away. Nobody close "
     "to {A} was left, so {C} offered, because nobody else stood up. {C} came back alone, washed at the pump for a "
     "long time and then asked for food, and we gave {C} the biggest bowl in the pot. I should have been the one to "
     "walk {A} out there, and I let {C} do it because I didn't want to."),
    ("*", "C Anokid", "WHO {A} ASKED FOR",
     "{A} asked for {C} at the end today, out of everybody in camp, because {C} was the one person who had ever kept "
     "a secret for {A}. A month ago {C} caught {A} slipping bread through the fence to a stray dog and never told "
     "anyone. When {A} came back from the salvage run this morning with a bite on the calf, {A} showed it to the "
     "gate guard straight away and asked for {C} by name. {C} did what was needed behind the stables, and kept "
     "{A_item}. Tonight {C} came to me and asked if somebody could still feed that dog, so I've told {C} to take it "
     "from my share."),
    ("*", "C Anokid", "BITTEN TOO LATE",
     "{A} died tonight of a bite nobody saw until it was too late. {A} was bitten on the ankle through a split in "
     "{A_his} boot on the wood run, and either didn't feel it or didn't want to, and by this afternoon the dark "
     "lines had climbed past the knee. {C} held the lamp while {medic} cut the trouser leg open, and {medic} only "
     "needed one look. {A} had only been with us a few months and had nobody close, so {C} sat outside the door "
     "until dark, because {A} asked {C} to wait until the kids were asleep, and then did what had to be done. "
     "Afterwards {C} sat on the step scrubbing {C_his} hands with sand. I signed off on that wood run, and I never "
     "checked anyone's boots."),
    ("*", "C Anokid", "THE DOGS KNEW",
     "{A} came back from {map} this evening with a bite and hid it, and the dogs knew before any of us. After the "
     "raid {A} went back alone for a bag of ammunition that had been dropped, and all the shooting had drawn "
     "infected into the place by then. {A} came back late, told us nothing had happened and went to supper. The dogs "
     "would not go near {A}, and one of them growled and backed against the kennel wall, and I told {C} to shut it "
     "up. {C} watched {A} for an hour instead, then made {A} roll up {A_his} trouser leg in front of us, and there "
     "it was, on the calf. {C} saw it through at the stable wall before midnight. The dogs were right, and I was the "
     "one telling {C} to ignore them."),
    ("*", "C Anokid", "FOUR THINGS ON A RATION CARD",
     "{A} died this afternoon, before the bite could finish what it started, and before the end {A} wrote on the "
     "back of a ration card and gave it to {C}. {A} was bitten on the neck clearing the old pharmacy, and there was "
     "never any hope with a bite that close to the head. {C} read the card once, then burned it in the stove, "
     "because {A} had asked {C} to. Afterwards {C} told me what it said: sorry to whoever has to do it, and a list "
     "of where {A}'s four things should go. The boots to the newest recruit, the knife to {C}, the blanket to the "
     "infirmary and the tobacco to anyone who wants it. I gave out all four tonight, exactly as the card said."),
]

POOLS["lone.ill"] = [
    ("*", "C Anokid", "THE SOUP",
     "{A} died of the fever tonight, and the only person who sat with {A} at the end was {C}. Nobody else in camp "
     "knew {A} well, so for five evenings {C} had brought a bowl of soup from the kitchen and sat by the bunk for an "
     "hour, holding the spoon because {A}'s hands shook too much. {A} hardly spoke. Tonight, an hour before the end, "
     "{A} said, \"Thank you for the soup,\" and {C} said it was only soup. {Medic} told me {A} needed one course of "
     "antibiotics, and we keep coming home without any. Carrying that soup was my job, not {C}'s."),
    ("*", "C Anokid", "THE SONG {C} LEARNED",
     "{A} died today of the sickness, and the last thing {A} heard was {C} humming a song from {A_from}. The two of "
     "them hardly knew each other until {C} was put on the infirmary rota last week. {A} hummed the same tune over "
     "and over through the fever, and {C} learned it by ear without meaning to. This afternoon, when {A} was too "
     "weak to hum any more, {C} sat on the edge of the bed and hummed it back, and {A} smiled for the first time in "
     "days. I was in the next bed with a bandaged hand and heard all of it. I still don't know the name of that "
     "song, and there is nobody left to ask."),
    ("*", "C Anokid", "ONE BOWL SMALLER",
     "{A} died this morning, three days after {medic} said {A} had about three days. Every one of those days {C} "
     "carried a bowl of broth to the infirmary and sat with {A} while {A} tried to get it down. This morning {C} "
     "went to {cook} and said the pot could be one bowl smaller now, and then stood in the kitchen doorway, ashamed "
     "of having said it. I told {C} somebody has to count the bowls, and {C} walked out. It was true, and I was "
     "wrong to say it to {C} today."),
    ("*", "C Anokid", "{A} GAVE IT ALL AWAY",
     "{A} died this morning of the lung sickness, after giving away everything {A} owned. Once {medic} told {A} "
     "there were no antibiotics left, {A} went round the camp in three days and handed it all out: {A_item} to one "
     "of the kids, the good boots to the newest recruit, the blanket to {C}. {C} tried to give the blanket back "
     "twice, and the second time {A} pushed it into {C}'s arms and said, \"It's only wool.\" {Medic} says a full "
     "course of antibiotics would have cleared {A}'s lungs inside a week. So {A} died under the thin infirmary "
     "sheet, shivering, while {C} slept warm under {A}'s blanket a few beds away. The last raids came home without a "
     "single packet of medicine, and I was the one who chose where we searched."),
    ("*", "C Anokid", "THE COUGH STOPPED",
     "{A} died in the night of the cough that has kept the whole bunkroom awake night after night. {C}, in the next "
     "bunk, woke because the coughing stopped. I slept through it like everyone else, and two days ago I complained "
     "to {medic} about that cough."),
    ("*", "C Anokid", "A STRANGER'S GRAVE",
     "{A} died of the sickness in the infirmary this afternoon, and nobody in camp had known {A} before {A} came "
     "here. {C} dug the grave anyway, square and deep, because {C} says a person should be buried properly whoever "
     "they were. We stood round it awkwardly while {C} said a few words about {A_from}, which was the only thing any "
     "of us knew about {A}. I recruited {A} myself, and I couldn't have said even that much."),
    ("*", "C Anokid", "THE LAST DOSE",
     "{A} died this morning because there was one dose of antibiotics left and two people sick. {Medic} gave it to "
     "the other one, who is nineteen and had only been sick for two days, and {A} was told and nodded, because {A} "
     "had heard {medic} say the same thing about the odds the day before. {C} sat with {A} through the night and "
     "held the bucket each time {A} coughed up blood. In the morning {C} carried the empty medicine box out to the "
     "stove and burned it. That box was empty because the last raids came home without medicine, and I led every one "
     "of them."),
    ("*", "C Anokid", "THE WARM BUNK",
     "{A} died of the fever before dawn, and when {C} came to strip the bunk an hour later it was still warm. We "
     "have no spare beds, so the bunk went to a newcomer tonight, and I was the one who told {C} to get it ready."),
]

POOLS["lone.starve"] = [
    ("*", "C Anokid", "A WEEK OF SKIPPED MEALS",
     "{A} died this afternoon, a week after {A} started skipping meals, and for most of that week the rest of us "
     "thought it was pride. {A} had said at supper that {A_he} didn't need charity, and after that nobody pushed. "
     "Yesterday {A} fell at the pump, and when {C} knelt to help {A} up, {C} saw {A}'s wrists for the first time "
     "without the sleeves and said they looked like twigs. {C} ran to {cook} for broth, but it was too late, and {A} "
     "turned {A_his} face to the wall and kept saying it was fine. I was one of the people who said it was pride, "
     "and I said it more than once."),
    ("*", "C Anokid", "WHERE THE SHARE WENT",
     "{A} died this morning, and tonight {C} found out where {A}'s food had been going. The kid who sleeps by the "
     "stove, the one with no family, held out the bowl for a second helping at supper and said to {cook} that {A} "
     "always gave the second one. {A} had been tipping half of every bowl into that kid's for three weeks, and the "
     "kid had promised to tell nobody. {C} sat down with the kid afterwards and told the kid {A}'s story, about "
     "{A_from} and the long walk here, so that the kid would know who it was. That kid's face is fuller than any "
     "other face in camp, and now we know why. The kid listened to the whole story and then asked if {A} would be at "
     "breakfast. I wanted to be angry with {A} for doing it in secret, and I can't."),
    ("*", "C Anokid", "CRUSTS IN THE POCKET",
     "{A} died of hunger last night, and this morning {C} found a dozen crusts in {A}'s coat pocket. {A} had saved "
     "one from nearly every meal for two weeks, dry as wood, and never eaten any of them, because {A} was keeping "
     "them for a day worse than this one. {C} soaked them in the soup tonight and gave them to the kids. I didn't "
     "tell the kids whose bread they were eating."),
    ("*", "C Anokid", "THE LAST MORNING AT THE WELL",
     "{A} died at the well this morning, after drawing the water as on every other day. {A} had been too weak for "
     "heavy work for a week, and {C} stood in the doorway watching, wanting to help and knowing that {A} would take "
     "it as an insult. The bucket came up full. {A} set it down on the edge of the well, sat down beside it to get "
     "{A_his} breath back, and never got up. {C} carried the water in afterwards. {A} had been on half rations for "
     "twelve days because I keep bringing the raids home short, and {A} still carried water for all of us."),
    ("*", "C Anokid", "THE ONLY BONE",
     "{A} died of hunger this morning. A week ago the last soup bone in camp went into the kids' pot, and {A} gave "
     "the kids {A_his} own bowl as well, and kept doing it at every meal after that. {C} saw it and let it go. Our "
     "raids have brought home no meat in nine days, and that bone was the last we had."),
    ("*", "C Anokid", "{A} NEVER ASKED",
     "{A} died of hunger today, and {A} never once asked anyone for more. When {cook} asked at the hatch who was "
     "still hungry, {A} kept {A_his} hands in {A_his} lap, so {A} never got the scrapings that went to the ones who "
     "held their bowls out. {C} noticed it weeks ago and kept meaning to say something to {cook}. Tonight {C} stood "
     "up in the middle of supper and said it out loud to the whole mess, too late. I sat across the table from {A} "
     "yesterday and saw how grey {A_his} face was, and I didn't mention it to anyone. I have no excuse."),
    ("*", "C Anokid", "WATER INSTEAD OF FOOD",
     "{A} died of hunger before morning, sitting against the water barrel by the yard tap. {A} had been too weak to "
     "walk to the mess last night, so {A} sat by the barrel, where at least there was water, and {C} brought it to "
     "{A} in a cup and stayed sitting beside {A} in the dark. The tap dripped all night. Some time before dawn {A} "
     "closed {A_his} eyes and didn't open them again, and {C} kept sitting there until the first people came out to "
     "wash. This morning {C} asked me why nobody had brought {A} food instead of water, and I had to tell {C} there "
     "was nothing left in the store to bring."),
    ("*", "C Anokid", "A CLEAN BOWL",
     "{A} died of hunger last night, and {A}'s bowl was on the shelf this morning, washed clean and tipped up to "
     "dry, though there had been almost nothing in it to wash. {C} carried it out to the burial this afternoon and "
     "filled it with the first few leaves from the garden, the only green thing in camp, and set it at the head of "
     "the grave. Nobody said anything about wasting food. The garden won't give us anything worth eating for another "
     "month, so the raids have to carry this camp until then, and they haven't been."),
]

POOLS["gone.search"] += [
    ("*", "Anokid Bnokid", "THE LAST RED STRIP",
     "{A} marked a route out of {site0} with strips torn from {A_his} red shirt, and today, deep in {map0}, the "
     "strips stopped. {B} and I followed them through four buildings and a flooded basement, one strip at every "
     "turn, which is how {A} always marks a way back for the scouts. After the fourth building there was no strip, "
     "only a torn knot of red still tied to a railing, the rest of it ripped away as if someone pulled it out of "
     "{A}'s hand. {B} stood at that railing a long time working the knot loose with {B_his} fingers. Either {A} ran "
     "out of shirt, or somebody caught {A} in the middle of tying it, and the torn knot says the second. Tomorrow "
     "two of us go back quietly to search the next building, because a whole party makes too much noise, and {B} is "
     "one of the two whether I like it or not."),
]
POOLS["gone.found.enemy"] += [
    ("S", "love Anokid Bnokid", "THE PATCH THEY LEFT BEHIND",
     "We found {A} at {site0} today. The Wolves had cut the scars out of {A_his} cheeks and stitched one of their "
     "patches to {A_his} chest, through the skin. {B} knelt beside {A} and cut the stitches out one by one with the "
     "point of a knife, washed each hole with water from {B_his} flask and said the prayer for the faithful dead "
     "once for every stitch. There were twenty-three. It took until dark, so we spent the night in a boat shed with "
     "{A} between us and carried {A_him} home this morning. {B}'s fingers were stiff and cut from the knife, and "
     "{B_he} still wouldn't let go of the oar on the way back. The Elders will want to hear everything from {B} "
     "tomorrow. I'll stand in the doorway myself and make sure they let {B} sleep first."),
]
POOLS["bite.hidden"] += [
    ("*", "par Anokid", "{A} KEPT SMILING",
     "{A} had a bite under {A_his} jaw for {nd}, and {B} put the strange smile down to nerves. {A_He} got it at "
     "{site0}, going back for a jar of lamp oil after we had left {map0}, and since then {A_he} {A_has} smiled at "
     "everyone, a stiff, crooked smile that did not reach {A_his} eyes. This afternoon the right side of {A_his} "
     "face stopped moving with the left while {A_he} {A_was} talking to {B}, and {B} pulled the collar aside. Under "
     "the jaw was the bite, with a purple bruise around it the size of a palm. {A} kept smiling at {B} the whole "
     "time, because {A_he} could not stop anymore. {B} walked {A} to the empty room at the end of the corridor, "
     "holding {A_his} hand. I thought the smile was nerves too, and I told {B} so last night."),
    ("*", "sib Anokid", "THE CUT BOOT",
     "{A} has been walking on a bitten foot for {nd}, and {B} saw the first sign and let it go. The bite is from "
     "{site0}: when we pulled out of {map0}, {A} went back for the crowbar we had left behind, because it is the "
     "only one we have. One night {B} woke up and saw {A} slitting the side of {A_his} boot with a knife to make "
     "room for a swollen foot, and {B} was too tired to ask about it and went back to sleep. Since then {A} has "
     "stood in the food line, carried water and done {A_his} watch on that foot, limping only when nobody was "
     "looking. This morning the bandage inside the boot was black, and the smell filled the room. {B} cut the boot "
     "off {A}'s foot, threw it out of the window and then sat on the bed with {B_his} face in {B_his} hands. All day "
     "{B_he} {B_has} kept saying {B_he} should have asked. So should I, because I watched {A} limp to the water "
     "barrel twice yesterday and decided it was a blister."),
]
POOLS["bite.end"] += [
    ("*", "par Anokid Bnokid", "THE QUILT FROM HOME",
     "{B} ended it for {A} on the back step at sunset, the second day after {A} was bitten fetching water from the "
     "river. {A} asked for the old quilt from home, and the two of them sat with it over {A}'s knees. When the "
     "shaking started in {A_his} hands, {A} said, \"Now.\" {B} did it, and wrapped the quilt round {A} afterwards. I "
     "told them the river path was clear, and I hadn't checked it."),
]
