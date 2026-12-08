"""Wave-2 clan lore text: the camp attacked (atk.fall) and the spores in the lungs (turned.end)."""
POOLS = {}

POOLS["atk.fall"] = [
    # ---- "*" with {enemy} (15) ----
    ("*", "sib", "THE WELL ROPE",
     "The {enemy} cut the well rope before anything else, so the camp would have nothing to fight a fire with. {A} went down "
     "the shaft hand over hand to get the bucket back. {B} leaned over the stones calling {B_his} {A_rel}'s name into the "
     "dark and got only the echo. At first light the others hauled up the empty bucket, and then {A}."),
    ("*", "sib", "A LADDER FULL OF HANDS",
     "Half the camp was passing sandbags up to the wall when the {enemy} found the weak stretch. {A} was on the top rung "
     "and {B} was on the one below, steadying the ladder with both arms. The ladder jerked once. {B} felt {A}'s boot slide "
     "down {B_his} shoulder, and nothing came after it but the sound from the yard."),
    ("*", "par", "THE LAST SACK ON THE CART",
     "{A} would not leave the grain cart, and the {enemy} did not care about grain. {B} came running with a shovel and "
     "found {B_his} {A_rel} lying across the sacks with both arms spread, as if to cover them. \"We can eat that,\" "
     "{B} said to nobody, to the yard, and hauled the sacks out from under {A} one at a time."),
    ("*", "par", "WHERE THE FENCE MET THE SHED",
     "The {enemy} came through the gap between the fence and the tool shed, the one gap {A} had been asking to have "
     "mended since spring. {A} stood in it with a pitchfork until the others got there. {B} mended the fence the following "
     "week with {A_his} own hammer, and left the pitchfork leaning in the gap where it had stood."),
    ("*", "par", "THE POT THAT WAS STILL WARM",
     "Dinner was still on the fire when the {enemy} came over the wall, and {A} was ladling it. {B} saw the ladle "
     "go down, rolling, and the pot tip, and the stew run out across the stones in the firelight. Afterwards {B} could "
     "not make anyone eat. {B} scrubbed the pot until the iron shone."),
    ("*", "chi Anokid", "THE ROOF OF THE LONG SHED",
     "{A} was up on the long shed to knock burning thatch off the ridge when the {enemy} reached the yard. {B} stood "
     "below with a bucket and shouted for {A_him} to come down. {A} looked down once, and waved the way a person waves to "
     "say a minute, and then the ridge went and took {A_him} with it. {B} still counts the steps across that yard."),
    ("*", "chi Akid", "THE CELLAR DOOR",
     "{A} had been told to hide in the root cellar with the little ones, and {A} did, and kept them quiet through "
     "the whole attack. When the smoke came down the steps {A} was the last to climb out. {B} found {B_his} {A_rel} on "
     "the top stair, not a mark on {A_him}, still holding a smaller child's sleeve."),
    ("*", "chi", "A GATE HELD OPEN",
     "{B} had told {A} a hundred times never to stand in the gate. {A} stood in it anyway, hauling the last of the "
     "herders in as the {enemy} came up the road, and swung the gate shut with {A_his} own weight a breath too late. "
     "{B} carried {B_his} {A_rel} out through the gap afterwards, and did not say it a hundred and first time."),
    ("*", "love", "A KISS AT THE GARDEN FENCE",
     "{A} and {B} were hoeing the far beds, a good way from the wall, when the {enemy} came out of the tree line. "
     "{A} said \"Run,\" and then threw the hoe, which was all there was to throw. {B} ran. Behind {B_him} the beans stood "
     "in their neat rows, and a long way off, between two of them, {A} did not get up."),
    ("*", "love", "THE LANTERN ON THE LANDING",
     "{A} climbed the watch ladder at dusk with a lantern for the night shift and a pocket full of dried apple for {B}. "
     "The {enemy} were over the wall before {A} reached the top. {B} found the lantern in the yard still burning, "
     "and the apple in {A_his} pocket, and ate it that night because there was nothing else to do with it."),
    ("*", "love", "SIX STEPS FROM THE BARRICADE",
     "They had fought side by side at the barricade for most of an hour, {B} swinging and {A} thrusting, until the "
     "{enemy} split them with a rush. {B} spun round and counted six steps between them. {B} made the six steps "
     "the way a swimmer comes up out of deep water, and arrived to find {A} already lying quiet in the straw."),
    ("*", "fri", "THE SWING OF THE WASH-HOUSE DOOR",
     "{A} and {B} were hanging sheets behind the wash-house when the {enemy} came through. {A} shoved {B} inside, "
     "dragged the door to, and stood with {A_his} back against it. {B} heard the door shake, and shake, and "
     "stop. Wet sheets hung in the yard until the next afternoon, because nobody had the heart to take them in."),
    ("*", "fri", "TWO ON THE WATER BARREL",
     "{B} had a long-handled ladle and {A} had a bucket, and the two of them put out three fires before the "
     "{enemy} found the barrel. {A} laughed, out of breath, and said {B} had missed a spot. That was the last "
     "thing said. {B} stood a long time by the barrel afterwards, and could not make {B_his} hands let go of the ladle."),
    ("*", "fri", "A HEAD COUNT AT THE POND",
     "The {enemy} had come by the pond path, where the camp never kept a watch, and {A} was the one out there "
     "fishing at dusk. {B} walked the path at first light because someone had to count the pond-side people. "
     "{B} found {A}'s line still baited and the cork bobbing, and {A} lying on the bank beside the rod."),
    # ---- "*" infected horde, no {enemy} (15) ----
    ("*", "sib", "RUNNERS OVER THE WALL",
     "The Runners came first, a dozen of them, screaming up the bank and over the wall as if there were no wall. "
     "{A} was at the gate with a cleaver, and {B} was behind with a pipe. By the time the Clickers came shuffling in "
     "after them, the yard was loud with the clicking and {B} was dragging {B_his} {A_rel} backward through the door."),
    ("*", "sib", "THE BELL THAT NOBODY HEARD",
     "{A} rang the alarm bell when the first Runner showed on the road, and kept ringing it, and that was the mistake "
     "and also the thing that saved the camp. The infected turned toward the noise. {B} watched them pour across the "
     "yard toward the bell tower and heard the ringing stop, and the clicking begin."),
    ("*", "sib", "THE PLANK OVER THE DITCH",
     "The ditch had been dug to keep the infected out, and for years it had. This time the dead ones filled it, "
     "and the ones behind walked across on them. {A} was on the plank bridge pulling it up when the Runners "
     "reached it. {B} had one end of the plank in both hands and felt the weight at the other end go slack."),
    ("*", "par", "THE LAMP IN THE WINDOW",
     "The watch sounded the horn at nightfall, and {A} stayed behind in the hall with the lamp lit in the window "
     "so the herders could find their way in. Runners came to the light instead. {B} looked back from the barn door "
     "and saw {B_his} {A_rel} standing in the glow with the lamp held up, as steady as a lighthouse."),
    ("*", "par", "BEHIND THE STACKED BENCHES",
     "{A} dragged the benches across the doorway of the mess to buy a minute. The Runners hit them like a wave, and "
     "behind the Runners something clicked, slow and patient. {B} was on the other side with the last of the "
     "children. {B} heard {A}'s voice say \"Go out the back,\" and went."),
    ("*", "par", "THE STONE IN THE STABLE",
     "A single Clicker had walked in with the horde and nobody saw it until it was in the stable. {A} went in "
     "to quiet the horses and came out with a hatchet and a torn sleeve, and a look {B} knew. {A} would not be "
     "touched. {B} sat down in the straw outside the stable door, a long arm's length away, and kept {B_his} {A_rel} company until the sun came."),
    ("*", "chi Anokid", "THE ROOF TILES GAVE",
     "The infected were on the wall by the time {A} climbed the storehouse roof to ring the bell. A slate "
     "slid and the whole row of them went with it. {B} had seen {A} climb that roof a hundred times for fun. "
     "{B} reached the foot of the storehouse as the Runners reached it, and {B} reached it first."),
    ("*", "chi", "A DOOR BLOCKED WITH A CART",
     "When the Clickers got into the yard {A} pushed the empty water cart against the door of the shed where "
     "{B} was hiding, then pushed another, then went around to draw them off. {B} sat inside among the tools "
     "listening to the clicking go away across the yard, and did not come out until it was quiet."),
    ("*", "chi", "A SHOUT FROM THE GARDEN",
     "Three Runners got through the garden gate before anyone could shut it, and {A} was in the beans. "
     "{A} yelled at the watch, loudly, not afraid, giving them time. {B} reached the garden with a pitchfork and "
     "made it clean from the gate to the shed, and found {B_his} {A_rel} between the rows."),
    ("*", "chi", "THE SHAKING LADDER",
     "The horde came up the east wall in a clot, Runners clambering over each other. {A} was up there with "
     "a long pole, pushing the ladders away. {B} held the base of the one ladder that was left, and shouted "
     "up, and {A} looked down with a wide, startled face before the Runners reached {A_him}."),
    ("*", "love", "THE ROAR OF THE CISTERN LID",
     "{A} and {B} had been sent to check the cistern lid, and they were up on it together when the infected "
     "broke over the east wall. They fought off the first of the Runners from the lid, back to back. When the "
     "Clickers came in, {A} pushed {B} off it into the gap, and put the lid down on the dark."),
    ("*", "love", "FIRE IN THE LONG HOUSE",
     "{B} had lit the signal fire at the sound of the Runners, and the Clickers came toward the smoke. {A} was "
     "in the long house waking the sleepers, door by door, and was still in there when the fire jumped the "
     "roofline. {B} stood in the yard with the torch still in {B_his} hand and watched the sparks go up."),
    ("*", "love", "ONE SMALL SOUND FROM THE BARN",
     "The horde was gone before sunrise, a trail of bodies out the gate and across the field. {B} walked the yard "
     "turning them over with a boot, one by one, looking for {A_his} jacket. In the barn, in the last stall, "
     "{B} found the jacket first, and then the rest of {A}, still holding the pitchfork, and sat down."),
    ("*", "fri", "THE ROOF-BEAM RUN",
     "{A} and {B} had always raced each other along the roof beam of the old barn, and they raced it now, "
     "with Runners screaming in the yard below, to get to the bell. {A} was the quicker, as always. "
     "{B} watched {A} reach the rope, and ring it, and reach for the second rope, and not reach it."),
    ("*", "fri", "WHAT THE CLICKERS HEARD",
     "{B} learned afterwards that {A} had taken a pot lid and a ladle to the far corner of the yard and banged "
     "them together to pull the Clickers off the children's hut. It worked. {B} came out of the hut with "
     "a child under each arm and found the corner quiet, and the lid dented, and {A} not there."),
    ("*", "sib Akid", "THE TOOL SHED DOOR",
     "The horde was in the camp for less than an hour. {A} had been sent to hide in the tool shed with the "
     "other young ones, and the shed door had held, and {A} had stayed very still. {B} opened the door at "
     "sunrise and found {A} sitting against the back wall with {A_his} knees drawn up, quiet, with a blanket pulled round."),
    # ---- W: Washington Liberation Front (30) ----
    ("W", "sib", "THE SCARS' LADDERS AT THE EAST WALL",
     "The Scars came at the stadium's east wall with ladders lashed from fence posts, and {A} was on the "
     "rampart with the dogs when the first one went up. {B} fed {B_his} {A_rel} ammunition for twenty "
     "minutes, until the ammunition and the twenty minutes ran out together. {B} remembered the smell of burnt oil."),
    ("W", "sib", "A RIFLE ON THE CONCOURSE",
     "{A} held the concourse with a rifle and a stack of magazines the length of {A_his} forearm, and the Scars "
     "kept coming up the stairs in ones and twos. {B} was reloading for {A_him} when the stack ran down. "
     "{B} took the last magazine out of {B_his} own belt and put it in {A}'s hand. Then there was only the stairs."),
    ("W", "sib", "THE CHECKPOINT ON THE SERVICE ROAD",
     "{A} had the service road checkpoint, two sandbags and a radio, when the Scars came out of the underpass. "
     "The radio said \"Contact\" once in {A}'s voice. {B} ran the whole length of the service road, a "
     "kilometre, and got there as the radio was crackling out its last static into a pool of blood."),
    ("W", "sib", "THE FLAT ROOF OF THE LOCKER ROOM",
     "{A} took the roof of the locker room with a long gun and a thermos of coffee gone cold. The Scars "
     "found {A} with a hammer at the end of a rope, from underneath. {B} came up through the hatch and "
     "found the thermos upright on the parapet and {B_his} {A_rel} lying beside it."),
    ("W", "sib", "A HAND ON THE DOG'S COLLAR",
     "The Scars loosed a pack of stolen dogs at the FOB gate, and {A} and the kennel dogs met them in a heap "
     "of teeth and fur. {B} was thrown down by the pile and saw {A} hauling a dog off a boy's throat, "
     "then a whistle from the dark, and {A} stopped hauling."),
    ("W", "par", "THE MORTAR CRATE",
     "{A} was lifting a mortar crate to the roof when the first Scar arrow found the gap in the sandbags. "
     "{B} caught the other end of the crate, and for one second the two of them carried it together, "
     "{B_his} {A_rel} breathing hard, saying \"Mind the lid.\" Then {A} let go of the crate."),
    ("W", "par", "THE BURNING TRUCK AT THE GATE",
     "The Scars had rolled a burning truck at the FOB gate, and {A} took the hose and walked in close, "
     "because the water had to be aimed. {B} stood at the control wheel and turned it, and turned it, "
     "and watched the hose go on spraying all by itself on the cobbles, long after {A} was down."),
    ("W", "par", "A RADIO CALL TO THE EAST TOWER",
     "{A} called the east tower on the radio, as {A} did every dusk, and this time the voice that "
     "answered was a stranger's, wet and cheerful, in the Seraphite tongue. {B} was standing right "
     "beside the set. {B} listened to the stranger's whistle go on over the channel, and then took the radio out into the yard."),
    ("W", "par", "THE GATE WARDEN'S LAST ORDER",
     "{A} had the gate that night, a warden of twenty years, and gave one order, loudly, to fall "
     "back to the second line. {B} obeyed, and was the one to hear {A}'s shout from the other side "
     "of the planks, and to hear the planks give. The second line held, because {A} had told it to."),
    ("W", "par", "A HELMET IN THE MUD",
     "The Scars were beaten back at dawn, and {B} went out onto the field with a stretcher and a torch "
     "to find the wounded. {B} found {A}'s helmet first, upside down in the mud, filled with rain. "
     "{B} emptied it, and went on, and found the rest of {B_his} {A_rel} twenty steps further on."),
    ("W", "chi", "THE KENNEL RUN",
     "The Scars came for the dogs first, and {A} ran the length of the kennel run unlatching the gates, "
     "so the dogs could fight. The dogs fought. {B} found {A} afterwards at the far end of the run, "
     "with a big shepherd lying across {A_his} legs, whining, and would not let anyone move the dog for an hour."),
    ("W", "chi", "THE SENTRY IN THE BLEACHERS",
     "{A} was a sentry, young and proud of the rifle, up in the bleachers when the Scars crept in under "
     "the old banner. {B} had been proud of {B_his} {A_rel} for months and had never said so. {B} said "
     "it now, to the body in the bleachers, and then said it again louder, so the others would hear."),
    ("W", "chi", "THE AMMO RUN THAT WAS TOO FAST",
     "{A} ran ammunition up the stairs to the rooftop positions, two flights, the length of the stands, "
     "because {A} was the fastest. {A} was fast enough for the first four trips. {B} was waiting at the "
     "top of the stairs on the fifth with {B_his} hands out, and the box came up, and {A} did not."),
    ("W", "chi Akid", "THE SPECTATOR TUNNEL",
     "When the alarm went, {A} did exactly what the children had been taught: down the spectator tunnel, "
     "into the old coat room, door shut, silent. The Scars did not find the coat room. But the smoke from the "
     "burning gate found it, thin and quiet, and {B} brought {A} out through the dawn into the cold."),
    ("W", "love", "THE MORTAR PIT AT MIDNIGHT",
     "{B} was reloading in the mortar pit, and {A} was spotting from the rim with the field glasses, calling "
     "ranges in a low voice. The glasses fell into the pit at {B}'s feet. {B} picked them up and called "
     "the last range back up to the rim, as if {A} might still correct it."),
    ("W", "love", "THE RING IN THE FLOODLIGHT",
     "The floodlights came on and every Scar on the field looked up, and {A} stepped out into the light to "
     "draw them. {B} had the ring in {B_his} pocket, a washer filed smooth, saved for the next morning. "
     "{B} wore it afterwards on a bootlace, and the dogs would not leave {B} alone for a week."),
    ("W", "love", "STANDING ORDERS",
     "\"Stay on the roof,\" {A} said, which was the standing order, and then climbed down anyway to drag a "
     "wounded runner out of the open. {B} watched {A_him} from the roof through the glass, with a rifle "
     "that did not fire fast enough, and then stopped looking through the glass."),
    ("W", "love", "THE BLANKET FROM THE LOCKER",
     "{A} had taken the blanket from the locker to bring {B} on watch, the blue one that smelled of oil "
     "and smoke. The Scars hit the south gate before the watch changed. {B} found the blanket on the "
     "ground under {A}, damp and still folded, and slept under it every night that winter."),
    ("W", "love", "THE SEARCHLIGHT",
     "{A} swung the big searchlight around to blind the Scars as they came out of the drainage cut, and kept "
     "it swinging, because each time it swept past, another one dropped. {B} was on the generator. "
     "Then the beam wandered off into the sky, and stayed there, pointing at nothing."),
    ("W", "fri", "TWO ON THE BELL ROPE",
     "{A} and {B} had joined the WLF the same week, and been put on the same shift, and sworn at each other "
     "ever since. In the Scar attack they stood on the same rampart, and {A} took the bell rope. "
     "{B} watched the rope go slack and said, loudly, a swear word, and then another, because {A} would have wanted it."),
    ("W", "fri", "A PACK OF CIGARETTES UNDER THE STANDS",
     "{A} had hidden a pack of cigarettes under the stands for a day when things got bad, and the Scars "
     "attacked that very evening. {B} found {A} in the passageway beneath the stands, and the pack "
     "in {A_his} breast pocket, and smoked one in the dark, coughing, and left {A} the rest."),
    ("W", "fri", "THE TRACER OVER THE FOUL LINE",
     "The tracers went out across the infield in long red lines, and {A} stood up on the dugout roof to see "
     "where they landed. {B} was shouting for {A} to get down when a Scar arrow, one of the few that "
     "came, went through the sandbags. {B} did not stop shouting for some time."),
    ("W", "fri", "WHAT THE DOGS KNEW",
     "The dogs knew before the Scars came, and began to whine at the south wall an hour before dusk. "
     "{A} took the south wall to settle them. {B} found {A} there in the dusk with the lead dog's head in "
     "{A_his} lap, and both of them looked up at {B} the same way, calmly."),
    ("W", "fri", "THE LAST CUP OF CHICORY",
     "{A} brought {B} a cup of burnt chicory on the wall, steaming, before the Scars came, and said "
     "it was terrible, and drank half of it. After the attack {B} went back up to the wall, and "
     "the cup was still on the parapet, and {B} drank what was left of it, which was terrible."),
    ("W", "", "A STRETCHER IN THE TUNNEL",
     "The medics were carrying the wounded down the south tunnel on stretchers when the Scars took the "
     "stairs. {A} stood at the foot of them with a bat. {B} heard the bat work, and then stop, and "
     "stood in the tunnel with the stretcher handles slippery in {B_his} palms."),
    ("W", "", "THE PADLOCK ON THE GATE",
     "{A} had been trusted with the gate padlock for eleven years, and in the Scar attack the lock was "
     "the only thing between the yard and the road. {A} held the shackle shut with both hands. "
     "{B} cut the lock off the gate with a bolt cutter the next morning and kept it, with {A}'s grip marks still in the steel."),
    ("W", "", "A SHORT RADIO CHECK",
     "The radio check at dusk ran down the posts in order, and {A}'s post was seventh. {B} called "
     "seventh post, twice, and then on the third call a different voice, a Scar's, said the name "
     "of the post slowly, in mockery. {B} switched off the radio and went to the east wall."),
    ("W", "", "A SHARED RATION IN THE DUGOUT",
     "In the dugout under the infield {A} and {B} split a ration tin with a pocketknife, as they had done "
     "every night that month, while the Scars threw fire at the wall overhead. {A} went up the steps "
     "to see how bad it was. {B} finished both halves of the tin, sitting there, and did not taste it."),
    ("W", "par", "THE SEARCH OF THE BLEACHERS",
     "{B} climbed the bleachers, row by row, after the Scars were thrown back, with a torch and a "
     "bad feeling. It was {B}'s {A_rel}'s old spot, high up, the one with the view of the gate. "
     "{A} was still sitting in it, rifle across {A_his} knees, chin on {A_his} chest, as if keeping watch."),
    ("W", "love", "THE LAST RADIO CALL SIGN",
     "On the radio {A} always used a call sign that was a joke between {A_him} and {B}, something stupid about "
     "a duck. In the attack the call sign came over the speaker once, quickly, \"Duck to base.\" "
     "{B} answered, and nobody answered back, and the call sign never came again."),
    # ---- S: Seraphites (30) ----
    ("S", "sib", "THE BEACON FIRE ON THE HEADLAND",
     "{A} lit the beacon on the headland when the Wolves' boats came round the point, and held the fire "
     "with a long pole while the village woke. {B} heard the horn answer from the far shore. "
     "The beacon burned the whole night, taller than any house, and {A} was not there to see it go out."),
    ("S", "sib", "THE HAMMER AT THE PALISADE GATE",
     "The Wolves' dogs came first through the gap in the palisade, and {A} stood in it with a "
     "smith's hammer, shouting the Prophet's name at them like a curse. {B} swung beside {B_his} {A_rel} until "
     "the hammer handle broke in {A}'s hand. {B} wore the head on a cord after."),
    ("S", "sib", "WHISTLE, WHISTLE, SILENCE",
     "{A} was on the north watch and whistled the warning, three short, and {B} answered from the "
     "village. Then {A} whistled once more, shakily, and stopped halfway through the note. "
     "{B} stood in the yard with the whistle between {B_his} teeth, unable to blow it."),
    ("S", "sib", "THE NETS ON THE SHORE",
     "The Wolves came ashore where the fishing nets hung drying, and {A} was among them, cutting nets down "
     "to make a barrier. {B} came running down the shingle with a boathook. The nets lay in great "
     "tangled heaps on the stones, and {A} lay in one of them, as though caught."),
    ("S", "sib", "A DOG'S CRY IN THE REEDS",
     "A hound the Wolves had brought howled in the reeds, and {A} went out among them to put an arrow into it. "
     "{B} followed with a lantern shielded under {B_his} cloak. The howling stopped. {B} found the hound "
     "dead, with an arrow in it, and a long way farther in, {B_his} {A_rel}."),
    ("S", "par", "AN APOSTATE'S KNIFE",
     "An apostate had opened the east gate from inside, and {A} met the Wolves in the opening with a machete. "
     "{B} came up behind and saw {B_his} {A_rel} fighting in the Prophet's own stance, left foot forward. "
     "It was a clean stance. The Wolves broke it with numbers, and {B} did not stop shouting the prayer."),
    ("S", "par", "THE LOOM AND THE SHUTTER",
     "{A} was weaving when the horn sounded, and finished the row before standing, because a row left "
     "half done was bad luck. The Wolves were already in the lane. {B} slammed the shutter, and the shutter "
     "held. {A} did not come in through the door, and the half-woven cloth hung from the loom."),
    ("S", "par", "THE LAST ARROW IN THE QUIVER",
     "{A} had thirty arrows when the Wolves came and one when the Wolves broke. {B} found "
     "{A} leaning against the granary wall with the last arrow still nocked and the string drawn, and "
     "had to prise {A_his} fingers off the cord one at a time to let the bow go slack."),
    ("S", "par", "A LONG WALK TO THE LANDING",
     "The Elders ordered the children carried to the boats, and {A} carried three of them, one at a time, "
     "down the steep path to the landing. {B} counted the children into the boat. On the fourth trip "
     "{A} did not appear at the top of the path, and {B} waited with the oars up until the Elders' hand fell on {B_his} shoulder."),
    ("S", "par", "THE PRAYER BEFORE THE FIRST ARROW",
     "Before every battle {A} said the old prayer in a murmur, and {B} had heard it ten thousand times and "
     "never listened. In the Wolves' attack {B} listened. {A} said it down to the last word, "
     "steadily, and {B} was still repeating it quietly an hour later, over {A_him}, in the straw."),
    ("S", "chi", "A WHISTLE OUT OF TUNE",
     "{A} was newly trusted with a whistle, and blew it badly, flat and cracking, when the Wolves "
     "came over the ridge. It was loud enough. The whole village woke. {B} heard it falter, and heard "
     "the answer from the Wolves' side, a rough laugh, and ran toward the ridge with a hammer."),
    ("S", "chi", "THE BOW LEFT BEHIND",
     "{A} went out to meet the Wolves with a bow that {B} had made, the first good one, from yew and "
     "gut. {B} found the bow lying on the village green afterwards, the string snapped, with a notch in "
     "the wood where it had stopped an axe. {B} could have mended the string, and did not."),
    ("S", "chi", "THE KITCHEN YARD",
     "The Wolves fired the kitchens, and {A} went in with a wet cloth over {A_his} face to carry out the "
     "big pot of seed. {A} carried it out. {B} caught {B_his} {A_rel} at the door, and the pot, "
     "and both of them stumbled into the yard where the Wolves were waiting with their torches."),
    ("S", "chi Akid", "THE WELL HOUSE ROOF",
     "The little ones were put in the well house, where the stone is thick, and {A} was among them, saying "
     "the evening prayer in a small clear voice. The Wolves never got in. But the cold of the night did "
     "its quiet work, and {B} carried {A} out in the grey, wrapped in a cloak, asleep, and not waking."),
    ("S", "love", "BLESSED BY THE ELDERS",
     "The Elders had blessed {A} and {B} that very week, hands bound with blue cord, and the cord was still "
     "on {B}'s wrist when the Wolves came. {A} sent {B} to the boats and stayed at the wall. "
     "{B} cut the cord off {A}'s wrist later, and kept it, with its knot."),
    ("S", "love", "THE BOAT THAT WAITED",
     "{A} held the Wolves at the landing while {B} pushed the last boat off the shingle, and called for {A} to "
     "jump. {A} called back that {A_he} would follow. The boat slid out into the dark water, and {B} sat "
     "in it, rowing, listening to the Wolves' dogs on the beach, rowing, rowing."),
    ("S", "love", "WHAT THE FISHERMAN LEFT",
     "{A} was down on the rocks gathering mussels at dusk when the Wolves landed, and {B} saw the basket "
     "go over, mussels scattering. {B} ran down the path with a hammer. The tide was coming in over the "
     "rocks and over {A}, and {B} lifted {A_him} out of the water and carried {A_him} up the steep path."),
    ("S", "love", "THE FIRE IN THE ORCHARD",
     "The Wolves burned the orchard, and {A} went in among the burning trees to cut down the best of the "
     "apple saplings. {B} stood at the edge shouting {A}'s name through the smoke. When the fire went "
     "out, there was a row of saplings laid out on the ash, neatly, and {A} at the end of the row."),
    ("S", "love", "A SONG FROM THE PALISADE",
     "{A} sang from the palisade as the Wolves came up, loud and out of tune, the old hymn about the "
     "light. {B} sang it too, from the yard, answering each line. The hymn went on until a verse where "
     "only one voice sang, {B}'s, and {B} sang the whole of the last line alone."),
    ("S", "fri", "TWO HAMMERS AT THE BREACH",
     "{A} and {B} had trained with hammers since they were children, and they stood in the breach "
     "together as they had stood in the practice yard. {A} was faster. {B} always knew that. "
     "{B} watched the Wolves find {A}'s one slow moment, and then {B} was alone in the breach."),
    ("S", "fri", "THE SEA GATE AT LOW TIDE",
     "At low tide the sea gate stood open to the sand, and the Wolves knew it. {A} went down to chain it, "
     "with {B} behind carrying the iron. The first arrow took {B}'s hat. The second went into {A}. "
     "{B} chained the gate with {A_his} blood still wet on the chain."),
    ("S", "fri", "THE HONEY SKEP",
     "{A} kept the camp's bees, and went to carry the hives to safety while the Wolves fired the "
     "meadow. {B} ran beside {A} with the second skep. They got eight hives to the cellar. {A} went "
     "back for the ninth, and {B} sat in the cellar among the humming boxes, listening to them."),
    ("S", "fri", "A COIL OF ROPE ON THE CLIFF PATH",
     "{A} went down the cliff path on a rope to cut the Wolves' boat moorings, and {B} paid the rope "
     "out hand over hand from the top. The rope ran easily and then did not. {B} felt it go "
     "slack, and slowly hauled up a coil with a frayed end, and nothing on it."),
    ("S", "fri", "THE FIRST WOLF OF THE NIGHT",
     "{A} killed the first Wolf of the night, and said so, loudly, so the village would take heart. "
     "{B} heard {A}'s voice crack with joy. A moment later {B} heard it crack another way. "
     "The village did not take heart that night, but {B} did, a little, for {A}'s sake."),
    ("S", "", "THE DEEP WELL OF THE VILLAGE",
     "The Wolves threw something into the well, and {A} went down the rope with a lantern to see what. "
     "{B} lowered the rope with the others, pulling when {A} shouted. The shout came, and they "
     "pulled, and the rope came up bearing only the lantern, burning steadily."),
    ("S", "", "A LONG HORN AT SUNRISE",
     "The horn sounded the end of the attack at sunrise, a long note across the water, and the "
     "village came out to count itself. {B} counted aloud, row by row, and came to {A}'s place at the "
     "end of the row. The place was empty, and {B} stood in it, waiting for the count to be corrected."),
    ("S", "", "BURIAL ON THE SHORE",
     "{A} had asked, once, to be buried where the sea could be heard, and the Elders allowed it. "
     "{B} dug the grave alone in the shingle above the tideline after the Wolves left, "
     "with a spade whose handle was dark with salt, and rested often, and did not let anyone else take the spade."),
    ("S", "chi", "THE SCARF FROM THE ISLAND LOOM",
     "{A} wore the grey scarf {B} had woven, wound twice round the throat, out to the beach path when the "
     "Wolves landed, and stood where the path narrows to give the others time. {B} found the scarf in the "
     "bracken, wet to the weave, long after the fighting had gone up the hill. {B} dried it by the fire "
     "and rewove the frayed end, thread by thread."),
    ("S", "love", "A VEIL ON THE FENCE",
     "{A} had hung a white cloth on the fence to mark the wedding feast, and the Wolves came the night before "
     "it. {B} looked out over the ruined yard the next morning and saw the cloth still on "
     "the fence, torn at one corner, moving. {B} did not take it down."),
    ("S", "par", "THE LAST FERRY",
     "{A} ran the last ferry across the sound with the sick and the old aboard, because no one else knew "
     "the tide. The Wolves were on the pier. {B} heard the ferry horn, once, and watched it "
     "cross the dark water with its lantern, heading for the far shore, and not arrive."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "A LAUGH THAT WAS THE WRONG LENGTH",
     "{A} laughed at supper, and the laugh went on a beat too long, and {B} looked up from the bowl. The cough "
     "came a day later, and the dry heat a day after that, and by then {B} had already seen what the "
     "cellar at {site0} had put in {A}'s chest. In the small hours {B} sat on the end of the bunk with the "
     "lamp turned low and said, \"It's me. It's only me,\" until it was not."),
    ("*", "sib Anokid Bnokid", "THE SALT ON THE WINDOWSILL",
     "{B} had spread salt across the windowsill and the door, the old trick, to keep the dead from "
     "walking, and {A} had laughed about it, wheezing. The wheeze was the spores. When the wheeze stopped "
     "at three in the morning {B} knew without the lamp, and went across the room with the poker "
     "and the salt still on {B_his} fingers."),
    ("*", "par Anokid Bnokid", "THE PILLOW AND THE POKER",
     "{A} had told {B} what to do, calmly, a week before, when the breathing first went bad: do not wait for "
     "a fever, do not wait for a bite, because there would not be one. The spores did it quietly, from "
     "inside. {B} put a pillow behind {A_his} head and the other pillow over {A_his} face, and was ashamed, "
     "and then was not, because it was the kinder thing."),
    ("*", "par Anokid Bnokid", "THE CANDLE ON THE SILL",
     "In the end {A} did not scream. {A} sat up in the dark, very straight, with the head tilted, and a "
     "low sound in the throat like the first notes of a hymn. {B} had known that sound for years from "
     "the road. {B} lit a candle, set it on the sill, so that {B_his} {A_rel} would have light, "
     "and then took up the hatchet."),
    ("*", "chi Anokid Bnokid", "THE GOLD DUST ON THE PILLOW",
     "{B} woke at dawn with a hand on {B_his} wrist and thought it was a child's hand, a dream. It was "
     "{A}'s, burning hot, and the pillow below {A_his} face was dusted gold. {B} did not wake the camp. "
     "{B} lifted {A} the way {B} had lifted {A_him} a thousand times, carried {A} out of the room "
     "into the cold, and did what had to be done under the old plum tree."),
    ("*", "chi Anokid Bnokid", "THE LULLABY IN THE WRONG VOICE",
     "{B} sang the lullaby, the one {B} had sung when {A} was small, because {A} had asked for it, hoarse "
     "and hot. {A} hummed along for the first verse. At the second verse {A} was humming something "
     "else, a high, thin note, and the room smelled of mushrooms. {B} finished the verse, and the song, "
     "and then did the other thing."),
    ("*", "love Anokid Bnokid", "THE SPORE SMELL ON THE SHEETS",
     "{B} noticed first that the sheets smelled of mushrooms, damp, earthy, and thought it was the laundry. "
     "{A} knew straight away and took {A_his} own pulse with two fingers, and smiled. They talked until "
     "the middle of the night, about nothing, about the farm {A_he} had always wanted. Then it was time, "
     "and {B} was the one who stayed."),
    ("*", "love Anokid Bnokid", "A KEY TURNED FROM INSIDE",
     "{A} turned the key from inside the storeroom and pushed it out under the door, which was an "
     "act of love. {B} sat on the other side with {B_his} back to the planks for the whole of the night. "
     "When the scratching came, the key was already in {B_his} hand, and {B} did not use it for a "
     "long time, and then used it for the last time."),
    ("*", "fri Anokid Bnokid", "THE LAST GAME OF CARDS",
     "{A} insisted on a last hand of cards, between coughs, with a grubby deck missing the nine of clubs. "
     "{B} lost on purpose. {A} noticed, and said so, and laughed, and the laugh turned into the other "
     "sound. {B} put the cards down in a neat pile, face up, on the blanket, and picked up what had "
     "to be picked up."),
    ("*", "fri Anokid Bnokid", "SOMEONE HAD TO STAY",
     "Everyone else had been sent to the far barn on a pretext, and {B} stayed with {A}, because "
     "someone had to and {B} would not have it be anyone else. {A}'s chest rattled like a dry "
     "reed. Near dawn the rattle clicked, and {B} stood up from the stool in the doorway with {B_his} "
     "hands shaking, and went to work."),
    ("*", "Anokid Bnokid", "THE MASK BELOW THE MASK",
     "{A} had worn a cloth over the face for a month, and in the end it was not enough. {B} found the "
     "mask on the floor of the shed in the morning, folded, with a note pinned to it that said nothing "
     "but {B}'s name. The shed floor was scraped and the door was split. {B} put the mask in {B_his} "
     "pocket and went to dig."),
    ("*", "sib Anokid Bnokid", "WHAT THE DOG DID",
     "The dog would not go near {A}, and slept all week with its nose at the crack under the door instead. "
     "{B} understood the dog before anyone else did. On the last night the dog stood at the door and "
     "whined, a long thin cry, and {B} opened it, and went in, and the dog stayed where it was."),
    ("*", "par Anokid Bnokid", "THE BUTTONS OF THE OLD COAT",
     "{A} buttoned {A_his} old coat to the neck, all the way, to hide what the sickness did to the throat, "
     "and went to bed in it. {B} found the coat in the morning in the doorway, empty, with every "
     "button fastened, as if {A} had stepped out of it. Out in the field {B} knelt and said {A}'s name "
     "once, then did what the camp's rule asked."),
    ("*", "chi Anokid Bnokid", "THE OLD SHEET AND THE HEAVY STICK",
     "{A} would not be tied, and would not be watched, and said so, and fell asleep in the end in the hay "
     "loft with {A_his} breath going soft and loose. {B} climbed up in the grey with a sheet to cover the "
     "face and a stick for the rest. {B} did the sheet first, and {A} twitched under it, and {B} did the rest."),
    ("*", "love Anokid Bnokid", "A WEDDING BAND ON A STRING",
     "{A} gave {B} the band off {A_his} finger the night the cough turned wet, and told {B} what the "
     "cough was, and what it would be by morning. {B} put the band on a string round {B_his} neck. "
     "Just before dawn the string was cold against {B}'s skin, and the sound from the bunk was no longer {A}'s voice."),
]
