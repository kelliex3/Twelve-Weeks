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
     "The Outbreak took the world twenty-five years ago. Seattle flooded, the survivors stayed, and "
     "every street that was left got claimed by somebody with a rifle. When {A} walked in from "
     "{A_from} with {A_his} {B_rel} {B}, the stadium gate wrote down two names, then a third: {C}, who"
     " had trailed them for two days to see whether they would be shot. Nobody was. Gather. Grow. "
     "Survive TWELVE WEEKS."),
    ("W", "C sib", "ONE COAT BETWEEN TWO",
     "{A} and {B} had shared one coat and one drowned parking garage off Elliott Bay since the QZ "
     "fell, and one rule: nobody goes to the water alone. {C} broke it for them, wading in after a dog"
     " the tide was taking. The dog wore a Wolves collar, and the handlers followed the collar back to"
     " three people with nowhere to sleep. They got a corner of the lower stands, a lamp and a number."
     " The number was twelve, and it counted weeks."),
    ("W", "C par", "THE LONG WALK TO THE LIGHTS",
     "{A} walked {B} the last nine miles with an arm under {B_his} shoulders when the ankle gave, and "
     "at every ruined overpass said the same thing: \"Almost there.\" It was a lie until the floodlights"
     " showed over the roofs. {C}, on the gate with a radio and a head cold, wrote them down: two "
     "strangers, one rifle between them, no ammunition. Isaac's rule for a new camp is short. Be worth"
     " the beans for twelve weeks, or go back to the water."),
    ("W", "C love", "NEEDLE AT THE CHECKPOINT",
     "{C} had the gate and a first-aid pouch the night {A} and {B} came through arguing, each with a "
     "hand clamped over a different cut from a different bad night, neither willing to be stitched "
     "first. {C} did both at the same table, and by morning the two of them were sharing a blanket and"
     " a joke about the thread. The stadium is full of people who got through twenty-five years by "
     "never sleeping alone. Isaac gave them the stands, and a season of twelve weeks."),
    ("W", "C fri", "FOR THE BUNK BY THE STOVE",
     "The long tunnel under the stadium held one bunk next to the stove, and {A}, {B} and {C} played "
     "cards for it until dawn with a deck missing its queen of spades. Everybody cheated and everybody"
     " saw. {B} lost, and {A} walked over and gave the bunk back, and that was the first thing the "
     "camp learned about this crew. The Wolves give new people a season to prove they are worth a bed."
     " Twelve weeks. Deal again."),
    ("W", "C", "TALLY MARKS ON THE CONCRETE",
     "Somebody had chalked a column of strokes on the wall by the east ramp and left the stub on the "
     "ledge. {A} wrote a name under it. {B} wrote a second, and {C}, who could not spell, drew a dog. "
     "That was the day this camp began: no speech, no vote, three bad signatures and a stub of chalk. "
     "Seattle is under water and out of everything, and the stadium has already lost more people than "
     "it ever took in. One stroke a week for twelve weeks, and then we see what is left."),
    ("W", "C", "THE LAST BUS OUT OF THE ZONE",
     "The ration card in {A}'s pocket had been a dead stamp for years, but {A} kept it, the way you "
     "keep the number of a place that burned. {A}, {B} and {C} rode out of the old quarantine zone on "
     "the last FEDRA truck that nobody bothered to scan, then walked the flooded blocks to the stadium"
     " and told the dog handler their names. Everything old fits in a truck bed. Everything new has "
     "TWELVE WEEKS written on it."),
    ("W", "C", "WHAT CAN YOU CARRY",
     "The kennel master asked every newcomer the same thing at the gate. {A} said {A_he} could shoot. "
     "{B} said {B_he} could cook. {C} said {C_he} could carry, and the kennel master laughed and wrote"
     " that one down first, because the dogs only mind people who can carry. We are not an army. We "
     "are three people the stadium did not turn away, and a handler counting off the weeks on a split "
     "of cardboard. Twelve of them, then the matter is settled."),
    ("S", "C", "THE BOAT IN THE FOG",
     "The Outbreak took the world twenty-five years ago, and the Prophet taught that what it left us "
     "was ours to carry, not to mourn. {A} crossed the water from {A_from} with {A_his} {B_rel} {B}, "
     "and {C} met the boat at the shingle with a lamp and one long whistle. The Elders counted three "
     "faces and gave them a hut, and a season with a name. Seattle is flooded and every street is "
     "claimed. Gather. Grow. Survive. Twelve weeks of it, in Her Light."),
    ("S", "C sib", "THE WHISTLE THEY ANSWERED",
     "{A} and {B} had hidden in a ferry's engine room since the last of their people was taken, and "
     "neither would answer a voice, only a whistle. {C} found the trick. Three notes from the dock at "
     "dusk, the Prophet's call to the lost, and a hatch opened and two faces came up, thin as oars. "
     "The Elders did not ask their story. They gave out blankets and said the cold season would be "
     "twelve weeks, and that the two would be counted."),
    ("S", "C par", "WINTER WITHOUT THE PROPHET",
     "The Prophet had been dead for years when {A} brought {B} to the island, and the old women still "
     "set a bowl for her at the first meal. {A} did not know the song. {B} knew half of it, and {C} "
     "sang the rest across the fire until the three of them were crying into their bread. The Elders "
     "say the faithful are the ones who stay. We stayed, and now there are twelve weeks of cold to "
     "prove what that means."),
    ("S", "C love", "THE CUT STILL RAW",
     "{B}'s cheek was fresh from the knife that makes a person one of the faithful, and {A} kept a "
     "cold wet cloth on it through the first night without being asked. {C} watched them from the "
     "doorway and said nothing. By morning the scar had a clean edge and the two of them had a single "
     "bowl between them. The island teaches that Her Light is for the ones who gather. Gather first. "
     "The twelve weeks will do the rest."),
    ("S", "C fri", "THREE IN THE ORCHARD",
     "The orchard on the mainland shore had not borne fruit since the year they were children, and {A}, {B} and {C} "
     "still met there at the broken ladder to eat whatever the others could steal. When the Wolves burned the "
     "orchard they walked to the water together and asked the boatman for passage. The boatman asked for their names "
     "and gave them in a single breath to the Elders. Twelve weeks of cold, the Elders said. Stay together or do not "
     "stay."),
    ("S", "C", "TWELVE KNOTS ON A CORD",
     "An old woman on the island tied twelve knots in a length of cord and hung it from the lintel of "
     "our hut. {A} undid the first knot that night, and {B} said it was too early. {C} said, for the "
     "Prophet, there is no early. The Wolves hold the stadium and the sea is slow, and the faithful go"
     " on counting the only way they were taught: a knot a week until the cord is slack."),
    ("S", "C", "THE WOLF PATROL WE WATCHED PASS",
     "We lay under the pier for most of a night while a Wolf patrol and their dogs went by above our "
     "heads, close enough to smell the oil on their rifles. {A} held {B} by the sleeve, and {C} "
     "breathed through a rag. When the dogs had gone, nobody spoke, and nobody needed to. This is what"
     " is left of Seattle: a fence, a pier, a whistle. Twelve weeks to build something that will not "
     "be found."),
    ("S", "C", "WHAT THE ELDER ASKED",
     "The old Elder asked each of the new ones the same question at the water's edge. \"What do you "
     "carry?\" {A} said a bow. {B} said a hammer. {C} held up empty hands, and the Elder nodded for the"
     " longest time and gave {C} the lamp. We are not many, and Seattle is flooded to the second "
     "floor. The Elders say it takes twelve weeks for a handful to become a people, or to be proved a "
     "handful."),
]

POOLS["week.2"] = [
    ("*", "", "THE LEAVES COME DOWN",
     "By the second week the maples had dropped everything, and the houses we raid stand naked against"
     " the sky with nothing left to hide in. Every gutter runs. {n} of us sleep under what roof we "
     "have, and the buckets go out before dark."),
    ("*", "", "THE FIRST HARD FROST",
     "The first hard frost split the water barrel along its seam, and for an afternoon the whole camp "
     "stood in a ring holding rags to the leak. We lost a day of water and learned who panics. The "
     "barrel is mended with pitch and a belt, and {n} of us drink from it."),
    ("W", "", "THE FLOODLIGHTS COME ON EARLY",
     "Isaac had the east-side floodlights switched on an hour sooner, and the dog handlers began "
     "walking the fence in coats cut from tarps. The Scars' whistles drift in at dusk this time of "
     "year. Everybody on the wall hears them, and nobody mentions it."),
    ("S", "", "THE ELDERS COUNT THE WOOD",
     "The Elders had the woodpile counted split by split, and it came up a month short. Nobody argued."
     " An old woman began the low song for the first cold, the one sung walking the shore, and the "
     "children took it up without being asked."),
]

POOLS["week.3"] = [
    ("*", "", "DARK BY FOUR",
     "By the third week dark came at four and the raids have to start on a shorter clock every day. We"
     " eat while there is light. After that there is the fire and {n} faces, and everybody learns how "
     "the others breathe in their sleep."),
    ("*", "", "THE RAIN THAT STAYED",
     "It rained for six days, and the low rooms of every house we raid held two inches of black water."
     " Boots rot. Somebody tied feed sacks over their socks and the whole camp had done the same "
     "within the hour."),
    ("W", "", "WINTER COATS FOR THE DOGS",
     "The kennels handed out padded blankets to the working dogs, and the handlers fought over who got"
     " the better ones for the old animals. A dog that cannot smell infection in the cold is a dog "
     "that does not come home, and nobody pretends otherwise."),
    ("S", "", "THE LAMP AT THE DOOR",
     "The Elders asked for one lamp to burn all night at the hut door so anyone coming back from the "
     "dark could find the way. It went out twice. Both times a different person woke and relit it, and"
     " neither said who."),
]

POOLS["week.4"] = [
    ("*", "", "BREATH ON THE AIR",
     "By the fourth week our breath hangs in the room like a second person, and every cough gets "
     "turned toward. Nobody says what they are listening for. {n} of us are left, and a cough in the "
     "night gets two heads turned toward it."),
    ("*", "", "THE PUDDLES STAY SOLID",
     "The puddles in the yard did not thaw at noon for the first time, and a child skated the length "
     "of one in a pair of socks until someone dragged the child off. Ice looks like play for one "
     "minute, and for the rest of the day it is a noise a boot can make."),
    ("W", "", "THE STADIUM COUGH",
     "The stadium has a cough every fourth winter, and this was the first week of it. Isaac's medics "
     "run a line of cots in the east tunnel and tell us to wash our hands in water that burns. We do. "
     "{n} of us, and nobody is allowed to be proud about it."),
    ("S", "", "SALT ON THE SILL",
     "The old women sprinkled salt on every sill of the hut and said it was for the sea's mercy. The "
     "younger ones did it too, quietly, because the Elders had whistled the first sick child inside. "
     "It is easier to be faithful when someone is coughing."),
]

POOLS["week.5"] = [
    ("*", "", "FIRST SNOW",
     "Snow came in the night, a thin dry dusting across the roofs, and in the morning everyone went "
     "out to look at it. Nobody said a word. It melted by noon and left black streets and a smell of "
     "wet iron, and somebody scratched a fifth stroke on the doorframe."),
    ("*", "", "THE CUT RATION",
     "Rations were cut by a quarter in the fifth week, and the cut was made in the open, with the "
     "bowls on the table where everybody could see them. No one shouted. {n} bowls, one ladle, and a "
     "long careful silence."),
    ("W", "", "ICE ON THE FENCE",
     "Ice built on the stadium fence overnight and the wire sang when the wind hit it, a thin false "
     "whistle that kept the whole east wall on its feet until dawn. By morning the Scars had not come,"
     " and the guards were too tired to be glad."),
    ("S", "", "A WHITE BIRD IN THE SHALLOWS",
     "The first frozen heron stood in the shallows by the pier, one leg raised, and the children said "
     "it was a messenger. The Elders did not correct them. The faithful take what the winter gives "
     "them and bless it, and that week it was one white bird."),
]

POOLS["week.6"] = [
    ("*", "", "STANDING STILL",
     "In the sixth week the cold got so deep the infected stopped moving. We found two Clickers fixed "
     "in a stairwell with frost on their plates, and a Stalker folded on a porch like a thing put "
     "away. By noon they were thawing. Everyone knew where to be before noon."),
    ("*", "", "THE LONG NIGHTS",
     "The nights stretched past twelve hours and the stories got longer to fill them. Somebody told "
     "the one about the elevator, and somebody else told it better, and {n} of us listened like "
     "children, even the ones who did not believe a word."),
    ("W", "", "THE RADIO GOES QUIET",
     "The radio room had less to say in the sixth week, and the dogs slept through the evening checks."
     " Isaac walks the wall at night without a light now. Everybody knows where he is by the sound of "
     "one boot that is half a size too long."),
    ("S", "", "THE ISLAND FREEZES AT THE EDGES",
     "The island froze along its edges and the boats stayed on the shingle. The Elders sat in the "
     "longhouse and listened to the wind, and said what winter always says, which is that the Prophet "
     "came to us in worse. Then they sent us back out into it."),
]

