"""Wave-2 clan lore text: seven new map-specific raid rows for each of the 20 maps."""
POOLS = {}
MAPRAID = {}

MAPRAID["Forest"] = [
    ("W", "win", "THE LOOKOUT'S THIRD LANDING",
     "From the fire lookout's third landing {A} watched the logging road through a cracked scope and whispered each "
     "patrol into the radio. {B} walked the Scar column's own trail backward and put the dogs on its tail. By noon "
     "the only voice left on that hill was ours. {A} climbed down with cramp in both hands and a cold ring pressed "
     "into one cheek from the glass. Isaac was pleased and said so, which is rare enough that I wrote it down. I "
     "made {A} eat before sleeping."),
    ("S", "win", "UNDER THE ROOT WALL",
     "{B} lay in the trapper's lean-to under the root wall on a bed of cedar boughs, a bow across the chest, while "
     "the Wolves' dogs went past. The dogs smelled bear, old and cold, from a hide nailed to the beam, and nothing "
     "of ours. {A} whistled the all-clear from the hollow cedar by the stump field, one low note. The patrol never "
     "looked back at the roots. Her Light looks after the quiet ones."),
    ("*", "win", "UNDER THE LOVERS' BENCH",
     "The tables of the picnic shelter are covered in initials from before the outbreak, and {A} put a knife into "
     "the middle of a carved heart to pry a plank loose. Under it was a coffee tin of fish hooks and a folded map. "
     "{B} read the map by the light of one match, and by dusk we knew where the logging road forks. Nobody ever "
     "thinks to look under a bench for lovers. A patrol goes to the fork tomorrow."),
    ("W", "loss", "THE PAYPHONE AT THE TURNOUT",
     "The gravel turnout with the dead payphone was meant to be our rally point. {B} lifted the receiver out of "
     "habit, and the Runners in the ditch heard the hook click. They fell back down the logging road with the radio "
     "screaming, and at the cattle gate {A} counted heads, came up one short, and counted again. New rally point "
     "tomorrow. Not the payphone."),
    ("S", "loss", "THE CHAIN ON THE CATTLE GATE",
     "The cattle gate at the end of the logging road was chained shut and nobody had a key. {A} put a hammer through "
     "the chain and the clang went down the valley like a bell. The Wolves were on them before the echo died. {B} "
     "carried the whistle in one hand and a wounded one on the other arm, and could use neither. I told {A} the gate "
     "was Her Light's business and not a hammer's, and {A} agreed far too fast."),
    ("*", "loss", "WARM ASH AT THE CAMPSITE",
     "{B} knelt at the ring of blackened stones at the old campsite and held a palm over the ash. Still faintly "
     "warm. Somebody slept there last night and left in a hurry. {A} found the bedrolls three trees on, with the "
     "sleepers still in them. They took nothing and got out before the woods made up their mind. Damn campsite. I've "
     "told them to write the place down and never go near it again."),
    ("W", "", "TWO IN THE HOLLOW CEDAR",
     "Radio log, stump field: {A} and {B} wedged into the hollow cedar, room for two and no more, with the set "
     "between their knees, whispering the midnight check-in to the FOB. Something big walked past twice and breathed "
     "on the bark. At first light {B} found a Clicker's plate in the moss and pocketed it for no reason {B_he} could "
     "give. Probably the same reason I keep the old ration tags."),
]

MAPRAID["Gas Station"] = [
    ("W", "win", "THE PRICE BOARD",
     "{A} climbed to the roof sign and lay along the top of the price board with a rifle across the numbers. The "
     "board says gas cost four dollars once, the last fact up there still holding. {B} drove the Scars into the lot "
     "with a smoke can from the dumpster yard, and {A} took them as they ran from the smoke. By dawn the diesel cans "
     "were full, and the generator gets the first of it. It's the cleanest job we've had this week and the line has "
     "been bragging about it all evening. Fine. Let them."),
    ("S", "win", "THROUGH THE RUBBER BRUSHES",
     "{A} led the Wolves into the car wash tunnel behind a rattle of tin cans, a dark throat of hanging rubber "
     "brushes, while {B} waited at the far end with a hammer. The brushes muffled every cry. The pair came out into "
     "the light with the Wolves' boots and a hand-drawn map of the Wolves' patrols, and nobody had screamed loud "
     "enough to carry. We'll copy the map tonight. The Elders will want to see where the patrols walk, and I think "
     "they'll be surprised how few there are."),
    ("*", "win", "THE TIRE RACK",
     "The stack of tires in the back shed leaned, and {B} saw it. {A} cut the one rope at the bottom and a wall of "
     "rubber rolled down the aisle, and whatever was following them went under it. {A} sat on a tire afterwards and "
     "laughed until {A_he} coughed."),
    ("W", "loss", "SPORES IN THE RESTROOM CORRIDOR",
     "The restroom corridor at the gas station has swollen doors that won't open, and {B} put a shoulder to the "
     "second one anyway. It gave. The spores came out in a slow grey sheet, and {A} dragged {B} backward by the pack "
     "straps into the lot, the two of them coughing into rags while the Scars watched from the roof. The radio "
     "stayed in the dirt. That is a radio lost for a door. The QM has already asked who signs for it, and I told "
     "{B}, so {B} had better have a story. Boil the rags, then burn them."),
    ("S", "loss", "THE DOGS BEHIND THE KITCHEN",
     "The dumpster yard behind the kitchen is where the Wolves keep their dogs. {A} smelled them a breath too late. "
     "The whistle went up and nobody answered it, because the only one near enough was {B}, and {B} was in the pit "
     "with a dog on {B_his} arm. They pulled out at dusk with empty hands and sleeves in strips. Someone should "
     "count those dogs before anyone goes back."),
    ("*", "loss", "A MAP THAT CAME APART",
     "{A} took a dead road map from the rack by the register and unfolded it on the counter to look for the route "
     "home, and the paper came apart along every crease. {B} said they knew the way, and they did, until the road "
     "behind them filled with the dead and the only way left was one nobody had walked. They got home the following "
     "night by a farm track neither of them can find again. I'm glad I wasn't the one reading the map. There's a "
     "blank sheet by the door for anyone who remembers that track. Draw what you can."),
    ("S", "", "DIESEL FOR THE LONGHOUSE",
     "{B} filled a clay jar from the hoses on the truck side of the diesel pumps, with a cloth over the mouth, while "
     "{A} stood between the jar and the road with a machete, listening. The Elders will burn it for light in the "
     "longhouse. It smelled like the old days, and {A} was quiet the whole way home."),
]

MAPRAID["School"] = [
    ("W", "win", "THE ART ROOM WINDOW",
     "Art room: finger paintings still hung on strings, every one a house with a sun in the corner. {A} walked under "
     "them with the rifle up. {B} waited at the window for the Scar sniper to lean out, and when the body fell the "
     "whole rack of paper rustled. We took the roof door and the east end that night. {A} wants to keep one "
     "painting. I said no. Then I said yes. It's a drawing of a green house under a yellow sun. We hung it in the "
     "mess hut. It hasn't lowered the morale one bit."),
    ("S", "win", "THE AUDITORIUM CURTAIN",
     "{B} hid behind the curtain on the auditorium stage, so old it came apart in dust, while the Wolves filed into "
     "the hall below with a lantern. {A} blew the whistle once from the balcony and they all looked up. {B} came out "
     "through the velvet with a machete and the hall was nothing but echo for a long minute. Her Light kept us."),
    ("*", "win", "A BELL ON THE SKELETON",
     "{A} tied a bell to the jaw of the cracked skeleton in the science lab, so anything coming down the corridor at "
     "night would set it clattering. {B} slept for the first time in two days. At four the skeleton rang and we were "
     "all awake and standing before the second note. It works. {B} says {B_he} won't sleep near it again, which is "
     "{B}'s problem."),
    ("W", "loss", "ONE DOOR AND A LOCK",
     "{A} picked the janitor's closet by the pool entrance for the radio post because it had one door and a lock. "
     "Well, it had one door and a lock. We sat inside for three hours with the Scars on the other side, and {B} held "
     "the handle with both hands until the lock gave. The FOB heard nothing from us until midnight. Next time we "
     "pick a room with two doors."),
    ("S", "loss", "WHISTLE ONE NOTE LATE",
     "We crossed the football field in a line because the grass had gone to thorn, and the Wolves were under the "
     "visitor bleachers the whole time. {A} saw boots between the planks and blew the whistle one note too late. {B} "
     "carried the youngest of us off the field, and the thorns took skin off the rest of us. We lost the field. I "
     "want the whistle drill done every morning until it's one note early. I'm also holding back the youngest's "
     "share of the next ration until that one stops shaking, then doubling it. Those thorns will take weeks to "
     "clear."),
    ("*", "loss", "THE WRONG NOTE IN THE MUSIC WING",
     "Nobody understood why the boiler room under the music wing was warm until {B} put a hand on the pipes. "
     "Something has been feeding that furnace with desks and chairs, and it's still down there. {A} took the stairs "
     "three at a time. We gave up the entire music wing and heard a piano play one wrong note as the door shut "
     "behind us. I'm putting a line of chalk across the corridor. Nobody crosses it. {B} wants to go back down for a "
     "look at that furnace and I said over my dead body. We wrote the time down. Whatever it is eats a lot of "
     "furniture."),
    ("W", "", "SPINES IN THE LIBRARY",
     "{A} read the spines aloud on the library's second floor, under the skylight, while {B} watched the stairs. "
     "Biology. Biology. Poetry. Most of the shelves are bare, somebody burned the rest for heat. {B} put one book "
     "inside {B_his} jacket without a word. We came away with a crate of medical texts for the medic and a paperback "
     "with no cover. The medic's thrilled. The paperback is going round the dorm. I read the paperback myself last "
     "night. Page one is missing and so is the end, but the middle is a sad story about a lighthouse keeper and I'm "
     "glad of it."),
]

