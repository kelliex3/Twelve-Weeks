"""Wave-2 clan lore text: seven new map-specific raid rows for each of the 20 maps."""
POOLS = {}
MAPRAID = {}

MAPRAID["Forest"] = [
    ("W", "win", "THE LOOKOUT'S THIRD LANDING",
     "From the fire lookout's third landing {A} watched the logging road through a cracked scope and whispered "
     "each patrol into the radio. {B} walked the Scar column's own trail backward and put the dogs on its tail. "
     "By noon the only voice on that hill was ours. {A} climbed down with cramp in both hands and a cold ring "
     "pressed into one cheek from the glass."),
    ("S", "win", "UNDER THE ROOT WALL",
     "Under the root wall the trapper's lean-to still had its bed of cedar boughs, and {B} lay in it with a bow "
     "across the chest while the Wolves' dogs went past. The dogs smelled bear, old and cold, from a hide nailed "
     "to the beam. {A} whistled the all-clear from the hollow cedar by the stump field, one low note. The patrol "
     "never looked back at the roots."),
    ("*", "win", "UNDER THE LOVERS' BENCH",
     "The carved tables of the picnic shelter held initials from before the outbreak, and {A} put a knife into "
     "the middle of a heart to pry a plank loose. Under it lay a coffee tin of fish hooks and a folded map. {B} "
     "read the map by the light of one match, and by dusk we knew where the logging road forked. Nobody had "
     "thought to look under a bench for lovers."),
    ("W", "loss", "THE PAYPHONE AT THE TURNOUT",
     "The gravel turnout with the dead payphone was meant to be our rally point. {B} lifted the receiver out of "
     "habit, and the Runners in the ditch heard the hook click. We fell back down the logging road with the radio "
     "screaming, and {A} counted heads at the cattle gate and came up one short, and counted again."),
    ("S", "loss", "THE CHAIN ON THE CATTLE GATE",
     "The cattle gate at the end of the logging road was chained shut and nobody had a key. {A} put a hammer "
     "through the chain, and the clang went down the valley like a bell. The Wolves were on us before the echo "
     "died. {B} carried the whistle in one hand and the wounded in the other, and could use neither."),
    ("*", "loss", "WARM ASH AT THE OLD CAMPSITE",
     "{B} knelt at the ring of blackened stones at the old campsite and held a palm over the ash. Still faintly "
     "warm. Somebody had slept there last night and left in a hurry. {A} found the bedrolls three trees on, and "
     "the sleepers still in them. We took nothing and left before the forest finished making up its mind."),
    ("W", "", "TWO IN THE HOLLOW CEDAR",
     "There was just room for two in the hollow cedar by the stump field, and {A} and {B} wedged into it with the "
     "radio between their knees, whispering the midnight check-in to the FOB. Something big walked past twice and "
     "breathed on the bark. At first light {B} found a Clicker's plate in the moss and pocketed it for no reason "
     "{B_he} could give."),
]

MAPRAID["Gas Station"] = [
    ("W", "win", "THE PRICE BOARD",
     "{A} climbed to the roof sign and lay along the top of the price board with a rifle across the numbers. Gas "
     "had cost four dollars once, the board said, and it was the last fact up there still holding. {B} drove the "
     "Scars into the lot with a smoke can from the dumpster yard, and {A} took them as they ran from the smoke. "
     "We filled the cans with diesel at dawn."),
    ("S", "win", "THROUGH THE RUBBER BRUSHES",
     "The car wash tunnel was a dark throat of hanging rubber brushes, and {A} led the Wolves into it behind a "
     "rattle of tin cans. {B} waited at the far end with a hammer. The brushes muffled every cry. We came out "
     "into the light with their boots and a hand-drawn map of the Wolves' patrols, and nobody had screamed loud "
     "enough to carry."),
    ("*", "win", "THE TIRE RACK",
     "The tire rack in the back shed was stacked to the rafters, and {B} saw that the stack leaned. {A} cut the "
     "one rope at the bottom, and a wall of rubber came down the aisle like a hill rolling over. Whatever had "
     "been following us went under it. {A} sat on a tire afterward and laughed until {A_he} coughed."),
    ("W", "loss", "SPORES IN THE RESTROOM CORRIDOR",
     "The restroom corridor had swollen doors that would not open, and {B} put a shoulder to the second one "
     "anyway. It gave. The spores came out in a slow grey sheet, and {A} dragged {B} backward by the pack straps "
     "into the lot, both of them coughing into rags while the Scars watched from the roof. We left the radio in "
     "the dirt."),
    ("S", "loss", "THE DOGS BEHIND THE KITCHEN",
     "The dumpster yard behind the kitchen was where the Wolves kept their dogs. {A} smelled them a breath too "
     "late. The whistle went up and nobody answered it, because the only one near enough was {B}, and {B} was "
     "in the pit with a dog on the arm. We pulled out at dusk with our hands empty and our sleeves in strips."),
    ("*", "loss", "A MAP THAT CAME APART",
     "{A} took a dead road map from the rack by the register and unfolded it on the counter, looking for the "
     "route home. The paper came apart along every crease. {B} said we knew the way, and we did, until the road "
     "behind us filled with the dead and the only way left was one nobody had walked. We got home the following "
     "night, by a farm track neither of us could find again."),
    ("S", "", "DIESEL FOR THE LONGHOUSE",
     "The diesel pumps on the truck side still held a little in their hoses, and {B} filled a clay jar from the "
     "nozzle with a cloth over the mouth. {A} stood between the jar and the road with a machete, listening. The "
     "Elders would burn it for light in the longhouse. It smelled like the old days, and {A} was quiet the whole "
     "way back."),
]