POOLS["week.7"] = [
    ("*", "", "THE LONGEST NIGHT",
     "The longest night of the year came in the seventh week, and nobody slept. We sat in a ring with "
     "a single lamp in the middle and told each other who we were counting on. {n} names went around, "
     "and not one of us said our own."),
    ("*", "", "MIDWINTER BREAD",
     "Someone baked a loaf from the last of the flour and a handful of dried berries and cut it into "
     "exactly {n} pieces. It was not enough. It was passed around anyway, and each person took a "
     "corner, and the middle was left in the bowl for the ones who were not at the fire."),
    ("W", "", "THE STADIUM LIGHTS",
     "On the longest night Isaac switched on every floodlight at once, for a minute and no more, and "
     "the whole flooded city lit up like a plate. Then it went dark again. He did not say what it was "
     "for. We think it was for anybody who was lost."),
    ("S", "", "THE LONG VIGIL",
     "The faithful keep a vigil on the longest night, and we kept it on the shingle with a fire the "
     "size of a cart. The Elders read the names of the dead out to the water, and each name was "
     "answered by a single whistle from somebody in the dark."),
]

POOLS["week.8"] = [
    ("*", "", "ICE ON THE WATER",
     "The channels between the streets froze thin enough to carry a rat and not a person. We walk the "
     "edges now, and the boats stay moored. Anyone who goes through the ice goes through into thirty "
     "feet of black water and the things that live in it."),
    ("*", "", "BOOTS AT THE DOOR",
     "The row of boots at the door has changed. Some are patched, some are wrapped, and some are gone."
     " {n} of us keep what feet we have by the fire, and the ones who raid come home with their socks "
     "frozen to the leather."),
    ("W", "", "THE SCARS ON THE ICE",
     "A Scar patrol walked out across the new ice at dawn, black figures against white, and the whole "
     "east wall had them in its sights for the length of the crossing. Nobody fired. Isaac said let "
     "the cold do it, and the cold did. One of them did not reach the far side."),
    ("S", "", "THE FAITHFUL ON THE ICE",
     "The Elders sent a party across the frozen strait with a sled of grain for the mainland faithful,"
     " and every person on the shore walked them to the edge. They went out slowly, in single file, "
     "whistling the low call. Nobody was sure the ice would hold. They went anyway."),
]

POOLS["week.9"] = [
    ("*", "", "THE THAW THAT LIED",
     "The ice let go in the ninth week and the streets turned to soup. Everything that had been frozen"
     " in place for a month was now moving, and everybody who went out had to move with it. Mud to the"
     " knee, and what the mud was hiding."),
    ("*", "", "WHAT THE WINTER ATE",
     "The stores are lower than anyone said at the start of the week. {n} of us went through the bins "
     "one by one, and the numbers did not change, and then they did. It is not the number that "
     "matters. It is how long the cook stands at the door before saying it."),
    ("W", "", "THE SECOND CHECK",
     "Isaac ordered a second head count at the gate, and every Wolf was marked off against the first. "
     "The numbers were not the same. Nobody will say who the extra was, or who is missing, and the dog"
     " line is the only one that knows what it smells."),
    ("S", "", "THE ELDERS DOUBLE THE WATCH",
     "The Elders doubled the shoreline watch after a whistle came from the wrong direction in the "
     "night. The watchers stood in their coats until dawn with their bows strung, and when the light "
     "came it was a seal on the rocks, fat and unbothered. Nobody laughed. Everyone wanted to."),
]

POOLS["week.10"] = [
    ("*", "", "THE TIRED WEEK",
     "By the tenth week everybody is tired in the same way, a gray flat kind of tired that makes a "
     "raid feel like a long walk to a door. We are {n}. We carry each other's packs without asking and"
     " we do not talk about the end."),
    ("*", "", "A CANDLE END",
     "Someone found a box of candle ends in the cellar of a house we raided and set one at every bunk."
     " They burned for an hour each. The camp was warm for a night in a way that no stove had managed,"
     " and the smell of wax stayed in the rooms for a week."),
    ("W", "", "ISAAC ASKS FOR NUMBERS",
     "Isaac stood on the ramp with a clipboard and asked each squad for its count, and the squads gave"
     " them: bodies, bullets, beans. The numbers were all low. He nodded at each one and wrote it "
     "down. It was the first time anyone had heard him say thank you."),
    ("S", "", "THE STORM SONG",
     "A storm came in off the water and the Elders sang to it for two nights, a long dull call and "
     "answer in the longhouse, and the roof held. Afterward an old man said the Prophet had never once"
     " asked the sea for anything. She had asked it to take her time."),
]

POOLS["week.11"] = [
    ("*", "", "ONE WEEK AFTER THIS",
     "Someone chalked a big 1 on the wall by the stove in the eleventh week, and nobody rubbed it out."
     " We look at it when we pass. It is only a number. It has the weight of the whole winter in it, "
     "and {n} of us walk under it every morning."),
    ("*", "", "THE LAST GOOD BOOTS",
     "The last pair of good boots went to the one who needed them least, because that one asked. It "
     "was not fair, and everyone knew it, and nobody said so. The eleventh week has a way of making "
     "small unfairness feel like a matter of principle."),
    ("W", "", "THE ARMORY IS OPENED",
     "Isaac opened the armory and handed out the last reserve of rounds, five to a Wolf. He said it "
     "was for the last week and no earlier. Nobody asked what the last week was. The squads sat in the"
     " tunnel and cleaned rifles that were already clean."),
    ("S", "", "THE ELDERS GIVE THE LAST BLESSING",
     "The Elders passed along the benches with a bowl of ash and marked each forehead with a thumb, "
     "and said that what the winter began the faithful would end. It is an old ritual, older than the "
     "island. The ash was warm. Nobody wiped it off."),
]

POOLS["week.12"] = [
    ("*", "", "THE LAST WEEK",
     "It is the twelfth week, and the whole camp knows it without anyone saying so. We eat what is "
     "left. We carry what we can. {n} of us are standing, and the road out is the one we know best, "
     "the one that has already cost us."),
    ("*", "", "EVERYTHING WE HAVE LEFT",
     "Every pack went onto the table in the twelfth week and was counted: rope, rounds, rags, bread. "
     "It was a thin little heap. It was ours, and we sat around it as if it were a fire. Whatever "
     "comes down the road next, it will find us sitting here."),
    ("W", "", "THE WALL IS FULL",
     "Every post on the stadium wall is manned in the last week, and the line of rifles against the "
     "sky looks like a fence of its own. Isaac is on the ramp with the radio. He has not slept. {n} "
     "Wolves are waiting for whatever the day brings to the gate."),
    ("S", "", "THE ISLAND SINGS IT OUT",
     "The whole island sang the Prophet's last hymn in the twelfth week, a thin hundred voices across "
     "the frozen shingle, and the water answered with a long grinding sound of ice. It does not matter"
     " what comes. The faithful finish what they begin."),
]

POOLS["love.spark"] = [
    ("*", "love", "THE COLD END OF THE WATCH",
     "{A} always took the cold end of the night watch, the stretch by the broken window where the wind"
     " came in sideways. {B} noticed on the fourth night and traded places without a word. Next night "
     "{A} was back at the window again, and so was {B}, an arm's length away, and neither of them "
     "mentioned the swap or the wind."),
    ("*", "love", "A GLOVE ON THE PIPE",
     "The left glove turned up on the stove pipe one morning with its thumb mended in green thread "
     "that did not match anything. {B} wore it all day and checked who was looking. {A} was across the"
     " room cleaning a magazine and did not look up once, which is how {B} knew."),
    ("*", "love", "LAUGHING AT THE DEBRIEF",
     "It was {B}'s impression of the sergeant that did it, a squint, a cough and a long dull sigh, and"
     " {A} laughed so hard it came out as a squeal in the middle of a briefing about dead ground. "
     "Everybody turned. {B} kept a straight face for a full ten seconds and then lost it too, and the "
     "sergeant took both their names."),
    ("*", "love", "WHOSE HANDS WERE SHAKING",
     "{B}'s hands shook so badly while loading that the first round skittered across the floor. {A} "
     "did not say a word. {A_He} knelt, picked it up and put it in {B}'s palm, and closed {B_his} "
     "fingers over it, and held on a second longer than loading takes."),
    ("*", "love", "THE FIFTH BAR",
     "{B} hummed when nervous, always the same four bars of something from before, and the camp had "
     "stopped hearing it. {A} had not. {A_He} had worked out where the tune broke off, and one evening"
     " on the roof hummed the fifth bar, wrongly, to see what {B} would do."),
    ("*", "love", "A SPLINTER, AND AFTER",
     "{A} pulled the splinter out of {B}'s palm with a needle and a lot of swearing, and then went on "
     "holding the hand under the lamp, turning it as though there might be another one. There was not."
     " {B} let it be examined for a good long minute, and said afterward that it was the best minute "
     "of the week."),
    ("*", "love", "THE ROOF, THE QUIET",
     "They had both climbed to the roof to be alone. It took them a while to notice. {A} sat down at "
     "one end of the ridge and {B} at the other, and for an hour they watched the same dark street and"
     " the same grey smear of sky, until {B} slid over three tiles to share a blanket that was too "
     "thin for one."),
    ("*", "love", "THE LONG WAY ACROSS THE YARD",
     "In the middle of a bad raid, with everything coming apart, {A} shouted {B}'s name louder than "
     "anyone else's and kept shouting until {B} was through the door. Later, over a cold meal, someone"
     " mentioned it. {A} said it had been a long way across the yard. {B} studied {B_his} bowl, "
     "grinning."),
    ("*", "love", "A BOWL NOBODY ASKED FOR",
     "{B} had been on a double shift and skipped the evening meal. The bowl turned up beside the bunk "
     "anyway, still hot, with the good half of the bread on top. {A} was suddenly very busy with a "
     "bootlace three bunks along, and {B} ate every scrap and kept the spoon."),
    ("*", "love", "THE WRONG BUNK",
     "{A} woke in the night with a nightmare and found {B} sitting on the edge of the next bunk with a rag, holding "
     "it against {A_his} forehead, not saying anything. The shaking stopped after a time. {B} left before the light, "
     "and the rag was still damp at breakfast, folded under the pillow."),
    ("*", "love", "A KNOT WITHOUT A LESSON",
     "{B} showed {A} how to tie the bowline once, slowly, and {A} got it wrong on purpose three times "
     "to make {B} do it again. By the fourth time the rope was hardly the point. They were sitting "
     "shoulder to shoulder on a crate, hands knotted up together in the same loop, and nobody was "
     "learning anything."),
    ("*", "love", "THE ONE WHO WAITED UP",
     "{A} stayed at the gate until the last patrol came in, the way the camp did for no one else. "
     "Nobody asked who {A} was waiting for. {B} came through at the end of the line, grey with cold, "
     "and found {A} with a mug of something hot already in {A_his} hands, as if it had been poured by "
     "accident."),
    ("*", "love", "THE SEWING SCISSORS",
     "{B} cut {A}'s hair in the yard with the sewing scissors, because the straight edge on the raider"
     " crop had gone ragged, and {A} sat very still with a sheet around {A_his} neck. It took longer "
     "than it needed to. When it was done {B} brushed the clippings off {A}'s collar one at a time."),
    ("*", "love", "WHAT IT WAS FOR",
     "Everyone knew {A} kept {A_item} close and no one asked why. {B} asked on a night with nothing "
     "else to talk about, and {A} told {B}, quite plainly, and then did not look at {B} for a while. "
     "{B} stayed where {B_he} {B_was} sitting, and after a while moved over a little to be nearer."),
    ("*", "love", "THE SECOND CUP",
     "{A} always made tea for one, a thin brown water from last year's leaves, and one cold morning "
     "{A} made two without noticing, and set the second cup beside {B}'s elbow. {B} looked at it for a"
     " moment as if it might be a trap. Then {B} drank it, burning, in three swallows, and said it was"
     " good."),
]

