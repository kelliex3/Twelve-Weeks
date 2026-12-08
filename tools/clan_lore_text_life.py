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
    ("W", "C", "WHO THE GATE LET IN",
     "The Outbreak took the world twenty-five years ago. Seattle flooded, the survivors stayed, and every street "
     "that was left got claimed by someone with a rifle. When {A} walked in from {A_from} with {A_his} {B_rel} {B}, "
     "the stadium gate wrote down two names and then a third: {C}, who had trailed them for two days to see whether "
     "they'd be shot. Nobody was. Gather. Grow. Survive. Twelve weeks."),
    ("W", "C sib", "ONE COAT, TWO PEOPLE",
     "{A} and {B} had shared one coat and one drowned parking garage off Elliott Bay since the QZ fell, and kept one "
     "rule: nobody goes to the water alone. {C} broke it for them, wading in after a dog the tide was taking. The "
     "dog wore a Wolves collar, and the handlers followed the collar back to three people with nowhere to sleep. "
     "They got a corner of the lower stands, a lamp, and a number. The number is twelve and it counts weeks. I put "
     "that down because Isaac said it with a straight face. The dog is fine and thanked nobody. Twelve weeks starts "
     "today."),
    ("W", "C par", "NINE MILES TO THE LIGHTS",
     "{A} walked {B} the last nine miles with an arm under {B_his} shoulders when the ankle gave, and at every "
     "ruined overpass said the same thing: \"Almost there.\" It was a lie until the floodlights showed over the roofs. "
     "{C}, on the gate with a radio and a head cold, wrote them down: two strangers, one rifle, no ammunition. "
     "Isaac's rule for a new camp is short. Be worth the beans for twelve weeks, or go back to the water."),
    ("W", "C love", "TWO STITCH JOBS AT THE GATE",
     "This is the first page of the camp book, so let me say how it started. {C} had the gate and a first aid pouch "
     "the night {A} and {B} came through arguing, each with a hand clamped over a different cut from a different bad "
     "night, and neither willing to be stitched first. {C} did both at the same table. By morning they were sharing "
     "a blanket and a joke about the thread. The stadium is full of people who got through twenty-five years by "
     "never sleeping alone, and I think these three are the same. Isaac gave them a place in the stands and a season "
     "of twelve weeks. We'll see what's left of the three of them after twelve weeks."),
    ("W", "C fri", "CARDS FOR THE BUNK",
     "The long tunnel under the stadium has one bunk next to the stove, and {A}, {B} and {C} played cards for it "
     "till dawn with a deck missing the queen of spades. Everybody cheated and everybody saw. {B} lost, and {A} got "
     "up and walked the bunk over to {B}. That was the first thing the camp learned about this crew. The Wolves give "
     "new people a season to prove they deserve a bed. Twelve weeks. Deal again."),
    ("W", "C", "TALLY MARKS BY THE EAST RAMP",
     "Somebody chalked a column of strokes on the wall by the east ramp and left the stub on the ledge. {A} wrote a "
     "name under it. {B} wrote a second, and {C}, who can't spell, drew a dog. That is the day this camp started, "
     "and I was there for it: no speech, no vote, three bad signatures and a piece of chalk. Seattle is under water "
     "and out of everything, and the stadium has lost more people than it ever took in, which is not a good thing to "
     "put on page one. I put it anyway. One stroke a week for twelve weeks, and then we see what is left."),
    ("W", "C", "THE LAST TRUCK OUT OF THE ZONE",
     "{A} still has a ration card in a pocket, dead for years, kept the way you keep the number of a place that "
     "burned down. {A}, {B} and {C} rode out of the old quarantine zone on the last FEDRA truck that nobody bothered "
     "to scan, walked the flooded blocks to the stadium and gave the dog handler their names. Everything old fits in "
     "a truck bed. Everything new has TWELVE WEEKS written on it."),
    ("W", "C", "WHAT CAN YOU CARRY",
     "The kennel master asked every newcomer the same thing at the gate. {A} said {A_he} could shoot. {B} said "
     "{B_he} could cook. {C} said {C_he} could carry, and the kennel master laughed and wrote that name down first, "
     "because the dogs only mind people who can carry. Nobody has said so, but {A} was a little hurt. We are not an "
     "army. We are three people the stadium did not turn away, and a handler counting off the weeks on a split of "
     "cardboard, one notch at a time. Twelve notches, and then the matter is settled. I'm keeping the cardboard, in "
     "case anyone cheats on the twelve weeks."),
    ("S", "C", "THE BOAT IN THE FOG",
     "It has been twenty-five years since the Outbreak, and the Prophet taught that what it left us is ours to "
     "carry, not to mourn. {A} crossed the water from {A_from} with {A_his} {B_rel} {B}, and {C} met the boat at the "
     "shingle with a lamp and one long whistle. The Elders counted three faces and gave them a hut and a season with "
     "a name. That is how it was told to me, and I was not there, but I am the one writing it. Seattle is flooded "
     "and every street is claimed. Gather. Grow. Survive. Twelve weeks of it, in Her Light."),
    ("S", "C sib", "A WHISTLE FROM THE DOCK",
     "{A} and {B} hid in a ferry's engine room after the last of their people was taken, and would not answer a "
     "voice, only a whistle. {C} worked that out. Three notes from the dock at dusk, the Prophet's call to the lost, "
     "and after an hour a hatch opened and two faces came up, thin as oars. The Elders did not ask for their story. "
     "They handed out blankets and said the cold season would be twelve weeks long, and that the two would be "
     "counted in it. I carried the blankets. {A} would not let go of {B}'s sleeve even to take one, and twelve weeks "
     "is a long time to hold on."),
    ("S", "C par", "WINTER WITHOUT THE PROPHET",
     "The Prophet has been dead for years, but when {A} brought {B} to the island the old women were still setting a "
     "bowl out for her at the first meal. {A} did not know the song. {B} knew half and {C} sang the rest across the "
     "fire, until all three of them were crying into their bread. The Elders say the faithful are the ones who stay. "
     "We stayed. Now there are twelve weeks of cold to show what that means."),
    ("S", "C love", "A COLD CLOTH ON THE CUT",
     "{B} has a fresh cut across the cheek from the knife that makes a person one of the faithful. {A} kept a cold "
     "wet cloth on it all through the first night, and nobody asked {A} to. {C} watched from the doorway and said "
     "nothing. By morning the scar had a clean edge and the two of them were sharing one bowl. The island teaches "
     "that Her Light is for those who gather. I say gather first. Twelve weeks will do the rest."),
    ("S", "C fri", "THREE IN THE ORCHARD",
     "I'm the one who keeps this book, so I'll start with who we are. {A}, {B} and {C} grew up on the mainland "
     "shore, where the orchard stopped bearing fruit the year they were children. They still met at the broken "
     "ladder and ate whatever the others could steal. When the Wolves burned the orchard they walked to the water "
     "together and asked the boatman for passage. The boatman asked for their names and gave them in one breath to "
     "the Elders. The Elders gave them twelve weeks of cold, and said: stay together, or do not stay. I'm not sure "
     "it was a kindness. It's twelve weeks either way."),
    ("S", "C", "TWELVE KNOTS ON A CORD",
     "An old woman on the island tied twelve knots in a length of cord and hung it from the lintel of our hut. {A} "
     "undid the first one tonight. {B} said it was too early. {C} said that for the Prophet there is no early. I do "
     "not know who is right. The Wolves hold the stadium and the sea is slow, so we count the only way we were "
     "taught: a knot a week, until the cord hangs slack. Under each knot I will write the date. Twelve knots, twelve "
     "weeks."),
    ("S", "C", "UNDER THE PIER",
     "We lay under the pier most of a night while a Wolf patrol and its dogs went over our heads, so close I could "
     "smell the oil on the rifles. {A} held {B} by the sleeve and {C} breathed through a rag. When the dogs had gone "
     "nobody said a word, and nobody had to. That's what's left of Seattle: a fence, a pier, a whistle. We have "
     "twelve weeks to build something that won't be found."),
    ("S", "C", "WHAT THE ELDER ASKED",
     "At the water's edge the old Elder asked each of the new ones the same thing. \"What do you carry?\" {A} said a "
     "bow. {B} said a hammer. {C} held up empty hands, and the Elder nodded for a long time and gave {C} the lamp. "
     "Seattle is flooded to the second floor and we are not many. The Elders say it takes twelve weeks for a handful "
     "to become a people, or to be shown to be a handful. I mean us to be a people, and I'll know by the twelfth "
     "week."),
]

POOLS["week.2"] = [
    ("*", "", "THE LEAVES ARE DOWN",
     "The maples have dropped everything, and the houses we raid stand naked against the sky. Nothing left to hide "
     "behind and nothing to hide in. Every gutter runs. {n} of us are sleeping under whatever roof we have, and the "
     "buckets go out before dark. Raid parties should expect to be seen from a long way off now."),
    ("*", "", "THE FIRST HARD FROST",
     "The first hard frost split the water barrel along its seam. For an afternoon the whole camp stood in a ring "
     "holding rags against the leak, and we lost a day of water. It also showed us who panics, and I'm not naming "
     "names, but one of them is me. The barrel is mended with pitch and a belt. {n} of us drink from it now and "
     "nobody trusts it. Next time I'd like the barrel checked before the first frost, and not after, and I'd like "
     "the person who said the seam was fine to come and tell me so face to face. I won't name who said it. It rhymes "
     "with sergeant."),
    ("W", "", "FLOODLIGHTS ON AN HOUR EARLY",
     "Isaac had the east-side floodlights switched on an hour earlier than last week. The handlers are walking the "
     "fence in coats cut from tarps and cursing the whole way. The Scars' whistles drift in at dusk this time of "
     "year. Everyone on the wall hears them. Nobody mentions it, and I won't either, except here."),
    ("S", "", "THE ELDERS COUNT THE WOOD",
     "The Elders counted the woodpile today, split by split, and we're a month short. A whole month. Nobody argued "
     "with the count. Old Marit started the low song for the first cold, the one we sing walking the shore, and the "
     "children took it up before anyone asked them to. Tomorrow every able pair of hands goes to the headland with "
     "the saws."),
]

POOLS["week.3"] = [
    ("*", "", "DARK BY FOUR",
     "By the third week it's dark at four and the raids have to start on a shorter clock every day. We eat while "
     "there's light. After that there's the fire and {n} faces, and everybody learns how the others breathe in their "
     "sleep. I now know more about the snoring in the next bunk than I ever wanted to. Somebody has started to hum "
     "low in the dark, just so we can tell where they are. I don't mind. I'll hum back if it goes on."),
    ("*", "", "SIX DAYS OF RAIN",
     "Six days of rain. Two inches of black water in the low rooms of every house we raid, and boots are rotting. "
     "Somebody tied feed sacks over their socks and inside an hour we all had. We look ridiculous. We're dry."),
    ("W", "", "BLANKETS FOR THE DOGS",
     "The kennels handed out padded blankets to the working dogs today. The handlers fought over who got the better "
     "ones for the old animals, loudly, in front of the quartermaster. A dog that can't smell infection in the cold "
     "is a dog that doesn't come home, and we all know it. I'd give up my own blanket if somebody asked, which "
     "nobody will, so I'll just say it here."),
    ("S", "", "THE LAMP AT THE DOOR",
     "The Elders asked for one lamp to burn all night at the hut door, so anyone coming back from the dark can find "
     "the way. It went out twice. Both times somebody woke and relit it, a different person each time, and neither "
     "one said who. I know who one of them was. I'm keeping that to myself. The camp is a quiet place by night now, "
     "and I'd say that helps. I'll take the next lamp watch myself. If you see the lamp go out, don't wait to see "
     "who relights it. Just go."),
]

POOLS["week.4"] = [
    ("*", "", "BREATH HANGS IN THE ROOM",
     "Fourth week and our breath hangs in the room like a second person. Every cough gets turned toward. We all do "
     "it, we all pretend we aren't. {n} of us are left, so one cough in the night gets two heads turned toward it, "
     "and I'd bet money every one of us is lying awake listening for the same thing."),
    ("*", "", "THE PUDDLES DON'T THAW",
     "Puddles stayed hard at noon today, first time this year. A child skated one in socks until somebody dragged "
     "the child off. Ice looks like play for a minute. Then it's a noise a boot makes."),
    ("W", "", "THE STADIUM COUGH",
     "The stadium gets a cough every fourth winter, and this is the first week of it. Isaac's medics have a line of "
     "cots going in the east tunnel and they keep telling us to wash our hands in the water that burns. We do. {n} "
     "of us left on the roster and nobody is allowed to be proud about that. Sleep with your mask on and don't share "
     "cups. That's the whole medical advice and it's good enough."),
    ("S", "", "SALT ON THE SILL",
     "The old women sprinkled salt on every sill in the huts and said it was for the sea's mercy. The younger ones "
     "did it too, quietly, since the Elders whistled the first sick child inside. I've noticed how much easier it is "
     "to be faithful when someone is coughing. I'm not proud of that thought but it's true, and I did my sills "
     "twice. Tonight the sick child coughed twice, and every adult in the hut woke, and nobody pretended otherwise. "
     "I'm writing this by the fire. There's one more thing: the salt is running low, and I'm not going to be the one "
     "to tell the Elders."),
]

POOLS["week.5"] = [
    ("*", "", "FIRST SNOW",
     "Snow in the night, thin and dry. Everyone went out to look and nobody said a word. Gone by noon. Somebody "
     "scratched the fifth stroke on the doorframe. Five weeks, seven to go."),
    ("*", "", "THE CUT RATION",
     "Rations were cut by a quarter this week, and the cooks did it in the open, with the bowls on the table where "
     "everyone could see. Nobody shouted. {n} bowls, one ladle, and a long, careful silence. I thought somebody "
     "would say something and then I realised it would have to be me, and so I said thank you and sat down. For the "
     "record I don't think it's fair, but I don't think it's wrong either. The stores are what they are. If I'd been "
     "the one holding the ladle, I'd have cut it a bit more and then hated myself. Better the cooks than me."),
    ("W", "", "ICE ON THE FENCE",
     "Ice on the fence and the wire sang in the wind all night. The east wall was on its feet till dawn for nothing. "
     "The Scars never came. We were too tired to be glad."),
    ("S", "", "A WHITE BIRD IN THE SHALLOWS",
     "A heron froze standing in the shallows by the pier. The children say it's a messenger. The Elders let them. I "
     "left a bit of my fish on the pier and I'm not saying why."),
]