MAPRAID["School"] = [
    ("W", "win", "THE ART ROOM WINDOW",
     "The art room still had finger paintings hanging from strings, and {A} walked under them with a rifle up. "
     "Every painting was a house with a sun in the corner. {B} waited at the window for the Scar sniper to lean "
     "out, and when the body fell the whole rack of paper rustled. We took the roof door and the east end that "
     "night."),
    ("S", "win", "BEHIND THE VELVET CURTAIN",
     "{B} hid behind the curtain on the auditorium stage, so old it came apart in dust, while the Wolves filed "
     "into the hall below with a lantern. {A} blew the whistle once from the balcony. They looked up. {B} came "
     "out through the velvet with a machete, and the hall was all echo for a long minute."),
    ("*", "win", "THE SKELETON'S BELL",
     "The cracked skeleton in the science lab hung from its hook by one wire, and {A} tied a bell to its jaw. "
     "Anything that came down the corridor in the night would make it clatter. {B} slept for the first time in "
     "two days. At four the skeleton rang, and we were all awake and standing before the second note."),
    ("W", "loss", "ONE DOOR AND A LOCK",
     "{A} chose the janitor's closet by the pool entrance for the radio post because it had one door and a lock. "
     "It had one door and a lock. We sat inside for three hours with the Scars on the other side, and {B} held "
     "the handle with both hands until the lock gave. The FOB heard nothing from us until midnight."),
    ("S", "loss", "UNDER THE VISITORS' BENCHES",
     "We crossed the football field in a line because the grass had gone to thorn. The Wolves had been waiting "
     "under the visitor bleachers the whole time. {A} saw the boots between the planks, and the whistle {A_he} "
     "blew was one note too late. {B} carried the youngest of us off the field, and the thorns took the rest "
     "of the skin."),
    ("*", "loss", "A WRONG NOTE IN THE MUSIC WING",
     "The boiler room under the music wing was warm, and nobody understood why until {B} put a hand on the "
     "pipes. Something had been feeding the old furnace with desks and chairs, and it was still down there. {A} "
     "took the stairs three at a time. We gave up the whole wing and heard a piano, one wrong note, as the door "
     "closed behind us."),
    ("W", "", "SPINES IN THE LIBRARY",
     "{A} read the spines aloud on the library's second floor under the skylight, while {B} watched the stairs. "
     "Biology. Biology. Poetry. Most of the shelves were bare, where somebody had burned the rest for heat. {B} "
     "slipped one book inside {B_his} jacket without a word. We came away with a crate of medical texts for the "
     "medic and a paperback with no cover."),
]

MAPRAID["Shipyard"] = [
    ("W", "win", "SAILS IN THE NET LOFT",
     "The net loft's rotten sails hung from the rafters in sheets, and {B} lay behind them with a rifle through "
     "a slit. The Scars came in below, looking up at the roof and never at the cloth. {A} cut the lamp. In the "
     "dark the sails moved like a crowd, and the Scars shot at them until they had nothing left to shoot."),
    ("S", "win", "THE LONG TABLE IN THE CANTEEN",
     "{A} dragged the long table in the dockers' canteen across the doorway and turned it on its side, and {B} "
     "stood behind it with a hammer. The Wolves hit the wood and the wood held, the way a table holds when the "
     "whole camp has eaten at it. We went out through the kitchen hatch at dawn with the pots on our backs."),
    ("*", "win", "RED PAINT",
     "The paint locker below the slipway still held a hundred cans, and {B} pried one open to see. Red, bright "
     "as the day it was made. {A} painted a long stripe across the gate in the dark, and by morning every "
     "Runner in the yard was crowded round the wet smell, ignoring us. We walked out past them with the cargo."),
    ("W", "loss", "THE HOSE ON THE JETTY",
     "The fuel jetty's burst hoses lay across the planks like dead snakes. {A} stepped over the first and caught "
     "a boot on the second, and the splash went off across the water like a shot. Every Scar on the north quay "
     "turned. {B} pulled {A} to the end of the pier and over into the black water, and we swam to the quay with "
     "the radio held overhead."),
    ("S", "loss", "THE WINDOW OVER THE GATE",
     "The harbourmaster's office over the gate had a window onto the whole yard, and the Wolves had a sniper "
     "in it. {A} found this out when the crack of the shot rolled across the water and {B}'s hood jumped on {B_his} "
     "head. We lay in the oil-black puddles until dark. Nobody whistled and nobody rose, and we crawled home on "
     "our elbows."),
    ("*", "loss", "INSIDE THE TURBINE",
     "{B} climbed inside a gutted turbine in the engine shop to hide, and the drum rang like a gong when "
     "{B_his} boot touched the casing. The note went out through the whole shop. Runners came in from the dock "
     "side, and we were the ones inside the drum. {A} counted the knocks on the metal, then stopped counting."),
    ("S", "", "THE CAPTAIN'S LOG",
     "On the rusted ferry tied to the north quay, {A} found a captain's log under a cushion, the last entry a "
     "drawing of a child's boat. {B} put it inside {B_his} coat to give to the Elders. The deck still rocked a "
     "little when we stood together, and for a moment it was easy to believe the ferry might leave."),
]

MAPRAID["Resort"] = [
    ("W", "win", "THE MIRROR BEHIND THE BAR",
     "The lobby bar's mirror was one big web of cracks, and {A} stood in front of it so the Scars would see a "
     "dozen of {A_him} coming. {B} came in through the real door behind them. When the mirror finally went, the "
     "whole back bar of bottles went with it, and the fight was over in the noise. {B} poured the one unbroken "
     "bottle into a canteen for the medic."),
    ("S", "win", "UNDER THE PLANKS",
     "{B} took the boathouse at the end of the dock by rowing in from the lake side, a canoe's width below the "
     "planks, with the hammer in {B_his} teeth. The Wolves above never looked down. {A} whistled the three "
     "quiet notes and {B} came up through the boards among them like the tide. The dock was ours before the "
     "sun cleared the pines."),
    ("*", "win", "BLACKBERRIES ON THE GREEN",
     "The putting green had gone to blackberries, and {A} and {B} picked them with black mouths in the lull "
     "between the second wave and the third. They were the first sweet thing in a month. {A} filled a helmet "
     "for the camp, and we carried it home level, like a sleeping child. Nobody ate a single berry on the way."),
    ("W", "loss", "THE BELL ON THE DESK",
     "{B} tapped the concierge desk's dead bell out of nervous habit, and it was not as dead as it looked. One "
     "clear ring through the lobby, and the Scars on the stairs knew exactly where we were. {A} yelled the "
     "retreat into the radio, and we went out through the staff corridor behind the laundry with sheets "
     "tangled round our boots."),
    ("S", "loss", "THE PLUNGE POOL",
     "The spa's cracked plunge pool was full of black water, and {A} knelt to fill a flask. A hand came up from "
     "the bottom and took the flask, and then {A}'s wrist. {B} cut it off at the sleeve. The pool went still. "
     "We left the spa without the water, without the flask and without {A}'s calm, which took a week to come "
     "back."),
    ("*", "loss", "THE NET ON THE TENNIS COURTS",
     "The tennis courts under the sagging net were the only open ground, and we crossed them in a line. "
     "Halfway over, the net moved. Runners had been sleeping in its folds, a dozen of them, wrapped in old "
     "twine. {A} and {B} reached the fence first and held it while the rest of us climbed, and neither let go "
     "until the last boot was over."),
    ("W", "", "THE GOLF CART SHED",
     "In the golf cart shed {A} found six carts with dead batteries and one with a shelf of clean rags in the "
     "back. {B} pushed the best cart down the slope with a Runner clinging to the roof, which is how the cart "
     "ended its career, in the lake. {A} laughed about it on the radio all afternoon, and the FOB took the "
     "laughing for an emergency."),
]

