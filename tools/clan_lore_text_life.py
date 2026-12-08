"""Clan lore text: the LIFE pools of the camp journal (Twelve Weeks).

Prologue (pro.open, the first page: the old intro lore merged with the beat drop on the twelve weeks),
week beats (week.2 .. week.12), love (spark / grow / wed / rift), family (kin.par / kin.sib / kin.elder),
old friends, rivals, debts (owe) and one past.<origin> pool per origin; plus the persona tables
ORIGINS (id, scope, "from" phrase) and ITEMS (scope, indefinite full, definite short).

Rows are (scope, req, "HEADLINE", "body"). Placeholders per SPEC.md only. ASCII punctuation only.
"""

ORIGINS = [
    ("bostonqz", "*", "the Boston QZ"),
    ("olydairy", "*", "a dairy farm outside Olympia"),
    ("tacomadocks", "*", "the Tacoma docks"),
    ("jackson", "*", "Jackson, Wyoming"),
    ("pitt", "*", "the ruins of Pittsburgh"),
    ("seaqz", "*", "the old Seattle QZ"),
    ("sound", "*", "a fishing village on the Sound"),
    ("fireflies", "W", "a Firefly camp in the Cascades"),
    ("stadium", "W", "the barracks under the stadium"),
    ("island", "S", "the island, in the Prophet's own time"),
    ("hillvillage", "S", "a Seraphite hill village"),
    ("spokane", "*", "a church basement in Spokane"),
    ("portland", "*", "a drowned block of Portland"),
    ("tug", "*", "a salvage tug on the Sound"),
    ("rattlers", "*", "a Rattler pen in the south"),
    ("ranger", "*", "a ranger station in the Olympics"),
    ("hospital", "*", "the basement of a Tacoma hospital"),
    ("school", "*", "a FEDRA ration school in Bellevue"),
    ("boatyard", "*", "a boatyard on Lake Union"),
    ("grain", "*", "a grain elevator in Everett"),
    ("bunker", "*", "a prepper bunker above Snoqualmie"),
    ("orchard", "S", "an orchard village on the mainland shore"),
    ("kennels", "W", "the dog kennels under the stadium"),
    ("cannery", "*", "a cannery town on Puget Sound"),
    ("skagit", "*", "a toll bridge camp on the Skagit"),
    ("lodge", "*", "a ski lodge in the Cascades"),
    ("wlfradio", "W", "a WLF radio post on Capitol Hill"),
    ("hermit", "S", "a hermit's cabin on Hood Canal"),
]

ITEMS = [
    ("*", "a harmonica with two dead reeds", "the harmonica"),
    ("*", "a paperback of Watership Down with the cover gone", "the paperback"),
    ("*", "one small shoe on a bootlace", "the little shoe"),
    ("*", "a deck of cards missing the queen of spades", "the deck"),
    ("*", "a brass compass with a cracked lid", "the compass"),
    ("*", "a wedding ring on a leather cord", "the ring"),
    ("*", "a quilt square sewn from three dead people's shirts", "the quilt square"),
    ("*", "a penny whistle bent in a fall", "the penny whistle"),
    ("*", "a mason jar of mismatched buttons", "the jar of buttons"),
    ("*", "a pocketknife with a bone handle", "the pocketknife"),
    ("*", "a hand-crank flashlight that whines", "the crank light"),
    ("*", "a chipped Seahawks mug", "the Seahawks mug"),
    ("*", "a cassette with no player left to run it", "the cassette"),
    ("*", "reading glasses taped at the hinge", "the taped glasses"),
    ("*", "a wristwatch that runs six minutes slow", "the watch"),
    ("*", "a rosary with one bead missing", "the rosary"),
    ("*", "a Polaroid of somebody's wedding", "the Polaroid"),
    ("*", "a dented steel thermos", "the thermos"),
    ("*", "a bicycle bell with no bicycle", "the bell"),
    ("*", "a ration card folded to the size of a stamp", "the ration card"),
    ("*", "a Zippo that catches on the third try", "the Zippo"),
    ("*", "a sewing kit in an Altoids tin", "the sewing tin"),
    ("*", "a grease-spotted cookbook with no cover", "the cookbook"),
    ("*", "a baseball glove stiff as bark", "the glove"),
    ("*", "a road map of Washington marked in three colors of crayon", "the road map"),
    ("*", "a stethoscope with one earpiece taped", "the stethoscope"),
    ("*", "a slingshot cut from a bicycle tire", "the slingshot"),
    ("*", "a toy truck with three wheels", "the toy truck"),
    ("*", "a straight razor honed on a belt", "the razor"),
    ("*", "half a scarf and a crochet hook", "the half scarf"),
    ("*", "a spiral notebook full of bird names", "the bird notebook"),
    ("*", "a pair of ski goggles with one clear lens", "the goggles"),
    ("*", "a ukulele missing its G string", "the ukulele"),
    ("*", "a fishing reel that still turns", "the reel"),
    ("*", "a coin purse of bottle caps", "the purse of caps"),
    ("*", "a photograph of a dog nobody talks about", "the dog photograph"),
    ("*", "a set of dice cut from knucklebones", "the bone dice"),
    ("*", "a lipstick worn to a nub", "the lipstick"),
    ("*", "a Rubik's cube with the stickers peeled off", "the cube"),
    ("*", "a pink hair ribbon gone grey", "the ribbon"),
    ("*", "one left glove, never matched", "the left glove"),
    ("*", "a bar of lavender soap kept in a sock", "the soap"),
    ("*", "a guitar pick on a chain", "the guitar pick"),
    ("*", "a screwdriver set rolled in canvas", "the tool roll"),
    ("*", "a pocket Bible with the Psalms underlined", "the pocket Bible"),
    ("*", "a snow globe with a drained city inside", "the snow globe"),
    ("*", "a tin of mints that held no mints for years", "the mint tin"),
    ("*", "a hand-drawn board for a game with no rules written down", "the game board"),
    ("*", "a child's drawing of a house with seven windows", "the drawing of the house"),
    ("*", "a St. Christopher medal worn almost flat", "the medal"),
    ("*", "a clay pipe carved with a fox", "the fox pipe"),
    ("*", "a tape measure that stops at nine feet", "the tape measure"),
    ("*", "a mirror the size of a playing card", "the little mirror"),
    ("*", "a book of crossword puzzles, all of them finished", "the crossword book"),
    ("*", "a pocket telescope with a scratched eyepiece", "the telescope"),
    ("*", "a harmonica case with no harmonica in it", "the empty harmonica case"),
    ("*", "a pair of knitting needles wrapped in a sock", "the needles"),
    ("*", "a fountain pen with the nib bent", "the fountain pen"),
    ("*", "a bundle of letters tied with fishing line", "the letters"),
    ("*", "a rabbit's foot on a bootlace", "the rabbit's foot"),
    ("*", "a thimble stamped with a state capital", "the thimble"),
    ("*", "a tuning fork in a tobacco pouch", "the tuning fork"),
    ("*", "a wind-up toy bird with a stuck wing", "the wind-up bird"),
    ("*", "a cracked pair of binoculars", "the binoculars"),
    ("*", "a tin cup with initials scratched into the base", "the tin cup"),
    ("*", "a worn Mariners cap with the brim chewed", "the Mariners cap"),
    ("*", "a soup ladle taken from a house that burned", "the ladle"),
    ("*", "a stub of red chalk", "the red chalk"),
    ("*", "a leather bracelet braided from three kinds of cord", "the leather bracelet"),
    ("*", "a mouth organ made from a comb and wax paper", "the comb organ"),
    ("*", "a rolled blueprint of a house that was never built", "the blueprint"),
    ("*", "a brass key to a lock nobody has found", "the brass key"),
    ("*", "a canvas apron stiff with old flour", "the apron"),
    ("W", "a WLF radio handset with a cracked dial", "the handset"),
    ("W", "a dog lead braided from parachute cord", "the dog lead"),
    ("W", "an armband stitched back on twice", "the armband"),
    ("W", "a stadium ticket stub from the last season before the Outbreak", "the ticket stub"),
    ("W", "a rifle sling notched once for each patrol", "the sling"),
    ("W", "a flask engraved with somebody else's name", "the flask"),
    ("W", "a scrap of FEDRA badge sewn inside a collar", "the FEDRA badge"),
    ("W", "a Firefly pin with the paint worn off", "the Firefly pin"),
    ("W", "a coach's whistle from the stadium locker room", "the coach's whistle"),
    ("W", "a clipboard with a muster list in pencil", "the clipboard"),
    ("W", "a leather muzzle for a dog that was put down", "the muzzle"),
    ("S", "a whistle carved from deer bone", "the bone whistle"),
    ("S", "a string of prayer beads cut from alder", "the prayer beads"),
    ("S", "a spare bowstring wrapped in oilcloth", "the spare string"),
    ("S", "a knotted cord with a knot for every winter", "the winter cord"),
    ("S", "a wooden comb with three teeth gone", "the wooden comb"),
    ("S", "a hammer with a mark burned into the haft", "the marked hammer"),
    ("S", "a pouch of dried sage and salt", "the sage pouch"),
    ("S", "a carved wooden gull", "the wooden gull"),
    ("S", "a drop spindle and half a skein of wool", "the spindle"),
    ("S", "a woven reed bracelet", "the reed bracelet"),
    ("S", "a page of the Prophet's sayings, folded soft as cloth", "the folded page"),
    ("S", "a bundle of cedar bark for kindling at the shore", "the cedar bundle"),
]

POOLS = {}

POOLS["pro.open"] = [
    ("W", "C", "THE GATE TOOK ONE MORE NAME",
     "We signed on with the WLF at the stadium gate this morning, after so many days of walking in from the south. "
     "{A} carried the water and {B} carried the only good knife we had, and {C} trailed behind us for the last two "
     "days, because {C_he} wanted to see whether the WLF would shoot us before walking up to the gate {C_himself}. "
     "The gate sergeant wrote down my name, then {A}'s and {B}'s, and then waved {C} over and wrote {C_his} name "
     "down too, and that is how {C} became one of us. The quartermaster gave us a row of bunks under the north stand "
     "and a ration card each, and told us we had twelve weeks to prove we were worth feeding. \"Gather what you can, "
     "grow what you can, survive,\" the quartermaster said, and after that Isaac would decide. I'm keeping this book "
     "so that in twelve weeks I can show them exactly what we did."),
    ("W", "C sib", "ONE COAT BETWEEN TWO",
     "The WLF took us in this afternoon because {C} jumped into Elliott Bay after one of their dogs. {A} and {A_his} "
     "{B_rel} {B} have shared one coat and one flooded parking garage on the bay since the QZ fell, and they had one "
     "rule: nobody goes into the water alone. When a patrol dog slipped off the sea wall and the current started "
     "taking it, {C} broke that rule straight away, and {A} and {B} had to go in after {C}. We dragged the dog onto "
     "the stones between us, and the patrol walked all of us to the stadium. The quartermaster gave us a corner of "
     "the lower stands, a lamp and twelve weeks to earn our keep. Isaac came down to look at the dog and thanked {C} "
     "by name. I'm writing it down because it's a good way to start twelve weeks, and we may not get many good days."),
    ("W", "C par", "THE LAST NINE MILES",
     "We reached the WLF gate this evening because {A} walked {A_his} {B_rel} {B} the last nine miles with {B_his} "
     "arm over {A_his} shoulders, after {B_his} ankle gave out on a broken overpass. At every overpass after that "
     "{A} said, \"Almost there,\" and it was a lie every time until we saw the floodlights over the roofs. {C} was the "
     "one who found us on the road and walked us in, because {C_he} had been here before and knew which streets the "
     "patrols use. The gate guard wrote down our names, looked at the ankle, which had swollen up like a melon, and "
     "sent for a medic. The quartermaster told us the rule for new crews is short: twelve weeks to show we're worth "
     "the beans, or back to the road. {A} has not left {B}'s side since we got in. Twelve weeks, then, and I mean to "
     "bring every one of us through them."),
    ("W", "C love", "TWO STITCH JOBS AT THE GATE",
     "Our crew started at the stadium gate last night, with {A} and {B} arguing over which of them should be "
     "stitched first. They had come in from the road with a different cut each, both held shut with a hand, and {A} "
     "is {B}'s {A_rel}, so neither would go first. {C} had the gate's first aid kit and no patience, so {C_he} "
     "stitched them both at the same time, one hand on each, and that was the end of the argument. I was waiting in "
     "the same line with my own papers, and by this morning the two of them were sharing a blanket and a joke about "
     "the thread. The quartermaster put us in one bunk room under the south stand and told us Isaac gives every new "
     "crew twelve weeks to prove it was worth the thread. {C} has already offered to take the stitches out in ten "
     "days, and I'm going to make sure we're all still here for it."),
    ("W", "C fri", "CARDS FOR THE BUNK",
     "We played cards until dawn for the one bunk next to the stove on our first night in the tunnels under the "
     "stadium, and that is how this crew really started. The quartermaster had given us a row of bunks and only one "
     "of them anywhere near the stove. We used a deck missing the queen of spades, everybody cheated, and everybody "
     "saw everybody else cheating. {B} lost every hand. Then {A}, who had won, carried {A_his} blanket to the far "
     "end of the row and gave the stove bunk to {B}, because {A} is {B}'s {A_rel} and had seen {B} shivering all "
     "night. {C} watched all of it and dealt the next hand anyway. This morning the quartermaster gave us the speech "
     "every new crew gets: twelve weeks, gather what you can, grow what you can, survive. I'm writing the card game "
     "down because I want to remember that the first thing we did here was give something away."),
    ("W", "C", "CHALK BY THE EAST RAMP",
     "We started as a crew this morning with a piece of chalk on the wall by the east ramp of the stadium. The "
     "quartermaster told us that every new crew writes its names on that wall on the first day, and the ones still "
     "here after twelve weeks write them again underneath. {A} wrote first, in big neat letters, because {A_he} "
     "{A_is} the only one of us who went to school. {B} wrote second and snapped the chalk. {C} can't spell, so "
     "{C_he} drew a dog, and the quartermaster accepted the dog. I wrote my own name last, and then I looked along "
     "the wall at all the old names that were never written a second time. In twelve weeks I want every one of ours "
     "written twice."),
    ("W", "C", "THE LAST TRUCK OUT OF THE ZONE",
     "We walked into the stadium this morning after leaving the old quarantine zone on the last FEDRA supply truck "
     "anyone ever bothered to drive out of it. {A} still keeps a ration card in a pocket, dead for years, and showed "
     "it to the gate guard as if it still meant something. {B} drove the truck until the fuel ran out at the edge of "
     "the flooded blocks, and {C} found the way through the water from there, because {C_he} had fished those "
     "streets as a kid. The WLF took the truck for parts and took us for labour, which is fair. The quartermaster's "
     "words to us were short: twelve weeks, gather what you can, grow what you can, and survive them. Everything we "
     "owned fit in that truck bed, and I want us to be worth more than that by the end."),
    ("W", "C", "WHAT ARE YOU GOOD FOR",
     "We came through the stadium gate this afternoon, and the dog handler on duty asked each of us what we were "
     "good for before letting us past. {A} said {A_he} could shoot, and proved it on a tin at forty metres. {B} said "
     "{B_he} could cook for fifty on one pot, which nobody believed until {B_he} named every spice in the handler's "
     "tin by smell. {C} said {C_he} could carry, and the handler wrote {C_his} name down first, because a dog that "
     "gets hurt out there has to be carried home by somebody. {A} spent the evening cleaning {A_his} rifle where the "
     "handler could see it. The quartermaster gave us a corner of the east tunnels and told us that Isaac gives "
     "every new crew twelve weeks to show what it brings home. I've started a mark on the wall for each day, because "
     "I want to see how far we get."),
    ("S", "C", "THE BOAT FROM THE MAINLAND",
     "The Elders took us into the island village this morning, after a night on the water from the mainland. {A} "
     "rowed most of the way because {A_he} {A_is} the only one of us who knows boats, and {B} bailed with a cooking "
     "pot the whole crossing because the boat leaked at every seam. {C} met us on the shingle with a lamp. {C_He} "
     "had come over two weeks before us and spent those two weeks asking the Elders to let the rest of us follow. "
     "They gave us one hut near the drying sheds, a blanket each and a place at the back of the prayer house. The "
     "oldest Elder told us that a new crew earns its place in twelve weeks: gather what the island needs, grow what "
     "you can, survive, and the island will learn your names. I mean for every one of us to still be here when it "
     "does."),
    ("S", "C sib", "THREE NOTES FROM THE DOCK",
     "{A} and {B} were hiding in the engine room of a dead ferry when {C} found them, and this morning the Elders "
     "took the three of them and me into the village. {A} and {A_his} {B_rel} had been down there since the Wolves "
     "took the last of their people, and they would not answer any voice. {C} grew up among the faithful and guessed "
     "they might answer a whistle, so {C_he} stood on the dock at dusk whistling the three notes the faithful use to "
     "call the lost, for an hour, until the hatch opened. {A} came up first, so thin I could count {A_his} ribs "
     "through {A_his} shirt, and pulled {B} up after. The Elders gave us blankets, a hut by the boats and twelve "
     "weeks to become part of the village. {A} would not let go of {B}'s sleeve even to take a blanket, so I carried "
     "both, and I'll carry a lot more than that if it gets them through the twelve weeks."),
    ("S", "C par", "A BOWL FOR THE PROPHET",
     "{A} brought {A_his} {B_rel} {B} across to the island this morning, {C} and I came with them, and at our first "
     "meal the Elders set out a bowl for the Prophet, the way they do at every welcome. None of us knew the song "
     "they sing over it. {B} knew half of it from the faithful on the mainland, and {A} held {B}'s hand while {B} "
     "sang that half, and {C} sang the rest across the fire, and by the end all three of them were crying into their "
     "bread. The Elders say the faithful are the ones who stay, and they gave us twelve weeks to stay and prove it. "
     "I didn't cry, but I wanted to, and I want all of us at that fire again when the twelve weeks are done."),
    ("S", "C love", "A WET CLOTH ON THE CUT",
     "{A} sat up all night beside {A_his} {B_rel} {B} with a cold wet cloth pressed to {B_his} cheek, because {B} "
     "took the mark of the faithful this morning and the cut would not stop bleeding. We crossed to the island three "
     "days ago, and the Elders took us in on one condition: that we take the mark, the way the faithful do. {B} went "
     "first, because {B_he} wanted it over before {A} could argue. {C} brought fresh water from the well every hour "
     "of the night and never once asked to be thanked. By morning the cut had closed with a clean edge, and {A} and "
     "{B} shared one bowl at the first meal. The Elders have given us twelve weeks to show the island what we are "
     "worth, and I want the island to see us the way we were last night."),
    ("S", "C fri", "THREE FROM THE ORCHARD",
     "The Elders took us into the island village this morning, three from the orchard on the mainland shore and me. "
     "{A} and {B} have been friends since they were children stealing from the same trees, so when the Wolves burned "
     "the orchard last month, the two of them refused to leave without each other, and {C} refused to leave without "
     "the two of them. I was the one with a boat. We crossed in one night with nothing but our clothes and a sack of "
     "withered apples, and the boatman at the landing carried our names up to the Elders. The Elders gave us a hut "
     "by the nets and twelve weeks to show we can be faithful and useful, and told us to stay together or not to "
     "stay at all. I'm going to hold them to the first part."),
    ("S", "C", "TWELVE KNOTS ON A CORD",
     "An old woman of the village tied twelve knots in a cord this morning and hung it over the door of our hut, one "
     "knot for each week the Elders have given us. We came over from the mainland two days ago with nothing to show "
     "the island but our hands. {A} wanted to undo the first knot tonight, {B} said it was too early, and they "
     "argued about it all through supper. {C} settled it by reminding them that the Prophet taught that the first "
     "day counts like any other, so {A} undid it. The Elders told us to gather, to grow, to keep each other alive, "
     "and to be counted at the end. Under every knot I'll write what we brought home that week, and I want the cord "
     "slack and all of us still here to see it."),
    ("S", "C", "UNDER THE PIER",
     "We came to the island this morning, after spending most of last night lying under a pier on the mainland while "
     "a Wolf patrol walked over our heads. Their dogs were sniffing at the boards above us, and I could smell the "
     "oil on their rifles. {A} held {B} by the sleeve the whole time to keep {B_him} still, and {C} breathed through "
     "a wet rag so {C_his} cough would not give us away. When the patrol moved on we pushed the boat out and paddled "
     "with our hands, because the oars squeaked. The Elders met us at the shingle and asked why we had come, and {C} "
     "said, \"To stop hiding under piers.\" They gave us twelve weeks to become part of the village. I'm grateful and "
     "I'm scared, and I want those twelve weeks to be worth what it took to get here."),
    ("S", "C", "WHAT DO YOU CARRY",
     "The oldest Elder met us at the water's edge this morning and asked each of us the same thing: what do you "
     "carry? {A} held up a bow, because {A_he} {A_has} hunted since childhood. {B} held up a hammer and said {B_he} "
     "could build anything the village needs. {C} held up empty hands, and the Elder nodded for a long time and gave "
     "{C} the lamp to carry up to the village, because empty hands are the ones that can be filled. I held up this "
     "book. The Elders say it takes twelve weeks for a handful of strangers to become a people, or to be shown that "
     "they are only a handful. I mean us to be a people by the twelfth week, and I'll write down every day it takes."),
]

POOLS["week.2"] = [
    ("*", "", "EVERY NAME IN THE CREW",
     "At the start of the second week I finally know the name of every one of the {n} people in our crew, and what "
     "each of them does on a raid. It took me a week, because half of them were strangers who walked into {camp} "
     "with us only because they had nowhere else to go. I know who carries the most, who stays calm when someone is "
     "screaming, and who eats too fast and is sick behind the trucks. I don't know yet who will drag a hurt friend "
     "back to the trucks and who will freeze, and that is the one thing I need to know before the raids get harder."),
    ("*", "", "THE WATER BARREL",
     "Our big water barrel split along its seam this morning, and we lost a whole day of drinking water before "
     "anyone could stop it. For an hour the whole crew stood in a ring around it holding rags against the leak, and "
     "that hour showed me who panics, and one of them is me. The barrel is mended now with pitch and a belt, and {n} "
     "of us are drinking from it, and nobody trusts it. Until it was mended, the kids went back and forth to the "
     "pump with pots, and one of them slipped on the wet ground and split a chin open. At every raid site this week "
     "I'm looking for a sound barrel, and I'll carry it home on my back if I have to. I'd also like the person who "
     "told me last week that the seam was fine to come and say it to my face."),
    ("W", "", "WHISTLES BEYOND THE FENCE",
     "Isaac had the east floodlights switched on an hour early tonight, because a patrol heard Scar whistles in the "
     "trees beyond the fence at dusk two days running. Our crew drew the first watch on the east wall, on top of "
     "today's raid. The handlers walked the fence with the dogs and cursed the whole way. Everyone on the wall heard "
     "the whistles again after dark, and everyone pretended not to. A night on the wall after a raid means a slower "
     "raid the next day. I'm letting everyone who stood the wall tonight sleep until the trucks leave."),
    ("S", "", "THE ELDERS COUNT THE WOOD",
     "The Elders counted the woodpile today, split by split, and found it four weeks short of what the drying sheds "
     "and the cooking fires will need before the twelve weeks are out. Nobody argued with the count. The children "
     "were sent along the shore for driftwood, and an Elder started the low working song, which the children took up "
     "before anyone asked them to. The raid sites are full of wood, in every broken door and floor. So tomorrow "
     "every raider carries one plank home on top of whatever food we win, and I'll carry two."),
]