POOLS["week.6"] = [
    ("*", "", "THE INFECTED STOPPED MOVING",
     "Sixth week, and the cold is so deep the infected have stopped moving. We found two Clickers fixed in a "
     "stairwell with frost on their plates, and a Stalker folded on a porch like a thing put away. They'd thaw by "
     "noon. So everybody is to be back from the houses before noon, and I mean everybody, even the ones who think a "
     "frozen Clicker is a safe Clicker. The sergeant says we should shoot them while they're still. I say let "
     "sleeping Clickers lie until we need the stairwell, and then do it fast. Neither of us has a plan for the "
     "Stalker."),
    ("*", "", "THE LONG NIGHTS",
     "Nights now run past twelve hours, and the stories get longer to fill them. Somebody told the one about the "
     "elevator, and somebody else told it better, and {n} of us listened like children, even the ones who didn't "
     "believe a word. I'll be honest, I stopped believing it halfway through and didn't want it to end."),
    ("W", "", "THE RADIO GOES QUIET",
     "Radio room has nothing to say this week and the dogs sleep through the evening checks. Isaac walks the wall "
     "without a light now. We know where he is by the one boot half a size too long."),
    ("S", "", "THE ISLAND FREEZES AT THE EDGES",
     "The island is freezing at the edges and the boats stay on the shingle. The Elders sat in the longhouse and "
     "listened to the wind, and said what winter always says, which is that the Prophet came to us in worse. Then "
     "they sent us back out into it. I'll say this for the Prophet: she never had to fetch the water."),
]

POOLS["week.7"] = [
    ("*", "", "THE LONGEST NIGHT",
     "The longest night of the year came in the seventh week and nobody slept. We sat in a ring with a single lamp "
     "in the middle and told each other who we were counting on. {n} names went round, and not one of us said our "
     "own. I said three. I'm still thinking about the one I left out."),
    ("*", "", "MIDWINTER BREAD",
     "Somebody baked a loaf from the last of the flour and a handful of dried berries and cut it into exactly {n} "
     "pieces. It wasn't enough. We passed it round anyway, each person took a corner, and the middle stayed in the "
     "bowl for the ones who weren't at the fire. I took the crust. Don't tell anybody I looked at the middle first. "
     "Next year, if there is a next year, I'd like us to bake two loaves, and cut it into more than we are. I'll "
     "leave that wish here, where it can't be refused."),
    ("W", "", "THE STADIUM LIGHTS",
     "On the longest night Isaac had every floodlight switched on at once, for a minute and no more, and the whole "
     "flooded city lit up like a plate. Then it went dark again. He didn't say what it was for. We think it was for "
     "anybody who's lost. Whoever it was, I hope they saw it. The power cost is on the ledger and I won't be the one "
     "to argue with it."),
    ("S", "", "THE LONG VIGIL",
     "We kept the longest night's vigil on the shingle with a fire the size of a cart. The Elders read the names of "
     "our dead out to the water, and each name was answered by one whistle from somebody in the dark. I whistled for "
     "two. I'll whistle again next year if I'm still here, and I mean to be."),
]

POOLS["week.8"] = [
    ("*", "", "ICE ON THE CHANNELS",
     "The channels between the streets have frozen thin enough to carry a rat and not a person. We walk the edges "
     "now and the boats stay moored. Anyone who goes through goes into thirty feet of black water, and the things "
     "that live in it. Tell the new ones before they try it. I'd rather lose a lecture than a pair of boots with "
     "somebody in them."),
    ("*", "", "THE ROW OF BOOTS",
     "The row of boots at the door has changed. Some are patched, some are wrapped, and some aren't there any more. "
     "{n} of us are keeping what feet we have by the fire. The ones who go out on raids come home with socks frozen "
     "to the leather and have to be cut out of them. Report any boot that's too thin before it goes, not after. I'll "
     "write it down for next week: the dogs had it easier than we did this month. I'm not sure who I'm writing for. "
     "Maybe for the next one who has to count the boots. Count them twice."),
    ("W", "", "THE SCARS ON THE ICE",
     "A Scar patrol walked out across the new ice at dawn, black figures against white, and the whole east wall had "
     "them in its sights for the length of the crossing. Nobody fired. Isaac said, let the cold do it, and the cold "
     "did. One of them didn't reach the far side. I watched the whole thing, and I'm not sorry, and I'm not proud "
     "either. Two weeks ago I'd have said this would make me glad. It didn't, and I can't make sense of that. The "
     "cold is hard on us all, including them."),
    ("S", "", "THE FAITHFUL ON THE ICE",
     "The Elders sent a party across the frozen strait with a sled of grain for the mainland faithful, and everyone "
     "on the shore walked them to the edge. They went out slowly, in single file, whistling the low call. Nobody was "
     "sure the ice would hold. They went anyway. I'm writing this at the water's edge and I'm not leaving until "
     "they're across."),
]

POOLS["week.9"] = [
    ("*", "", "THE THAW THAT LIED",
     "The ice let go this week and the streets turned to soup. Everything that was frozen in place for a month is "
     "moving now, and everybody who goes out has to move with it. Mud to the knee, and whatever the mud was hiding. "
     "Be careful what you step on, and tell the next patrol to take a stick."),
    ("*", "", "WHAT THE WINTER ATE",
     "The stores are lower than anyone said at the start of the week. {n} of us went through the bins one by one, "
     "and the numbers didn't change, and then they did. It isn't the number that matters. It's how long the cook "
     "stands at the door before saying it. Today it was a long time."),
    ("W", "", "THE SECOND COUNT",
     "Isaac ordered a second head count at the gate and every Wolf was marked off against the first. The numbers "
     "aren't the same. Nobody will say who the extra was, or who's missing. Only the dog line knows what it smells, "
     "and the dog line isn't talking. I've done the sum three times. It doesn't come out. I don't think it's "
     "anyone's fault. I think it's the cold, and the light, and a hundred small mistakes in the dark. But the first "
     "count happens tomorrow, and the second after it, and if the sum isn't right we'll do a third. We're good at "
     "counting. It's the one thing the winter taught us."),
    ("S", "", "THE ELDERS DOUBLE THE WATCH",
     "The Elders doubled the shoreline watch after a whistle came from the wrong direction in the night. The "
     "watchers stood in their coats till dawn with bows strung, and when the light came it was a seal on the rocks, "
     "fat and unbothered. Nobody laughed. Everybody wanted to. I was one of the watchers, and I'll say it now: I'd "
     "have shot it."),
]

POOLS["week.10"] = [
    ("*", "", "THE TIRED WEEK",
     "By the tenth week we're all tired the same flat gray way. A raid feels like a long walk to a door. We are {n}. "
     "We carry each other's packs without asking and don't talk about the end."),
    ("*", "", "CANDLE ENDS",
     "Somebody found a box of candle ends in the cellar of a house we raided and put one at every bunk. They burned "
     "an hour each. The camp was warm for a night in a way no stove has managed. We should look in more cellars."),
    ("W", "", "ISAAC ASKS FOR NUMBERS",
     "Isaac stood on the ramp with a clipboard and asked each squad for its count, and the squads gave it: bodies, "
     "bullets, beans. The numbers were all low. He nodded at each one and wrote it down. Then he said thank you. "
     "First time I have ever heard him say it, and it frightened me more than the numbers did."),
    ("S", "", "THE STORM SONG",
     "A storm came in off the water and the Elders sang to it for two nights, long dull call and answer in the "
     "longhouse, and the roof held. Afterward an old man said the Prophet never asked the sea for anything. She "
     "asked it to take its time. I thought that was clever. I don't know whether the old man made it up."),
]

POOLS["week.11"] = [
    ("*", "", "A 1 ON THE WALL",
     "Somebody chalked a big 1 on the wall by the stove this week, and nobody has rubbed it out. We look at it when "
     "we pass. It's only a number, but the whole of the winter is in it, and {n} of us walk under it every morning. "
     "One week after this. I keep wanting to count it as a countdown, and I keep forgetting how to count."),
    ("*", "", "THE LAST GOOD BOOTS",
     "The last pair of good boots went to the one who needed them least, because that one asked. It wasn't fair, "
     "everybody knows it wasn't, and nobody said so. The eleventh week has a way of making a small unfairness feel "
     "like a matter of principle. I'd have said something. I was busy being tired."),
    ("W", "", "THE ARMORY IS OPENED",
     "Isaac opened the armory and handed out the last of the reserve rounds, five to a Wolf. He said it was for the "
     "last week and no earlier. Nobody asked what the last week was. The squads sat in the tunnel and cleaned rifles "
     "that were already clean. I've put mine under my head. Five is not many. It will have to be enough."),
    ("S", "", "THE ASH BLESSING",
     "The Elders went along the benches with a bowl of ash and marked every forehead with a thumb. They say what the "
     "winter begins the faithful will end. The ash was warm. Nobody wiped it off, and I haven't washed mine yet."),
]

POOLS["week.12"] = [
    ("*", "", "THE LAST WEEK",
     "The twelfth week. The whole camp knows it without anyone saying it. We eat what's left. We carry what we can. "
     "{n} of us are still on our feet, and the road out is the one we know best, the one that has already cost us. "
     "I'm tired of writing it down, but I'll do it anyway. Somebody has to keep the book."),
    ("*", "", "EVERYTHING WE HAVE LEFT",
     "Every pack went onto the table and we counted it all: rope, rounds, rags, bread. It's a thin little heap, but "
     "it's ours, and we sat round it as if it were a fire. Whatever comes down the road will find us here."),
    ("W", "", "THE WALL IS FULL",
     "Every post on the stadium wall is manned in this last week, and the line of rifles against the sky looks like "
     "a fence of its own. Isaac is on the ramp with the radio. He hasn't slept. {n} Wolves are waiting at the gate "
     "for whatever the day brings. I'd feel better if somebody would tell us what that is. Nobody can."),
    ("S", "", "THE ISLAND SINGS IT OUT",
     "This week the whole island sang the Prophet's last hymn, a thin hundred voices across the frozen shingle, and "
     "the water answered with a long grinding of ice. It doesn't matter what comes. The faithful finish what they "
     "begin. I held the note longer than I meant to, and nobody told me to stop."),
]

POOLS["love.spark"] = [
    ("*", "love", "THE COLD END OF THE WATCH",
     "{A} always takes the cold end of the night watch, the stretch by the broken window where the wind comes in "
     "sideways. On the fourth night {B} noticed and swapped places without a word. Next night {A} was back at the "
     "window and so was {B}, an arm's length away. Neither mentioned the swap or the wind. I've moved them onto the "
     "same roster. It seemed easier."),
    ("*", "love", "A GLOVE ON THE STOVE PIPE",
     "A left glove turned up on the stove pipe this morning with the thumb mended in green thread that matches "
     "nothing. {B} wore it all day and kept checking who was looking. {A} never looked up once, which is how {B} "
     "knew."),
    ("*", "love", "LAUGHING AT THE DEBRIEF",
     "It was {B}'s impression of the sergeant that did it: a squint, a cough, a long dull sigh. {A} laughed so hard "
     "it came out as a squeal in the middle of a briefing about dead ground. Everyone turned round. {B} kept a "
     "straight face for ten full seconds and then lost it too. The sergeant took both their names, which I think was "
     "the sergeant's only way of joining in. Briefing resumed. We learned nothing about dead ground. Next briefing "
     "I'm sitting at the back, as far from {B} as I can get, for my own sake."),
    ("*", "love", "WHOSE HANDS WERE SHAKING",
     "{B}'s hands shook so badly while loading that the first round skittered across the floor. {A} said nothing. "
     "{A} knelt, picked it up, put it in {B}'s palm, and closed {B_his} fingers over it. Held on a second longer "
     "than loading takes."),
    ("*", "love", "THE FIFTH BAR",
     "{B} hums when nervous, always the same four bars of something from before the outbreak, and the camp stopped "
     "hearing it years ago. {A} didn't stop. {A_He} {A_has} worked out exactly where the tune breaks off, and last "
     "night on the roof {A} hummed the fifth bar, wrongly, just to see what {B} would do. {B} looked at {A} for a "
     "long time and then hummed the sixth. Neither of them will say what the song is. If it's a hymn, I'll know soon "
     "enough. If it isn't, I'd still like to learn it, and I may ask."),
    ("*", "love", "{A} KEPT HOLDING THE HAND",
     "{A} took a splinter out of {B}'s palm with a needle and a lot of swearing, then kept holding the hand under "
     "the lamp, turning it over in case there was another. There wasn't. {B} let it go on a full minute."),
    ("*", "love", "THE ROOF, THE QUIET",
     "Both of them went up on the roof to be alone. It took them a while to see they weren't. {A} sat at one end of "
     "the ridge and {B} at the other, and for an hour they watched the same dark street and the same grey sky. Then "
     "{B} slid over three tiles to share a blanket that was much too thin for one. I was on the stairs and heard "
     "none of it, which is how I like to hear things."),
    ("*", "love", "{A} SHOUTED {B}'S NAME",
     "In the worst of the raid {A} shouted {B}'s name louder than anyone and kept on until {B} was through the door. "
     "Later someone brought it up. {A} said it was a long way across the yard."),
    ("*", "love", "A BOWL NOBODY ASKED FOR",
     "{B} pulled a double shift and missed the evening meal. A bowl turned up beside the bunk anyway, still hot, "
     "with the good half of the bread on top. {A} was suddenly very busy with a bootlace three bunks down. {B} ate "
     "every scrap and kept the spoon."),
    ("*", "love", "THE WRONG BUNK",
     "{A} woke in the night with a nightmare and found {B} sitting on the edge of the next bunk, holding a rag "
     "against {A}'s forehead, saying nothing. The shaking stopped after a while. {B} left before first light. The "
     "rag was still damp at breakfast, folded under the pillow. I wasn't spying. I was on watch and the lamp was "
     "near."),
    ("*", "love", "A KNOT WITH NO LESSON IN IT",
     "{B} showed {A} how to tie a bowline, once, slowly. {A} then got it wrong on purpose three times to make {B} "
     "show it again. By the fourth go the rope had stopped mattering. They were sitting shoulder to shoulder on a "
     "crate with their hands tangled up in the same loop, and nobody was learning anything. I know how to tie a "
     "bowline. Nobody has ever asked me to show them."),
    ("*", "love", "SOMEONE WAITED UP AT THE GATE",
     "{A} stayed at the gate till the last patrol came in, which we do for nobody else. {B} came through last, grey "
     "with cold, and found {A} already holding a mug of something hot. Poured by accident, {A} said."),
    ("*", "love", "THE SEWING SCISSORS",
     "{B} cut {A}'s hair in the yard with the sewing scissors, because the raider crop had gone ragged at the edges. "
     "{A} sat completely still with a sheet round {A_his} neck. It took much longer than it needed to. When it was "
     "done {B} brushed the clippings off {A}'s collar one at a time. Tell me that isn't something."),
    ("*", "love", "WHY {A} KEEPS IT CLOSE",
     "Everyone knew {A} kept {A_item} close and nobody asked why. Tonight {B} asked, because there was nothing else "
     "to talk about, and {A} told {B}, quite plainly, and then didn't look at {B} for a while. {B} stayed put. After "
     "a bit {B_he} moved over to sit a little closer. That's the whole thing. I wasn't meant to hear it and I'd like "
     "to forget I did."),
    ("*", "love", "TWO CUPS OF TEA",
     "{A} always makes tea for one: thin brown water from last year's leaves. This morning {A} made two without "
     "noticing, or said so, and put the second cup by {B}'s elbow. {B} looked at it like it might be a trap, then "
     "drank it scalding in three swallows and said it was good. It wasn't. I made the tea yesterday and it was the "
     "same leaves."),
]