MAPRAID["Seraphite Camp"] = [
    ("W", "win", "OIL IN THE CISTERN",
     "{A} dropped a rag soaked in lamp oil into the cistern under the cedar roof and lit it, and the whole "
     "roof took, shingle by shingle. The Scars came out of the prayer hall in a line, coughing, and {B} was "
     "waiting with the dogs. The Elders had drunk from that water for years. We drank from it that night, and "
     "it tasted of smoke."),
    ("S", "win", "THE ARCHERY LANE",
     "The archery lane behind the shed was ours by right, and {A} walked it with a bow, remembering where the "
     "straw targets had stood. The Wolves who had taken the camp had set up a mark of their own at the end. "
     "{B} put three arrows into it from forty paces, through the board and through the Wolf who had hidden "
     "behind it. The lane was ours again."),
    ("*", "win", "THE HERB TERRACES",
     "The herb terraces above the huts had gone wild, and {B} knelt among the stalks with a knife, cutting "
     "bundles of the grey-leaved one that breaks a fever. {A} watched the huts below. Half the camp's medicine "
     "was growing between the stones, and nobody had thought to burn it. The medic wept over the bundles in "
     "the kitchen."),
    ("W", "loss", "THE SHRINE KICKED OVER",
     "{B} kicked over the shrine of stacked stones in the dark, meaning it as a message. The Scars heard the "
     "stones fall, and then heard nothing, and that was worse. They came out of the longhouse without a "
     "sound. {A} grabbed {B} by the belt, and we ran for the gully with the cold of their silence on our necks."),
    ("S", "loss", "A WOLF UNDER THE SKIFF",
     "We reached the boat landing and found the oars already gone. {A} kicked the nearest overturned skiff in a "
     "rage. Under it lay a Wolf with a radio, whispering our names to the dark. {B} was on the Wolf before "
     "the hand could reach a holster, but by then the whole landing knew. We walked home by the ridge instead "
     "of the water, in single file, without a word."),
    ("S", "loss", "ASH THAT WAS NOT COLD",
     "The cold fire pit in the clearing had been lit and put out, and {A} knelt to feel the ash. Not cold. "
     "{B} said the Prophet would have called it a warning. Shots came out of the cedars from every side "
     "before {A} had finished standing, and we went into the gully in a ragged line with our whistles dead "
     "in our mouths."),
    ("*", "", "THE SLEEPING MATS",
     "The longhouse's sleeping mats lay in two rows, still pressed with the shapes of whoever had slept there. "
     "{A} went along the left row and {B} along the right, turning each mat with a boot to look beneath. "
     "Under the last was a child's wooden whistle, carved with great care and never finished. {B} turned it "
     "in {B_his} fingers a long moment and gave it to the smallest of our camp."),
]

MAPRAID["Houses"] = [
    ("W", "win", "THE CHANDELIER CHAIN",
     "{B} cut the chain of the chandelier in the dining room just as the Scars passed under it. Crystal and "
     "iron came down in a bright crash on four of them, and {A} took the rest from the doorway. The chain "
     "was the only thing in the house still tied tight. The pieces glittered on the table for the rest of "
     "the day."),
    ("S", "win", "PAPER BIRDS",
     "In the nursery the mobile of paper birds turned in the draught from the broken window, and {A} stood "
     "under it with a bow, watching the shadow of the birds on the floor. A shadow too big for a bird crossed "
     "them, and {A} loosed. The Wolf fell through the window onto the crib. {B} took the mobile down and "
     "put it in {B_his} pack, for no reason either of us ever spoke about."),
    ("*", "win", "A BELL ON THE STREET LAMP",
     "{A} tied a bell to the street lamp at the end of the row and ran the cord back along the gutter to the "
     "porch, where {B} lay under the rotted swing. Every pull of the cord sent the infected to the lamp, "
     "and every one that went to the lamp was one not at our heels. We took the whole row a door at a time, "
     "and the bell kept ringing till the cord rotted."),
    ("W", "loss", "THE PADLOCK ON THE SHED",
     "The tool shed behind the vegetable patch had a padlock on the outside, which should have told us. {B} "
     "shot the padlock off, and the dozen that had been locked in came out together. {A} held the gate of "
     "the patch while {B} backed out between the tomato frames, still pulling the trigger. We got out with "
     "half the squad and none of the garden."),
    ("S", "loss", "SOMETHING UNDER THE PORCH",
     "The swing on the porch still moved a little, and {B} stopped to watch it. The board under {B_his} boot "
     "gave with a crack like a branch, and from beneath the porch came a slow clicking. {A} had never moved "
     "faster. We left the house by the veranda roof with a Clicker's hands closing on empty air behind us."),
    ("*", "loss", "THE GARDEN BEHIND THE CURTAINS",
     "The glass door with the faded curtains opened onto the garden, and {A} pulled the curtains aside to "
     "look. The garden looked back. Forty of them stood among the beans in the sun, perfectly still, heads "
     "turned toward the glass. {B} said nothing and let go of the curtain, and we crept out through the "
     "front. None of us walked past that door again."),
    ("W", "", "IVY AS THICK AS A WRIST",
     "The ivy on the back fence was thick as a wrist, and {A} tested it with a boot before sending the squad "
     "up it one at a time. {B} went last, with the radio on {B_his} back, and felt a Scar's arrow thud into "
     "the vines beside {B_his} hand. The fence was our road out and their road in, and we climbed it "
     "faster than we ever climbed anything."),
]

MAPRAID["Hospital"] = [
    ("W", "win", "POWER IN THE BASEMENT",
     "The generator room in the basement had a diesel set with a quarter tank, and {B} spent twenty minutes "
     "bringing it to life with a screwdriver and a curse. When it caught, the whole corridor lit at once. The "
     "Scars on the lower floors came running toward the light, and {A} was waiting at the stairhead with the "
     "dogs."),
    ("S", "win", "THE LAMP OVER THE TABLE",
     "The operating theatre's lamp still hung over the table, a broken sun on a stalk, and {A} waited beneath "
     "it with a machete. The Wolves came in two by two to search the room and found nothing but cloth and a "
     "smell. {B} dropped from the ceiling tiles onto the second pair. The lamp swung for a long time "
     "afterward, and we watched it."),
    ("*", "win", "GOOD LUCK, SIGNED THE LAST CREW",
     "The ambulance bay's van lay nose-down with its back doors open, and {B} climbed into the cab, where the "
     "dash was covered in the tidy handwriting of the last crew. Under the seat lay a satchel of bandages, "
     "still sealed. Nine dressings, twelve syringes, and a note on a prescription pad: GOOD LUCK. We kept "
     "the note."),
    ("W", "loss", "THE CROSS IN THE AISLE",
     "{A} went into the chapel to pray for the first time in ten years and found the cross lying across the "
     "aisle, and under the cross a shape that moved. {B} fired through the pew. The shot rang through the "
     "whole hospital, and every window of the east wing filled with faces. We were on the stairs before the "
     "echo reached the roof."),
    ("S", "loss", "THE FIFTH BED",
     "In the intensive care bay behind the glass, a row of beds still held their sleepers, tubes and wires "
     "attached, and {B} counted them the way the faithful count the lost. The fifth sheet was drawn back and "
     "the bed was empty. {A} found out why with a hand on the glass. We ran, and the whole room clicked "
     "after us."),
    ("S", "loss", "THE COTS IN THEIR ROWS",
     "The maternity ward's cots were still in their rows, small baskets on wheels, and {B} could not walk down "
     "the line. {A} took the front. A sound began at the far end of the room, small as a cricket, and grew "
     "with every step. We turned back in the middle of the ward and left the cots to the clicking."),
    ("*", "", "WHAT THE VENDING MACHINE HELD",
     "The sealed vending machines in the cafeteria still showed their rows of snacks through the glass, bright "
     "wrappers faded to white. {A} broke one with a chair, and a hundred bags rained out onto the floor, grey "
     "and fine as ash. {B} tasted one anyway, made a face, and offered a second to {A}. Neither would say, "
     "afterward, what it tasted of."),
]