POOLS["week.3"] = [
    ("*", "", "THE SLEEPING ROOM",
     "Our crew has slept in one room for three weeks now, all {n} of us, and I know how every one of them breathes "
     "at night. I know who talks in their sleep, who cries without waking up, and who gets up at three to check the "
     "door. Last night someone started humming low in the dark so the others would know where they were, and after a "
     "while two more joined in. Nobody was asleep, because everyone was hungry. One night this week the whole room "
     "should sleep through, and that only happens after a raid that brings home enough to eat."),
    ("*", "", "FEED SACKS OVER OUR SOCKS",
     "Half of our crew's boots have split along the soles after so many days of raids, so this morning somebody tied "
     "feed sacks over their socks, and within the hour everyone with split boots had done the same. We look "
     "ridiculous. We are also the only ones who came home from the raid with dry feet. Feed sacks won't last a week, "
     "so every raid brings home boots until every one of us has a pair."),
    ("W", "", "GIVING BLOOD",
     "{Medic} asked our crew this morning who would give blood, because the raids are sending home people who have "
     "lost too much of it and the infirmary has nothing to put back into them. Most of us lined up. A tube ran from "
     "my arm into a glass bottle held below the cot, and afterwards I got half a cup of sugar water and was told to "
     "sit down before I fell over. One of the youngest fainted in the line and got back into it as soon as they "
     "could stand, and had to be sent away twice before they would go. The bottles only keep for a few days, so this "
     "will have to be done again. I don't want a single one of them used, but I want them there for the day a raid "
     "goes wrong."),
    ("S", "", "THE LAMP AT THE DOOR",
     "The Elders asked for a lamp to burn all night at the hall door this week, so that raiders who come home late "
     "can find the path up from the landing. Twice it went out, and both times somebody got up and lit it again "
     "without telling anyone. I know who one of them was, because I saw the burned fingers at breakfast, and I'm "
     "keeping that to myself. The raids have been coming home later every day, because we stay out longer to fill "
     "the bags. I'm taking the lamp watch tonight, since I'm the one keeping them out late."),
]

POOLS["week.4"] = [
    ("*", "", "THE COUGH IN THE NIGHT",
     "Somebody in our room started coughing in the night this week, and {n} people woke up at once and lay still, "
     "listening. In the morning nobody said who it was, and everyone pretended to have slept through it. We have all "
     "heard what a fever does to a room like ours when there is no medicine, and our raids have brought home exactly "
     "one packet of pills in four weeks. Tonight the cough came again, from the bunk by the door, and I lay awake "
     "listening like everyone else. Tomorrow medicine goes on the list above food."),
    ("*", "", "A FIST FULL OF PEAS",
     "One of the children was caught inside the stores last night with a fist full of dried peas, and was walked out "
     "by the arm in front of the whole camp. The peas were for a younger child who cries from hunger at night. Our "
     "raids brought home four days of food for {n} people last week, and now a child is stealing for another child. "
     "I gave the peas back myself, and anyone who wants to argue about it can argue with me."),
    ("W", "", "THE COUGH IN THE EAST TUNNEL",
     "A cough has gone through the east tunnel this week, and there is a line of cots by the infirmary door with "
     "five people on them, two of them from our crew. {Medic} keeps telling everyone to wash their hands in the "
     "water that burns, sleep with masks on and never share a cup. That is all the medical advice there is, because "
     "the infirmary has no cough medicine and the antibiotics are kept for wounds. One of our two coughs so hard at "
     "night that the cot shakes, and the other has started bringing up blood in the mornings. Both are people I need "
     "at the raids, and both are on those cots because we came home without medicine. I'm bringing home medicine "
     "this week, whatever else we have to leave behind for it."),
    ("S", "", "SALT ON THE SILL",
     "A child in the next hut fell sick this week, and since then the older people in the village have sprinkled "
     "salt on every window sill for the sea's mercy. The younger ones did it too, quietly. I have noticed how much "
     "easier it is to be faithful when someone is coughing, and I'm not proud of that, but I did my sills twice. "
     "{Medic} has nothing for the child but warm broth and prayer, because our raids brought home no medicine this "
     "week. The child's parents take turns sitting up through the night, and the one who isn't sitting comes to the "
     "hall and asks me whether we found anything. The salt is running low as well. At tomorrow's raid I'm looking "
     "for medicine before anything else."),
]

POOLS["week.5"] = [
    ("*", "", "THE FIRST REAL ARGUMENT",
     "Our crew had its first real argument about the raids tonight, at supper, in front of everyone. Half the crew "
     "wants to keep going out every day, because the stores hold four days of food. The other half wants a day off, "
     "because the people who have run in every day for five weeks are starting to make mistakes, and one of them "
     "came home today with a knife cut across the palm that took nine stitches. It got loud enough that the kids "
     "were sent out of the room, and then both halves turned to me. I said we go out tomorrow and the ones with "
     "stitches stay at {camp}, and nobody was happy with that, including me."),
    ("*", "", "THE CUT RATION",
     "Rations were cut by a quarter this week, and {cook} did it in the open, with the bowls on the table where "
     "everyone could see. Nobody shouted. There were {n} bowls, one ladle and a long, careful quiet. I thought "
     "somebody would say something, and then I realised it would have to be me, so I said thank you and sat down. I "
     "don't think the cut is fair, but the stores are what our raids made them. The raids are my job, so this cut "
     "belongs to me more than to {cook}."),
    ("W", "", "THE FALSE ALARM",
     "The east wall was on its feet from midnight until dawn for nothing, because something kept rattling the fence "
     "wire and the sentries were sure it was Scars. It was a loose sheet of tin banging against a post, and a patrol "
     "found it at first light. Our crew had been on the wall all night, and we went straight from the wall to the "
     "trucks for today's raid. We came home with less than half of what we needed, and two of ours fell asleep in "
     "the truck on the way back with blood still on their hands. One of them had a cut over the eye that {medic} "
     "closed with six stitches while the other one slept sitting up on the next cot. I should have argued with the "
     "sergeant to let half the crew sleep, and I didn't."),
    ("S", "", "EIGHT WEEKS ON THE FINGERS",
     "The children asked me at supper whether the fifth week means we are halfway. I told them not yet, because "
     "eight weeks are still ahead of us, and the smallest counted them off on both hands and was upset to have two "
     "fingers left over. Then they asked whether all {n} of us on the crew will be here at the end. I said yes, so "
     "now I have to bring home enough to make it true."),
]

POOLS["week.6"] = [
    ("*", "", "MORE OF THEM NEAR THE WALLS",
     "There are more infected near {camp} this week than at any time since we arrived, and the scouts think our own "
     "raids are the reason. All the noise at the raid sites draws them out of the buildings for streets around, and "
     "some keep drifting toward us afterwards. Yesterday the scouts found a Clicker standing in the road outside the "
     "gate, turning its head toward every sound from inside, and it took three of them with knives to bring it down "
     "quietly. One of the scouts asked me whether we should raid less. I said no, because if we raid less we eat "
     "less, and a hungry camp is easier for Clickers too, because hungry sentries are slow. We are {n}, and we'll "
     "keep going out, but for the next few raids we come home by the long road so we don't lead them to our gate."),
    ("*", "", "WHAT WE'LL DO FIRST",
     "We stayed up late tonight, and somebody asked each of us what we'll do first when the twelve weeks are over. "
     "One wants to sleep for a whole day with nobody shaking the bunk for a watch. One wants to find out whether a "
     "sister in the next town is still alive, and went quiet afterwards and sat looking into the fire for a long "
     "time. The youngest of us wants a whole tin of peaches without sharing, and everyone laughed and then admitted "
     "they wanted the same. {n} answers went round the fire, and when it came to me I said I want to see every one "
     "of us at the end, which is true, and which got groaned at for being the leader's answer. What I didn't say is "
     "that I want the peaches too, so I'm going to look for some on the next raid."),
    ("W", "", "ISAAC ASKED HOW MANY CAN RUN",
     "Isaac came down to our block tonight and asked me how many of my people could run a full patrol tomorrow. I "
     "said all {n}. He looked down the row of bunks at the bandaged legs and at the people too tired to sit up, "
     "including one recruit asleep in boots because there was no strength left to take them off, and asked me again, "
     "and the second time I said about half. He wrote it in his book and told me that a crew leader who lies about "
     "the numbers gets people killed. He's right, and I lied because I didn't want us to look weak in front of the "
     "other crews. Five weeks are gone. I want to be able to say all {n} in week twelve and mean it, and that only "
     "happens if we bring home enough food and medicine for those bandages to come off."),
    ("S", "", "THE ELDERS ASKED WHO IS WEAKEST",
     "The Elders called me to the longhouse today and asked which of our crew is weakest. I didn't want to answer, "
     "because naming someone felt like giving them up, but the Elders wanted to know who should stay off the raids "
     "and get extra fish this week. I named two. One has a cough that brings up pink spit in the mornings, and the "
     "other has been on every raid since the first day and now wakes up shouting most nights. We go into the sixth "
     "week with {n} of us, and the Elders want every one of us at the end as much as I do. Both of them sit out the "
     "next two raids, and the rest of us will carry their share of the weight until they are back. I prayed for both "
     "of them by name tonight, which I should have been doing all along."),
]

POOLS["week.7"] = [
    ("*", "", "WHO WE ARE COUNTING ON",
     "We sat in a ring tonight with one lamp in the middle, and somebody suggested that each of us name the people "
     "we are counting on to get through the six weeks left. There are {n} of us, and the names went round the ring "
     "twice. Not one person said their own name. A few names came up again and again, and each time those people "
     "looked at the floor, because being counted on is heavy. I said three names. I keep thinking about the fourth "
     "one I left out, and whether that person noticed."),
    ("*", "", "ONE LOAF, CUT INTO PIECES",
     "{Cook} baked one loaf tonight from the last of the flour and a handful of dried berries, and cut it into "
     "exactly {n} pieces so that everyone at the fire got one. It was barely a mouthful each. The youngest of us ate "
     "that piece in one bite and then sat looking at the crumbs on the board, and two others broke a corner off "
     "their own pieces and slid them across without looking up. I took the crust because it was the smallest piece. "
     "We have six weeks left, and before they are over I want {cook} baking two loaves for the same number of "
     "people."),
    ("W", "", "THE SMALLEST NUMBER IN THE ROOM",
     "Isaac had every crew leader stand up at the halfway meeting today and say how many people they have left. I "
     "said {n}. Most of the others said more, and one said a number so much bigger than mine that a few heads turned "
     "to look at me. Isaac only wrote it in his book with the rest. Afterwards the quartermaster told me quietly "
     "that crews with more people get more ration cards and the first pick of the recruits, because recruits go "
     "where the food is. I fucking hated standing there with the smallest number in the room. The only way out of it "
     "is fuller trucks, starting with the next raid."),
    ("S", "", "NAMES READ OUT TO THE WATER",
     "The Elders read the names of the village's dead out to the water tonight, because we are halfway through the "
     "twelve weeks and that is the custom. Each name was answered by a whistle from somebody on the shingle, and it "
     "took most of an hour. Some names got a dozen whistles. Some got one, from the back, from somebody who wouldn't "
     "step into the firelight. Our crew stood together near the front, {n} of us, and I whistled for every name I "
     "knew. Any name of ours read out at the end of the twelve weeks will belong to someone I sent out, and I don't "
     "want to hear one."),
]

POOLS["week.8"] = [
    ("*", "", "A NEW POST FOUR STREETS AWAY",
     "A scout came back today with word that the {enemy} have set up a new post four streets from {camp}. The scout "
     "watched it for an hour from a rooftop and counted six people, a fire, and crates being unloaded from a cart. "
     "They are close enough now that we can hear their voices when the camp is quiet. One of the younger ones asked "
     "me whether they'll come over the wall. I said I don't know, because that is the truth. We are {n}, with five "
     "weeks left, and I don't want a fight on our own doorstep. For the next two nights I'm doubling the watch on "
     "that side, and I'm taking the first one."),
    ("*", "", "THE YOUNGEST WANTS TO GO OUT",
     "The youngest of us asked me today to be put on the next raid, and I said no. Everyone else in our crew has "
     "been out at least once, and the youngest is tired of being the one who stays behind to sweep floors and carry "
     "water while the rest come home hurt. I said no because there are still enough of us to fill the places without "
     "sending someone who has never been out, and because I would have to face the others if it went wrong. The "
     "youngest walked out of the room and didn't come back for supper, and the bowl I kept went cold on the table. "
     "We are {n}, with five weeks to go, and if we keep losing people that answer will change. I hope it doesn't "
     "come to that."),
    ("W", "", "WE LET THEM WALK",
     "A Scar patrol walked along the far side of the flooded blocks at dawn, in plain view of the east wall, and "
     "nobody fired. Isaac had passed the word that every round is saved for the raids, because the armoury holds "
     "only what we bring home and the quartermaster counts the boxes twice a day. So the whole wall watched them for "
     "ten minutes, close enough to count their bows, and let them go. One of our recruits had a Scar in the sights "
     "the whole time and was shaking afterwards from the effort of not pulling the trigger. We are {n}, with five "
     "weeks to go. I want enough ammunition in the armoury that the wall doesn't have to make that choice, and that "
     "means taking it off the Scars at the raid sites."),
    ("S", "", "GRAIN FOR THE MAINLAND FAITHFUL",
     "The Elders sent a boat of grain across the strait today to the faithful on the mainland, who have had nothing "
     "to eat for six days, even though our own sheds are low. The whole village walked down to the landing to see it "
     "off, and the oarsmen whistled the low call as they pulled away. I argued against it at the meeting this "
     "morning, because I am the one who looks at what is left in our sheds every night and decides what our crew of "
     "{n} eats. The Elders said that the Prophet's teaching does not stop at the water's edge. I prayed with "
     "everyone on the landing and meant every word, but now we need even more from the next raid, and I'm the one "
     "leading it."),
]

POOLS["week.9"] = [
    ("*", "", "THE OLDEST OF US ASKED TO STAY",
     "The oldest of our crew asked me today to stay at {camp} for the next two raids and rest. It wasn't fear. Those "
     "knees are finished, and on the last raid the climb down from the truck took so long that the others had to "
     "wait at the tailgate, which our oldest could not bear to be the reason for. In return came an offer to take on "
     "every job at home while we are out: the mending, the cooking, sitting with the sick. I said yes, and then sat "
     "up half the night working out who takes that place at the trucks. We are {n}, with four weeks to go, and there "
     "is nobody spare. The next raid goes out one short, and I'm the one who has to make up the difference."),
    ("*", "", "ELEVEN DAYS OF FOOD",
     "{Cook} counted the stores today and found eleven days of food for {n} people, with twenty-eight days still "
     "left in the twelve weeks. Before saying it out loud, {cook} stood in the storeroom doorway for a long time, "
     "holding the tally board flat in both hands. We went through the bins again together, one by one, and the "
     "number didn't change. I've done the sum three times since, and it only closes if every raid from here brings "
     "home more than the last ones did."),
    ("W", "", "THE PATROL CAME BACK LATE",
     "The quartermaster counted heads in our block today to reissue the ration cards and came out with {n}. Isaac "
     "asked to see the count and wanted to know whether that was everyone, because two of our people are in the "
     "infirmary and one was on a patrol that was a day late. It was everyone. The patrol came back an hour after "
     "supper, filthy, with one of ours limping on a leg cut open from knee to ankle and a bag of tins between them, "
     "and I've never been so glad to see someone late. With four weeks left, I want the quartermaster to count the "
     "same number on the last day, and every one of them walking."),
    ("S", "", "A SEAL ON THE ROCKS",
     "The Elders doubled the watch on the shore last night after someone heard a whistle from the wrong direction, "
     "and the watchers stood with their bows strung until first light. When the light came it was a seal on the "
     "rocks, fat and unbothered, making a sound like a whistle every time it breathed out. Nobody laughed, because "
     "everyone on that shore had been ready to fight. I was one of the watchers, and I held an arrow on the string "
     "for four hours. Our crew is {n}, with four weeks still to go, and every one of us is that tired now. Tonight "
     "I'm letting the crew sleep and taking the first watch myself."),
]

POOLS["week.10"] = [
    ("*", "", "THE TIRED WEEK",
     "By the tenth week everyone in our crew is tired in the same flat way, and this morning two people fell asleep "
     "standing up in the breakfast line. The person behind each of them woke them with a hand on the back, and "
     "nobody laughed. We carry each other's packs home from the raids without asking now, and the walk back takes "
     "longer every day. With {n} of us, I can't give anyone a day off, because a day without a raid is a day without "
     "food. So we all go out again tomorrow, and the two who fell asleep in the line go out with us."),
    ("*", "", "CANDLE ENDS",
     "There was a candle burning at every bunk tonight for the first time in ten weeks, because a box of candle ends "
     "came home at the bottom of one of yesterday's crates. There was one for each of us, {n} in all, with two left "
     "over, and nobody would take the spare two, so they stayed in the box. They burned for about an hour. In that "
     "hour people mended socks and wrote letters they may never send, one of the older ones read to the children "
     "from a book with no cover, and nobody talked about food. It was the first quiet evening I can remember since "
     "the second week. I'd like one more evening like it before the twelve weeks are up, so on the next raid I'm "
     "opening every drawer I pass."),
    ("W", "", "ISAAC ASKS FOR NUMBERS",
     "Isaac came down the ramp this morning with a clipboard and asked every crew leader for three numbers: people, "
     "bullets and days of food. Ours were {n} people, about forty bullets and six days of food, and I had to say "
     "them out loud in front of the other crews. The crew from the west stand had more of everything. Isaac nodded "
     "at each number and wrote it down, and then he said thank you, which I have never heard him say before. That "
     "frightened me more than the numbers did, because it sounded like the thanks you give someone you don't expect "
     "to see again. Next week I mean to give him better numbers, so tomorrow we bring back food before anything "
     "else."),
    ("S", "", "ELEVEN FULL RACKS",
     "We begin the tenth week with {n} of us, and this morning the oldest net-mender asked me how many more raids it "
     "will take to fill the drying sheds before the twelve weeks are over. I didn't have an answer, so we walked to "
     "the sheds together and counted the racks. Eleven are full and thirty-two are bare, and most of the full ones "
     "come from the two good weeks when every raid brought home a full share. The mender sat down on the step and "
     "worked it out on stiff fingers: at three racks a week, the village starts the thirteenth week with a third of "
     "the fish it needs. I promised the mender four racks a week. Saying it in the shed was easy, and tomorrow I "
     "have to start doing it."),
]

POOLS["week.11"] = [
    ("*", "", "A 1 ON THE WALL",
     "Somebody chalked a big 1 on the wall by the door this morning, meaning one more week after this one, and "
     "nobody has rubbed it out. All {n} of us walk under it on the way to breakfast. I keep trying to work out how "
     "many raids fit into fourteen days and how many full shares that would be, and every time I get to the end, it "
     "isn't enough."),
    ("*", "", "THE LAST GOOD BOOTS",
     "The last pair of good boots in the store went this morning to the person who asked first, and not to the "
     "person who needed them most. Everyone knows it wasn't fair. The one who needed them has walked to the raids "
     "for two weeks on soles held on with wire, and came home yesterday with a nail driven through the heel and into "
     "the foot. I was standing there when the boots were handed out, and I let it happen because I was tired and it "
     "was easier. Tonight I held the lamp while {medic} picked rust out of that heel, and the foot is already hot "
     "and swollen up to the ankle. If I don't find a second pair at the next raid, the boots I'm wearing go to that "
     "foot."),
    ("W", "", "THE ARMORY IS OPENED",
     "Isaac opened the armory today and handed out the last of the reserve ammunition, five bullets to every Wolf, "
     "and told us that is all there is until the twelve weeks are over. Our crew lined up for it with everyone else, "
     "{n} of us, and the quartermaster checked every name twice. Afterwards the squads sat in the tunnel cleaning "
     "rifles that were already clean. Five bullets will not last one raid, so whatever we carry home over the next "
     "two weeks has to include ammunition, or the last raids will be fought with knives and bricks. I've wrapped "
     "mine in a sock and put it under my pillow. Five bullets each, for two weeks. Shit."),
    ("S", "", "THE ASH ON THE RAIDERS",
     "The Elders went along the benches this morning with a bowl of ash and marked the forehead of everyone who goes "
     "on the raids this week. The children asked to be marked too and were refused, and one of them cried, because "
     "the mark means you are trusted. Fewer than half of our {n} got it, since the rest are too young, too old or "
     "still healing. I looked down the bench at the marked faces and tried to guess which of them would come home "
     "hurt. I'm keeping the ash on my own forehead until tomorrow's raid is over."),
]

POOLS["week.12"] = [
    ("*", "", "THE LAST WEEK",
     "Today is the first day of the last week, and the whole camp knew it before anyone said it out loud. We are "
     "{n}. We have food for six days if nobody takes a second bowl, and every pack we own has holes in it. The road "
     "out to the raid sites is the one we know best now, and it is the same road that has cost us the most. I'm "
     "tired of writing in this book, but somebody has to keep it, and the last page has to say we came home with "
     "enough."),
    ("*", "", "EVERYTHING WE HAVE LEFT",
     "We emptied every pack in the crew onto the table tonight and counted what we own: rope, rags, bread, three "
     "knives, a box of bandages and the last of the tins. It is a thin heap for {n} people and seven days. We sat "
     "around it longer than we needed to, because nobody wanted to be the first to take their things back. Whatever "
     "the raids bring home this week goes onto that table too, and by the end of it I want the heap twice as high."),
    ("W", "", "TWO TAKEN FOR THE WALL",
     "Every post on the stadium wall is manned this last week, because the patrols have seen Scars moving closer "
     "every night, and Isaac has taken two people from every crew to fill them. He took two of ours. That leaves "
     "fewer of us for the raids at exactly the time we need the most from them. Isaac has been on the ramp with the "
     "radio since yesterday and hasn't slept. I asked the sergeant to give us back one of the two, and the answer "
     "was no before I had finished asking. With two of our {n} on the wall, the rest run in sooner and stay out "
     "longer this week. If one of ours gets badly hurt because we were short-handed, I'll make damn sure Isaac hears "
     "the name."),
    ("S", "", "THE ISLAND SINGS IT OUT",
     "The whole village came down to the landing this morning and sang the Prophet's last hymn for the raiders "
     "before they left. The hymn is meant for the end of a long work, and this is the last week of ours. Fewer than "
     "half of our {n} went out, because the rest are too hurt or too weak to fight. I held the last note longer than "
     "I meant to, because I didn't want to be the one who stopped singing and started walking. We brought home four "
     "days of food today, and we need seven."),
]