POOLS["love.grow"] = [
    ("*", "love", "WHAT THEY SAY IN THE DARK",
     "After midnight, when everyone else is asleep, {A} and {B} talk in whispers about nothing: the taste of an "
     "orange neither has ever eaten, the name of a street, what a ceiling looks like without water stains. It's the "
     "voices, not the words. By day they go around like strangers. By night they do it again. I sleep two bunks down "
     "and I've heard every word, and I don't mind."),
    ("*", "love", "{B}'S NAME IN THE LINING",
     "{A} found {B}'s name sewn into the lining of the coat, in white thread, crooked, by someone who had clearly "
     "never learned to sew. It had been there for weeks. {A} wore the coat through two raids with {B}'s name against "
     "{A_his} ribs and said nothing. Third morning, {A} put the coat on and picked up the name from the table to "
     "give it back. I suspect they know what it means."),
    ("*", "love", "WASHING IN MELTED SNOW",
     "{A} and {B} wash together in the cold room behind the kitchen, with a pot of snow melted on the stove, taking "
     "turns pouring. Least romantic hour of the week, and the longest. {B} washes {A}'s back and counts the scars. "
     "{A} counts {B}'s. There are more than either of them knew how to say. I'm only writing this because they asked "
     "me to keep the snow pot free."),
    ("*", "love", "THE HALF NEITHER WOULD TAKE",
     "One hot meal and two people at the table, and each one pushed the bigger half across to the other until the "
     "bowl had gone round twice and the soup was cold. The cook was furious and gave them each a spoon of the pot "
     "scrapings instead. Then they sat there laughing at the same joke. I counted four people watching and not one "
     "said a word."),
    ("*", "love", "READING BY MATCH LIGHT",
     "{B} can read and {A} can't, and they never speak of it. For six weeks now they've sat in the pantry with a "
     "handful of matches and a torn paperback, {B} reading a line at a time, {A} striking the next match when one "
     "burns down. They finished it last night. {A} kept the last page folded in {A_his} pocket. We're short on "
     "matches this month and I'm not going to ask where they went."),
    ("*", "love", "NO MUSIC, STILL DANCING",
     "There's no music in the camp. The battery is long dead and the fiddler is buried. {B} danced anyway last night "
     "between the cots in the dark, to {B}'s own humming, with a partner I won't name because I wasn't meant to see. "
     "It was a bad dance and a slow one. A third person came in for a blanket, stopped, and went out again with "
     "nothing. I can't say I blame the blanket."),
    ("*", "love", "{A} GAVE {B} THE KEY",
     "{A} pushed {A_item} into {B}'s hand without a word of explanation. When {B} tried to give it back, {A} just "
     "folded {B_his} fingers shut over it. {B} has carried it a week and says it's heavier than it looks. Every time "
     "{B} reaches into a pocket and feels it there, {B_he} {B_is} reminded how much was trusted with {B_him}. I "
     "doubt it opens anything."),
    ("*", "love", "THE HOLE IN THE ROOF",
     "The roof leaks over their corner, and instead of patching it the two of them moved the bunks to the dry side "
     "and left the hole open. On a clear night there's a strip of stars through it. They lie head to head and name "
     "the ones that move. Probably planes, or satellites. They say ghosts. I've been told to fix that roof. I keep "
     "not getting round to it."),
    ("*", "love", "THEIR SILENCES",
     "{A} goes quiet when afraid. {B} goes quiet when angry. For months each took the other's silence for the wrong "
     "thing, and it nearly cost us a good team. Last night in the stairwell they finally said so. Short talk, huge "
     "relief. Now when one of them goes silent the other just sits there. I wish I'd known years ago. I've got "
     "people of my own I'd say that to."),
    ("*", "love", "HANDS THAT WOULDN'T STOP SHAKING",
     "{A} came back through the gate after the raid with both hands shaking. {B} crossed the whole yard without "
     "slowing down and took them in {B_his} own. People stared. I did too, I'll admit it. They stood there until the "
     "shaking quit and neither of them noticed us. Fine by me. Somebody ought to be allowed to be that tired in "
     "front of everybody."),
    ("*", "love", "{A} AND {B} TALK ABOUT AFTER",
     "They've started talking about after. Half joking, like it had a postal address: a house, a window, a dog that "
     "never bit a stranger. {A} lays out the rooms and {B} adds a door. It's a game and it isn't. Neither one says "
     "what they'd be doing in that house. I think they're afraid to say it out loud in case it hears. I'd like to "
     "see the dog."),
    ("*", "love", "ONE CUP, TWO TURNS",
     "Night shift gets one cup, so {A} and {B} have a rule: a swallow each, passed back and forth. It means the "
     "other is awake. It means {A} holds on to the cup in the cold, and {B} holds on for the whole hour in between. "
     "In the morning the dregs are shared. The cook has offered to find them a second cup. They both said no."),
    ("*", "love", "BACK TO BACK",
     "{A} and {B} sleep back to back now, the old trick from the road, so nobody can come at them from behind. At "
     "first it was tactics. These days {A} wakes if {B} turns over, and {B} reaches out in sleep to check {A} is "
     "still there and finds {A_his} hand already waiting. Nobody says anything. I put it down here so someone knows "
     "later it wasn't only tactics."),
    ("*", "love", "THE SCAR AND ITS STORY",
     "{B} has a long white scar across the ribs that nobody had ever seen. {A} saw it by accident in the washroom "
     "and looked away. {B} told {A} anyway, in a flat low voice: the night, the road, the blade. It was the longest "
     "{B} has talked in a year. When it was over {A} kissed the scar once and put {B}'s shirt back on. I only heard "
     "it because the washroom walls are plywood."),
    ("*", "love", "WHAT THEY TAKE TO THE ROOF",
     "On cold clear nights two of ours take a blanket and a candle stub up to the roof and sit with their legs over "
     "the edge, watching the dark streets for anything that moves. Mostly nothing does. It's their one hour. They "
     "wouldn't swap it for the fire, I'm sure of that, and I've stopped asking who covers their dinner. It's me."),
]

POOLS["love.wed"] = [
    ("W", "love", "MARRIED UNDER THE FLOODLIGHTS",
     "They got married on the ramp under the east floodlights, because it's the only place in the stadium with "
     "enough light to see each other's faces. A dog handler tied a leash cord round their wrists and the rings were "
     "hammered out of a bent bolt. Half the Wolves who came to watch had come to complain about the noise. They "
     "stayed to clap. I counted the generator hours afterward. Isaac let it go."),
    ("W", "love", "THE RADIO READ THE VOWS",
     "We have no priest in the stadium, so the radio operator read the vows into the handset one clause at a time "
     "and the couple repeated them in the signal room with the dial lit green between them. Out in the dark a patrol "
     "must have heard, because they answered with three clicks. That's all the congratulation the night had to give. "
     "I think it was enough."),
    ("W", "love", "BEANS AND BUNKS",
     "They pushed two bunks together in the tunnel and called it a ceremony. The cook made stew with the last tin of "
     "peaches in it, and the kennel master gave a speech that was mostly about a dog. They were married by nine and "
     "asleep by ten, because the day had been long and raids start early. Nobody got a day off. I think that's the "
     "most Wolf thing I've ever seen."),
    ("W", "love", "ISAAC SIGNED IT IN CHALK",
     "Isaac signed the wedding, because someone had to, with a stub of chalk on the concrete wall: two names and a "
     "short line between them. He said it was the first wedding in the stadium register in three years. The couple "
     "stood in their one clean shirt apiece and didn't look at the chalk. They looked at each other. I'll copy the "
     "names into the book tomorrow, before the rain gets at the wall."),
    ("W", "love", "THE KENNEL MASTER MARRIED THEM",
     "The kennel master has never married anybody and said so before doing it anyway, in the straw of the whelping "
     "pen with a litter of pups chewing on everyone's bootlaces. The kennel master asked the couple whether they'd "
     "keep each other warm, fed and out of trouble. They said yes to all three. The pups gave their own opinion. "
     "Best ceremony I've been to, and I've been to two."),
    ("S", "love", "BLESSED AT LOW TIDE",
     "The Elders blessed the couple on the shingle at low tide, with the sea gone so far out that the whole shore "
     "lay open under the sky. A thumbprint of salt on each forehead, a whistle from the oldest woman, and then "
     "everybody walked out across the wet sand to the water's edge and turned round, together, to face the island. I "
     "stood at the back with the children. I'm glad I saw it."),
    ("S", "love", "SALT AND ASH",
     "The Elder held salt in one hand and ash in the other: the faithful take both, the sting and the cleaning. The "
     "couple each rubbed a pinch into the other's palm. Then a whistle ran along the cliffs, watchpost to watchpost, "
     "and the island knew."),
    ("S", "love", "WHISTLES FOR THE TWO OF THEM",
     "The whole village stood on the shore and whistled the long low note of welcome, the one we keep for the "
     "returning dead and, now and then, for the newly joined. It went on a long time. The couple held hands in the "
     "middle of it and didn't know where to look. The Elder laid a hand on each of their cheeks, over the scars."),
    ("S", "love", "THE CORD AND THE KNOT",
     "The oldest woman in the village bound them with a cord of nettle fibre, one loop for each and a knot between. "
     "A knot is only as strong as the two who tie it, the old woman told them. Then the cord was cut and each took "
     "half. They hang the halves above the bunk now. Everybody agrees it's the best-made thing in the cottage."),
    ("S", "love", "A VOW BEFORE THE NAME",
     "They made their vow facing the cliff where the Prophet's name is cut in the rock. Plain stone, plain hand, a "
     "short vow. The sea was too loud for anyone to hear it. They didn't need us to. They've said it a hundred "
     "times."),
]

POOLS["love.rift"] = [
    ("*", "love", "THE CRACKED RIB RAID",
     "They fought in the cold room behind the kitchen in low furious voices, because the walls are thin and "
     "everybody listens. {B} wanted {A} to skip tomorrow's raid with that cracked rib. {A} said somebody had to go. "
     "Neither said what they meant, which was I can't do this without you. {A} went out at dawn and {B} carried the "
     "pack to the gate without once looking at {A}. I think {B} is right and {A} is also right. That's the problem. "
     "They'll be back by the weekend if the weather holds. I've told the gate to watch for {A} first and send word "
     "the minute {A} shows."),
    ("*", "love", "THE UNFINISHED SENTENCE",
     "{A} started a sentence at supper and didn't finish it, and {B} finished it for {A_him}, wrongly and loudly, in "
     "front of everyone. We ate in studied silence. Afterward each went to opposite ends of the building. It took "
     "three days, a cup of soup left on a windowsill and one very small apology to fix it. Next time, finish your "
     "own sentences, both of you."),
    ("*", "love", "WHO GOT THE LAST BOOTS",
     "There was one decent pair of boots in the camp and each of them wanted the other to take it. It began as a "
     "joke, turned into a row, and ended up vicious, about whose feet were worse. They haven't spoken for two days. "
     "Meanwhile a stranger walked off with the boots. A new arrival, no questions asked. They sat on the same crate "
     "tonight, looking at the empty hook. I could have done something. I was busy."),
    ("*", "love", "{B} SAID A CRUEL THING",
     "{B} said something cruel about {A_item} and what it's worth. In the heat of a fight, but it was said. {A} went "
     "white and didn't shout, just walked out into the yard and stood in the cold until {B} came out after. {B} "
     "would have given a year to take it back. They've been very careful with each other since. It's worse than "
     "shouting. Somebody say sorry soon, I'm tired of tiptoeing."),
    ("*", "love", "THE ARGUMENT ABOUT AFTER",
     "They'd always joked about after and never talked about it. Last night it turned into a real conversation. {A} "
     "wants to stay. {B} wants to go. Neither would give way. They didn't sleep back to back, and this morning "
     "neither one said the other's name until supper, and then only to ask for the salt. This is not a small thing. "
     "If one of them leaves, the other stays, and I don't want either to do it. I'm not taking sides. If either one "
     "asks me to, I'll tell them to go and sit at the gate with the dog."),
    ("*", "love", "THE ONE DOOR THAT WORKED",
     "We don't have many good doors. {B} slammed the one that did work, a thing of plywood, and it came off a hinge. "
     "{A} stood in the draught and laughed in spite of everything. {B} came back in to demand what was funny, and "
     "the fight, which was about something real, never got properly started again. I'm going to need that door fixed "
     "by tomorrow."),
    ("*", "love", "SILENCE AT THE GATE",
     "After the fight, {B} stood at the gate for the whole evening watch and wouldn't look round. {A} took the far "
     "end. The guard dog trotted back and forth between them, confused, and eventually just sat down in the middle. "
     "At changeover the two of them had to walk past the dog together, and that was that. We owe the dog a bone."),
    ("*", "love", "WHAT NEITHER WOULD TAKE BACK",
     "It was a hard thing said and neither of them has taken it back. They keep working side by side, handing each "
     "other tools, swapping shifts, civil as strangers. The whole camp is watching and not saying so. You can love a "
     "person and not forgive them. It seems that's what this is. {A} sleeps by the door now, and {B} leaves the lamp "
     "on."),
]