MAPRAID["Shipyard"] = [
    ("W", "win", "SAILS IN THE NET LOFT",
     "{B} lay behind the rotten sails in the net loft with a rifle through a slit. The Scars came in below, looking "
     "up at the roof and never at the cloth. {A} cut the lamp. In the dark the sails moved like a crowd, and the "
     "Scars shot at them until there was nothing left to shoot. Free ammo count: theirs."),
    ("S", "win", "THE CANTEEN TABLE",
     "{A} dragged the long table in the dockers' canteen across the doorway and tipped it on its side, and {B} stood "
     "behind it with a hammer. The Wolves hit the wood and the wood held, as a table holds when the whole camp has "
     "eaten at it. We went out through the kitchen hatch at dawn with the pots on our backs. Pots are worth keeping, "
     "I've decided."),
    ("*", "win", "RED PAINT",
     "The paint locker below the slipway still had a hundred cans, so {B} pried one open to see. Red, bright as the "
     "day it was made. {A} painted a long stripe across the gate in the dark, and by morning every Runner in the "
     "yard was crowded round the wet smell and ignoring us. We walked out past them with the cargo. I don't "
     "understand it. I'll use it."),
    ("W", "loss", "THE HOSE ON THE JETTY",
     "The burst hoses on the fuel jetty look like dead snakes. {A} stepped over the first one and caught a boot in "
     "the second, and the splash went across the water like a shot. Every Scar on the north quay turned. {B} pulled "
     "{A} to the end of the pier and over into the black water, and we swam to the quay with the radio held over our "
     "heads. It still works. Barely. I want a rope on every jetty before the next trip and a second radio bag, so "
     "the thing doesn't swim again. {A} says sorry about the hose. Nobody blames {A_him}, and I told {A_him} that "
     "twice."),
    ("S", "loss", "SNIPER IN THE HARBOURMASTER'S WINDOW",
     "The Wolves have a sniper in the harbourmaster's window over the gate. {A} found out when the crack of the shot "
     "rolled over the water and {B}'s hood jumped on {B_his} head. We lay in black puddles until dark. No whistles, "
     "nobody stood up, and we crawled home on our elbows. I'd say Her Light was watching, because the sniper was "
     "bad."),
    ("*", "loss", "INSIDE THE TURBINE",
     "{B} climbed inside a gutted turbine in the engine shop to hide, and the drum rang like a gong when {B_his} "
     "boot touched the casing. The note went out through the whole shop. Runners came in from the dock side and we "
     "were the ones inside the drum. {A} counted the knocks on the metal, then stopped counting. We got out through "
     "the bottom. Not pretty."),
    ("S", "", "THE CAPTAIN'S LOG",
     "On the rusted ferry tied to the north quay, {A} found a captain's log under a cushion. The last entry is a "
     "drawing of a child's boat. {B} put it inside {B_his} coat to give to the Elders. The deck still rocked a "
     "little when we stood together and for a moment I thought the ferry might leave. It won't, and neither will we."),
]

MAPRAID["Resort"] = [
    ("W", "win", "THE MIRROR BEHIND THE BAR",
     "The mirror behind the lobby bar is one big web of cracks, and {A} stood in front of it so the Scars would see "
     "a dozen of {A_him} coming. {B} came in through the real door behind them. When the mirror finally went, the "
     "whole back bar of bottles went with it, and the fight was over in the noise. {B} poured the one unbroken "
     "bottle into a canteen for the medic. Good day. The medic will make a cough syrup of it, or so I'm told. The "
     "rest of us would rather drink it. I've put {A}'s mirror trick in the notes for the next crew."),
    ("S", "win", "UNDER THE PLANKS",
     "{B} took the boathouse at the end of the dock by rowing in from the lake side, a canoe's width under the "
     "planks, with a hammer in {B_his} teeth. The Wolves above never looked down. {A} whistled the three quiet notes "
     "and {B} came up through the boards among them like the tide. The dock was ours before the sun cleared the "
     "pines. Her Light was kind to us."),
    ("*", "win", "BLACKBERRIES, NOT ONE EATEN",
     "On the putting green the grass has gone to blackberries. {A} and {B} picked them in the gap between the second "
     "wave and the third, mouths black. First sweet thing in a month. {A} filled a helmet for the camp and the two "
     "of them carried it home dead level. Nobody ate a single berry on the way, which I'd have bet against. It was "
     "gone by morning."),
    ("W", "loss", "THE DESK BELL",
     "{B} tapped the dead bell on the concierge desk out of nervous habit, and it wasn't as dead as it looked. One "
     "clear ring through the lobby and the Scars on the stairs knew exactly where we were. {A} yelled the retreat "
     "into the radio and we went out through the staff corridor behind the laundry with sheets tangled round our "
     "boots. Everyone's alive. We lost the lobby. I can't tell you how embarrassing it was to run through a laundry "
     "with a sheet on one boot. {B} won't live this down."),
    ("S", "loss", "A HAND IN THE PLUNGE POOL",
     "{A} knelt at the cracked plunge pool of the spa to fill a flask, and a hand came up from the black water and "
     "took the flask, then {A}'s wrist. {B} cut it off at the sleeve and the pool went still. We left the spa with "
     "no water, no flask and no calm in {A}, which took a week to come back. No more spa. The well is good enough."),
    ("*", "loss", "THE NET ON THE TENNIS COURTS",
     "We crossed the tennis courts in a line because it was the only open ground. Halfway over, the net moved. "
     "Runners had been sleeping in its folds, a dozen of them, wrapped in old twine. {A} and {B} reached the fence "
     "first and held it while the rest of us climbed, and neither let go until the last boot was over. Both of them "
     "will hear about it at dinner, in a good way. I'd have bet one of us went under that net. Counted heads at the "
     "dock three times to make sure of it, and we're all here."),
    ("W", "", "THE CART IN THE LAKE",
     "{A} found six golf carts with dead batteries in the shed and one with a shelf of clean rags in the back. {B} "
     "pushed the best one down the slope with a Runner clinging to the roof and the cart ended its career in the "
     "lake. {A} laughed about it on the radio all afternoon and the FOB took the laughing for an emergency. Isaac "
     "was not amused. I was."),
]

