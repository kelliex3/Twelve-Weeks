"""Wave-4 clan lore text: deaths of hunger and of sickness in a starved camp."""
POOLS = {}

POOLS["fade.hungry"] = [
    # ---- any faction ----
    ("*", "", "NOTHING LEFT TO FIGHT WITH",
     "The medic called it a common sickness, the kind a fed body throws off in three days. {A} had been living on broth "
     "and promises for a long time by then. {B} rubbed the last pinch of sugar along {A}'s gums with a fingertip, because "
     "there was nothing else to give. {A} died on the fourth night, and the sugar tin stayed open on the sill."),
    ("*", "", "A BELT WITH NO MORE HOLES",
     "{B} borrowed the awl from the cobbler and punched a new hole in {A}'s belt, the third that month, and the fourth "
     "never came. {A} was shivering too hard to notice the work. By morning the sickness had taken {A}, and the belt lay "
     "across the blanket still pulled to its last hole, a loop of leather around nothing much. {B} did not unbuckle it."),
    ("*", "", "THE BOWL KEPT WARM",
     "{A} slept through the supper call, so {B} carried the bowl back to the bunk and set it on the stove lid under a cloth. "
     "It was thin stuff, water with a few grains of rice in it. {B} warmed it again at midnight, and again before dawn. "
     "When the light came {A} was past eating, and {B} drank it standing up, because pouring it out seemed worse."),
    ("*", "", "SIX BORROWED BLANKETS",
     "{B} went door to door asking for blankets, and the camp, which had nothing, gave six. They were piled on {A} until "
     "the shape underneath was hard to find. The shaking did not stop, because the cold was coming from the inside, where "
     "there was no fuel left to burn. {B} knew it by the second night and went on tucking in the corners anyway."),
    ("*", "", "PINE NEEDLE TEA, GONE COLD",
     "The pine needle tea was meant to be drunk hot, and {B} made it hot, and {A} slept, and it went cold, and {B} made it "
     "hot again. Five cups stood in a row on the crate by the end, each with a skin of green. {A} never lifted one. "
     "Once, with eyes shut, {A} had said it smelled like Christmas."),
    ("*", "", "THE LAST OF THE ACORN FLOUR",
     "{B} had been saving a fist of acorn flour for a day that deserved it. Instead {B} stirred it with snow water, "
     "flattened it on the stove plate and fed {A} a corner of the grey cake. {A} chewed for a very long time and said it was "
     "better than it looked, then slept. The rest of the cake dried on the plate, and {B} kept holding it."),
    ("*", "", "A HAND TOO LIGHT TO FEEL",
     "Near the end {A}'s hand in {B}'s was so light that {B} kept checking it was still there, pressing a thumbnail until "
     "it went white and waiting for the colour to come back. It came back each time more slowly. The medic stood in the "
     "doorway with an empty satchel and no way to say so. {B} went on watching the nail until the colour did not return."),
    ("*", "", "A RAG TO SUCK ON",
     "{A} could no longer lift a spoon, so {B} soaked a clean rag in what passed for soup and let {A} suck the corner like "
     "a child. It was an indignity {A} accepted with a nod. Afterwards {B} washed the rag at the pump and hung it on the nail "
     "above the bunk, where it stayed a long while."),
    ("*", "", "YES, THERE'S PLENTY",
     "\"Is there any of the...\" {A} said, and could not find the end of it. \"Yes,\" said {B}, \"there's plenty,\" a lie "
     "they both heard. {A} smiled at it as at a gift. It was the last whole sentence, and the sickness took the rest of "
     "{A} through the night while the pot on the stove boiled water around a clean stone."),
    ("*", "", "BOOTS BY THE BUNK",
     "{A}'s boots stood by the bunk with the laces knotted, because {A} kept saying tomorrow, tomorrow, I will be up for "
     "the work party. After the burial {B} had the soles stuffed with straw and put them on. They did not fit, and "
     "{B} wore them anyway through the whole of that winter."),
    ("*", "", "A PLANT TOWARD A WINDOW",
     "Through the wall came the smell of boiling, someone's hoarded handful of lentils, and {A} turned {A_his} head toward "
     "it like a plant toward a window. {B} did not go and beg. {B} sat and described the smell back, onion, bay leaf, a "
     "thread of smoke, until {A} was asleep, and then went on describing it to the dark."),
    ("*", "", "THE LAST MATCH",
     "{B} had one match left and a choice. It could light the stove for an hour of warmth, or the candle stub for the "
     "prayer, and {A} had always been the sort to want light on the face. {B} struck it for the candle. {A} died with a "
     "small flame wobbling on the crate and the stove gone cold, and in the morning {B} could not say it was wrong."),

    # ---- WLF ----
    ("W", "", "THE CLINIC UNDER THE EAST STANDS",
     "The clinic had a cabinet of empty brown bottles and a nurse who kept shaking them anyway, as if one might still "
     "produce a tablet. {A} lay on a cot made of two benches. {B} queued at the mess line with {B_his} own card and then "
     "with {A}'s, and carried the second bowl down the dark ramp without spilling it. {A} never woke to eat."),
    ("W", "", "THE QUARTERMASTER'S PEN",
     "After the death {B} brought {A}'s ration card to the quartermaster, who had to strike the name from the list. The pen "
     "hung over the page. \"I can leave it a day,\" the quartermaster said, which both of them knew was only a kind way of "
     "saying the bowl would not be eaten. {B} said strike it. The line went through {A}'s name as clean as a fence rail."),
    ("W", "", "KIBBLE IN THE DOG RUN",
     "In the last weeks {A} took to sitting at the end of the dog run in the evenings, and the handlers said later "
     "that {A} had once pressed a single kibble pellet into a palm, sniffed it and put it back, because they counted "
     "every scoop. The dogs knew something was wrong. When {B} came down to tell them, the biggest laid its chin on "
     "{B_his} boot."),
    ("W", "", "STATIC FROM JACKSON",
     "{B} sat in the radio shack three nights running asking Jackson for medicine and got static, once a man's voice reading "
     "out a number, once nothing at all. On the third night the operator lifted the headset gently off {B}'s ears. "
     "{A} had gone an hour before, on the second level, and nobody had liked to interrupt."),
    ("W", "", "PEACHES FROM THE GREENHOUSE SHELF",
     "{B} broke the padlock on the shelf behind the greenhouse where the canned peaches were kept for the officers, and "
     "came out with one tin inside {B_his} coat. The syrup went into {A} off a spoon, a thread at a time, and {A} said it "
     "tasted yellow. {B} was put on latrine duty for a month. It was the best price {B} ever paid for anything."),
    ("W", "", "ISAAC ON THE LOUDSPEAKER",
     "Isaac's voice came over the loudspeakers in the evening, saying the convoys would come, the stadium would hold, "
     "stand firm. {A} had been listening with eyes shut. \"Turn it down,\" {A} said, perfectly reasonably. {B} reached up and "
     "pulled the plug out of the wall, and the room went quiet. It was the quiet {A} died in."),
    ("W", "", "STENCILLED NAMES IN THE LOCKER ROOM",
     "They had put {A} on a cot in the old locker room, under a row of steel hooks where the players' names were still "
     "stencilled. To pass the hours {B} read the names aloud, and {A} laughed at the long ones. The last name before dawn "
     "was one nobody remembered. {B} finished reading it and found the cot silent."),
    ("W", "", "THE MESS LINE, ONE SHORT",
     "In the morning the mess line was one short, {A}'s place bare, and the cook, who had counted bowls for months, "
     "looked at the gap before anyone said a word. {B} walked up with an empty tin all the same. The cook filled it "
     "halfway and did not ask whose. {B} carried it to the bunk and set it by the pillow, where it went cold."),
    ("W", "", "CHALK ON THE PATROL BOARD",
     "{A}'s name stayed on the patrol board two days, chalk on slate, because nobody on the night shift wanted to be the one "
     "to wipe it. {B} did it in the end with the heel of a hand, standing on a crate, and the chalk worked into the creases "
     "of the palm. It would not wash out at the pump. By supper the whole camp knew without being told."),
    ("W", "", "THE STRIPE ON THE SLEEVE",
     "{B} unpicked the rank stripe from {A}'s sleeve with a razor blade, stitch by stitch, to hand back to the quartermaster. "
     "It took the whole evening, because the thread was good and the hands were not steady. The stripe went into the box "
     "with the others. The sleeve {B} kept, because it was warm."),
    ("W", "", "THE GRAVE DETAIL",
     "The ground below the south ramp was frozen, so {B} began alone with a trowel, for {A}, and the camp came out "
     "one by one with whatever they had, a bayonet, a mess tin, a boot heel. The hole was shallow and exact. Nobody "
     "had the breath for words, and the dogs lay down in a line along the fence while it was filled."),
    ("W", "", "A DEER IN THE RIVER",
     "{B} stood at the clinic door as the foragers came in with their packs flat and their faces turned away, and "
     "understood the look before a word was said. \"There was a deer,\" the youngest said. \"We lost it at the river.\" "
     "{A} had died an hour before the deer."),
    ("W", "", "SIX BISCUITS IN A CAP",
     "The radio operators kept one sealed tin of biscuits under the desk for emergencies and had argued for a week over what "
     "counted. The morning {A} stopped eating, the operator broke the seal without a word and carried six biscuits down to "
     "the clinic in a cap. {A} turned one over and over in {A_his} fingers, too weak to bite, and held it to the end. "
     "{B} ate the rest in the corridor and wept at the taste of butter."),
    ("W", "", "A WARM BRICK ON THE HOOD",
     "{B} heated a brick on the engine block of the one truck still allowed fuel, wrapped it in a sock, and ran it down "
     "the ramp every hour to put under {A}'s feet. By the second day the driver had stopped asking and simply had it "
     "waiting on the hood. {A} died with warm feet. The next morning the driver left a brick there anyway, out of habit."),

    # ---- Seraphites ----
    ("S", "", "THE BOATS CAME IN LIGHT",
     "The fishing boats came in at dusk with the nets folded dry, and the whole pier saw it before they were tied "
     "up. {B} was on the stairs from the sick house when the whistle passed the news along, one long note and "
     "nothing after. When {B} went back up, {A} had gone, and an Elder sat by the bed with both hands wrapped round "
     "{A_hers}."),
    ("S", "", "A BOWL AT THE LONG TABLE",
     "At the communal table that night {B} set out {A}'s bowl in its usual place, and nobody told {B} not to. It held broth "
     "with a curl of kelp in it and a few shreds of crab. The Elders let it stand until the meal was done, and then the "
     "youngest cleared it away with both hands, the way one carries something alive."),
    ("S", "", "KELP BROTH AND A WHISTLE",
     "{B} boiled kelp for a day and a night, because the Elders said the sea would feed the faithful, and strained the "
     "green water into a cup. {A} drank half and whistled the small two-note call that meant thank you, which was all "
     "that was left of a speech. {B} answered it. Nothing answered {B}."),
    ("S", "", "WHAT THE ELDER SAID ABOUT SHARING",
     "An Elder came to the bed and told {A} what the Prophet had taught about sharing, and about the sea that gives and "
     "takes back. {A} listened with courtesy, then asked for a crab claw to suck on, as a child would. There were none. "
     "{B} sat in the quiet after the Elder left, not knowing whether to laugh."),
    ("S", "", "THE SCAR ON A THIN CHEEK",
     "{B} traced the old scar on {A}'s cheek with a fingertip, the one cut at the commitment, which stood up now like a "
     "ridge in a field with the face sunk beneath it. {A} let it happen. The healer had said it would be soon. It was soon, "
     "and the scar was the last thing on that face that still looked strong."),
    ("S", "", "EARTH INSTEAD OF THE SEA",
     "The Elders had meant to give {A} to the sea, but the boats were too light to row past the breakers and the faithful "
     "too weak to haul them. So the earth took {A}, on the slope above the village, in a bed of cut ferns. {B} dug it with a "
     "hammer head for a trowel. The prayer was short because breath was short."),
    ("S", "", "THE HEALER'S EMPTY JARS",
     "The healer sat with {A} through the dark, taking the dried jars down from the shelf one after another, every one "
     "empty, and putting each back with great care. By dawn every jar had been turned. {B} understood the courtesy of it: "
     "even failing, the healer gave {A} the hours. {A} went with the first gull."),
    ("S", "", "ONE CRACKED EGG",
     "{B} climbed the north cliff for gull eggs in the wind, with a rope round the waist and a basket on the back, and "
     "fell short of the nests twice. The one egg brought down was cracked. {B} held it to {A}'s lips, and the yolk went in. "
     "{A} swallowed and said it was salty, and said nothing more."),
    ("S", "", "FISH OIL IN THE LAMP",
     "The lamp by the bed burned fish oil, and the smell filled the room, which on any other week would have made anyone "
     "hungry. {A} turned toward it and breathed in, and {B} thought, that is not light, that is dinner, and wanted to "
     "laugh and could not. When the oil ran out the room went dark, and {A} went with it."),
    ("S", "", "THE ELDER SERVED THE MOURNER",
     "That evening an Elder carried the pot to the head of the table, lifted the lid, and served the children first, "
     "then the old, then {B}, who had lost {A}, before anyone else. {B} held the bowl in both hands and could not "
     "raise it. The Elder waited, and the whole room waited, and at last {B} ate."),
    ("S", "", "A BOW ON THE LONGHOUSE PEG",
     "{A}'s bow hung on the longhouse peg with the string slack, because {A} had not been able to draw it for a month and "
     "had gone hunting all the same, only by pretending, the whole way up the hill. {B} took it down and found the "
     "string had stretched like a tired thing. {B} tied a new one by lamplight and hung it back."),
    ("S", "", "ONE LONG, ONE SHORT",
     "At the sick house door a whistle hung on a nail, for those who could not call out. {A} had blown it every night "
     "the first week, one long and one short, which meant water. {B} came every time. On the last night it sounded once, "
     "very faintly, and {B} ran."),
    ("S", "", "SALT ON THE SOUP",
     "The village had salt and nothing to put it on, so {B} salted a soup of boiled bones until it stung the tongue, "
     "and {A} sipped it and said the sea was in it. It was an old sailors' joke from before the Prophet. {A} "
     "laughed, and the laugh turned to coughing, and {B} held {A_his} head until it eased. It did not come again."),
    ("S", "", "NEEDLES WITHOUT WOOL",
     "{B} kept the night watch with the old women, who had come to sit without being asked, their needles clicking with no "
     "wool on them, the habit of hands. They hummed one of the Prophet's tunes, a verse and then the same verse again. "
     "{A} slept inside it. At dawn the needles stopped, one pair at a time, and {B} knew what the stopping meant."),
]