POOLS["kin.par"] = [
    ("*", "par Bkid", "THE CROOKED FRINGE",
     "{A} cut {B}'s hair tonight with the kitchen scissors under the one good lamp, and the fringe came out crooked. "
     "{B} said so. {A} said the crooked side is the side the wind comes from and no raider needs to see it. {B} "
     "laughed, then went quiet, because a lock of {A}'s own hair had dropped into the cuttings, and it was grey. "
     "None of us had noticed that."),
    ("*", "par Bkid", "WHAT A PIZZA WAS",
     "{B} asked what a pizza was, so {A} built one out of flatbread, tomato paste and cheese from memory. {B} said "
     "it wasn't a pizza. {A} said it's the closest anyone alive can make. {B} said that was the problem."),
    ("*", "par Bkid", "THE COUGH",
     "{B} has been hiding a cough in a pillow for two nights. A dry little one. {A} knew by the second night. This "
     "morning {A} scratched a list in the dirt of the yard: warm the room, find honey. By evening there was a honey "
     "jar on {B}'s shelf with {A}'s name scratched in the lid. Where {A} found honey in the middle of winter I will "
     "not ask."),
    ("*", "par Bkid", "THE CRATE AT THE WALL CHECK",
     "{B} stood on a crate at wall check so {B_his} head came up to {A}'s shoulder, and {A} said nothing. Everyone "
     "who passed looked. Each one was thinking of somebody who once let them stand on a crate, you could see it."),
    ("*", "par Bkid", "NOT WAITING AT THE GATE",
     "{B} was at the gate when the raid party came in, not waiting, just checking the latch for the fourth time. {A} "
     "slowed to a walk so nobody could say {A} had run. {B} took {A}'s pack. I left them to it."),
    ("*", "par Bkid", "HOLD THIS",
     "Before the raid {A} gave {B} {A_item} and told {B} to hold on to it until {A_he} came back. It's heavier than "
     "{B} thought. {B} sat on the doorstep with it on {B_his} knees all afternoon and wouldn't put it down once. "
     "When {A} came through the gate {B} was still there. Nobody had the heart to tell {B} that supper had been "
     "served an hour ago."),
    ("*", "par Bkid", "THE DOG WITH ONE PAW",
     "{B} woke from a nightmare and {A} told the story about the dog that found its way home, only in {A}'s version "
     "the road was shorter and nobody died on it. {B} noticed. {B} said the dog would have lost a paw. {A} said all "
     "right, one paw, and carried on, and {B} was out before the dog got there. I have never heard that story told "
     "the same way twice."),
    ("*", "par Bkid", "BOOTLACES",
     "{B} tied {A}'s bootlaces to the chair while {A} dozed, then froze. {A} woke, looked at the laces, looked at "
     "{B}, and untied the chair with dignity. Then {A} tied {B}'s to the table. Best afternoon of the winter."),
    ("*", "par Badult", "THE BETTER SHOT",
     "{B} is the better shot now. Both of them know it and neither says so. At the range today {A} stood a pace back "
     "with arms folded calling the wind, {B} called it half a point different, and {B} hit. {A} nodded once. That's "
     "all. Tell me that isn't bigger than most weddings. We've had two weddings this year and nobody nodded."),
    ("*", "par Badult", "POCKET CHECK",
     "Every morning before a raid {A} still pats down {B}'s pockets: water, bandage, spare lace. {B} stands still "
     "for it. It's the one job {A} is sure of in this camp, so nobody is going to tell {A} to stop."),
    ("*", "par Badult", "THE COAT IS MENDED",
     "{B} mended {A}'s coat tonight and found old stitches in the cuff, tiny and even, {A}'s own work from when {B} "
     "was a kid. {A}'s hands shake now. {B} said the old stitching was still holding."),
    ("*", "par Badult", "THE BRIDGE RAID BAG",
     "Argument at the gate this morning. {A} said {B} wasn't going on the bridge raid, {B} said {B_he} {B_was}, and "
     "it ended with {A} packing {B}'s bag anyway: a bandage on top, a bit of bread, and the lucky stone out of "
     "{A_his} own pocket. At the gate {A} said be careful, the way you'd say it to a soldier, and {B} said it right "
     "back. They're both going to be unbearable tonight whichever way it goes. The bridge raid is tomorrow. {A} "
     "hasn't slept. I offered to keep an eye on {B} out there, then thought better of telling either of them."),
    ("*", "par Badult", "THE OTHER PARENT",
     "Fever, no sleep, and {A} finally talked about {B}'s other parent tonight: the name, the laugh, one small "
     "cruelty and one large kindness, how the two of them walked out of the zone together. {A} had never said any of "
     "it before. {B} listened with a blank face and said nothing. In the morning {B} washed up without being asked, "
     "which is as much as {B} will ever say."),
    ("*", "par Badult", "KNEES",
     "{A} and {B} patched the roof today. {A} came down the ladder wincing on every rung and announced the knees "
     "were fine. They are not fine. Somebody else is doing the next roof."),
    ("*", "par Badult", "WHO CARRIED THE PACK",
     "Coming back from the long walk {B} took {A}'s pack without asking and slung it on the front of {B_his} own. "
     "{A} opened {A_his} mouth, then shut it. Nobody said anything for the last two miles. At the gate {A} said "
     "thank you, very stiff, to nobody in particular. I was right behind them and I'll admit I was jealous. Mine "
     "stayed on my own back."),
    ("*", "par", "THE GOOD HALF",
     "{A} gives {B} the bigger half of the bread every day and says {A_he} {A_has} already eaten. {B} stopped "
     "believing that at nine. They've never talked about it. Tonight {B} broke the loaf, took the small piece and "
     "put the big one in front of {A}. Then waited. {A} ate it. The whole table suddenly found their bowls very "
     "interesting."),
    ("*", "par", "THE THREE WORDS",
     "Before every raid {A} says the same three words at the door. {B} has never said them back. This morning {B} "
     "did. {A} stopped with a hand on the frame, nodded, and went out. I'm not writing the words down."),
    ("*", "par", "A JOKE WITH NO PUNCHLINE",
     "{A} and {B} have a joke from their old camp with no punchline, just a phrase and a look. They use it at "
     "funerals, mid-fight, at supper. I asked what it meant and they laughed too hard to tell me."),
    ("*", "par", "TAKEN FOR SIBLINGS",
     "A newcomer asked if {A} and {B} were siblings and neither corrected it. {A} was pleased. So was {B}, and "
     "annoyed about it. By the end of supper the newcomer had worked out it wasn't true and kept quiet. Smart."),
    ("*", "par", "THE STOVE CAN WAIT",
     "{A} sat by {B}'s bunk tonight, again. {A} has done it since {B} was small and denies it every time somebody "
     "mentions it. I looked in from the corridor. {B} was out cold, face slack, and for about a minute {A} looked "
     "like somebody with nothing to be afraid of. Then {A} got up and went to see to the stove, because the stove "
     "isn't going to fix itself."),
]

POOLS["kin.sib"] = [
    ("*", "sib", "TWO TINS MISSING",
     "Two tins of beans gone from the store this week. {A} took one for {B} and {B} took one for {A}, and I worked "
     "that out from the grinning. I'm not reporting it. The cook can."),
    ("*", "sib", "ONE VOICE ON THE RADIO",
     "The radio operators can't tell {A} and {B} apart any more and have stopped asking who's speaking. Same flat "
     "way of saying a number, same breath before bad news. {B} once picked up a call meant for {A} and said it was "
     "fine, while {A} was home asleep. It was fine. Nobody got hurt. Nobody ever worked out how {B} knew."),
    ("*", "sib", "WHO IS THE BETTER SHOT",
     "They've competed since childhood and still do. At the range today the new people watched {A} and {B} shoot in "
     "turn, not talking, not missing by more than a hair. Ten rounds each and the two targets look identical. The "
     "tally is on the barrel wall and neither will let the other see the numbers. I want to see the numbers."),
    ("*", "sib", "THE KNEE",
     "{B}'s left knee has a scar from the fence {A} dared {B} to climb, eight stitches, and {A} still knows every "
     "one. In the cold {A} always turns up with a warm stone wrapped in cloth. Nobody's said a word."),
    ("*", "sib", "THE BUNK THEY SPLIT",
     "There is one bunk and two of them, and an old rule: you have it by night if I have it by day. {A} and {B} have "
     "kept it for years and the rest of us know to leave the bunk made. Whoever comes in first finds it still warm "
     "and says thank you to the empty room. Someone suggested putting another bunk in. We said no."),
    ("*", "sib", "THE ONE TIME {B} WAS RIGHT",
     "In twenty years {B} has been right about something exactly once, and it was this: {A} should not have taken "
     "the bridge. {A} is in the infirmary with a cracked collarbone. {B} walked in and opened {B_his} mouth. \"You're "
     "going to enjoy this,\" {A} said. {B} did, hugely, for a long time. I stayed to listen. Best thing I've heard "
     "all week."),
    ("*", "sib", "THE LETTER",
     "{A} and {B} each wrote half a letter to the dead. {A} had no words for the bad part and {B} had none for the "
     "good. They put the halves together on a flat stone under a smaller stone and sat there. They didn't read it "
     "out. They'd both written the same last line, they said. I asked once what it was. I won't ask again."),
    ("*", "sib", "COVERING",
     "{A} broke the rule about leaving the post. {B} told the watch it was {B}, and took the double shift. Last "
     "month it went the other way round. They keep a ledger nobody else can read, debts both directions, never "
     "closed. I only know because the watch lead asked me to find out who really left the post, and I can't make the "
     "sums come out."),
    ("*", "sib", "WHO'S THE BIG ONE",
     "At the checkpoint the guard looked from {A} to {B} and asked which of them was in charge. {A} is older, {B} is "
     "taller, and nobody has ever settled which counts as the big one. They answered at once, with the same word. "
     "The guard wrote it down."),
    ("*", "sib", "THE NIGHT THEY NEVER MENTION",
     "There was a night, years back, that neither of them has ever brought up. Both know. It sits at every meal like "
     "a third person. Tonight {A} asked {B} to pass the salt, {B} did, their fingers touched, and for once nobody "
     "looked away. What the night was, I couldn't say. I doubt I was meant to see this either."),
    ("*", "sib", "THE KNIFE AND THE STONE",
     "{A} gave {B} the knife tonight. No ceremony, just held it out flat on the hand. The handle is worn smooth from "
     "two lifetimes of use. {B} took it, weighed it, and gave {A} something back: a small blue stone from the river. "
     "They sat there a good while with that between them. I'd come in late and missed whatever was said. Not much, "
     "I'd guess."),
    ("*", "sib", "COLD BOOTS",
     "{B} filled {A}'s boots with cold water as a joke and {A} walked all the way to the gate before noticing. It "
     "would have been funny if the infected hadn't been ten yards from the fence. Afterwards the two of them sat in "
     "the cellar with their feet in the same basin, in a cold, murderous good humour. I told {B} the next joke gets "
     "a week of latrine duty."),
    ("*", "sib", "BACK TO BACK",
     "The pair that went down the stairwell on the raid fought it back to back, each covering the other's blind "
     "side, not a word through the whole fight. They've done it that way since they were small. Afterwards, bleeding "
     "and winded, they slumped against opposite walls and started laughing. I came in after and found them like "
     "that. Both are in the infirmary now, both still giggling. The medic wanted them to lie down. They told the "
     "medic to go and bother somebody sick. I like those two a great deal and I'll never tell them so."),
    ("*", "sib", "CRACKER CAKE",
     "Their last remembered birthday had a cake made of crackers, so every year they stack something and light it. "
     "{A} brought three crackers and a stub of candle, {B} pretended to be surprised, and I got a stale cracker. I "
     "felt honoured."),
    ("*", "sib", "WHO FEEDS WHO",
     "{A} has been feeding {B} for so long, even now that {B} can feed {B_himself}, that the camp forgot which of "
     "them is the older. At supper {A} pushed over the bowl. {B} pushed it back. They looked at it as if it were a "
     "map for a bit, then each ate half, loudly, with no more discussion. I've given up trying to work out which one "
     "is in charge of the other."),
    ("*", "sib", "THEIR TELLS",
     "{B} knows when {A} is lying: {A} touches {A_his} ear. {A} knows when {B} is scared: {B} stops blinking. They "
     "use it. Across a crowded room {A} touches an ear, {B} nods, and the negotiation is over before anyone has said "
     "a word. I've been watching {A}'s ear in every trade since. It hasn't helped me once."),
    ("*", "sib", "THE ROOM WITH ONE WINDOW",
     "The two who share the room with one window sit either side of the sill on the grey days, not talking, watching "
     "the wet street. It's a comfortable quiet. I asked one of them about it once and was told it's the same quiet "
     "they had as children, in another room, in another life. I've stopped walking through when they're in there."),
    ("*", "sib", "THE SHOULDER",
     "{B} missed twice on the range, which never happens. {A} came up behind, said nothing, set {B}'s shoulder a bit "
     "lower, and the third shot went home. Neither has mentioned it since."),
    ("*", "sib", "A CUP OF TEA",
     "Years ago on the road {A} carried {B} half a mile on a broken leg, through snow. They have never talked about "
     "it. Tonight {B} put a cup of tea by {A}'s elbow and {A} drank it. That was the conversation."),
    ("*", "sib", "THE ONE DOOR KEY",
     "One door key is all that's left of the old house, and {A} and {B} both wanted it. {A} won and wears it on a "
     "string. {B} asks to hold it every few days and {A} always counts to sixty. I've timed it."),
]