MAPRAID["Seraphite Camp"] = [
    ("W", "win", "OIL IN THE CISTERN",
     "{A} dropped a rag soaked in lamp oil into the cistern under the cedar roof and lit it, and the whole roof "
     "took, shingle by shingle. The Scars came out of the prayer hall in a line, coughing, and {B} was waiting with "
     "the dogs. The Elders drank from that water for years. We drank from it tonight and it tasted of smoke. I'd do "
     "it again, but the water won't be the same. Some of the Elders will call it sacrilege. I call it a fine night's "
     "work. There's a smell on the camp I'll be a long time getting out of my coat, but we're still here and the "
     "Scars are not."),
    ("S", "win", "THE ARCHERY LANE IS OURS",
     "We took back the archery lane behind the shed. {A} walked it with a bow, remembering where the straw targets "
     "used to stand. The Wolves who held the camp had set a target of their own at the far end, and {B} put three "
     "arrows into it from forty paces, through the board and through the Wolf hiding behind it. The lane is ours "
     "again. Her Light willing, the rest of the camp follows. I'd forgotten what a good draw sounds like. Three "
     "weeks of Wolf fire in that lane and we've had nothing but whistles back. Tonight I heard the strings sing "
     "again and half the camp came out to listen."),
    ("*", "win", "MEDICINE ON THE HERB TERRACES",
     "The herb terraces above the huts have gone wild. {B} knelt among the stalks with a knife and cut bundles of "
     "the grey-leaved one that breaks a fever, while {A} watched the huts below. Half the camp's medicine is growing "
     "between those stones and nobody thought to burn it. The medic cried over the bundles in the kitchen and then "
     "asked for more. We go back on Thursday. The grey-leaved kind is the one nobody told us was there, so thank {B} "
     "for knowing a weed on sight. We need to stop burning things and start picking them."),
    ("W", "loss", "THE SHRINE KICKED OVER",
     "Bad idea in the dark. {B} kicked over the shrine of stacked stones, meaning it as a message. The Scars heard "
     "the stones fall, then heard nothing, and that was worse. They came out of the longhouse without making a "
     "sound. {A} grabbed {B} by the belt and we ran for the gully with their silence on our necks. We got out. {B} "
     "has been told what I think."),
    ("S", "loss", "A WOLF UNDER THE SKIFF",
     "We got to the boat landing and the oars were gone. {A} kicked the nearest overturned skiff in a rage. There "
     "was a Wolf under it with a radio, whispering our names to the dark. {B} was on the Wolf before the hand "
     "reached a holster, but by then the whole landing knew. We walked home by the ridge instead of the water. A "
     "hard walk, and no one spoke. I think the Wolves have been counting us for weeks. The other thing is the radio. "
     "It was a good one. Tomorrow we ask the Elders what to do about the landing, because I can't stand the idea of "
     "them owning the water too."),
    ("S", "loss", "THE ASH WAS WARM",
     "{A} knelt at the cold fire pit in the clearing and felt the ash. Not cold. {B} said the Prophet would have "
     "called it a warning. Shots came out of the cedars from every side before {A} had finished standing, and we "
     "went into the gully in a ragged line with our whistles dead in our mouths. We lost the clearing. I say we "
     "listen to the ash next time."),
    ("*", "", "THE SLEEPING MATS",
     "In the longhouse, the sleeping mats still lie in two rows, pressed with the shapes of whoever slept there. {A} "
     "took the left row and {B} the right, turning each mat with a boot. Under the last one was a child's wooden "
     "whistle, carved with great care and never finished. {B} turned it over in {B_his} fingers a long moment, then "
     "gave it to the smallest of us. Something for the child to have. I'd say a child was meant to finish that "
     "whistle and didn't, and I think that is why it hurt more than anything else in that house. We kept the two "
     "rows of mats as they were."),
]

MAPRAID["Houses"] = [
    ("W", "win", "CHANDELIER DOWN ON FOUR",
     "{B} cut the chain on the dining room chandelier just as the Scars walked under it. Crystal and iron came down "
     "on four of them and {A} dealt with the rest from the doorway. It was the only thing in that house still tied "
     "up tight, and it paid us back. The glass is still on the table if anyone wants to sweep it."),
    ("S", "win", "PAPER BIRDS",
     "In the nursery the mobile of paper birds turned in the draught from the broken window, and {A} stood under it "
     "with a bow, watching the shadows of the birds on the floor. A shadow too big for a bird crossed them, and {A} "
     "loosed. The Wolf fell through the window onto the crib. {B} took the mobile down and put it in {B_his} pack "
     "for no reason either of them will explain. I haven't pushed. The little ones have it over their mats now and "
     "they like the birds."),
    ("*", "win", "BELL ON THE STREET LAMP",
     "{A} tied a bell to the street lamp at the end of the row and ran the cord back along the gutter to the porch, "
     "where {B} lay under the rotted swing. Every pull sent the infected toward the lamp, which is where we wanted "
     "them, away from us. We cleared the whole row one door at a time. The cord rotted through in the end but the "
     "plan was good and I'll be stealing it. Nobody was hurt and nobody was left behind, which is how I like to "
     "write it. {B} is already looking at street lamps in the next row."),
    ("W", "loss", "THE PADLOCK ON THE SHED",
     "The tool shed behind the vegetable patch had a padlock on the outside, which should have told us something. "
     "{B} shot the padlock off and the dozen that had been locked in came out together. {A} held the gate of the "
     "patch while {B} backed out between the tomato frames, still pulling the trigger. The squad came out at half "
     "strength and with none of the garden. Somebody locked those things in there, and I want to know who. It wasn't "
     "us. Isaac has asked the same question."),
    ("S", "loss", "SOMETHING UNDER THE PORCH",
     "The swing on the porch still moved a little, and {B} stopped to watch it, and the board under {B_his} boot "
     "gave with a crack like a branch. From beneath the porch came a slow clicking. {A} had never moved faster. They "
     "left the house by the veranda roof with a Clicker's hands closing on empty air behind them. I've told {B} that "
     "a swing is no business of ours, and {B} knows it."),
    ("*", "loss", "THE GARDEN DOOR AT THE HOUSES",
     "We came out of the Houses with nothing, and it was down to a curtain. {A} pulled back the faded curtains on "
     "the glass door at the back to check the garden. Forty of the infected were standing in the bean rows in full "
     "sun, not moving, every head turned to the glass. {B} let the curtain go without a word and we crept out the "
     "front way. Nobody goes near that door again. I'll say it at the meeting so it's on record. I asked around and "
     "nobody remembers what was behind that door before today. Two of us still can't eat beans, and I'm not "
     "laughing."),
    ("W", "", "THE IVY ON THE BACK FENCE",
     "The ivy on the back fence at the Houses is as thick as a wrist. {A} tried it with a boot, then sent the squad "
     "up one at a time. {B} went last with the radio on {B_his} back, and a Scar's arrow thudded into the vines a "
     "hand's width from {B_his} fingers. That fence is our road out and their road in. Somebody ought to cut it back "
     "before they work that out. We climbed faster than I've ever seen anyone climb. I counted the squad twice at "
     "the bottom and it took three tries to get the number right, my hands were shaking so hard."),
]

MAPRAID["Hospital"] = [
    ("W", "win", "POWER IN THE BASEMENT",
     "{B} spent twenty minutes bringing the diesel set in the basement generator room back to life, with a "
     "screwdriver and a curse, on a quarter tank. When it caught, the whole corridor lit at once. The Scars on the "
     "lower floors came running toward the light, and {A} was waiting at the stairhead with the dogs. Whoever fuels "
     "that set gets first pick at the QM, and that's not a joke."),
    ("S", "win", "THE LAMP OVER THE TABLE",
     "The lamp over the table in the operating theatre still hangs there, a broken sun on a stalk, and {A} waited "
     "beneath it with a machete. The Wolves came in two by two to search the room and found nothing but cloth and a "
     "smell. {B} dropped from the ceiling tiles onto the second pair. The lamp swung for a long time afterward."),
    ("*", "win", "GOOD LUCK, SIGNED THE LAST CREW",
     "The ambulance in the bay lies nose-down with its back doors open, and {B} climbed into the cab, where the dash "
     "is covered in the tidy handwriting of the last crew. Under the seat was a satchel of bandages, still sealed. "
     "Nine dressings, twelve syringes, and a note on a prescription pad: GOOD LUCK. We kept the note. It's pinned "
     "over the medical shelf now, and whoever wrote it, thank you, wherever you ended up. {B} came home in a better "
     "mood than I've seen in weeks."),
    ("W", "loss", "THE CROSS IN THE AISLE",
     "{A} went into the chapel to pray for the first time in ten years and found the cross lying across the aisle, "
     "and under the cross a shape that moved. {B} fired through the pew. The shot rang through the whole hospital, "
     "and every window of the east wing filled with faces. They were on the stairs before the echo reached the roof. "
     "I don't blame {B}. I blame whoever sent two people into a chapel with a rifle and no plan, and that was me, as "
     "it happens. Next time I send three."),
    ("S", "loss", "THE FIFTH BED",
     "In the intensive care bay, behind the glass, a row of beds still holds its sleepers, tubes and wires attached, "
     "and {B} counted them the way the faithful count the lost. The fifth sheet was drawn back and the bed was "
     "empty. {A} found out why with a hand on the glass. They ran, and the whole room clicked after them. I want the "
     "Elders to forbid that wing for good. I'll ask them tomorrow. I don't think anyone will argue."),
    ("S", "loss", "THE COTS IN THEIR ROWS",
     "The cots in the maternity ward are still in their rows, small baskets on wheels, and {B} could not walk down "
     "the line. {A} took the front. A sound began at the far end of the room, small as a cricket, and grew with "
     "every step. They turned back in the middle of the ward and left the cots to the clicking. {B} is ashamed. I "
     "told {B_him} there's no shame in not being able to walk past that, and I wouldn't have managed it either. The "
     "maternity wing is off limits from tomorrow."),
    ("*", "", "WHAT THE VENDING MACHINE HELD",
     "The sealed vending machines in the cafeteria still show their rows of snacks through the glass, the bright "
     "wrappers faded to white. {A} broke one with a chair and a hundred bags rained out onto the floor, grey and "
     "fine as ash. {B} tasted one anyway, made a face and offered a second to {A}. Neither will say what it tasted "
     "of. I asked. I got two shrugs."),
]