MAPRAID["Train Station"] = [
    ("W", "win", "THE SIGNAL BOX",
     "{A} took the signal box above the tracks with a radio and two dogs, and from its dirty windows read "
     "the whole yard like a map. {B} lit a smoke pot behind the far tank wagons. By the time the Scars "
     "realised the smoke was ours, three of the wagons were burning and the radio was calling the fall of "
     "the station."),
    ("S", "win", "A CLOCK STOPPED AT NINE FIFTEEN",
     "The brass clock in the stationmaster's office had stopped at a quarter past nine, and {B} turned the "
     "hands back and forth with a thumb for a reason {B_he} could not name. {A} came in with the news that "
     "the Wolves had gone from the platform, and the clock ticked once, as if it had been listening. We went "
     "out together and nobody mentioned it."),
    ("*", "win", "A THREAD ON THE THIRD STEP",
     "The stairs down to the lower platform were the only way and also the only place a trap could sit, so "
     "{A} tied a thread across the third step and {B} watched from the top. Nothing pulled the thread. We "
     "went down in single file past an umbrella left open on a bench, and {A} cut the thread on the way out "
     "in case it still meant something to someone."),
    ("W", "loss", "BETWEEN THE BOLTED BENCHES",
     "In the waiting room the benches were bolted down in rows, and the rows made a corridor, and the "
     "corridor made a firing lane for the Scars on the platform. {A} pushed {B} flat between two benches as "
     "the first volley came. We lay there a long time with the iron frames ringing like bells above us, "
     "and then crawled out the way we had come."),
    ("S", "loss", "THE KIOSK SHUTTER",
     "The newspaper kiosk had its shutter down, and {B} put an ear to the metal. Breathing. {A} wanted to "
     "leave it and {B} wanted to know, and the argument cost us the quiet. The shutter went up from the "
     "inside with a long shriek and Runners poured out with the noise. We lost the ticket hall and a good "
     "bow, and {B} did not argue again for a week."),
    ("*", "loss", "THE CHILD'S COAT",
     "The lost property room was shelved to the ceiling with umbrellas, scarves, odd gloves and a stuffed "
     "rabbit. {A} found a child's coat with a name tape sewn inside and sat down on the floor with it. {B} "
     "said we had to go. By the time {A} stood up the corridor behind us was full of the dead, and we left "
     "through the window, {A} still holding the coat."),
    ("W", "", "THE SLEEPING CARRIAGE ON THE PLATFORM",
     "The derailed carriage on the platform lay on its side like a sleeping animal, and {A} walked along its "
     "flank with a hand on the metal, listening. Inside, something shifted and sighed. {B} said it was only "
     "the roof, and {A} said that was what the roof would say. We took supplies from the next platform, "
     "radioed the carriage in as clear, and never looked inside."),
]

MAPRAID["Downtown"] = [
    ("W", "win", "THE DOG UNDER THE GRILLE",
     "The pawn shop's grille was half raised, a dark mouth at knee height, and {A} sent the smallest dog in "
     "under it with a line tied to the collar. The dog came back with a dead radio in its teeth and a nose "
     "full of Scar. {B} lobbed two bottles through the gap, and the grille shook with what came out. We kept "
     "the dog and the radio. The radio never spoke."),
    ("S", "win", "GREEN WATER, GREEN BOOTS",
     "The fountain square had gone green all over: water, benches, the stone faces on the rim. {A} and {B} "
     "crossed it on the backs of the benches without touching the ground, and the Wolves, who followed on "
     "foot, found out what the green did to boots. The first dog went in to its chest and stayed. We "
     "whistled once and left the square to its slow work."),
    ("*", "win", "TWO BOTTLES AT THE FOOT OF THE STEPS",
     "On the courthouse steps {A} stood in the open and shouted, because the street was quiet and somebody had "
     "to find out why. Nothing answered. {B} came up beside {A} and shouted too, a full bellow, and the dead "
     "leaned out of every door across the avenue. They funnelled into the stone, where we had set two bottles "
     "at the foot of the steps, and the rest took four minutes."),
    ("W", "loss", "THE LAST LIGHT IN THE TOWER",
     "The office tower's fire stairs went up thirty floors and the Scars were on every one. {A} held the "
     "landing above while {B} held the landing below, and the radio in the middle said nothing at all. We "
     "made it to the street through the lobby, where the glass fell on us in sheets, and the tower's last "
     "light went out in the window above."),
    ("S", "loss", "THE CORD CAME BACK CUT",
     "The sunken subway entrance breathed up cold air and the smell of a wet cellar, and {B} lowered a lantern "
     "down the stairs on a cord. The cord came back cut. Whoever stood down there was patient, and had a "
     "knife. {A} whistled the line back, and out of the dark below something answered, not a whistle, and "
     "not a voice."),
    ("*", "loss", "THE BLOATER IN THE TRAM WIRES",
     "The tram wires still hung over the alley, and a Bloater sat in the middle of it, rooted to the "
     "tarmac. {B} was sure it was dead. {A} threw a stone to prove it, and it was not. We lost the alley and "
     "our whole left flank, and heard the sacs bursting for an hour behind us."),
    ("S", "", "A PAGE FROM THE NEWSSTAND",
     "The newsstand on the corner still had its magazines, swollen and glued by years of damp into single "
     "grey blocks. {B} pried one open with a knife and found a page of a woman laughing in a shop window, a "
     "face from the old days, perfectly clear. {A} told {B} to put it away. {B} put it in {B_his} coat "
     "instead, and has kept it flat ever since."),
]