POOLS["kin.elder"] = [
    ("*", "Aelder Bkid", "A TUESDAY",
     "{B} asked {A} tonight what a Tuesday was, and {A} put down the knife and thought about it. Not a day of the "
     "week, {A} said, a feeling: the part where nothing happens. You get up, the buses run, you complain about it, "
     "and the whole world stands still for you to complain in. {B} frowned. It sounded to {B} like an awful place. I "
     "think {A} wished {A_he} could go back. {A_He} didn't say so. I'd have asked more myself, but the knife was in "
     "{A}'s hand and a knife makes you wait. Later I heard {B} trying to explain a Tuesday to one of the little "
     "ones, and getting it all wrong, and they both laughed. At least that part of the old world is not lost: a bad "
     "explanation."),
    ("*", "Aelder Bkid", "THREE KNOTS",
     "{A} taught {B} the three knots that matter: bowline, clove hitch, and the one for tying a splint. {A}'s hands "
     "are so stiff it took a full minute to close them round the cord. {B} got it first go and was very pleased with "
     "{B_himself}. {A} told {B} the knot is nothing, the hands are the thing, then held them out so {B} would warm "
     "them. {B} did."),
    ("*", "Aelder Bkid", "THE FISH STORY, AGAIN",
     "Twelve times now {B} has heard {A}'s story about the fish nobody caught, the one in the lake behind the house "
     "before the Outbreak. The fish has a name. I won't write it down, it'd spoil it. Tonight {B} corrected the "
     "ending and {A} said the ending was true, so {B} sat down for a thirteenth time. I'm starting to think the "
     "ending changes depending on who's listening."),
    ("*", "Aelder Bkid", "THE OLD SONG",
     "{A} sings {B} the same song every night now, with the words in the wrong order. {B} has learned it that way. I "
     "told {B} it isn't right and {B} said that's how it goes. Fine."),
    ("*", "Aelder Bkid", "WHERE TO HIDE",
     "{A} walked {B} through the hiding places today: the crawlspace under the stairs, the dry cistern, the cupboard "
     "behind the boiler. In case the infected get through the fence. {A} didn't say why {A} was only showing them "
     "and not using them, but it's because {A} can't run anymore. {B} knew. {B} learned all three without a word. "
     "Somebody should clear the junk out of those spots. I went and looked at the cistern afterwards. It's full of "
     "rubbish. Somebody needs to clear it before it matters, and it'll be me, because I opened my mouth."),
    ("*", "Aelder Bkid", "SEEDS IN A PAPER BAG",
     "{A} showed {B} the seed bag this morning, the one {A} has carried since before the Outbreak. Tomato, bean, and "
     "a flower {A} never knew the name of. {B} held one in the palm and just looked at it, they're tiny. {A} said "
     "that's what a promise looks like, and put it back. I'd like to plant some of them when the ground thaws. If "
     "they're even alive, which nobody has said out loud. The flower worries me most. {A} swears it's blue. I have "
     "my doubts, but I'll water it anyway when the time comes."),
    ("*", "Aelder Bkid", "READING LESSONS",
     "{A} never learned to read properly and {B} is still learning, so this afternoon the two of them took a torn "
     "kids' book and went through it word by word. {A} got a lot wrong. {B} corrected {A} very seriously, like a "
     "schoolteacher, and {A} let it happen. By the last page they were reading out together. {A} says it wasn't a "
     "good afternoon. I was in the next room, so I know that's a lie. A kid teaching an old hand to read does this "
     "camp more good than most of what we get up to. We could use more afternoons like that."),
    ("*", "Aelder Bkid", "COLD HANDS",
     "It got cold tonight and {B} put {A}'s hands under the blanket against {B_his} own stomach until they warmed "
     "up. {A} used to do exactly that for {B}, back when {B} was little, though {A} would never admit it. They sat "
     "there and the stove ticked. {A}'s hands were blue when they started. I'm taking an extra armful of wood to "
     "that corner and anyone who wants to argue can come and find me. The old ones in that corner get the second "
     "blanket first from now on. I'll take the complaints, and there'll be some."),
    ("*", "Aelder Bkid", "THE CHILD ON THE BICYCLE",
     "{A} keeps a photograph of a child on a bicycle, and {B} found it tonight in the pocket of {A}'s coat. {A} said "
     "it was nobody, then said it was someone. {B} didn't ask. {B} sat down on the floor next to {A}'s knee, and "
     "after a minute {A} began to tell the whole story. I left them to it. I'm not going to repeat what I overheard "
     "and I won't write it down. I won't say who the child was, because I do not know, and I did not ask. The point "
     "is the story took the whole night, and when it was done {A} slept better than anyone in the camp. In the "
     "morning the photograph was back in the coat, and {B} had tucked it in properly."),
    ("*", "Aelder Bkid", "EVERYTHING BEFORE THERE'S NO MORE TIME",
     "{A} wants to teach {B} everything before time runs out: the plants, the knots, the old words for things, how a "
     "lock turns, how to be quiet. There is too much, and {B} is too young. {A} sits and watches {B} learn it "
     "anyway, with the stubbornness of somebody who has decided to remember. I'll ask {A} to teach me too. I'm "
     "slower than {B}. But I'm here. The knots came easiest. The plants are harder, because half the old names do "
     "not match the ones we use now, and {A} is patient about that, which I would not have guessed. They are on the "
     "third lesson of the day when I write this, and it is not yet noon."),
]

POOLS["fri.old"] = [
    ("*", "fri", "THE NAME FROM THE SCHOOLYARD",
     "{B} is the only one in camp who still calls {A} by the old nickname, a stupid soft thing from a schoolyard "
     "that doesn't exist any more. {A} would hit anyone else. At the gate today, with a pack on {A_his} back and a "
     "dead Runner at {A_his} feet, {B} said it quietly and {A} turned round grinning like a kid. I'm not going to "
     "write it down. I was told I'd lose a tooth."),
    ("*", "fri", "THE STORY THEY GET WRONG",
     "{A} and {B} tell the story of how they met about once a month and it changes every time. The dog gets bigger, "
     "the wall higher, the enemy uglier. Only the two of them know the real one had no dog at all."),
    ("*", "fri", "THE JAR OF HONEY",
     "Overheard tonight: two of ours telling how they each stole the same jar of honey from the same shelf on the "
     "same night, years before the camp, and ran into each other in the dark in the hall. First thing they ever "
     "shared, they said. Also the last time either of them was properly scared of being caught. That's optimistic. "
     "They haven't met our cook."),
    ("*", "fri", "TWENTY SECONDS OF NOTHING",
     "The radio went dead for twenty seconds tonight, which is longer than anybody can stand. {A} didn't say a word. "
     "Neither did {B}. They looked at each other across the room, the same exact look, twenty years of not needing "
     "to explain. Then the radio crackled and they both breathed out together. I breathed out a second late. So did "
     "everyone."),
    ("*", "fri", "THE BET ABOUT THE NEEDLE",
     "{A} and {B} have bet for ten years on whether the Space Needle is still standing. On the roof tonight {A} "
     "pointed at a thin shape in the haze and {B} said it might be a crane. They called it a draw and agreed never "
     "to check."),
    ("*", "fri", "BACK TO BACK AFTER A RAID",
     "After a bad raid {A} and {B} sit back to back on the cellar steps with their heads together. It's from the old "
     "days and nobody ever explained it. They don't speak. Then {A} gets up, and {B} gets up, and they go to supper."),
    ("*", "fri", "THE ARGUMENT ABOUT WHO WAS BRAVE",
     "{A} and {B} take turns being the brave one. It was never agreed. One goes first through a door, and next time "
     "the other does, and it has run so long that when {A} froze at a stairwell today, {B} said quietly, \"It's your "
     "turn,\" and {A} went. It's a joke. It's also a lifeline. I wish I had a system like that."),
    ("*", "fri", "THE JACKET NEVER RETURNED",
     "{A} lent {B} a jacket in the second summer and never asked for it back. It's more patch than jacket now, and "
     "{B} wears it on the long raids. Neither wants it unpicked."),
    ("*", "fri", "COUNTING WINDOWS",
     "In the rain on the raid, crouched under a ruined awning, {A} said \"eleven.\" {B} said \"eleven.\" They've counted "
     "the windows of every block they've hidden in since they were small. I counted twelve, and kept it to myself."),
    ("*", "fri", "WHAT THEY TOLD THE STORES",
     "{B} lost a pack. {A} told the stores keeper it went in the same raid as {A_his} own. It didn't. The keeper "
     "wrote it down anyway, gave them a long look and a replacement, and the pair of them made it to the stairs "
     "before they laughed."),
    ("*", "fri", "THE FUNERAL THEY LAUGHED AT",
     "At the burying of someone they both loved, {A} and {B} were hit by the same terrible joke, about the dead "
     "man's snoring, and stood at the back shaking with their faces hidden. Everyone thought they were weeping. In a "
     "way they were."),
    ("*", "fri", "WHAT THEY CALLED THE GREY COAT",
     "{A} and {B} have a name for the grey coat in the cellar, a dead man's coat that keeps turning up on whoever "
     "loses the dice. Nobody else knows the name. They greet each other in the yard by it, and the new recruits look "
     "from one to the other as if they'd walked in on a secret religion. I lost the dice last week. The coat is "
     "itchy."),
    ("*", "fri", "SEATS NEAREST THE DOOR",
     "Two of our oldest hands always take the seats nearest the door, one on each side, and have for as long as "
     "anyone remembers. We worked out why long ago. From those seats you can see every face in the room and be "
     "outside in two strides. They still sit there on the warmest nights, long after it stopped mattering. Or it "
     "hasn't stopped mattering and I just haven't noticed."),
    ("*", "fri", "THE LIE ABOUT THE WOUND",
     "{B} hid a cut on the forearm, a clean one from wire, nothing worse, and {A} was the only one who noticed. {A} "
     "kept quiet for a day. Then at the evening meal {A} pushed back {B}'s sleeve in front of everyone and said, "
     "\"Look, it's nothing, see?\" The whole room breathed out. I'll say this for {A}: nobody else could have done "
     "that, and {B} wouldn't have let anyone else."),
    ("*", "fri", "THE LAST CIGARETTE",
     "{A} and {B} have kept one cigarette between them for three years, in a tin, a joke and a promise, to be shared "
     "on the day they were safe. Today {A} opened the tin. It had gone to dust. They looked at the dust for a long "
     "time. Then {B} laughed, and {A} did, and they ate their bread instead. I won't pretend I hadn't hoped to be "
     "there when it was lit. Safe is a long way off, I think."),
    ("*", "fri", "THE ONE WHO WENT BACK",
     "Years ago {B} went back for {A}, and neither speaks of it. But when the others sit round the fire telling "
     "their heroes, {A} raises a mug an inch across the flames and {B} raises one back. That's the entire speech."),
    ("W", "fri", "THE DOG THEY SHARED",
     "The ugly brindle dog at the kennels was given to both {A} and {B}. They fought over it for a week. Then it "
     "saved both of them at the south fence, and now it sleeps between their two bunks, snoring, and each swears "
     "it's theirs."),
    ("W", "fri", "THE RADIO CODE",
     "Two of ours have a radio code of their own, a tap-tap-pause that means I am here, and nobody else in the "
     "Wolves understands it. On long night patrols they use it instead of talking. Isaac himself asked them once "
     "what it meant, and both said, with perfectly straight faces, that it was nothing. He let it go. I'd have liked "
     "to see his face."),
    ("S", "fri", "THE WHISTLE ONLY THEY KNEW",
     "{A} and {B} have a whistle from before the island, three short notes and a fall, that no Elder ever taught "
     "them. They use it across the shingle at dusk, softly, so it sounds like a bird. It harms no one. I've heard it "
     "and never told."),
    ("S", "fri", "THE PRAYER THEY GOT BACKWARDS",
     "Two of the village learned the evening prayer together as children and got the last two lines backwards, and "
     "nobody ever corrected them. When the village sings it they sing their version, under their breath, a beat "
     "behind. An old woman once caught them at it, said the Prophet would have laughed, and let them finish."),
]

POOLS["rival"] = [
    ("*", "", "THUMB OR CUP",
     "{A} measures the water ration with a thumb and {B} measures it with a cup, and neither will admit the other's "
     "way is right. They stand at the barrel every morning like duelists. This morning the cook finally scratched a "
     "mark on the inside with a knife, exactly halfway between the two methods. Both of them hate it, which means "
     "it's fair."),
    ("*", "", "THE ONE WHO HUMMED",
     "{A} hums while working and {B} can't stand it. So {B} started banging a pot in time to drown it out, and {A} "
     "hummed louder. This has gone on three weeks. The camp can tell the day's mood by the noise coming from the "
     "kitchen. Nobody has dared tell them they're actually in tune, and nobody will, because I've threatened to move "
     "them out to the shed. Last night I caught myself humming it."),
    ("*", "", "THE BEST CORNER",
     "There's exactly one dry corner in the long room. {A} claimed it, then {B} moved in right beside it, and "
     "neither said a word. They lay a foot apart all night with their backs turned like two cats on a wall. In the "
     "morning each swore the other had snored, and each was right, because I was awake for it. The cold's coming and "
     "the corner won't stay dry, so I give them a week."),
    ("*", "", "WHO TOLD THE CAMP",
     "{A} told everyone that {B} snores. {B} told everyone that {A} talks in {A_his} sleep, and says things that "
     "can't be repeated. By the end of the week the camp had split down the middle, and a visitor couldn't work out "
     "why half the room whispered whenever the other half walked past. I'm leaving it alone until somebody gets "
     "hurt."),
    ("*", "", "THE SALT BETWEEN THEM",
     "At table {A} and {B} won't pass each other anything. The salt goes round through a third person, then a "
     "fourth, and arrives a minute late. People have started rearranging the seats so the two of them are far apart, "
     "and the whole camp watches them pick their way down opposite sides of the long table. It's the best "
     "entertainment we have. It also wastes ten minutes of every meal and the soup goes cold, so somebody should end "
     "it. The cook says there'll be two salt pots on the table from tomorrow. That's the right answer, and I'll tell "
     "the quartermaster."),
    ("*", "", "SCORES ON THE BARREL WALL",
     "They shoot against each other at the range every evening, and the scores are written in chalk on the barrel "
     "wall, and lately someone changes them in the dark. {A} accused {B}. {B} accused {A}. A week of that, and then "
     "a child with a rag rubbed the whole wall clean. Both of them had to start again from nothing, and they've been "
     "sullenly polite ever since. It's the best result we could have hoped for."),
    ("*", "", "THE ACCUSATION",
     "{A} said {B} took a tin. {B} said {A} mislaid it, being the kind of person who loses things. Two days later "
     "the tin turned up in a coat pocket and nobody could say whose coat it was. They've been holding on to a long, "
     "mutual, furious dignity ever since, until the dinner bell, which rings for everybody."),
    ("*", "", "THE SAME RAID TWICE",
     "Two of ours volunteered for the same raid to prove something to each other, and ended up pinned behind the "
     "same low wall, shoulder to shoulder, in the rain, with a Stalker working its way along the far side. Neither "
     "spoke. When it was over each walked back separately, and each reported the other's work in exact detail, with "
     "grudging accuracy. I got both reports. They matched."),
    ("*", "", "THE CATCH",
     "{B} slipped on the ice and {A} caught {B_him} by the collar before thinking, and for one second they hung "
     "there face to face, breathing steam. Then {A} let go and said, \"Watch your feet.\" {B} said, \"I was.\" Neither "
     "has mentioned it since. Both went in to supper limping a little, the same way."),
    ("*", "", "THE NICKNAME",
     "{A} has a name for {B} that is not a compliment, and the whole camp uses it now, even the children. {B} "
     "pretends not to mind. Then the night the roof came in, {B} heard {A} shout that name into the dark, hoarse and "
     "desperate, and came running, and I think that's when {B} understood what it had meant all along. {B} hasn't "
     "told {A} that. {A} hasn't said it since, not once, which tells me more than anything. If I were {B} I'd keep "
     "the name. Meanwhile the children still use it."),
    ("W", "", "THE COOK AND THE SERGEANT",
     "{A} can't stand {B}'s rules and {B} can't stand {A}'s excuses, and now the stadium kitchen is the front line "
     "between them. Pots get moved overnight. Orders are reissued to say the opposite. The kennel master is running "
     "a book on it, and the cook, who is neither of them, has quietly stopped talking to anyone. If I hear one more "
     "word about who's allowed to touch the big pot I'll take the pot to my bunk. I have asked both of them nicely "
     "twice, and now I'm done asking."),
    ("S", "", "THE SAME BENCH",
     "At evening prayer {A} and {B} always end up on the same bench, each sure it's theirs by right, and by now the "
     "faithful know to move over. They sit shoulder to shoulder through the whole chant, glaring straight ahead, and "
     "when the last note dies they stand in the same instant and go off in opposite directions. The Elders have "
     "stopped trying to separate them. It's the best-behaved quarrel on the island. I'd love to know what the Light "
     "makes of it. Only the new arrivals still try to sit between them."),
]