POOLS["love.spark"] = [
    ("*", "love", "THE DRAUGHTY END OF THE WATCH",
     "{B} has started standing the worst part of the night watch with {A}, at the broken window where the draught "
     "comes straight in. {A} always takes that end because nobody else wants it. On Monday {B} noticed and swapped "
     "places, and on Tuesday {A} was back at the window and {B} was standing next to {A_him}, an arm's length away. "
     "I've put them on the same watch list for the rest of the week, because it was easier than pretending I hadn't "
     "noticed."),
    ("*", "love", "A MUG WITH A NAME ON IT",
     "A tin mug turned up by {B}'s bunk this morning with {B}'s name scratched into the side. {B} lost {B_his} own "
     "mug on Tuesday's raid and has been drinking out of a jar since. All day {B} carried the new one around and "
     "kept checking who was watching. {A} never looked up once from mending a boot, which is how {B} knew. Yesterday "
     "{A} asked me where to find a nail sharp enough to scratch tin, so I knew first."),
    ("*", "love", "LAUGHING AT THE BRIEFING",
     "{A} laughed so hard in this morning's raid briefing that the whole room turned round to look. {B} had been "
     "doing an impression of me under {B_his} breath, a squint, a cough and a long, tired sigh every time I pointed "
     "at the plan, and {A} lasted about a minute before it came out of {A_him} as a squeal. For ten whole seconds "
     "{B} kept a straight face, and then lost it as well. I made them both stay behind to go over the route again, "
     "which was the only way I could think of to join in. At the next briefing I'm standing where I can see {B}'s "
     "face."),
    ("*", "love", "WHOSE HANDS WERE SHAKING",
     "{B}'s hands were shaking so badly before this morning's raid that {B_he} couldn't do up the buckles on {B_his} "
     "own pack. {A} knelt down in front of {B_him}, did the buckles one by one, then took both of {B}'s hands and "
     "held them still for a moment longer than the buckles needed. {B} came home tonight without a scratch, and I'm "
     "glad I didn't take {B} off the list."),
    ("*", "love", "THE FIFTH BAR",
     "{A} hummed the next bar of {B}'s song last night, and that's how {B} found out somebody had been listening. "
     "{B} hums the same four bars whenever {B_he} {B_is} nervous, something from before the outbreak, and the rest "
     "of the camp stopped hearing it long ago. {A} didn't. {A_He} {A_has} worked out where the tune breaks off, and "
     "on the roof last night {A} hummed the fifth bar, a bit wrong, to see what {B} would do. {B} stared at {A} for "
     "a long time and then hummed the sixth. Neither of them will tell anyone what the song is called. I'd like to "
     "learn it, and tomorrow I'm going to ask them to teach me."),
    ("*", "love", "{A} KEPT HOLDING THE HAND",
     "{A} cleaned the cut on {B}'s palm tonight with boiled water and a lot of muttering, and then kept holding the "
     "hand under the lamp, turning it over to look for more cuts. There weren't any. {B} let {A} go on for a full "
     "minute before taking it back. I was sitting right there with a cut thumb of my own, and nobody offered to look "
     "at mine."),
    ("*", "love", "THE ROOF, THE QUIET",
     "{A} and {B} both went up to the roof last night to be alone, and it took them nearly an hour to notice they "
     "were alone together. At first {A} sat at one end of the ridge and {B} at the other. Then {B} slid across with "
     "{B_his} blanket, which is too thin for one person, never mind two, and they sat under it until the watch "
     "changed. I was on the stairs below them and heard none of it. Tomorrow I'll find them a thicker blanket."),
    ("*", "love", "{A} SHOUTED {B}'S NAME",
     "{A} shouted {B}'s name during today's raid, again and again, until {B} made it back to the trucks. Everyone "
     "heard it. At supper somebody teased {A} about it, and {A} only said it had been a long way across the yard. "
     "{B} came home with {B_his} sleeve torn open and a long cut under it that {medic} closed with nine stitches. I "
     "was the one who sent {B} across that yard, so I'm not teasing anybody."),
    ("*", "love", "A BOWL NOBODY ASKED FOR",
     "{A} saved {B} a bowl of supper tonight, because {B} had pulled a double shift and missed the meal. It was "
     "waiting beside {B}'s bunk, still hot, with the good end of the bread on top, which {A} must have taken off "
     "{A_his} own plate. When {B} came in, {A} was suddenly very busy with a bootlace three bunks away. I saw {A} go "
     "without bread to do it, so tomorrow I'm making sure {A} gets a full share."),
    ("*", "love", "TWO NIGHTS BY THE COT",
     "{B} sat by {A}'s cot in the infirmary for two nights while {A} burned with fever, and only left when {medic} "
     "sent {B_him} away to sleep. All that time {B} kept a wet rag on {A}'s forehead and changed it every time it "
     "got warm. This morning {A}'s fever was down, and {A} found the rag folded under {A_his} pillow and put it in "
     "{A_his} pocket. I'm glad somebody was there, because I wouldn't have known what to do."),
    ("*", "love", "A KNOT WITH NO LESSON IN IT",
     "{A} got the bowline wrong three times on purpose this afternoon so that {B} would show it again. By the fourth "
     "try the two of them were sitting shoulder to shoulder on a crate with their hands tangled in the same loop of "
     "rope. Then {A} tied it perfectly on the fifth go, which gave the game away, and {B} threw the rope at {A_him}. "
     "I can tie a bowline too, and nobody has ever pretended not to understand mine."),
    ("*", "love", "SOMEONE WAITED UP AT THE GATE",
     "{A} waited up at the gate last night until the last patrol came in, because {B} was on it. Nobody waits up for "
     "anyone here, since the watch would wake us anyway. {B} came through last, grey and stumbling with tiredness, "
     "and {A} was already holding out a mug of hot water with the last of the tea in it. {A} said it had been poured "
     "by accident. I've stood that gate long enough to know nobody pours tea by accident at three in the morning."),
    ("*", "love", "THE SEWING SCISSORS",
     "{B} cut {A}'s hair in the yard this afternoon with the sewing scissors, because it kept falling in {A_his} "
     "eyes on raids. {A} sat completely still with a sheet round {A_his} neck for over an hour, for a job that takes "
     "ten minutes. When it was done, {B} brushed the cut hair off {A}'s collar one bit at a time with {B_his} "
     "fingers. It's crooked at the back, and {A} won't let any of us fix it."),
    ("*", "love", "WHY {A} KEEPS IT CLOSE",
     "{A} told {B} tonight why {A_he} keep{A_s} {A_item} on {A_him} all the time. Everyone knows {A} never puts it "
     "down, and nobody has ever asked. {B} asked because they were on the late watch together and there was nothing "
     "else to talk about, and {A} told {B_him} plainly: it belonged to the last person {A} saw alive in {A_from}. "
     "Then {A} looked at the wall for a long time. {B} moved along the bench until their shoulders touched and "
     "stayed there until the watch was over. I was in the next room and heard every word, and I wish I hadn't."),
    ("*", "love", "TWO CUPS OF TEA",
     "{A} made {B} a cup of tea this morning, the first time anyone has seen {A} make more than one. Normally {A} "
     "makes tea for one, thin brown water from leaves that have been used four times, and drinks it alone by the "
     "stove. Today {A} made two, put the second by {B}'s elbow and said it was a mistake. {B} looked at it like it "
     "might be a trap, then drank it scalding in three swallows and said it was good. It wasn't, and {B} has already "
     "asked for another tomorrow. I'll find them fresh leaves on the next raid."),
]

POOLS["love.grow"] = [
    ("*", "love", "WHAT THEY SAY IN THE DARK",
     "{A} and {B} talk in whispers every night after the lamps go out, and I sleep two bunks away, so I hear most of "
     "it. Last night it was about the taste of an orange, which neither of them has ever eaten, and {B} insisted it "
     "must taste like the tinned peaches, only sharper. {A} laughed into the pillow so hard the bunk creaked, trying "
     "not to wake anyone. In the daytime they hardly stand next to each other, because they're afraid somebody will "
     "tease them. Nobody will, because I'll stop them. I haven't told either of them I can hear, and I'm keeping it "
     "that way."),
    ("*", "love", "{B}'S NAME IN THE LINING",
     "{A} found {B}'s name sewn into the lining of {A_his} coat this morning, in white thread, crooked, by someone "
     "who had clearly never learned to sew. It had been there for weeks, so {A} had worn it through every raid this "
     "month with {B}'s name against {A_his} ribs. {A} took the coat straight to {B} in the kitchen and held the "
     "lining open, and {B} went red and said it was there in case {A} ever came home without a face anyone could "
     "recognise. That is not a nice reason, but it is an honest one. {A} put the coat back on and has worn it all "
     "day. I've started to wonder whose name I'd want sewn into mine, and I don't have an answer."),
    ("*", "love", "WASHING IN TURNS",
     "{A} and {B} wash together once a week in the small room behind the kitchen, with one pot of water heated on "
     "the stove, taking turns pouring it over each other. It's the least romantic hour of the week and they make it "
     "last the longest. {B} washes {A}'s back and counts the old wounds on it out loud, and {A} counts {B}'s. Last "
     "time {B} got to eleven and stopped at a new one from Thursday's raid, a long cut down the shoulder blade that "
     "{A} hadn't shown anyone, not even {medic}, and they had a short, quiet fight about it. {B} made {A} go to the "
     "infirmary that same night, and {medic} had to open it up and clean out the dirt. They asked me to keep the hot "
     "water pot free for them on Saturday nights, which is the only reason I know any of this."),
    ("*", "love", "THE HALF NEITHER WOULD TAKE",
     "Two of ours sent one bowl of stew back and forth across the table tonight until it went cold, because each of "
     "them wanted the other to have the bigger half. {Cook} watched it from the hatch, came over, took the bowl away "
     "and gave them each a spoon of the burnt scrapings from the bottom of the pot instead. They ate the scrapings "
     "and laughed about it until their eyes watered. Half the room was smiling at them by the end, and I was one of "
     "them."),
    ("*", "love", "READING BY CANDLE STUB",
     "{B} has been teaching {A} to read for six weeks, and last night they finished their first whole book. {A} "
     "never went to school and has always hidden it, so they do their lessons in the pantry after supper, where "
     "nobody else goes. They use a torn paperback about sailors and a candle stub, with {B} reading a line out loud "
     "and {A} reading it back with one finger under the words. By the last chapter {A} was reading whole pages alone "
     "while {B} just listened. When they closed it, {A} folded the last page carefully and put it in {A_his} shirt "
     "pocket. We've been going through candles fast this month, and now I know where they went. Before I say "
     "anything about the candles, I'll find those two another book."),
    ("*", "love", "NO MUSIC, STILL DANCING",
     "{B} danced last night in the dark between the cots, with someone I'm not going to name, because I wasn't meant "
     "to see it. We have had no music since the last radio battery died, so {B} hummed, slow and a bit off key, and "
     "the two of them went round and round in the space by the stove. It was a bad dance. Somebody came in for a "
     "blanket, saw them and went back out without it. I lay in my bunk pretending to sleep and listened to the whole "
     "song."),
    ("*", "love", "WHAT {A} PUT IN {B}'S HAND",
     "{A} gave {B} {A_item} this week, the one thing {A} carried all the way from {A_from}, and won't take it back. "
     "{B} tried to return it twice, saying it was too much, and both times {A} closed {B}'s fingers over it and "
     "walked away. Since then it has stayed in {B_his} pocket, and {B} keeps reaching in to check it's still there. "
     "Yesterday {B} came to me and asked what {B_he} {B_is} supposed to give back for something like that. I told "
     "{B_him} I didn't know, and I still don't."),
    ("*", "love", "THE HOLE IN THE ROOF",
     "Two of ours won't let me fix the hole in the roof over their corner. When it started leaking, they moved their "
     "bunks to the dry side of the room instead of patching it, and now at night there's a strip of sky through the "
     "gap. They lie head to head and watch for the lights that move, and argue about whether they're old satellites "
     "or something else. I was told by {leader} to fix that roof days ago. I keep finding other jobs to do first."),
    ("*", "love", "THEIR SILENCES",
     "{A} and {B} finally worked out last night that they had been reading each other's silences wrong for weeks. "
     "When {A} goes quiet, {A_he} {A_is} afraid, and when {B} goes quiet, {B_he} {B_is} angry, so every time one of "
     "them stopped talking, the other one thought the worst. It nearly broke up the best pair on our raid list. They "
     "had it out in the stairwell after supper, twenty minutes of low voices, and came back up with red eyes. This "
     "morning, when {A} went quiet before the raid, {B} just sat down next to {A_him} and waited. There are people I "
     "lost before I came here who I never understood like that, and it's too late to go back and try."),
    ("*", "love", "HANDS THAT WOULDN'T STOP SHAKING",
     "{A} came back through the gate after today's raid with both hands shaking so badly that {A_he} couldn't undo "
     "{A_his} own pack straps. {B} had come home on the first truck and was waiting in the yard, and {B_he} crossed "
     "the whole yard without slowing down and took both of {A}'s hands in {B_his}. Half the camp was standing there "
     "unloading, and everybody stared, me included. They stood like that until the shaking stopped, and neither of "
     "them looked at anybody else. I sent the rest of the yard back to unloading, a bit louder than I needed to."),
    ("*", "love", "{A} AND {B} TALK ABOUT AFTER",
     "{A} and {B} have started planning a house for after the twelve weeks, half joking and half not. On the back of "
     "an old ration card {A} draws the rooms with a pencil stub, and {B} keeps adding things: a door that locks, a "
     "window that faces the water, a dog that doesn't bite strangers. Last night they argued for twenty minutes "
     "about where the stove should go, and {B} won by tearing that corner of the card off. Neither of them has said "
     "out loud that they mean to live in that house together, and I think they're scared that saying it will spoil "
     "it. I'd like to see that house. I'd like to be able to promise them they'll get it, and I can't."),
    ("*", "love", "ONE CUP, TWO TURNS",
     "{A} and {B} share one cup on the night watch, a swallow each, and they've done it for two weeks now. It "
     "started because the little stove in the watch post only heats one cup at a time, and {A} would rather drink it "
     "half warm with {B} than wait for a second one. Whoever holds the cup passes it across every quarter of an "
     "hour, so each of them knows the other is still awake. Last night {cook} offered them a second cup from the "
     "kitchen, and they both said no, and {B} looked a bit offended to be asked. Nobody on that post has fallen "
     "asleep since they started, so I've put them on the same watch for the rest of the week."),
    ("*", "love", "BACK TO BACK",
     "{A} and {B} sleep back to back, the way people sleep on the road so nobody can come at them from behind. It "
     "started as a habit from the weeks they spent getting here, and at first that's all it was. Now {A} wakes up "
     "whenever {B} turns over, and when {B} reaches back in {B_his} sleep to check that {A} is still there, {A_his} "
     "hand is already waiting for it. I've watched it happen three nights running from the watch chair. I'm writing "
     "it down so somebody knows later that it stopped being about safety a long time ago."),
    ("*", "love", "THE OLD KNIFE WOUND",
     "{B} told {A} where the long white mark across {B_his} ribs came from, and it's the most {B} has said about "
     "anything in a year. {A} saw it by accident in the washroom yesterday and looked away, but {B} told {A_him} "
     "anyway: a stranger on the road out of {B_from} who wanted {B_his} boots, a knife, and two days of walking with "
     "the cut held shut by a belt. When {B} was done, {A} kissed it once and pulled {B}'s shirt back down over it. I "
     "heard every word, because the washroom walls are plywood. I won't ask {B} about any of it."),
    ("*", "love", "WHAT THEY TAKE TO THE ROOF",
     "Two of our people have been going up on the roof every night after supper, and I've been covering for them. "
     "They take one blanket and a candle stub, sit with their legs over the edge and watch the dark streets, and "
     "they come down when the candle burns out, about an hour later. It's the only hour in the day when nobody needs "
     "them for anything. They miss the second half of supper, so I've been collecting their bowls and keeping them "
     "warm on the stove. {Cook} thinks I'm eating three suppers a night, and I'm happy to let {cook} think so."),
]

POOLS["love.wed"] = [
    ("W", "love", "MARRIED ON THE NORTH RAMP",
     "Two of ours got married on the north ramp tonight, because it's the only spot in the stadium with enough light "
     "after dark, and a dog handler tied their wrists together with a leash cord in place of a ribbon. The armourer "
     "hammered the rings out of a bent bolt, and one of them was too small and had to be filed open in the middle of "
     "the vows while everybody waited. Half the soldiers who came down only came to complain about the noise, and "
     "they stayed to clap. I had asked the couple to keep it short, because we're out at dawn, and they did. They'll "
     "be standing at the trucks with the rest of us in the morning."),
    ("W", "love", "THE RADIO READ THE VOWS",
     "Two of ours were married in the signal room tonight, with the radio operator reading the vows into the handset "
     "one line at a time. We have no priest in the stadium, so the operator offered, and the couple repeated each "
     "line with the green light of the dial between them. A patrol out past the bridge must have been listening, "
     "because when it was over the handset clicked three times, which is the patrol signal for all clear. I asked "
     "the operator afterwards which patrol it was, and the operator wouldn't tell me, because using the radio for "
     "that will get them in trouble. It won't, because I'm not going to report it."),
    ("W", "love", "BEANS AND BUNKS",
     "Two of ours were married tonight in the tunnel under the north stand, by pushing their two bunks together and "
     "calling that the ceremony. {Cook} made stew with the last tin of peaches in it, and the kennel master gave a "
     "speech that was mostly about a dog. They were married by nine and asleep by ten, because tomorrow's raid "
     "leaves at dawn and both of them are on it. Nobody gets a day off for a wedding here. I gave them the front "
     "seats in the truck, which was the only present I had."),
    ("W", "love", "ISAAC SIGNED IT IN CHALK",
     "Isaac signed a wedding in chalk today on the concrete wall by the east gate, because there was no paper and "
     "somebody had to make it official. He wrote the two names and drew a short line between them, and he said it "
     "was the first wedding in the stadium register in three years. The couple stood in front of the wall in their "
     "one clean shirt each and didn't look at the chalk at all, only at each other. The cleaning crew scrubs that "
     "wall every Sunday, so tonight I'm copying the names into the register book before they're gone."),
    ("W", "love", "THE KENNEL MASTER MARRIED THEM",
     "Our kennel master married two of ours this morning in the straw of the whelping pen, after saying three times "
     "that it had never been done before. A litter of pups chewed everybody's bootlaces through the whole ceremony. "
     "The kennel master asked them only three questions: would they keep each other warm, fed and out of trouble. "
     "They said yes to all three, and one of the pups was sick on somebody's boot. We were all back at work by ten. "
     "It's still the best wedding I've been to, and I've been to two."),
    ("S", "love", "BLESSED AT LOW TIDE",
     "The Elders blessed two of ours on the shingle this morning at the lowest tide of the month, when the whole "
     "shore lies open. They pressed a thumbprint of salt onto each forehead, the oldest woman in the village "
     "whistled the long note, and then the whole village walked out with the couple across the wet sand to the edge "
     "of the water and turned round together to face the island. I stood at the back with the children and held the "
     "two smallest by the hand so they wouldn't run into the sea. I'm glad I was there to see it."),
    ("S", "love", "SALT AND ASH",
     "Two of ours were joined tonight with salt and ash, the old way. The Elder held salt in one hand and ash in the "
     "other and told them that the faithful take both, the sting and the cleaning, and each of them rubbed a pinch "
     "of both into the other's palm. Then the whistle went along the cliffs from one watchpost to the next, so the "
     "whole island knew before they had left the shore. I was on the far watchpost and passed the whistle on myself."),
    ("S", "love", "WHISTLES FOR THE TWO OF THEM",
     "The whole village stood on the shore tonight and whistled the long low note for two of ours who were joined at "
     "sunset. We keep that note for our dead when the sea brings them home, and now and then for a joining, and it "
     "went on and on. The couple stood in the middle of it holding hands, and neither of them knew where to look. "
     "When it stopped, the Elder laid a hand on each of their cheeks, over the scars. I whistled until my lips went "
     "numb."),
    ("S", "love", "THE CORD AND THE KNOT",
     "The oldest woman in the village joined two of ours today with a cord of nettle fibre that the old woman had "
     "twisted by hand over three evenings. One loop went round each of their wrists, with a knot in the middle. A "
     "knot is only as strong as the two who tie it, the old woman told them, and then cut the cord through the knot "
     "and gave each of them half. They've hung both halves over their bunk in the cottage. Everyone who has been in "
     "to see it says it's the best-made thing in the house. I've asked the old woman to make one more cord, for the "
     "next joining."),
    ("S", "love", "A VOW BEFORE THE NAME",
     "Two of ours made their vow this morning facing the cliff where the Prophet's name is cut into the rock. It was "
     "a short vow in plain words, and the sea against the rocks was so loud that none of us standing behind them "
     "heard any of it. I asked one of them afterwards what they had said, and was told it was the same thing they "
     "say to each other every night."),
]