MAPRAID["Jackson Suburbs"] = [
    ("W", "win", "FIRE IN THE CHURCH HALL",
     "The church hall held the stacked cots of some winter long past, and {A} lay on top of the stack with a "
     "rifle and the whole nave below. The Scars came in stamping snow off their boots, a mannered habit, and "
     "{B} dropped the lamp on them. The cots flared like paper. We held the hall for the night, and the cold "
     "outside took the smoke."),
    ("S", "win", "THE HORSE BELL IN THE YARD",
     "The stable behind the last house still had its hay, and {A} lay buried in it with a bow while {B} hung "
     "a horse bell on a post in the yard. The Wolves came to the bell and found only a post, a rope, and an "
     "arrow each. The hay smelled of summer, and {A} did not want to climb out."),
    ("*", "win", "YARROW IN THE ATTIC",
     "In the attic with the drying herbs, bundles of yarrow and mint still hung from the beams, brittle as "
     "old paper. {B} stood among them and breathed. The medic would want every stalk. {A} watched the "
     "stairs while {B} cut them down one at a time and wrapped them in a shirt, as gently as anything "
     "either of us carried that winter."),
    ("W", "loss", "THE FLARE OVER THE WALL",
     "The gate wall's watchtower was empty, and {A} took the empty tower for luck. A flare went up from the "
     "far end of the wall and the whole snowfield lit pink. We were a dark string of figures on white "
     "ground, and every rifle in the settlement found us. {B} dragged {A} into a drift by the collar, and "
     "we stayed under the snow until the lights went out."),
    ("S", "loss", "BLACK STRIPES ON THE MAILBOXES",
     "The numbers on the mailbox row had been painted over with a single black stripe, and {B} laughed and "
     "said the Wolves were afraid of numbers. {A} saw that the stripe was fresh. Someone in the settlement "
     "had marked every house that held a trap. We sprang three of them with a long pole, and the fourth "
     "sprang us."),
    ("*", "loss", "FOUR AT THE KITCHEN TABLE",
     "{B} scratched a hole in the iced-over kitchen window and put an eye to it. A pot sat on the stove "
     "under a skin of ice, and four Stalkers sat round the table, perfectly still, facing the glass. {A} "
     "pulled {B} away, hard. Neither of us spoke until the house was a black shape behind the drifts."),
    ("W", "", "AERIAL ON THE SWING CHAINS",
     "{A} tied the radio aerial to the frozen swing chains in the playground, the highest metal for a hundred "
     "yards, and {B} watched the road. The signal came in clean for the first time all week. The FOB told "
     "us the hold was a day long. We listened to all of it with bare fingers, which we paid for later."),
]

MAPRAID["Suburbs"] = [
    ("W", "win", "THE OUTLINES ON THE PEGBOARD",
     "The open workshop of the three-car garage had a wall of tools on pegboard, outlined in marker, each "
     "hammer drawn in its own ghost. {A} took the long chisel and the saw and left their outlines empty. "
     "{B} held the garage door with a rifle and watched the Scars go past on the street, one by one, "
     "looking at their own boots."),
    ("S", "win", "THE VAN AT THE END OF THE STREET",
     "The minivan in the cul-de-sac sat on four flat tyres, its sliding door open, a car seat still "
     "strapped inside. {A} would not look at the car seat. {B} climbed onto the roof of the van instead "
     "and watched the road from there. The Wolves came down the street at a run, and {A}'s arrows went into "
     "them one by one, steadily, without a pause."),
    ("*", "win", "A CUP ON THE SILL",
     "{A} stood behind the kitchen's bay window with a cup of nothing in {A_his} hand, as if it were an "
     "ordinary morning, and watched the street. {B} watched the back. The Runners came round the corner in "
     "a drove, and the glass held for the second it needed to hold. Then the crash, and the knife, and the "
     "door. We left the cup on the sill."),
    ("W", "loss", "THE PORCH WENT DOWN",
     "{B} sat down on the back porch beside the broken barbecue to retie a boot, and the porch was an old one. "
     "It went down in a long groan and took {B} and the dog into the crawlspace. The Scars heard the groan "
     "from three yards away. {A} lay on the lawn and fired down through the gap until the dog came up "
     "whining, and {B} came up with a broken wrist."),
    ("S", "loss", "THE CLICK ON THE POOL TABLE",
     "The basement rec room had a pool table with the balls still racked, and {A} could not help scattering "
     "them with a finger. The click went round the room, and something beyond the dark answered it with "
     "the same sound, slow, clicking. {B} was on the stairs before the third click. We spent the night in "
     "the cedar shed and neither of us touched anything round or white again."),
    ("*", "loss", "A TINY PAN",
     "The playroom's plastic kitchen still held its plastic eggs, and {B} lifted a tiny pan off the hob, and "
     "smiled, and the smile was the last sound in the house. The wall behind the toy stove was a mass of "
     "grey fungus, and it opened. We backed out holding our sleeves to our faces, and {B} still had the "
     "tiny pan in hand when we reached the road."),
    ("S", "", "HONEY GONE TO STONE",
     "In the shed behind the cedar fence we found a rack of jars, honey long set to stone, and {B} chipped "
     "one open with a knife. The sweetness was the same as the day it was made. {A} tasted a crumb and shut "
     "{A_his} eyes. The Elders would say a sweet thing in a bad year is a gift of the Prophet, and we "
     "carried the jars home like eggs."),
]

MAPRAID["Bookstore"] = [
    ("W", "win", "A PAPERBACK IN THE AIR",
     "{A} lay along the upstairs gallery with the barrel resting on the iron rail, looking down at the floor "
     "like a stage. {B} walked the Scars onto it from the door with a shout and a thrown book. The "
     "paperback went open in the air, a flutter of white, and every head turned to it. Nobody turned back."),
    ("S", "win", "THE DOOR ON THE ALLEY",
     "The loading door on the alley opened with a long shriek, and {B} swore nobody had ever made a worse "
     "sound. {A} swore the Wolves would come to it. They did, a patient pair, and the door fell on them from "
     "above, a ton of old iron on a rope. We let the rope go slack and went in over the wreck."),
    ("*", "win", "A BOOK ON THE WINDOW SEAT",
     "In the reading nook under the dormer, a quilt lay folded on the window seat with a book open across it, "
     "the page still marked. {B} read the page aloud, in a whisper, to {A}, who kept watch. It was about a "
     "lighthouse. Then {A} took the book, and put the quilt over {B}'s shoulders, and we spent a whole "
     "afternoon holding the room against the rest of the shop."),
    ("W", "loss", "ARROWS BETWEEN THE SPINES",
     "The display window was stacked with faded bestsellers, a wall of old covers, and the Scars on the "
     "street were watching us through the gaps. {A} saw a shadow move between the spines. {B} took the first "
     "arrow in the pack and the second in the book {B_he} had grabbed to cover with. We went out the back "
     "through the staff kitchenette, tripping over the fridge."),
    ("S", "loss", "A LINE OF POETRY",
     "At the back, among the poetry shelves, {A} found a single dry volume and began to read the first line "
     "aloud. It was a mistake. Something clicked in answer at the far end of the aisle. {B} had the "
     "machete half up before {A} had finished the word. We left through the stock room, past the stacked "
     "cartons, with the line still in our ears."),
    ("*", "loss", "THE ROOF DOOR WOULD NOT GIVE",
     "The stairwell to the rooftop was the way out, {A} said, and went up first. The door at the top was "
     "rusted shut, and below us on every step the dead were rising. {B} put a shoulder to the door once, "
     "twice, a third time, and it burst outward onto the roof with half its frame. We lost three packs on "
     "that stair and kept all our heads."),
    ("W", "", "WHAT FELL OUT OF THE FRIDGE",
     "The sagging fridge in the staff kitchenette fell open when {B} touched it, and a grey cascade of what "
     "had once been lunch slid out over our boots. {A} laughed so hard the Scar sentry in the alley heard. "
     "The sentry came to look, and that was the last mistake that sentry made."),
]