POOLS["owe"] = [
    ("*", "", "A CLICKER CAME DOWN THE HALL",
     "A Clicker came down the hall at {site} on {map} straight at {A}, fast and blind. {B} put a length of pipe "
     "through its face plate before it could scream. The body fell against {A}'s boots. {A} stood still, looking at "
     "the pipe, and said, \"That was close.\" {B} said it was nothing. {A} knows it wasn't, and so do I."),
    ("*", "", "THE FLOOR GAVE WAY UNDER {A}",
     "The floor at {site} went under {A} and {B} caught {A_his} wrist. They hung there a long time. When {A} was up "
     "{A} laughed and couldn't stop."),
    ("*", "", "A BRICK AND A SECOND",
     "{A} didn't hear the Stalker. {B} did, from across the room at {site}, and threw the first thing that came to "
     "hand, a half brick, which struck the creature in the ear and made it turn the wrong way for a full second. "
     "That second was enough. Afterward {A} pressed {A_item} into {B}'s palm, for no reason either would give. I "
     "think I know the reason."),
    ("*", "", "THE SHAMBLER BURST",
     "The Shambler burst at {site} and the cloud rolled over {A} before the mask was on. {B} didn't think. {B} "
     "dragged {A} up the stairs by the harness, coughing, eyes streaming, and held the door shut with both feet "
     "until the air cleared. {A} lay on the grass out on {map} wheezing and saying one word over and over, the name "
     "of the person who pulled. It wasn't a thank you, exactly. It was just the only word {A} had."),
    ("*", "", "A BELT FOR A LEG",
     "{A} went down at {site} with a wound that wouldn't stop, and {B} was on {A} in three strides, belt out, "
     "pulling the leg tight. It hurt. {A} bit through a glove. The raid carried on around them, shouting, and {B} "
     "didn't look up once. Afterward {A} found {B}'s belt in a pocket, still wet, and kept it. {B} has not asked for "
     "it back. {B} is holding up {B_his} trousers with rope."),
    ("*", "", "THE ARROW IN THE SLEEVE",
     "The arrow was meant for {A} and would have gone through, if {B} hadn't stepped into the doorway at {site} in "
     "the same breath. It tore a long gash in {B}'s sleeve and a longer one in {B_his} arm. {B} said the sleeve was "
     "ruined. {A} said nothing at all, and folded the torn cloth into {A_his} shirt. The medic has the arm in hand. "
     "Stitches, no fever. Good."),
    ("*", "", "SLAP AT THE STAIRS",
     "{A} froze on the stairs at {site}, with that wide empty stare of someone who's seen too much, and a Runner "
     "coming up behind. {B} slapped {A} across the face, hard, and the rest followed: the shove, the turn, the "
     "stairwell door slamming. In the yard {A} touched a cheek and said, \"Thanks.\" {B} said, \"Don't mention it.\" "
     "Neither of them has, and I've not heard a word since."),
    ("*", "", "{A} WENT UNDER IN A FLOODED BASEMENT",
     "The basement under {site} had flooded to the ceiling. {A} went in after a pack and didn't come back up. {B} "
     "went down on a rope. It took two tries to find {A}'s collar in the black water and a third to drag {A} up over "
     "the lip, blue and choking. After that they sat on the cellar steps and neither one spoke for an hour. We left "
     "them to it. {A} still won't go near the cellar steps, and I said that's fair. From now on a rope and a lantern "
     "go down with anyone who goes below, and somebody stays at the top with a hand on the line. Consider that an "
     "order."),
    ("*", "", "THE LINE OF THE RIFLE",
     "The sniper at {site} had a clear line on {A}, and {B} saw the glint a second before and tackled {A} flat "
     "behind a car. The round took the mirror off the door. They lay pressed together in the broken glass, hearts "
     "going, until the shadows shifted. {A} said, \"You owe me a mirror.\" {B} said, \"I'll pay it off.\" I'd put money "
     "on {B} trying."),
    ("*", "", "THE SAC IN THE AIR",
     "A Bloater's sac burst in the air over the lot at {site}, and {B} shoved {A} hard to the left, so the spray "
     "fell on a car instead. The paint blistered. The metal screamed. {A} sat down in the gravel with both hands out "
     "in front, checking every finger, while {B} stood over {A} breathing smoke and rage. Not a mark on {A}. I'd "
     "never have seen it coming either. Bloaters I'm used to. It was the speed of {B}'s hand that scared me, and how "
     "quiet it was afterwards. We're leaving the car where it is, as a warning to the next patrol."),
    ("*", "", "THE LAST ROUNDS",
     "{A} ran dry at {site} with a Runner coming through the doorway. {B} tossed over {B_his} own last magazine "
     "without looking, a clean underhand throw, and drew a knife. It was enough. It was nearly not enough. Afterward "
     "they sat and counted what was left, which was nothing, and {A} said a debt like that isn't something money can "
     "pay."),
    ("*", "", "THE RALLY POINT",
     "The rest of the party pulled out of {site} at the agreed time. {B} stayed behind at the rally point alone, an "
     "hour past the last whistle, waiting for {A}, who was lost in the stairwell and sure of dying. {A} came limping "
     "out at dusk and found {B} sitting on the kerb eating a very small apple. {A} wants to know where the apple "
     "came from. So do I."),
    ("*", "", "CUT FROM THE STRAP",
     "{A}'s pack snagged on the fence at {site} with the infected twenty feet behind, and {B} cut the strap and "
     "pulled {A} through. The pack stayed on the wire with a week of food and {A}'s only spare boots. Nobody has "
     "mentioned either."),
    ("W", "", "THE SCAR ON THE ROOF",
     "A Scar with a hammer had {A} pinned against a chimney on the roof at {site}, and {B} took the hammer in the "
     "shoulder rather than see it land. The Wolves in the street got their rifles up in time. In the infirmary that "
     "night {A} sat at the foot of the cot and said the Scars had better aim than expected. {B} said, \"Shut up and "
     "hold the lamp.\" {A} is holding it now. The Scars must be getting braver, or just hungrier. I'll want the roof "
     "watched on both sides from now on, and I'll want {B} to go and see the medic again before anyone calls it "
     "healed."),
    ("W", "", "THE WHISTLE THEY HEARD TOO LATE",
     "{A} didn't hear the Scars' whistle at {site}. {B} did, a pair of low notes from the rooftops, and shouted. Two "
     "arrows went into the doorframe where {A}'s head had been. {A} sat down in the street and looked at them. Since "
     "then {A} listens for whistles with {A_his} whole body, and thinks of {B} every time. Good habit to have."),
    ("S", "", "A DOG OUT OF THE DARK",
     "A Wolf dog came at {A} out of the dark at {site}, all teeth, and {B} met it with a hammer before it could "
     "close. The dog yelped and dropped. The Wolves' shot came a second later and missed. {A} touched the scar on "
     "{A_his} cheek and said the Prophet sent {B} that day. {B} said it was a lucky swing. I would say both."),
    ("S", "", "{B} PULLED {A} DOWN",
     "A Wolf rifle had {A} in its sights at {site}. {B} saw the flash first and pulled {A} behind the wall with the "
     "faithful's cry, three notes, which means down. Two bullets split the brick above them. {A} lay in the dust "
     "breathing hard and saying the cry over and over under {A_his} breath, almost praying. I would have too."),
]

POOLS["past.bostonqz"] = [
    ("*", "", "THE BLUE LIGHT ON THE BRIDGE",
     "\"They ran a scanner at the bridge, a blue light on a pole,\" {A} told {B} over the stove tonight, \"and "
     "everybody crossing held their breath like it could see inside.\" A man in {A_from}'s line coughed from the "
     "cold. The line stepped away from the man in one motion, the way water steps off oil. The soldiers didn't even "
     "shout. {A} says it was the quietest thing {A_he} ever saw. I'd have shouted. Maybe that's why I'm out here."),
    ("*", "", "RATION DAY IN THE QZ",
     "Tonight {A} told us about ration day in {A_from}. You stood in line from four in the morning with the card "
     "between your teeth to keep both hands free. {A} told it flat, to nobody in particular, feeding sticks to the "
     "fire: the clerk's thumb, the punch that sounded like a tooth coming out. {A_His} mother traded the wedding "
     "ring for a week of cards and never mentioned it again. That is a hard thing to hear at supper."),
    ("*", "", "LOOK FOR THE LIGHT",
     "{A} told us tonight about a poster on the school wall in {A_from}. It said LOOK FOR THE LIGHT, and under it "
     "somebody small had drawn a firefly. {A} learned to read from a scrap of leaflet that fell out of a drainpipe. "
     "{B} asked what the light was supposed to be. \"Whatever you're walking toward,\" {A} said, \"and it was never the "
     "one they meant.\""),
]

POOLS["past.olydairy"] = [
    ("*", "", "DOLLY, THE LAST COW",
     "\"We had nine cows the first winter and four the second,\" {A} told {B} tonight, with a face like a closed gate. "
     "The dairy farm outside Olympia ran on hay and arithmetic. The last cow was called Dolly. She gave milk until "
     "the end of March and everyone in the house cried when her ribs came through the hide. {A} didn't say what "
     "happened to the meat. I didn't ask."),
    ("*", "", "A SLEEPS FACING THE DOOR",
     "{A} told us tonight why {A_he} always takes the bunk with a clear view of the door, and I'm writing it all "
     "down because it explains a lot. {A_His} father built a fence round the dairy yard out of tractor tires, three "
     "high, packed with rubble. It held for years. Then one night when {A} was nine a Runner hit it in the dark. The "
     "dogs went wild, the whole house was up, and nobody went out. In the morning there was a bloody handprint on a "
     "tire, right at head height. \"That's what I remember,\" {A} said. \"How high up it was.\" Nobody is going to ask "
     "{A} to swap bunks. I've moved a crate so the view stays clear."),
    ("*", "", "THE BARN CAT",
     "{A} left {A_from} with a jar of cream, a hatchet and a barn cat that hated {A_him}. The cat outlived all of "
     "it, {A} told {B}, with an air of grievance, and died at fourteen in the straw."),
]

POOLS["past.tacomadocks"] = [
    ("*", "", "SLEEPING IN A CONTAINER",
     "{A} spent a winter sleeping in a container in the Tacoma maze, six high, with a family who shared no common "
     "language with {A}. One stove the size of a bucket. {A} told {B} how the walls rang at night with the wind, a "
     "long low note, like an organ, and how it never once scared the children. Not once. People who share one stove "
     "with strangers learn not to fear a long note."),
    ("*", "", "A HUNDRED AND FORTY RUNGS",
     "{A} used to climb the dock crane every dusk, a hundred and forty rungs, to look across the Sound. From the top "
     "you could watch the QZ fires burning across the water, small and orange, each one a house. {A} counted them. "
     "And {A} stopped climbing the night the count came out the same as the night before. {A} told us tonight, and "
     "was very calm about it."),
    ("*", "", "THE ROPE MASTER",
     "{A} told us about the dock boss in Tacoma, an old woman who ran salvage from a tugboat and taught {A} to "
     "splice rope. The dock boss had hands like knobs of scar. \"A knot is a decision,\" the dock boss told {A}, \"and "
     "the sea hates indecision.\" {A} still has the first splice, grey as a bone, in a coat pocket. {A} took it out "
     "and showed us. It is a fine splice."),
]

POOLS["past.jackson"] = [
    ("*", "", "THE WALL IN THE SNOW",
     "{A} grew up in Jackson, Wyoming, where the winters were so quiet you could hear a horse breathing a quarter "
     "mile away. {A} told {B} tonight about the night watch on the wall in the snow: the hum from the power plant, "
     "the lamps on the river, the patrol coming in with ice on their moustaches. It was the only place {A} ever felt "
     "warm in the dark, {A} said, and I think {A} meant that for us as well."),
    ("*", "", "THE DANCE AT THE SCHOOL",
     "They held a dance in Jackson in the hall by the school, with a fiddle and a man who played a saw. {A} was "
     "eleven and stood against the wall until somebody's grandmother pulled {A_him} out by the wrist. {A} told it "
     "with a rueful smile. It was the kind of night, {A} said, that made a person believe the Outbreak was a story "
     "told by other people."),
    ("*", "", "{A} LEFT JACKSON",
     "{A}'s brother rode out with a Jackson patrol one autumn and the horse came home alone. {A} told us tonight "
     "that {A_he} waited at the gate for eleven days. On the twelfth {A} walked out through it, west, with a bedroll "
     "and no plan, and has been walking ever since. {A} didn't say whether the wall was a home or a cage. {B} didn't "
     "ask, so neither did I."),
]

POOLS["past.pitt"] = [
    ("*", "", "THE WIRE ON THE ROAD",
     "{A} told us about the wire. The Hunters strung it across the road outside Pittsburgh at chest height for a "
     "horse, then waited in the buildings. {A} was seventeen, and there were two friends in front. {A} told it fast, "
     "no details, counting on {A_his} fingers, and then stopped at three and put the hand flat on the table. I did "
     "not look at anybody. Somebody got up and went to check the door."),
    ("*", "", "TWO DAYS IN THE RAFTERS",
     "{A} told us what it takes to hide from Hunters. Two days in the rafters of a ruined hospital in {A_from} while "
     "they worked the floors below, breathing through an open mouth to keep it quiet, smelling the shelves of old "
     "drugs, sweet and rotten. Since then {A} sleeps on the floor and never in a bed, and still breathes with "
     "{A_his} mouth open. Honestly, I'd stopped noticing it. Now I can't stop."),
    ("*", "", "PEN PALS ACROSS THE WATER",
     "Every bridge in Pittsburgh was burned or blocked, {A} told us, so people lived on one bank or the other and "
     "traded across the water by rope, with handwritten notes. They always smelled of smoke. {A} had a pen pal on "
     "the far bank for six years, and never learned the name. {B} asked why not. {A} said it never came up. It "
     "sounds absurd, but I think {A} is sad about it and does not want us to see."),
]

