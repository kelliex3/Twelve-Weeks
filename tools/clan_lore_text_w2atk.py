"""Wave-2 clan lore text: the camp attacked (atk.fall) and the spores in the lungs (turned.end)."""
POOLS = {}

POOLS["atk.fall"] = [
    # ---- "*" with {enemy} (15) ----
    ("*", "sib", "{A} WENT DOWN THE WELL",
     "The {enemy} cut the well rope first, so we couldn't fight the fire. {A} climbed down the shaft hand over hand "
     "to bring the bucket back. {B} leaned over the stones shouting {B_his} {A_rel}'s name and got nothing but echo. "
     "We hauled at first light and the bucket came up empty. Then {A} came up. It was a stupid, brave thing to do "
     "and I'd have done the same, which is the worst part. We're putting a spare rope in the shed. Two, actually."),
    ("*", "sib", "A LADDER FULL OF HANDS",
     "Half the camp was passing sandbags up the wall when the {enemy} found the weak stretch. {A} was on the top "
     "rung, {B} one below, steadying the ladder. It jerked once. {B} felt {A}'s boot slide down {B_his} shoulder and "
     "nothing after it."),
    ("*", "par", "THE LAST SACK ON THE CART",
     "{A} wouldn't leave the grain cart, and the {enemy} had no interest in grain. {B} ran in with a shovel and "
     "found {B_his} {A_rel} lying across the sacks with both arms spread, covering them. \"We can eat that,\" {B} "
     "said, to nobody, to the yard, and hauled the sacks out from under {A} one at a time. We have the grain. I "
     "won't pretend that makes it a fair trade."),
    ("*", "par", "THE GAP BY THE TOOL SHED",
     "The {enemy} came through the gap between the fence and the tool shed, the one {A} has been asking us to mend "
     "since spring. {A} stood in it with a pitchfork until the others got there. {B} mended the fence this week with "
     "{A}'s own hammer and left the pitchfork leaning where it stood. Spring is a long time ago and I should have "
     "listened."),
    ("*", "par", "THE STEW WAS STILL WARM",
     "The {enemy} came over the wall while {A} was ladling the stew. {B} saw the ladle go down rolling and the pot "
     "tip. Nobody ate tonight and I couldn't make them. {B} scrubbed the pot until it shone."),
    ("*", "chi Anokid", "THE ROOF OF THE LONG SHED",
     "{A} was up on the long shed knocking burning thatch off the ridge when the {enemy} reached the yard. {B} stood "
     "below with a bucket and shouted for {A} to come down. {A} looked down once and waved, the way you wave to say "
     "one minute, and then the ridge went and took {A} with it. {B} still counts the steps across that yard. "
     "Fifty-one, {B} says, and I believe {B_him}."),
    ("*", "chi Akid", "THE CELLAR DOOR",
     "{A} hid in the root cellar with the little ones as told, and kept them quiet through the whole attack. When "
     "the smoke came down the steps {A} was last out. {B} found {B_his} {A_rel} on the top stair, not a mark on {A}, "
     "holding a small child's sleeve."),
    ("*", "chi", "A GATE HELD OPEN",
     "{B} told {A} a hundred times never to stand in the gate. {A} stood in it anyway, hauling the last herders in "
     "as the {enemy} came up the road, and pulled it shut a breath too late. {B} carried {A} out and didn't say it a "
     "hundred and first time."),
    ("*", "love", "THE HOE AT THE GARDEN FENCE",
     "{A} and {B} were hoeing the far beds, well away from the wall, when the {enemy} came out of the tree line. "
     "\"Run,\" {A} said, and threw the hoe, which was all there was to throw. {B} ran. Behind {B_him} the beans stood "
     "in neat rows, and a long way off, between two of them, {A} didn't get up. We shouldn't have beds that far from "
     "the wall. I know why we do, but we shouldn't."),
    ("*", "love", "THE LANTERN ON THE LANDING",
     "{A} climbed the watch ladder at dusk with a lantern for the night shift and dried apple in a pocket for {B}. "
     "The {enemy} were over the wall before {A} reached the top. {B} found the lantern still burning, and the apple, "
     "and ate it. What else was there to do."),
    ("*", "love", "SIX STEPS FROM THE BARRICADE",
     "{B} and {A} held the barricade side by side for an hour until the {enemy} split them. {B} counted six steps "
     "between them and crossed them like a swimmer coming up from deep water. {A} was already lying quiet in the "
     "straw."),
    ("*", "fri", "BEHIND THE WASH-HOUSE",
     "{A} and {B} were hanging sheets behind the wash-house when the {enemy} came through. {A} shoved {B} inside, "
     "pulled the door shut and stood with {A_his} back against it. {B} heard the door shake and shake and then stop. "
     "{A} is dead. {B} is alive. The wet sheets hung in the yard until the next afternoon because nobody wanted to "
     "be the one to take them in, and I confess I'm the one who finally did."),
    ("*", "fri", "TWO ON THE WATER BARREL",
     "{B} had the ladle and {A} the bucket, and between them they put out three fires before the {enemy} found the "
     "barrel. {A} laughed and said {B} missed a spot. That was the last thing said. {B} couldn't let go of the ladle "
     "for an hour."),
    ("*", "fri", "A HEAD COUNT AT THE POND",
     "The {enemy} came by the pond path, where we never keep a watch, and {A} was out there fishing at dusk. At "
     "first light {B} walked the path, because someone had to count the people on the pond side. {B} found {A}'s "
     "line still baited and the cork bobbing, and {A} on the bank beside the rod. I have put the pond path on the "
     "watch rota. It is late. I know it is late."),
    # ---- "*" infected horde, no {enemy} (15) ----
    ("*", "sib", "RUNNERS OVER THE WALL",
     "The Runners came first, a dozen, screaming over the wall. {A} held the gate with a cleaver and {B} stood "
     "behind with a pipe. When the Clickers shuffled in after them, {B} was dragging {B_his} {A_rel} backward "
     "through the door."),
    ("*", "sib", "THE BELL NOBODY HEARD",
     "{A} rang the alarm bell when the first Runner showed on the road, and kept on ringing, which was both the "
     "mistake and the thing that saved the camp. The infected turned toward the noise. {B} watched them pour across "
     "the yard to the bell tower, and heard the ringing stop and the clicking begin. I hear it argued at every fire "
     "that {A} should have run. Maybe so. But the camp was asleep, and every one of us woke up because of that "
     "noise. I'd ring it again."),
    ("*", "sib", "THE DITCH FILLED UP",
     "We dug that ditch to keep the infected out and for years it worked. Tonight the dead ones filled it up and the "
     "ones behind walked across them like a road. {A} was out on the plank bridge trying to pull it up when the "
     "Runners reached it. {B} had the other end in both hands and felt the weight go slack. I've been walking the "
     "line since, and the plank is gone, and so is the ditch, and so is {A}. Tomorrow we dig a second one, deeper, "
     "and this time whoever watches it won't be someone who's been up two nights. I'll take the first shift. I'm not "
     "good at it. Still."),
    ("*", "par", "THE LAMP IN THE HALL WINDOW",
     "The watch sounded the horn at nightfall and {A} stayed in the hall with the lamp lit in the window so the "
     "herders could find the way in. The herders got in. So did the Runners, who came to the light first. {B} looked "
     "back from the barn door and saw {B_his} {A_rel} standing in the glow with the lamp held up, steady. Four "
     "herders are alive because of that lamp and I want it said at the burying."),
    ("*", "par", "BENCHES ACROSS THE DOORWAY",
     "{A} dragged the benches across the mess doorway to buy a minute. The Runners hit them in a wave, and behind "
     "the Runners something clicked, slow and patient. {B} was on the far side with the last of the children. \"Go "
     "out the back,\" {A} said, and {B} went. Every child got out. I counted them twice. I won't write down the other "
     "count."),
    ("*", "par", "THE CLICKER IN THE STABLE",
     "One Clicker walked in with the horde and nobody saw it until it was in the stable. {A} went in to quiet the "
     "horses and came out with a hatchet and a torn sleeve, and a look {B} knew. {A} wouldn't be touched. {B} sat "
     "down in the straw outside the door, a long arm's length away, and kept {B_his} {A_rel} company until the sun "
     "came. I stood at the end of the yard and kept my hands off my weapon. After sunrise it was done, and I don't "
     "want to write the rest."),
    ("*", "chi Anokid", "THE ROOF TILES GAVE",
     "{A} climbed the storehouse roof to ring the bell with the infected already on the wall. A slate slid and took "
     "the whole row down. {B} reached the foot of the storehouse the same moment as the Runners and got there first. "
     "{A} was already gone."),
    ("*", "chi", "A CART AGAINST THE SHED DOOR",
     "When the Clickers got into the yard {A} pushed the empty water cart against the shed door where {B} was "
     "hiding, and another, and went round to draw them off. {B} stayed in with the tools until it was quiet. Two "
     "carts bought {B} the rest of {B_his} life."),
    ("*", "chi", "A SHOUT FROM THE GARDEN",
     "Three Runners got through the garden gate before anyone could shut it. {A} was in the beans and yelled for the "
     "watch, not afraid, buying time. {B} cleared the garden with a pitchfork and found {B_his} {A_rel} between the "
     "rows."),
    ("*", "chi", "THE SHAKING LADDER",
     "The horde came up the east wall in a clot. {A} was up there with a long pole, pushing ladders away, and {B} "
     "held the foot of the last ladder, shouting. {A} looked down, startled, before the Runners reached {A}."),
    ("*", "love", "THE CISTERN LID",
     "{A} and {B} were on the cistern lid when the infected broke over the east wall, and they fought the first "
     "Runners back to back. When the Clickers came in, {A} pushed {B} off into the gap and put the lid down. {B} is "
     "alive. I'm grateful and sick."),
    ("*", "love", "FIRE IN THE LONG HOUSE",
     "{B} lit the signal fire at the sound of the Runners, and the Clickers came toward the smoke. {A} was in the "
     "long house waking the sleepers, door by door, and was still in there when the fire jumped the roofline. {B} "
     "stood in the yard with the torch in {B_his} hand and watched the sparks go up. {B} says it was {B_his} fire "
     "and {B_his} fault. Fire's a thing we've all lit, and I won't hear it."),
    ("*", "love", "ONE SMALL SOUND FROM THE BARN",
     "The horde was gone before sunrise. {B} walked the yard turning bodies over with a boot, looking for {A}'s "
     "jacket. {B} found the jacket in the last stall of the barn, and then the rest of {A}, still holding the "
     "pitchfork. I took {B} home."),
    ("*", "fri", "THE ROOF-BEAM RUN",
     "{A} and {B} always race along the barn roof beam, and tonight they raced it with Runners screaming below, to "
     "reach the bell. {A} won, as always. {A} rang the first rope and was reaching for the second when it ended."),
    ("*", "fri", "WHAT THE CLICKERS HEARD",
     "{B} learned later that {A} took a pot lid and a ladle to the far corner of the yard and banged them to draw "
     "the Clickers off the children's hut. It worked. {B} got the children out. {A} didn't. I'll see the lid is hung "
     "up, dented as it is."),
    ("*", "sib Akid", "THE TOOL SHED DOOR",
     "The horde was in camp for less than an hour. {A} had been sent to hide in the tool shed with the other young "
     "ones, and the door held, and {A} stayed very still. {B} opened it at sunrise and found {A} sitting against the "
     "back wall, knees drawn up, a blanket pulled round. Quiet. The wound was under the blanket. I'd have put the "
     "young ones anywhere but a shed."),
    # ---- W: Washington Liberation Front (30) ----
    ("W", "sib", "THE EAST WALL COST US {A}",
     "The Scars came at the east wall with ladders made from fence posts. {A} was on the rampart with the dogs when "
     "the first one went up. {B} fed {B_his} {A_rel} ammunition for twenty minutes, and then the ammunition ran out "
     "and so did the twenty minutes. {A} is dead. We lost two ladders' worth of Scars too, if that helps anyone. It "
     "doesn't help {B}. QM, we need to restock the east wall before anything else is on the list, and I mean "
     "tomorrow."),
    ("W", "sib", "{A}'S LAST MAGAZINE",
     "{A} held the concourse with a rifle and a stack of magazines while the Scars came up the stairs in ones and "
     "twos. {B} was reloading for {A} when the stack ran down, and gave {A} the last magazine from {B_his} own belt. "
     "It wasn't enough."),
    ("W", "sib", "THE SERVICE ROAD CHECKPOINT",
     "{A} had the service road checkpoint, two sandbags and a radio. The radio said \"Contact\" once, in {A}'s voice. "
     "{B} ran the whole kilometre and got there as it crackled out its last static."),
    ("W", "sib", "{A} ON THE LOCKER ROOM ROOF",
     "{A} took the locker room roof with a long gun and a thermos of coffee gone cold. The Scars found {A} with a "
     "hammer on the end of a rope, swung up from underneath. {B} came up through the hatch and found the thermos "
     "standing upright on the parapet and {B_his} {A_rel} lying next to it. Somebody should have told {A} to keep "
     "off the edge, and that somebody is me. I'm putting a sandbag line on that roof tomorrow."),
    ("W", "sib", "{A} WENT DOWN WITH THE DOGS",
     "The Scars let a pack of stolen dogs loose at the gate and {A} went in with our kennel dogs. It was a mess, "
     "teeth and fur everywhere. {B} got knocked flat and saw {A} pulling a dog off a kid's throat. Then somebody "
     "whistled from the dark and {A} stopped pulling. That's all {B} can tell us. The kid lived. {A} didn't. Two of "
     "our dogs are dead too, and the kennel man hasn't said a word since."),
    ("W", "par", "THE MORTAR CRATE",
     "{A} was lifting a mortar crate up to the roof when the first Scar arrow found the gap in the sandbags. {B} "
     "caught the other end, and for one second the two of them carried it together, {A} breathing hard and saying "
     "\"Mind the lid.\" Then {A} let go."),
    ("W", "par", "{A} DIED HOLDING THE HOSE",
     "The Scars rolled a burning truck up to the FOB gate tonight. {A} took the hose and walked in close to aim it, "
     "because somebody had to, and {A} went down before the fire did. {B} was at the control wheel and kept turning "
     "it. Nobody told {B_him} to stop, so the hose sprayed on the cobbles for a good while with nobody holding it. "
     "The truck's out, the gate's scorched but it held. I'll have the QM check the wheel mount tomorrow, it's loose, "
     "and I'd like a second hose, and I'd like for once to ask for something before a man dies instead of after."),
    ("W", "par", "A STRANGER ON THE EAST TOWER RADIO",
     "{A} called the east tower on the radio at dusk, like every dusk, and this time the voice that answered was a "
     "stranger's, wet and cheerful, speaking the Seraphite tongue. {B} was standing right beside the set. {B} "
     "listened to a whistle go on over the channel, and then took the radio out into the yard and set it down on the "
     "ground. We lost the east tower and {A} in the same evening, and I'm going to say plainly that I don't see how "
     "it's going to be held. It's a long way out. If Isaac wants it back he'd better take more than two. Meanwhile, "
     "nobody use that channel. Whoever is on the other end is listening."),
    ("W", "par", "THE GATE WARDEN'S LAST ORDER",
     "{A} had the gate tonight, a warden of twenty years, and gave one order, loudly: fall back to the second line. "
     "{B} obeyed, and was the one to hear {A}'s shout from the far side of the planks and then to hear the planks "
     "give. The second line held, because {A} told it to. The second line cheered when the dawn came, they say. I "
     "didn't hear it. I was still at the planks."),
    ("W", "par", "A HELMET IN THE MUD",
     "At dawn {B} went out on the field with a stretcher and a torch to find the wounded. {A}'s helmet was first, "
     "upside down in the mud, full of rain. {B} emptied it and went on twenty more steps and found {B_his} {A_rel}."),
    ("W", "chi", "{A} OPENED THE KENNEL GATES",
     "The Scars went for the dogs first. {A} ran the kennel run unlatching gates so the dogs could fight, and was "
     "killed doing it. {B} found {A_him} with a big shepherd lying across {A_his} legs. Nobody moved the dog for an "
     "hour. I'll feed it myself tonight."),
    ("W", "chi", "{A} WAS ON SENTRY",
     "{A} was up in the bleachers on sentry when the Scars crept in under the old banner. {B} had been proud of "
     "{B_his} {A_rel} for months and never said so. {B} said it tonight, to the body, and then again louder so we'd "
     "hear. We heard."),
    ("W", "chi", "TOO FAST ON THE STAIRS",
     "{A} ran ammunition up to the rooftop positions, two flights, the length of the stands, because {A} was the "
     "fastest. Fast enough for the first four trips. {B} was waiting at the top with {B_his} hands out on the fifth, "
     "and the box came up, and {A} didn't. We have a lot of ground to cover in those stands, and I'm going to ask "
     "Isaac for a second runner on every trip."),
    ("W", "chi Akid", "THE SPECTATOR TUNNEL",
     "When the alarm went {A} did what the children have been taught: down the spectator tunnel, into the old coat "
     "room, door shut, silent. The Scars never found the coat room. The smoke from the burning gate did. {B} brought "
     "{A} out in the grey of dawn and carried {A_him} through the cold to the infirmary, too late. We are going to "
     "cut a vent in that room. I should have pushed for it a year ago."),
    ("W", "love", "THE MORTAR PIT AT MIDNIGHT",
     "{B} was reloading in the mortar pit and {A} was on the rim spotting, calling ranges low and steady. The field "
     "glasses fell into the pit at {B}'s feet. {B} called the last range up to the rim anyway, as if {A} could still "
     "correct it. We need a new spotter."),
    ("W", "love", "{A} STEPPED INTO THE LIGHT",
     "When the floodlights came on every Scar on the field looked up, and {A} stepped out into the light on purpose "
     "to draw them off the rest of us. It worked. {B} had a ring in {B_his} pocket, a washer filed smooth, that {B} "
     "was saving to give {A} in the morning. {B} wears it on a bootlace now. The dogs wouldn't leave {B} alone for a "
     "week and I let them in the barracks, which is against the rules."),
    ("W", "love", "{A} LEFT THE ROOF",
     "\"Stay on the roof.\" That's the standing order, and {A} wrote half of it. Tonight {A} climbed down anyway to "
     "drag a wounded runner out into the open. {B} watched through the scope from the roof, as ordered, with a rifle "
     "that doesn't fire fast enough, and at some point stopped watching. The runner is alive. {A} isn't. I'm not "
     "changing the order. It's a good order. But I'd like to know who writes the next one, because it's clearly not "
     "going to be {A}."),
    ("W", "love", "THE BLUE BLANKET",
     "{A} took the blue blanket out of the locker for {B} on watch. The Scars hit the south gate before the watch "
     "changed. {B} found the blanket under {A}, damp, still folded, and has slept under it every night since. Not "
     "asking for it back."),
    ("W", "love", "THE SEARCHLIGHT",
     "{A} swung the big searchlight around to blind the Scars as they came out of the drainage cut and kept it "
     "swinging, because each time it swept past another one dropped. {B} was on the generator. Then the beam "
     "wandered off into the sky and stayed there, pointing at nothing. The Scars in the cut didn't last much longer. "
     "Someone needs to swing the light back down tonight, and it won't be me."),
    ("W", "fri", "TWO ON THE BELL ROPE",
     "{A} and {B} joined the WLF the same week, got put on the same shift, and have sworn at each other ever since. "
     "In the Scar attack they stood on the same rampart and {A} took the bell rope. {B} watched the rope go slack "
     "and said a swear word, loudly, and then another, because {A} would have wanted that. The whole rampart heard. "
     "Nobody told {B_him} off, and I'm putting down that I wouldn't have either."),
    ("W", "fri", "PACK UNDER THE STANDS",
     "{A} hid a pack of cigarettes under the stands for a day when things got bad, and the Scars hit that evening. "
     "{B} found {A} in the passage with the pack in {A}'s pocket, smoked one, coughing, and left {A} the rest. Fair "
     "trade, {B} says."),
    ("W", "fri", "{A} STOOD UP ON THE DUGOUT",
     "Tracers were crossing the infield and {A} stood up on the dugout roof to see where they landed. {B} was "
     "yelling at {A} to get down when one of the few Scar arrows came through the sandbags. {B} kept yelling for a "
     "good while after. I let {B_him}."),
    ("W", "fri", "WHAT THE DOGS KNEW",
     "The dogs started whining at the south wall an hour before dusk, and {A} went to settle them. {B} found {A} "
     "there with the lead dog's head in {A_his} lap, both calm. The dogs knew before we did. Trust them."),
    ("W", "fri", "THE LAST CUP OF CHICORY",
     "{A} brought {B} a cup of burnt chicory on the wall before the Scars came, steaming, and said it was terrible, "
     "and drank half. After the attack {B} went back up and the cup was still on the parapet. {B} drank the rest. It "
     "was terrible."),
    ("W", "", "A STRETCHER IN THE TUNNEL",
     "The medics were taking the wounded down the south tunnel on stretchers when the Scars took the stairs. {A} "
     "stood at the foot with a bat. {B} heard the bat work, then stop. The stretcher handles were slippery in "
     "{B_his} palms."),
    ("W", "", "{A}'S PADLOCK",
     "{A} has had the gate padlock for eleven years. In the Scar attack it was the only thing between the yard and "
     "the road, and {A} held the shackle shut with both hands. {B} cut the lock off with bolt cutters this morning "
     "and kept it. You can still see the grip marks in the steel. The QM wants the lock back. {B} told the QM where "
     "to put the request."),
    ("W", "", "A SHORT RADIO CHECK",
     "At dusk the radio check runs down the posts, and {A}'s is seventh. {B} called seventh post twice. The third "
     "time a Scar's voice said the name of the post, slowly, to mock. {B} shut the radio off and went to the east "
     "wall."),
    ("W", "", "HALVES OF A TIN",
     "{A} and {B} split a ration tin with a pocketknife every night this month. Tonight {A} went up the dugout steps "
     "to see how bad it was. {B} ate both halves and tasted neither. {B} says it was the worst meal of {B_his} life."),
    ("W", "par", "THE SEARCH OF THE BLEACHERS",
     "After the Scars were thrown back, {B} climbed the bleachers with a torch and a bad feeling. {A} was in the old "
     "spot high up with the view of the gate, rifle across the knees, chin on chest. I'd call it keeping watch."),
    ("W", "love", "DUCK TO BASE",
     "On the radio {A} always used a call sign that was a joke between {A_him} and {B}, something stupid about a "
     "duck. During the attack it came over the speaker once, quick: \"Duck to base.\" {B} answered. Nobody answered "
     "back, and it never came again."),
    # ---- S: Seraphites (30) ----
    ("S", "sib", "THE BEACON ON THE HEADLAND",
     "{A} lit the beacon on the headland when the Wolves' boats came round the point, and held the fire with a long "
     "pole while the village woke. {B} heard the horn answer from the far shore. The beacon burned the whole night, "
     "taller than any house, and {A} wasn't there to see it go out. We'll rebuild the stack on the headland and I "
     "mean to carry the first wood."),
    ("S", "sib", "THE HAMMER AT THE PALISADE GATE",
     "The Wolves' dogs came first through the gap in the palisade, and {A} stood in it with a smith's hammer, "
     "shouting the Prophet's name at them like a curse. {B} swung beside {B_his} {A_rel} until the hammer handle "
     "broke in {A}'s hand. {B} wears the head on a cord now. The gap has been closed with a plank and a prayer, and "
     "it wants stone."),
    ("S", "sib", "WHISTLE, WHISTLE, THEN NOTHING",
     "{A} was on the north watch and whistled the warning, three short, and {B} answered from the village. Then {A} "
     "whistled once more, unsteady, and the note broke off halfway. {B} stood in the yard with a whistle between "
     "{B_his} teeth and couldn't blow it. Someone took it from {B_him}, gently. It was {B_his} {A_rel} and I won't "
     "ask more of {B_him} today."),
    ("S", "sib", "THE NETS ON THE SHORE",
     "The Wolves came ashore where the fishing nets hung drying, and {A} was cutting nets down to make a barrier. "
     "{B} ran down the shingle with a boathook. The nets lay in great tangled heaps on the stones and {A} lay in one "
     "of them, as though caught."),
    ("S", "sib", "A HOUND IN THE REEDS",
     "A hound the Wolves brought was howling in the reeds, and {A} went in to put an arrow in it. {B} followed with "
     "a shielded lantern. The hound was dead. A long way farther in lay {B_his} {A_rel}. {B} wouldn't let anyone "
     "else carry {A} out."),
    ("S", "par", "AN APOSTATE'S KNIFE",
     "An apostate opened the east gate from inside, and {A} met the Wolves in the opening with a machete. {B} came "
     "up behind and saw {B_his} {A_rel} fighting in the Prophet's own stance, left foot forward. A clean stance. The "
     "Wolves broke it with numbers, and {B} didn't stop shouting the prayer. We know who opened the gate. The Elders "
     "will decide what happens to {A}'s killer's name in the village, and it won't be spoken here."),
    ("S", "par", "{A} FINISHED THE ROW",
     "{A} finished the row at the loom before getting up, because a half-done row is bad luck. The Wolves were "
     "already in the lane. {B} got the shutter closed. {A} didn't make it to the door. The cloth is still on the "
     "loom."),
    ("S", "par", "THE LAST ARROW",
     "{A} had thirty arrows when the Wolves came and one when they broke. {B} found {A} against the granary wall "
     "with the last arrow still nocked and the string drawn, and had to prise the fingers off the cord one at a time "
     "to let the bow go slack."),
    ("S", "par", "A LONG WALK TO THE LANDING",
     "The Elders ordered the children carried to the boats and {A} carried three of them, one at a time, down the "
     "steep path to the landing. {B} counted the children into the boat. On the fourth trip {A} didn't appear at the "
     "top of the path. {B} waited with the oars up until the Elders' hand fell on {B_his} shoulder, and then {B} "
     "rowed. Three children are alive. I'll put {A}'s name on the list of the blessed."),
    ("S", "par", "THE PRAYER BEFORE THE FIRST ARROW",
     "Before every battle {A} says the old prayer, and {B} has heard it ten thousand times and never listened. "
     "Tonight {B} did. {A} said it to the last word, steady. {B} was still saying it an hour later over {A}, in the "
     "straw."),
    ("S", "chi", "A WHISTLE OUT OF TUNE",
     "{A} was only just trusted with a whistle, and blew it badly, flat and cracking, when the Wolves came over the "
     "ridge. It was loud enough. The whole village woke. {B} heard it falter and heard the answer from the Wolves' "
     "side, a rough laugh, and ran for the ridge with a hammer. {A} did what the watch is for. I wish the whistle "
     "had been in better tune, but that's a foolish thing to wish."),
    ("S", "chi", "THE BOW LEFT BEHIND",
     "{A} went out to meet the Wolves with a bow {B} made, the first good one, yew and gut. {B} found it on the "
     "village green with the string snapped and a notch in the wood where it stopped an axe. {B} could mend the "
     "string and won't."),
    ("S", "chi", "THE POT OF SEED",
     "The Wolves fired the kitchens. {A} went in with a wet cloth over {A_his} face to carry out the big pot of "
     "seed, and carried it out. {B} caught {B_his} {A_rel} at the door, and the pot, and both of them stumbled into "
     "the yard where the Wolves were waiting with torches. The seed is safe. We'll plant it in spring and I'll say "
     "whose it was while we do."),
    ("S", "chi Akid", "{A} DID NOT WAKE",
     "We put the little ones in the well house, where the stone is thick, and {A} went in with them to say the "
     "evening prayer. The Wolves never got inside. But the night was very cold. {B} carried {A} out in the grey this "
     "morning, wrapped in a cloak, asleep, and not waking. The children are all right. Nobody expected this. We will "
     "build a fire in the well house before the first frost next year. I wish we had thought of it now."),
    ("S", "love", "THE BLUE CORD",
     "The Elders blessed {A} and {B} this week, hands bound with blue cord. The cord was still on {B}'s wrist when "
     "the Wolves came. {A} sent {B} to the boats and stayed at the wall. Later {B} cut the cord from {A}'s wrist and "
     "kept it with the knot still in. The Elders say the blessing stands. I don't think {B} cares what they say this "
     "week."),
    ("S", "love", "THE BOAT THAT WAITED",
     "{A} held the Wolves at the landing while {B} shoved the last boat off the shingle and called for {A} to jump. "
     "{A} called back that {A} would follow. {B} rowed into the dark, listening to the Wolves' dogs on the beach."),
    ("S", "love", "{A} AT THE TIDE LINE",
     "{A} was down on the rocks for mussels at dusk when the Wolves landed. {B} saw the basket go over and grabbed a "
     "hammer and ran down the path. The tide was already coming in over the rocks and over {A}. {B} got {A_him} out "
     "of the water and carried {A_him} up the steep path alone, all the way. It was too late. The Elders say the sea "
     "gives and takes. I say we should not send anyone to the rocks alone at dusk. I will ask them to put it to the "
     "council."),
    ("S", "love", "THE ORCHARD BURNED, {A} IS GONE",
     "The Wolves burned the orchard tonight. {A} ran in among the burning trees to cut the best apple saplings free, "
     "and {B} stood at the edge screaming {A}'s name into the smoke. When the fire died we found the saplings laid "
     "out neatly on the ash, one beside the other, and {A} at the end of the row. We will replant them in spring. "
     "Her Light keep {A}, and keep {B} from walking back into that orchard alone, which is where {B_he} {B_is} "
     "headed."),
    ("S", "love", "{A} SANG ON THE PALISADE",
     "{A} sang from the palisade as the Wolves came up, loud and out of tune, the old hymn about the light. {B} "
     "answered every line from the yard. Then there was a verse where only one voice was singing, and that was "
     "{B}'s. {B} sang the last line alone, all of it. {A} is with Her Light now. We will sing the whole hymn at "
     "dusk, every verse, and {B} will lead it. {B} says {B_he} can't. {B_He} will."),
    ("S", "fri", "TWO HAMMERS, THEN ONE",
     "{A} and {B} have trained with hammers since they were children, and tonight they stood in the breach together "
     "like they did in the practice yard. {A} was faster. {B} always knew that. {B} watched the Wolves find {A}'s "
     "one slow moment, and then {B} was alone in the breach. We held it. {B} will not tell us how. Please make sure "
     "of it."),
    ("S", "fri", "THE SEA GATE AT LOW TIDE",
     "At low tide the sea gate stands open to the sand, and the Wolves know it. {A} went down to chain it with {B} "
     "behind carrying the iron. The first arrow took {B}'s hat. The second went into {A}. {B} chained the gate with "
     "{A}'s blood still wet on the chain. It held. That gate needs a bar one person can lift and a watch on it at "
     "every low tide, and I'll ask the Elders for both."),
    ("S", "fri", "{A}'S HIVES",
     "{A} kept the camp's bees and went to carry the hives away from the fire. {B} ran beside with the second skep. "
     "Eight hives made the cellar. {A} went back for the ninth. {B} is still down there with the humming boxes and "
     "I'm taking food down."),
    ("S", "fri", "A COIL OF ROPE ON THE CLIFF PATH",
     "{A} went down the cliff path on a rope to cut the Wolves' boat moorings, and {B} paid the rope out hand over "
     "hand from the top. It ran easily, and then it didn't. {B} felt it go slack and hauled up a coil with a frayed "
     "end, and nothing on it."),
    ("S", "fri", "THE FIRST WOLF OF THE NIGHT",
     "{A} killed the first Wolf of the night and shouted it out so the village would take heart. {B} heard {A}'s "
     "voice crack with joy, and a moment later crack another way. The village didn't take heart. {B} did, a little."),
    ("S", "", "THE DEEP WELL OF THE VILLAGE",
     "The Wolves threw something into the well and {A} went down the rope with a lantern to see what. {B} lowered "
     "the rope with the others and pulled when {A} shouted. The rope came up with only the lantern, still burning."),
    ("S", "", "A HORN AT SUNRISE",
     "The horn sounded the end of the attack at sunrise and the village came out to count itself. {B} counted aloud, "
     "row by row, and came to {A}'s place at the end. It was empty. {B} stood in it waiting for the count to be "
     "corrected."),
    ("S", "", "A GRAVE WITHIN HEARING OF THE SEA",
     "{A} asked once to be buried where the sea can be heard, and the Elders allowed it. {B} dug the grave alone in "
     "the shingle above the tideline after the Wolves left, with a spade whose handle is dark with salt. {B} rested "
     "a lot and wouldn't let anyone else take the spade, so we took turns carrying water to {B_him} instead. It will "
     "be a deep grave. {A} will have what was asked."),
    ("S", "chi", "THE GREY SCARF",
     "{A} wore the grey scarf {B} wove out to the beach path when the Wolves landed, and stood where it narrows. {B} "
     "found the scarf in the bracken, wet through, dried it and rewove the frayed end. {B} won't say what it's for."),
    ("S", "love", "THE WHITE CLOTH ON THE FENCE",
     "{A} hung a white cloth on the fence to mark the wedding feast, and the Wolves came the night before it. {B} "
     "looked out over the ruined yard this morning and saw the cloth still on the fence, torn at one corner, moving "
     "in the wind. {B} won't take it down. The Elders asked me to say there will be no feast. I said it. {B} didn't "
     "look up."),
    ("S", "par", "{A} TOOK THE LAST FERRY",
     "{A} ran the last ferry across the sound with the sick and the old aboard, because no one else knows the tide. "
     "The Wolves were already on the pier. {B} heard the ferry horn once, and then watched the lantern cross the "
     "dark water for the far shore. It never arrived, that we could see. We don't know yet who was aboard, or who "
     "got off. {A} knew the tide better than anyone and I keep telling myself that means something. Search boats go "
     "out at first light."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "A LAUGH A BEAT TOO LONG",
     "{A} laughed at supper and the laugh went on a beat too long, and {B} looked up from the bowl. The cough came a "
     "day later, the dry heat a day after, and by then {B} had already seen what the cellar at {site0} had put in "
     "{A}'s chest. In the small hours {B} sat on the end of the bunk with the lamp turned low and said \"It's me. "
     "It's only me,\" until it wasn't. I've put the lamp away. We will not need it so soon. I've put a new lamp in "
     "the passage for {B}."),
    ("*", "sib Anokid Bnokid", "SALT ON THE SILL",
     "{B} spread salt across the windowsill and the door, the old trick to keep the dead from walking, and {A} "
     "laughed about it, wheezing. The wheeze was the spores. When it stopped at three in the morning {B} knew "
     "without a lamp and crossed the room with the poker, salt still on {B_his} fingers. Silly old habit. I'd have "
     "spread salt too, to be honest."),
    ("*", "par Anokid Bnokid", "THE PILLOW",
     "{A} had told {B} what to do a week ago, calmly, when the breathing first went bad: don't wait for a fever, "
     "don't wait for a bite, because there won't be one. The spores do it quietly, from the inside. Tonight {B} put "
     "one pillow behind {A_his} head and the other over {A_his} face. {B} says {B_he} {B_was} ashamed, and then "
     "{B_he} {B_was}n't, because it was the kinder way. I agree. I've sat with {B} since. {B} hasn't said much, and "
     "I haven't made {B_him} eat."),
    ("*", "par Anokid Bnokid", "THE CANDLE ON THE SILL",
     "In the end {A} didn't scream. {A} sat up in the dark, very straight, head tilted, with a low sound in the "
     "throat like the first notes of a hymn. {B} had known that sound from the road for years. {B} lit a candle and "
     "set it on the sill so {B_his} {A_rel} would have some light, and then took up the hatchet. That was kind. I "
     "don't think it was wrong."),
    ("*", "chi Anokid Bnokid", "GOLD DUST ON THE PILLOW",
     "{B} woke at dawn with a hand on {B_his} wrist and thought it was a child's hand, a dream. It was {A}'s, "
     "burning hot, and the pillow under {A_his} face was dusted gold. {B} didn't wake the camp. {B} lifted {A} the "
     "way {B} had lifted {A_him} a thousand times, carried {A} out of the room into the cold, and did what had to be "
     "done under the old plum tree. I found out because I saw the shovel. I know where it is. We'll mark it. We "
     "buried {A} before noon, with the whole camp there, and I'm glad {B} didn't have to do that part alone."),
    ("*", "chi Anokid Bnokid", "THE LULLABY IN THE WRONG VOICE",
     "{B} sang the lullaby, the one {B} used to sing when {A} was small, because {A} asked for it, hoarse and hot. "
     "{A} hummed along for the first verse. By the second verse {A} was humming something else, a high thin note, "
     "and the room smelled of mushrooms. {B} finished the verse, and the song, and then did the other thing. I was "
     "in the passage. I heard all of it. I couldn't tell you which part was worse. Somebody ought to be sent to stay "
     "with {B} tonight, and I volunteered."),
    ("*", "love Anokid Bnokid", "THE SHEETS SMELLED OF MUSHROOMS",
     "{B} noticed first that the sheets smelled of mushrooms, damp and earthy, and thought it was the laundry. {A} "
     "knew straight away, took {A_his} own pulse with two fingers, and smiled. They talked until the middle of the "
     "night about nothing, about the farm {A_he} had always wanted. Then it was time, and {B} was the one who "
     "stayed. I spoke to {B} this morning. I said nothing useful. {B} said thank you anyway. That's all I'm going to "
     "put down."),
    ("*", "love Anokid Bnokid", "THE KEY",
     "{A} turned the key from inside the storeroom and pushed it out under the door. That was an act of love, "
     "whatever else it was. {B} sat on the other side with {B_his} back to the planks all night. When the scratching "
     "came the key was already in {B_his} hand, and {B} held it a long time before using it, and then used it the "
     "last time. What do we say to a person who has done that? I don't have the words, so I've left bread outside "
     "{B_his} door. The storeroom door is open now. I've sent a clean blanket in."),
    ("*", "fri Anokid Bnokid", "THE LAST HAND OF CARDS",
     "{A} insisted on one last hand of cards, between coughs, with a grubby deck missing the nine of clubs. {B} lost "
     "on purpose. {A} noticed, said so, and laughed, and the laugh turned into the other sound. {B} put the cards "
     "down in a neat pile, face up, on the blanket, and picked up what had to be picked up. {B} can have the deck. "
     "Nobody else wants to play with it."),
    ("*", "fri Anokid Bnokid", "SOMEONE HAD TO STAY",
     "The rest of us were sent to the far barn on some pretext. {B} stayed with {A}, because somebody had to and {B} "
     "wouldn't have it be anyone else. {A}'s chest rattled like a dry reed. Near dawn the rattle turned to a click, "
     "and {B} got up from the stool in the doorway, hands shaking, and went to work. We are all in debt to {B}. "
     "That's the plain truth of it."),
    ("*", "Anokid Bnokid", "A MASK, FOLDED",
     "{A} had worn a cloth over the face for a month, and it wasn't enough in the end. {B} found the mask on the "
     "floor of the shed in the morning, folded, with a note pinned to it that said nothing but {B_his} name. The "
     "shed floor was scraped and the door split. {B} put the mask in {B_his} pocket and went to dig. I took a spade "
     "and followed. {B} didn't tell me to go away."),
    ("*", "sib Anokid Bnokid", "WHAT THE DOG KNEW",
     "The dog wouldn't go near {A}. All week it slept with its nose at the crack under the door instead. {B} "
     "understood the dog before the rest of us did. On the last night the dog stood at the door and whined, a long "
     "thin cry, and {B} opened it and went in. The dog stayed outside. We've kept it fed. It's earned a lot more "
     "than a bowl."),
    ("*", "par Anokid Bnokid", "AN EMPTY COAT, BUTTONED",
     "{A} buttoned {A_his} old coat to the neck, all the way, to hide what the sickness did to the throat, and went "
     "to bed in it. In the morning {B} found the coat lying in the doorway, empty, every button still fastened, as "
     "if {A} had stepped out of it. Out in the field {B} knelt, said {A}'s name once, and did what the camp's rule "
     "asks. I'd have gone with {B} if I'd known. Nobody told me. The coat is hung on its nail, still buttoned. "
     "Nobody has touched it."),
    ("*", "chi Anokid Bnokid", "THE SHEET AND THE STICK",
     "{A} would not be tied and would not be watched and said so. In the end {A} fell asleep up in the hay loft, "
     "breath going soft and loose. {B} climbed up in the grey with a sheet to cover the face and a stick for the "
     "rest. {B} did the sheet first. {A} twitched under it. Then {B} did the rest. I don't know what to say to {B}, "
     "and I'm not certain I ought to say anything."),
    ("*", "love Anokid Bnokid", "A BAND ON A STRING",
     "{A} gave {B} the wedding band off {A_his} finger the night the cough turned wet, and told {B} what the cough "
     "was, and what it would be by morning. {B} hung the band on a string round {B_his} neck. Just before dawn the "
     "string felt cold against {B_his} skin, and the sound coming from the bunk was no longer {A}'s voice. I haven't "
     "seen {B} take it off since. Don't ask {B} to. Whatever it was worth, the ring was solid gold. I'd say it still "
     "is."),
]