POOLS["love.rift"] = [
    ("*", "love", "TWELVE STITCHES AND A RAID",
     "{A} and {B} had a fight in the room behind the kitchen this morning, in low, furious voices, because the walls "
     "are thin and everybody listens. {B} wanted {A} to stay home from today's raid with twelve stitches still fresh "
     "in {A_his} forearm, where a blade opened it to the muscle on an earlier raid. {A} said we were short of people "
     "and somebody had to go. Neither of them said what they meant, which was that they're terrified of losing each "
     "other. {A} went out with the others at dawn, and {B} carried {A}'s pack all the way to the trucks without once "
     "looking at {A}. Tonight {A} came home with two of the stitches torn and the cut leaking again, and {medic} had "
     "to close it a second time. I let {A} go because we really were short, so those torn stitches are on me, not on "
     "{A}."),
    ("*", "love", "THE UNFINISHED SENTENCE",
     "{A} and {B} made up today after so many days of not speaking, all because of one sentence. At supper on Friday "
     "{A} started to tell a story about the road out of {A_from}, stopped halfway through, and {B} finished it for "
     "{A_him}, loudly and wrongly, in front of the whole table. {A} put down {A_his} spoon and left. For three days "
     "they ate at opposite ends of the room. This morning {B} left a cup of soup on the windowsill by {A}'s bunk "
     "with a folded scrap of paper under it, and by lunch they were sitting together again. I don't know what the "
     "paper said, and I'm not going to ask."),
    ("*", "love", "WHO GOT THE LAST BOOTS",
     "There was one good pair of boots in the stores this week, and two of ours fought over which of them should get "
     "it, because each wanted the other to have them. It started as a joke and turned into a real row about whose "
     "feet were worse, with both of them pulling their socks off in the store room to prove it. They hadn't spoken "
     "for two days when a new arrival came in yesterday with bare, bleeding feet, and the boots went to the new "
     "arrival. Tonight the two of them sat on the same crate looking at the empty hook. I should have picked one of "
     "them and handed the boots over on the first day, and I didn't."),
    ("*", "love", "{B} SAID A CRUEL THING",
     "{B} said something cruel about {A_item} during a fight yesterday: that it was junk, and that {A} only carries "
     "it because {A_he} can't let go of the dead. {A} went white and didn't shout. {A_He} walked out into the yard "
     "and stood by the wall for an hour, until {B} came out and stood next to {A_him}. Since then they've been very "
     "careful with each other, passing things politely at the table and saying please, and it's worse than shouting. "
     "{B} has asked me twice how to make it right, and both times I told {B} to say sorry and mean it. If it isn't "
     "done by tomorrow night, I'm going to sit them down myself."),
    ("*", "love", "THE ARGUMENT ABOUT AFTER",
     "{A} and {B} had their first real fight last night, about what happens after the twelve weeks. They had always "
     "joked about it, but last night it turned serious: {A} wants to stay on with {camp}, and {B} wants to leave and "
     "find a place with no fences and no raid lists. Neither of them would give way. {B} took {B_his} blanket and "
     "slept on the bench in the mess hall, the first night they've spent apart since they got together. Today "
     "neither of them said the other's name until supper, and then only to ask for the salt. {A} went out on the "
     "raid this afternoon with puffy eyes and was the last one back to the trucks. If one of them goes and the other "
     "stays, I lose one of them either way, and I don't want to lose either. I'm keeping out of it unless one of "
     "them comes to me."),
    ("*", "love", "THE ONE DOOR THAT WORKED",
     "{B} slammed the only good door in the building during a fight with {A} this afternoon, and it came off its top "
     "hinge. The fight was about whether {A} should go out on tomorrow's raid with nine stitches still fresh in "
     "{A_his} hand, and it was a real one, with both of them shouting. The door swung down and hung sideways from "
     "the bottom hinge, and {A} started laughing and couldn't stop. {B} came back in to ask what was so funny, saw "
     "the door and started laughing too, and the fight never got going again. {A} isn't going out tomorrow, because "
     "I've decided that myself. Now I also need that door fixed before dark."),
    ("*", "love", "SILENCE AT THE GATE",
     "{A} and {B} stood the evening watch at opposite ends of the gate after their fight about the unsigned gate "
     "log. The guard dog trotted back and forth between them for an hour, then lay down exactly halfway. At the "
     "change of watch both of them had to step over it to get out, and {A} stopped to scratch its ears, and so did "
     "{B}, and that ended the fight. I'm giving that dog the bone from tomorrow's soup."),
    ("*", "love", "WHAT NEITHER WOULD TAKE BACK",
     "{A} and {B} are still not talking properly, a week after {B} told {A} that {A_he} {A_was} the reason {A_his} "
     "last crew died on the road. It was said in the middle of a fight, but {B} hasn't taken it back, and {A} hasn't "
     "asked {B_him} to. They still work side by side, handing each other tools and swapping shifts when they have "
     "to, polite like strangers. The whole camp is watching and pretending not to. {A} has moved {A_his} bedroll "
     "next to the door, and {B} has started sleeping with the lamp on, which {B} never used to do. I've tried twice "
     "to get them alone in a room together, and both times one of them walked out."),
]

POOLS["kin.par"] = [
    ("*", "par Bkid", "THE CROOKED FRINGE",
     "{A} cut {B}'s hair tonight with the kitchen scissors under the one good lamp, and the fringe came out crooked. "
     "{B} said so, loudly. {A} said the crooked side would be the side nobody looks at, and {B} laughed, until {B} "
     "saw a lock of {A}'s own hair lying among the cuttings on the floor. It was grey. {B} picked it up, put it in "
     "{B_his} pocket and stayed close to {A} for the rest of the evening. None of us had noticed {A} going grey, and "
     "I don't think {A} had either."),
    ("*", "par Bkid", "WHAT A PIZZA WAS",
     "{B} asked what a pizza was, so {A} made one for {B} from memory, out of flatbread, a smear of tomato paste and "
     "the last of the hard cheese. {B} said it wasn't a pizza. {A} said it was the closest thing anyone alive could "
     "make, and {B} said that was the problem. We ate it anyway, and it was the best thing I've eaten all week."),
    ("*", "par Bkid", "THE COUGH",
     "{B} has been hiding a dry little cough in {B_his} pillow for two nights, and {A} heard it on the first. This "
     "morning {A} scratched a list into the dirt of the yard with a stick: warm the room, find honey. By evening the "
     "room had a second blanket on the bed and there was a jar of honey on {B}'s shelf with {A}'s name scratched "
     "into the lid. {A} was gone most of the afternoon and came back with a torn sleeve and a cut across the back of "
     "one hand that {A} won't explain. We haven't seen honey since we came here, and I'm not going to ask {A} what "
     "it cost."),
    ("*", "par Bkid", "THE CRATE AT THE WALL CHECK",
     "{B} stood on a crate at wall check tonight so that {B_his} head came up to {A}'s shoulder, and {A} let {B} "
     "stay there for the whole roll call. Everyone who passed looked at the two of them, and most of them smiled, "
     "the way people do when they remember somebody who once let them stand on a crate. Nobody laughed at {B}, and I "
     "would have stopped anyone who tried."),
    ("*", "par Bkid", "NOT WAITING AT THE GATE",
     "{B} was at the gate when the raid party came home tonight, not waiting, {B} said, just checking the latch for "
     "the fourth time. {A} slowed to a walk so nobody could say {A} had run the last stretch. {B} took {A}'s pack "
     "and carried it all the way to the bunkroom. I left them to it and went to find my own supper."),
    ("*", "par Bkid", "HOLD THIS",
     "Before the raid this morning {A} gave {B} {A_item} and told {B} to hold on to it until {A} came back. {B} sat "
     "on the step by the gate with it on {B_his} knees all afternoon and wouldn't put it down, not even to eat. When "
     "{A} came through the gate with the rest of us, limping but on {A_his} own feet, {B} was still sitting there, "
     "and handed it back before even saying hello. Nobody had the heart to tell {B} that supper had been served an "
     "hour ago, so {cook} kept a bowl back and brought it out to the step. I gave {B} my bread as well, because {B} "
     "was the only person in camp who waited at that gate for us all afternoon."),
    ("*", "par Bkid", "THE DOG WITH ONE PAW",
     "{B} woke from a nightmare tonight, and {A} told the story about the dog that found its way home, only in {A}'s "
     "version the road was shorter and nobody on it died. {B} noticed straight away and said the dog should at least "
     "have lost a paw. {A} said all right, one paw, and carried on with the dog limping, and {B} was asleep before "
     "the dog got home. I've heard {A} tell that story five times now, and it has never been the same twice."),
    ("*", "par Bkid", "BOOTLACES",
     "{B} tied {A}'s bootlaces to the chair while {A} dozed by the stove, and then froze when {A} woke up. {A} "
     "looked at the laces, looked at {B}, and untied the chair with great dignity. An hour later {B} stood up from "
     "the table and found {B_his} own laces tied to the bench. We laughed harder than we have all week."),
    ("*", "par Badult", "THE BETTER SHOT",
     "{B} is the better shot now, and today at the range both of them knew it. {A} stood a pace back with arms "
     "folded and called the wind, {B} called it half a point different, and {B} hit the mark where {A}'s call would "
     "have missed. {A} nodded once and handed {B} the last of the practice rounds. That's all that happened, and it "
     "was enough to make {B} grin through the whole of supper. I've been shooting next to {A} for months and never "
     "got a nod like that."),
    ("*", "par Badult", "POCKET CHECK",
     "Every morning before a raid {A} still pats down {B}'s pockets: water, bandage, spare bootlace. {B} is a grown "
     "adult and has been out on more raids than {A}, but {B} stands still for it every time. It's the one job {A} is "
     "sure of in this camp now, so nobody is going to tell {A} to stop, and I'll deal with anyone who laughs."),
    ("*", "par Badult", "THE COAT IS MENDED",
     "{B} mended {A}'s coat tonight and found old stitches in the cuff, tiny and even, {A}'s own work from when {B} "
     "was a kid. {A}'s hands shake too much for that kind of work now. {B} sewed the new stitches right up against "
     "the old ones and left the old ones in. I watched {B} do it from across the room and kept my mouth shut, "
     "because I didn't trust my voice."),
    ("*", "par Badult", "THE RAID BAG",
     "{A} and {B} argued at the gate this morning about whether {B} was going out on tomorrow's raid, and it ended "
     "with {A} packing {B}'s bag. {A} put a bandage on top, a heel of bread, and the smooth stone {A} has carried in "
     "{A_his} own pocket for as long as anyone here can remember. At the gate {A} said \"Be careful\" the way you "
     "would say it to a soldier, and {B} said it straight back. {A} hasn't slept, and I found {A} at two in the "
     "morning sitting on the step with the empty pocket turned inside out. I'm putting {B} next to me tomorrow, and "
     "neither of them is going to hear about it from me."),
    ("*", "par Badult", "THE OTHER PARENT",
     "{A} had a high fever tonight and talked about {B}'s other parent for the first time: the name, the laugh, one "
     "small cruelty and one large kindness, and the night the three of them walked out of the quarantine zone "
     "together. {A} had never told {B} any of it. {B} sat by the cot holding the cup of water and listened with a "
     "blank face, until {A} fell asleep halfway through a sentence. In the morning {B} washed {A}'s face and changed "
     "the sweat-soaked sheet without being asked, and that's as much as {B} will ever say about it. {Medic} says the "
     "fever should come down by tomorrow if the last of our pills are enough. We came home from the last raids "
     "without any medicine, so I've been counting those pills every hour."),
    ("*", "par Badult", "KNEES",
     "{A} and {B} patched the roof today. {A} came down the ladder wincing on every rung and announced that the "
     "knees were fine. They are not fine, and {B} spent the evening rubbing warm fat into them while {A} complained "
     "about the smell. Somebody else is doing the next roof, and that somebody is me."),
    ("*", "par Badult", "WHO CARRIED THE PACK",
     "Coming back from the long salvage walk today, {B} took {A}'s pack without asking and slung it on the front of "
     "{B_his} own. {A} had been limping since noon on the knee that has bothered {A_him} for years and pretending "
     "otherwise. {A} opened {A_his} mouth to argue, then shut it again and walked the last two miles with nothing on "
     "{A_his} back. At the gate {A} said thank you, very stiffly, to nobody in particular. I was right behind them, "
     "carrying my own pack the whole way, and I'll admit I was jealous."),
    ("*", "par", "THE GOOD HALF",
     "{B} finally made {A} eat the bigger half of the bread tonight. For as long as {B} can remember, {A} has given "
     "{B} the bigger half every day and said {A_he} {A_has} already eaten, and {B} stopped believing that years ago. "
     "They have never talked about it. Tonight {B} broke the loaf, took the small piece, set the big one in front of "
     "{A} and waited with arms folded. {A} looked at it for a long time and then ate it slowly, every crumb. The "
     "rest of the table suddenly found their bowls very interesting, and I was one of them."),
    ("*", "par", "THE THREE WORDS",
     "Before every raid {A} says the same three words to {B} at the door, and for as long as I've known them {B} has "
     "never said them back. This morning {B} did. {A} stopped with one hand on the frame, nodded, and went out to "
     "the others with wet eyes. I'm not writing the words down."),
    ("*", "par", "A JOKE WITH NO PUNCHLINE",
     "{A} and {B} have a joke from their old camp with no punchline, only a phrase and a look. They use it at "
     "funerals, at supper, and once in the infirmary while {medic} was stitching {B}'s hand. I asked what it meant "
     "tonight, and they laughed so hard they couldn't tell me. I'll keep asking until one of them gives in."),
    ("*", "par", "TAKEN FOR SIBLINGS",
     "A newcomer asked at supper whether {A} and {B} were siblings, and neither of them corrected it. {A} looked "
     "pleased. {B} looked pleased too, and annoyed at being pleased. By the end of the meal the newcomer had worked "
     "out the truth from the way {A} kept filling {B}'s cup, and kept quiet about it. I like that newcomer already."),
    ("*", "par", "THE STOVE CAN WAIT",
     "{A} sat by {B}'s bunk again tonight, as {A} has done since {B} was small and still denies every time anyone "
     "mentions it. I looked in from the corridor on my way to the latrine. {B} was out cold with one arm hanging off "
     "the bunk, and for about a minute {A} sat there looking like somebody with nothing left to be afraid of. Then "
     "{A} tucked the arm back under the blanket, got up and went to see to the stove. Tomorrow {B} goes out with us "
     "on the raid, and I think that's why {A} needed that minute."),
]

POOLS["kin.sib"] = [
    ("*", "sib", "TWO TINS UNDER TWO BUNKS",
     "{Cook} reported two tins of beans missing from the store this morning, and by noon I knew it was {A} and {B}. "
     "I found the empty tins under their bunks, one under each, licked clean. Each of them had taken one for the "
     "other, because each thought the other was getting too thin on our half bowls, and neither of them had eaten a "
     "spoonful of the tin they stole. I paid the store back from my own share and told {cook} I had counted wrong. "
     "So I've lied for two thieves, and I'd rather do that than see either of them on the punishment list."),
    ("*", "sib", "TWO WATCHES ON ONE NAME",
     "{B} stood {A}'s night watch on top of {B_his} own last night, so that {A} could sleep off a fever without "
     "anyone knowing. The two of them have the same voice, flat on numbers, with the same breath before bad news, so "
     "when the watch was called on the wall nobody noticed which one of them answered to {A}'s name. It came out "
     "this morning when {B} fell asleep at breakfast with {B_his} face nearly in the bowl. {A} was still in the "
     "bunk, burning hot and shaking under two blankets. I should have seen {A} was sick before {B} had to cover for "
     "it, so tomorrow {A} stays in bed and I take the watch."),
    ("*", "sib", "TWENTY ROUNDS TO CHOOSE",
     "I needed one good shot for tomorrow's raid, so this afternoon I made {A} and {B} shoot against each other "
     "behind {camp}. They have competed at everything since they were children, and the whole camp came to watch. "
     "Ten rounds each, and when we walked down to the targets they looked the same, every hole within a thumb of its "
     "twin. I could not choose between them, so I tossed a coin. {A} won the toss and goes tomorrow, and {B} walked "
     "off and spent the evening cleaning everything we own. Those were twenty rounds we could not spare, and I still "
     "had to choose with a coin."),
    ("*", "sib", "THE KNEE",
     "{B}'s left knee carries the marks of eight old stitches from the fence {A} dared {B} to climb when they were "
     "small, and {A} still knows where every one went in. Whenever that knee stiffens after a long walk, {A} turns "
     "up with a stone warmed on the stove and wrapped in cloth, and {B} pretends not to need it. Tonight, after the "
     "long walk back from the raid, was one of those nights, and {B} was limping before we reached the gate. {A} has "
     "never said sorry for that fence. I don't think {A} ever will, because {A} has been saying it with that stone "
     "for years."),
    ("*", "sib", "THE BUNK THEY SPLIT",
     "{A} and {B} have shared one bunk since they came to us, by an old rule between them: one has it by night and "
     "the other by day, depending on who has the watch. They kept that rule on the road for years before they found "
     "us, and the rest of us have learned to leave that bunk made. Whoever comes in from the watch finds it still "
     "warm and says thank you to the empty room. Today somebody offered to carry in a spare bunk from the storeroom "
     "so each of them could have one. They both refused, and {A} put the spare bunk back in the storeroom "
     "personally. We have three people sleeping on the floor of the east room, and they would both rather share than "
     "take a bed from one of those three, so I'm not going to ask again."),
    ("*", "sib", "THE ONE TIME {B} WAS RIGHT",
     "{A} broke {A_his} collarbone this afternoon on the rotten footbridge over the ditch, the one {B} warned "
     "{A_him} about this morning. {A} took the bridge on the way back from the wood run because it saves ten "
     "minutes, and a plank snapped under {A_him} and dropped {A_him} six feet onto the stones with a full load of "
     "firewood on {A_his} back. The firewood went everywhere, and the rest of the wood party carried {A} home on a "
     "door. {B} came into the infirmary while {medic} was strapping the arm and stood at the foot of the bed with "
     "{B_his} mouth already open. \"Go on, then,\" {A} said. {B} enjoyed it for a long time, and so did I. {A} is off "
     "heavy work for three weeks, which means I'm one short for the next raid."),
    ("*", "sib", "HALF A LETTER EACH",
     "{A} and {B} wrote a letter together today to their youngest sibling, who died on the road the year before they "
     "came to us. Neither of them could write all of it. The three of them were sleeping in a farmhouse when {A} and "
     "{B} went out to look for food, and when they came back the door was broken in. {A} has no words for that "
     "night, and {B} cannot write about the good years before it, so each of them wrote the half the other could "
     "not. They laid the two halves on a flat stone behind the store shed, put a smaller stone on top and sat there "
     "until dark. Afterwards {B} told me they had both ended on the same line without planning it: \"We should never "
     "have left you.\" I've known them both for weeks, and I didn't know there had been three of them."),
    ("*", "sib", "WHO LEFT THE POST",
     "{B} took the blame and a double shift today for something {A} did. Last night {A} left the wall post for "
     "twenty minutes, because one of the orphans was crying in the bunkroom below and nobody else was awake to hear "
     "it. The watch lead found the post empty, and before {A} was even back up the ladder {B} had walked over and "
     "said it was {B}. The watch lead didn't believe it and asked me to find out, so this morning I asked the kid, "
     "who told me {A} had sat on the end of the bunk until the crying stopped. Last month it went the other way "
     "round, and {A} took a punishment for {B}. I told the watch lead it was {B}, because that is what {B} wanted, "
     "and now {A} owes {B} a night's sleep."),
    ("*", "sib", "WHO IS IN CHARGE",
     "A trader at the gate asked {A} and {B} today which of them was in charge, and both of them pointed at the "
     "other at the same moment. {A} is two years older and {B} is a head taller, and they have never agreed which of "
     "those counts. The trader laughed and sold them the fishhooks at half price. We needed those hooks, so the next "
     "time a trader comes I'm sending the two of them."),
    ("*", "sib", "THE RIVER CROSSING",
     "{A} and {B} talked tonight, for the first time since they came here, about the night at the river crossing. "
     "One of the kids asked {B} at the fire about the long white line down {B_his} forearm, and {B} told the truth. "
     "Years ago they were crossing a flooded river holding hands, the current took them both, and {A} let go to save "
     "{A_himself}. {B} was dragged half a mile downstream and cut the arm open on a fence post before getting out. "
     "{A} got up from the fire and walked away while {B} was still talking. {B} went after {A}, and later I saw them "
     "by the water barrel with {A}'s face pressed into {B}'s shoulder. I had always thought {A} was the strong one "
     "of the two, and I had it the wrong way round."),
    ("*", "sib", "THE KNIFE AND THE STONE",
     "{A} gave {B} the family knife tonight, because {A} can no longer close {A_his} hand around it. Two of {A_his} "
     "fingers were broken on the raid last week, and {medic} says they will heal stiff. The knife goes to the "
     "eldest, and its handle is worn smooth from their grandfather's hand and then {A_his}. {A} held it out flat on "
     "the palm, and {B} took it, weighed it, then went to {B_his} pack and gave {A} a small blue stone from the "
     "river where they used to swim as children. Those two fingers were broken on a raid that I sent {A} on, so I "
     "sat with the two of them until they went to bed."),
    ("*", "sib", "COLD BOOTS",
     "{B} filled {A}'s boots with cold water this morning as a joke, and {A} was halfway to the gate before "
     "noticing. It would have been funny, except that two infected were moving along the far side of the fence at "
     "the time, and {A} had to stand still on the wall walk in squelching boots until they wandered off. Afterwards "
     "the two of them sat in the cellar with their feet in the same basin of warm water, both still furious and both "
     "trying not to laugh, and {A} let {B} rub the feeling back into {A_his} toes. I told {B} the next joke gets a "
     "week of latrine duty, and I meant it."),
    ("*", "sib", "BACK TO BACK",
     "The two siblings on the salvage crew got cornered by three infected on a stairwell today and fought them off "
     "back to back, each covering the other's blind side, the way they have since they were small. I came up the "
     "stairs too late to help and found them slumped against opposite walls, bleeding and out of breath, laughing so "
     "hard they couldn't stand. Both of them are in the infirmary tonight with cuts and bruises, and {medic} checked "
     "every inch of them for bites twice and found none. When {medic} told them to lie still, they told {medic} to "
     "go and bother somebody sick. I like those two a great deal, and I'll never tell them so."),
    ("*", "sib", "THREE CRACKERS AND A CANDLE",
     "It was {B}'s birthday today, and {A} made the cake out of three crackers and a stub of candle. Their last "
     "birthday before everything ended had a cracker cake, because their mother couldn't find flour anywhere, so "
     "that is what a birthday cake is to them. {A} traded two days of tobacco for the crackers. {B} pretended to be "
     "surprised, blew the candle out and gave me a piece, and I felt honoured."),
    ("*", "sib", "HALF A BOWL EACH",
     "{Medic} told me this morning that {A} has lost too much weight, and tonight at supper I found out why. {A} has "
     "been tipping part of {A_his} bowl into {B}'s since they were children, because {A} is the older one and that "
     "was the job, and nobody here ever noticed because {B} always ate it. Tonight {B} pushed the bowl back across "
     "the table for the first time. {A} pushed it back again, and they sat there staring at it while their soup went "
     "cold, until {B} took a spoon and split it down the middle, and they each ate half without another word. I'm "
     "sitting with them at supper tomorrow to make sure it stays that way."),
    ("*", "sib", "THEIR TELLS",
     "{B} knows when {A} is lying, because {A} touches an ear, and {A} knows when {B} is scared, because {B} stops "
     "blinking. They use those tells on purpose now, as signals. Today a trader at the gate tried to sell us a sack "
     "of flour that was a third sawdust, and from across the yard {A} touched an ear, {B} nodded once, and the trade "
     "was over before the trader had finished talking. {B} got us two sacks of clean flour for the price of the bad "
     "one by the time the trader worked out what had happened. I've been watching {A}'s ear in every trade since, "
     "and it hasn't helped me once."),
    ("*", "sib", "THE ROOM WITH ONE WINDOW",
     "The two siblings who share the room with one window sit on either side of the sill most evenings, not talking, "
     "watching the street outside the fence until it is too dark to see. It's a comfortable quiet. I asked one of "
     "them about it once and was told it's the same quiet they had as children, in another room in another life, "
     "before the outbreak took everyone else they had. Since then I've stopped walking through that room when "
     "they're in there, and I've asked the others to do the same."),
    ("*", "sib", "THE SHOULDER",
     "{B} missed twice at the range today, which never happens. {A} came up behind {B}, set {B}'s shoulder a little "
     "lower with one hand and stepped back, and the third shot went home. Neither of them has mentioned it since, "
     "but I saw {B} touch that shoulder twice at supper. Tomorrow I'm asking {A} to look at mine."),
    ("*", "sib", "A CUP OF TEA",
     "Years ago on the road {A} carried {B} half a mile with {B}'s leg broken, and they have never once talked about "
     "it. Tonight {B} put a cup of hot tea by {A}'s elbow without being asked, and {A} drank it to the bottom. As "
     "far as I can tell, that was the whole conversation, and it was enough for both of them."),
    ("*", "sib", "NINE HOURS WITH THE KEY",
     "{A} gave {B} the house key this morning before going out on the raid, and did not count to sixty. That key is "
     "all that is left of their old house, and {A} won the argument over it years ago and wears it on a string. "
     "Normally {B} asks to hold it every few days and gets exactly one minute, because {A} counts out loud. Today "
     "{A} took the string off at the trucks and put it over {B}'s head without a word of counting. {B} wore it all "
     "day, and the moment we came back through the gate {B} took it off and put it back round {A}'s neck. I'm "
     "writing it down because it's the first time I've seen {A} afraid before a raid."),
]