POOLS["past.seaqz"] = [
    ("*", "", "COUNTING BOOTS ON THE STAIRS",
     "{A} grew up in the Seattle QZ. At nine the curfew bell rang and {A} lay under a bed in the dark counting boots "
     "on the stairs. \"You can tell which men are tired,\" {A} told {B}. We do the same on night watch now."),
    ("*", "", "A RIFLE FOR A COAT",
     "{A} was standing in the water queue the day the Wolves broke the Seattle QZ. The bells went crazy, the line "
     "broke, and a soldier dropped a rifle in the road and ran, crying. {A} picked it up and held it, bewildered, "
     "for ten minutes. Then {A} took it home and sold it for a coat. Best deal {A} ever made, {A} says. Not a word "
     "of regret. Good for {A}."),
    ("*", "", "THE NIGHT WITHOUT THE BELL",
     "{A} told us about the first night after the QZ fell. Nobody in the block slept because there was no bell. The "
     "whole street sat on their steps in the dark, a hundred people, listening for orders that did not come. {A} "
     "said the quiet was the strangest sound of {A_his} life. I was not there. I think that I'd have slept. That's "
     "the difference between us, I suppose: {A} lay awake, and I'd have slept."),
]

POOLS["past.sound"] = [
    ("*", "", "THE LAST GOOD CATCH",
     "The fishing boat in {A_from} was named for the skipper's mother, a faded blue hull with the name in white, and "
     "{A} was deckhand at nine. {A} told {B} and the rest of us about the last good catch. The whole net came up "
     "silver, the boat rode low, and the whole crew cheered so loud the gulls left. A week later the Runners came "
     "down to the harbour and nobody went to sea again. A week. I tried to work out whether it was better or worse "
     "to have had that catch. I couldn't. I think {A} couldn't either. {A} stopped talking there, and nobody asked "
     "what happened to the skipper."),
    ("*", "", "A BELL UNDER THE HARBOUR",
     "{A} swears there's a church bell at the bottom of the harbour, and at low tide on a still day you can hear it "
     "from the pier. {B} said it was the pilings. {A} said {A_he} had known that sound since childhood and it didn't "
     "need proving."),
    ("*", "", "THE STALKER ON THE SHINGLE",
     "{A} was eleven when {A_he} found a Stalker lying among the shingle, a thin grey shape like driftwood with a "
     "face that split open. It moved. {A} ran. The men came with rocks and it took them a long time. {A} told {B} "
     "what the beach sounded like afterwards: gulls, and the sea, as if nothing had happened. The sea does not care. "
     "I'm glad of that, tonight, for some reason."),
]

POOLS["past.fireflies"] = [
    ("W", "", "THE CACHE IN THE CASCADES",
     "\"We had a cache in the mountains,\" {A} told {B} tonight, \"two hundred tins and a radio, and all of us "
     "scratched the same thing on the wall: LOOK FOR THE LIGHT.\" There was a girl there who bandaged wounds with a "
     "patience that made grown men cry. {A} loved the girl and never said so, and the Firefly camp was gone by "
     "spring. The post took that in silence. No jokes."),
    ("W", "", "THE CURE THAT NEVER CAME",
     "{A} told us tonight how the rumour came by radio, a whisper: a hospital in Salt Lake, a cure at last. {A} "
     "believed it with a heart that hurt. Then the rumour turned to silence, and then to bad news, and the camp in "
     "{A_from} sat up all night in the dark. In the morning {A} burned {A_his} armband in the stove and went west. "
     "That is how {A} ended up here, more or less. I'd never asked."),
    ("W", "", "WHAT THE PIN MEANT",
     "The pin on {A}'s collar is a firefly, hand enamelled, nearly worn smooth. \"It isn't a symbol,\" {A} told {B} "
     "tonight. \"It's a promise we broke.\" The Wolves took {A} in without a question and never asked for the pin. {A} "
     "wears it anyway, in secret, under the collar. I've known about it for a month and haven't told anyone. Now "
     "it's on paper, but it's only a diary."),
]

POOLS["past.stadium"] = [
    ("W", "", "A CHILDHOOD IN ROW TWELVE",
     "{A} was born under the stadium bleachers and told {B} and me tonight that {A} learned to count from the seat "
     "numbers. Row twelve, seat four. The whole childhood was a grid. On match days when there was no match, the dog "
     "handlers carried {A_him} round on their shoulders, and the floodlights went off on the hour. \"Best country "
     "anybody could have asked for,\" {A} said, and meant it. I was raised in a basement with a leaking pipe, so I'll "
     "take {A}'s word. {B} said that where {B} grew up there were no seats at all. {A} said that was why we have to "
     "take care of them. Now I can't tell if {A} meant the seats."),
    ("W", "", "THE NIGHT THE FLOODLIGHTS CAME ON",
     "{A} was five when the floodlights went on over the stadium for the first time. Every child ran out and stood "
     "in a row on the grass with their mouths open, bathed in white, and the Wolves cheered. {A} told us tonight "
     "that {A_he} still can't pass a lit window without stopping, as if it might not happen again. I know exactly "
     "what {A} means. I did it on the way in, standing in the road with my mouth open."),
    ("W", "", "WHO PLAYED THE SCAR",
     "{A} told {B} that at the stadium the kids played Wolves and Scars in the tunnels with sticks, and every child "
     "wanted to be a Wolf. {A} always played the Scar, and was hanged from the goalpost on a rope of laundry, and "
     "rose again. {B} asked why. {A} said someone has to see what the other side looks like, since the adults won't "
     "say. Good point, damn it."),
]

POOLS["past.island"] = [
    ("S", "", "A HAND ON THE HEAD",
     "{A} was a child on the island in the Prophet's own time, and once, in the long grass by the shore, a woman "
     "laid a hand on {A_his} head and said nothing. \"I didn't know who she was,\" {A} told {B} tonight. \"I only knew "
     "I wasn't afraid of the dark any more.\" Nobody asked which woman it was. Nobody needed to. The sea was loud "
     "around us while {A} told it, and nobody said a word afterward. I looked at {B}, and {B} looked at the fire. "
     "Some stories you hold with both hands and don't pass round."),
    ("S", "", "THE FIRST CUT",
     "{A} told {B} about the first cut of the faithful, the knife on the cheek, how cold the blade felt, how the "
     "whole village stood round and whistled. It hurt less than {A} expected. The sound, three long notes, hurt "
     "more. \"The cut is nothing and the whistle is everything,\" {A} said, and touched the scar to check it. I did "
     "the same, and I can't say why."),
    ("S", "", "THE SHELL SONG",
     "{A} told {B} that on the island they sang the shell song at low tide, children with a shell at the ear, "
     "humming what the sea said. The sea says only one thing, {A} said. The faithful spend their lives learning "
     "what."),
]

POOLS["past.hillvillage"] = [
    ("S", "", "FORTY HOUSES",
     "{A} told us tonight about the hill village: one well, forty houses, and a shared song for lowering the bucket. "
     "The Wolves came on a Tuesday and burned all forty. {A} stood on the ridge with the other children and counted "
     "the smoke columns. Forty-one, with the well house. Then somebody put a hand over {A_his} eyes. We stopped "
     "talking for a while."),
    ("S", "", "SHOUTING PRICES",
     "Every autumn the hill village held a market of salt fish and smoked eel, {A} told us tonight, and {A} stood "
     "behind the stall and shouted the prices. It was the only time the children were allowed to shout at all. {A} "
     "told {B}, with the dry laugh of someone who has lost a language, that they still sometimes shout prices in "
     "their sleep. I have heard it. It's \"Two for a loaf!\" mostly."),
    ("S", "", "THE BELL WITHOUT A CLAPPER",
     "{A} told us tonight about the bell in the hill village that had no clapper. The Elders struck it with a river "
     "stone to call the faithful, and it gave a flat dead note, nothing like a bell. {A} loved it for exactly that. "
     "\"The honest sounds are the ugly ones,\" {A} told {B}, \"and the Prophet said so, in her way.\" I have heard {A} "
     "say this before, and every time it makes me feel a bit better about my singing."),
]

POOLS["past.spokane"] = [
    ("*", "", "A SERMON ON THE PIPE",
     "{A} told {B} about the winter in Spokane: forty people on cots in a church basement, and a pastor who preached "
     "every night on a different part of the building. The pipe. The stair. The door. The sermons got shorter as the "
     "food did. On the last night the pastor only said, \"We are still here,\" and sat down. {A} said that was the "
     "best sermon of the lot. We have a pipe and a stair and a door of our own. Someone could preach on them "
     "tomorrow."),
    ("*", "", "HUMMING WITHOUT WORDS",
     "In the Spokane basement they sang hymns with no words, because nobody could remember them, forty people "
     "humming in the dark. {A} hummed it for {B} tonight. None of us said a thing, and it didn't need one."),
    ("*", "", "THE ROOF CAME DOWN",
     "{A} told us about the spring melt when the church roof came down: a long grey groan, then dust, and {A} lay "
     "under a pew for what felt like a day. When the light came there were twenty-two of them left. {A} had counted "
     "them every morning since. It was the last time {A} slept under a roof without testing the beams. That makes "
     "three of us who test the beams."),
]

POOLS["past.portland"] = [
    ("*", "", "ROWING TO SCHOOL",
     "{A} said the drowned blocks of Portland were canals, and every morning {A} rowed to school past second floor "
     "windows with laundry hanging out of them. {A} told {B} that the water smelled of oil and rain and, faintly, of "
     "bread, and that everyone in a boat waved at everyone else. It sounds nicer than most of the places we've been. "
     "Anyone who wants to row to school here, the canal behind the east ramp is ankle deep."),
    ("*", "", "THE BOOKSHOP YOU HAD TO BOAT TO",
     "There was a bookshop in a flooded warehouse in Portland, {A} told us, and the owner punted customers in on a "
     "flat boat. {A} read forty books there, one at a time, for nothing. {A} can still quote a page. {B} asked "
     "which. {A} wouldn't say."),
    ("*", "", "WORTH ONE PAIR OF SCISSORS",
     "{A} told us about the toll on the only dry bridge in {A_from}. You paid in whatever you carried, and the toll "
     "keeper, a woman, judged you by your pockets. {A} paid in a pair of good scissors. \"It was the day I learned "
     "what I was worth,\" {A} told {B}. \"Exactly one pair of scissors.\" I asked what {A} would be worth here. {A} "
     "said I was not allowed to price anybody."),
]

POOLS["past.tug"] = [
    ("*", "", "THE CAPTAIN WHO TURNED OFF THE LAMP",
     "{A} lived on a salvage tug on the Sound for three years and learned the engine room by smell: warm oil, hot "
     "iron, the sweet reek of diesel. The captain had a cough and a rule that nobody went on deck at night. {A} "
     "asked why. The captain turned off the lamp and listened. That was the answer, and {A} told us that it was a "
     "good one."),
    ("*", "", "THE WEDDING DRESS IN THE NET",
     "A drag net on the tug once came up with a wedding dress, frozen stiff, a ring sewn into the hem. The captain "
     "said, \"We keep nothing that can't be eaten or burned,\" and threw it back. {A} still thinks about the ring. So "
     "do I now."),
    ("*", "", "BEING A TARGET ON PURPOSE",
     "{A} told {B} about trimming the lamp on the tug's mast every dusk. It had a bad wick, the whole Sound was "
     "dark, and the light could be seen from five miles. It was like being a lighthouse, {A} said, the only person "
     "for miles who has made themselves a target on purpose. I thought about that all through my watch. We do the "
     "same thing every night with the lamp on our gate."),
]

POOLS["past.rattlers"] = [
    ("*", "", "THE PEN AND THE NUMBER",
     "{A} told this one quickly and quietly, to the fire, and not for the first time we all went still. A Rattler "
     "camp somewhere south. A pen of corrugated iron, a number scratched into a post, a long shift with a chain on "
     "the ankle. At the end {A} rubbed that ankle with a thumb. The skin there never healed right. Nobody said "
     "anything, which was correct."),
    ("*", "", "ONE LONG NOTE",
     "There was a boy in the Rattler pen who taught {A} to whistle through the gap in the teeth, one long note that "
     "means I am here. The whole pen used it at night, a thin chorus. {A} got out through a culvert in the third "
     "winter and whistles still when afraid. {B} asked what happened to the boy. {A} said nothing, and neither of us "
     "asked again."),
    ("*", "", "ELEVEN INCHES",
     "{A} got out of the Rattler pen through a culvert under the fence, eleven inches wide. It tore the skin off "
     "{A_his} shoulders on the concrete. There was a river on the far side and {A} lay in it face up and let it "
     "carry {A_him} away from the pens. \"First time the sky was wide,\" {A} told {B}. Eleven inches. I held my arm "
     "out to see, afterwards, and could not make it fit."),
]

POOLS["past.ranger"] = [
    ("*", "", "THE LOOKOUT",
     "{A} spent the first winter of the Outbreak alone in a fire lookout in the Olympics, a glass box on stilts, "
     "watching nothing. Elk came to the meadow at dusk. {A} learned their names, which were invented, and had a long "
     "argument with a young bull called Harold about who owned the porch. {A} told {B} it was the only quiet time in "
     "a long life, and the only time fear had gone away. {B} asked if {A} would go back. {A} thought about it a lot "
     "longer than I expected, and then said no. The elk were the reason. They'd be gone by now, and {A} would rather "
     "keep them in the glass box than look."),
    ("*", "", "THE DRAWER OF MAPS",
     "When the ranger died, {A} inherited a whole drawer of maps: contour lines, creek names, little drawings of "
     "waterfalls. {A} still carries three. \"The ranger said a map is a promise that the place exists,\" {A} told {B}, "
     "\"and that every place wants to be found.\" {B} said the places had been unlucky. I spread the three maps out on "
     "the table afterwards. None of them have Seattle on."),
    ("*", "", "NINE ELK AT THE FENCE",
     "Every evening in the cold, {A} told us, nine elk came down to the ranger station fence, steaming. The ranger "
     "would not let {A} shoot them. \"They're the only thing here that doesn't want something,\" the ranger said. {A} "
     "thought about that for years. And was hungry for most of them. Somebody asked if the maps could be traded for "
     "anything. {A} said absolutely not."),
]

POOLS["past.hospital"] = [
    ("*", "", "THE STERILE STORE",
     "{A} lived in the basement of a Tacoma hospital for a year, in the sterile supply room, among shelves of "
     "bandage rolls still in their paper. It smelled of nothing at all. {A} told {B} tonight that it was the "
     "cleanest place {A_he} ever slept, and the only place {A_he} {A_was} never afraid of what was behind the door. "
     "I could use a room like that, if we had one."),
    ("*", "", "THE SHAFT THAT ANSWERED",
     "{A} told {B} about the elevator shaft in the hospital, a black square that went down to nothing. The children "
     "dropped stones in and counted. {A} counted to nineteen. Then one night something came back up, a long click, "
     "and nobody ever dropped a stone there again. \"Be careful of every counted silence,\" {A} told us, and went to "
     "bed. I'd drop a stone down any shaft here and count if I thought it would tell me anything. I think I'd rather "
     "not know. It's what I think about at night when the lamp is out and the wind comes in."),
    ("*", "", "THE NURSE WHO STAYED",
     "{A} told us tonight about a nurse who stayed on at the hospital long after everyone else had gone, a grey "
     "woman with one good eye who ran the basement like a ward. {A} was given a cot and one sentence: \"You are not "
     "sick, so you are useful.\" {A} learned to dress a wound there and has never been afraid of blood since. That's "
     "why {A} gets sent to me whenever somebody is bleeding."),
]