POOLS["love.grow"] = [
    ("*", "love", "WHAT THEY SAY IN THE DARK",
     "Past midnight, when the others were asleep, {A} and {B} talked in whispers about nothing: the "
     "taste of an orange neither had ever eaten, the name of a street, what a ceiling felt like with "
     "no water stains. It was the voice more than the words. In the morning they went through the day "
     "like strangers, and in the next night's dark did it again."),
    ("*", "love", "A NAME STITCHED IN THE LINING",
     "{A} found {B}'s name in the lining of the coat, in white thread, crooked, the letters sewn by someone who had "
     "never learned to sew. It had been there for weeks. {A} wore the coat through two raids with {B}'s name against "
     "{A_his} ribs and said nothing, and on the third morning put on the coat and picked up {B_his} name from the "
     "table to return it."),
    ("*", "love", "WASHING IN MELTED SNOW",
     "They washed together in the cold room behind the kitchen, with a pot of snow melted on the "
     "stove, taking turns pouring. It was the least romantic hour of the week, and the longest. {B} "
     "washed {A}'s back and counted the scars. {A} counted {B}'s. There were more than either had "
     "known to say."),
    ("*", "love", "THE HALF NEITHER WOULD TAKE",
     "There was one hot meal and two people at the table, and each of them pushed the bigger half "
     "across to the other until the bowl had gone round twice and the soup was cold. The cook took it "
     "away in disgust and gave them each a spoon of the pot scrapings. They ate looking at each other "
     "and laughing, for once, at the same joke."),
    ("*", "love", "READING BY MATCH LIGHT",
     "{B} could read and {A} could not, and they did not talk about it. They sat in the pantry with a "
     "mouthful of matches and a torn paperback, and {B} read aloud one line at a time, and when the "
     "match burned down {A} struck the next. It took six weeks to finish. {A} kept the last page "
     "folded in {A_his} pocket after."),
    ("*", "love", "NO MUSIC AT ALL",
     "There was no music in the camp, a battery long since dead and a fiddler long since buried, but "
     "they danced anyway one evening between the cots, in the half dark, to {B}'s humming. It was a "
     "bad dance and a slow one. A third person came in for a blanket, looked at them, and walked back "
     "out with nothing."),
    ("*", "love", "A KEY NO LOCK FITS",
     "{A} pressed {A_item} into {B}'s hand without explaining it, and when {B} tried to give it back, "
     "folded {B_his} fingers shut. {B} carried it for a week. It was heavier than it looked. Every "
     "time {B} reached into a pocket and felt it there, {B} knew exactly how much had just been "
     "trusted."),
    ("*", "love", "THE HOLE IN THE ROOF",
     "The roof leaked over their corner, and instead of fixing the patch they moved the bunks to the "
     "dry side and left the hole open. On a clear night you could see through it to a bright strip of "
     "stars, a cold gap in a ruined sky. They lay with their heads together and named the ones that "
     "moved, which were probably aircraft, or satellites, or ghosts."),
    ("*", "love", "LEARNING EACH OTHER'S SILENCES",
     "{A} went quiet when afraid, and {B} when angry, and for months each had mistaken the other's "
     "silence for the wrong thing. One long night in a stairwell they finally said so. It was a short "
     "conversation and an enormous relief. After that, a silence between them was a place to rest."),
    ("*", "love", "AFTER THE RAID, IN FRONT OF EVERYONE",
     "{A} came through the gate with hands that would not stop shaking, and {B} crossed the yard "
     "without breaking step and took both of them in {B_his} own. People looked. Neither noticed. The "
     "two of them stood there until the shaking quit, breathing together in the cold, and nobody in "
     "the whole camp thought to say a word."),
    ("*", "love", "THE PLAN FOR AFTER",
     "They had started talking about after, in a low half-joking way, as though it were something with"
     " a postal address: a house, a window, a dog that had never bitten a stranger. It was a game, and"
     " it was not. {A} would lay out the rooms and {B} would add a door. Neither said what they would "
     "be doing there."),
    ("*", "love", "ONE CUP, TWO TURNS",
     "There was one cup for the night shift, and they made it a rule to drink in turns, a swallow "
     "each, passing it back and forth like a promise. It meant the other was awake. It meant {A} had "
     "to hold on to the cup in the cold, and {B} the whole hour in between, and every morning the "
     "dregs were shared."),
    ("*", "love", "BACK TO BACK",
     "They slept back to back now, the old trick of the road, so that neither could be surprised from behind. In the "
     "first weeks it had been tactical. Now {A} wakes if {B} turns over, and {B} reaches out a hand in sleep to "
     "check that {A} is there, and finds {A_his} hand already waiting."),
    ("*", "love", "THE SCAR AND ITS STORY",
     "{B} had a long white scar across the ribs that nobody had ever seen, and in the washroom {A} saw"
     " it by accident and looked away. {B} told {A} anyway, in a flat low voice: the night, the road, "
     "the blade. It was the longest {B} had talked in a year. {A} kissed the scar once and put {B}'s "
     "shirt back on."),
    ("*", "love", "WHAT THEY TOOK TO THE ROOF",
     "On the cold clear nights they took a blanket and a stub of candle to the roof and sat with their"
     " legs hanging over the water, watching the long dark streets for the movement of anything at "
     "all. Mostly nothing came. It was their one hour, and neither would have traded it for the fire."),
]

POOLS["love.wed"] = [
    ("W", "love", "UNDER THE FLOODLIGHTS",
     "They married on the ramp under the east floodlights, because it was the only place in the "
     "stadium with enough light to see each other's faces. A dog handler tied a leash cord round their"
     " wrists. Rings were hammered from a bent bolt. Half the Wolves who showed up to watch had come "
     "to complain about the noise, and stayed to clap."),
    ("W", "love", "THE RADIO READ THE VOWS",
     "There was no priest left in the stadium, so the radio operator read the vows into the handset, "
     "one clause at a time, and the couple repeated them standing in the signal room with the dial lit"
     " green between them. Out in the dark a patrol heard it, and answered with three clicks. That was"
     " all the congratulation the world could manage that night."),
    ("W", "love", "BEANS AND BUNKS",
     "They pushed two bunks together in the tunnel and called it a ceremony. The cook made a stew with"
     " the last tin of peaches in it, and there was a speech from the kennel master that was mostly "
     "about a dog. They were married by nine and asleep by ten, because the day had been long and the "
     "raids start early."),
    ("W", "love", "SIGNED IN CHALK",
     "Isaac signed it, because somebody had to, with a stub of chalk on the concrete wall: two names "
     "and a short line between them. He said it was the first wedding on the stadium register in three"
     " years. The couple stood side by side in their one clean shirt each and did not look at the "
     "chalk. They looked at each other."),
    ("W", "love", "THE KENNEL MASTER MARRIED THEM",
     "The kennel master had never married anyone, and said so, and then did it anyway, in the straw of the whelping "
     "pen with a litter of pups chewing on the bootlaces. The kennel master asked if they would keep each other "
     "warm, fed and out of trouble. They said yes to all three. The pups added their own opinion."),
    ("S", "love", "AT LOW TIDE",
     "The Elders blessed them on the shingle at low tide, with the sea gone far enough out that the "
     "whole shore lay open to the sky. A thumbprint of salt on each forehead, a whistle from the "
     "oldest woman, and then everyone walked out across the wet sand to the water's edge and turned "
     "back, together, to the island."),
    ("S", "love", "SALT AND ASH",
     "The Elder held a bowl of salt in one hand and ash in the other and said the faithful take both: "
     "the sting and the cleaning. The couple each took a pinch and rubbed it into the other's palm. "
     "Then a long whistle ran along the cliffs, from watchpost to watchpost, and the whole island "
     "knew."),
    ("S", "love", "WHISTLES FOR THE TWO OF THEM",
     "The whole village stood on the shore and whistled the long low note of welcome, the one kept for"
     " the returning dead and, rarely, for the newly joined. It went on a long time. The couple held "
     "hands in the middle of it and did not know where to look, and the Elder put a hand on each cheek"
     " over the scars."),
    ("S", "love", "THE CORD AND THE KNOT",
     "They were bound with a cord of nettle fibre by the oldest woman in the village, one loop for each, and a knot "
     "between. The old woman said a knot is only as strong as the two who tie it. Then the cord was cut and one half "
     "given to each. They hang the halves above the bunk now."),
    ("S", "love", "A VOW BEFORE THE PROPHET'S NAME",
     "They made their vow facing the cliff where the Prophet's name is cut in the rock, a plain stone,"
     " a plain hand. It was short. Behind them the faithful sat quiet with their bows across their "
     "knees. The sea was loud. Neither could hear the other's words and neither needed to, because "
     "they had said them a hundred times already."),
]

POOLS["love.rift"] = [
    ("*", "love", "THE RAID WITH THE CRACKED RIB",
     "They fought in the cold room behind the kitchen in low furious voices, because the walls were thin and "
     "everybody listened. {B} wanted {A} to skip the raid with the cracked rib. {A} said somebody had to go. Neither "
     "said what they meant, which was: I cannot do this without you. {A} went out at dawn, and {B} carried {A_his} "
     "pack to the gate without looking at {A}."),
    ("*", "love", "THE HALF-FINISHED SENTENCE",
     "{A} started a sentence at supper and did not finish it, and {B} finished it wrongly, loudly, in "
     "front of everyone. The camp ate in studied silence. After the meal each went to a separate end "
     "of the building. It took three days, a cup of soup left on a windowsill and a very small apology"
     " to repair it."),
    ("*", "love", "WHO GOT THE LAST BOOTS",
     "There was one decent pair of boots in the camp, and each wanted the other to have them. It "
     "started as a joke, then became a row, then turned vicious about whose feet were worse. They did "
     "not speak for two days. Somebody else took the boots, a third person, a stranger. They sat on "
     "the same crate that night and looked at the empty hook."),
    ("*", "love", "THE CRUEL THING ABOUT THE KEEPSAKE",
     "{B} said it in the heat of the moment, a cruel thing about {A_item} and what it was worth. {A} "
     "went white. {B} would have given a year to take it back. {A} did not shout. {A_He} walked out "
     "into the yard and stood in the cold until {B} came out, and after that there was a long, careful"
     " quiet."),
    ("*", "love", "THE ARGUMENT ABOUT AFTER",
     "They had never talked about after, only joked about it, and one night it turned into a real "
     "conversation. {A} wanted to stay. {B} wanted to leave. Neither gave way. They did not sleep back"
     " to back that night, and in the morning neither said the other's name until the evening meal, "
     "and then only to ask for the salt."),
    ("*", "love", "THE ONE DOOR THAT WORKED",
     "There are no good doors in the camp, so {B} slammed the one that worked, a flimsy thing of "
     "plywood, and it came off a hinge. {A} stood in the sudden draught and laughed in spite of "
     "everything. {B} came back in to demand what was funny, and the fight, which was about something "
     "real, never quite got started again."),
    ("*", "love", "SILENCE AT THE GATE",
     "After the fight {B} stood at the gate for the whole of the evening watch and did not look round."
     " {A} stood at the other end. Between them the guard dog trotted from one to the other, "
     "bewildered, and sat down in the middle. At the changeover they had to walk past the dog "
     "together, and that was the end of it."),
    ("*", "love", "WHAT NEITHER WOULD TAKE BACK",
     "It was a hard thing said, and neither took it back. They kept working side by side, passing "
     "tools, trading shifts, civil as strangers, and the camp watched and said nothing. It is possible"
     " to be in love with a person and not forgive them. {A} sleeps on the bunk by the door now, and "
     "{B} leaves the lamp on."),
]