POOLS["kin.elder"] = [
    ("*", "Aelder Bkid", "A TUESDAY",
     "{B} asked {A} tonight what a Tuesday was, and {A} put down the potato knife to think about it. {A} said it was "
     "not really a day of the week but a feeling: the part of the week where nothing happens. You get up, the buses "
     "run, you complain about your job, and the whole world holds still so that you can complain in peace. {B} "
     "frowned and said it sounded like an awful place. {A} laughed, but the laugh didn't last, and {A} sat looking "
     "at the knife for a while before picking it up again. Later I heard {B} explaining a Tuesday to two of the "
     "little ones in the bunkroom and getting all of it wrong. I think {A} would go back to a Tuesday tomorrow if "
     "anyone could take {A_him} there, and so would I."),
    ("*", "Aelder Bkid", "THREE KNOTS",
     "{A} taught {B} the three knots that matter today: the bowline, the clove hitch and the one for tying a splint. "
     "{A}'s fingers are so stiff now that it took a full minute to close them round the cord for each knot, and {B} "
     "waited every time without trying to hurry {A_him}. {B} got all three right on the first try and was very "
     "pleased with {B_himself}, and tied them again for everyone who walked past. {A} told {B} the knot is nothing "
     "and the hands are everything, then held out both hands, cold and swollen at the knuckles, so that {B} would "
     "warm them. {B} rubbed them between {B_his} own for the rest of the evening. I've asked {cook} to put a hot "
     "stone from the stove into {A}'s bed tonight."),
    ("*", "Aelder Bkid", "THE FISH STORY, AGAIN",
     "{B} has now heard {A}'s story about the fish nobody caught twelve times, the big one in the lake behind {A}'s "
     "house before the outbreak. The fish has a name, and I won't write it down, because it would spoil the story. "
     "Tonight {B} corrected the ending, and {A} said the ending was true, so {B} sat down on the floor and heard the "
     "whole thing a thirteenth time, mouthing the words along. The fish was bigger this time by about a hand. I'm "
     "starting to think the ending changes depending on who's listening."),
    ("*", "Aelder Bkid", "THE OLD SONG",
     "{A} sings {B} the same song every night before sleep, with the verses in the wrong order, and {B} has learned "
     "it that way. Tonight I told {B} how it really goes. {B} said that is not how it goes and sang it {A}'s way, "
     "louder, so {A} would hear from the next bunk. I'm not correcting either of them again."),
    ("*", "Aelder Bkid", "WHERE TO HIDE",
     "{A} walked {B} through the hiding places today, in case the infected ever get through the fence: the "
     "crawlspace under the stairs, the dry cistern and the cupboard behind the boiler. {A} only showed them to {B} "
     "and never climbed into one, because {A}'s hip won't let {A_him} run or crouch anymore, and {B} understood that "
     "without being told. {B} went into each one twice while {A} counted out loud, slow and steady, the way you "
     "count for a child playing a game, and on the second try got into the cupboard by eight. Afterwards I looked "
     "into the cistern, and it's full of broken crates and rubbish. Somebody has to clear it before it matters, and "
     "it's going to be me, because I'm the one who looked."),
    ("*", "Aelder Bkid", "SEEDS IN A PAPER BAG",
     "{A} showed {B} the seed bag this morning, the paper one {A} has carried since before the outbreak, with "
     "tomato, bean and a flower {A} never learned the name of. {B} held one seed on {B_his} palm for a long time, "
     "because {B} had never seen anything that small that was supposed to grow. {A} said that is what a promise "
     "looks like and put it back in the bag. Nobody has said out loud that seeds that old might not grow anymore. "
     "{A} swears the flower is blue. I'm clearing a bed in the yard tomorrow and planting three of each, and if "
     "nothing comes up, I'll be the one who tells {A}."),
    ("*", "Aelder Bkid", "READING LESSONS",
     "{A} never learned to read properly and {B} is still learning, so this afternoon the two of them sat down at "
     "the end of the mess table with a torn children's book and went through it word by word. {A} got a lot of the "
     "words wrong. {B} corrected every one of them very seriously, tapping the page with one finger like a "
     "schoolteacher, and {A} let {B} do it and repeated each word back, slowly, with a finger under the line. By the "
     "last page they were reading the sentences out together, and {A} read the final one alone. At supper {A} told "
     "everyone it had been a waste of a good afternoon, but I was sitting at the other end of that table the whole "
     "time, so I know that's a lie."),
    ("*", "Aelder Bkid", "COLD HANDS",
     "The stove in the old ones' corner went out tonight because we came home from the raid without any fuel, and "
     "{B} warmed {A}'s hands against {B_his} own stomach under the blanket until the colour came back. {A} used to "
     "do exactly that for {B} when {B} was very small, though {A} will never admit it. When they started, {A}'s "
     "fingers were blue at the tips and too stiff to bend round a cup. They sat like that for an hour without "
     "talking, and {B} fell asleep sitting up with {A}'s hands still pressed under {B_his} shirt. I walked past the "
     "woodpile three times tonight, and there is nothing in it. Tomorrow the first wood we bring home goes to that "
     "corner, and anyone who wants to argue about it can come and find me."),
    ("*", "Aelder Bkid", "THE CHILD ON THE BICYCLE",
     "{B} found a photograph of a child on a bicycle in the pocket of {A}'s coat tonight while looking for a pencil. "
     "{A} said it was nobody, and then said it was somebody. {B} didn't ask anything. {B} sat down on the floor "
     "against {A}'s knee, and after a minute {A} started to tell the whole story, quietly, so I went outside. I "
     "don't know who the child was, because I didn't stay to hear it. The story took most of the night, and "
     "afterwards {A} slept longer and more deeply than I've seen {A_him} sleep in weeks. This morning the photograph "
     "was back in the coat, and {B} carried {A}'s breakfast to the bunk without being asked. Whatever {A} told {B} "
     "last night belongs to {B} now, and I'm not going to ask either of them about it."),
    ("*", "Aelder Bkid", "EVERYTHING BEFORE THERE'S NO MORE TIME",
     "{A} has decided to teach {B} everything before there's no time left: the plants, the knots, the old words for "
     "things, how a lock turns, how to move without being heard. There is far too much of it, and {B} is still "
     "young, but {A} sits by {B} with a lesson every hour {B} is not on chores. The knots came easiest. The plants "
     "are harder, because half of the names {A} learned are not the ones we use now, and {A} is more patient about "
     "that than I ever expected. {A}'s cough has been worse every night this week, and I think that's why {A} is in "
     "such a hurry. I've asked {A} to teach me too, because if {A} runs out of time, {B} shouldn't be the only one "
     "who remembers."),
]

POOLS["fri.old"] = [
    ("*", "fri", "THE NAME FROM THE SCHOOLYARD",
     "{B} is the only person in camp allowed to call {A} by the nickname from their old schoolyard, and today {B} "
     "used it at the gate in front of everyone. We had come back from the raid with {A} limping on a twisted ankle "
     "and in a foul mood, because {A} had dropped a full bag of tins running for the trucks. {B} said the name "
     "quietly as {A} limped past, and {A} turned round grinning like a ten-year-old. Anybody else who has tried that "
     "has been shoved into a wall. I know the name now, but I was told I would lose a tooth if I wrote it down, and "
     "I believe it."),
    ("*", "fri", "THE STORY KEEPS GROWING",
     "{A} and {B} told the story of how they met at supper tonight, and this time the dog was the size of a horse. "
     "It grows every time they tell it: the wall gets higher, the dog gets bigger, and tonight {B} added a second "
     "dog. {A} admitted to me afterwards that the real story has no dog in it at all, only a locked gate and a "
     "borrowed ladder. I'm not telling the kids, because the kids love the dog."),
    ("*", "fri", "THE JAR OF HONEY",
     "Two of ours told us tonight how they first met: years before the camp, each of them sneaked into the same "
     "kitchen on the same night to steal the same jar of honey from the same shelf, and they ran into each other in "
     "the dark hallway. They split the jar on the back steps and have shared most things since. They said it was the "
     "last time either of them was truly afraid of being caught. {Cook} was at the table while they told it, and got "
     "up straight afterwards to move the honey for tomorrow's porridge onto a higher shelf. I can't blame {cook} for "
     "that."),
    ("*", "fri", "TWENTY SECONDS OF NOTHING",
     "The radio from {B}'s patrol went dead for twenty seconds tonight, and {A} was standing beside me at the table "
     "when it happened. {A} put both hands flat on the wood and stared at the speaker, and the whole room went quiet "
     "with {A_him}. They have known each other since they were six, and I watched {A} count under {A_his} breath, "
     "one to twenty. Then {B}'s voice came back on, asking what the fuss was about, because a hill had cut the "
     "signal. {A} sat down hard on the bench and laughed with {A_his} face in {A_his} hands. I realised I had been "
     "holding my own breath the whole time."),
    ("*", "fri", "THE BET ABOUT THE NEEDLE",
     "{A} and {B} ended their ten-year bet about the Space Needle on the roof tonight. According to {A}, it is still "
     "standing, and {B} says it came down in the bombing, and neither of them has been close enough to check. "
     "Tonight {A} pointed at a thin shape on the skyline and {B} said it might be a crane. They shook hands on a "
     "draw and agreed never to go and look. I've seen it from a raid, so I could tell them, and I'm not going to."),
    ("*", "fri", "BACK TO BACK ON THE STEPS",
     "{A} and {B} sat back to back on the cellar steps after the raid tonight, with their heads leaning together. "
     "They have done it after every bad day since long before they came here, and they don't explain it or talk "
     "while they do it. After a while {A} got up, and then {B}, and they came in to supper and ate everything in "
     "their bowls. I've stopped calling them in early."),
    ("*", "fri", "WHOSE TURN IT IS",
     "{A} froze at the top of a dark stairwell today, and {B} said quietly, \"It's your turn,\" and {A} went down "
     "first. The two of them take turns going first through a door, and they have done it for so long that neither "
     "remembers agreeing to it. Usually it's a joke between them. Today it was the only thing that got {A} moving, "
     "because {A} has been shaking since the last raid, and {B} knew that being told it was {A}'s turn would work "
     "when nothing else would. I wish I had someone who could get me through a door like that."),
    ("*", "fri", "THE JACKET NEVER RETURNED",
     "{B} still wears the jacket {A} lent {B_him} on the night they met, eleven years ago. It's more patches than "
     "jacket now, and today {B} sat by the stove sewing a new one over the elbow while {A} told the kids it used to "
     "be the best jacket in the city. Neither of them has ever asked for it back or offered to return it. When I "
     "asked {A} about it, {A_he} laughed and said it fits {B} better now anyway."),
    ("*", "fri", "COUNTING WINDOWS",
     "{A} and {B} have counted the windows of every building they had to hide in since they were small, and today "
     "they did it again while we waited out a pack of Runners in a doorway on a patrol. This time {A} whispered "
     "eleven, {B} whispered eleven, and both of them were wrong, because I counted twelve. It's how they kept calm "
     "as kids when they had to hide, and they still do it. We stayed in that doorway for forty minutes until the "
     "Runners moved on, and nobody made a sound. I kept my twelve to myself, because they didn't need to hear it."),
    ("*", "fri", "WHAT THEY TOLD THE STORES",
     "{B} lost a pack on the way home from today's raid, and {A} told the stores keeper it had been torn off in the "
     "fight. That wasn't true: {B} left it on the tailgate of the truck and it fell off somewhere on the road. The "
     "keeper looked at both of them for a long time, wrote it in the book and gave {B} a replacement. They made it "
     "as far as the stairs before they started laughing. I'll pay that pack back out of my own share if anybody "
     "asks."),
    ("*", "fri", "THE LAUGH AT THE BURIAL",
     "{A} and {B} stood at the back of the burial today with their faces in their hands, and everyone thought they "
     "were crying. They were laughing, because halfway through the words {A} whispered something about the dead "
     "man's snoring and neither of them could stop. Afterwards they went off behind the stores and cried properly "
     "for an hour. I'm writing it down so nobody thinks they didn't care."),
    ("*", "fri", "THE GREY COAT",
     "I lost at dice to {A} and {B} tonight, so I'm wearing the grey coat until tomorrow evening. It's an old coat "
     "with brass buttons that we found in the cellar, too big for anyone in camp, and whoever loses at dice has to "
     "wear it for a day. {A} and {B} call it the Admiral and salute whoever has it on, and the new recruits look at "
     "them as if they've walked in on a secret religion. The coat is itchy and smells of mould. I've told them that "
     "the day I win it off them, the Admiral goes in the stove."),
    ("*", "fri", "THE SEATS BY THE DOOR",
     "Two of our oldest hands took the seats nearest the door again tonight, one on each side, as they have every "
     "night since we got here. From those two seats you can see every face in the room and be outside in two steps, "
     "which mattered a great deal on the road. A new arrival sat in one of them tonight, and the two of them stood "
     "behind the bench with their arms folded and waited until the new arrival got the hint and moved. Later I asked "
     "them if they still think something is going to come through that door. One of them said probably not, and the "
     "other said that's what everyone said the last time."),
    ("*", "fri", "THE CUT UNDER THE SLEEVE",
     "{A} pushed back {B}'s sleeve at supper tonight in front of everyone and showed the whole table the cut {B} had "
     "been hiding for a day. {B} caught {B_his} forearm on wire coming back from the last raid and hid it, because "
     "the last person here who hid a cut had been bitten, and {B} was afraid people would think the same. Only {A} "
     "noticed. {A} cleaned the cut in secret for a day and then decided that hiding it was worse than showing it. "
     "\"Look,\" {A} said, \"it's wire, see how straight the edge is?\" The whole table breathed out, and {cook} brought "
     "{B} an extra spoon of broth. I sit beside {B} at every meal and never saw the cut, and {B} would not have let "
     "me touch that sleeve anyway."),
    ("*", "fri", "THE LAST CIGARETTE",
     "{A} and {B} opened the tin with their last cigarette today, the one they had saved for three years to smoke on "
     "the day they were finally safe. It was {A} who opened it, because yesterday's raid came home so short that {A} "
     "said there was no point waiting for a safe day any more. The cigarette had dried out and crumbled to dust "
     "inside the paper. They had carried that tin through four camps and two river crossings, and {B} once went back "
     "into a burning house for it. They stared at the dust for a long time, and then {B} started laughing, and {A} "
     "laughed until {A_he} had to wipe {A_his} eyes. They tipped the dust out over the wall and ate their bread "
     "instead. I had hoped to be there on the day they lit it, and that day is further off than any of us thought."),
    ("*", "fri", "A MUG RAISED ACROSS THE FIRE",
     "{A} raised {A_his} mug an inch across the fire tonight when the others started telling stories about who saved "
     "whom, and {B} raised {B_hers} back. Years ago on the road, {B} went back alone for {A}, who was pinned under a "
     "collapsed shelf in a looted store, and carried {A} out on {B_his} back. Neither of them ever tells that story. "
     "I only know it because {B} told me once, when I asked about the limp {A} has in the mornings. I'm writing it "
     "down because neither of them ever will."),
    ("W", "fri", "THE BRINDLE DOG",
     "{A} and {B} have stopped arguing about whose dog the brindle is, and tonight it slept between their two bunks "
     "and snored at both of them. Last month the kennel crew gave the dog to both of them by mistake, and they "
     "fought over it for a week, each one feeding it, walking it and calling it by a different name. Then on a night "
     "watch at the south fence the brindle caught the smell of a Scar scout before either of them did and barked "
     "loud enough to wake the whole sector. Since that night it belongs to both of them. I'd still like to know "
     "whose bowl it eats out of first."),
    ("W", "fri", "THE TAPPING CODE",
     "Two of our patrol crew used their tapping code on the radio again last night, and the sergeant on the night "
     "desk finally asked me what it means. They made it up on the road years ago: two taps and a pause means I am "
     "here, three taps means come to me. On long night patrols they use it instead of talking, so nothing goes out "
     "over the air that the Scars could understand. Isaac asked them about it once, and both said it was nothing, "
     "with completely straight faces. I told the sergeant the truth, because the desk should know what it means if "
     "one of them ever taps three times and then stops."),
    ("S", "fri", "THE WHISTLE ONLY THEY KNEW",
     "{A} and {B} have a whistle from before they came to the island, three short notes and a falling one, and no "
     "Elder ever taught it to them. They use it across the shingle at dusk, quietly enough that it sounds like a "
     "bird. Tonight {B} whistled it from the landing when the boats came in late, and {A} answered from the last "
     "boat, so {B} knew {A} was safe before anyone could see the faces. I've heard it many times and never told "
     "anyone."),
    ("S", "fri", "THE PRAYER SUNG BACKWARDS",
     "Two of our oldest fishermen sang the evening prayer with the last two lines backwards again tonight, and the "
     "Elder leading the hall stopped and waited for them to finish. They learned it together on the same bench as "
     "children, nobody ever corrected them, and so they still sing their own version under their breath, a beat "
     "behind everyone else. Tonight the hall was quiet enough after the bad raid that everyone heard it. The Elder "
     "only nodded and began the next prayer. I sang the last two lines their way under my breath, and nobody "
     "corrected me either."),
]

POOLS["rival"] = [
    ("*", "", "A LINE INSIDE THE JUG",
     "{A} and {B} have been fighting for a week over how to measure the morning water. Every ration {A} pours is a "
     "thumb's depth in the jug and every ration {B} pours is a tin cup, and each of them says the other way cheats "
     "somebody. Every morning they stand at the barrel arguing while the line waits behind them with empty cups. "
     "This morning {cook} took a knife, scratched a line inside the jug exactly halfway between the thumb and the "
     "cup, and said that's the ration. Both of them told {cook} it was wrong, and I told them both that the line is "
     "staying."),
    ("*", "", "THE HUMMING AND THE POT",
     "{A} hums while {A_he} work{A_s}, and {B} can't stand it, so for three weeks the kitchen has been a war of "
     "noise. When {A} hums, {B} bangs a pot in time to drown it out, and {A} hums louder. Today {cook} pointed out "
     "that the two of them have started keeping the same beat, and both of them stopped at once and haven't made a "
     "sound since lunch. I miss the noise already."),
    ("*", "", "THE CORNER BUNK",
     "{A} and {B} both want the corner bunk furthest from the door, where the draught doesn't reach, and last night "
     "they ended up sharing it. Because {A} claimed it first, {B} dragged a mattress into the gap beside it, and "
     "they lay a foot apart with their backs to each other all night. This morning each complained that the other "
     "snored. They were both right, because I was awake for most of it."),
    ("*", "", "SIX PEOPLE STAYED AWAKE",
     "{A} told the whole camp that {B} snores like a saw, so {B} told the whole camp that {A} talks in {A_his} sleep "
     "and says things nobody would repeat. By the end of the week the camp had split into the people who believe one "
     "story and the people who believe the other, and each half whispers when the other walks past. Last night six "
     "people stayed awake on purpose to listen. {A} didn't talk in {A_his} sleep, and {B} didn't snore once, because "
     "neither of them slept at all. I was one of the six, and I'm not proud of it."),
    ("*", "", "THE SALT WENT ROUND",
     "{A} and {B} still won't pass each other anything at the table, and tonight it held up supper. {B} asked for "
     "the salt, which was right in front of {A}, and {A} handed it to the person on {A_his} left, who passed it on, "
     "until it had gone round eight people and reached {B} after the soup was cold. Somebody laughed, and {B} put "
     "the salt down without using it. Tomorrow I'm seating them next to each other."),
    ("*", "", "THE CHALK ON THE BARREL WALL",
     "Somebody has been changing the scores on the barrel wall at night, and {A} and {B} each think it's the other. "
     "They throw knives at the target every evening and chalk the scores up afterwards, and for a week the numbers "
     "have been different by morning. They started taking turns guarding the wall. Today one of the kids, who didn't "
     "know what the numbers were, wiped the whole wall clean with a wet rag to draw on it. They started again from "
     "nothing tonight, and I'm keeping the chalk in my pocket until the week is out."),
    ("*", "", "THE TIN IN THE COAT",
     "{A} accused {B} of taking a tin of fish from {A_his} shelf, and {B} said {A} had lost it, because {A} loses "
     "everything. Two days later the tin turned up in a coat pocket in the drying room, and nobody could say whose "
     "coat it was. They've both been walking around with their chins up since. Tonight I opened the tin and split it "
     "between them at supper, and they ate it at opposite ends of the table."),
    ("*", "", "THE SAME RAID",
     "Two of ours volunteered for today's raid just to prove something to each other, and I let them, because we "
     "were short. For a week they've been needling each other about who has more nerve, and at the trucks they stood "
     "a careful three feet apart and wouldn't look at each other. One of them came back from the raid with a cut "
     "across the forearm, and the other one bandaged it, too tight, and got told so. Tonight each of them came to me "
     "separately and said the other one did well out there. I'm not passing either message on."),
    ("*", "", "WATCH YOUR FEET",
     "{B} slipped on the wet steps down to the wash house this morning, and {A} caught {B_him} by the collar before "
     "either of them had time to think about it. For a second they hung there face to face, both breathing hard. "
     "Then {A} let go and said, \"Watch your feet.\" {B} answered, \"I was watching them,\" and they went off in "
     "opposite directions. At lunch I noticed that both of them were limping on the same leg, because {A} had "
     "wrenched a knee taking the weight. Nobody is going to mention it to either of them, and I've made sure of "
     "that."),
    ("*", "", "THE NAME {A} SHOUTED",
     "{A} has a nickname for {B} that isn't kind, and the whole camp uses it now, even the children. It's about the "
     "way {B} eats, and {B} has pretended not to mind it for weeks. On the night the storeroom roof came down, {B} "
     "was inside, and it was {A} who shouted that name into the dust over and over, hoarse, digging with both hands "
     "until {B} answered. {B} came out with a cut on the head and found {A} with the nails torn off two fingers. "
     "Nobody in this camp has used that name since, and I made sure the children heard why."),
    ("W", "", "THE KITCHEN ROTA",
     "{A} and {B} have been at war over the kitchen for two weeks, and this morning it went too far. It started when "
     "{B} pinned a cleaning rota to the kitchen door, and {A} tore it down because {A_his} name was on it four times "
     "and {B}'s only twice. Since then the big pots have been moved to different shelves every night, the rota has "
     "gone up and come down six times, and this morning the porridge pot turned up in the dog kennels. The kennel "
     "master is taking bets on who gives in first, and half the FOB has put a ration card on it. {Cook} belongs to "
     "neither side and now has to hunt for a pot every morning before breakfast can start. Tomorrow I'm writing the "
     "rota myself, both of them are on it five times, and whoever moves a pot after that can scrub the damn latrines "
     "instead."),
    ("S", "", "THE SAME BENCH",
     "{A} and {B} ended up on the same bench at evening prayer again tonight, and the whole hall watched them do it. "
     "Each of them believes that bench is theirs, {A} because {A_he} sat there on {A_his} first day on the island, "
     "and {B} because {B_his} family sat there before the outbreak. So they sit shoulder to shoulder through the "
     "whole prayer, staring straight ahead, and neither will move an inch. Tonight one of the Elders squeezed in "
     "between them without asking, and they had to sit through the reading with the Elder's elbows in their ribs. I "
     "think the Elder did it on purpose, and I hope it happens again tomorrow."),
]