POOLS["past.school"] = [
    ("*", "", "RATION, CURFEW, SPORE",
     "At the Bellevue ration school the first words were ration, curfew, spore, {A} told {B}. Five-year-olds "
     "chanting them at the flag. {A} still stands up straight when someone says curfew. I said it to see. {A} did."),
    ("*", "", "THE DRILL",
     "At {A}'s school the bell meant every kid under a desk, hands on the neck, counting. {A} was eight. Years later "
     "in a cellar in a different city the real bell rang, and {A}'s body knew just what to do. We should run a drill "
     "here."),
    ("*", "", "WHAT THE TEACHER DREW",
     "{A} remembers the day the teacher cried at the board, over a chalk drawing of a Clicker, while the whole class "
     "sat there and said nothing. Chalk dust on the sleeve. \"The teacher had a daughter who wasn't in the room,\" {A} "
     "told {B}. \"That was the only lesson that stuck.\" I have thought about that for the last hour. Tomorrow the "
     "class is going to draw a Clicker on the wall, and {A} will get chalk."),
]

POOLS["past.boatyard"] = [
    ("*", "", "{A} TOLD US ABOUT THE BOATYARD",
     "{A} told {B} and the rest of us tonight about the boatyard on Lake Union. It smelled of varnish and cedar and "
     "{A} spent a whole childhood among half-built hulls pushing a brush along a rib. Nobody ever finished a boat "
     "there. \"That was the beauty of it,\" {A} said. \"A yard full of boats that were all going to be something, and "
     "had all stopped just short.\""),
    ("*", "", "{A} SLEPT IN A WHALEBOAT",
     "{A} told us tonight that {A_he} slept a winter in a wooden whaleboat in the back shed of the boatyard, one "
     "that never touched water. The hull curved round {A} like a hand. Best bed in the world, {A} told {B}."),
    ("*", "", "THE ONE BOAT THEY LAUNCHED",
     "{A} told us about the one boat the yard launched before the end, a twelve-foot skiff. It went in with a clap "
     "and floated. {A} cried. \"Finishing is a kind of grief,\" {A} told {B}."),
]

POOLS["past.grain"] = [
    ("*", "", "DUST IN THE SILOS",
     "{A} told us tonight about the grain elevator in Everett, where the dust never settled. Golden, thick, a lamp "
     "in a silo made a halo of it. {A} lived there for two winters among the last of the wheat. The dust got into "
     "the lungs and the hair and the bread. \"We ate the building,\" {A} told {B}. \"That's all it was.\""),
    ("*", "", "THE TRUCE WITH THE RATS",
     "{A} told us tonight about the rats in the grain elevator, big as cats, and the truce the people there made "
     "with them: you leave the east silo, we leave the west. {A} told it with the dry humour of someone who has "
     "signed more than one bad treaty. The truce held a year. Then the Runners came, and the rats were the only ones "
     "who knew a way out. Honestly, I'd have thanked them. The rats are in our stores too, and I'm thinking we ought "
     "to offer them the east silo. The trouble is we have no silo. We have a pantry and a fair few rats who can read "
     "the lock."),
    ("*", "", "SWEEP BEFORE YOU SLEEP",
     "The old caretaker at the grain elevator had one rule: sweep before you sleep. A single spark could take the "
     "building. {A} told {B} tonight how it became a ritual, forty people at dusk, each with a broom, and a long "
     "soft sound like rain. {A} still sweeps before bed, wherever {A_he} {A_is}, and calls it manners. I've started "
     "doing the same around my bunk, and my feet are a lot cleaner."),
]

POOLS["past.bunker"] = [
    ("*", "", "THE DATES ON THE CANS",
     "\"The owner thought it would last six months,\" {A} told {B} tonight. \"There was enough for twenty.\" The bunker "
     "above Snoqualmie had cans stacked to the ceiling, every one dated, the shelves labelled by year. There had "
     "also been the owner alone to feed, {A} said, and a lock on the inside of the door. {A} stopped there. I have "
     "my own thoughts about who was left to eat all those cans."),
    ("*", "", "SIX MONTHS",
     "{A} was twelve when the family went into the bunker and was told it would be six months. The lights lasted "
     "four. After that the father counted the cans each morning and wrote the number on the wall, smaller every day. "
     "{A} told us tonight {A_he} came out at fifteen and remembers exactly what colour the dark was. I did not ask "
     "what colour. I could guess."),
    ("*", "", "THE KNOCKING ON THE BUNKER DOOR",
     "This was a hard one. {A} told {B} and me tonight about the first three days in the bunker, when a girl was "
     "knocking on the door from outside, small even raps. {A}'s father said not to answer. {A} lay on a bunk with a "
     "pillow over {A_his} head. \"Some things a person can't explain,\" {A} said, \"only carry. That's one.\" I'm not "
     "going to add anything to that. I wanted to say something kind and couldn't find it. {B} just put a blanket "
     "round {A}'s shoulders. That was better than anything I'd have said, and I'll remember it."),
]

POOLS["past.orchard"] = [
    ("S", "", "THE BLESSED TREE",
     "At the orchard village there was one apple tree the Elder blessed every spring, a crooked one, its trunk "
     "twisted like rope. {A} was the child who tied the cloth to its lowest branch. {A} told {B} that last time {A} "
     "passed, the orchard was burned flat, and that tree was bearing anyway, the only green thing for a mile. I want "
     "to believe that. If that's wrong, at least the wrong thing is written down."),
    ("S", "", "THE ORCHARD LIT UP",
     "{A} told us tonight about blossom night in the orchard village. When the apple trees flowered, the whole "
     "village put a lamp at the foot of every trunk, and {A}, seven years old in a robe too big for {A_him}, walked "
     "it with a candle. {A} said it was the nearest thing to the Prophet's light {A} has ever seen. The Wolves "
     "burned the orchard the next autumn. We listened and said nothing, and I prayed for the trees too."),
    ("S", "", "WHAT THE WOLVES LEFT",
     "{A} spoke tonight of the orchard on the mainland shore. When the Wolves came they cut every tree down for "
     "firewood, and {A} watched it all from the boat, wrapped in a blanket. Here is the part I keep turning over: in "
     "spring the white blossoms still came down on the grass, from branches that were already cut. Or so {A} "
     "remembers it. {A} says there were none in the autumn, and nothing since. {A} told {B}, in the long quiet "
     "afterwards, that grief is what you carry across water. Nobody answered, and the Elders did not correct it. It "
     "was a hard thing to hear, and a true one, and I thought of the boatman, and of our own crossing."),
]

POOLS["past.kennels"] = [
    ("W", "", "SLEEPING IN THE WHELPING PEN",
     "{A} grew up in the kennels under the stadium and slept more nights in the whelping pen than in a bed. It "
     "smelled of milk and straw. The old handlers let {A} hold the weak ones, the ones not likely to live, and {A} "
     "named every one. {A} told {B} tonight that all the names were good ones and none of them lasted. {B} gave {A} "
     "the rest of {B}'s bread."),
    ("W", "", "THE SCENT RAG",
     "The handlers trained the dogs on a rag from a dead Runner kept in a sealed tin, a stiff brown thing that "
     "smelled of sweet rot. {A} told us tonight {A_he} {A_was} nine when first handed it to carry. The dogs howled "
     "for it. \"That's the smell of the whole world,\" the master said, and that was the first time {A} understood the "
     "job. We still keep a tin like that in the kennel store. I looked. It's empty now, but it still smells, and the "
     "dogs went straight to it when I opened the door. The master was right, and I'd forgotten how."),
    ("W", "", "THE PUP THAT WAS KEPT",
     "The weakest pup of one litter had no name and was marked for the knife, and {A} hid it in a coat for three "
     "weeks and fed it from a rag. The master found out, said nothing, and gave {A} the dog. It lived eleven years. "
     "{A} told {B} tonight that it was the only rule the kennels ever broke for kindness. I'd like to see our own "
     "kennel master do the same. I fear the answer is no."),
]

POOLS["past.cannery"] = [
    ("*", "", "THE SHIFT WHISTLE",
     "{A} told {B} tonight that the cannery town on Puget Sound ran on a whistle: shift on, shift off, lunch. Even "
     "after the Outbreak the old men kept blowing it, a flat bleat from the roof at dawn. It was all that kept the "
     "town from forgetting what hour it was. {A} also said it was the last sound anybody heard before the roof fell "
     "in. I wish we had a whistle."),
    ("*", "", "TINNED SALMON",
     "{A} ate canned salmon every day of a childhood and can't stand it now, the pink flesh and the salt and the "
     "smell of tin. \"Twelve years,\" {A} said tonight. \"I'd give a lot to taste it once more.\" {B} said carefully "
     "that there was a tin in the store. {A} said it wouldn't be the same. I'll check the store. {A} might be wrong."),
    ("*", "", "THE PAPER LABELS",
     "{A} told {B} that the cannery kept a store of paper labels, bright ones with a leaping fish on a blue field, "
     "and {A} spent whole afternoons gluing them to empty tins so the children could play shop. {A} says the labels "
     "are still in a coat pocket, a stack of leaping fish, faded, all facing the same way. I asked to see them. "
     "Tomorrow, {A} says. I asked to see them. Tomorrow, {A} says, when there's light to look by. I think the fish "
     "are blue on the labels, and the water is yellow, and nobody ever fixed it. I'd like to see it for myself."),
]

POOLS["past.skagit"] = [
    ("*", "", "PAY OR SWIM",
     "{A} told {B} about the toll bridge on the Skagit. The man at the gate took anything useful and had one rule: "
     "pay or swim. {A} swam, once, in November, in a coat and boots, and climbed out blue on the far side. That was "
     "the day {A} learned what it costs to have nothing to offer. I am glad we are not that gate. I'm going to keep "
     "it that way."),
    ("*", "", "THE GATE LAUGH",
     "The bridge keeper's daughter and {A} used to sit on the rail with their legs dangling and spit into the "
     "Skagit. {A} told {B} the girl had a laugh like a gate banging. When {A} left, the girl stayed. {A} has no idea "
     "whether the bridge is still there. Neither do I. But I looked it up on the map and found the place anyway, for "
     "what it's worth."),
    ("*", "", "A LONG WAY ACROSS",
     "{A} crossed the toll bridge a hundred times at night, lamp at each end, long dark between, and still held "
     "{A_his} breath in the middle. \"It's a long way across when you know what's under it,\" {A} told {B}."),
]

POOLS["past.lodge"] = [
    ("*", "", "THE GUEST BOOK",
     "The ski lodge in the Cascades kept a guest book at the desk, and everyone who came through signed it, long "
     "after the Outbreak, even the ones in rags. {A} signed with a pencil stub and a false name. {A} told {B} "
     "tonight it was the only time in years {A_he} felt like a visitor. I told {A} the sign-in book here is the "
     "quartermaster's inventory. {A} found it less funny than I did."),
    ("*", "", "THE CHAIRLIFT",
     "The chairlift still hung over the slope, rusted, a chair every thirty feet, and the children from the lodge "
     "climbed up to sit in them and swing. {A} told us tonight {A_he} sat in one at sixteen with the whole valley "
     "under {A_his} boots and thought it was the closest thing to flying a person could do without dying. It's still "
     "standing, I'm told. I asked whether {A} was scared, sitting up there. \"Not once,\" {A} said, and I believed it. "
     "Then {A} asked if we still had the old climbing rope, and I think I'm going to regret telling the "
     "quartermaster yes."),
    ("*", "", "THE AVALANCHE BELL",
     "There was a bell at the lodge for avalanches and it rang once, in {A}'s second winter. {A} told us tonight how "
     "the whole lodge lay flat in the dark waiting for the snow to settle, and how complete the silence was when it "
     "did. They dug out in the morning and found they were nine fewer. No one said who. Nobody here asked either."),
]

POOLS["past.wlfradio"] = [
    ("W", "", "A CHILD COUNTING IN THE STATIC",
     "{A} worked a WLF radio post on Capitol Hill for two winters, a headset and a cold lamp, and heard things in "
     "the static nobody else did. Once, a child's voice, counting, far off, and then gone. {A} wrote the numbers "
     "down and kept them. \"I still don't know what they were,\" {A} told {B}. \"I know the child was alive.\" That is "
     "the first good thing I've heard this week."),
    ("W", "", "TAP, PAUSE",
     "{A} learned the night shift code on the radio post, tap and pause, from a man who was killed the next month. "
     "Tonight {A} taught it to {B}. \"It means I am here,\" {A} said. \"Nothing else. That's why it's worth knowing.\""),
    ("W", "", "THE GOAT AT FOUR IN THE MORNING",
     "The radio post had one chair, by the window, and the rule was that whoever sat in it watched the street as "
     "well as the dial. {A} told {B} the best thing {A} saw on shift was a woman crossing the road with a goat at "
     "four in the morning, serene as anything. We've no goats here. I put in a request with the QM anyway. No answer "
     "yet."),
]

POOLS["past.hermit"] = [
    ("S", "", "THE CABIN ON HOOD CANAL",
     "{A} lived alone in a hermit's cabin on Hood Canal for six years before the faithful found {A_him}: a cold "
     "one-room place with a stove and a window on the water. Tonight {A} told {B} about the silence, and about the "
     "evening the whistle came across the water, three clear notes, and how {A} answered it without thinking. I "
     "thought that was a gift. I said so, and {A} looked at the floor."),
    ("S", "", "THE OLD HERMIT'S GRAVE",
     "The old hermit who owned the cabin died in {A}'s first winter. {A} buried the body in the garden under a "
     "stone, which took three days, and said a prayer from a book that was not the Prophet's. When the faithful came "
     "{A} told them the whole story, and they carved the stone with a name. {A} told us this tonight, and then asked "
     "whether we thought the old man minded the beans."),
    ("S", "", "THE FIRST WHISTLE",
     "{A} had not heard another person whistle in years, and when three of the faithful came along the shore "
     "whistling the long call, {A} dropped to {A_his} knees in the mud. {A} told {B} about it tonight with a laugh "
     "and wet eyes. It wasn't faith that did it, {A} said. It was the plainest sound of company. I am not sure that "
     "is not the same thing."),
]