POOLS["kin.par"] = [
    ("*", "par Bkid", "HAIRCUT BY THE LAMP",
     "{A} cut {B}'s hair with the kitchen scissors under the one good lamp, and the fringe came out "
     "crooked, and {B} said so. {A} said the crooked side was the side the wind blows from and no "
     "raider needed to see. {B} laughed, and then went still, because a lock of {A}'s own hair had "
     "fallen into the cutting, and it was grey."),
    ("*", "par Bkid", "WHAT A PIZZA WAS",
     "{B} had asked what a pizza was, and {A} tried to explain with a flatbread and a spoon of tomato "
     "paste, cheese from memory and a very serious face. {B} ate it all and said that was not a pizza."
     " {A} said that was the closest anyone alive could make it, and {B} said that was the problem."),
    ("*", "par Bkid", "THE COUGH IN THE PILLOW",
     "{B} had been hiding a cough in a pillow for two nights, a dry little cough, and {A} knew by the "
     "second. In the morning {A} wrote down two lines of a list in the dirt of the yard: warm the "
     "room, find the honey. By evening there was a honey jar on the shelf with {A}'s name scratched on"
     " the lid."),
    ("*", "par Bkid", "STANDING ON A CRATE",
     "{B} stood on a crate at the wall check so that {B_his} head came up to {A}'s shoulder, and {A} said nothing "
     "about it. Everyone who passed looked at the two of them, side by side, one tall and one pretending, and each "
     "remembered someone who had once stood on a crate for them."),
    ("*", "par Bkid", "PRETENDING NOT TO WAIT",
     "{B} was at the gate when the raid party came in, and was not waiting, only checking the latch, "
     "only passing through to the water barrel for the fourth time. {A} saw {B} from fifty yards off "
     "and slowed to a walk, so as not to be seen to run. They met at the latch and neither said a "
     "word, and {B} took {A}'s pack."),
    ("*", "par Bkid", "HOLD THIS UNTIL I'M BACK",
     "{A} put {A_item} into {B}'s hands before the raid and said to hold it until {A_he} came back. It"
     " was heavier than {B} had expected. {B} sat with it on {B_his} knees on the doorstep, all "
     "afternoon, and did not put it down once, and when {A} came through the gate {B} was still "
     "sitting there."),
    ("*", "par Bkid", "THE DOG WITH ONE PAW",
     "{B} woke with a nightmare, and {A} told the story of the dog that found the way home, only in {A_his} version "
     "the road was shorter and no one died on it. {B} noticed. {B} said the dog would have lost a paw. {A} said all "
     "right, one paw, and went on, and {B} slept before the dog arrived."),
    ("*", "par Bkid", "THE BOOTLACES",
     "{B} had tied {A}'s bootlaces to the chair leg while {A} dozed, and then was too frightened to "
     "move, because {A} was not a person you played tricks on. {A} woke, looked at the laces, looked "
     "at {B}, and untied the chair with great dignity. Then {A} tied {B}'s to the table. It was the "
     "best afternoon of the winter."),
    ("*", "par Badult", "THE BETTER SHOT",
     "{B} was the better marksman now, and both knew it, and neither mentioned it. At the range {A} "
     "stood a pace back, arms folded, calling the wind. {B} called it back, a half-point different, "
     "and hit. {A} nodded once. That was the whole of the ceremony, and it was bigger than any wedding"
     " in camp."),
    ("*", "par Badult", "CHECKING THE POCKETS",
     "Every morning {A} still patted down {B}'s pockets before a raid for water, a bandage, a spare "
     "lace, the way {A} had when {B} was small. {B} stood still for it. Neither mentioned that it was "
     "no longer for {B}'s sake. It was the one thing in the camp that {A} was sure how to do."),
    ("*", "par Badult", "WHO MENDED THE COAT",
     "{B} mended {A}'s coat on the long dark evenings, and found the stitches in the cuff, tiny, even,"
     " a hand {B} had known as a child. {A}'s hands had shaken lately. {B} did not comment. {B} put "
     "the needle through the cuff in a slow green line and said the old stitching was still good."),
    ("*", "par Badult", "THE BRIDGE RAID BAG",
     "{A} said {B} was not going on the bridge raid, and {B} said {B_he} {B_was}, and the argument ended with {A} "
     "packing {B_his} bag anyway, a bandage in the top, a scrap of bread, the lucky stone from {A_his} own pocket. "
     "At the gate {A} said be careful in the voice of someone talking to a soldier. {B} said it back."),
    ("*", "par Badult", "THE OTHER PARENT",
     "{A} had never spoken of {B}'s other parent, and on a night with a fever and no sleep, finally "
     "did: the name, the laugh, a small cruelty and a large kindness, the way they had walked out of "
     "the zone together. {B} listened with a blank face. In the morning {B} did the dishes without "
     "being asked, which was the highest praise {B} could give."),
    ("*", "par Badult", "THE ROOF AND THE KNEES",
     "{A} and {B} patched the roof together on a dry afternoon, and {A} came down the ladder very "
     "slowly, wincing on every rung. {B} held the ladder and made no comment. At the bottom {A} "
     "straightened up, brushed off both hands and said that was a good job, and that the knees were "
     "fine."),
    ("*", "par Badult", "WHO CARRIED WHOSE PACK",
     "On the long walk back {B} took {A}'s pack without a word and hung it over the front of {B_his} "
     "own. {A} opened {A_his} mouth to protest and shut it again. Neither spoke for the whole of the "
     "last two miles. At the gate {A} said thank you, very stiffly, to the air."),
    ("*", "par", "THE GOOD HALF OF THE BREAD",
     "{A} always gave {B} the good half of the bread, and always said {A_he} had already eaten. {B} "
     "had not believed it since the age of nine. They had never spoken of it. Tonight {B} broke the "
     "loaf in two, took the smaller piece and set the bigger one in front of {A}, and waited, and {A} "
     "ate."),
    ("*", "par", "AT THE DOOR BEFORE A RAID",
     "{A} said the same three words at the door before every raid, always the same, never loudly, and "
     "{B} had learned them by heart as a child and never said them back. This morning {B} said them "
     "back. {A} paused with a hand on the frame. Then {A} nodded and walked out into the grey."),
    ("*", "par", "THE JOKE FROM BEFORE",
     "There was a joke between them, one that went back to the old camp and had no punchline, only a "
     "phrase and a look. They used it at funerals, in firefights, at supper. A newcomer once asked "
     "what it meant. {A} and {B} looked at each other, and burst out laughing, and neither could "
     "explain."),
    ("*", "par", "MISTAKEN FOR SIBLINGS",
     "A new arrival took {A} and {B} for siblings, and neither corrected it. {A} was secretly pleased."
     " {B} was secretly pleased, too, and annoyed to be. At the evening meal they sat shoulder to "
     "shoulder with the same dark brows, eating the same slow way, and the new arrival slowly saw it "
     "was wrong, and said nothing."),
    ("*", "par", "THE STOVE WOULD NOT MEND ITSELF",
     "{A} sat beside {B}'s bunk at the end of the day, which {A} had done since {B} was small and "
     "never admitted. The breathing was slow and the face was unguarded, and for a minute {A} was a "
     "person who had no enemies. Then {A} stood up, because the stove would not mend itself, and went "
     "on."),
]

POOLS["kin.sib"] = [
    ("*", "sib", "THE RATIONS ONE STOLE",
     "{A} stole a tin of beans from the store to give to {B}, and {B} stole one from the same shelf to"
     " give to {A}, and the cook who counted the tins at the end of the week found two missing and a "
     "very large silence between the two of them at supper. Neither confessed. Both ate with their "
     "heads down, grinning at their plates."),
    ("*", "sib", "THE SAME VOICE ON THE RADIO",
     "The radio mixed {A} and {B} up so often that the operators stopped bothering to ask who was "
     "speaking. They had the same flat way of saying a number, the same breath before bad news. Once "
     "{B} answered a call meant for {A} and said it was fine, and {A} was home asleep, and no one was "
     "hurt, and no one ever worked out how {B} knew."),
    ("*", "sib", "WHO WAS BETTER AT SHOOTING",
     "They had been competing since childhood and still were. At the range the new people watched {A} "
     "and {B} shoot in turn, never speaking, never missing by more than a hair. Ten rounds each, and "
     "the targets looked the same. The tally was kept on the barrel wall and neither would let the "
     "other see the numbers."),
    ("*", "sib", "THE SCAR ON THE KNEE",
     "{B} had a scar on the left knee from the fence {A} had dared {B} to climb, and {A} knew every "
     "one of the eight stitches. In the cold it ached, and in the cold {A} always seemed to find a "
     "reason to sit beside {B} with a warm stone wrapped in cloth. It had never been mentioned."),
    ("*", "sib", "THE BUNK THEY SPLIT",
     "There was one bunk and two siblings and a long-standing rule: you take it by night if I take it "
     "by day. {A} and {B} had kept the rule for years, and the camp had learned to leave the bunk "
     "made. Whoever came in first found it still warm, and said thank you to the empty room."),
    ("*", "sib", "THE ONE TIME IN TWENTY YEARS",
     "In twenty years {B} had been right about something exactly once, and the one time was this: {A} "
     "should not have taken the bridge. {A} was lying in the infirmary with a cracked collarbone when "
     "{B} walked in. {B} opened {B_his} mouth. {A} said, you are going to enjoy this. {B} did, "
     "enormously, for a long time."),
    ("*", "sib", "THE LETTER TO THE DEAD",
     "There was a letter, and each of them had written half. {A} had no words for the bad part, and "
     "{B} had no words for the good. They put the halves together on a flat stone, under a smaller "
     "stone, and sat beside it. They did not read it aloud. They did not need to; they had both "
     "written the same last line."),
    ("*", "sib", "COVERING FOR EACH OTHER",
     "{A} had broken the rule about leaving the post, and {B} said it had been {B}, and {B} took the "
     "double shift. Next month {B} broke the same rule and {A} took the blame. Between them there is a"
     " ledger no one else can read, with debts that run both ways and never close."),
    ("*", "sib", "NOT THE BIG ONE",
     "{A} was older and {B} was taller, and the question of which of them was the big one had been "
     "settled by nobody. At the checkpoint they stood close, shoulder to shoulder, and the guard "
     "looked from one to the other and asked which was in charge. They answered together. They "
     "answered the same word."),
    ("*", "sib", "THE THING THEY NEVER SAY",
     "There was a night, years back, that neither had ever mentioned. They both knew. It sat between "
     "them at every meal like a third person at the table. Tonight {A} asked {B} to pass the salt, and"
     " {B} did, and their fingers touched, and for once nobody looked away."),
    ("*", "sib", "THE KNIFE FOR A NAME",
     "{A} gave {B} the knife on a quiet evening, no ceremony, just held out on the flat of the hand. "
     "The handle had been worn smooth by two lifetimes of use. {B} took it and weighed it. Then {B} "
     "gave {A} something back, a small blue stone from the river, and the two of them sat with the "
     "exchange between them for a long time."),
    ("*", "sib", "THE PRANK THAT WENT WRONG",
     "{B} filled {A}'s boots with cold water as a joke, and {A} wore them to the gate before noticing."
     " It would have been funny if the infected had not been ten yards from the fence. Afterward they "
     "sat in the cellar with feet in the same basin and a cold, mutual, murderous good cheer."),
    ("*", "sib", "BACK TO BACK IN THE STAIRWELL",
     "They fought in a stairwell on the raid, back to back, each one covering the other's blind side, "
     "and neither said a word through the entire fight. It was the way they had done it since they "
     "were small. Afterward, bleeding and out of breath, they leaned against opposite walls and began "
     "to laugh."),
    ("*", "sib", "CRACKERS AND A CANDLE",
     "The last birthday either of them remembered was the one with the cake made of crackers, and "
     "every year they kept it by finding something to stack and light. {A} produced three crackers and"
     " a stub of candle. {B} pretended to be surprised. They blew it out together, which is not how it"
     " is done, and ate the crackers in small respectful bites."),
    ("*", "sib", "WHO FED WHOM",
     "{A} had been feeding {B} for so long, even when {B} could feed {B_himself}, that the camp had "
     "forgotten who the elder was. At the evening meal {A} pushed over the bowl. {B} pushed it back. "
     "They sat looking at the bowl as if it were a map, and then each ate half, loudly and without "
     "further discussion."),
    ("*", "sib", "LEARNING THE OTHER'S TELL",
     "After years of watching, {B} knew when {A} was lying, because {A} touched {A_his} ear. {A} knew "
     "when {B} was afraid, because {B} stopped blinking. They used it. Across a crowded room {A} would"
     " touch an ear and {B} would nod, and a negotiation would be over before the first word."),
    ("*", "sib", "THE ROOM WITH ONE WINDOW",
     "They shared a room with one window, and on the long grey days they sat on either side of the "
     "sill, not talking, watching the same wet street. It was a companionable silence. Only the two of"
     " them knew that it was the same silence they had shared as children, in another room, in another"
     " life."),
    ("*", "sib", "THE SECOND SHOT",
     "On the range {B} missed twice in a row, which never happened. {A} came up behind and said "
     "nothing, only set {B}'s shoulder a fraction lower. The third shot went home. {A} walked away. "
     "Neither of them ever mentioned the shoulder, and neither ever forgot it."),
    ("*", "sib", "THE DEBT NEITHER TALKS ABOUT",
     "There was a night on the road when {A} had carried {B} half a mile with a broken leg, through "
     "snow, past things that moved. They had never discussed it. Now, years later, in a safe warm "
     "kitchen, {B} put a cup of tea beside {A}'s elbow without a word. {A} drank it. That was the "
     "whole of the conversation."),
    ("*", "sib", "THE DOOR KEY",
     "The only thing left of the house was one door key, and each of them wanted to be the one who "
     "kept it. They fought in whispers for a week. In the end {A} won, and wore it on a string, and "
     "{B} asked every few days to hold it for a minute. {A} always said yes, and always counted to "
     "sixty."),
]