POOLS["owe"] = [
    ("*", "", "{B} TIED OFF {A}'S LEG",
     "{B} kept {A} from bleeding to death in the raid at {map} today. {A} took a bullet high in the thigh near "
     "{site}, and the blood was coming out in spurts, which {Medic} says means the big artery. {B} ran across open "
     "ground to reach {A}, pulled {B_his} own belt through the loops and twisted it tight with a knife handle until "
     "the spurting stopped. While {B} was kneeling there, a second bullet went through the meat of {B_his} left "
     "calf, and {B} finished the knot before looking down at it. {Medic} loosened the belt three hours later in the "
     "infirmary and says another hour would have cost {A} the leg. {A} can't stand yet, so tonight {A_he} had two of "
     "us carry {A_him} over to {B}'s cot, and {A_he} spent the evening scrubbing the blood out of {B}'s boots. "
     "Neither of them will walk for days, so I'm two short for the next raid, and I'd make the same trade again."),
    ("*", "", "THE FLOOR GAVE WAY UNDER {A}",
     "{B} caught {A} by the wrist at {site} today when the floor gave way, and held on while the broken edge of the "
     "boards tore {B_his} chest open from the collarbone to the belly. When {A} was up, {A} laughed and couldn't "
     "stop, until {B} started bleeding through {B_his} shirt. Tonight {A} has washed that shirt three times, and I "
     "haven't said a thing about the soap."),
    ("*", "", "A BRICK AND A SECOND",
     "{B} threw half a brick at one of the {enemy} across the room at {site} today, because that one had a blade "
     "raised over {A}'s back and {A} hadn't seen. The brick hit the side of the head and turned the attacker toward "
     "{B}, and that second was enough for {A} to get away, but not for {B}, who took the blade across the scalp. "
     "{Medic} shaved a strip of {B}'s hair tonight and closed the cut with fifteen stitches. Afterwards {A} pressed "
     "{A_item} into {B}'s palm, and neither of them would tell me why. I think I know, and I'm not going to make "
     "either of them say it."),
    ("*", "", "{B}'S NAME IN A WHISPER",
     "{B} pulled a strap off {A}'s neck at {site} today, after one of the {enemy} caught {A} from behind and tried "
     "to strangle {A} with it. {A} had already gone blue and stopped kicking, and {B} got two fingers under the "
     "strap and hauled back on it until it broke, and the strap cut {B}'s fingers to the bone. On the walk back "
     "across {map}, {A} could only whisper, because the throat is bruised black inside and out, and the only word "
     "{A} said the whole way home was {B}'s name. It wasn't exactly a thank you. {Medic} says the voice will come "
     "back in a week or two, and that {A} should not try to talk at all until then. {A} has been whispering {B}'s "
     "name anyway, every time {B} moves, and {B} has stopped telling {A} to be quiet. I heard {A} stop kicking from "
     "twenty yards away and froze, and {B} didn't."),
    ("*", "", "{A} BIT {B} TO THE BONE",
     "{A} nearly drowned in {A_his} own blood at {site} today, and {B} is the reason {A_he} didn't. A bullet went in "
     "through {A}'s cheek and broke the jaw, and {A} went down on {A_his} back with the blood running into {A_his} "
     "throat. {B} rolled {A} onto {A_his} side and pushed two fingers into {A}'s mouth to scoop out the blood and "
     "the broken teeth so {A_he} could breathe. {A} was half out of it and bit down hard, right to the bone, and {B} "
     "kept the fingers there all the way to the trucks. {Medic} wired {A}'s jaw shut tonight, and {B}'s two fingers "
     "are swollen black with tooth marks on both sides. {A} can't talk, so {A_he} wrote SORRY on a scrap of paper "
     "and pushed it under {B}'s door, and then wrote it again on another scrap in case the first one got lost. "
     "{Medic} is watching {B}'s hand closely, because a human bite goes bad faster than a dog's, and if it does we "
     "lose the fingers."),
    ("*", "", "THE ARROW IN THE SLEEVE",
     "{B} stepped into a doorway at {site} today in the same moment an arrow came for {A}, and the arrow went "
     "through {B}'s forearm instead and pinned the sleeve to the muscle. {B} snapped the shaft off with the other "
     "hand so we could run, and complained the whole way back that the sleeve was ruined. Tonight {medic} pushed the "
     "head through and out the other side, and {B} screamed loud enough to wake the kids. {A} folded the torn sleeve "
     "and put it inside {A_his} own shirt, and hasn't taken it out since. I'll have to find {B} another shirt, and "
     "the stores are nearly empty."),
    ("*", "", "SLAP AT THE STAIRS",
     "{A} froze on the stairs at {site} today with the shooting coming up behind, and {B} slapped {A} hard across "
     "the face to get {A} moving. They got down the stairs together, but a bullet hit the rail as they went and a "
     "splinter of it went into {B}'s neck, an inch from the big vein. {Medic} pulled it out tonight, a sliver of "
     "wood as long as a finger. {A} came to the infirmary, touched {A_his} own cheek, said thank you and then cried "
     "for a long time. I'm keeping {A} out of the next raid, because that wasn't the first time {A} froze."),
    ("*", "", "{A} WENT UNDER IN A FLOODED BASEMENT",
     "{A} went under in a flooded basement at {site} today, and {B} nearly drowned pulling {A} out. {A} had gone "
     "down the steps after a pack, slipped on the bottom one and went under with all {A_his} gear on, and {A} didn't "
     "come up. {B} tied a rope round {B_his} waist and went down into the black water after {A}. It took {B} two "
     "tries to find {A}'s collar and a third to drag {A} up over the lip of the steps, and on the second try {B}'s "
     "leg caught on a broken pipe that laid open the shin to the bone. {A} coughed up water for ten minutes and then "
     "sat on the cellar steps shaking, and {B} sat beside {A} bleeding into a puddle, and neither of them could "
     "speak for a long time. Tonight {medic} closed the shin with twenty stitches, and {A} won't go near the "
     "bathhouse steps. I let {A} go down there alone, and tomorrow anyone going below ground goes with a rope and "
     "somebody holding the other end."),
    ("*", "", "THE MIRROR OFF THE CAR",
     "{B} pulled {A} down behind a car at {site} today, half a second before a bullet took the mirror off the door "
     "where {A}'s head had been. On the way down {B} hit the road face first and broke {B_his} nose, and it bled "
     "over both of them. {A} has carried {B}'s pack and {B}'s water since we got back and won't let {B} lift so much "
     "as a cup. I owe {B} more than {A} does, because I'm the one who sent {A} out into the open."),
    ("*", "", "THE BURNING CAR",
     "{B} dragged {A} away from a burning car at {site} today, seconds before the fuel tank went up. {A} was down "
     "behind it with a bullet in the leg, using it for cover without seeing the flames underneath. {B} grabbed {A} "
     "by the pack straps and pulled {A} across the gravel, and the blast threw them both flat and set the back of "
     "{B}'s coat alight. {B} rolled it out in the dirt, but the skin on the back of {B}'s neck is burned raw and the "
     "hair on that side of {B_his} head is gone. {Medic} dressed it with boiled cloth and says the skin will heal "
     "tight and stiff. {A} has been checking the dressing every hour, lifting the corner and holding the lamp close "
     "to look. I nearly sent {A} behind that same car myself, and I never saw that it was burning."),
    ("*", "", "THE LAST MAGAZINE",
     "{B} threw {A} {B_his} own last magazine at {site} today, when {A} ran dry with one of the {enemy} coming at "
     "{A_him}, and then fought on with only a knife. It was enough for {A}, but it nearly wasn't enough for {B}, who "
     "took a blade in the side, just under the ribs, before the fight moved away from them. {Medic} says the knife "
     "went in three fingers deep and missed everything that matters, which is luck we did nothing to earn. "
     "Afterwards they sat on the truck counting what ammunition they had left between them, which was nothing, and "
     "{A} said a debt like that can't be paid in anything we have. I've put {B} on my own watch tomorrow so I can "
     "keep an eye on that side."),
    ("*", "", "ONE SHORT AT THE TRUCKS",
     "{A} is alive tonight because {B} went back for {A_him} behind {site} today and carried {A_him} out on {B_his} "
     "back, half an hour after the rest of us were back at the trucks. {A} had been knocked out cold near the end of "
     "the fight and nobody saw where {A} fell, so when we counted heads at the trucks we were one short. Everyone "
     "else wanted to leave before the noise brought anything in, and {B} went back alone, because {A} had once done "
     "the same for {B}. {B} carried {A} two hundred yards with {A}'s blood running down {B_his} neck, and something "
     "in {B_his} lower back tore on the way, so tonight {B} can only lie flat on the bunkroom floor. {A} woke up on "
     "the truck with a lump on {A_his} skull the size of an egg, and the first thing {A} asked was who had carried "
     "{A_him}. I was ready to leave without {A}, and {B} knows it."),
    ("*", "", "CUT FROM THE STRAP",
     "{B} cut the straps of {A}'s pack at {site} today, because the pack had caught and {A} was stuck in the open, "
     "and a bullet went through {B_his} forearm while {B} did it. The pack stayed behind with a week of our food in "
     "it and {A}'s only spare boots. {A} hasn't mentioned either, and spent the evening holding {B}'s arm steady "
     "while {medic} stitched it."),
    ("W", "", "THE HAMMER MEANT FOR {A}",
     "It was {B}'s shoulder that took the Scar hammer at {site} today, because the swing was meant for the back of "
     "{A}'s head and {B} was the only one close enough to step into it. The blow broke {B_his} collarbone clean "
     "through, and when {medic} cut the shirt off tonight we could see the broken end pushing up under the skin. "
     "{Medic} had to pull the shoulders back and strap them in a figure of eight while {B} bit down on a belt, and "
     "{A} held the lamp so close that it singed {B_his} hair. {B} told {A} to stop shaking the lamp or get out. {A} "
     "has been sitting at the foot of the cot ever since with that lamp and won't hand it to the night orderly. The "
     "arm is out for six weeks, which leaves us one short on every raid until then, and I'll take that over the "
     "alternative."),
    ("W", "", "THE WHISTLE THEY HEARD IN TIME",
     "{B} heard the Scars' whistle at {site} today and pulled {A} down a second before two arrows hit the doorframe "
     "where {A}'s head had been. A third arrow caught {B} in the face as {B} turned, went in through one cheek and "
     "out the other, and knocked out three teeth on the way. {B} walked back to the trucks with the shaft still "
     "through {B_his} face, because nobody dared pull it out there. {Medic} cut it in half tonight and drew the two "
     "pieces out, and {B} can't eat anything but broth for two weeks. {A} sat by the infirmary door all evening, "
     "flinching at every whistle from the yard, and wouldn't go to bed. I've never seen anything braver than {B} "
     "walking in with that arrow, and I'm going to tell Isaac so tomorrow."),
    ("S", "", "A DOG AT {A}'S THROAT",
     "{B} put {B_himself} between {A} and a Wolf dog at {site} today, and the dog's teeth went into {B}'s forearm "
     "instead of {A}'s throat. {A} was down with a wound in the thigh and could not get up, and the dog came "
     "straight for {A}. {B} pushed the arm into its mouth on purpose and hit it with the hammer until it let go. "
     "{Medic} cleaned the bite with boiled salt water tonight while {B} gripped the edge of the table, and some of "
     "the holes are deep enough to put a finger in. {A} says the Prophet sent {B} to that spot. {B} says {B_he} "
     "{B_was} only the closest. I have asked {Medic} to look at the bite every morning this week, because dog bites "
     "go bad, and I will not lose {B} to a dog."),
    ("S", "", "THE CRY OF THREE NOTES",
     "{B} pulled {A} down behind a wall at {site} today with the faithful's cry of three notes, which means down, "
     "and a Wolf bullet passed through the place where {A}'s head had been. It struck the brick above them instead, "
     "and a chip of brick flew into {B}'s left eye. Tonight {medic} lifted the splinter out with a fish-bone needle "
     "while two of us held {B_his} head still, and says it is too early to know whether {B} will see out of that eye "
     "again. {A} sat by the bed holding a wet cloth over the eye for an hour, saying the cry over and over under "
     "{A_his} breath like a prayer. If {B} loses that eye, I will be the one who tells the Elders why, because I "
     "chose that wall for us."),
]

POOLS["past.bostonqz"] = [
    ("*", "", "THE BLUE LIGHT ON THE BRIDGE",
     "{A} told {B} over the stove tonight about the scanner on the bridge into {A_from}, a blue light on a pole that "
     "everybody had to walk past. People held their breath going by it, as if it could see inside them. One day a "
     "man in front of {A} coughed, and the whole line stepped away from the man at once. The soldiers didn't shout. "
     "They just walked the man to the side and through a door, and {A} never saw the man again. {A} says it was the "
     "quietest thing {A_he} ever saw. I'd like to think I would have said something, but I probably would have "
     "stepped back with everyone else."),
    ("*", "", "RATION DAY IN THE QZ",
     "{A} told us tonight about ration day in {A_from}. You stood in line from four in the morning with the card "
     "between your teeth so both hands were free, and at the front the clerk punched a hole in it with a sound like "
     "a tooth coming out. {A} told it flat, to nobody in particular, feeding sticks into the fire. One month the "
     "cards ran out early, and {A}'s mother took the wedding ring off {A_his} father's dead hand and traded it for a "
     "week of cards, and nobody in the family ever mentioned it again. I've complained about the food here every day "
     "this week, and I'm done complaining."),
    ("*", "", "LOOK FOR THE LIGHT",
     "{A} told us tonight about the Firefly posters on the school wall in {A_from}. They said LOOK FOR THE LIGHT, "
     "and FEDRA painted over them every week, and every week someone put up new ones in the night. {A} learned to "
     "read from those posters and from leaflets that fell out of drainpipes, and the teacher was taken away by "
     "soldiers one morning for leaving one up on the classroom door. {B} asked what the light was supposed to be. "
     "\"Whatever you're walking toward,\" {A} said, \"and it was never what they meant.\" I didn't know {A} had ever "
     "been to school, and I'm ashamed of how little I've asked."),
]

POOLS["past.olydairy"] = [
    ("*", "", "DOLLY, THE LAST COW",
     "{A} told {B} tonight that the dairy farm outside Olympia had nine cows in the first year after the Outbreak "
     "and four in the second, and that the last one was called Dolly. Dolly gave milk until there was no hay left to "
     "make it from, and then the family stood in the barn and watched the ribs come through the hide. They ate Dolly "
     "at the end of that month. {A} was the only one who wouldn't, and went hungry for a week instead, until {A_his} "
     "mother held {A_his} nose and spooned the broth in. We're on half bowls this week, and I watched {A} eat every "
     "spoonful of tonight's stew without once asking what was in it."),
    ("*", "", "{A} SLEEPS FACING THE DOOR",
     "{A} always takes the bunk with a clear view of the door, and tonight {A_he} told us why. {A_His} father built "
     "a fence round the dairy yard out of tractor tyres stacked three high and packed with rubble, and it held for "
     "years. Then one night when {A} was nine, a Runner hit that fence in the dark. The dogs went wild and the whole "
     "house was up with lamps, but nobody went out, because the father said that whatever was out there wanted them "
     "to open the door. In the morning there was a bloody handprint on the top tyre, right at head height, and drag "
     "marks going back into the trees. \"That's what I remember,\" {A} said. \"How high up it was.\" Somebody stacked "
     "crates in front of {A}'s view of our door yesterday, so I moved them myself before bed."),
    ("*", "", "THE BARN CAT",
     "{A} left {A_from} with a jar of cream, a hatchet and a barn cat that hated {A_him}, because the cat was the "
     "only other thing left alive on the farm. Tonight {A} told {B} that the cat scratched {A_him} every day for "
     "fourteen years and then died in the straw, and that {A} cried for three days. {B} has been chasing our kitchen "
     "cat off {A}'s bunk all week, and I've told {B} to stop."),
]

POOLS["past.tacomadocks"] = [
    ("*", "", "A CONTAINER SIX HIGH",
     "{A} spent a year sleeping in a shipping container on the Tacoma docks, stacked six high, with a family who did "
     "not speak one word of {A_his} language. They had found {A} sitting at the foot of the stack on {A_his} first "
     "night and pulled {A_him} up the ladder without asking anything. There was one stove the size of a bucket and "
     "seven people round it. {A} told {B} the container ticked and rang all night as the metal cooled, a long low "
     "sound, and the youngest children slept through it every time because the family always sang them down. {A} "
     "learned the song before {A_he} learned a single word, and hummed it for us tonight, and none of us knew the "
     "language either. I'd like to think we would pull a stranger up the ladder like that, and honestly I'm not sure "
     "we would."),
    ("*", "", "A HUNDRED AND FORTY RUNGS",
     "{A} used to climb the last crane on the Tacoma docks every evening, a hundred and forty rungs, to count the "
     "cooking fires across the water. Each fire meant a family still alive in the houses on the far shore, and {A} "
     "kept the count scratched on the inside of {A_his} wrist with a nail. In the first month there were forty-three "
     "fires. By the end of the third there were six. The night the count came to six for the fourth time, {A} "
     "stopped climbing, because {A_he} did not want to be up there on the night it went to none. {A_He} told us all "
     "this calmly, and the old marks are still there on {A_his} wrist. I keep a count of us in this book every week, "
     "and I hope I never feel the way {A} did on that crane."),
    ("*", "", "A KNOT IS A DECISION",
     "{A} told us about the old woman who ran salvage on the Tacoma docks and taught {A} to splice rope when {A_he} "
     "{A_was} eleven. The dock boss had hands like knots of old wood and could splice a line faster than anyone "
     "could follow, and {A} spent a whole year doing it wrong in front of the dock boss before getting it right. \"A "
     "knot is a decision, and the sea hates people who can't make one,\" the dock boss used to say. {A} still keeps "
     "that first good splice in {A_his} coat pocket, grey and stiff, and took it out tonight to show us. It held "
     "when I pulled on it as hard as I could, so tomorrow {A} is in charge of every rope and lashing we have."),
]

POOLS["past.jackson"] = [
    ("*", "", "THE WALL AT JACKSON",
     "{A} only talks about Jackson on night watch, and tonight {B} was up there with {A_him} and heard about the "
     "wall. Jackson had a real wall of logs and steel all the way round, with a walkway along the top, and {A} stood "
     "night watch on it from the age of fifteen. {A} told {B} about the hum of the power plant, the lamps strung "
     "along the river, and the patrols riding in at dawn with stiff hands and coffee waiting for them at the gate. "
     "It was the only place {A} ever felt safe in the dark. {B} came down and told me all of it, word for word, "
     "because {B} thinks {A} is homesick enough to leave us, and I think {B} is right. I've put the two of them on "
     "the same watch tomorrow, so that {A} has somebody to say it to."),
    ("*", "", "THE DANCE IN JACKSON",
     "{A} remembered a dance in Jackson at supper tonight, in the big hall next to the school, with a fiddle and an "
     "old man playing a saw with a bow. {A_He} {A_was} eleven and stood against the wall for the whole first hour, "
     "too shy to move, until somebody's grandmother pulled {A_him} out by the wrist and made {A_him} dance three "
     "songs in a row. {A} said it was the kind of night that made you believe the Outbreak had happened to other "
     "people somewhere else. Then {A} asked me if anyone here can play anything. I can't, but I asked around at "
     "supper, and somebody on the kitchen rota can play a comb and paper, so tomorrow night we're pushing the tables "
     "back."),
    ("*", "", "{A} LEFT JACKSON",
     "{A} left Jackson because {A_his} brother rode out with a patrol one morning and the horse came home alone, and "
     "tonight {A} told us the rest. {A_He} waited at the gate for eleven days, sleeping in the guard hut, because "
     "the patrol leader said a rider on foot could take that long to walk back. On the twelfth morning {A} walked "
     "out through the same gate, west, with a bedroll and a knife, to look for the brother {A_he} could not stop "
     "waiting for. {A} never found a trace and never went back, because {A} couldn't face that gate again alone. {B} "
     "asked if {A} still thinks about going home. {A} said there is nobody waiting at that gate any more, and that "
     "it's easier to wait at ours. Tomorrow {A} goes out with the first group, and I'll be the one standing at the "
     "gate when the trucks come back."),
]