POOLS["fade.starve"] = [
    # ---- any faction ----
    ("*", "Anokid", "THE SNARE LINE",
     "{A} ran the snare line every dawn and brought back rabbits, skinned them at the trough and handed them to the cook, "
     "and never once sat down to the stew. {B} noticed that the pelts piled up in {A}'s corner and the meat never did. "
     "After the burial {B} found a pair of mittens, stitched from the soft ones, folded on the pillow."),
    ("*", "Anokid", "A WATCH FOR THREE EGGS",
     "{A} traded the wristwatch to a passing trader for three eggs and boiled all three for {B}. \"What time is it?\" {B} "
     "asked later, out of habit, and {A} held up a bare wrist and said \"Late enough.\" It was a joke they kept making for "
     "weeks. The week it stopped being funny was the week the wrist got too thin to hold a watch anyway."),
    ("*", "Anokid", "THE COOK'S SHIFT",
     "{A} asked for every shift at the stove, since the cook is allowed a taste, and {B} saw nothing wrong in it until the "
     "evening {B} looked closely at the tasting spoon. It was dry. It had been dry for a month. {A} stood stirring in the "
     "steam with a face full of kindness, and did not turn when {B} said {A_his} name."),
    ("*", "Anokid", "RECIPES ON OLD LABELS",
     "{A} wrote recipes on the backs of old tin labels, with a stub of pencil, for {B}, for when things got better. Stew "
     "with dumplings, a way with dried apples, bread with no yeast. {B} read them aloud at night and {A} corrected the "
     "pinches. After the funeral {B} made the stew on the first day there was meat, and burned it, and ate it anyway."),
    ("*", "Anokid", "THE FAR END OF THE BENCH",
     "{A} always sat at the far end of the bench, so that the seconds, when there were seconds, went the other way. "
     "{B} watched the pot travel along the bench and stop short of {A}, week after week, and said nothing, because "
     "{A} had a way of lifting one eyebrow. The bench was never moved after. Newcomers sat at the other end."),
    ("*", "Anokid", "A BOOK FOR TURNIPS",
     "{A} owned one book, a paperback with the cover gone and the pages swollen from the damp, and knew most of it by "
     "heart. One morning it was gone, and a sack of turnips stood in its place beside the bunk. {B} ate the turnips. "
     "{A} told the story of the book from memory all that winter, chapter by chapter, getting slower."),
    ("*", "Anokid", "THE CAT AT THE BACK DOOR",
     "Every evening {A} carried a scrap to the back door for the stray cat that lived in the woodpile, and {B} teased "
     "{A} for it, since the cat looked better fed than anyone in camp. The scrap was always the better part of {A}'s bowl. "
     "The cat still waited at the door for a week after the burial, and {B} went out each night and stood with it."),
    ("*", "Anokid", "THE TIN THAT WAS PEACHES",
     "A tin with no label turned up on the shelf, and {A} shook it and declared it peaches, and every meal after that "
     "{A} said it again, holding the tin up to the lamp. It was beans. {B} knew by the second week. {B} ate the beans, "
     "and {A} drank the juice and said it was the sweetest peach juice in the whole city."),
    ("*", "Anokid", "THE HAND MILL",
     "{A} ground acorns on the hand mill all week, turning the crank in the corner where the draught was worst, and the "
     "flour went into everyone's bowl but one. When {A}'s arm began to shake {B} took over the crank, and {A} stood "
     "behind and counted the turns out loud. The count stopped at forty. {B} turned until dawn."),
    ("*", "Anokid", "THE TOOTH IN THE BREAD",
     "{A} bit into the heel of a loaf one evening and a tooth stayed in it, and {A} held it up and laughed, a small bright "
     "laugh, and said it was a very hard loaf. {B} did not laugh. The teeth went one by one over the next month, "
     "all into bread {A} had been told to eat, and then the bread went uneaten."),

    # ---- WLF ----
    ("W", "Anokid", "A CARD WITH NO HOLES",
     "Each meal the cook punched a hole in the ration card, and when {B} went through {A}'s coat for the pocketknife {B} "
     "found the card, nearly clean, a few holes at the top and then paper. {A} had been showing the card at the line and "
     "taking the bowl away to somebody else. {B} stood at the cook's counter and punched the whole card out, hole by hole."),
    ("W", "Anokid", "THE HOUND WITH A SHINING COAT",
     "For a month {A} fed the old hound at the end of the dog run from {A_his} own bowl, because the handlers' rations "
     "had been cut and the hound was no use any more. The hound's coat shone. {B} saw it only when the two were side by "
     "side at the funeral, the dog sleek and {A} wrapped in a blanket that was too big. The hound lay at the foot "
     "of the grave and would not be called."),
    ("W", "Anokid", "THE LAST TOMATO ON THE VINE",
     "{A} volunteered for the greenhouse because it was warm, and picked only what the sick could be given, leaving "
     "the best fruit on the vine for them to be brought later. {A} ate none, in case it counted as theft. The last tomato "
     "was still on the stalk when {A} died, ripe to bursting. {B} carried it to the clinic cupped in both hands."),
    ("W", "Anokid", "THE LEADER'S HAT IN BOTH HANDS",
     "Isaac came down to the bunks, which Isaac never did, and stood at the foot of the bed with a cap held in both hands. "
     "\"I would have fed you if I could,\" Isaac said, to {A}, who was gone already. {B} had never seen the cap off before. "
     "Nobody spoke of it afterwards, and the cap went back on at the door."),
    ("W", "Anokid", "THE BOWL BEHIND THE POT",
     "The cook kept a bowl hidden behind the big pot each night for {A}, because {A} would never take one in the open, "
     "and {A} carried it out under a coat each evening to somebody in the tunnels. {B} followed once and saw whose it was. "
     "The cook went on filling the hidden bowl for a week after, then set the ladle down and sat on an upturned bucket."),
    ("W", "Anokid", "WEIGHING DAY",
     "Every week the clinic weighed everyone, and {B} watched the needle lift less and less each time {A} stepped up, "
     "with {A} making a game of it, balancing on one toe as if that would help. The medic wrote the figure down and "
     "folded the page so {A} could not read it. At the end the needle hardly moved. {A} stepped off and bowed."),
    ("W", "Anokid", "THE SCOPE FOR A LOAF",
     "{A} traded the scope off the rifle to a trader in the tunnels for a loaf of dark bread, and gave the loaf to "
     "{B}, who tore it in half and tried to give it back. {A} stood the bare rifle in the corner and said iron sights "
     "were good enough for anyone. {B} cleaned that rifle for years and never put a scope on it."),
    ("W", "Anokid", "THE DIGGING DETAIL",
     "Hard work earned an extra bowl, so {A} took every digging detail on the grounds, the latrine trenches, the long pit "
     "behind the south lot, and carried the extra bowl to {B} every time, still warm. {B} ate, never asked, and never "
     "questioned how the arms kept swinging. {A} fell asleep at the bottom of the trench one noon, and the others "
     "waited the whole afternoon for the sleep to end."),
    ("W", "Anokid", "SUN FOR FREE",
     "{A} climbed to the upper bleachers every noon to sit in the sun, because the sun cost nothing and the stove cost "
     "wood. {B} went along one day and found it was true: the whole harbour lay out below like a map, silver and flat, "
     "and the sun was a hand on the back. {A} said to come again tomorrow. It was the last place {A} was warm."),
    ("W", "Anokid", "A DIRECT ORDER",
     "The captain ordered {A} to eat before the scouts went out, in front of everyone, and {A} saluted and ate it all, "
     "fast, with a straight back. Then {A} went round the back of the mess and was sick behind the wall, for the "
     "body had forgotten how. {B} held {A}'s shoulders. Nobody ever told the captain."),

    # ---- Seraphites ----
    ("S", "Anokid", "THE FISH HEADS",
     "{A} took the heads and the bones from the communal fish, the part the faithful said was no good, and sat by the "
     "fire sucking on them with a look of great contentment. {B} knew it was a performance and let it run, because "
     "{A} so wanted it believed. By the first frost the fish heads were all that was left of {A}'s appetite."),
    ("S", "Anokid", "THE CRAB TRAPS AT LOW TIDE",
     "{A} tended the crab traps at low tide, hauling them up with bare hands in the cold, and gave every crab to the "
     "village pot. {B} waded out one morning and pulled {A}'s hands out of the water. They were white to the wrist, "
     "stiff as the claws. {A} flexed them in {B}'s grip and said they would warm up on the walk back."),
    ("S", "Anokid", "THE BROKEN LOAF",
     "The Prophet taught that bread is blessed when it is broken, and {A} took that to heart, breaking the loaf into "
     "so many pieces that each was a mouthful and {A_his} own was a crumb. {B} argued, and {A} only smiled, and "
     "broke the next one finer still. At the burial the Elders broke a loaf over the grave. {B} could not take a "
     "piece."),
    ("S", "Anokid", "KELP ON THE LINES",
     "{A} hung kelp on the drying lines in the wind for the sick house, long green ribbons that stiffened with salt "
     "and cracked when bent. {A} ate none of it, saying the sea would provide, and the sea did, for everyone else. "
     "In spring {B} took down the last ribbon, and it came apart in {B_his} fingers."),
    ("S", "Anokid", "THE HAMMER STOPPED",
     "{A} hammered new rails for the fish racks all day instead of eating at noon, a steady knock down the beach that "
     "the whole village learned to set their work by. {B} heard it from the boats, and one afternoon did not. "
     "{B} ran along the sand, and the hammer lay in the shavings with the handle still warm."),
    ("S", "Anokid", "WATER FOR THE SEA BEET",
     "{A} planted sea beet on the bluff in the thin soil, and watered the seedlings every morning from {A_his} own drinking "
     "cup, a mouthful at a time, since the cistern was kept for the sick. {B} found out when the beet came up green and "
     "{A} could not stand to look at it. Nobody else in the village would pull one up."),
    ("S", "Anokid", "SINGING OVER AN EMPTY BOWL",
     "{A} led the singing at the long table, and so loudly that nobody noticed the bowl in front of {A} went away "
     "untouched. {B} noticed the singing was too loud. The hymns got louder through the winter, and rounder, and then "
     "one evening somebody else had to start them. {B} sang the first line and could not finish it."),
    ("S", "Anokid", "THE ELDER ASKED TWICE",
     "Twice at the table an Elder asked {A} if {A_he} had eaten, and twice {A} smiled and said yes. The third time the "
     "Elder put the bowl into {A}'s hands and stood over {A} until the spoon was lifted. {A} swallowed three mouthfuls, "
     "and the body, too long empty, refused them. {B} carried {A} out, and the Elder wept in front of everyone."),
    ("S", "Anokid", "UNRAVELLED",
     "{A} unpicked {A_his} own sweater, row by row, to knit mittens for the watch on the cliffs, and the sweater "
     "shrank to a vest and then to nothing. {A} went about in a blanket and told anyone who asked that it was fashion. "
     "{B} wore the mittens on the watch that winter and could not decide whether to be grateful or angry."),
    ("S", "Anokid", "THE LAST TURN OF THE OAR",
     "{A} pulled an oar on the fishing boat every dawn, though the work had long since passed what {A_his} arms "
     "could do, and the crew learned to row a little harder on that side. They never said it. When {A} did not come "
     "to the pier one morning the oar stayed in its lock, and the boat was rowed that day on a single side."),
]

