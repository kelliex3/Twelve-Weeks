"""Wave-2 clan lore text: owe (B saved A's life) and raid.first (first raid on a map)."""
POOLS = {}

POOLS["owe"] = [
    # ------------------------------------------------------------ "*" with a relation
    ("*", "sib", "THE LADDER AT THE BACK",
     "The only way off the upper floor of {site} was a steel ladder, and it began to peel from the wall with {A} halfway "
     "down. {B} was at the foot of it before the first bolt hit the concrete, and took the whole of {A}'s weight across "
     "{B_his} shoulders. Walking home, {B} said a {B_rel} was meant to be a softer landing than that. {A} carried both "
     "packs the rest of the way and would not give one back."),
    ("*", "sib", "WHO TOOK THE WINDOW BUNK",
     "{A} had always slept by the window and always said it was for the air. The night after {site}, {B} found the "
     "window bunk made up with a clean blanket, and {A} very busy with a boot across the room. Neither said a word "
     "about it. By morning {A} was on the bunk by the wall, snoring, and the window belonged to {B}."),
    ("*", "sib", "THE PIPE AND THE TEMPER",
     "A Runner had {A} by the collar in the stairwell at {site}, and {B} did not stop to aim. {B} swung the pipe "
     "with both hands, from low, like a child with a stick, and kept swinging after the thing was down. Out in the "
     "air again {A} said, \"You got Mother's temper.\" {B} laughed until it turned into something else, and {A} held "
     "the back of {B_his} neck the way they used to as children."),
    ("*", "sib", "THE SYRUP IN THE SPOON",
     "Half a tin of pears came to {A} at the evening meal, which was {B}'s half, spooned across with a steady hand and "
     "no word. It was how {A} paid, because {A} could not say it and {B} would not hear it. They had been doing this "
     "since they were small. After {site} it simply went on, and {B} ate the syrup from the spoon and called the pears "
     "a disappointment."),
    ("*", "par", "WHAT A CHILD MAY DO",
     "{A} had been the one doing the saving for all of {B}'s life, and had grown used to it. At {site}, with a Runner "
     "across {A}'s legs and both hands pinned, it was {B} who got there. {A} sat in the dust afterward and could not "
     "decide whether to be proud or to be sick. In the end {A} was both, quietly, behind the water tank."),
    ("*", "par", "THE KNIFE WITH THE BONE HANDLE",
     "{A} gave {B} the good knife that night, the one with the bone handle that {A} had refused to lend for ten years. "
     "\"It was going to be yours anyway,\" {A} said. {B} knew perfectly well that the knife was a thank-you for "
     "{site}, and that {A} had never learned to do it with words. {B} slept with it under the pillow like a small child."),
    ("*", "chi", "THE LEG THAT HELD",
     "At {site} {A} came to on the floor with {B}'s shoulder under {A_his} arm and a burning in one leg. The stairs "
     "were behind them and the shouting was in front. {B} did not let go the whole way down, three flights, and put "
     "{A} in the cart like a sack of oats. Later {A} sent {B} to bed first, and washed the boots by the fire."),
    ("*", "chi", "TOO PROUD TO SAY",
     "{B} told {A} to sit and let the wound be looked at, and {A} refused, having been a good deal worse and not "
     "minded. It was only when the lamp showed the back of {A}'s coat torn to ribbons from {site} that {B} said, "
     "\"You are a poor liar.\" {A} sat. {B} stitched until the thread ran out, and neither said a word that mattered."),
    ("*", "love", "A SECOND PILLOW",
     "{A} had gone down at {site} with a Runner on {A_his} chest, and {B} had gone in after, bare-handed and "
     "shouting. That night {A} would not let go of {B}'s sleeve, not even to eat. By morning the sleeve had a wet "
     "patch on it, and the whole camp pretended not to see it."),
    ("*", "love", "THE LAST BOILED SWEET",
     "There was one boiled sweet left in the tin, and {A} had been hoarding it since the harvest. After {site} {A} "
     "pressed it into {B}'s hand and closed the fingers over it. \"For the stairs,\" {A} said. {B} ate it slowly, "
     "sitting very close, and neither of them moved out of the way of the other all night."),
    ("*", "love", "THE ROPE BURNS",
     "{B}'s hands were raw to the wrist from the rope at {site}, where {A} had gone over the edge and {B} had held "
     "on. {A} spent the evening cleaning them with a rag and a bottle of the bad spirit, cursing the whole time and "
     "kissing each palm in between. It was not a thing {A} had ever done in front of the camp. Nobody looked up from "
     "the fire."),
    ("*", "love", "THE QUIET SIDE OF THE BED",
     "{B} woke at three, as {B} had every night since {site}, and found {A} already awake and looking at the ceiling. "
     "\"I keep seeing the door,\" {A} said. {B} said nothing, and put a cold foot on {A}'s calf, which was the old "
     "signal for it is all right. {A} laughed once, soundlessly, and slept."),
    ("*", "fri", "TWENTY YEARS OF SMALL FAVOURS",
     "They had owed each other small things for twenty years: a coat, a lie, a bed in a cold winter. Now {A} owed "
     "{B} for {site}, and no way of paying it was small. So {A} took out the last twist of real tobacco and divided "
     "it by eye. \"That is a start,\" {A} said, and {B} said it was a bad start and a good friend."),
    ("*", "fri", "THE ONE WHO CAME BACK",
     "At {site} {B} had gone back for {A} when no one in the party would have blamed {B} for going on. {A} kept "
     "turning it over afterward. Over tea {A} said, \"I thought you had run,\" and {B} said, \"So did I. Drink your "
     "tea.\" It was an odd thing, to find after so long that one of them could still surprise the other."),
    ("*", "men", "WHAT THE LESSON WAS FOR",
     "{A} had taught {B} to hold a lamp low, to count to ten before a door, to watch the ceiling. At {site} {B} did "
     "the last of those, looked up, and shoved {A} out from under the beam before the whole thing came down. Standing "
     "in the dust, {A} said only, \"Good.\" It was the highest word {A} had, and {B} stood a little straighter all week."),
    ("*", "men", "THE STUDENT TAKES THE PACK",
     "On the walk home from {map}, {B} took {A}'s pack without asking, then {A_his} water bottle, then {A_his} turn "
     "at the lead. That is not what the old rule says; the teacher walks in front. {A} allowed it once, for {site}, "
     "and decided that once was a rule too."),
    # ------------------------------------------------------------ "*" no relation
    ("*", "", "THE CRACKER AND THE CLICKER",
     "{A} choked on a dry cracker in the dark of {site}, with a Clicker working along the wall six feet away and no "
     "way to cough. {B} thumped {A}'s back with the flat of a hand, soft as a rumour, over and over, until the crumb "
     "came loose. The Clicker clicked on past. Afterward {A} said it was the only time a biscuit had nearly killed "
     "{A_him}, and {B} said it would not be the last."),
    ("*", "", "A SLEEVE CUT OFF",
     "A Runner got a hand on {A}'s sleeve at {site} and the teeth came after it. {B} cut the cloth from the shoulder "
     "in one pull of the knife and kicked the thing down the stairs. Then they stood in the yard of {map} while {B} "
     "turned {A}'s arm to the light, finger by finger, looking for a break in the skin. There was none. {A} cried a "
     "little, and so did {B}, and they called it the dust."),
    ("*", "", "SOMEONE TOOK THE WATCH",
     "{A} fell asleep on watch at {site}, and woke at first light to a dead Runner across the doorway and {B} sitting "
     "beside it with a knife across {B_his} knees. {B} said it had got bored. {A} looked at the body, and at the "
     "blood on {B}'s cuffs, and understood what the night had been. {A} never slept on watch again, and never told "
     "anyone that {A} had."),
    ("*", "", "THE MASK SWAPPED",
     "The filter in {A}'s mask had clogged in the closed rooms at {site}, and breath came harder with every step. "
     "{B} pulled the mask off {B_his} own face, shoved it over {A}'s, and took the dead one without a word. {B} "
     "coughed for two days. {A} cleaned the spare filter every night after, with a rag and a stick, and left it by "
     "{B}'s boots."),
    ("*", "", "THE WIRE ON THE THIRD STEP",
     "A wire ran taut across the third step at {site}, with a string of tin cans behind the door, and {A} was a "
     "stride from it, thinking of dinner. {B} caught {A} by the collar and held on. They found the trap's maker at "
     "the foot of the stairs, a long while dead. {A} left a tin of peaches on {B}'s bunk and would not discuss it."),
    ("*", "", "THE CURRENT IN THE STREET",
     "The street at {site} had flooded knee-deep overnight, and under the skin of it ran a current none of us had "
     "seen. It took {A} off {A_his} feet and carried {A} thirty yards toward the open drain. {B} threw the coil of "
     "wire, and missed, and threw again. {A} came out holding the wire in both fists, and slept in {B}'s coat that "
     "night."),
    ("*", "", "THE JAMMED DOOR",
     "The door at {site} had swollen shut with {A} on the wrong side of it and a Stalker working out its next move. "
     "{B} put a boot to it, and a shoulder, and finally a fire axe, and the frame gave with a noise like a gunshot. "
     "{A} came through without being asked twice. On the road back they said little. {A} did {B}'s mending for a month."),
    ("*", "", "THE SHELF AND THE JACK",
     "A steel shelf had come down across {A}'s legs at {site}, pinning {A} to the floor in a cloud of old flour. "
     "{B} did not try to lift it. {B} went through three rooms for a car jack, came back with one, and worked it in "
     "an inch at a time while {A} talked and talked to stay awake. The jack went home on {B}'s belt, and {A} oiled "
     "it every week."),
    ("*", "", "FIRE IN THE STOREROOM",
     "The storeroom at {site} was burning when {A} went in for the crate, and the door swung shut behind. {B} came "
     "through the smoke with a wet blanket over {B_his} head and hauled {A} out by the ankles. The crate stayed "
     "inside and burned with everything in it. \"Worth it,\" {A} said, which was a lie, and {B} laughed, which was "
     "another."),
    ("*", "", "THE WALK IN THE DARK",
     "{A}'s lamp went out at {site}, deep in a corridor where the Clickers were working, and {A} stood in the black "
     "with a blank mind. {B} took {A}'s hand and walked {A} out room by room, whispering the turns. Left. Step "
     "down. Stop. At the door {A} did not let go of the hand, and {B} did not ask."),
    ("*", "", "THE BEAM AND THE DUST",
     "The ceiling over {A} at {site} gave a crack and then a long groan, and {B} shoved {A} clear with a flat palm. "
     "The beam fell where {A} had been standing. When the dust settled {B}'s hair was white with plaster, and {A} "
     "was laughing and could not stop, and had to sit down in the road. {B} said it was not funny. It was a little "
     "funny."),
    ("*", "", "ROPE AND GLOVES",
     "The harness had held for years and failed at {site}, with {A} forty feet up and swinging. {B} took the rope "
     "in both gloves and let it run, and the leather smoked, and then {B} wrapped it round a post and lowered {A} "
     "like a bucket. The gloves were ruined. {A} found a pair in a drawer at camp the week after, and said they had "
     "been lying about."),
    ("*", "", "THE GAS IN THE GENERATOR ROOM",
     "A generator had been left running in a closed room at {site}, and {A} went in after a tin and sat down on the "
     "floor with a lazy smile. {B} knew that smell. {B} dragged {A} out by the straps and slapped {A_his} face in "
     "the yard until the colour came back. For a week {A} would not go indoors without saying aloud what {A} could "
     "smell."),
    ("*", "", "THE LOOTER'S PRICE",
     "A looter with a pipe stood in the doorway of {site}, wanting a coat, a bag, perhaps {A}'s boots. {B} stepped in "
     "front of {A} and gave up the coat and the bag in a steady voice, and a knife besides, and the looter went down "
     "the road with the lot. {A} said {B} was a fool. {B} said {A} was alive. The evening ration that night went the "
     "other way, with no word."),
    ("*", "", "THE BOOT IN THE ROOT",
     "{A}'s boot had caught in the soft white root at {site}, and the growth around it breathed a thin gold dust "
     "with every pull. {B} cut the laces and dragged {A} out of the boot and out of the room, and kicked the door "
     "shut on it. The boot is still in there. {A} walked home in a pair of {B}'s spare socks and has been polite to "
     "{B} ever since."),
    ("*", "", "FLAT ON THE ICE",
     "The old lot at {site} had a skin of ice over deep water, and it opened under {A} like a trapdoor. {B} lay "
     "flat on the ice and pushed a rake across to {A}'s hands. It took three tries. When {A} was out, blue and "
     "speechless, {B} took off {B_his} own coat, gave it over, and did not ask for it back until the thaw."),
    ("*", "", "A PACK ON THE ROAD",
     "Dogs were loose on the road at {site}, a feral pack of eight or nine with their ribs showing. {A} had no idea "
     "how to run from them. {B} did, and hauled {A} onto the bed of a rusted truck and stood over the tailgate with "
     "a fence post until the pack lost interest. \"I owe you a good dog,\" {A} said. {B} said the dogs were not the "
     "problem."),
    ("*", "", "A ROCK THE SIZE OF A LOAF",
     "{A} was down in the ditch at {site} with a Runner astride, and the pistol had jammed. {B} came over the lip "
     "of the ditch with a rock the size of a loaf and brought it down on the skull. It took three tries. {A} lay "
     "under the body and looked up with {A_his} mouth open. \"I wanted to say something,\" {A} said. \"I cannot "
     "think what.\""),
    ("*", "", "COUNTED OUT LOUD",
     "{B} counted the steps aloud as the two of them crossed the ledge at {site}, because {A} could not look down and "
     "could not stop looking. Eleven. Twelve. A Runner screamed in the room below, and {B} kept counting. At the end "
     "of it {A} said {B}'s voice was better than any weapon. {B} said it was the only one {B} had."),
    ("*", "", "THE CUP AT DAWN",
     "Every dawn after {site}, a cup of hot water stood by {B}'s bedroll with a pinch of the good tea in it. {B} "
     "asked the cook who had left it, and the cook shrugged. {B} asked the guard, and the guard grinned. {B} drank "
     "it and said nothing, which was how {A} had meant it to be taken."),
    # ------------------------------------------------------------ W with a relation
    ("W", "sib", "THE SERGEANT'S STRIPE",
     "{B} broke the line at {site}, against orders, and ran in under the rifles to haul {A} out of the crossfire. "
     "The sergeant took {B}'s stripe that evening. {A} walked up to the sergeant's tent the next morning and offered "
     "{A_his} own, which was not a thing the army allowed. They were both on latrine duty by noon, and neither would "
     "swap."),
    ("W", "par", "THE RIFLE ON THE RACK",
     "{A} had cleaned the same rifle every Sunday for fifteen years, and never once let {B} touch it. After {site} "
     "{A} laid it across {B}'s bunk with the sling oiled and the bolt wrapped in a clean rag. \"You are faster on "
     "the draw,\" {A} said, which was untrue, and which {B} had the sense not to correct. The sentry at the gate "
     "pretended not to see."),
    ("W", "love", "A DOUBLE SHIFT AT THE GATE",
     "{A} took {B}'s watch at the FOB gate that night, and the next, standing in the cold in a borrowed coat so that "
     "{B} might sleep off {site}. When the sergeant asked why, {A} said it was a matter of rank. The sergeant looked "
     "at the two of them, and at the sleeping bundle in the guardhouse, and wrote it into the log as a swap."),
    # ------------------------------------------------------------ W no relation
    ("W", "", "THE RADIO IN THE FOG",
     "{A}'s radio died at {site}, and {A} stood in the open yard with the Scars' whistles coming closer and no word "
     "from the rest of the line. {B} kept to the frequency on {B_his} own set and talked {A} through the alleys, "
     "street by street, call-sign after call-sign. {A} came in at the rally point and put the dead radio into "
     "{B}'s hands like a gift."),
    ("W", "", "THE DOG THAT SAT DOWN",
     "The patrol dog stopped at the door of {site} and would not go on, and {A} swore at it and put a hand on the "
     "latch. {B} pulled {A} back by the belt. Behind the door waited a nest of Stalkers, already stirring. That "
     "night the dog was fed {A}'s ration, every scrap, by {A}, with an air of great dignity."),
    ("W", "", "TWICE IN THE MUSTER",
     "At the evening muster {A}'s name was read out twice, as an error. It was no error. {B} had pulled {A} off the "
     "street at {site} when the clerk had already marked {A} lost. The clerk struck the line through and wrote it "
     "again, and {A} stood in the rank with a red face. {B} did not meet {A}'s eye, and not out of shame."),
    ("W", "", "A SCOPE FOR A LIFE",
     "The scope on {A}'s rifle was the best in the FOB, lifted off a dead FEDRA marksman and won at dice. After "
     "{site} {A} unscrewed it, wrapped it in an oily rag and left it on {B}'s rifle rack with a note: \"It sees "
     "better than I do.\" {B} mounted it, and shot worse for a week out of pure embarrassment."),
    ("W", "", "OVER THE WALL",
     "{A} was halfway over the wall at {site} when a Scar's arrow struck the stone beside {A_his} hand, and {A} "
     "froze. {B} took the back of {A}'s belt and flipped {A} over like a sack onto the far side. The landing was "
     "bad. The rest of the patrol laughed. {A} limped the whole way home with a grin that did not leave until they "
     "were inside the gates."),
    ("W", "", "A CHAIR AT THE TOP OF THE STAIRS",
     "{A} never liked to ask for things, and the stadium stairs were long. After {site} {B} found a chair waiting at "
     "the top of them, set where the patrol came in, with a mug on the seat. {A} stood nearby, pretending to polish "
     "a lamp. \"Sit,\" {A} said. {B} sat. The lamp did not need polishing, and by midnight it had been done three "
     "times."),
    ("W", "", "WHO DID THE STITCHING",
     "The medic dug a splinter of brick the size of a thumb out of {B}'s shoulder, and looked up. \"Who did the "
     "dressing in the field?\" the medic said. {A} looked at the floor. It had been quick work in a doorway at "
     "{site}, with shaking hands, and it had held. The medic wrote nothing down and gave {A} a tin of bandages for "
     "next time."),
    ("W", "", "THE BAYONET AND THE BREAD",
     "A Scar had {A} down on the cobbles at {site} with a hammer raised, and {B} was the one who came in with the "
     "bayonet. It was ugly, and it was fast. Afterward {A} sat in the mess with a heel of bread and tore it in two "
     "without a word and put half in front of {B}. They ate in silence with the hammer on the table between them, "
     "as proof."),
    ("W", "", "A STRIPE NOBODY ASKED FOR",
     "When the ranks were read, {A} found a new stripe on the roll and a note from the quartermaster: \"At the "
     "request of one who would not give a name.\" {A} knew the name. {B} had spent a month of rations and a good "
     "deal of pride on that stripe, after {site}, and said not a word. {A} wore it with the sleeve rolled down."),
    ("W", "", "A SHOT FROM THE ROOFTOP",
     "The shot came from the roof across from {site}, from a place {A} had not thought to look, and it took a Scar "
     "off the wall before the arrow left the string. {B} lowered the rifle and went on down the road without "
     "turning. {A} caught up and fell in step. Through the length of {map} the two of them walked with their "
     "shoulders touching, like a pair of old horses."),
    ("W", "", "THE BRASS WOLF",
     "There is a belt buckle on {A}'s belt that was not there before {site}, a small brass wolf cut from a casing. "
     "{B} had made it on a bench in the armoury for no reason {B} would admit. {A} wears it every day. When the "
     "quartermaster asked, {A} said it was regulation, and the quartermaster, who knew better, stamped it."),
    ("W", "", "THE FLASK THAT WAS FULL",
     "In the truck home from {map}, {B} held out a flask without looking. {A} drank, and passed it back, and found "
     "it full still; {B} had kept it for one hour of need and had not touched a drop. {A} turned the flask over in "
     "both hands, and said the hour had been a good one. {B} said that was the last of it."),
    ("W", "", "ABSOLUTELY NOT",
     "\"Absolutely not,\" {A} said, when {B} would name no price for {site}. \"You do not get to leave me owing.\" "
     "{B} had no price. That was the problem, and {A} paced the kennels for a whole evening, with the dogs tilting "
     "their heads, trying to think of a debt that could be paid in kind."),
    ("W", "", "THE HOUND IN THE STAIRWELL",
     "A hound broke loose from its handler at {site} and went for {A}'s throat in the dark, and {B} got a forearm "
     "between. The teeth went through the sleeve. The handler, white-faced, hauled the dog off. {B} wore a ring of "
     "blue marks on that arm for a month, and {A} wore a ring of blue marks on {A_his} conscience."),
    # ------------------------------------------------------------ S with a relation
    ("S", "love", "BEFORE THE ELDERS",
     "{A} stood before the Elders and said that {B} had saved {A} at {site}, and asked that a prayer be said. The "
     "Elders heard it with grave faces. Then they gave {A} the right to say it before the whole village at the "
     "evening meal. {A} stood and said it, shaking, and {B} sat with both hands over {B_his} face."),
    ("S", "fri", "THE CARVED BIRD",
     "{A} left a small carved bird on {B}'s bunk, whittled from a splinter of the old boat. \"The Prophet taught "
     "us that love is paid back in kind,\" {A} said, shyly, \"and I have not much kind.\" {B} laughed and set the "
     "bird on the sill. It has stood there since {site}, and the morning light touches it first."),
    ("S", "men", "THE HAMMER PASSED ON",
     "{A} had taught {B} the long grip of the hammer in the hard winter on the island, and had never once been "
     "sure it would be used well. At {site} {B} used it, twice, over the head of a Wolf who had {A} down. That "
     "night {A} gave {B} {A_item}, and said no teacher was ever so repaid."),
    # ------------------------------------------------------------ S no relation
    ("S", "", "THE LAUGH BEFORE THE BULLET",
     "{A} laughed at something in the street of {site}, and the laugh would have been the last of {A} if {B} had "
     "not tackled {A} bodily behind a cart. The Wolf's bullet went through the place where {A} had stood. {A} lay "
     "in the mud and gave thanks in a high, cracked voice that made {B} laugh too."),
    ("S", "", "THE WHISTLE ANSWERED",
     "{A} whistled twice at {site}, the call for help, and heard nothing but the wind. Then, faint, one note from "
     "the roof opposite: {B}. By the time the Wolves had finished searching the wrong rooftop, {B} had come down "
     "the drainpipe. {A} whistled the answer back to {B} every evening for a week, until {B} said it was enough."),
    ("S", "", "THE NEW CUT ON THE CHEEK",
     "{B} had a fresh cut on the cheek from a Wolf's blade at {site}, and the village healer said it would heal as a "
     "scar. {A} asked to see it. Touching two fingers to {B}'s face, {A} said the faithful carry the Prophet's "
     "marks, and {B} carried {A_hers} now, in the same place."),
    ("S", "", "ROPE ON THE BROKEN WALL",
     "{A} was no climber, and the broken wall of {site} had no handholds. {B} threw a rope and held it, and held it, "
     "until the rope burned through {B_his} gloves. {A} was hauled up like a fish. On the shore of the island "
     "afterward {A} knelt and kissed the stone of the landing, and then, with more feeling, {B}'s hands."),
    ("S", "", "FOUR WORDS AT THE FIRE",
     "At the fire after evening prayer {A} stood and said four words before the whole village: \"{B} stood for "
     "me.\" Then {A} sat down, flushed, and was given a bowl of broth to cover it. {B} said it had only been "
     "{site}. The Elder said that is exactly what the faithful say."),
    ("S", "", "A WATCH TAKEN IN SECRET",
     "On the night after {site}, {A} took {B}'s watch on the wall without leave and stood in the cold with the bow "
     "over {A_his} shoulder, so that {B} might sleep. The Elder who found {A} there did not scold. {B} slept "
     "eleven hours, and woke to find {A} still standing, stiff as a post, and proud of it."),
    ("S", "", "A STONE FROM THE BEACH",
     "{A} took a flat stone from the beach below the village and cut one mark in it, the sign for a thing given. "
     "Then {A} walked it up the hill and put it into {B}'s hand. It was too heavy for a pocket. {B} used it as a "
     "doorstop, and stepped over it with care every day, as {A} had known {B} would."),
    ("S", "", "A NAME ON THE SHRINE WALL",
     "Before speaking to {B} again, {A} went to the shrine and said a prayer for {B} by name, which is not lightly "
     "done. The Elder at the shrine raised an eyebrow. \"For {site},\" said {A}. The Elder nodded and added {B}'s "
     "name to the list on the wall, in a hand that shook slightly."),
    ("S", "", "THE KNIFE HILT FIRST",
     "A Wolf had a knife at {A}'s ribs at {site} when {B} threw a stone at the back of the skull. It was not a clean "
     "throw. It was enough. {A} took the Wolf's knife and kept it, and gave it to {B} the same night with the hilt "
     "toward {B_his} hand, which is how the faithful give a thing they cannot take back."),
    ("S", "", "THE LAST OF THE HONEY",
     "The honey jar had been kept for the winter, and {A} had been guarding it with a spoon and a bad temper. After "
     "{site} the jar vanished from its shelf and turned up at {B}'s bedside with the lid on. The Elder in charge "
     "of the stores found out, and wrote the whole matter down as a gift, not a theft."),
    ("S", "", "TOO SHY TO SAY",
     "{A} went to {B}'s door three nights running to say thank you for {site}. Each night {A} stood outside until "
     "the lamp went out, and went away with the words unsaid. On the fourth night {B} opened the door before {A} "
     "could knock and said, \"Come in, then,\" and pulled out the only chair."),
    ("S", "", "THE PRAYER BEADS",
     "The beads were made of seeds from a tree that no longer grew on the island, and {A} had worn them since "
     "childhood. After {site} {A} put them round {B}'s wrist and drew the knot tight. \"They have kept me from "
     "harm,\" {A} said. \"Let us see if they can do it twice.\""),
    ("S", "", "A BOW RESTRUNG",
     "{B}'s bowstring had frayed to a thread at {site}, and {A} had watched it do so and said nothing. In the "
     "morning a new string lay waxed on {B}'s pillow, twisted from {A}'s own spare hair-cord and tested "
     "against a door post. It shot true. {B} did not ask where the cord had come from, and {A} did not offer."),
    ("S", "", "LOW TIDE OATH",
     "At low tide {A} walked {B} out along the wet stones below the village, where no one could hear, and swore by "
     "the Prophet to carry {B_his} share of the next hard job. It was not a pledge the Elders would have approved. "
     "{B} said the water was cold. {A} said that was the point, and the oath stayed made."),
]