MAPRAID["Hillside"] = [
    ("W", "win", "THE GATE HELD",
     "{A} stood at the gate at the foot of the switchback road and held it shut with a chain and a rifle butt "
     "while {B} brought the patrol up through the wild. The infected on the hill came down to the gate in a "
     "drove, and the gate was the only thing in the valley that knew how to say no. The dogs barked until "
     "the last Clicker stopped."),
    ("S", "win", "THE WATER TANK",
     "The water tank behind the chapel had been the Wolves' strongpoint for a week, and {A} climbed its "
     "ladder with a hammer in {A_his} belt. {B} whistled the signal from the pews. The Wolves on the tank ran "
     "down the other ladder, straight into the infected that lived in the garden terraces, and the hill's "
     "own dead did the rest."),
    ("*", "win", "GONE TO THE CHAPEL, BACK SOON",
     "The yellow house's porch had caved in, so the only way up was the broken beam, and {B} walked it with "
     "{B_his} arms out like a child. {A} followed, laughing at {B}'s balance. Upstairs, a bed was made with a "
     "quilt and a note lay on the pillow: GONE TO THE CHAPEL, BACK SOON. We took the quilt and left the note "
     "where it lay."),
    ("W", "loss", "THE GLASS BOX AT THE TOP",
     "The bus shelter at the top of the hill was a glass box, and {B} sat in it for the radio's sake. The "
     "glass lit up with the sun, and the Scars across the valley saw the flash. By the time {A} dragged {B} "
     "out, the shelter was a lattice of arrow holes, and we ran for the hairpins."),
    ("S", "loss", "THE FOURTH STEP",
     "The crumbled stairs down to the lower street had been solid on the way up. {A} stepped on the fourth "
     "step and the whole flight went, slowly, in a long grey pour. {B} caught {A} by the sash with one hand "
     "and the rail with the other. The noise brought every infected on the hill, and we hung there, "
     "listening to it come."),
    ("*", "loss", "THE PIPE WITH THE WHITE THINGS",
     "We used the culvert under the road to cross, and {B} led, crouched, with a lamp in one fist. The lamp "
     "showed rows of pale shapes hanging from the pipe's ribs like cocoons, each with a face. {A} whispered "
     "sorry to them, and the whisper woke the first. We came out the far end running, shedding spores from "
     "our hair."),
    ("S", "", "BACK TO THE DROP",
     "The retaining wall above the road was warm from the sun, and {B} sat on it to eat, back to the drop. "
     "{A} shared the last of the dried fish, and we watched the hillside breathe: a slow movement of grey "
     "in the bramble, a thing turning over in its sleep. \"We will be quiet on the way down,\" {B} said. {A} "
     "said the Prophet knew how to be quiet, and so did we."),
]

MAPRAID["Capitol Hill Shops"] = [
    ("W", "win", "TIN CANS BEHIND THE BINS",
     "The produce bins of the market had gone to black, rows of dried rot, and {A} knelt among them with a "
     "rifle on a crate. The Scars cut across the aisle one by one. {B} had spread a line of tin cans on the "
     "floor behind the bins, and the first boot went through them. The sound brought the rest, and we dealt "
     "with each as it came."),
    ("S", "win", "THE THIRD DRYER",
     "All the dryers of the laundromat stood open, round dark mouths in a row, and {B} slid into the third "
     "with a knife and pulled the door to. The Wolves came down the rows looking for a shape, not a drum. {A} "
     "blew the whistle once, soft, from the doorway, and the dryer door swung wide on the nearest throat."),
    ("*", "win", "THE BED WAS MADE",
     "The flat above the bank had a tilted bookcase, and {A} put a shoulder to it and found a door behind. A "
     "second flat, whole and clean, with a made bed and a kettle still on the stove. {B} stood in the "
     "doorway for a while. We stayed there three nights, and never learned who had made the bed, and left it "
     "as we found it."),
    ("W", "loss", "THE LEATHER CHAIR",
     "{B} sat in the bank manager's leather chair because it was the only soft thing in the building. The "
     "chair sank with a long wheeze, and a cloud of spores came out of its stuffing. {A} hauled {B} up and "
     "out through the glass, and the Scars outside took the pair of us in the street, coughing, eyes "
     "streaming, with no way to aim."),
    ("S", "loss", "THE PERCH OVER THE LOADING DOCK",
     "The upper floor of the market over the loading dock was where the Wolves had set their sniper's perch. "
     "{A} saw the glint too late. The shot boomed across the dock and the whole line dropped flat into the "
     "dirt. We crawled for the alley with our faces in the gutter, and {B} counted the whistles that did "
     "not answer."),
    ("*", "loss", "A RING IN THE DRAWER",
     "The cash register in the donut shop had its drawer open, and {A} put a hand in out of habit and came "
     "out with a wedding ring. {B} took it, looked at it, put it back. The two of us stood a moment too long "
     "over a drawer of somebody's old savings, and the shop's front glass went in. We left by the back, "
     "empty-handed, with the ring in {A}'s pocket after all."),
    ("W", "", "THIRTEEN CARS ON THE KERB",
     "{A} checked the parked cars along the kerb one by one, tapping each window with a knuckle for what "
     "might be inside. Eleven cars, eleven silences, and in the twelfth a hand against the glass that did "
     "not move. {B} said leave it. We took the radio from the dash of the thirteenth and left the twelfth "
     "alone."),
]