MAPRAID["Train Station"] = [
    ("W", "win", "CALLING THE FALL OF THE STATION",
     "Train Station, a win. {A} took the signal box above the tracks with a radio and two dogs and read the whole "
     "yard like a map from its dirty windows. {B} lit a smoke pot behind the far tank wagons. By the time the Scars "
     "worked out the smoke was ours, three wagons were burning and the radio was calling the fall of the station. "
     "Best day's work I've heard of this month."),
    ("S", "win", "A CLOCK STOPPED AT NINE FIFTEEN",
     "The brass clock in the stationmaster's office had stopped at a quarter past nine, and {B} stood turning the "
     "hands back and forth with a thumb for a reason {B_he} could not name. {A} came in with news that the Wolves "
     "had left the platform, and the clock ticked once, as if it had been listening. We went out together and nobody "
     "mentioned it. We hold the station, thanks be to Her Light. I asked {B} later why the clock mattered so much. "
     "{B} said it didn't, and then wound it, and set it right, and left it running."),
    ("*", "win", "A THREAD ON THE THIRD STEP",
     "The stairs to the lower platform at the Train Station are the only way down and also the only place a trap "
     "could sit. So {A} tied a thread across the third step and {B} watched from the top. Nothing pulled it. We went "
     "down single file, past an umbrella left open on a bench, and {A} cut the thread on the way out in case it "
     "still meant something to someone. Win, no trouble. I think it did mean something to someone. It's the kind of "
     "thing I'd never have thought to do, and I mean to teach it to the next team. Thread on the third step, and "
     "nobody in a hurry."),
    ("W", "loss", "BETWEEN THE BOLTED BENCHES",
     "The benches in the Train Station waiting room are bolted down in rows, and the rows make a corridor, and the "
     "corridor makes a firing lane for the Scars out on the platform. {A} pushed {B} flat between two benches as the "
     "first volley came in. We lay there for a long time with the iron frames ringing like bells above us, then "
     "crawled out the way we'd come. A loss, but nobody hit. I'm told {B} owes {A} a drink. I'm putting in for "
     "sandbags on the waiting room side, and a corridor of benches is going on the avoid list."),
    ("S", "loss", "THE KIOSK SHUTTER",
     "The kiosk at the Train Station had its shutter down, and {B} put an ear to the metal. Breathing. {A} wanted to "
     "leave it and {B} wanted to know, and the argument cost us the quiet. The shutter went up from the inside with "
     "a long shriek and Runners poured out. We lost the ticket hall and a good bow. {B} did not argue again for a "
     "week, and I thanked the Prophet for that much."),
    ("*", "loss", "THE CHILD'S COAT",
     "Lost property room, Train Station. Shelves to the ceiling with umbrellas, mufflers, odd gloves and a stuffed "
     "rabbit. {A} found a child's coat with a name tape sewn inside it and sat down on the floor with it. {B} said "
     "we had to go. By the time {A} stood up, the corridor behind us was full of the dead, and we left through the "
     "window with {A} still holding the coat. We lost the room. {A} kept the coat. I am not going to take it away. I "
     "won't blame {A}. A coat that size means a child, and a child means somebody sewed that name in with careful "
     "hands. {B} can't say {B_he} would have done any different."),
    ("W", "", "THE SLEEPING CARRIAGE",
     "The derailed carriage on the platform at the Train Station lay on its side like a sleeping animal, and {A} "
     "walked along its flank with a hand on the metal, listening. Inside, something shifted and sighed. {B} said it "
     "was only the roof. {A} said that was exactly what a roof would say. We took supplies from the next platform "
     "and radioed the carriage in as clear, and never looked inside. I put it in the log as clear. Maybe I shouldn't "
     "have. If that carriage is what I think it is, we'll hear about it before the week is out, and it's my name in "
     "the log."),
]

MAPRAID["Downtown"] = [
    ("W", "win", "THE DOG UNDER THE GRILLE",
     "{A} sent our smallest dog in under the pawn shop's half-raised grille with a line tied to the collar. It came "
     "back with a dead radio in its teeth and a nose full of Scar. {B} lobbed two bottles through the gap, and the "
     "grille shook with what came out. We kept the dog and the radio. The dog is a hero. The radio has never said a "
     "word and I don't expect it to."),
    ("S", "win", "GREEN WATER, GREEN BOOTS",
     "The fountain square has gone green all over: water, benches, the stone faces on the rim. {A} and {B} crossed "
     "it on the backs of the benches without once touching the ground. The Wolves followed on foot and found out "
     "what the green does to boots. The first dog went in to its chest and stayed there. They whistled once and left "
     "the square to its slow work, and not a drop of it got on ours."),
    ("*", "win", "SHOUTING ON THE COURTHOUSE STEPS",
     "The street was too quiet, so {A} stood in the open on the courthouse steps and shouted, because somebody had "
     "to find out why. Nothing answered. {B} came up beside {A} and shouted too, a full bellow, and the dead leaned "
     "out of every door across the avenue. They funnelled onto the stone, where two bottles were set at the foot of "
     "the steps, and the rest took four minutes. It is the dumbest plan I've ever heard and I'd use it again."),
    ("W", "loss", "THIRTY FLOORS OF SCARS",
     "We lost the office tower tonight. The Scars were on every one of the thirty floors of the fire stairs. {A} "
     "held the landing above and {B} held the landing below, with the radio in between saying nothing at all. They "
     "fought down to the lobby and out through it while the glass fell in sheets, and the tower's last light went "
     "out in the window above them. Isaac will want to know why the radio was dead."),
    ("S", "loss", "THE CORD CAME BACK CUT",
     "{B} lowered a lantern on a cord down the sunken subway stairs, and the cord came back cut. Whoever is down "
     "there is patient and has a knife. {A} whistled the line back and out of the dark below something answered. Not "
     "a whistle, and not a voice. I'm saying it now so it's said: nobody goes down there again."),
    ("*", "loss", "A DEAD BLOATER THAT WASN'T",
     "A Bloater was sitting in the middle of the tram wire alley, rooted to the tarmac. {B} was sure it was dead. "
     "{A} threw a stone to prove it, and it was not. We lost the alley and the whole left flank, and those who got "
     "out say they heard the sacs bursting for an hour behind them. Nobody throws a stone to prove anything again."),
    ("S", "", "A PAGE FROM THE NEWSSTAND",
     "The newsstand on the corner still has its magazines, swollen by years of damp into single grey blocks. {B} "
     "pried one open with a knife and found a page with a woman laughing in a shop window, a face from the old days, "
     "perfectly clear. {A} told {B} to put it away. {B} put it in {B_his} coat instead and has kept it flat ever "
     "since. Both of them are a little right, and I'm not going to say which."),
]