POOLS["lone.starve"] = [
    # ---- any faction ----
    ("*", "C Anokid", "THE CLEAN PLACE AT THE TABLE",
     "There was a dent in the bench where {A} had sat, and in front of it a clean place on the table. {C} noticed the clean "
     "place the morning after, because every other place had crumbs in it and {A}'s never had, not once in all those weeks. "
     "Nobody had been watching what was not there. {C} wiped the clean place with a sleeve, and then stopped."),
    ("*", "C Anokid", "A COAT TOO BIG",
     "{A}'s coat hung on the nail by the door with the shoulders sagging, and when {C} took it down to give to the next "
     "cold person, the sleeves came to the knuckles and the belt had been pulled round twice. It had fitted once. "
     "{C} could not remember when it had stopped, which was the worst of it, for the camp had walked past it every day."),
    ("*", "C Anokid", "THE TIN OF PEARS",
     "{A} had known where the last tin of pears was kept and never touched it, saving it for a bad day. {C} found it "
     "in the cupboard the morning after, still sealed, the label gone soft. The bad day had come and gone. {C} opened "
     "it at the long table and cut every pear slice thin, so that the whole mess got one, and nobody ate quickly."),
    ("*", "C Anokid", "WHO LAST PASSED THE PLATE",
     "For a week the camp talked about {A} as a lesson, the one who gave too much and so on. {C} put an end to it at the "
     "evening meal by asking aloud who had last passed {A} a plate, and for how long {A} had sat there with nothing to "
     "pass on. The spoons stopped. Nobody could say, and the talk did not start again."),

    # ---- WLF ----
    ("W", "C Anokid", "THE MESS SERGEANT STOOD UP",
     "The mess sergeant came out from behind the counter, which never happened, and stood in front of {A}'s empty "
     "place with the ladle held at order arms like a rifle. Nobody laughed. {C} understood it as an apology, made to a "
     "bench and nobody else, and took off the cap to the ladle."),
    ("W", "C Anokid", "THE DOG THAT FOLLOWED",
     "The young dog that had trailed {A} everywhere refused its own bowl for two days, and {C}, who had been angry at "
     "the waste, finally went and sat on the floor beside it. The handlers said dogs knew. {C} said nothing. On the third "
     "day the dog took a mouthful from {C}'s hand."),
    ("W", "C Anokid", "THE RATION CARD HANDED DOWN",
     "{A}'s ration card was given to the next recruit off the transport, and the recruit would not take it, looking at "
     "the clean paper as if it were a coat from a body. {C} made the recruit take it. \"That is what it is for,\" {C} said. "
     "The recruit used it, and then cried in the line."),
    ("W", "C Anokid", "TINS RINSED AND STACKED",
     "In {A}'s locker {C} found nothing but a spoon and tin cups rinsed and stacked, a dozen or more, the empty ones "
     "{A} had kept from every distribution. The kids in the east tunnels had been drinking from tins that were all too "
     "large, and then, one day, from tins that were just right. {C} carried the stack down."),

    # ---- Seraphites ----
    ("S", "C Anokid", "THE OAR NOBODY TOOK",
     "The oar in {A}'s place on the boat stayed where it was for days, because nobody liked to be the one to take it up. "
     "{C} did in the end, on a grey morning when the boat would not move on four. The grip was worn into two pale "
     "hollows, and {C} fitted both hands into them."),
    ("S", "C Anokid", "THE ANSWER THAT DID NOT COME",
     "At the table the grace whistle goes round, each of the faithful answering in turn, and {A}'s answer, soft and a "
     "little flat, had always come third. That evening it did not. The whistle waited. {C} whistled it in {A}'s place, "
     "and the whole table turned, and the Elder only nodded, and let the next one start."),
    ("S", "C Anokid", "A WEEK TOO LATE FOR THE SERMON",
     "The Elder preached the next day that sharing does not mean giving all, and said it plainly, looking at the "
     "faces of the village. {C} sat on the back bench and thought it a week too late for {A}, and a day, and an "
     "hour. It was the truest thing said at that hall all winter, and it was said to nobody."),
    ("S", "C Anokid", "THE NET NEEDLE",
     "A net needle still hung in the half-mended seine on the drying frame, wound with tarred twine, the knot "
     "unfinished. {C} sat down at the frame at dusk and finished the row, as {A} would have done, and the next, and "
     "the next. By dark the net was whole. It went out with the boats at dawn, and came back full for once."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "I ATE, IN THE ASH",
     "{A} wrote in the ash on the hearthstone with a finger, in big uneven letters, I ATE, so that {B} would see it "
     "when {B} came in from the work. {B} saw it. {B} rubbed it out with a sleeve before anyone else could, "
     "and then sat on the hearth with both hands in the ash, writing nothing."),
    ("*", "Akid chi", "THE PEBBLE IN THE CHEEK",
     "{A} kept a smooth pebble in one cheek through the last weeks, and sucked it, and said it was a sweet. {B} "
     "pretended to be jealous and asked for a lick, and {A} let {B} hold it for a moment, wet and warm, and then took it "
     "back with great seriousness. It was in {A}'s hand at the end, rubbed shiny."),
    ("*", "Akid kin", "THE LULLABY SENT BACK",
     "On the last night it was {A} who sang, thin and off the note, the lullaby {B} had sung every night for a year, and "
     "{B} lay with a head on the small chest and let it be sung. The words were wrong in two places. {B} did not "
     "correct them, then or ever, and sings them wrong still."),
    ("*", "Akid sib", "A BELT BUCKLED TWICE",
     "{A} wore {B}'s old belt, buckled twice round the middle and tied off with a bootlace, and was proud of the "
     "extra length, calling it a sailor's rope. {B} let {A} have it, and let {A} tell the camp so. After the burial "
     "{B} found the bootlace in the dust, still knotted in its small neat loop, and put it on."),
    ("W", "Akid kin", "THE THICK END OF THE POT",
     "The cook ladled {A}'s bowl from the very bottom of the pot, where it was thickest, every day, and winked at "
     "{A} over the rim of the counter as if it were a secret between them. The bowl was never quite full. {B} took "
     "it to the bunk, and {A} ate a few spoonfuls for the cook's sake, and then pushed it away, smiling, to be polite."),
    ("W", "Akid chi", "A PUP ON THE BLANKET",
     "The handlers let a new pup sleep on {A}'s blanket in the last weeks, since the stadium was cold and the little "
     "body gave off warmth. {A} fed it a crumb at a time from a pocket that was always empty, and the pup licked "
     "the pocket anyway. {B} lay awake listening to the two of them breathe. In the morning there was one breath."),
    ("W", "Akid sib", "A CARD WITH GOLD STARS",
     "The quartermaster had pencilled a small star on {A}'s ration card each day, because {A} liked stars, and the card "
     "was a field of them, row on row. {A} showed the stars to everyone in the mess line. {B} put the card in a coat "
     "pocket after, and the stars rubbed grey against the lining, and stayed."),
    ("S", "Akid kin", "SEA GLASS FOR A FISH",
     "{A} gathered sea glass along the strand, green, blue, one the colour of tea, and took it to the pier to trade for "
     "a fish, the way grown people traded. The fishers kept a straight face and gave {A} a herring, and {A} brought "
     "it back to {B} in both hands like a king. The glass stayed in a jar on the sill, and the light came through."),
    ("S", "Akid chi", "THE ANEMONES ARE EATING WELL",
     "{A} knelt over the tide pool every low tide and watched the anemones open, and said they were eating well. "
     "{B} knelt beside and agreed that they were, as the pale petals fed on whatever the water brought them. "
     "\"Tomorrow we will be fat too,\" {A} said, in the voice of a prayer. {B} knelt there until the tide came in."),
    ("S", "Akid sib", "A WHISTLE EVERY HOUR",
     "In the last days {A} whistled every hour from the bunk, the small call that meant I am here, and {B} whistled "
     "back from wherever the work was, at the nets, at the rack, in the yard, so that {A} would never wonder. "
     "{B} kept answering past the hour it was needed, to a room that no longer whistled."),
]