POOLS["raid.first"] = [
    # ------------------------------------------------------------ "*" (25)
    ("*", "", "THE SMELL AT THE DOOR",
     "The first thing that met us at {map} was the smell: damp plaster, old smoke, and under both a sweetness we "
     "all knew and none of us named. {A} tied a wet cloth over {A_his} face. {B} went in first with a hand on the "
     "frame, feeling for the give of the boards, and called back that {site} was dry. It was the only good news "
     "of the day."),
    ("*", "", "NOT A BOOTPRINT",
     "The dust inside the door of {map} lay smooth as flour, and {B} stood over it for a long breath before "
     "breaking it. No one had walked there in a long time. {A} said that was either very good or very bad. "
     "At {site} it turned out to be a little of both."),
    ("*", "", "THE PLAN ON THE CRATE LID",
     "{B} scratched the floor plan of {map} into the lid of a crate with a nail, door by door, on the way home. "
     "{A} added what {B} had got wrong: the stairs at {site2}, the blind corner, the window that looked "
     "like a door. The lid hangs by the entrance of the camp now. We read it before every raid, like scripture."),
    ("*", "", "LEFT OR RIGHT",
     "\"Left,\" said {A}, at the first fork of {map}. \"Right,\" said {B}. They stood in the hall a long moment, "
     "and then went left, because {A} had the lamp. It was the wrong way. It led to {site}, which was the "
     "right place to start, and neither of them ever mentioned the quarrel."),
    ("*", "", "A SUN IN CRAYON",
     "At {site} there was a drawing on the wall in crayon, a house, a sun with a face, and four small figures "
     "holding hands. {A} stood in front of it a long time with the lamp lowered. {B} touched {A}'s shoulder "
     "and said we would leave it as it was. We did. It is the one thing from {map} that we have never moved."),
    ("*", "", "KNOTS ON A STRING",
     "{A} had a length of cord on the first raid at {map}, and tied a knot in it for every one of the dead "
     "that rose to meet us. Eleven by dusk. {B} read the knots back to the camp that night, standing by "
     "the fire, and put the string in a jar. We learned from it where the place kept its worst."),
    ("*", "", "B WENT FIRST",
     "Someone has to go through a new door first, and at {map} it was {B}. {A} stayed in the street with the rope "
     "tied round {A_his} waist and the other end round {B}'s, and let it out foot by foot. The boards held. At the "
     "end of the rope was {site}, and {B}'s face, grinning in the dark like a lantern."),
    ("*", "", "FOUR O'CLOCK",
     "By four the light had gone out of the windows of {map}, and we learned that the place goes dark all at "
     "once, like a held breath. {A} lit the lamp, and {B} blew it out again, because a lamp is a flag. We "
     "finished {site} by touch, and came home with a rule: out before the light goes."),
    ("*", "", "THE PLACE KNEW US",
     "The infected at {map} were at {site2} before we were, as if they had been waiting. {A} said it was luck. "
     "{B} said a thing that stands that still has been taught to. We went out the way we came and spent a "
     "week working out what had called them. It was only noise, which is all it ever is."),
    ("*", "", "PIGEONS IN THE HALL",
     "A flight of pigeons went up from the rafters of {site} at the first footstep, with a sound like a bedsheet "
     "torn in half. {A} dropped to one knee, and {B} stood with a hammer raised over {A}, and nothing came. We "
     "laughed all the way to the next room. Then we learned how sound carries across {map}, like a bell, and stopped "
     "laughing."),
    ("*", "", "THE WRONG STAIRS",
     "{A} took the wrong stairs at {map}, and they ended in a wall at {site2}, and the way back was full. "
     "{B} found the second stair, a servant's one, behind a cupboard. It was narrow and black and smelled "
     "of rats, and it was the only reason either of them was home by supper."),
    ("*", "", "A BED STILL MADE",
     "In one room of {map} the bed was made. The blanket was square, the pillow plumped, a pair of slippers "
     "set at the foot. {A} said the people had left in good order, and {B} said that was worse. We "
     "took the blanket and left the slippers, and {site} felt like a house to us the rest of the day."),
    ("*", "", "A DOOR THAT LOCKED",
     "{B} found the door at {site2} that still had its lock, and a good one, and a key in it. We took turns "
     "sleeping in that room, two hours each, with the key in a fist. It was the first time at {map} "
     "that anyone had slept. {A} took the last turn and woke us at dawn with a mug of cold tea."),
    ("*", "", "OTHER HANDS ON THE WALL",
     "Someone had been to {map} before us. There were marker arrows on the plaster, dates, and a name, "
     "\"Dell was here,\" with a line under it. {A} added a small mark of the camp beneath the last one. "
     "{B} said it was the nearest thing to a signature that a stranger could leave."),
    ("*", "", "FROM THE ROOF",
     "From the roof above {site}, {B} could see {map} laid out like a spilled game: the roads, the broken bridge "
     "of {site2}, the long dark of the middle. {A} climbed up with a stub of pencil and a torn map and "
     "wrote down what {B} read out. It took the afternoon. It was worth three raids."),
    ("*", "", "A JAR OF SEEDS",
     "In a kitchen at {site} {A} found a drawer of seed packets, tomato, bean and carrot, the paper gone soft as "
     "skin. {A} counted them like coins. {B} carried them home inside {B_his} shirt, against the skin, as if they "
     "were alive. It was the best thing anybody brought out of {map} that year."),
    ("*", "", "THE WRONG KIND OF QUIET",
     "There was no sound at all in {map}, no wind, no drip, no birds, and we all felt it in the teeth. {A} said it "
     "was the quiet of a held breath. {B} stood at {site} listening so hard that {B_his} eyes watered. The first "
     "click came an hour later, and it was almost a relief."),
    ("*", "", "A GREY BLOOM OVERHEAD",
     "At {site2} a growth had come in through the plaster and spread across the ceiling in a soft grey "
     "bloom, and the air under it was thick as milk. We had not met that in {map} before. {A} and {B} "
     "pulled the cloth over their faces and backed out without a word, and from then on every one of us "
     "carried a mask."),
    ("*", "", "SOMEONE ELSE'S TRACKS",
     "Boot prints crossed the mud outside {site}, fresh, a size or two smaller than {B}'s, with the "
     "drag of a heavy bag in the left. {A} followed them for a hundred yards to a wall, and a rope, "
     "and a place where they stopped. We never learned who walked {map} before us. The rope is still "
     "there."),
    ("*", "", "WATER AT LAST",
     "The tap at {site} coughed and spat brown, and then ran clear. {B} cupped a handful and tasted "
     "it and stood a long while with eyes shut. \"Cold,\" {B} said, as if reporting a miracle. {A} "
     "filled every bottle we had. That day {map} stopped being a place to rob and became a place to return to."),
    ("*", "", "THE LIST AT THE FIRE",
     "That night {A} stood at the fire and recited what {map} had given us: salt, a pot, three books "
     "with the covers off, and the way to {site2}. {B} corrected two items and the number of books. "
     "The cook said it was a good beginning and that we should have a longer list next time. We "
     "have never had a shorter one."),
    ("*", "", "A DOOR THAT HELD",
     "The door at {site} was oak, three inches thick, and it held against everything that came at it that "
     "afternoon. {B} named it The Gentleman. {A} said the first raid on {map} was won by a piece of "
     "furniture. We shut it behind us on the way out, gently, out of respect."),
    ("*", "", "FLIGHTS OF STAIRS",
     "{B} counted the flights at {map} aloud, because {A} had bet a ration on the number, and {A} lost "
     "by two. They went up to {site2} and down again, and found two more on the way. It was a poor "
     "way to learn a building, and every raid since has used the count."),
    ("*", "", "HOME IN THE DARK",
     "We were late. The lamp on the wall at camp had been lit for hours when {A} and {B} came in through "
     "the gate, grey with the dust of {map}, and the guard would not take a word from either until "
     "they had eaten. {A} fell asleep with the spoon in {A_his} hand. {B} talked of {site} "
     "until the fire died down."),
    ("*", "", "WHAT THE RIVER WANTED",
     "Beyond {site}, the road of {map} simply ran into water, and the water ran on, wide and brown, with "
     "a roof sticking up out of it. {A} threw a stone in to measure the depth and it never made a sound. "
     "{B} said we would come back with a boat. Next time we did."),
    # ------------------------------------------------------------ W (10)
    ("W", "", "ISAAC WANTED A REPORT",
     "On the first raid of {map} the radio carried every word to the FOB, and Isaac asked for {A} by name. "
     "\"What have we got?\" Isaac said. {A} said a roof, a road, and a handful of doors. {B} took the "
     "radio and said \"and {site}.\" Isaac said that would do for a start."),
    ("W", "", "A PLAN IN PENCIL",
     "The quartermaster's table at the FOB had a new sheet pinned to it by morning, a plan of {map} in "
     "pencil, drawn by {A} from memory and fixed by {B} with a ruler. It was the first plan of the place "
     "the Wolves ever had. By the end of the week there were three more pinned over it."),
    ("W", "", "THE DOG DID NOT LIKE IT",
     "The dogs would not settle in {map}. The lead hound sniffed along the kerb at {site} with its hackles "
     "up, and sat down, and would not move. {A} read the dog. {B} read the building. We went in at "
     "the back door in the end, and got out with all our fingers."),
    ("W", "", "HAND SIGNS AT THE GATE",
     "{A} taught the patrol the new hand signals at the gate of {map}: a closed fist for halt, two fingers "
     "for the stairs, a flat palm for do not. {B} used the wrong one at {site} and led half the line into "
     "a dead end. By evening everyone could do it. The sergeant said that was how a patrol is made."),
    ("W", "", "OUR BANNER ON THE DOOR",
     "{B} chalked the wolf's head on the front door of {map}, big enough for the Scars to read it from the "
     "street. {A} said it was too early to claim the place. {B} said it was never too early to be seen. "
     "The door was clean by the next raid, and the wolf's head was back by dinner."),
    ("W", "", "THE RIFLES STAYED QUIET",
     "The orders for {map} said no shooting unless there was no choice, and we kept to them, with "
     "knives, hatchets and bad language. {A} dropped three in the hall of {site}. {B} dropped two. "
     "The rifles stayed on our shoulders, and the sergeant said that was exactly why we came home."),
    ("W", "", "FIRST WATCH AT THE CORNER",
     "On our first night near {map} {A} held the corner of {site} with a rifle and a flask of cold tea. "
     "{B} had the other corner and a second flask. Nothing came. At dawn we found the two of them "
     "asleep back to back, with the guard dog between, all three snoring."),
    ("W", "", "THE LIEUTENANT'S QUESTIONS",
     "Back at the stadium the lieutenant asked what {map} was like, and {A} said \"Big.\" The lieutenant "
     "asked for more. {B} said it smelt like a church that had a bad year, and that {site} had a "
     "door worth fighting for. The lieutenant wrote down \"big\" and \"church\" and nothing else."),
    ("W", "", "A SCAR'S MARK ON THE WALL",
     "Cut into the plaster at {site} was the Scars' sign, a crude sunburst, with a date, and beneath it "
     "an offering of cloth. {A} stared at it with the hair rising on {A_his} neck. {B} scratched it out "
     "with a bayonet, and wrote the Wolves' number over it. The Scars would have to try harder."),
    ("W", "", "SUPPLIES FOR THE STADIUM",
     "The FOB's trucks came up to the edge of {map} at dusk, and {A} and {B} loaded them from "
     "{site}: tin, rope, a case of dry matches, and a surgeon's saw nobody wanted. The driver "
     "said it was the first honest haul in a month. We called {map} lucky, and meant it."),
    # ------------------------------------------------------------ S (10)
    ("S", "", "THE ELDER'S BLESSING AT THE DOOR",
     "Before we went into {map} the Elder laid two fingers on each forehead and said the old words of "
     "the Prophet: a new road is a new trial. {A} bowed and {B} did not, and the Elder said nothing. "
     "At {site} we found the road. It was a trial, and we met it."),
    ("S", "", "KNOTS ON THE LINTEL",
     "{A} tied a knotted cord to the lintel of the first door of {map}, a little sign that the faithful "
     "had come. {B} tied a second beside it, longer, for the way back. We hung a third at {site2}. "
     "The Elder said the Prophet had never asked for so much string, and told us to take the cords home."),
    ("S", "", "THE MAP IN THE ASHES",
     "That night {B} spread the ashes of the fire on the floor of the long house and drew {map} in them "
     "with a stick, the doors and the stairs and the dark of {site}. {A} kicked a line out where it was "
     "wrong, and drew it again. In the morning the ash was gone, and everybody knew the map."),
    ("S", "", "OUR WHISTLES IN A NEW PLACE",
     "At {map} we had to invent whistles. {A} gave the call for down, and {B} gave the call for danger "
     "behind, and for a long afternoon the two of them argued the notes over the length of {site} "
     "until the whole party could do them. The Elder said a people is the sound it agrees on."),
    ("S", "", "THE LINE OF PRAYER ON THE WALL",
     "{A} cut a short prayer into the plaster at {site2}, in the crooked letters of the island, to "
     "bless the place. {B} cut a second under it, for the dead. The infected came for the noise of "
     "it, and we met them with hammers. Afterward the two prayers stood on the plaster, one above the "
     "other, with a fresh dent between them where a Runner had hit the wall."),
    ("S", "", "A WOLF'S MARK IN THE STREET",
     "On the road to {site} we found a Wolf's sign painted on a wall, a dog with a tongue, and a "
     "number in red. {A} spat on it. {B} drew a sunburst over it with a stick of charcoal, "
     "and we went on. The Elder, hearing of it, said we had named the road, and it was ours."),
    ("S", "", "THE BOW IN THE STAIRWELL",
     "A new place is a bad place for a bow. The stairwells at {map} were too narrow to draw in, and {A} "
     "knocked a bolt off the wall with an elbow. {B} laughed so hard that the whole stair "
     "answered. We left the bows outside and went in with hammers, and found {site}."),
    ("S", "", "WHAT THE ELDER ASKED",
     "The Elder wanted us to say what we had seen at {map}, and made each one speak in turn, in "
     "order of age. {A} said the doors. {B} said the dust. The youngest said the quiet at {site}, "
     "and the Elder bowed, and told us the child was right."),
    ("S", "", "A NAME FOR THE PLACE",
     "We had no word for {map} in the old teachings, so {A} made one: the Long House. {B} said it "
     "was a poor name, and the Elder said that the Prophet had named worse. By the end of the "
     "week it was on every tongue, with {site} as its heart."),
    ("S", "", "THE FIRST FIRE OUT THERE",
     "We lit the first fire at {map} in the lee of {site2}, small, with a hammer propped against the "
     "wall and a rag hung over the glow. {A} stirred the pot and {B} watched the dark. Neither said a word of prayer, but "
     "when the soup was ready both bowed their heads over it, and ate."),
]