MAPRAID["Jackson Suburbs"] = [
    ("W", "win", "WE BURNED THE CHURCH HALL",
     "We held the church hall tonight. {A} took the top of the stack of cots with a rifle and the whole nave below. "
     "The Scars came in stamping the snow off their boots, a polite habit, and {B} dropped the lamp on them. Cots go "
     "up like paper. The cold outside carried the smoke off. We lost a bench we could have burned for warmth, that's "
     "the only complaint."),
    ("S", "win", "THE HORSE BELL",
     "{A} lay buried in the hay of the stable behind the last house with a bow, and {B} hung a horse bell on a post "
     "in the yard. The Wolves came to the bell and found a post, a rope and an arrow each. The hay smelled of summer "
     "and {A} didn't want to climb out. I didn't blame {A_him}. We'll use the bell again."),
    ("*", "win", "YARROW FROM THE ATTIC",
     "Cut every stalk of yarrow and mint out of the attic with the drying herbs. Bundles still hanging from the "
     "beams, brittle as old paper. {B} stood among them and breathed in, and the medic will want all of it. {A} "
     "watched the stairs while {B} cut them down one at a time and wrapped them in a shirt. We carried that bundle "
     "home more carefully than anything else this winter. It's the first real medicine we've had since autumn. The "
     "medic is already drying half of it above the stove and has told us to leave the rest alone until spring."),
    ("W", "loss", "FLARE OVER THE GATE WALL",
     "Stupid and lucky. The watchtower on the gate wall was empty and {A} took that for a good sign. Then a flare "
     "went up from the far end of the wall and the whole snowfield went pink, and we were a dark line of figures on "
     "white ground with every rifle in the settlement on us. {B} dragged {A} into a drift by the collar and we "
     "stayed under the snow until the lights went out. Never again calling an empty tower lucky. We were three hours "
     "in the drift. Fingers are fine, pride isn't. Next patrol checks the tower before anyone calls anything lucky, "
     "and that's an order from me, not Isaac."),
    ("S", "loss", "BLACK STRIPES ON THE MAILBOXES",
     "Someone painted a black stripe over the numbers on every mailbox in the row. {B} laughed and said the Wolves "
     "were scared of numbers. {A} said the paint was fresh. Someone in that settlement had marked every house that "
     "held a trap. We sprang three with a long pole. The fourth sprang us. We pulled out hurt and a lot wiser. {A} "
     "was right and {B} knows it."),
    ("*", "loss", "FOUR AT THE KITCHEN TABLE",
     "{B} scratched a hole in the iced-over kitchen window and looked in. A pot on the stove under a skin of ice, "
     "four Stalkers sitting round the table, perfectly still, all facing the glass. {A} pulled {B} away, hard. "
     "Nobody spoke until the house was a black shape behind the drifts. We left it. Four's too many and I won't be "
     "sending anyone in."),
    ("W", "", "AERIAL ON THE SWING CHAINS",
     "{A} tied the radio aerial to the frozen swing chains in the playground, which is the highest metal for a "
     "hundred yards, and {B} watched the road. The signal came in clean for the first time all week. The FOB told us "
     "the hold is a day long. We took the whole call with bare fingers and I've got two I may lose. Worth it, "
     "probably."),
]

MAPRAID["Suburbs"] = [
    ("W", "win", "THE OUTLINES ON THE PEGBOARD",
     "The three-car garage workshop has a wall of tools on pegboard, each one outlined in marker, every hammer drawn "
     "in its own ghost. {A} took the long chisel and the saw and left their outlines empty. {B} held the garage door "
     "with a rifle and watched the Scars go past on the street one by one, looking at their own boots. We left a "
     "note on the board: we'll be back. They'll leave the pegboard alone. No one takes anything from a wall like "
     "that without feeling watched. We've got our two tools and I'm putting the chisel to work today."),
    ("S", "win", "THE CAR SEAT IN THE VAN",
     "The minivan at the end of the cul-de-sac sat on four flat tyres, side door open, a car seat still strapped "
     "inside. {A} wouldn't look at the car seat. {B} climbed onto the roof of the van instead and watched the road "
     "from there. The Wolves came down the street at a run and {A}'s arrows went into them one at a time, steady, no "
     "pause. May Her Light keep {A}."),
    ("*", "win", "A CUP ON THE SILL",
     "{A} stood behind the kitchen's bay window with a cup of nothing in {A_his} hand, as if it were an ordinary "
     "morning, and watched the street. {B} watched the back. The Runners came round the corner in a drove and the "
     "glass held for the second it needed to. Then the crash, the knife, the door. We left the cup on the sill."),
    ("W", "loss", "THE PORCH WENT DOWN",
     "{B} sat on the back porch by the broken barbecue to retie a boot, and the porch turned out to be old. It went "
     "down in one long groan and took {B} and the dog into the crawlspace. The Scars heard that groan from three "
     "yards away. {A} lay flat on the lawn and fired down through the gap until the dog came up whining and {B} came "
     "up with a broken wrist. We held, barely. The dog is limping, the wrist is set and {B} won't be quiet about it. "
     "I've never been so happy to hear someone complain."),
    ("S", "loss", "POOL TABLE ANSWERED BACK",
     "Bad raid on the Suburbs. {A} found a pool table in a basement rec room, balls still racked, and scattered them "
     "with one finger just to hear the click. Something in the dark clicked back. Slow, and more than once. {B} was "
     "up the stairs before the third one. We spent the night in the cedar shed and nobody has touched anything round "
     "or white since. The Elders will say it was a Clicker and nothing more. Maybe so. A dead house deserves its "
     "quiet, and {A} should have left it alone."),
    ("*", "loss", "A TINY PAN",
     "The plastic kitchen in the playroom still held its plastic eggs. {B} picked up a tiny pan off the hob and "
     "smiled, and that smile was the last sound in the house. The wall behind the toy stove was a mass of grey "
     "fungus, and it opened. We backed out with sleeves over our faces. {B} still had the pan in hand at the road. I "
     "told {B} to keep it."),
    ("S", "", "HONEY GONE TO STONE",
     "In the shed behind the cedar fence we found a rack of jars, the honey long set to stone. {B} chipped one open "
     "with a knife. The sweetness was the same as the day it was made. {A} tasted a crumb and shut {A_his} eyes. The "
     "Elders will say a sweet thing in a bad year is a gift of the Prophet. We carried the jars home like eggs."),
]

MAPRAID["Bookstore"] = [
    ("W", "win", "A PAPERBACK IN THE AIR",
     "{A} lay along the upstairs gallery at the Bookstore with the barrel resting on the iron rail, looking down at "
     "the floor like a stage. {B} walked the Scars onto it from the door with a shout and a thrown book. The "
     "paperback went open in the air, a flutter of white, and every head turned to it. Nobody turned back. It was a "
     "good trick and I want to use it again."),
    ("S", "win", "THE DOOR THAT SHRIEKED",
     "The Bookstore alley door opened with a shriek. {B} swore nobody ever made a worse noise, and {A} swore the "
     "Wolves would come. They did, a pair, and the iron door fell on them off a rope. We went in over the wreck."),
    ("*", "win", "A BOOK ON THE WINDOW SEAT",
     "In the Bookstore's reading nook under the dormer there was a quilt folded on the window seat with a book open "
     "across it, the page still marked. {B} read the page aloud, in a whisper, to {A}, who was on watch. It was "
     "about a lighthouse. Then {A} took the book and put the quilt over {B}'s shoulders, and the two of them held "
     "that room against the rest of the shop for a whole afternoon. They came back rested, which I resent. I'm "
     "sending the same two next week, with a second quilt, and I'd like a report on the lighthouse."),
    ("W", "loss", "ARROWS BETWEEN THE SPINES",
     "The Bookstore window was stacked with faded bestsellers, a wall of old covers, and the Scars on the street "
     "were watching us through the gaps. {A} saw a shadow move between the spines. {B} took the first arrow in the "
     "pack and the second in the book {B_he} had grabbed for cover. We went out the back through the staff "
     "kitchenette and tripped over the fridge on the way. Nobody died. {B} has been told that a paperback is not "
     "armour. The Bookstore is not going on the safe list. I'll mark it tonight and nobody is to argue."),
    ("S", "loss", "A LINE OF POETRY",
     "At the back of the Bookstore among the poetry shelves, {A} found one dry volume and began reading the first "
     "line aloud. That was a mistake. Something clicked in answer at the far end of the aisle, and {B} had the "
     "machete half up before {A} finished the word. We went out through the stock room past the stacked cartons with "
     "the line still in our ears. I'll need to speak to {A} about reading out loud on a raid. That's two raids in a "
     "row where somebody read aloud. No more reading on the line. I'll put it on the board."),
    ("*", "loss", "THE ROOF DOOR WOULD NOT GIVE",
     "The stairwell to the Bookstore roof was supposed to be the way out, {A} said, and went up first. The door at "
     "the top was rusted shut and below us on every step the dead were rising. {B} put a shoulder to the door once, "
     "twice, a third time, and it burst out onto the roof with half the frame. We lost three packs on the stair and "
     "kept our heads. I'll take that trade every time."),
    ("W", "", "WHAT FELL OUT OF THE FRIDGE",
     "The fridge in the Bookstore's staff kitchenette fell open when {B} touched it and a grey avalanche of what "
     "used to be lunch slid out over our boots. {A} laughed so hard that the Scar sentry in the alley heard. The "
     "sentry came to look, and that was the last mistake that sentry made. Nobody has been able to get the smell out "
     "of {B}'s boots. I'm putting them on {B}'s rota for the latrine."),
]