POOLS["kin.elder"] = [
    ("*", "Aelder Bkid", "WHAT A TUESDAY WAS",
     "{B} asked what a Tuesday was, and the old one put down the knife and thought about it. Not a day"
     " of the week, {A} said, a feeling, the part where nothing happens: you get up, and the buses "
     "run, and you complain about it, and the whole world stands still for you to complain in. {B} "
     "frowned. It sounded like an awful place."),
    ("*", "Aelder Bkid", "THE KNOTS IN THE OLD HANDS",
     "{A} taught {B} the three knots that matter, the bowline, the clove, the one for a splint, with "
     "hands so stiff it took a minute to close them. {B} got it first time and was pleased. {A} said "
     "the knot was nothing and the hands were everything, and held them out to be warmed by {B}'s."),
    ("*", "Aelder Bkid", "THE STORY ABOUT THE FISH",
     "{A} told {B} the long story about the fish nobody caught, the one in the lake behind the house "
     "before the Outbreak, the one with a name. {B} had heard it twelve times and corrected {A} on the"
     " ending. {A} said the ending was true, and {B} sat down to hear it again."),
    ("*", "Aelder Bkid", "THE OLD SONG",
     "{A} did not remember many things now, but there was a song, and {A} sang it to {B} each night "
     "with the words coming out in the wrong order. {B} learned them wrong. Years from now {B} will "
     "sing it wrong on a road somewhere and someone will ask, and {B} will say that is how it goes."),
    ("*", "Aelder Bkid", "WHAT TO DO WHEN THEY COME",
     "The old one showed {B} where to hide if the infected broke the fence: the crawlspace under the "
     "stairs, the dry cistern, the cupboard behind the boiler. {A} did not say it was because {A_he} "
     "would not be able to run. {B} knew. {B} learned every hiding place without a word and with a "
     "very straight face."),
    ("*", "Aelder Bkid", "A MORNING WITH THE SEEDS",
     "{A} kept a paper bag of seeds from before the Outbreak, tomato, bean, a flower with no name, and"
     " on the first warm morning showed {B} how to hold one in the palm. They were so small. {B} "
     "looked at them for a long time. {A} said that is what a promise looks like, and put them back in"
     " the bag."),
    ("*", "Aelder Bkid", "WHO TAUGHT WHO TO READ",
     "{A} had never learned to read well and {B} was learning, and the two of them sat together with a"
     " ripped child's book and sounded out the words. {A} got it wrong, and {B} corrected the old one "
     "gravely. By the last page they were reading in unison. {A} would not say it was the best "
     "afternoon in years."),
    ("*", "Aelder Bkid", "THE COLD HANDS",
     "{B} held {A}'s hands against {B_his} own stomach in the cold, under the blanket, until they warmed. It was a "
     "trick {A} had once used for {B}, long ago, with a different warmth and a different child. Neither said so. "
     "They sat, and the stove ticked, and the old hands slowly lost their blue."),
    ("*", "Aelder Bkid", "THE CHILD ON THE BICYCLE",
     "{A} kept a photograph of a child on a bicycle, and {B} found it in the coat one evening. {A} "
     "said it was nobody, and then said it was someone. {B} did not ask. {B} sat down on the floor "
     "next to {A}'s knee, and after a minute the old one began to tell the whole story."),
    ("*", "Aelder Bkid", "WHAT THE OLD ONE WANTS TO TEACH",
     "{A} wanted to teach {B} everything before there was no more time: the plants, the knots, the old"
     " words for things, the way a lock turns, how to be quiet. There was too much. {B} was too young."
     " {A} sat and watched {B} learning it anyway, with the stubbornness of someone who had decided to"
     " remember."),
]

POOLS["fri.old"] = [
    ("*", "fri", "THE NAME FROM THE SCHOOLYARD",
     "{B} was the one person in camp who still called {A} by the nickname, a stupid soft thing from a "
     "schoolyard that no longer existed. {A} would have hit anyone else. At the gate with a rifle on "
     "{A_his} back and a dead Runner at {A_his} feet, {B} said it quietly, and {A} turned around "
     "grinning like a child."),
    ("*", "fri", "THE STORY THEY GOT WRONG ON PURPOSE",
     "{A} and {B} told the story of how they met at least once a month, each time a little "
     "differently: the dog got bigger, the wall got higher, the enemy got uglier. The camp had given "
     "up asking which version was true. Only the two of them knew that both versions were, and that "
     "the real one had no dog at all."),
    ("*", "fri", "THE JAR THEY BOTH STOLE",
     "Years ago, long before the camp, they had each stolen the same jar of honey from the same shelf "
     "on the same night and run into each other in the dark in the hall. It was the first thing they "
     "had ever shared. It was also, they agreed, the last time either of them had been truly scared of"
     " being caught."),
    ("*", "fri", "WHO COUNTS THE SILENCE ON THE RADIO",
     "When the radio went dead for twenty seconds, which was longer than anyone could stand, {A} did "
     "not say a word. {B} did not either. They looked at each other across the room, the exact same "
     "look, and in that look was twenty years of not needing to explain. Then the radio crackled, and "
     "they both breathed out together."),
    ("*", "fri", "THE BET ABOUT THE NEEDLE",
     "They had a bet going for a decade about whether the Space Needle was still standing. Neither had"
     " seen it in years. On the roof one clear evening {A} pointed at a thin shape in the haze, and "
     "{B} squinted a long time and said it might be a crane. They agreed to call it a draw and not to "
     "check."),
    ("*", "fri", "BACK TO BACK AFTER A RAID",
     "After a bad raid the two of them sat back to back on the cellar steps with their heads together,"
     " a ritual from the old days that nobody had ever explained to anyone. They did not speak. A "
     "small clean silence passed between them, the kind that lets a person put themselves back "
     "together. Then {A} stood up, and {B} stood up, and they went to supper."),
    ("*", "fri", "THE ARGUMENT ABOUT WHO WAS BRAVE",
     "They took turns being the brave one. It had never been agreed. One of them would go first "
     "through a door, and next time the other would, and the system had run for so long that when {A} "
     "hesitated at a stairwell, {B} said, quietly, \"It's your turn,\" and {A} went. It was a joke. It "
     "was also a lifeline."),
    ("*", "fri", "THE JACKET NEVER RETURNED",
     "{A} lent {B} a jacket in the summer of the second year, and had never asked for it back, and it "
     "was now more patch than jacket. {B} wore it on the long raids. Both of them knew exactly what it"
     " was: a promise made of old cloth that neither of them intended to see unpicked."),
    ("*", "fri", "COUNTING WINDOWS",
     "When they were small they used to count windows in the buildings of whatever block they were "
     "hiding in, a game that kept the mind off the dark. They still did it. On the raid, crouched in "
     "the rain under a ruined awning, {A} said eleven. {B} said eleven. They both smiled and neither "
     "said why."),
    ("*", "fri", "WHAT THEY TOLD THE QUARTERMASTER",
     "{B} had lost a pack, and {A} told the quartermaster it had been lost in the same raid as {A_his} own. It was "
     "not true. The quartermaster did not believe it, wrote it down anyway, and gave both of them a long look, and a "
     "replacement, and the two of them left the room trying not to laugh until they reached the stairs."),
    ("*", "fri", "THE FUNERAL THEY LAUGHED AT",
     "At the burial of someone they had both loved, {A} and {B} were seized at the same moment by the "
     "same terrible joke, an old one about the dead man's snoring. They stood at the back, shaking, "
     "faces hidden, and everyone assumed they were weeping. In a way they were. The dead man would "
     "have approved."),
    ("*", "fri", "WHAT THEY CALLED THE GREY COAT",
     "{A} and {B} had a name for the grey coat in the cellar, a dead man's coat that kept turning up "
     "on whoever lost the dice. Nobody else knew it. They would greet each other in the yard by that "
     "name, and the newest recruits would look from one to the other as though a secret religion had "
     "been revealed."),
    ("*", "fri", "WHO SAT NEAREST THE DOOR",
     "They always took the seats nearest the door, one on each side, and had done so for as long as "
     "either remembered. The camp worked out why a long time ago. From those seats you could see every"
     " face in the room and be out in two strides. They still sat there on the warmest nights, long "
     "after it mattered."),
    ("*", "fri", "THE LIE ABOUT THE WOUND",
     "{B} had hidden a cut on the forearm, a clean cut from wire and nothing worse, and {A} was the "
     "only one who noticed. {A} said nothing for a day and then at the evening meal pushed back {B}'s "
     "sleeve in front of everyone and said, \"Look, it's nothing, see?\" The room breathed out. {B} "
     "would not have asked anyone else."),
    ("*", "fri", "THE LAST CIGARETTE",
     "There had been one cigarette between them for three years, kept in a tin, a joke, a promise, a "
     "thing to be shared on the day they were safe. Today {A} opened the tin. It had gone to dust. "
     "They looked at the dust for a long time. Then {B} laughed, and {A} did, and they ate their bread"
     " instead."),
    ("*", "fri", "THE ONE WHO WENT BACK",
     "Once, years ago, {B} had gone back for {A}. Neither of them spoke of it. But in the evening, "
     "when the others sat round the fire telling their heroes, {A} would look across at {B} and raise "
     "a mug, an inch, no more, and {B} would raise one back. It was the entire speech."),
    ("W", "fri", "THE DOG THEY SHARED",
     "At the kennels {A} and {B} had been given the same dog, an ugly brindle thing that chose a "
     "favourite and then ignored them both. They had been furious at each other for a week about it. "
     "Then the dog saved them both at the south fence, and now it lies between the two bunks, snoring,"
     " and each swears it is theirs."),
    ("W", "fri", "THE RADIO CODE",
     "They had made up a code for the radio, a childish thing, a tap-tap-pause that meant I am here, "
     "and in the whole of the Wolves nobody but them understood it. On the long night patrols they "
     "used it in place of speech. Isaac himself once asked what it meant, and both said, with straight"
     " faces, that it was nothing."),
    ("S", "fri", "THE WHISTLE ONLY THEY KNEW",
     "{A} and {B} had a whistle of their own from before the island, three short notes and a fall, "
     "that no Elder had ever taught them. They used it across the shingle at dusk, softly, so it "
     "sounded like a bird. The Prophet's followers are forbidden nothing that harms no one, and this "
     "harmed no one. It was a small, private mercy."),
    ("S", "fri", "THE PRAYER THEY GOT BACKWARDS",
     "They had learned the evening prayer together as children and gotten the last two lines backwards, and had "
     "never been corrected. Now when the whole village sang it they sang their version, under their breath, a beat "
     "behind. An old woman once caught them at it. The old woman said the Prophet would have laughed, and let them "
     "finish."),
]

POOLS["rival"] = [
    ("*", "", "THE THUMB IN THE WATER RATION",
     "{A} measured the water ration with a thumb and {B} measured it with a cup, and neither would "
     "admit the other's way was right. They stood at the barrel each morning like two duelists. The "
     "cook finally put a mark on the inside with a knife. It was exactly halfway between their two "
     "methods, and both of them hated it."),
    ("*", "", "THE ONE WHO HUMMED",
     "{A} hummed while working, and {B} could not stand it. {B} began banging a pot in rhythm to drown"
     " it out. {A} began humming louder. It lasted three weeks. The camp learned to tell the day's "
     "mood by the noise coming from the kitchen, and nobody dared tell them that they were actually in"
     " tune."),
    ("*", "", "THE BEST CORNER",
     "There was one corner in the long room that was dry, and {A} claimed it, and {B} moved in beside "
     "it, and neither said a word. They lay a foot apart all night with their backs turned like two "
     "cats on a wall. In the morning each swore the other had snored, and each was right."),
    ("*", "", "WHO TOLD THE CAMP",
     "{A} told everybody that {B} snored. {B} told everybody that {A} talked in sleep, and things that"
     " could not be repeated. By the end of the week the camp had split down the middle, and a "
     "visiting stranger could not understand why half the room whispered whenever the other half "
     "passed."),
    ("*", "", "THE SALT BETWEEN THEM",
     "At table they would not pass each other anything. The salt went around through a third person, "
     "then a fourth, and arrived a minute late. People started rearranging the seats so that {A} and "
     "{B} were far apart, and the camp, as one, watched them pick their way down opposite sides of the"
     " long table."),
    ("*", "", "SCORES ON THE BARREL WALL",
     "They shot against each other at the range every evening, and the scores were written in chalk on"
     " the barrel wall, and in the dark someone changed them. {A} accused {B}. {B} accused {A}. A week"
     " later the chalk was rubbed out by a child with a rag, and both of them had to start over in a "
     "sullen peace."),
    ("*", "", "THE ACCUSATION",
     "{A} said {B} had taken a tin. {B} said {A} had mislaid it, being the kind of person who loses "
     "things. The tin was found in a pocket two days later, and nobody could remember whose coat it "
     "was. A long, mutual, furious dignity prevailed until the dinner bell."),
    ("*", "", "THE SAME RAID TWICE",
     "They volunteered for the same raid to prove something, and ended up pinned down behind the same "
     "low wall, shoulder to shoulder, in the rain, with a Stalker working along the far side. Neither "
     "spoke. When it was over, each got up and walked back separately, and each reported the other's "
     "work in exact detail, with a grudging accuracy."),
    ("*", "", "THE CATCH",
     "{B} slipped on the ice and {A} caught {B_his} collar before thinking, and for one second they were stuck "
     "there, face to face, breathing steam. Then {A} let go and said, \"Watch your feet.\" {B} said, \"I was.\" Neither "
     "of them mentioned it afterward. Both of them went to supper limping slightly in the same direction."),
    ("*", "", "THE NICKNAME",
     "{A} had a name for {B} that was not a compliment, and the whole camp used it, even the children."
     " {B} pretended not to mind. But on the night the roof came in, {B} heard {A} shout it into the "
     "dark, hoarse and desperate, and {B} came running, and knew then what the name had really meant."),
    ("W", "", "THE COOK AND THE SERGEANT",
     "{A} could not abide {B}'s rules, and {B} could not abide {A_his} excuses, and the stadium's kitchen became the "
     "front line between them. Pots moved overnight. Orders were reissued in contradiction. The kennel master took "
     "bets, and the cook, who was neither, quietly stopped speaking to anyone."),
    ("S", "", "THE SAME PEW",
     "At the evening prayer {A} and {B} always ended up on the same bench, each convinced it was "
     "theirs by right, and the faithful learned to move over. They sat shoulder to shoulder through "
     "the long chant, glaring straight ahead, and when the last whistle faded, rose in the same "
     "instant and went opposite ways."),
]