POOLS["past.pitt"] = [
    ("*", "", "THE WIRE ON THE ROAD",
     "{A} lost two friends to a Hunter wire on the road outside Pittsburgh at seventeen, and told us about it "
     "tonight, fast and without looking up. The three of them were riding out in a line, and the Hunters had strung "
     "a wire across the road at chest height for a rider and waited in the buildings on either side. The first "
     "friend was taken off the horse by the wire, and the second was shot climbing down to help. {A} was last in "
     "line, turned the horse and rode until it went lame two miles on. While telling it {A} counted on {A_his} "
     "fingers, one, two, and then laid the hand flat on the table. Two of ours ride the road out tomorrow, so I'm "
     "walking it myself at first light and looking at every branch at chest height."),
    ("*", "", "TWO DAYS IN THE RAFTERS",
     "{A} spent two days lying in the rafters of a ruined hospital in Pittsburgh while Hunters searched the floors "
     "below, and told us tonight that this is why {A_he} sleep{A_s} on the floor and breathe{A_s} through {A_his} "
     "mouth. {A_He} had climbed up there with a bag of stolen tins when the Hunters came in, and lay along one beam "
     "without moving, breathing through an open mouth because it makes less noise than the nose. The pharmacy "
     "shelves underneath smelled of old drugs going rotten. On the second night the Hunters caught somebody else "
     "hiding in the basement, and {A} listened to all of it. I had stopped noticing {A}'s open mouth at night, and "
     "now I can't, and I'm never going to mention it to {A}."),
    ("*", "", "NOTES ON THE ROPE",
     "{A} wrote notes for six years to somebody on the far bank of the river in Pittsburgh and never learned their "
     "name, and {B} could not believe it when {A} told us tonight. Every bridge in the city was burned or blocked, "
     "so the two banks traded across the water with a basket on a rope, and people slipped notes in with the goods. "
     "{A}'s notes went to the same window every week, and the answers came back smelling of woodsmoke and signed "
     "with a little drawn fish. {B} asked why {A} never asked for the name. {A} said it never seemed to matter, and "
     "then said that it matters now. Later I heard {B} asking {A} for the names of {A_his} family, one by one, and I "
     "didn't interrupt."),
]

POOLS["past.seaqz"] = [
    ("*", "", "COUNTING BOOTS ON THE STAIRS",
     "{A} grew up in the Seattle QZ, and at nine {A_he} lay under a bed in the dark every night after the curfew "
     "bell, counting the soldiers' boots on the stairs. On watch tonight {A} explained to {B} that you can tell "
     "which soldiers are tired from the way they put their feet down, and the tired ones searched the flats badly. "
     "That is how {A} knows which of our night watch are falling asleep before they know it themselves. I moved two "
     "people off tonight's watch because {A} told me which two."),
    ("*", "", "THE JACKET IN THE GUTTER",
     "{A} told us tonight about the day the old Seattle QZ fell, when {A_he} {A_was} fourteen and waiting in the "
     "water line. The shooting started at the north gate, the line broke, and everyone ran for their blocks. A young "
     "soldier ran past, tore off the FEDRA jacket and threw it in the gutter, because the people taking the zone "
     "were shooting anyone in that grey. {A} picked the jacket up, since it was the first warm thing {A_he} had "
     "touched in two years, and carried it home under {A_his} shirt. That night {A_he} sat in the stairwell with a "
     "kitchen knife and cut off every badge and button while the shooting went on outside, and then wore that jacket "
     "for six years. \"Best trade I ever made, and I didn't have to give anything for it,\" {A} said. Somebody asked "
     "whether the soldier got out alive, and {A} said {A_he} had never once wondered until tonight, and went to bed "
     "early. I'm sorry I let that question get asked at supper."),
    ("*", "", "THE NIGHT WITHOUT THE BELL",
     "{A} told us about the first night after the old Seattle QZ fell, when the curfew bell did not ring. For eleven "
     "years it had rung at eight and everybody had gone inside, so that night the whole street sat on their steps in "
     "the dark and waited for an order that never came. By midnight somebody had broken into the ration depot, by "
     "morning half the street had been in there, and a neighbour of {A_hers} had been trampled to death on the depot "
     "stairs. \"We didn't know how to be out after eight, so we did it badly,\" {A} said. I asked {A} how {A_he} "
     "sleep{A_s} here with no bell at all, and {A} said {A_he} listen{A_s} for our sentries changing over at "
     "midnight. I'm going to make sure that change is on time tonight."),
]

POOLS["past.sound"] = [
    ("*", "", "THE LAST GOOD CATCH",
     "{A} told {B} and the rest of us about the last good catch {A_his} fishing village on the Sound ever brought "
     "in. {A} was nine and the youngest deckhand on a blue boat with a skipper who shouted at everybody. The whole "
     "net came up full, the boat rode so low that water came over the side, and the crew cheered loud enough to "
     "scare the gulls off the mast. A week later a pack of Runners came down the hill road into the harbour, drawn "
     "by the market bell, and the village scattered into the hills that same night and never went back to the boats. "
     "{A} stopped there, and nobody asked what happened to the skipper. I wanted to ask, and I didn't, and I think "
     "{A} was glad I didn't."),
    ("*", "", "THE BELL UNDER THE HARBOUR",
     "{A} swears there is a church bell at the bottom of the harbour in {A_his} old fishing village, because a "
     "landslide took the church into the water the year before {A} was born, and at the lowest tide you can hear the "
     "bell from the pier. {B} said it must be the old pilings knocking together. {A} said {A_he} had heard both "
     "sounds every day as a child and could tell them apart. I believe {A}, mostly because I had never seen {A} "
     "angry before tonight."),
    ("*", "", "THE STALKER IN THE DRIFTWOOD",
     "{A} told {B} tonight about the Stalker {A_he} found on the beach of {A_his} village when {A_he} {A_was} "
     "eleven. {A} was gathering driftwood for the smokehouse and reached for a grey log, and the log moved, because "
     "it was a Stalker lying flat among the wood and waiting for somebody to come close. {A} ran screaming up the "
     "shingle, three fishermen came down with boat hooks and rocks, and it took them a long time to finish it. {A} "
     "watched all of it from the top of the beach. \"I still check every log before I pick it up,\" {A} said. {B} went "
     "out to the woodpile with {A} after supper and checked each log first so that {A} wouldn't have to, and I'm "
     "putting the two of them on wood together tomorrow."),
]

POOLS["past.fireflies"] = [
    ("W", "", "THE CAMP IN THE CASCADES",
     "{A} told {B} tonight about the Firefly camp in the Cascades, two hundred tins in a cave and a radio, with LOOK "
     "FOR THE LIGHT scratched into the rock over every bunk. There was a young medic there who stitched wounds so "
     "patiently that grown fighters cried on the table, and {A} was in love with this medic for two years and never "
     "told anyone. Then FEDRA found the camp. {A} was out hunting that day and came back to burned tents and nobody "
     "left. {A} still doesn't know whether that medic lived. If I ever meet a Firefly with a steady needle, I'm "
     "going to ask for a name, for {A}'s sake."),
    ("W", "", "THE CURE THAT NEVER CAME",
     "{A} told us tonight how the news came to the Firefly camp over the radio: a hospital in Salt Lake City, a girl "
     "who was immune, and a cure on the way at last. For a week the whole camp talked about nothing else. Then the "
     "Salt Lake radio went quiet, and when it came back it was a stranger's voice saying the hospital was gone and "
     "the doctors were dead. {A} burned {A_his} armband in the stove the next morning and walked west until the WLF "
     "took {A_him} in at Seattle. I've worked beside {A} for weeks, and I never once asked why {A} stopped believing "
     "in anything."),
    ("W", "", "WHAT THE PIN MEANT",
     "{A} showed {B} the firefly pin tonight, the one {A} wears on the inside of {A_his} collar where nobody can see "
     "it. It's hand enamelled and nearly worn smooth. \"It isn't a badge,\" {A} told {B}. \"It's a promise we didn't "
     "keep.\" The WLF took {A} in without asking about the past, and {A} has never shown the pin to anyone else here, "
     "because Isaac does not trust Fireflies. I've known about it for a while, and I'm not going to mention it to "
     "the sergeant."),
]

POOLS["past.stadium"] = [
    ("W", "", "ROW TWELVE, SEAT FOUR",
     "{A} came to the barracks under the stadium at six, and told {B} and me tonight that {A_he} learned to count "
     "from the seat numbers. {A_His} family slept in a tunnel behind row twelve, and every morning {A_his} mother "
     "made {A_him} walk to seat four and back, reading the numbers out loud, because there were no books and no "
     "school yet. On the days the stands were empty, the dog handlers used to carry {A_him} round the field on their "
     "shoulders. \"Best place a kid could have had, with the lights and the dogs,\" {A} said. {B} said that where "
     "{B_he} grew up there were no numbers on anything, just ruins. I walked {A} out to row twelve after supper, and "
     "{A} found seat four in the dark on the first try, which I would not have believed if I hadn't been there."),
    ("W", "", "THE NIGHT THE FLOODLIGHTS CAME ON",
     "{A} was five when the WLF got the stadium floodlights working again, and told us tonight that every child in "
     "the barracks ran out onto the field to stand under them. The engineers had been rebuilding the generator for "
     "months, and nobody told the kids, so the first anyone knew was the whole field going white in the middle of "
     "the night. The soldiers in the stands cheered, the dogs went mad, and the kids stood in a row on the grass "
     "with their mouths open. {A} said {A_he} still can't walk past a lit window without stopping to look, in case "
     "it is the last one. I asked the quartermaster for one hour of generator time tonight so {A} could see the yard "
     "lit up, and for once the answer was yes."),
    ("W", "", "WHO PLAYED THE SCAR",
     "{A} told {B} that when the kids at the stadium played WLF and Scars in the tunnels with sticks, {A} always "
     "asked to be the Scar. Every other child wanted to be a soldier, so {A} got the other side every time, lost "
     "every time, and was marched to the goalpost as a prisoner at the end of every game. {B} asked why {A} kept "
     "choosing it. {A} said the grown-ups never told the kids anything about the Scars except that they were "
     "animals, and playing one was the only way {A_he} could think of to find out what they might really be like. "
     "{A} fights real ones now, and tonight {A} asked me whether the ones we put down have kids who play the same "
     "game on the island. I didn't have an answer, and I'm not going to pretend I did."),
]

POOLS["past.island"] = [
    ("S", "", "A HAND ON THE HEAD",
     "{A} told {B} tonight that when {A_he} {A_was} a small child on the island, the Prophet once laid a hand on "
     "{A_his} head in the long grass by the shore. {A_He} had run off from the other children because the dark was "
     "coming on and {A_he} {A_was} afraid of it, and the Prophet was walking alone toward the boats and stopped. The "
     "Prophet only rested a hand there for the length of a short prayer and then walked on. {A} didn't know who it "
     "had been until an Elder explained it that night, and {A} was never afraid of the dark again. {B} asked if "
     "{B_he} could touch the place, and {A} bent down and let {B_him}. I asked {A} to tell it to the children "
     "tomorrow, because in a few years there will be nobody left who can."),
    ("S", "", "THE CUT IS NOTHING",
     "One of our children gets the first cut tomorrow and was crying at supper, so {A} sat down next to the child "
     "and told the story of {A_his} own. On the island it was done on the beach with the whole village standing "
     "round, and the knife was so cold that {A} felt the cold before the pain. It hurt less than {A} had expected. "
     "What {A} remembers is the whistle afterwards, three long notes from everyone at once, which hurt more because "
     "{A} was trying so hard not to cry. \"The cut is nothing and the whistle is everything,\" {A} told the child, and "
     "{B} touched the mark on {B_his} own cheek without seeming to know {B_he} had done it. At the cut tomorrow I'll "
     "be in the front row whistling as loud as I can, which is not very loud."),
    ("S", "", "THE SHELL SONG",
     "{A} taught {B} the shell song tonight, which the island children sang at low tide with a shell held to one "
     "ear, humming back whatever the sea seemed to say. According to {A}, the sea only ever says one thing, and the "
     "faithful spend their whole time on this earth trying to learn what it is. {B} held the shell to {B_his} ear "
     "for a long while and then said it sounded like a mother calling. I'm writing that down because {B} has never "
     "once mentioned a mother to any of us."),
]

POOLS["past.hillvillage"] = [
    ("S", "", "FORTY-ONE COLUMNS OF SMOKE",
     "{A} told us tonight about the day the Wolves burned the hill village, and how {A_he} counted the smoke from "
     "the ridge: forty houses and the well house, forty-one columns. There had been one well for all forty houses "
     "and a song that everyone sang while the bucket went down, so that nobody pulled too early and spilled it, and "
     "{A} sang it for us. When the first shots came, the Elders sent the children up to the ridge with a loaf each "
     "and told them not to look back, and {A} looked back the whole time. At forty-one somebody put a hand over "
     "{A_his} eyes, and {A} never found out who. Our village has more roofs than that, and after {A} went to bed I "
     "walked around and counted them, which helped nobody, and I did it anyway."),
    ("S", "", "TWO FOR A LOAF",
     "{B} complained this morning that {A} shouts in {A_his} sleep, and tonight {A} explained it. Once a year the "
     "hill village held a market for salt fish and smoked eel, and the children stood behind the stalls and shouted "
     "the prices, because it was the only day they were allowed to shout at all. {A} shouted from first light until "
     "dark and couldn't speak for two days afterwards. What {B} hears at night is \"Two for a loaf!\", over and over. "
     "{B} asked me to move {A} to another bunk, and I said no, because it is the only happy sound anyone in that "
     "room makes."),
    ("S", "", "THE BELL WITHOUT A CLAPPER",
     "{B} laughed at my singing during evening prayer, and {A} answered by telling us about the bell in the hill "
     "village. It had lost its clapper long before {A} was born, so the Elders struck it with a river stone to call "
     "the faithful, and it gave one flat, dull note that sounded nothing like a bell. {A} loved it because it never "
     "pretended to be anything else. \"The honest sounds are the ugly ones,\" {A} said to {B}, \"and the Prophet taught "
     "us the same about people.\" {B} came and apologised to me before bed. I'm still going to sing quietly tomorrow."),
]

POOLS["past.spokane"] = [
    ("*", "", "A SERMON ON THE PIPE",
     "{A} told {B} about the pastor in the church basement in Spokane who preached every night on a different part "
     "of the building: the pipe that brought the water, the stair that let them out, the door that kept the dead "
     "out. When the food ran low the sermons got shorter, because the pastor was giving most of the ration away and "
     "had no breath left to talk. On the last night before they left the basement, the pastor stood up, said \"We are "
     "still here,\" and sat down again, and that was the whole sermon. {A} said nobody among the forty of them moved "
     "for a long time afterwards. {B} asked {A} to say it the way the pastor had, so {A} stood up at our table, said "
     "the four words and sat down. I don't preach, but I'm going to say those words at supper tomorrow, because I "
     "think we need to hear them."),
    ("*", "", "HYMNS WITHOUT WORDS",
     "{A} hummed one of the Spokane basement hymns for {B} tonight, and I asked afterwards why it had no words. {A} "
     "said nobody in the basement remembered the words any more, so forty people hummed the tunes in the dark every "
     "night instead. Halfway through, {B} started humming the low part without being asked. I'd never heard either "
     "of them sing before, and I want to hear it again tomorrow."),
    ("*", "", "TWENTY-TWO UNDER THE PEWS",
     "{A} told us about the night the roof of the church in Spokane came down, and that is why {A_he} test{A_s} "
     "every beam before {A_he} sleep{A_s} under one. Years of leaks had rotted the main beams, and nobody had the "
     "wood or the tools to replace them. There was a long groan above the basement, then a crack, and then the "
     "church floor fell in on one end of the basement. {A} rolled under a pew that had been carried down for "
     "sleeping, and lay there in the dust for most of a day until the others dug through to {A_him}. There had been "
     "thirty-eight people in that basement, and twenty-two came out. {A} counted them out loud every morning after "
     "that, until the day {A_he} left. Tonight I watched {A} knock twice on the beam over {A_his} bunk before lying "
     "down, and tomorrow I'm getting up on a ladder to check all of ours."),
]

POOLS["past.portland"] = [
    ("*", "", "ROWING TO SCHOOL",
     "{A} rowed to school every morning in Portland, because the blocks there had flooded into canals, and told {B} "
     "tonight that every boat waved at every other boat on the way. The water smelled of oil, and near the bakery it "
     "smelled of bread. {B} said it sounded better than anywhere {B_he} had ever been, and {A} agreed, which is the "
     "first good word I've heard {A} say about Portland."),
    ("*", "", "THE BOOKSHOP YOU HAD TO BOAT TO",
     "{A} read forty books in a bookshop in a flooded warehouse in Portland, and remembered at supper that the owner "
     "punted customers in on a flat boat and let them read for free, one book at a time, sitting on the top shelves "
     "above the waterline. {A_He} went every day for two years and can still recite a whole page from one of those "
     "books, so {B} asked which one. {A} refused to say and went red, and {B} has been guessing out loud ever since. "
     "I think I know which, because {A} asked me last week whether any book of poems had come home from a raid, and "
     "I'm keeping that to myself."),
    ("*", "", "WORTH ONE PAIR OF SCISSORS",
     "{A} paid the toll on the only dry bridge in Portland with a pair of good scissors, and told {B} tonight that "
     "it was the day {A_he} learned what {A_he} {A_was} worth. The toll keeper judged everyone by what was in their "
     "pockets and named a price, and for {A} the price was the scissors and nothing more. \"Exactly one pair of "
     "scissors,\" {A} said, and laughed. I asked {A} what {A_he} thought {A_he} would be worth here, and {A} told me "
     "I wasn't allowed to put a price on anybody. That's fair, because I do it every time I choose who goes out on a "
     "raid."),
]

POOLS["past.tug"] = [
    ("*", "", "NOBODY ON DECK AT NIGHT",
     "{A} lived three years on a salvage tug on the Sound, and told us tonight about the captain's one rule: nobody "
     "went on deck after dark. {A} learned the engine room by smell, warm oil and hot iron and diesel, but {A_he} "
     "hated being shut below every night, so one night {A_he} asked the captain why. The captain turned off the lamp "
     "and opened the hatch an inch. Across the water from the shore came the clicking of a whole pack of Clickers, "
     "so clear they could have been standing on the deck. Sound carries over flat water both ways, the captain said, "
     "so a lamp or a voice on deck carries to them too. {A} never asked again. Our gate is close to the water, so "
     "tonight I've told the night watch to keep their voices down."),
    ("*", "", "THE DRESS IN THE NET",
     "A drag net on the salvage tug once came up with a wedding dress in it, heavy with water, and {A} told us "
     "tonight that there was a ring sewn into the hem. {A} found the ring by feel while untangling the dress from "
     "the net and showed it to the captain. The captain said that the tug kept nothing that could not be eaten, "
     "burned or traded, and that a dead stranger's ring was none of those, and threw the dress and the ring back "
     "over the side. {A} was fifteen and argued, and lost. \"Somebody sewed that ring in so it would never get lost, "
     "and we lost it,\" {A} said. I would have kept the ring, and I can't decide if that makes me better than the "
     "captain or worse."),
    ("*", "", "A LAMP ON THE MAST",
     "{A} told {B} about trimming the lamp on the mast of the salvage tug every evening, and how much {A} hated that "
     "job. The wick was bad and the lamp smoked, but the captain wanted it lit, because on a dark Sound with no "
     "lights anywhere other salvage boats would run into you, and a lamp told them where you were. It also told "
     "every raider on the shore. {A} said that climbing the mast at dusk felt like being the only person for miles "
     "who had made {A_himself} a target on purpose. We hang a lamp on our gate every night for the same reasons, and "
     "I've never once climbed up to light it myself. Tomorrow I will."),
]

POOLS["past.rattlers"] = [
    ("*", "", "THE NUMBER ON THE POST",
     "{A} spent three years in a Rattler pen of corrugated iron, with a number scratched into the post by the door "
     "and a chain on {A_his} left ankle, and told us about it tonight in a few quick sentences to the fire. At the "
     "end {A} rubbed the ankle with a thumb, where the skin never healed right. I'm getting {medic} to look at that "
     "ankle tomorrow, whether {A} likes it or not."),
    ("*", "", "ONE LONG NOTE",
     "A boy in the Rattler pen taught {A} to whistle one long note through a gap in the teeth, which meant \"I am "
     "here\", and {A} told {B} tonight that the whole pen used it in the dark to count who was still alive. Every "
     "night the notes went round the pen one by one. One night the boy's note didn't come, and in the morning the "
     "guards carried a body out of the work shed. {A} still whistles that note when frightened, without knowing it. "
     "{B} has heard it from the lookout several times and thought {A} was calling the dogs. Next time I hear it, "
     "I'll whistle back."),
    ("*", "", "ELEVEN INCHES",
     "{A} escaped the Rattler pen through a drainage pipe under the fence that was eleven inches wide, and told {B} "
     "tonight that it took the skin off both {A_his} shoulders on the concrete. {A_He} had eaten almost nothing for "
     "two weeks to fit, because the pipe was the only way out that the guards didn't watch. On the far side was a "
     "river, and {A} lay in it face up and let it carry {A_him} away from the pens until dark. \"That was the first "
     "time the sky was wide,\" {A} told {B}. After {A} went to bed I measured eleven inches on the table with my "
     "hands, and I still can't believe a grown person fits through that."),
]

POOLS["past.ranger"] = [
    ("*", "", "THE GLASS BOX ON STILTS",
     "{A} spent the first year of the Outbreak alone in a fire lookout in the Olympics, a glass box on stilts above "
     "a meadow, and told {B} tonight that it was the only time {A_he} {A_has} not been afraid. Elk came to the "
     "meadow every dusk. {A} gave them names and had a running argument with a young bull {A} called Harold, who "
     "wanted the space under the lookout to sleep in. When the food ran out, {A} climbed down and walked for eleven "
     "days before finding anyone. {B} asked if {A} would go back. {A} thought about it much longer than I expected "
     "and said no, because the elk would be gone or eaten by now, and {A} would rather not know which. There isn't a "
     "quiet post anywhere in this camp, and tonight I wished I had one to give {A}."),
    ("*", "", "THE DRAWER OF TRAIL CHARTS",
     "When the ranger died, {A} inherited a whole drawer of trail charts, with contour lines, creek names and small "
     "drawings of waterfalls in the margins, and still carries the three best. The ranger used to say that a chart "
     "is a promise that a place exists, {A} told {B} tonight, and that every place wants to be found. {B} said most "
     "of the places {B_he} had found would have been better left alone. We spread the three charts on the table "
     "after supper, and none of them reach this far, so {A} has started drawing one of our own on the back of the "
     "third. I've asked {A} to begin with the roads our trucks take, because I want them written down somewhere "
     "other than my head."),
    ("*", "", "NINE ELK AT THE FENCE",
     "Every evening at the ranger station in the Olympics nine elk came down to the fence, and {A} said at supper "
     "that the ranger would not let {A} shoot a single one, even when they were both hungry. \"They're the only thing "
     "out here that doesn't want something from us,\" the ranger said. {A} went hungry for most of that year because "
     "of it, and still thinks the ranger was right. I wouldn't have been that patient."),
]