MAPRAID["Hillside"] = [
    ("W", "win", "THE GATE HELD",
     "{A} held the gate at the foot of the switchback road shut with a chain and a rifle butt while {B} brought the "
     "patrol up through the wild. The infected on the hill came down to the gate in a drove, and the gate was the "
     "only thing in the valley that knew how to say no. The dogs barked until the last Clicker stopped. The post at "
     "that gate will need a new chain by tomorrow."),
    ("S", "win", "THE WATER TANK",
     "The Wolves had held the water tank behind the chapel as their strongpoint for a week. {A} climbed its ladder "
     "with a hammer in {A_his} belt and {B} whistled the signal from the pews. The Wolves on the tank ran down the "
     "other ladder, straight into the infected that live in the garden terraces, and the hill's own dead did the "
     "rest. Nobody of ours was touched."),
    ("*", "win", "GONE TO THE CHAPEL, BACK SOON",
     "The porch of the yellow house had caved in, so the only way up was along the broken beam, and {B} walked it "
     "with {B_his} arms out like a child. {A} followed, laughing at {B}'s balance. Upstairs a bed was made with a "
     "quilt, and on the pillow lay a note: GONE TO THE CHAPEL, BACK SOON. They took the quilt and left the note "
     "where it lay. I am warm under that quilt tonight and trying not to think about it."),
    ("W", "loss", "THE GLASS BOX AT THE TOP",
     "{B} sat in the glass bus shelter at the top of the hill for the radio's sake. The glass lit up in the sun and "
     "the Scars across the valley saw the flash. By the time {A} dragged {B} out, the shelter was a lattice of arrow "
     "holes, and they ran for the hairpins. Damn fool place to put a radio."),
    ("S", "loss", "THE FOURTH STEP",
     "The crumbled stairs down to the lower street were solid on the way up. {A} stepped on the fourth step and the "
     "whole flight went, slowly, in a long grey pour. {B} caught {A} by the sash with one hand and the rail with the "
     "other. The noise brought every infected on the hill, and they hung there, listening to it come. I don't know "
     "how they got down. They did. Her Light, I suppose, and a good sash."),
    ("*", "loss", "THE PIPE WITH THE WHITE THINGS",
     "The party used the culvert under the road to cross, and {B} led, crouched, with a lamp in one fist. The lamp "
     "showed rows of pale shapes hanging from the ribs of the pipe like cocoons, each with a face. {A} whispered "
     "sorry to them, and the whisper woke the first. They came out the far end running, shedding spores from their "
     "hair. Anyone who went through that pipe bathes and burns the clothes before coming into the camp. Someone "
     "needs to chalk a warning on that culvert. I mean it."),
    ("S", "", "BACK TO THE DROP",
     "{B} sat on the retaining wall above the road to eat, back to the drop, and {A} shared the last of the dried "
     "fish. They watched the hillside breathe: a slow movement of grey in the bramble, something turning over in its "
     "sleep. \"We will be quiet on the way down,\" said {B}. {A} said the Prophet knew how to be quiet, and so did we. "
     "I'm telling it as {A} told it to me. I asked how much fish was left. Not much."),
]

MAPRAID["Capitol Hill Shops"] = [
    ("W", "win", "TIN CANS BEHIND THE BINS",
     "The produce bins in the Capitol Hill market had turned to black rows of dried rot, and {A} knelt among them "
     "with a rifle on a crate. The Scars cut across the aisle one by one. {B} had laid a line of tin cans on the "
     "floor behind the bins, and the first boot went through them. The noise brought the rest, and the party dealt "
     "with each as it came. Cheapest defence we have. I want more cans."),
    ("S", "win", "THE THIRD DRYER",
     "Every dryer in the Capitol Hill laundromat stood open, a row of round dark mouths, and {B} slid into the third "
     "with a knife and pulled the door shut. The Wolves came down the row looking for a shape, not a drum. {A} blew "
     "the whistle once, softly, from the doorway, and the dryer door swung wide on the nearest throat. It worked. "
     "Please nobody tell the children how."),
    ("*", "win", "THE MADE BED",
     "There was a hidden flat above the bank at Capitol Hill. {A} put a shoulder to a tilted bookcase and found a "
     "door behind it: a second flat, whole and clean, with a made bed and a kettle still on the stove. {B} stood in "
     "the doorway a good while. The party stayed there three nights. Nobody ever found out who had made that bed. "
     "They left it the way they found it, and so did I when I visited. I'd like to know whose it was and how they "
     "kept it so clean."),
    ("W", "loss", "THE LEATHER CHAIR",
     "{B} sat in the bank manager's leather chair at Capitol Hill because it was the only soft thing in the "
     "building. The chair sank with a long wheeze and a cloud of spores came out of the stuffing. {A} hauled {B} up "
     "and out through the glass, and the Scars outside took the pair of us in the street, coughing, eyes streaming, "
     "with no way to aim. We got out. I'm not sure how. I'd say luck, and I don't like to rely on that. {B} has been "
     "told never to sit in anything again."),
    ("S", "loss", "THE SNIPER OVER THE LOADING DOCK",
     "The Wolves had set a sniper's perch on the upper floor of the Capitol Hill market over the loading dock. {A} "
     "saw the glint too late. The shot boomed across the dock and the whole line dropped flat into the dirt. They "
     "crawled to the alley with their faces in the gutter, and {B} counted the whistles that did not answer. We lost "
     "people there. The number will be on my desk by morning. Last I looked the roll for that party was short and I "
     "haven't finished writing it, and I won't until I'm sure."),
    ("*", "loss", "A RING IN THE DRAWER",
     "The register in the Capitol Hill donut shop had its drawer open, and {A} put a hand in out of habit and came "
     "out with a wedding ring. {B} took it, looked at it, and put it back. The two of them stood a moment too long "
     "over somebody's old savings, and the shop's front glass came in. They left by the back, empty-handed, with the "
     "ring in {A}'s pocket after all. {A} claims it went in there by accident. I'll let it go for now. If it ever "
     "goes missing from that pocket, I know who to ask, and so does everyone at the table."),
    ("W", "", "TWELVE CARS ON THE KERB",
     "{A} went along the parked cars on the kerb at Capitol Hill, tapping each window with a knuckle to see what "
     "might be inside. Eleven cars, eleven silences. In the twelfth there was a hand against the glass that did not "
     "move. {B} said leave it. They took the radio out of the dash of the thirteenth and left the twelfth alone. I "
     "think {B} was right, and I also think it'll bother {A} for a long time. The radio works, by the way, and it's "
     "the only one in the camp that does, so say thanks to {A}."),
]