POOLS["owe"] = [
    ("*", "", "WHAT THE CLICKER MISSED",
     "At {site} on {map}, a Clicker came down the hall on {A} blind and fast, and {B} put a length of "
     "pipe through the fungal plate of its face before it had time to scream. The body folded against "
     "{A}'s boots. {A} stood without moving, looking at the pipe, and then said only, \"That was "
     "close.\" {B} said it was nothing. {A} knew better, and marked it."),
    ("*", "", "THE FLOOR WENT",
     "The floor at {site} gave way under {A} with a long dry crack, and {B} caught {A_his} wrist before {A} had "
     "finished falling. For a while they hung there like that, in the dust, {B} on {B_his} belly with both hands "
     "locked, and {A} kicking at the dark below. Hauled up, {A} could not stop laughing. It was not funny, and it "
     "was all there was."),
    ("*", "", "A BRICK AND A SECOND",
     "{A} had not heard the Stalker. {B} had, from across the room at {site}, and threw the first "
     "thing that came to hand, a half brick, which struck the creature in the ear and made it turn the"
     " wrong way for a full second. That second was enough. Afterward {A} pressed {A_item} into {B}'s "
     "palm, for no reason either would give."),
    ("*", "", "THE SPORES IN THE CELLAR",
     "The Shambler burst at {site}, and the cloud rolled over {A} before the mask went on. {B} did not"
     " think. {B} dragged {A} up the stairs by the harness, coughing, eyes streaming, and held the "
     "door shut with both feet till the air cleared. {A} lay on the grass of {map} breathing like a "
     "bellows and repeating one word, the name of the one who had pulled."),
    ("*", "", "A BELT FOR A LEG",
     "{A} went down at {site} with a wound that did not stop, and {B} was on {A} in three strides, "
     "belt out, pulling the leg tight. It hurt. {A} bit through a glove. The raid carried on around "
     "them, shouting, and {B} did not look up once. Afterward {A} found {B}'s belt in a pocket, still "
     "wet, and kept it."),
    ("*", "", "THE ARROW IN THE SLEEVE",
     "The arrow was meant for {A}, and would have gone through, if {B} had not stepped into the doorway at {site} in "
     "the same breath. It tore a long gash in {B}'s sleeve and a longer one in {B_his} arm. {B} said the sleeve was "
     "ruined. {A} said nothing at all, and folded the torn cloth into {A_his} shirt."),
    ("*", "", "SLAP AT THE STAIRS",
     "{A} froze on the stairs at {site}, caught in the wide empty stare of someone who has seen too "
     "much, with a Runner coming up behind. {B} slapped {A} across the face, hard, and the rest "
     "followed: the shove, the turn, the stairwell door slamming. In the yard {A} touched {A_his} "
     "cheek and said, \"Thanks,\" and {B} said, \"Don't mention it.\""),
    ("*", "", "THE BASEMENT FULL OF WATER",
     "The basement under {site} had flooded to the ceiling, and {A} went in after a pack and did not "
     "come out. {B} went down on a rope. It took two tries to find the collar in the black water and a"
     " third to drag {A} up and over the lip, blue, choking. They sat on the cellar steps afterward "
     "and neither spoke for an hour."),
    ("*", "", "THE LINE OF THE RIFLE",
     "The sniper at {site} had a clear line on {A}, and {B} saw the glint a second before and tackled "
     "{A} flat behind a car. The round took the mirror off the door. They lay there pressed together "
     "in the broken glass, hearts going, until the shadows shifted. {A} said, \"You owe me a mirror.\" "
     "{B} said, \"I'll pay it off.\""),
    ("*", "", "THE SAC IN THE AIR",
     "A Bloater's sac burst in the air over the lot at {site}, and {B} shoved {A} hard to the left so "
     "that the spray fell on the car instead. The paint blistered. The metal screamed. {A} sat down in"
     " the gravel with hands out in front, checking every finger, while {B} stood over {A} breathing "
     "smoke and rage."),
    ("*", "", "THE LAST ROUNDS",
     "{A} ran dry at {site} with a Runner coming through the doorway. {B} tossed over {B_his} own last"
     " magazine without looking, a clean underhand throw, and drew a knife. It was enough. It was "
     "almost not enough. They sat afterward and counted the rounds that remained, which was none, and "
     "{A} said that debt was not a thing money could pay."),
    ("*", "", "THE RALLY POINT",
     "The rest of the party had pulled out of {site} by the agreed time, and {B} had waited behind at "
     "the rally point alone, an hour past the last whistle, for {A}, who was lost in the stairwell and"
     " certain of death. {A} came limping out at dusk to find {B} sitting on the kerb eating a very "
     "small apple."),
    ("*", "", "CUT FROM THE STRAP",
     "{A}'s pack had snagged on the fence at {site} with the infected twenty feet behind, and {B} cut "
     "the strap, knife flashing, and pulled {A} through. The pack stayed on the wire. It had a week of"
     " food and {A}'s only spare boots. Nobody ever mentioned either. They were alive, and the debt "
     "was named."),
    ("W", "", "THE SCAR ON THE ROOF",
     "A Scar with a hammer had {A} pinned against a chimney on the roof at {site}, and {B} took the "
     "hammer in the shoulder rather than see it land. The Wolves in the street below got their rifles "
     "up in time. In the infirmary that night {A} sat at the foot of the cot and said the Scars had a "
     "better aim than expected. {B} said, \"Shut up and hold the lamp.\""),
    ("W", "", "THE WHISTLE THEY HEARD TOO LATE",
     "{A} had not heard the Scars' whistle, and {B} had, a pair of low notes from the rooftops at "
     "{site}, and shouted. Two arrows buried themselves in the doorframe where {A}'s head had been. "
     "{A} sat down in the street and looked at them. After that, {A} listened for whistles with "
     "{A_his} whole body, and thought of {B} each time."),
    ("S", "", "A DOG OUT OF THE DARK",
     "A Wolf dog came at {A} out of the dark of {site}, all teeth, and {B} met it with a hammer before"
     " it could close. The dog yelped and dropped. The shot from the Wolves' rifle came a second "
     "later, and missed. {A} touched the scar on {A_his} cheek and said the Prophet had sent {B} that "
     "day, and {B} said it had been a lucky swing."),
    ("S", "", "THE WOLF AT THE GATE",
     "At {site} a Wolf rifle had {A} in its sights, and {B} saw the muzzle flash first and pulled {A} "
     "behind the wall with the long cry of the faithful, three notes that meant down. Two bullets "
     "splintered the brick above. {A} lay there in the dust breathing hard and repeating the cry, "
     "softly, like a prayer."),
]

POOLS["past.bostonqz"] = [
    ("*", "", "THE BLUE LIGHT AT THE BRIDGE",
     "\"They ran a scanner at the bridge, a blue light on a pole,\" {A} told {B} over the stove, \"and everybody "
     "crossing held their breath like it could see inside.\" A man in {A_from}'s line coughed from the cold. The line "
     "stepped back from the man in one motion, the way water steps back from oil. The soldiers did not shout. {A} "
     "said it was the quietest thing {A_he} had ever seen."),
    ("*", "", "RATION DAY",
     "On ration day in {A_from} you stood from four in the morning with the card in your teeth to keep both hands "
     "free. {A} told it flat, to nobody, feeding sticks to the fire: the clerk's thumb, the punch that sounded like "
     "a tooth coming out. {A_His} mother traded the wedding ring for a week of cards, and never mentioned the ring "
     "again."),
    ("*", "", "LOOK FOR THE LIGHT",
     "There was a poster on the school wall in {A_from} that said LOOK FOR THE LIGHT, and under it, in"
     " a child's hand, somebody had added a firefly. {A} learned to read from the scrap of leaflet "
     "that fell out of a drainpipe. {B} asked what the light was. {A} said, \"Whatever you're walking "
     "toward, and it was never the one they meant.\""),
]

POOLS["past.olydairy"] = [
    ("*", "", "THE LAST COW HAD A NAME",
     "\"We had nine cows the first winter and four the second,\" said {A}, and told {B} what came next "
     "with a face like a closed gate. The dairy farm outside Olympia ran on hay and arithmetic. The "
     "last cow was called Dolly, and she gave milk until the end of March, and everyone in the house "
     "cried when her ribs came through the hide."),
    ("*", "", "THE FENCE OF TIRES",
     "{A_His} father built the fence of tractor tires round the yard, stacked three high and packed "
     "with rubble, and it held. {A} was nine when the first Runner came at it in the dark and the dogs"
     " went mad. In the morning there was a single bloody handprint on a tire at head height. {A} "
     "still sleeps with a clear view of any door."),
    ("*", "", "THE BARN CAT",
     "{A} left {A_from} with a jar of cream, a hatchet and a barn cat who hated {A_him}, and the cat "
     "outlived the cream, the hatchet and the road. {A} told {B} about it with a straight face and an "
     "air of grievance. The cat had died at fourteen, in a drift of straw, entirely unimpressed with "
     "the world."),
]

POOLS["past.tacomadocks"] = [
    ("*", "", "THE CONTAINER MAZE",
     "The Tacoma docks were a labyrinth of rusted containers stacked six high, and {A} had slept in "
     "one for a winter with a family who spoke no common language. They shared a stove the size of a "
     "bucket. {A} told {B} how the walls rang at night with the wind, a long low note like an organ, "
     "and how it never once frightened the children."),
    ("*", "", "THE VIEW FROM THE CRANE",
     "There was a crane on the docks that {A} climbed every evening at dusk, a hundred and forty "
     "rungs, to see the Sound. From up there you could watch the QZ fires burn across the water, small"
     " and orange, and every fire was a house. {A} counted them. {A} stopped climbing the night the "
     "count came out the same as the night before."),
    ("*", "", "THE ROPE MASTER",
     "The dock boss was an old woman who ran salvage out of a tugboat and taught {A} to splice rope. The hands were "
     "knobs of scar tissue that could tie anything by feel. \"A knot is a decision,\" the dock boss told {A}, \"and the "
     "sea hates indecision.\" {A} still has the first splice, in a coat pocket, gone grey as a bone."),
]

POOLS["past.jackson"] = [
    ("*", "", "THE WALL ON A SNOW NIGHT",
     "{A} grew up in Jackson, Wyoming, where the winters were so quiet you could hear a horse "
     "breathing a quarter mile off. {A} told {B} about the night watch on the wall in the snow: the "
     "hum from the power plant, the lamps on the river, the patrol coming in with ice on their "
     "moustaches. It was the only place {A} had ever felt warm in the dark."),
    ("*", "", "THE DANCE",
     "They held a dance in Jackson in the hall by the school, with a fiddle and a man who played the "
     "saw. {A} was eleven and stood against the wall until someone's grandmother dragged {A_him} out "
     "by the wrist. {A} told it with a rueful smile. It was the kind of night that makes a person "
     "believe the Outbreak was a story told by other people."),
    ("*", "", "THE PATROL THAT DID NOT COME BACK",
     "{A}'s brother rode out with a Jackson patrol in the autumn and the horse came home alone. {A} "
     "waited at the gate for eleven days. On the twelfth {A} walked out through it, west, with a "
     "bedroll and no plan, and has been walking since. {A} did not say whether the wall had been a "
     "home or a cage. {B} did not ask."),
]