MAPRAID["Convention Center"] = [
    ("W", "win", "A BADGE FOR THE DOG",
     "{A} took the registration desks with the lanyard trays and turned them over for a barricade, a long low "
     "wall of name badges and plastic. {B} stood behind it with a rifle and the Scars came across the hall in "
     "good order, which was their mistake. The lanyards flew. When it was over we pinned a badge on the "
     "dog that said STAFF."),
    ("S", "win", "THE MAZE OF STALLS",
     "The toppled stalls of the exhibition hall made a maze, and {A} knew every turn of it from the first "
     "visit. {B} led the Wolves in by the long way, and {A} waited at the short. The first Wolf round the "
     "corner met a hammer. The second saw the first, and turned, and met {B}. We left the stalls as we "
     "found them, minus a few."),
    ("*", "win", "SYRUP TO THE WRIST",
     "At the food court we lifted the shutters one at a time, and behind the fourth lay a long counter of "
     "cans, sealed and perfect. {B} read the labels aloud like poetry: peaches, corn, beans, more peaches. "
     "{A} kept watch on the escalator and said nothing until {B} offered the first tin. The two of us ate in "
     "the dark with our fingers, and the syrup ran to the wrist."),
    ("W", "loss", "THE GREEN ROOM WATER",
     "The speakers' green room had a couch, a mirror and a bowl of bottled water, and {A} was drinking "
     "before {B} could say not to. The bottles had been opened. Something that had once been a person came "
     "out of the closet at the sound, a Stalker with a lanyard still round its neck, and we left the "
     "water, the couch and {A}'s boot."),
    ("S", "loss", "THE WRITING ON THE RED WALL",
     "At the red corrugated wall with the faded plate, {B} stopped to read the writing, and the Wolves read "
     "{B} from the roof. A flat crack split the air and {A} felt the wall hum against {A_his} shoulder. We "
     "went down the street in the cover of the concrete planters, hunched like old people, and left the "
     "writing unread."),
    ("*", "loss", "THE SIGNS TURNED TOGETHER",
     "The dark hall with the yellow hanging signs led to a quiet that went on too long. {A} walked with a "
     "hand on the wall, {B} with a hand on {A}. The signs turned slowly, all together, in a draught that "
     "came from no door. Then the draught stopped, and in the long silence the clicking began, one, then "
     "ten, then more. We walked back the way we had come, quietly, and the hall let us."),
    ("S", "", "A RING OF VINES",
     "On the roof garden under the cracked dome, the planters had gone wild: tall pale stalks, a lattice of "
     "vines against the glass. {A} lay down among them and shut {A_his} eyes. {B} sat beside {A} and wove a "
     "small ring of vines for the shrine, the way the old ones did on the island, and we stayed until the "
     "light went."),
]

MAPRAID["Overpass"] = [
    ("W", "win", "THE EAR AT THE TOWER",
     "In the radio tower garage {B} found a spool of copper and a set of aerials, and for the first time in a "
     "month the FOB heard us clear. {A} guarded the door with a rifle and the dogs, and the Scars pushed "
     "twice at the gate and thought better of it. The garage was ours by morning, and we gave it a name: "
     "the Ear."),
    ("S", "win", "STAKES BEHIND THE VAN",
     "A whistle had been painted on the concrete pillar in white paint, tall as a person, by some hand years "
     "ago. {A} put a palm on it and said a quiet word. The Wolves came up the lower road expecting a trap in "
     "the old Seraphite style, and we gave them one: a line of sharpened stakes on the shoulder, hidden by "
     "the burnt-out van."),
    ("*", "win", "THE SIGN CAME DOWN",
     "The road sign hung by one bolt over the lane, and {A} stood below it and called the Runners in. {B} "
     "cut the last bolt from the overpass rail and the sign came down like a blade. It took four of them "
     "cleanly and a fifth by the shoulder. The sign had said EXIT ELEVEN once. Now it said nothing, and we "
     "drove the rest back down the road under its shadow."),
    ("W", "loss", "THE HORSE FENCE CRACKED",
     "The horse fence at the west end was an old wooden thing, and {A} climbed it without testing it. It "
     "cracked. A Scar patrol on the ridge heard the crack, and we ran for the underpass with arrows behind "
     "us, no cover for two hundred yards. {B} hit one of the archers at the end, and the whole patrol went "
     "to ground."),
    ("S", "loss", "THE AERIAL ON THE ROOF",
     "The gas station under the elevated deck was where the Wolves kept watch on the road, and {B} crept up "
     "to the pump island on all fours. {A} saw the radio aerial move on the roof and screamed the whistle. "
     "The first shot came as the whistle ended. {B} rolled under a rusted car, and we got three of the line "
     "out by the ditch, and not the fourth."),
    ("*", "loss", "THE FAMILY IN THE VAN",
     "{B} looked into the burnt-out van on the shoulder and found a family, small and black, still sitting in "
     "their seats. {A} turned {B} away and took the lead. The road beyond was full of Runners, drawn by the "
     "smell of the char, and we ran the whole mile to the pillars in a ragged file, not speaking, each one of "
     "us still seeing the seats."),
    ("W", "", "A MENU ON THE AWNING",
     "The striped awning of the taco restaurant had faded to the colours of an old flag, and {A} stood under it "
     "and read the menu board aloud, which was a mistake because {B} was starving. Eleven kinds of taco. "
     "Behind the counter we found a jar of chillies, hard as pebbles, and the FOB cook ground them into "
     "the soup for a week."),
]

MAPRAID["Chase"] = [
    ("W", "win", "THE CAR ON THE GARAGE ROOF",
     "{A} found a car on the garage roof with all its doors open and the keys in the dash, and a tank that "
     "still coughed when {A} turned the key. {B} cut the rope across the ramp, and we took the first fast "
     "ride in a year, down the spiral with Scars shouting at the wheel arches. The car died by the water, "
     "as it should, and we walked home."),
    ("S", "win", "THE RAILING OF NAMES",
     "The harbour railing was hung with a thousand padlocks, each with a pair of names scratched into it, "
     "and {B} ran a hand along them as we crept past. Behind the railing the Wolves lay on the water side. "
     "{A} cut the post-chain loose and swung a whole section of the railing out on its hinge like a gate. "
     "The Wolves went into the harbour. The names stayed."),
    ("*", "win", "THE GREEN LAUNCH",
     "The pier's gangway was chained at the foot, and {A} took the chain off with a hacksaw in the time it "
     "takes to drink a cup of water. {B} stood behind with a rope and watched the terminal doors. The boat "
     "at the end of the pier was a launch, small and green, and we took it and its cans of fuel and pushed "
     "off with the dead lining the quay behind us, silent as a congregation."),
    ("W", "loss", "ASH IN THE HAND",
     "The stairwell's banister was burnt to a black stick, and {B} grabbed it on the way down. It came away "
     "in a handful of ash. {B} fell two flights into the wreck of the ticket kiosk, and {A} had to leave the "
     "radio on the landing to get {B} up. The Scars found the radio in an hour and used it to tell the FOB "
     "we were dead."),
    ("S", "loss", "HANDS UNDER THE WATER",
     "The sunken street's knee-deep water covered everything, and {A} waded it with a lantern held high. "
     "Under the surface a line of hands drifted, reaching for {A}'s boots. {B} dragged {A} out by the belt "
     "and whistled the retreat, and half the line was already running by the time the whistle ended. We "
     "found dry ground, shaking, and felt each other's ankles for bites."),
    ("S", "loss", "POSTCARDS ON THE FLOOR",
     "The gift shop's postcards lay in a drift on the floor, a thousand sunny coasts, and {B} knelt among them "
     "to find one with a ship. {A} grabbed {B}'s collar when the bell over the door rang. The Wolves had "
     "come in behind us. We left through the stock room, trailing postcards like a wake."),
    ("*", "", "ONE TO ANYWHERE",
     "The ticket kiosk by the terminal doors had a clerk's stool and a cup of pens, and {A} sat on the stool "
     "and took a ticket from the dispenser. \"One to anywhere,\" {A} said. {B} laughed and took the pens. "
     "They would last a season of the camp's records, and {A} kept the ticket, a long strip of paper with a "
     "number, as a charm."),
]