MAPRAID["Convention Center"] = [
    ("W", "win", "STAFF BADGE FOR THE DOG",
     "{A} turned the registration desks over for a barricade, a long low wall of lanyard trays and name badges, and "
     "{B} sat behind it with a rifle. The Scars came across the hall in good order, which was their mistake. The "
     "lanyards flew everywhere. The line held, and somebody has since pinned a badge on the dog that says STAFF. The "
     "dog will not let anyone take it off, so for now it outranks the quartermaster."),
    ("S", "win", "THE MAZE OF STALLS",
     "The toppled stalls in the exhibition hall make a maze, and {A} knew every turn of it from the first visit. {B} "
     "led the Wolves in the long way round while {A} waited at the short one. The first Wolf round the corner met a "
     "hammer. The second saw the first, turned, and met {B}. They left the stalls as they found them, minus a few. "
     "Her Light is generous, and so is a good memory for corners."),
    ("*", "win", "SEALED CANS AT THE FOOD COURT",
     "The food court at the Convention Center paid off. {A} and {B} lifted the shutters one at a time, and behind "
     "the fourth was a whole counter of sealed cans. {B} read the labels out like a menu: peaches, corn, beans, more "
     "peaches. {A} watched the escalator and kept quiet until {B} held out the first tin. They ate it right there in "
     "the dark with their fingers, syrup to the wrist, and then carried the rest home. It's peaches for everyone "
     "tonight, and no complaints."),
    ("W", "loss", "THE GREEN ROOM WATER",
     "The speakers' green room at the Convention Center had a couch, a mirror and a bowl of bottled water, and {A} "
     "was drinking before {B} could say don't. The bottles had already been opened. Something that used to be a "
     "person came out of the closet at the sound, a Stalker with a lanyard still round its neck, and the party left "
     "the water, the couch and {A}'s boot. Stupid, and we're all lucky. Next time nobody drinks anything they didn't "
     "pour. I've put it on the board in plain letters: nobody drinks anything they didn't pour themselves, and that "
     "goes for the cook too."),
    ("S", "loss", "THE RED WALL AND THE WOLVES",
     "{B} stopped at a red corrugated wall to read the faded plate on it, and the Wolves up on the roof read {B} "
     "right back. One flat crack of a rifle, and {A} felt the wall hum against {A_his} shoulder. They got down the "
     "street behind the concrete planters, bent over like old people. Nobody is hurt, and nobody ever found out what "
     "the plate said. {B} keeps apologising. I told {B_him} that Her Light does not need the words on a wall."),
    ("*", "loss", "THE HALL WITH THE YELLOW SIGNS",
     "Nothing came out of the Convention Center run except nerves. The long dark hall with the yellow hanging signs "
     "went quiet on {A} and {B}, and they walked it with {B} holding {A} and {A} holding the wall. All the signs "
     "turned together in a draught that had no door to come from. Then the draught stopped, and in the silence the "
     "clicking started: one, then ten, then more. They walked back out the way they came, slowly, and the hall let "
     "them go. I'd call that lucky."),
    ("S", "", "A RING OF VINES",
     "On the roof garden under the cracked dome at the Convention Center the planters have run wild with tall pale "
     "stalks and a lattice of vines against the glass. {A} lay down among them and shut {A_his} eyes. {B} sat beside "
     "{A} and wove a small ring of vines for the shrine, the way the old ones did on the island, and the party "
     "stayed until the light went. We'll hang it in the meeting house on the ledge by the window. It was a small "
     "thing to do and I liked that somebody thought of it."),
]

MAPRAID["Overpass"] = [
    ("W", "win", "WE NAMED THE EAR",
     "In the radio tower garage {B} found a spool of copper and a set of aerials, and for the first time in a month "
     "the FOB heard us clear. {A} guarded the door with a rifle and the dogs, and the Scars pushed at the gate twice "
     "and thought better of it. The garage was ours by morning. We're calling it the Ear. Isaac wants a post there "
     "by the weekend."),
    ("S", "win", "STAKES BEHIND THE VAN",
     "Someone, years ago, painted a tall white whistle on the concrete pillar. {A} laid a palm on it and said a "
     "quiet word. The Wolves came up the lower road expecting a trap in the old Seraphite style, so we gave them "
     "one: a line of sharpened stakes on the shoulder, hidden behind the burnt-out van. It worked. I'd say Her Light "
     "was with us, and I'll say it in the meeting too. The painted whistle on the pillar is old, older than the war, "
     "I think, and I hope whoever painted it knows what good it did us today."),
    ("*", "win", "THE SIGN CAME DOWN ON THEM",
     "{A} stood under the road sign that hangs by one bolt and called the Runners in. {B} cut the last bolt from the "
     "overpass rail and the sign came down like a blade. It took four of them cleanly and a fifth by the shoulder. "
     "EXIT ELEVEN, it used to say. Now it says nothing. We drove the rest back down the road under its shadow."),
    ("W", "loss", "THE HORSE FENCE CRACKED",
     "Hit and run. The horse fence at the west end is old wood and {A} climbed it without testing, so it cracked. A "
     "Scar patrol on the ridge heard it. We ran for the underpass with arrows behind us and two hundred yards of "
     "open ground. {B} got one of the archers at the end and the whole patrol went to ground. We're alive, and I'm "
     "giving {A} a speech about fences."),
    ("S", "loss", "WHISTLE AT THE PUMP ISLAND",
     "Lost the gas station today. The Wolves keep watch on the road from there, and {B} crawled up to the pump "
     "island on all fours. {A} saw the aerial move on the roof and screamed the whistle, and the first shot came as "
     "the whistle ended. {B} rolled under a rusted car. We got three of their line out by the ditch and not the "
     "fourth, and that fourth one will be waiting for us next time. I'm writing the plan for the ditch route "
     "tonight. If the plan doesn't survive the Wolves' next watch change, I'll write another."),
    ("*", "loss", "THE FAMILY IN THE VAN",
     "{B} looked into the burnt-out van on the shoulder and found a family, small and black, still in their seats. "
     "{A} turned {B} away and took the lead. The road beyond was full of Runners drawn by the smell of char, and we "
     "ran the whole mile to the pillars in a ragged file. Not a word from anyone. I keep seeing the seats."),
    ("W", "", "MENU BOARD AT THE TACO PLACE",
     "{A} stood under the faded striped awning of the taco place and read the menu board out loud, which was cruel "
     "because {B} was starving. Eleven kinds of taco. We found a jar of chillies behind the counter, hard as "
     "pebbles, and the cook has been grinding them into the soup all week. Everyone who ate it has sweated through a "
     "shirt."),
]

MAPRAID["Chase"] = [
    ("W", "win", "A CAR WITH THE KEYS IN",
     "{A} found a car on the garage roof at the Chase with all its doors open and the keys in the dash, and a tank "
     "that still coughed when {A} turned the key. {B} cut the rope across the ramp. They took the first fast ride in "
     "a year, down the spiral, with Scars shouting at the wheel arches. The car died at the water, which was fair, "
     "and they walked home. I'd have given a week's rations to be in it."),
    ("S", "win", "THE RAILING OF NAMES",
     "The harbour railing at the Chase is hung with a thousand padlocks, each scratched with a pair of names, and "
     "{B} ran a hand along them as the party crept past. Behind the railing the Wolves lay on the water side. {A} "
     "cut the post-chain loose and swung a whole section out on its hinge like a gate, and the Wolves went into the "
     "harbour. The names stayed. I think {B} wished they hadn't. I don't think the Light asks us to look away from a "
     "thing like that. We should be sure of that, though."),
    ("*", "win", "THE GREEN LAUNCH",
     "The gangway on the Chase pier was chained at the foot, and {A} took the chain off with a hacksaw in the time "
     "it takes to drink a cup of water. {B} stood behind with a rope and watched the terminal doors. At the end of "
     "the pier there was a launch, small and green. They took it and its cans of fuel and pushed off with the dead "
     "lining the quay, silent as a congregation. We have a boat. What we do with it is for later, but we have a "
     "boat. First thing we do is tell the cook to forget about fish. Second, we hide the boat before anyone gets "
     "ideas."),
    ("W", "loss", "ASH IN THE HAND",
     "The banister of the burnt stairwell at the Chase came away in {B}'s hand as a fistful of ash, and {B} fell two "
     "flights into what was left of the ticket kiosk. {A} had to leave the radio on the landing to get {B} up. The "
     "Scars found the radio an hour later and used it to tell the FOB we were dead. Which is why I've been doing the "
     "roll call twice a day since. We're not dead. Tell everyone."),
    ("S", "loss", "HANDS UNDER THE WATER",
     "{A} waded the knee-deep water of the sunken street at the Chase, holding a lantern high. Under the surface a "
     "line of hands drifted, reaching for {A}'s boots. {B} dragged {A} out by the belt and whistled the retreat, and "
     "half the line was running before the whistle ended. They found dry ground, shaking, and felt each other's "
     "ankles for bites. No bites. The whole camp wants to know about it. I've said nothing until they've been "
     "checked twice. The medic wants a third look at everyone tomorrow, ankles, wrists, the lot, and nobody is to "
     "hide a scratch."),
    ("S", "loss", "POSTCARDS ON THE FLOOR",
     "In the Chase gift shop the postcards lay in a drift on the floor, a thousand sunny coasts. {B} knelt among "
     "them looking for one with a ship. {A} grabbed {B}'s collar when the bell over the door rang. The Wolves were "
     "in behind them. The party left through the stock room trailing postcards like a wake, and {B} still has the "
     "ship one. It's drying on the shelf by the stove."),
    ("*", "", "ONE TO ANYWHERE",
     "There's a clerk's stool and a cup of pens in the ticket kiosk by the terminal doors at the Chase, and {A} sat "
     "on the stool and took a ticket from the dispenser. \"One to anywhere,\" {A} said. {B} laughed and took the pens. "
     "They'll last us a season of camp records. {A} kept the ticket, a long strip of paper with a number on it, as a "
     "charm. I suppose we all want one of those. I've asked for the pens to be shared out by the cook, so nobody "
     "loses a pen to a good mood."),
]