POOLS["past.pitt"] = [
    ("*", "", "THE WIRE ACROSS THE ROAD",
     "The Hunters strung a wire across the road outside Pittsburgh at the height of a horse's chest, "
     "and then waited in the buildings. {A} was seventeen. Two friends were in front. {A} told it "
     "quickly and without details, counting on {A_his} fingers, and then stopped at three and put the "
     "hand flat on the table."),
    ("*", "", "WHAT THE RAFTERS HID",
     "{A} hid in the rafters of a ruined hospital in {A_from} for two days while Hunters worked the "
     "floors below, and learned to breathe with an open mouth to keep it quiet. {A} could smell the "
     "shelves of old drugs, sweet and rotten. Afterward {A} slept on the floor, never in a bed, and "
     "kept the habit of the open mouth."),
    ("*", "", "THE RIVER AND THE BRIDGES",
     "The bridges of Pittsburgh were all burned or blocked, so the whole city lived on one bank or the"
     " other and traded across the water with long ropes and handwritten notes. {A} told {B} how the "
     "notes smelled of smoke. {A} had a pen pal on the far side for six years and never learned the "
     "name."),
]

POOLS["past.seaqz"] = [
    ("*", "", "THE CURFEW BELL",
     "In the old Seattle QZ the curfew bell rang at nine, and the whole city went to ground, and {A} "
     "learned young to lie under a bed in the dark while boots went up and down the stairs. \"You "
     "listen to the boots,\" {A} told {B}. \"You get so you can count the men, and tell which ones are "
     "tired.\""),
    ("*", "", "THE DAY THE WOLVES CAME OVER",
     "The day the Wolves broke the Seattle QZ, {A} was in a queue for water. The bells went crazy, the whole line "
     "broke, and a soldier dropped a rifle in the road and ran, crying. {A} picked up the rifle and held it, "
     "bewildered, for ten minutes. Then {A} took it home and sold it for a coat."),
    ("*", "", "THE FIRST NIGHT WITHOUT A BELL",
     "The night after the QZ fell, nobody in {A}'s block slept, because there was no bell. The whole "
     "street sat on its steps in the dark and waited for a sound that had stopped. {A} told {B} about "
     "the long strange silence, a hundred people in the dark, listening for orders that did not come."),
]

POOLS["past.sound"] = [
    ("*", "", "THE BOAT NAMED FOR THE DEAD",
     "The fishing boat in {A_from} was named for the skipper's mother, a faded blue hull with the name in white, and "
     "{A} was deckhand at nine. {A} told {B} about the last good catch, the whole net silver, how the boat rode low "
     "and the whole crew cheered. A week later the Runners came down to the harbour and nobody went to sea again."),
    ("*", "", "THE BELL UNDER THE TIDE",
     "There was a church bell at the bottom of the harbour, drowned with the old chapel, and at low "
     "tide on a still day you could hear it if you stood on the end of the pier. {A} swore it rang "
     "once. {B} said it was the pilings. {A} said {A_he} had known the sound since childhood, and it "
     "did not need to be proved."),
    ("*", "", "THE STALKER ON THE SHINGLE",
     "{A} was eleven when {A} found the Stalker among the shingle, a thin grey shape lying like "
     "driftwood, face splitting. It moved. {A} ran. The men came with rocks and it took them a long "
     "time. {A} told {B} what the beach had sounded like afterwards: gulls and the sea, as if nothing "
     "had happened."),
]

POOLS["past.fireflies"] = [
    ("W", "", "THE CACHE IN THE CASCADES",
     "\"We had a cache in the mountains,\" {A} told {B}, \"two hundred tins and a radio, and we all scratched the same "
     "thing in the wall: LOOK FOR THE LIGHT.\" There had been a girl who bandaged wounds with a patience that made "
     "grown men weep. {A} had loved the girl, and had never said, and the Firefly camp was gone by spring."),
    ("W", "", "THE CURE THAT NEVER CAME",
     "The rumour came by radio, a whisper, a hospital in Salt Lake, a cure at last. {A} believed it "
     "with a heart that hurt. When the rumour turned to silence and then to bad news, the camp in "
     "{A_from} sat up all night in the dark. In the morning {A} burned {A_his} armband in the stove, "
     "and went west."),
    ("W", "", "WHAT THE FIREFLY PIN WAS",
     "The pin on {A}'s collar was a firefly, hand-enamelled, almost worn smooth. \"It isn't a symbol,\" "
     "{A} told {B}. \"It's a promise we broke.\" The Wolves took {A} in without a question and without "
     "asking for the pin. {A} wore it anyway, in secret, under the collar, like a stone in a shoe."),
]

POOLS["past.stadium"] = [
    ("W", "", "THE SEATS WERE NUMBERED",
     "{A} was born under the stadium bleachers and learned to count from the seat numbers: row twelve,"
     " seat four. The whole childhood was a grid. The dog handlers carried {A_him} on their shoulders "
     "on match days when there was no match, and the floodlights went off on the hour. {A} told {B} it"
     " was the best country anyone could have asked for."),
    ("W", "", "THE FIRST FLOODLIGHT",
     "{A} was five when the floodlights went on over the stadium for the first time, and every child "
     "ran out to look. They stood in a row on the grass with their mouths open, bathed in white, and "
     "the Wolves cheered. {A} still cannot see a lit window without stopping to look at it, as though "
     "it were a miracle that might not be repeated."),
    ("W", "", "WHO PLAYED THE SCAR",
     "The stadium children played Wolves and Scars in the tunnels with sticks, and every child wanted "
     "to be a Wolf. {A} did not. {A} would play the Scar, and be hanged from the goalpost on a rope of"
     " laundry, and rise again. {B} asked why. {A} said someone has to see what the other side looks "
     "like, and the adults would never say."),
]

POOLS["past.island"] = [
    ("S", "", "A HAND ON THE HEAD",
     "{A} was a child on the island in the Prophet's own time, and once, in the long grass by the "
     "shore, a woman had laid a hand on {A_his} head and said nothing. \"I did not know who she was,\" "
     "{A} told {B}. \"I knew only that I was no longer afraid of the dark.\" The sea was loud around the"
     " story. Nobody had to explain which hand."),
    ("S", "", "THE FIRST CUT",
     "{A} remembered the first cut of the faithful, the knife on the cheek, how cold the blade felt, "
     "how the whole village stood round and whistled. It had hurt less than expected. The sound, three"
     " long notes, had hurt more. {A} told {B} the cut is nothing and the whistle is everything, and "
     "touched the scar as though to check it."),
    ("S", "", "THE SHELL SONG",
     "On the island they sang the shell song at low tide, children walking the shore with a shell to "
     "the ear, humming what the sea said. {A} was the best of them. {A} could hear it still. {A} told "
     "{B}, across the fire, that the sea says only one thing, over and over, and that the faithful "
     "spend their lives learning what."),
]

POOLS["past.hillvillage"] = [
    ("S", "", "THE WELL ON THE HILL",
     "The hill village in {A}'s memory had one well and forty houses and a shared song for lowering the bucket. The "
     "Wolves came on a Tuesday and burned all forty. {A} stood on the ridge with the other children and counted the "
     "smoke columns, forty-one with the well house, until someone put a hand over {A_his} eyes."),
    ("S", "", "THE SALT FISH MARKET",
     "Every autumn the village held a market of salt fish and smoked eel, and {A} stood behind the "
     "stall and shouted the prices. It was the only time the children were allowed to shout. {A} told "
     "{B}, with the dry laugh of a person who has lost a language, that they still sometimes shouted "
     "prices in their sleep."),
    ("S", "", "THE BELL WITHOUT A CLAPPER",
     "There was a bell in the hill village with no clapper, and the elders struck it with a river "
     "stone to call the faithful. It gave a flat dead note, nothing like a bell. {A} loved it for "
     "exactly that. {A} told {B} that the honest sounds are the ugly ones, and that the Prophet had "
     "said so, in her way."),
]

POOLS["past.spokane"] = [
    ("*", "", "THE BASEMENT PASTOR",
     "Spokane was a long winter in a church basement, forty people on cots, with a pastor who preached"
     " every night on a different part of the building: the pipe, the stair, the door. {A} told {B} "
     "how the sermons got shorter as the food did. On the last night the pastor said only, \"We are "
     "still here,\" and sat down."),
    ("*", "", "THE HYMN WITH NO WORDS",
     "They sang hymns in the basement without words, because no one could remember them, just the long"
     " tune, forty people humming in the dark. {A} had liked it best of anything in {A_from}. {A} "
     "hummed it for {B} that night, softly, and {B} did not interrupt, and the fire said what the hymn"
     " could not."),
    ("*", "", "THE ROOF CAME DOWN",
     "The roof of the church came down in the spring melt, a long grey groan and then the dust, and "
     "{A} lay under a pew for what felt like a day. When the light came, there were twenty-two of them"
     " left. {A} had counted them each morning since. It was the last time {A} slept under a roof "
     "without testing the beams."),
]

POOLS["past.portland"] = [
    ("*", "", "THE ROWBOAT STREETS",
     "In the drowned blocks of Portland the streets were canals, and {A} rowed to school every morning"
     " past second-floor windows with laundry hanging out. {A} told {B} how the water smelled of oil "
     "and rain and, faintly, bread. It was the only city {A} had ever known where you waved at people "
     "from a boat."),
    ("*", "", "THE BOOKSHOP ON THE WATER",
     "There was a bookshop in a flooded warehouse whose owner kept the stock on the upper shelves and "
     "punted customers in on a flat boat. {A} read forty books there for nothing, one at a time, "
     "sitting on a stack. {A} could still quote a page. {B} asked which page. {A} would not say."),
    ("*", "", "THE TOLL ON THE BRIDGE",
     "The only dry bridge in {A_from} charged a toll in whatever you carried, and the toll keeper was "
     "a woman who judged you by your pockets. {A} paid in a pair of good scissors. \"It was the day I "
     "learned what I was worth,\" {A} told {B}, \"which was exactly one pair of scissors.\""),
]

POOLS["past.tug"] = [
    ("*", "", "THE ENGINE ROOM",
     "{A} lived on a salvage tug on the Sound for three years, and learned the engine room by smell: "
     "warm oil, hot iron, the sweet reek of diesel. The captain had a cough and a rule that nobody "
     "went on deck at night. {A} asked why, once. The captain answered by turning off the lamp and "
     "listening."),
    ("*", "", "WHAT CAME UP IN THE NET",
     "A drag net on the tug once came up with a wedding dress, a frozen thing, with a ring still sewn "
     "into the hem. The crew passed it round and no one spoke. Then the captain said we keep nothing "
     "that cannot be eaten or burned, and threw it back. {A} still thinks about the ring."),
    ("*", "", "THE ROPE AND THE LIGHT",
     "There was a light on the tug's mast that {A} had to trim every dusk, a lamp with a bad wick, and"
     " the whole Sound was dark enough that the light could be seen five miles off. {A} told {B} it "
     "had been like being a lighthouse: the only person for miles who had made themselves a target on "
     "purpose."),
]

POOLS["past.rattlers"] = [
    ("*", "", "THE PEN AND THE NUMBER",
     "{A} did not tell it often. A Rattler camp somewhere south, a pen of corrugated iron and a number"
     " scratched into a post, a long shift with a chain on the ankle. {A} told it quickly and quietly "
     "to the fire, and at the end rubbed {A_his} ankle with a thumb, where the skin had never been the"
     " same."),
    ("*", "", "THE KID WHO TAUGHT A WHISTLE",
     "There was a boy in the Rattler pen who taught {A} to whistle through the gap in the teeth, one "
     "long note that meant I am here. The whole pen used it at night, a thin chorus. {A} escaped "
     "through a culvert in the third winter and still whistles when afraid. {B} asked what happened to"
     " the boy. {A} said nothing."),
    ("*", "", "THE CULVERT",
     "The culvert under the Rattler fence was eleven inches wide, and {A} went through it with the "
     "skin of {A_his} shoulders torn open on the concrete. There was a river on the other side, and "
     "{A} lay in it face up while it carried {A_him} away from the pens. {A} told {B} it was the first"
     " time the sky had been wide."),
]

POOLS["past.ranger"] = [
    ("*", "", "THE FIRE LOOKOUT",
     "In the ranger station in the Olympics there was a fire lookout, a glass box on stilts, and {A} "
     "spent the first winter of the Outbreak alone in it, watching nothing. Elk came to the meadow at "
     "dusk. {A} learned their names, which were invented. {A} told {B} it was the only quiet time in a"
     " long life, and the only time fear had gone away."),
    ("*", "", "THE OLD MAPS",
     "When the ranger died {A} was left the maps, a whole drawer of them, contour lines and creek names and little "
     "drawings of waterfalls. {A} still carries three. \"The ranger said a map is a promise that the place exists,\" "
     "{A} told {B}, \"and that every place wants to be found.\" {B} said the places had been unlucky."),
    ("*", "", "THE ELK AT THE FENCE",
     "The elk came down to the fence every evening in the cold, a herd of nine, steaming. The ranger would not let "
     "{A} shoot them. \"They're the only thing here that doesn't want something,\" the ranger said. {A} thought about "
     "that for years, and was hungry for most of them."),
]