MAPRAID["Supermarket"] = [
    ("W", "win", "THE FOUNTAIN LIP",
     "{A} stood on the lip of the frozen fountain in the courtyard to see over the drifts, and {B} handed "
     "up the rifle. The Scars were crossing the white in a ragged line, small and dark, and the snow took "
     "every sound. {A} took the front of the line and {B} the back, and the quiet of the courtyard closed "
     "over them like a lid."),
    ("S", "win", "A SHOP WAITING FOR A CUSTOMER",
     "The checkout lanes with the dead belts made twelve narrow corridors, and {B} walked the Wolves down the "
     "last one with a lantern held back. {A} stood at the end of the lane with a hammer and a patience "
     "that took the whole afternoon. When the last Wolf fell on the belt it moved, a single jerk, as if the "
     "shop had been waiting for a customer."),
    ("*", "win", "THE HINGE CRIED LIKE A GULL",
     "The pharmacy counter at the back was untouched, because the door had a steel plate and nobody had "
     "wanted to try it. {A} wanted to. {B} held the lamp while {A} worked the plate with a bar, and the "
     "hinge cried like a gull. Behind it, orderly, shelves of white bottles: antibiotics, painkillers, a "
     "box of syringes. We left with every bottle and the lamp."),
    ("W", "loss", "A HANDPRINT IN THE FROST",
     "In the cold aisle the frosted freezers hummed no more, but one of them had a handprint in the frost, "
     "fresh. {B} wiped the glass with a sleeve and looked into a face. The lid burst open on the Scar "
     "inside, and {A} fired at the bundle before it had finished unfolding, and the noise filled the shop. "
     "We left over the checkouts at a dead run."),
    ("S", "loss", "ICE ON THE OFFICE STAIRS",
     "The manager's office stood over the shop floor on stilts, and {A} climbed the stairs to look down on "
     "the whole shop. The stairs were iced. {A} slipped, and the crash of the hammer on the rail was the "
     "loudest thing the shop had heard in a generation. The Wolves came up the stairs, and {B} held the "
     "top with a machete until a bleeding shoulder forced the retreat."),
    ("*", "loss", "THE CAR PARK TOOK A BOOT",
     "We crossed the car park under the drifts in single file, in each other's footsteps, so that a stranger would "
     "have counted one. {A} stepped wrong, and the snow gave. A hundred bodies lay under it, frozen, and one of them "
     "was not. {B} cut {A} free of the grip with a knife and a word, and we left the car park with {A_his} boot "
     "still down there."),
    ("W", "", "THE AERIAL IN THE CART",
     "The cart corral at the entrance held a nest of carts rusted into one block. {B} jammed the radio "
     "aerial into a cart's handle and tuned. {A} kept the door. A voice from Jackson's own band came "
     "through the static, a plain voice reading the watch rota, and we listened to it for an hour as if it "
     "were music."),
]

MAPRAID["Financial Plaza"] = [
    ("W", "win", "BEHIND THE SECURITY DESK",
     "The monitors on the lobby security desk were dead screens, but {A} sat behind them anyway and read the "
     "dust like a map: where the guards' elbows had rested, where a cup had stood. {B} walked the Scars "
     "through the marble hall in a long loop, and {A} took them from behind the desk, one at a time, with the "
     "cold exactness of someone who had always wanted that chair."),
    ("S", "win", "THE STRIPED UMBRELLA",
     "The coffee cart on the plaza still had its striped umbrella, and {B} sat beneath it with a bow as if "
     "waiting for a customer. The Wolves took the cart for the only shelter on the plaza. {A} whistled, and "
     "the umbrella made a pretty target for the first of them. We took the plaza by evening and left the "
     "cart upright."),
    ("*", "win", "THE TABLE FORTY FEET LONG",
     "The executive floor had a table forty feet long, and a hundred chairs round it, and every chair had "
     "been turned to face the door. {A} walked the length of it with a hand trailing on the wood. {B} sat "
     "in the top chair, only for a moment. Then the elevator shaft sighed, and the room was full of the dead, "
     "and we used the whole length of the table as our hill."),
    ("W", "loss", "NINE FEET AT THE EXCHANGE",
     "The loading dock behind the exchange was a long concrete lip with a drop, and {B} jumped it without "
     "looking. The drop was nine feet, and the Scars waited at the bottom. {A} came down on top of {B}, and we "
     "fought on our backs in the oil. We got out through the drain with the radio smashed and {B}'s knee "
     "swelling."),
    ("S", "loss", "THE LAMP WAS A LURE",
     "The stairwell was lit by a single working lamp, and {A} went up toward it as toward a hearth. {B} saw the "
     "wire first, a bright line across the tread. By then the Wolves' bell was ringing three floors down, "
     "and we spent the night on the tenth landing with the lamp's hum for company."),
    ("*", "loss", "THE HIGH CHAIR IN THE ARCADE",
     "{B} sat down in the high chair of the shoeshine stand in the arcade, just to see, and the footrests "
     "clanked. Under the glass roof the clank came back doubled, then tripled, and the dead began to come "
     "in through the far end. {A} hauled {B} from the chair, and we left through the shop fronts, over a "
     "crush of glass, dropping the lanterns."),
    ("S", "", "THE TUNNEL AND THE TALLY MARKS",
     "The fire stairs down to the tunnel smelled of river and rust, and {A} went first with the lantern "
     "wrapped in a sleeve. At the bottom, a long brick tunnel, black water on the floor, and the old marks "
     "of Hunters on the wall: tally strokes, and a drawing of a hanged figure. {B} said a prayer in the dark "
     "for them, and the tunnel took it. We came out two blocks away, unseen."),
]