POOLS["past.hospital"] = [
    ("*", "", "THE STERILE STORE",
     "{A} spent a whole year sleeping in the sterile supply room of a Tacoma hospital, between shelves of bandage "
     "rolls still sealed in their paper, and told {B} tonight that it was the only room {A_he} {A_has} ever slept in "
     "without being afraid of the door. The room had one way in and a steel door that locked from the inside, and "
     "nothing in it smelled of anything, not even of people. {A} told it while folding our dressings into the tin, "
     "squaring every edge the way {A_he} must have learned there. {Medic} watched {A} do it and asked me afterwards "
     "if {A} could look after the medicine shelf. Tomorrow I'm giving {A} the key, because {A} will look after it "
     "better than I do."),
    ("*", "", "STONES DOWN THE SHAFT",
     "{A} won't stand near the open hatch at the top of the lookout ladder, and tonight {A_he} told {B} why. In the "
     "Tacoma hospital the children used to drop stones down the empty elevator shaft and count until they heard them "
     "land, and {A} could get to four. One night a stone landed and something at the bottom started clicking, "
     "because an infected had fallen down the shaft in the dark and was still moving. It clicked for nine days. The "
     "nurse nailed boards over every door to the shaft and wouldn't send anyone down to finish it, because the "
     "ladder inside had rusted away. {A} slept on the floor right above it for all nine of those nights. Tomorrow "
     "I'm moving {A} from the lookout to the gate, and if anyone asks, it was my idea."),
    ("*", "", "YOU ARE NOT SICK",
     "{A} learned to dress wounds in the basement of a Tacoma hospital, from a nurse who stayed on after every "
     "doctor had gone. The nurse had one good eye and grey hair hacked short with scissors, and gave {A} a cot on "
     "the first night and one sentence: \"You are not sick, so you are useful.\" After that {A} carried water, boiled "
     "bandages and held people down while the nurse cut, and by the end of the first year {A} was doing the "
     "stitching. {A} told us this tonight while cleaning the cut on my hand, and finished before I had time to "
     "wince. Tomorrow {A} works with {medic} in the infirmary instead of on the stores, because we have plenty of "
     "people who can carry crates and very few who can do that."),
]

POOLS["past.school"] = [
    ("*", "", "RATION, CURFEW, SPORE",
     "The first three words {A} learned to write at the Bellevue ration school were ration, curfew and spore, "
     "chanted at the flag by thirty five-year-olds. {A} told {B} tonight that {A_he} still stand{A_s} up straight "
     "whenever anyone says curfew. {B} didn't believe it, so I said the word, and {A} stood up straight."),
    ("*", "", "UNDER THE TABLE, COUNTING",
     "At {A}'s ration school a bell meant every child under a desk with hands over the back of the neck, counting to "
     "three hundred, and {A} said at the fire tonight that the drill saved {A_his} life years later. {A} was in a "
     "cellar in Tacoma with five others when infected came down the stairs, and while the others ran for the coal "
     "door, {A}'s body did what the bell had taught: under the table, hands on the neck, counting. The infected went "
     "after the ones who ran. {A} counted to three hundred four times before getting up. We have never once "
     "practised what to do if something gets inside our walls, and on the next quiet morning we have, we will."),
    ("*", "", "THE CHALK CLICKER",
     "A teacher at {A}'s ration school broke down crying at the board halfway through drawing a Clicker in chalk, "
     "and {A} described to {B} at supper how the whole class sat and watched. The teacher's daughter had been bitten "
     "the month before, and everybody in the room knew. The teacher wiped the chalk off one sleeve, finished the "
     "drawing and taught the lesson to the end. \"That was the only lesson that stuck,\" {A} told {B}. I've been "
     "asking people to carry on after their worst days for weeks now, and tonight I heard what that looks like from "
     "the other side of the room."),
]

POOLS["past.boatyard"] = [
    ("*", "", "THE STEAM BOX",
     "{A} told {B} and the rest of us tonight how {A} learned to bend wood at the boatyard on Lake Union, and showed "
     "us the burn marks to prove it. The planks went into a long steam box made of old pipe, and when they came out "
     "you had about a minute to bend them round the frame before they set hard. {A} was eleven the first time and "
     "grabbed a plank without gloves, and the skin on both palms came up in blisters. \"You only do that once,\" {A} "
     "said, and turned {A_his} hands over so we could see the shiny patches. {B} asked if {A} could still do it, and "
     "{A} said yes, if anyone could find a steam box. There's a length of old pipe behind the workshop, and I'm "
     "dragging it over tomorrow."),
    ("*", "", "{A} SLEPT IN A WHALEBOAT",
     "{A} told us tonight that {A_he} slept for two years in an old whaleboat in the back shed of the boatyard, "
     "after the family house burned. The boat had never touched water, and the curve of the hull held {A} like a "
     "cupped hand. \"Best bed in the world,\" {A} told {B}, who has been complaining about the bunks all week. {B} "
     "didn't complain once for the rest of the evening, which has never happened before."),
    ("*", "", "THE ONE BOAT THEY LAUNCHED",
     "{A} told us tonight about the only boat the yard ever launched, a twelve-foot skiff, a week before the "
     "outbreak reached the city. The whole yard stood on the slip and clapped when it floated, and {A} cried. \"Three "
     "years we worked on that boat,\" {A} told {B}, \"and somebody stole it the next morning.\" {B} laughed so hard "
     "that {B_he} had to put {B_his} bowl down, and then {A} laughed too. I hope whoever took it got somewhere safe."),
]

POOLS["past.grain"] = [
    ("*", "", "DUST IN THE SILOS",
     "{A} told us tonight about living two years in the grain elevator in Everett, where the dust never settled. A "
     "lamp in a silo made a gold cloud of it, and it got into everyone's lungs and hair and into the bread they "
     "baked from the last of the wheat. Half the people there coughed all night, and two of the old ones died of it. "
     "\"We ate the building,\" {A} told {B}, \"and the building ate us back.\" {A} still coughs every morning, and "
     "tonight I finally asked {Medic} to listen to {A_his} chest."),
    ("*", "", "THE TRUCE WITH THE RATS",
     "{A} told us tonight about the rats in the grain elevator, big as cats, and the truce the people there kept "
     "with them: the rats had the east silo, the people had the west, and nobody poisoned anybody. The truce held "
     "for a year. Then Runners got in through the loading doors one night, and {A} only got out by following the "
     "rats down a drain tunnel that came out by the river. {A} told it with a straight face and said {A_he} {A_has} "
     "never killed a rat since. There are rats in our stores right now, and I'm not telling {A} about the traps I "
     "set this afternoon."),
    ("*", "", "SWEEP BEFORE YOU SLEEP",
     "{A} told {B} tonight about the one rule of the old caretaker at the grain elevator: sweep before you sleep. "
     "The dust was so thick that one spark could blow the whole building apart, so every evening forty people swept "
     "the floors together, and {A} said it sounded like waves on a beach. {A} still sweeps around {A_his} bunk every "
     "night, wherever {A_he} {A_is}, and I used to think it was fussiness. I swept round my own bunk tonight to see "
     "what it was like, and found the ration card I lost two weeks ago."),
]

POOLS["past.bunker"] = [
    ("*", "", "THE DATES ON THE CANS",
     "{A} told {B} tonight that the bunker above Snoqualmie had cans stacked to the ceiling, every one dated in "
     "marker and the shelves labelled by year, enough for twenty years. It belonged to a man who let {A}'s family in "
     "on the first night because {A}'s father had once fixed the man's generator. Four months in, the owner came "
     "back from checking the air vent with a bite on the wrist and hid it for a day. {A}'s father found out, put the "
     "owner outside and locked the door, and the family ate the owner's food for three years after that. \"I still "
     "think about whose cans they were,\" {A} said. I don't know what I would have done in the father's place, and I "
     "hope I never find out."),
    ("*", "", "SIX MONTHS",
     "{A} was twelve when the family went down into the bunker, and the father promised it would only be six months. "
     "The electric lights lasted four. After that there were two oil lamps, lit for one hour a day, and every "
     "morning the father counted the cans by touch and scratched the number on the wall. {A} came out at fifteen. "
     "Tonight {A} sat with {A_his} back against our lamp the whole time {A_he} talked, and moved closer when someone "
     "reached to turn it down. We keep the lamps low at night to save oil, and tonight I left the one by {A}'s bunk "
     "burning."),
    ("*", "", "THE KNOCKING ON THE BUNKER DOOR",
     "{A} told {B} and me tonight about the first three days in the bunker, when a child was knocking on the door "
     "from outside. The knocks were small and steady, a few at a time, then a pause, then more. {A}'s father said "
     "nobody was to answer, because there wasn't food for one more and the door could not be opened without letting "
     "the outside in. {A} lay on a bunk with a pillow over {A_his} head for three days, and on the fourth day the "
     "knocking stopped. \"Some things you can't explain,\" {A} said. \"You only carry them.\" {B} put a blanket round "
     "{A}'s shoulders and kept an arm across it. I wanted to say something kind and couldn't find a single word, and "
     "I'm still angry at myself for that."),
]

POOLS["past.orchard"] = [
    ("S", "", "SIX APPLES ON A BURNED TREE",
     "There was one crooked apple tree in the orchard village that the Elder blessed every year, and {A} was the "
     "child who tied the white cloth to its lowest branch. {A} told {B} tonight that {A_he} went back to the burned "
     "orchard two years ago with a fishing crew, and that one tree was still standing among the stumps, black on one "
     "side and in leaf on the other, with six small apples on it. {A_He} picked one, cut it into pieces on the boat "
     "and gave every one of the crew a piece. {B} asked what it tasted like. {A} said sour, and that {A_he} would "
     "give anything for another. If the Elders allow a boat across this week, I want to be in it to fetch the other "
     "five."),
    ("S", "", "BLOSSOM NIGHT",
     "{A} described blossom night in the orchard village to us at the fire, when the apple trees flowered and the "
     "faithful set a lamp at the foot of every trunk. {A_He} {A_was} seven, in a robe far too big, and walked the "
     "rows with a candle lighting them one by one, which took until midnight because there were over two hundred "
     "trees. {A} said it was the nearest thing to the Prophet's light {A_he} {A_has} ever seen. The Wolves burned "
     "the whole orchard less than a year later, and {A} watched it go from a boat. We prayed for the trees tonight "
     "as well as the people, and I don't think the Elders would mind."),
    ("S", "", "FORTY-THREE SEEDS",
     "{A} has been carrying a pouch of apple seeds from the orchard village for six years, and tonight {A_he} showed "
     "them to {B}. When the Wolves came to the mainland shore they cut down every tree in the orchard for firewood, "
     "and {A} watched it from a boat, wrapped in a blanket, too far out to hear the saws. Before the boat left, "
     "{A_his} mother had pushed the pouch into {A_his} hands. There are forty-three seeds in it, and {A} has never "
     "planted one, because if they don't come up there will be nothing left of the orchard at all. {B} counted them "
     "twice on the table and then put them back very carefully. Tomorrow I'm asking the Elders for a corner of the "
     "garden and a few of those seeds, and if {A} says no, I'll let it go."),
]

POOLS["past.kennels"] = [
    ("W", "", "THE WHELPING PEN",
     "{A} has slept in the kennels for the last two nights because one pup in the new litter is too weak to feed, "
     "and tonight {A} told {B} that {A_he} {A_has} done this before. {A_He} grew up in these same kennels under the "
     "stadium and slept more nights in the whelping pen than in a bed, in straw that smelled of milk. The old "
     "handlers let {A_him} hold the weak ones, the pups nobody expected to live, and {A} gave every one of them a "
     "name. None of them made it past a month. {B} gave {A} the rest of {B_his} bread and walked {A_him} back down "
     "to the pen. I've told the sergeant that {A} is off morning drill until that pup either feeds or dies, and the "
     "sergeant can take it up with me."),
    ("W", "", "THE SCENT TIN",
     "{A} was nine when the kennel master first gave {A_him} the scent tin to carry past the pens, a sealed tin with "
     "a rag inside soaked in the blood of a dead Runner, and every dog in the row went wild at once. That is how our "
     "dogs learn the smell of the infected. {A} carried that tin every morning for two years, and told us tonight "
     "that {A_he} still can't eat anything sweet, because the rag smelled sweet. I've been giving {A} my sugar for a "
     "month and never asked why it all went to the kids."),
    ("W", "", "THE RUNT",
     "The runt of the new litter is marked for the knife tomorrow, and tonight {A} told {B} why {A_he} {A_has} been "
     "arguing with the handler about it all week. When {A} was a kid in these kennels, the weakest pup of one litter "
     "was marked the same way, because a dog that can't keep up on patrol gets its handler killed. {A} hid that pup "
     "inside a coat for three weeks and fed it from a rag dipped in milk powder stolen from the mess. The kennel "
     "master found out, looked at the pup for a long time, and gave it to {A}. It grew up slow and small and worked "
     "the gate for eleven years, sniffing every truck that came in. I told the handler tonight that if the runt "
     "costs us anything, I'll answer to Isaac for it myself, and I damn well meant it."),
]

POOLS["past.cannery"] = [
    ("*", "", "THE SHIFT WHISTLE",
     "{A} told {B} tonight that the cannery town ran on a steam whistle on the roof: shift on, shift off, lunch. "
     "After the outbreak the old men kept blowing it every morning to keep the days in order, even though there were "
     "no shifts left. Then one morning it brought the infected in from three streets away, and {A} watched from a "
     "boat as they poured across the dock toward the sound with the old men still inside the building. {A} told it "
     "with {A_his} eyes on the floor and {A_his} hands pressed between {A_his} knees. People here keep asking for a "
     "bell to call us to meals, and after tonight I'm against it."),
    ("*", "", "TINNED SALMON",
     "{A} told {B} tonight that {A_he} ate tinned salmon at nearly every meal for twelve years in the cannery town, "
     "until {A_he} swore {A_he} would never touch it again. Then {A} said, more quietly, that {A_he} would give a "
     "lot to taste it once more, because it was what {A_his} mother made on Fridays, mashed with onion on dry bread. "
     "{B} said there was a tin in our stores. {A} said it wouldn't be the same. I checked the stores after supper, "
     "and there is exactly one tin, and I've told {cook} it belongs to {A}."),
    ("*", "", "THE PAPER LABELS",
     "{A} told {B} tonight that the cannery kept a whole store of paper labels, bright ones with a leaping fish on a "
     "blue background, and that {A} spent long afternoons gluing them onto empty tins so the younger children could "
     "play shop. {A} still has a stack of them in a coat pocket, faded and soft, and passed one round the table. The "
     "fish is printed upside down on every one, because the printer set the plate wrong and nobody ever paid to fix "
     "it. {B} said it looked better that way. I asked {A} if the kids here could have a few for their own shop game, "
     "and {A} counted out ten."),
]

POOLS["past.skagit"] = [
    ("*", "", "PAY OR SWIM",
     "{A} told {B} about the rule at the toll bridge on the Skagit before {A} lived there: pay or swim. The man who "
     "held the bridge then took anything useful, a knife, a blanket, a can of food, and anyone who had nothing went "
     "into the river. {A} was fourteen and had nothing, so {A_he} swam across in boots and a coat, and the current "
     "carried {A_him} a quarter of a mile down before {A_he} reached the far bank. {A_He} lay in the reeds shaking "
     "for an hour, then walked back up to the bridge and asked for work, because the other choice was to keep "
     "walking with nothing. \"That's how I got to live at the bridge, by swimming past it,\" {A} said. I've turned "
     "people away from our gate when there was no food to spare, and I never once asked where they went after."),
    ("*", "", "THE KEEPER'S CHILD",
     "{A} told {B} about the toll keeper's daughter on the Skagit, the friend {A} left behind when {A_he} walked "
     "south. The two of them used to sit on the bridge rail with their legs hanging over the river and spit into the "
     "water to see whose went farther. The keeper's daughter had a laugh like a gate banging, loud and sudden, and "
     "the whole camp turned round every time it went off. When {A} left at sixteen, the friend stayed, because "
     "somebody had to keep the bridge after the keeper. {A} has no idea if the bridge or the friend is still there. "
     "\"I didn't even say goodbye properly, I just walked,\" {A} said. {A} went back to that story three times "
     "tonight, and every time {A_he} stopped at the part where {A_he} walked away."),
    ("*", "", "A LONG WAY ACROSS",
     "{A} crossed the toll bridge on the Skagit at night more than a hundred times, and told {B} tonight that {A_he} "
     "held {A_his} breath in the middle every time. There was a lamp at each end and nothing between, and the "
     "infected living under the bridge hunted by sound. \"It's a long way across when you know what's down there "
     "listening,\" {A} said. I'm putting {A} on the quiet watch tomorrow, because {A_he} {A_has} had more practice "
     "than any of us."),
]

POOLS["past.lodge"] = [
    ("*", "", "A FALSE NAME IN THE GUEST BOOK",
     "The ski lodge kept a guest book at the front desk long after the Outbreak, and {A} told {B} tonight that "
     "everyone who came through still signed it, even people in rags who stayed for one night. {A} signed it at "
     "fourteen with a pencil stub and a false name, because {A} was afraid someone from the last camp would come "
     "looking. It was the only time in years {A} felt like a visitor somewhere instead of a stray. I made a joke "
     "that the only book anyone signs here is the stores list, and {A} didn't laugh. I suspect the name in that book "
     "is the one we've been calling {A_him} by, and I'll ask {A} about it when we're alone."),
    ("*", "", "THE CHAIRLIFT",
     "{A} sat in a rusted chairlift high over the valley at sixteen, and told us tonight that it was the closest "
     "thing to flying a person can do without dying. The old lift still hung above the slope behind the ski lodge, "
     "one chair every thirty feet, and the older children climbed the towers to sit in the chairs and swing their "
     "legs over nothing. {A} went higher than anyone, to the chair above the gorge, and sat there a whole afternoon. "
     "A cable snapped the next year and took two chairs and one boy down into the gorge, and after that the "
     "grown-ups cut the ladders off the towers. {A} told it laughing until that part, and then stopped laughing. "
     "Then {A} asked if we still had the old climbing rope, and I said no, which is a lie, and I'm going to keep "
     "telling it."),
    ("*", "", "NINE IN THE STABLES",
     "{A} talked tonight about the night a horde passed the ski lodge in the Cascades, when {A} was twelve. The "
     "lookout rang the danger bell once, and the forty people inside lay flat on the floor in the dark, with their "
     "hands over the children's mouths, while the infected went past on the road below for most of the night. {A} "
     "could hear them through the log walls, the clicking and the dragging feet. Nine people were sleeping in the "
     "stables that night, too far from the main building to be warned without noise. In the morning the stable doors "
     "were open and the nine were gone, and nobody went to look for them, because the tracks went the same way as "
     "the horde. The grown-ups never spoke of the nine again, not even their names. {A} sleeps nearest the door in "
     "our hall, and I understand now that it isn't for the draught."),
]

POOLS["past.wlfradio"] = [
    ("W", "", "A CHILD COUNTING IN THE STATIC",
     "{A} worked the WLF radio post on Capitol Hill for two years, and told {B} tonight about the night a child's "
     "voice came through the static, counting. It counted from one to forty in a calm, small voice, stopped, and "
     "then started again from one. {A} wrote every number down and tried every frequency near it for the rest of the "
     "shift, but the voice never answered and never came back. The post sergeant said it was probably an old "
     "recording playing on a loop in some dead house. {A} has never believed that, because on the third time through "
     "the child got thirty-two wrong and went back. \"A recording doesn't make mistakes,\" {A} said. I want {A} to be "
     "right so badly that I didn't say what I really think."),
    ("W", "", "TAP, PAUSE",
     "{A} learned the night code at the radio post from an older operator who was killed the next month, and tonight "
     "{A_he} taught it to {B} at the table. It is two taps and a pause, over and over. \"It means I am here, nothing "
     "else, and that's why it's worth knowing,\" {A} said. I made {A} teach it to me as well, and I'm going to use it "
     "on my next watch."),
    ("W", "", "THE GOAT AT FOUR IN THE MORNING",
     "{A} told {B} that the radio post on Capitol Hill had one chair by the window, and whoever sat in it had to "
     "watch the street as well as the dial. On most nights {A} saw nothing but stray dogs and the odd patrol. The "
     "best thing {A} ever saw from that chair was a woman crossing the empty street at four in the morning, leading "
     "a goat on a rope, slow and calm, as if there were no curfew, no Scars and no war. {A} never found out where "
     "the two of them were going, and wrote it in the post log anyway, and the patrol sergeant crossed it out. I'd "
     "give my next ration for a goat, and the quartermaster laughed at me today when I asked for one."),
]

POOLS["past.hermit"] = [
    ("S", "", "THE CABIN ON HOOD CANAL",
     "{A} told {B} tonight that after six years alone in the cabin on Hood Canal, {A_his} voice had nearly stopped "
     "working. When the faithful found {A}, {A} opened {A_his} mouth to answer them and only a croak came out, and "
     "it was a month on the island before {A} could talk without coughing. {A} said the worst part was not the quiet "
     "but losing words: {A} would look at a bucket and not remember what it was called. That is why {A} talks to the "
     "goats every morning, and I am going to stop teasing {A} for it."),
    ("S", "", "THE OLD HERMIT'S GRAVE",
     "{A} told us tonight about burying the old hermit who owned the cabin, in {A}'s first year there. It took three "
     "days with a broken spade, because the ground behind the cabin was all roots and stones, and when it was done "
     "{A} said a prayer from the only book in the cabin, which was not the Prophet's. When the faithful came years "
     "later, {A} was afraid to tell them that. {A} told them anyway, and instead of scolding, they carved the old "
     "man's name into the stone before they left. I did not know the faithful had done that, and I am glad {A} told "
     "us."),
    ("S", "", "THE FIRST WHISTLE",
     "{A} told {B} tonight about the day three of the faithful came along the shore below the cabin, whistling the "
     "long call to each other. {A} had not heard another person make any sound at all for six years, and {A} dropped "
     "to {A_his} knees in the mud and could not get up. They found {A} there crying and laughing, and had to lift "
     "{A} into the boat. \"It was not the Prophet I heard first,\" {A} said. \"It was people.\" I have whistled that "
     "call a thousand times without thinking, and tonight I could not do it without thinking of {A}."),
]