MAPRAID["Supermarket"] = [
    ("W", "win", "FROM THE FOUNTAIN LIP",
     "Supermarket courtyard, a win. {A} stood on the lip of the frozen fountain to see over the drifts and {B} "
     "handed up the rifle. The Scars were crossing the white in a ragged line, small and dark, and the snow took "
     "every sound. {A} took the front of the line and {B} took the back. None of them got to the doors. I say the "
     "snow was on our side that day."),
    ("S", "win", "A SHOP WAITING FOR A CUSTOMER",
     "Win at the Supermarket. Twelve checkout lanes, twelve narrow corridors, and {B} walked the Wolves down the "
     "last one with a lantern held back, like a man leading cattle to a gate. {A} was at the far end with a hammer "
     "and a patience that took the whole afternoon. When the last Wolf dropped on the belt, it jerked, once, as if "
     "it had been waiting for a customer. I laughed. Then I thought about it and stopped. We took the shop. I'll say "
     "a prayer for the shop, too. It did us a good turn today, and it has stood empty for a long time."),
    ("*", "win", "THE HINGE CRIED LIKE A GULL",
     "The pharmacy counter at the back of the Supermarket was untouched, because the door had a steel plate on it "
     "and nobody had wanted to try. {A} wanted to. {B} held the lamp and {A} worked the plate with a bar, and the "
     "hinge cried like a gull. Behind it were shelves of white bottles, all in order: antibiotics, painkillers, a "
     "box of syringes. We took every bottle and the lamp, too. Win, and a good one. The medic will want to kiss "
     "someone. Count them twice before anyone signs for them, mind. Last time a case went missing between the door "
     "and the store, and I'm still sore about it."),
    ("W", "loss", "A HANDPRINT IN THE FROST",
     "We lost the Supermarket fight. One of the dead freezers had a fresh handprint in the frost. {B} wiped the "
     "glass with a sleeve and looked into a face, and the lid burst open on the Scar inside. {A} fired at the bundle "
     "before it finished unfolding, and the noise filled the whole shop. We went out over the checkouts at a dead "
     "run. I will never open a freezer again, and that's an order I'm giving myself. A handprint, and I'm the one "
     "who put the freezers on the plan. I'll own that. Next time we check them with a stick before anyone looks into "
     "the glass."),
    ("S", "loss", "ICE ON THE OFFICE STAIRS",
     "The manager's office at the Supermarket stands on stilts over the shop floor, and {A} climbed the stairs to "
     "look down on the whole place. The stairs were iced. {A} slipped, and the crash of the hammer on the rail was "
     "the loudest thing that building had heard in a generation. Wolves came up the stairs and {B} held the top with "
     "a machete until a bleeding shoulder forced the retreat. We lost the shop. Her Light will have to forgive us "
     "for being clumsy."),
    ("*", "loss", "THE CAR PARK TOOK A BOOT",
     "We crossed the Supermarket car park single file, each in the last person's footsteps, so a stranger would "
     "count one set. {A} stepped wrong and the snow gave. About a hundred bodies are under that drift, frozen, and "
     "one of them wasn't. It had {A} by the leg. {B} cut {A} loose with a knife and a few words we don't repeat "
     "here, and {A} got out with one boot fewer than {A_he} went in with. Everyone alive. Raid lost. Next time we "
     "probe the snow. I want it written down that nobody was careless. We did everything right and the ground still "
     "gave way, which is the worst kind of lesson."),
    ("W", "", "THE AERIAL IN THE CART",
     "Cart corral at the Supermarket: a nest of carts rusted into one block. {B} jammed the radio aerial into a cart "
     "handle and tuned, and {A} kept the door. Out of the static came a voice from Jackson's own band, a plain voice "
     "reading out a watch rota, and we sat listening to it for an hour like it was music. Nobody said anything about "
     "the raid, and nobody was in a hurry to leave. It's good to know someone is still keeping a watch somewhere. "
     "I'll tell Isaac tomorrow, if he will hear it. Whoever is on that band is a long way off, but it's not nothing, "
     "and the camp needs to hear something besides itself."),
]

MAPRAID["Financial Plaza"] = [
    ("W", "win", "BEHIND THE SECURITY DESK",
     "{A} sat behind the dead monitors at the lobby security desk and read the dust like a map: where the guards' "
     "elbows had rested, where a cup had stood. {B} walked the Scars through the marble hall in one long loop and "
     "{A} took them from behind the desk, one at a time, calm as anything, like someone who had always wanted that "
     "chair. I told {A} the desk is {A_his} if {A_he} want{A_s} it."),
    ("S", "win", "THE STRIPED UMBRELLA",
     "{B} sat under the striped umbrella of the coffee cart with a bow, as if waiting for a customer. The Wolves "
     "took the cart for the only shelter on the plaza. {A} whistled, and the umbrella made a pretty target for the "
     "first of them. The plaza was ours by evening, and the cart was left upright, because it had earned it."),
    ("*", "win", "THE TABLE FORTY FEET LONG",
     "The executive floor has a table forty feet long and a hundred chairs round it, and every chair has been turned "
     "to face the door. {A} walked the length of it with a hand trailing on the wood, and {B} sat in the top chair, "
     "only for a moment. Then the elevator shaft sighed and the room filled with the dead, and the pair used the "
     "whole table as their hill. The floor is cleared now. Don't ask me how."),
    ("W", "loss", "NINE FEET AT THE EXCHANGE",
     "The loading dock behind the exchange is a long concrete lip with a drop, and {B} jumped it without looking. "
     "The drop was nine feet and the Scars were waiting at the bottom. {A} came down on top of {B}, and the two "
     "fought on their backs in the oil, then got out through the drain with the radio smashed and {B}'s knee "
     "swelling. {B} is on light duty at the post until the knee goes down, and will complain about it loudly."),
    ("S", "loss", "THE LAMP WAS A LURE",
     "The stairwell had one working lamp, and {A} went up toward it as toward a hearth. {B} saw the wire first, a "
     "bright line across the tread, but the Wolves' bell was already ringing three floors down. They spent the night "
     "on the tenth landing with the lamp humming over them. A lamp that works in a place like that is a lie, and "
     "I'll tell the young ones so."),
    ("*", "loss", "THE HIGH CHAIR IN THE ARCADE",
     "{B} sat down in the high chair of the shoeshine stand in the arcade, just to see, and the footrests clanked. "
     "Under the glass roof the clank came back doubled, then tripled, and the dead began to come in at the far end. "
     "{A} hauled {B} out of the chair and they left through the shop fronts, over a crush of glass, dropping the "
     "lanterns. Don't sit in anything."),
    ("S", "", "TALLY MARKS IN THE TUNNEL",
     "{A} went first down the fire stairs to the tunnel, with the lantern wrapped in a sleeve. It smelled of river "
     "and rust. At the bottom was a long brick tunnel with black water on the floor, and old Hunter marks on the "
     "wall: tally strokes, and a drawing of a hanged figure. {B} said a prayer in the dark for whoever they were and "
     "the tunnel took it. The pair came out two blocks away, unseen. I'd rather not use that tunnel again, but it's "
     "quiet, and quiet is worth a lot."),
]