POOLS["past.hospital"] = [
    ("*", "", "THE STERILE STORE",
     "{A} lived in the basement of a Tacoma hospital for a year, in the sterile supply room, among "
     "shelves of bandage rolls still in their paper. It smelled of nothing at all. {A} told {B} it was"
     " the cleanest place {A} had ever slept, and the only place {A} had never been afraid of what was"
     " behind the door."),
    ("*", "", "THE ELEVATOR SHAFT",
     "There was an elevator shaft in the hospital that went down to nothing, a black square, and the "
     "children dropped stones into it and counted. {A} counted to nineteen. Then one night a sound "
     "came back up, a long click, and nobody ever dropped a stone there again. {A} told {B} to be "
     "careful of every counted silence."),
    ("*", "", "THE NURSE WHO STAYED",
     "A nurse had stayed on in the hospital long after everyone else left, a grey woman with one working eye, who "
     "ran the basement like a ward. {A} was given a cot and a sentence: \"You are not sick, so you are useful.\" {A} "
     "learned to dress a wound, and has never since been afraid of blood."),
]

POOLS["past.school"] = [
    ("*", "", "THE THREE WORDS",
     "In the FEDRA ration school in Bellevue the teachers taught three words before any others: "
     "ration, curfew, spore. {A} told {B} the children learned them at five, and chanted them at the "
     "flag. It made them quick. Years later {A} could not hear the word curfew without standing up "
     "straight."),
    ("*", "", "THE DRILL",
     "There was a drill at the school: a bell, and then every child under a desk with hands on the "
     "back of the neck, counting. {A} was eight. The infected never came. But the drill saved {A} "
     "years later, in a cellar in a different city, when the real bell rang, and the old body knew "
     "exactly what to do."),
    ("*", "", "THE TEACHER WHO CRIED",
     "The teacher cried once, at the board, over a chalk drawing of a Clicker, and the whole class watched and said "
     "nothing. {A} remembered the chalk dust on the sleeve. \"The teacher had a daughter who was not in the room,\" "
     "{A} told {B}. \"That was the only lesson that stuck.\""),
]

POOLS["past.boatyard"] = [
    ("*", "", "THE SMELL OF VARNISH",
     "The boatyard on Lake Union smelled of varnish and cedar, and {A} spent a childhood among half-"
     "built hulls, pushing a brush along a rib. Nobody ever finished a boat. {A} told {B} that was the"
     " beauty of it, a yard full of boats that were all going to be something, and had all stopped "
     "just short."),
    ("*", "", "THE WHALER IN THE SHED",
     "In the back shed there was a long wooden whaleboat that the yard owner said had never been in "
     "water, and {A} slept in it for a winter. The hull curved round {A} like a hand. {A} told {B} it "
     "was the best bed in the whole world, and that nothing since had been as safe."),
    ("*", "", "THE LAUNCH",
     "They launched one boat before the end, a twelve-foot skiff, and the whole yard lined the slip. "
     "It went in with a clap and floated. {A} cried, to the surprise of everyone. {A} told {B} that "
     "was the day {A} learned a thing can be finished, and that finishing is a kind of grief."),
]

POOLS["past.grain"] = [
    ("*", "", "THE DUST IN THE SILOS",
     "The grain elevator in Everett had a dust in it that never settled, golden, thick, so that a lamp"
     " in the silo made a halo, and {A} lived there for two winters among the last of the wheat. {A} "
     "told {B} the dust got in the lungs and the hair and the bread. \"We ate the building,\" {A} said. "
     "\"That is all it was.\""),
    ("*", "", "THE RATS",
     "There were rats in the grain elevator, big as cats, and the people who lived there had a truce "
     "with them: you leave the east silo, we leave the west. {A} told it with the dry humour of "
     "someone who had signed more than one bad treaty. The truce held for a year. Then the Runners "
     "came, and the rats were the only ones who knew a way out."),
    ("*", "", "THE CARETAKER'S RULE",
     "The old caretaker had one rule for the people in the elevator: sweep before you sleep. A single "
     "spark could take the building. {A} told {B} how the sweeping had become a ritual, forty people "
     "at dusk, each with a broom, a long soft sound like rain. {A} still sweeps before sleeping, "
     "anywhere, and calls it manners."),
]

POOLS["past.bunker"] = [
    ("*", "", "THE DATES ON THE CANS",
     "The prepper bunker above Snoqualmie had cans stacked to the ceiling, and every one of them dated, and the "
     "owner had labelled the shelves by year. \"The owner thought it would last six months,\" {A} told {B}. \"There was "
     "enough for twenty.\" There had also been the owner alone to feed, and the door had a lock on the inside."),
    ("*", "", "SIX MONTHS",
     "{A} was twelve when the family went into the bunker and told it would be six months. The lights "
     "stayed on for four. After the lights went out, the father counted the cans each morning and "
     "wrote the number on the wall, smaller each day. {A} came out at fifteen with a clear memory of "
     "the exact color of the dark."),
    ("*", "", "THE KID ON THE OTHER SIDE",
     "There was a girl on the other side of the bunker door, and {A} could hear the knocking for the first three "
     "days, small even raps. The father said not to answer. {A} lay on a bunk with a pillow over {A_his} head. {A} "
     "told {B} that there are things a person cannot explain, only carry, and this was the one."),
]

POOLS["past.orchard"] = [
    ("S", "", "THE TREE THE ELDER BLESSED",
     "The orchard village on the mainland shore had one tree the Elder blessed every spring, a crooked"
     " apple with a trunk like a twisted rope, and {A} was the child who tied the cloth to its lowest "
     "branch. {A} told {B} the tree still bore, in a burned orchard, the only green thing for a mile."),
    ("S", "", "BLOSSOM NIGHT",
     "The night the apple trees bloomed, the village lit lamps at the foot of every trunk, and the "
     "whole orchard glowed. {A} walked it with a candle, a child of seven, in a robe too big. {A} said"
     " it was the nearest thing to the Prophet's light {A} had ever seen, and the Wolves burned it the"
     " following autumn."),
    ("S", "", "WHAT THE WOLVES LEFT",
     "When the Wolves came to the orchard they cut down every tree for firewood, and {A} watched from "
     "the boat, wrapped in a blanket, as the white blossoms fell on the grass in spring. There were no"
     " blossoms in the autumn. {A} told {B}, in the long quiet, that grief is what you carry across "
     "water."),
]

POOLS["past.kennels"] = [
    ("W", "", "THE WHELPING PEN",
     "{A} grew up in the dog kennels under the stadium and slept more nights in the whelping pen than "
     "in a bed. It smelled of milk and straw. The old handlers let {A} hold the weak ones, the ones "
     "not likely to live. {A} named every one. {A} told {B} that all of the names had been good ones, "
     "and none had lasted."),
    ("W", "", "THE SCENT RAG",
     "The handlers trained the dogs on a rag from a dead Runner kept in a sealed tin, a stiff brown "
     "thing that smelled of sweet rot. {A} was nine when first handed it to carry. The dogs howled for"
     " it. \"That's the smell of the whole world,\" the master said, and it was the first time {A} "
     "understood the job."),
    ("W", "", "THE LAST OF THE LITTER",
     "The weakest pup of one litter had no name and was marked for the knife, and {A} hid it in a coat"
     " for three weeks and fed it from a rag. The master found out, and said nothing, and gave {A} the"
     " dog. It lived eleven years. {A} told {B} it was the only rule the kennels ever broke for "
     "kindness."),
]

POOLS["past.cannery"] = [
    ("*", "", "THE SHIFT WHISTLE",
     "The cannery town on Puget Sound ran on a whistle: shift on, shift off, lunch. {A} told {B} that "
     "even after the Outbreak the old men blew it, a flat bleat on the roof at dawn. It was the only "
     "thing that kept the town from forgetting what hour it was, and the last sound before the roof "
     "fell in."),
    ("*", "", "THE TASTE OF TINNED SALMON",
     "{A} ate canned salmon every day of a childhood and could not abide it afterwards, the pink flesh"
     " and the salt and the faint smell of tin. \"Twelve years of it,\" {A} said. \"I would give a lot to"
     " taste it once more.\" {B} said, carefully, that there was a tin in the store. {A} said it would "
     "not be the same."),
    ("*", "", "THE LABEL",
     "The cannery kept a store of paper labels, bright ones, a leaping fish on a blue field, and {A} "
     "spent whole afternoons gluing them on empty tins for the children to play shop. {A} told {B} the"
     " labels were still in a coat pocket, a stack of leaping fish, faded, all facing the same way."),
]

POOLS["past.skagit"] = [
    ("*", "", "PAY OR SWIM",
     "The toll bridge camp on the Skagit took payment in anything useful, and the man at the gate had "
     "a rule: pay or swim. {A} swam, once, in November, in a coat and boots, and came out blue on the "
     "far side. {A} told {B} that was the day {A} learned what it costs to have nothing to offer."),
    ("*", "", "THE BRIDGE KEEPER'S KID",
     "The bridge keeper had a daughter, and the girl and {A} used to sit on the rail with their legs dangling and "
     "spit into the river. {A} told {B} how the girl had a laugh like a gate banging. The girl stayed at the bridge "
     "when {A} left, and {A} did not know whether the bridge had lasted."),
    ("*", "", "THE BRIDGE BY NIGHT",
     "At night the toll bridge was lit with a single lamp at each end, and in between a long dark "
     "where people stopped and listened. {A} had crossed it a hundred times and still held {A_his} "
     "breath in the middle. \"It is a long way across,\" {A} told {B}, \"when you know what is under it.\""),
]

POOLS["past.lodge"] = [
    ("*", "", "THE GUEST BOOK",
     "The ski lodge in the Cascades had a guest book at the desk, and every person who came through "
     "signed it, long after the Outbreak, even the ones in rags. {A} signed with a pencil stub and a "
     "false name. {A} told {B} that it was the only time in years {A} had felt like a visitor."),
    ("*", "", "THE CHAIRLIFT",
     "The chairlift still hung over the slope, rusted, a chair every thirty feet, and the children "
     "from the lodge climbed up to sit in them and swing. {A} sat in one at sixteen with the whole "
     "valley under {A_his} boots and said it was the closest thing to flying a person could do without"
     " dying."),
    ("*", "", "THE AVALANCHE BELL",
     "There was a bell at the lodge for the avalanche, and it rang once in {A}'s second winter. {A} "
     "remembered the whole lodge lying flat in the dark, waiting for the snow to settle. When it did, "
     "the silence was complete. They dug out the next morning, and found they were nine fewer, and no "
     "one said who."),
]

POOLS["past.wlfradio"] = [
    ("W", "", "THE VOICE IN THE STATIC",
     "{A} worked a WLF radio post on Capitol Hill for two winters, a headset and a cold lamp, and heard things in "
     "the static no one else did. Once, a child's voice, counting, far off, and then gone. {A} wrote down the "
     "numbers and kept them. \"I still do not know what they were,\" {A} told {B}. \"I know the child was alive.\""),
    ("W", "", "THE NIGHT SHIFT CODE",
     "The night shift on the radio post had its own code, tap and pause, and {A} learned it from a man"
     " who was killed the next month. {A} taught it to {B} on a bench by the water. \"It means I am "
     "here,\" {A} said. \"It does not mean anything else. That is what makes it worth knowing.\""),
    ("W", "", "THE CHAIR BY THE WINDOW",
     "The radio post had one chair, by the window, and the rule was that the person in it watched the "
     "street as well as the dial. {A} saw a lot from it. {A} told {B} about a woman crossing the road "
     "with a goat at four in the morning, serene, and how it was the best thing {A} saw on shift."),
]

POOLS["past.hermit"] = [
    ("S", "", "THE CABIN ON THE CANAL",
     "{A} lived alone in a hermit's cabin on Hood Canal for six years before the faithful found "
     "{A_him}, a cold one-room place with a stove and a window on the water. {A} told {B} about the "
     "silence, and about the evening the whistle came across the water, three clear notes, and about "
     "answering without thinking."),
    ("S", "", "THE HERMIT'S GRAVE",
     "The old hermit who had owned the cabin died in {A}'s first winter, and {A} buried the body in "
     "the garden under a stone. It took three days. {A} said a prayer from a book that was not the "
     "Prophet's, and when the faithful came, {A} told them the whole story, and they carved the stone "
     "with a name."),
    ("S", "", "THE FIRST WHISTLE",
     "{A} had not heard another person whistle in years, and when the faithful came along the shore, "
     "three of them, whistling the long call, {A} fell to {A_his} knees in the mud. {A} told {B} about"
     " it with a laugh and wet eyes. It had not been faith. It had been the plainest sound of company."),
]
