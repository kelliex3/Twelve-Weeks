"""Wave-2 clan lore text: seven new map-specific raid rows for each of the 20 maps."""
POOLS = {}
MAPRAID = {}

MAPRAID["Forest"] = [
    ("W", "win", "ISAAC CAME DOWN TO THE YARD",
     "We beat the Scars in the Forest today, and Isaac came down to the yard himself to look at what we brought "
     "back: four boxes of rifle rounds, a crate of tinned meat and a bag of antibiotics still in their foil. {A} "
     "spent most of the raid lying on the fire lookout's third landing with a rifle, and came down with cramp in "
     "both hands and a red ring pressed round one eye from the scope. {B} rubbed {A_his} hands in the truck the "
     "whole way home until {A} could hold a cup. Isaac told the sergeant in front of everyone that we were the best "
     "crew he had this week. {A} hadn't eaten since before dawn, so before bed I made {A_him} eat two bowls in front "
     "of me."),
    ("S", "win", "SMOKED VENISON FROM THE FOREST",
     "We took the supplies from the Wolves in the Forest today and carried home two sacks of smoked venison, a crate "
     "of rifle rounds and a roll of good canvas. The canvas is for the drying sheds, where the old cover has rotted "
     "through and the fish have been spoiling on the racks. {A} took a Wolf round through the meat of {A_his} thigh "
     "near the hunting blind, and {B} dragged {A_him} back to the boats by the collar with {B_his} own bow still "
     "across {B_his} back. On the boat home {A} tried to stand up to help with the oars and fainted, so {B} kept "
     "{A_his} leg raised in {B_his} lap the rest of the way. {Medic} cleaned the wound tonight and says the round "
     "went straight through without touching the bone. The venison will feed the whole village for five days, and "
     "tonight I am going to sleep without waking to count the stores."),
    ("*", "win", "THE COFFEE TIN OF FISH HOOKS",
     "We won in the Forest today, and on top of the supplies, {A} brought home a coffee tin full of fish hooks that "
     "someone had hidden before the outbreak. {A_He} found it while we were loading, under a loose plank of a picnic "
     "table carved all over with old initials. There was a roll of fishing line in it too, still sealed. {B} spent "
     "the evening sorting the hooks by size on the mess table, and the kids were allowed to help as long as they "
     "left the big ones alone. With the two crates of tins we carried out, that's the best day we've had in a while. "
     "Tomorrow {A} and {B} take the line down to the creek, and if they come back with fish, we'll eat better than "
     "we have all week."),
    ("W", "loss", "NINETEEN STITCHES IN A SCALP",
     "We lost to the Scars in the Forest today, and {A} came home with {A_his} scalp split open from the hairline to "
     "behind the ear. A Scar machete caught {A_him} at the gravel turnout, and the flap of skin hung down over "
     "{A_his} eye all the way home. {B} held it up with {B_his} palm in the truck so {A} could see, and the blood "
     "ran down {B_his} sleeve to the elbow. Tonight {medic} shaved the hair back and put nineteen stitches in it "
     "while the sergeant held the lamp. {B} had a Scar arrow hole through the web of {B_his} own hand from earlier "
     "in the fight, and didn't mention it until {medic} had finished with {A}. We came home with no food at all, so "
     "the kitchen opens the last sack of rice tomorrow. Fuck."),
    ("S", "loss", "BURNS FROM THE FOREST",
     "We lost to the Wolves in the Forest today, and {B} came home burned down the whole left side of {B_his} body. "
     "A firebomb broke against the cattle gate beside {B_him}, and the burning oil went over {B_his} shoulder and "
     "arm and into {B_his} hair. {A} threw {B} down in the dirt of the logging road and rolled {B_him} until the "
     "flames were out, and burned both {A_his} own palms doing it. Tonight {medic} cut the burnt cloth away from "
     "{B}'s arm, and the skin came off with it in long strips. We have no salve left, only boiled sea water and "
     "clean rags, so {medic} keeps the arm wet, and {B} bites on a strap every time the rags are changed. {A} cannot "
     "hold a cup with those hands, so I fed {A_him} supper with a spoon, and {A_he} kept saying sorry for being "
     "slow. We came home with no food and no salve. I will pray tonight that the arm stays clean until we can bring "
     "some back."),
    ("*", "loss", "A BROKEN FACE FROM THE FOREST",
     "We lost in the Forest today, and {B} came home with {B_his} nose and cheekbone broken. One of the {enemy} hit "
     "{B_him} in the face with a club near the old campsite, and {B_his} left eye is swollen shut and the white of "
     "it is full of blood. {A} walked {B} back to the trucks with a hand on the back of {B_his} neck, because {B} "
     "couldn't see where {B_he} {B_was} putting {B_his} feet. {Medic} pushed the nose back into place tonight with "
     "two thumbs, and the noise made {A} leave the room. Whether the eye will see again, {medic} can't tell yet. We "
     "came home without a single tin, and tomorrow the soup is water and the last of the barley."),
    ("W", "", "AN ARROW THROUGH THE RADIO",
     "A Scar arrow went through the radio set on {B}'s back in the Forest today, and that set is the only reason {B} "
     "still has two working lungs. The arrowhead came out the other side of the radio and went a finger deep into "
     "{B_his} shoulder blade, and stopped there. {A} cut the straps and held the set steady while {B} walked back to "
     "the trucks bent over, so that the arrow would not move inside {B_him}. Tonight {medic} pulled it out with "
     "pliers, and {B} asked to keep the arrowhead, and then asked to keep the radio too. The QM says the radio was "
     "worth more than {B}'s whole kit and wants somebody to sign for it. I signed for it, and the QM can take it out "
     "of my rations."),
]

MAPRAID["Gas Station"] = [
    ("W", "win", "DIESEL FOR THE GENERATOR",
     "We beat the Scars at the Gas Station today and brought home four full cans of diesel, which is more than the "
     "FOB has seen in two weeks. The generator gets the first of it, so the infirmary has light at night again and "
     "{medic} won't have to stitch by candle. {A} came back with a long cut down {A_his} forearm from a Scar blade "
     "and was proud of it until the sergeant made {A_him} sit still for the stitches. {B} carried two of the cans "
     "{B_himself} from the diesel pumps to the trucks and has blisters across both palms from the handles. The whole "
     "crew has been bragging about it all evening, and I'm letting them, because tomorrow they'll be hungry again."),
    ("S", "win", "TWO SACKS OF SALT",
     "We beat the Wolves at the Gas Station today and carried home two sacks of salt, a crate of rifle rounds and a "
     "bolt of grey cloth. The salt matters most. Our last salt ran out four days ago, and without it the drying "
     "sheds cannot cure what the boats bring in, so the catch has been rotting on the racks. {A} came out with a "
     "knife cut along the ribs that {A_he} hid from everyone until {medic} saw the blood through {A_his} shirt at "
     "supper. {B} carried both sacks of salt to the sheds without putting them down once and stayed while the "
     "fishermen salted the first barrel. The Elders blessed the salt before supper. Tomorrow the boats go out again, "
     "and this time the fish will keep."),
    ("*", "win", "TIRES FOR THE CARTS",
     "We won at the Gas Station today, and along with the supplies we brought back four good tires from the rack in "
     "the back shed, because both of our carts have been running on bare rims. {A} rolled them out to the trucks one "
     "at a time, tripped over the last one and sprained {A_his} wrist. {B} has told that story at supper three times "
     "already. The carts will roll properly tomorrow, and that saves us an hour on every trip."),
    ("W", "loss", "A BROKEN JAW",
     "We lost to the Scars at the Gas Station today, and {A} came home with {A_his} jaw broken on the left side and "
     "four teeth gone. A Scar hammer caught {A_him} in the restroom corridor, and {B} got {A} back to the trucks "
     "with {A_his} jaw held in place in both of {B_his} hands. Tonight {medic} wired the jaw shut with copper wire "
     "from the radio shop, and {A} will be drinking soup through the gap in {A_his} teeth for six weeks. {A} tried "
     "to thank {B} afterwards and couldn't get a word out, so {A_he} wrote it on the back of a ration card. We came "
     "back with nothing, and tonight the QM cut the bread ration in half again. {A} can't even eat bread, so {A_his} "
     "half went to the kids. Shit."),
    ("S", "loss", "BOTH BONES OF THE FOREARM",
     "We lost to the Wolves at the Gas Station today and came home with empty sacks and {B}'s right forearm broken "
     "by a rifle round. The round went through {B_his} arm in the dumpster yard behind the kitchen and smashed both "
     "bones, and the hand hung from the wrist at a wrong angle. {A} tied the arm to a board from the dumpster and "
     "walked {B} back to where the rest of us waited, keeping {A_his} own body between {B} and the road. Tonight "
     "{medic} pulled the bones straight while four of us held {B} down, and the sound {B} made brought the children "
     "out of their beds. {Medic} says {B} may not be able to pull a net for a long time. We need that arm on the "
     "boats more than we needed anything at the Gas Station, and I sent {B} in when I could have gone myself."),
    ("*", "loss", "AN ARROW THROUGH THE NECK",
     "We lost at the Gas Station today, and {B} came home with an arrow wound through the side of {B_his} neck. The "
     "arrow went in near the air pump and came out under {B_his} ear, missing the big vein by about a finger's "
     "width. {A} held a rag on both holes all the way to the trucks and kept talking to {B} so {B_he} would stay "
     "awake. Tonight {medic} washed the wound out and closed it with eleven stitches, and {B} can only whisper. We "
     "have nothing to trade for medicine and food for two more days, and I'm the one who has to stand up at "
     "breakfast and say it."),
    ("S", "", "DIESEL FOR THE PRAYER HOUSE",
     "{B} brought a clay jar of diesel home from the Gas Station today, the first fuel the village has had in a "
     "month. While we waited by the road for the raid to begin, {B} found that the diesel pumps on the far side of "
     "the forecourt still held fuel in their hoses, and drained them one by one into the jar with a cloth over the "
     "mouth to keep the dirt out. {A} stood between {B} and the road with a machete the whole time, because nobody "
     "else was watching that side. The Elders will burn it in the prayer house lamps, so that evening prayer can go "
     "on after dark. Tonight the prayer house was lit for the first time since the last of the oil ran out, and I "
     "stayed for every word of it."),
]

MAPRAID["School"] = [
    ("W", "win", "THE GREEN HOUSE UNDER THE SUN",
     "We won at the School and came home with two crates of tins, a jerrycan of fuel and a finger painting from the "
     "art room. {A} asked to keep it, a green house under a yellow sun painted by some child twenty years ago, and I "
     "said no because it was one more thing to carry. Then {B} rolled it up and carried it home inside {B_his} "
     "jacket anyway, and I let it go. Tonight {A} nailed it to the wall over the mess hall table, and the kids keep "
     "going up to look at it. It's the only picture in the whole east stand, and I'm glad I lost that argument."),
    ("S", "win", "THE RED CURTAIN",
     "We won at the School today, and the boats came home with flour, two crates of tinned meat and the great "
     "curtain from the auditorium stage. {B} and {A} pulled it down after the Wolves gave up, rolled it on the stage "
     "floor and carried it to the boats on their shoulders like a long log. It is heavy red cloth, whole except for "
     "the bottom edge, and the weavers say it will make cloaks for nine of the children. {A} slept the whole way "
     "home with {A_his} head on the roll. I gave thanks at evening prayer for the flour, and I gave more thanks for "
     "the cloaks, because the children need them more."),
    ("*", "win", "BROWN BOTTLES FROM THE LAB",
     "We won at the School, and the best thing we came home with wasn't in the crates. In the science lab {A} found "
     "a cupboard of brown glass bottles with their labels still readable, and {B} picked out the ones {medic} had "
     "told us to look for: alcohol for cleaning wounds, iodine and a big jar of salt. {B} wrapped every bottle in "
     "spare clothes and wedged them between the crates, and not one of them broke on the road. {Medic} has been "
     "cleaning wounds with boiled water for three weeks. Tomorrow it can be done properly, and somebody's arm will "
     "heal that would otherwise have rotted."),
    ("W", "loss", "A MACHETE THROUGH THE DOOR",
     "We lost at the School, and {A} came home with a hand {medic} may have to take off. {A} was shut in the "
     "janitor's closet by the pool entrance with a Scar on the other side, and while {A} held the door, a machete "
     "came through the panel and split {A_his} hand between the middle fingers almost to the wrist. {B} pulled {A} "
     "out through the closet's back window and wrapped the hand so tight on the drive home that the fingers went "
     "white. {Medic} sewed it together tonight, but it is already hot and swollen, and if it smells bad by Thursday, "
     "it comes off. We have no antibiotics, because they were in the crates we lost. I'm asking the sergeant for a "
     "truck tomorrow so we can go out for antibiotics before Thursday."),
    ("S", "loss", "THROUGH THE THORNS",
     "The Wolves beat us at the School today, and {A} came home with a bullet through the foot. It broke the small "
     "bones in the middle of the foot, and {B} carried {A} across the football field on {B_his} back, through the "
     "thorn bushes that cover it now, so both of them came home with their legs torn open by thorns as well. {Medic} "
     "picked splinters of bone out of the wound by lamplight and says {A} will walk with a stick for a long time, "
     "maybe always. {A} fishes from the rocks, and the rocks need two good feet. We lost the food as well. I will "
     "ask the Elders to give {A} work in the drying sheds, where a stick does no harm, and I will ask before {A} has "
     "to."),
    ("*", "loss", "FIRE IN THE MUSIC WING",
     "We lost at the School, and {A} has burns down the left side of {A_his} neck, shoulder and arm. A bottle of "
     "burning fuel broke on the wall beside {A} in the music wing and set {A_his} jacket alight. {B} threw {A} to "
     "the floor and smothered the flames with {B_his} own body, and both of {B_his} palms are blistered from beating "
     "at the fire. {Medic} cut the jacket away in strips tonight, and some of the skin came away with it. The burns "
     "are weeping through the dressings already, burns like that go bad easily, and we came home without anything "
     "clean enough to keep them covered. {A} lay on {A_his} right side all evening because the left side can't bear "
     "the blanket. I want to stop sending people into fights we've already lost, and I can never tell when that is "
     "until it's too late."),
    ("W", "", "ELEVEN BOOKS FOR THE INFIRMARY",
     "{A} and {B} spent the end of the raid at the School in the library on the second floor, filling a crate with "
     "books for {medic}. Most of the shelves had been stripped for fuel years ago, but the medical section was still "
     "there, because nobody burns what they can't read. They brought home eleven books, including a surgery manual "
     "with drawings in it. Tonight {medic} read it at the infirmary table until the lamp ran dry and kept calling "
     "people over to look at pictures of the inside of a knee. {B} also brought home a paperback with no cover, "
     "hidden inside {B_his} jacket. Those eleven books will keep people alive, so the next crew I send to the School "
     "is bringing back whatever is left on those shelves."),
]

MAPRAID["Shipyard"] = [
    ("W", "win", "A FULL MAGAZINE AT EVERY POST",
     "We won at the Shipyard today and brought home four boxes of rifle rounds, a crate of tinned beans and a coil "
     "of good rope from the net loft. The rounds matter most, because half the posts on the wall have been standing "
     "watch with five bullets each, so tonight the quartermaster counted them out on a blanket in the yard until "
     "every post was full. {A} came back with a long splinter of loft beam driven into the meat of {A_his} hand, and "
     "{B} pulled it out with pliers at the mess table while {A} swore at {B_him} and finished {A_his} beans with the "
     "other hand. The sergeant says this is the first night in two weeks that every post has a full magazine. I'm "
     "going to sleep tonight, properly, for the first time in a while."),
    ("S", "win", "THREE IRON POTS",
     "We won at the Shipyard today, and among what we carried home were the big iron pots from the dockers' canteen, "
     "three of them, each large enough to cook for the whole village at once. Our kitchen has been cooking in small "
     "pots for weeks, so the food reached the end of the line cold. {A} carried the largest pot on {A_his} back the "
     "whole way, with {B} walking behind to steady it, and {A_his} shoulders are rubbed raw under the straps. {Cook} "
     "scrubbed all three tonight and cooked the fish stew in the biggest one, and the last person in line got a hot "
     "bowl like everyone else. {B} took the last place in line on purpose, to see for {B_himself}. I thank Her Light "
     "for a good day, and the next pot I carry myself."),
    ("*", "win", "FORTY-EIGHT TINS OF MILK",
     "We won at the Shipyard today, and the best thing we brought home came out of the paint locker below the "
     "slipway: a crate of tinned milk that somebody had hidden behind the paint cans years ago, forty-eight tins and "
     "only three of them swollen. {B} found it because {B_he} pulled {A} into the locker to tie up {A_his} shin "
     "after {A} went down with a cut, and saw the crate under a tarp. There are four small children in {camp} who "
     "have been living on watered porridge, and tonight {cook} made them a pan of milk porridge with a spoon of "
     "sugar on top. {A} sat with {A_his} leg up and watched them eat it, and kept telling everyone it was {B} who "
     "found it. Those children get milk every morning until the crate is empty, and I'll stand over the crate myself "
     "if I have to."),
    ("W", "loss", "{A} WENT OFF THE FUEL JETTY",
     "We lost at the Shipyard today, and {A} nearly drowned at the fuel jetty as well. {A} caught a boot in one of "
     "the burst hoses and went off the end of the jetty into the black water in full gear, and {B} jumped in after "
     "{A_him} without even dropping {B_his} rifle. Under the water a torn hull plate opened {A}'s thigh from the hip "
     "almost to the knee. {B} got {A} to the ladder and up it, and has been throwing up oily harbour water all "
     "evening. {Medic} spent an hour washing diesel and mud out of that cut before closing it with thirty-four "
     "stitches, and says it will almost certainly go bad because of what was in that water. We came home without a "
     "single crate, and the sergeant cut the evening ration in half. If that leg goes bad it's coming off, and I'm "
     "the one who sent us across that jetty."),
    ("S", "loss", "{A}'S FOOT",
     "The Wolves carried off everything we came for at the Shipyard today. {A} went down near the harbourmaster's "
     "office with a bullet through the top of {A_his} foot, and the small bones inside are broken into pieces like "
     "gravel. {B} took {A} home on {B_his} back, stopping every few hundred steps to lay {A_him} down and catch "
     "breath. Tonight {medic} pulled four splinters of bone out through the hole with tweezers while {A} prayed "
     "through clenched teeth, and then bound the foot between two boards. {A} may walk again by the time the nets "
     "come in, or may need a stick for the rest of {A_his} days. I thanked Her Light that it was the foot and not "
     "the belly, and then I was ashamed of being grateful."),
    ("*", "loss", "A KNIFE THROUGH {B}'S HAND",
     "{B} came home from the Shipyard today with a hole through {B_his} left hand, and we came home with nothing "
     "else. It happened in the engine shop: {B} went down when one of the {enemy} drove a knife clean through the "
     "hand and into the boards of a crate, so {B} was pinned there until {A} pulled the blade out. {A} wrapped the "
     "hand in {A_his} own shirt and walked {B} back with the arm held up over {B_his} head to slow the bleeding. "
     "{Medic} washed the hole out tonight and says the knife cut the cords that close the last two fingers, so {B} "
     "may never make a proper fist with that hand. At supper {B} tried to eat with the wrong hand and kept spilling, "
     "and {A} fed {B_him} the rest of the bowl without being asked. Tomorrow we go out again with two fewer hands "
     "than we had this morning."),
    ("S", "", "THE CAPTAIN'S LOG",
     "{A} brought home the captain's log from the rusted ferry at the Shipyard today. {A_He} found it under a bench "
     "cushion in the wheelhouse while {A_he} {A_was} binding the cut across {B}'s ribs in there, and pushed it into "
     "{A_his} coat without thinking. Tonight one of the Elders read the last pages aloud in the prayer house. In the "
     "first weeks the captain had carried people across the water, forty at a time, and the last entry says the "
     "ferry was full of the sick and would not go out again. {B} listened from {B_his} mat with a hand over the "
     "stitches and asked the Elder to read the passengers' names a second time. Tomorrow I will ask the oldest of "
     "the fishermen whether any of those names ever reached the island."),
]

MAPRAID["Resort"] = [
    ("W", "win", "ONE UNBROKEN BOTTLE",
     "We won at the Resort and came home with three crates of tins, a box of rifle rounds and one unbroken bottle of "
     "whisky from the hotel bar. {A} wanted to open it in the truck. {B} kept it in {B_his} lap the whole drive and "
     "handed it to {medic} at the gate, because {medic} has been cleaning wounds with boiled water and salt for two "
     "weeks and alcohol works better. {A} complained about it all through supper. Later I saw {medic} pour a finger "
     "of it into {A}'s cup anyway, for carrying the heaviest crate. That bottle will clean a lot of wounds, and the "
     "sergeant has already asked me twice where it is."),
    ("S", "win", "NEW OARS FROM THE BOATHOUSE",
     "We won at the Resort, and the boats came home with two crates of tinned fish, a coil of new rope and a set of "
     "oars from the boathouse at the end of the dock. Our own oars are cracked and bound with cord, so {A} and {B} "
     "carried the new ones down to the water themselves and rowed us home with them, racing the other boat and "
     "losing by a length. {B} got a splinter in {B_his} palm and laughed about it. An Elder blessed the oars at "
     "evening prayer. I have asked Her Light for days like this one, and today we were given one."),
    ("*", "win", "A HELMET OF BLACKBERRIES",
     "We won at the Resort, and besides the crates we came home with a helmet full of blackberries. The putting "
     "green has gone wild with them, and {A} and {B} picked while the rest of us loaded the trucks, until their "
     "hands were stained black to the wrist. They carried the helmet home level between them and did not eat a "
     "single berry on the way, which I would have bet against. {Cook} stirred them into the evening porridge, and "
     "every bowl came out purple. The kids ate theirs with their fingers. Nobody in this camp has had anything sweet "
     "in a month, and I'd send those two picking again tomorrow if the trucks went that way."),
    ("W", "loss", "A BULLET AGAINST THE BONE",
     "We lost at the Resort, and {B} came home with a bullet still in {B_his} hip. {A} dragged {B} the length of the "
     "staff corridor behind the laundry by the straps of {B_his} vest, leaving a red smear on the tiles all the way. "
     "{Medic} says the bullet is lodged against the bone and too deep to dig for without ether, and we have none, "
     "because ether was on the list of what we went out there to win. {B} is lying on {B_his} side in the infirmary "
     "with a rolled blanket behind {B_his} back, and {A} hasn't left the chair beside the cot. The sergeant says "
     "Isaac may be able to spare a dose from the main stores if I ask. I'm going to beg."),
    ("S", "loss", "THE DOG BY THE SPA",
     "The Wolves beat us at the Resort today, and one of their dogs tore {A}'s forearm open from the wrist to the "
     "elbow. It caught {A} by the spa and would not let go, and {B} had to drive a knife into its neck twice before "
     "the jaws came loose. The bite went down to the tendons, and the flesh hung in flaps that {medic} trimmed and "
     "stitched by lamplight while {A} prayed out loud to keep from screaming. Dog bites go bad more often than cuts, "
     "and the cleanest cloth we have left is an old shirt boiled twice. We brought nothing home for the stores. I "
     "will sit up with {A} tonight and change the dressing every hour, because that is all I can do about it now."),
    ("*", "loss", "THE RING ON THE FENCE",
     "We lost at the Resort, and {B} may lose the ring finger of {B_his} left hand. {B} was climbing the fence of "
     "the tennis courts when somebody pulled {B_him} down by the legs, and the ring on that finger caught on the "
     "wire and stripped the skin off it from the knuckle to the tip. {A} wrapped the finger in a clean sock and held "
     "{B}'s hand up above {B_his} heart on the drive home. {Medic} says that if it turns black by tomorrow, it comes "
     "off. {A} went back to the fence for the ring, and now {A_he} wear{A_s} it on a string round {A_his} neck until "
     "{B} can have it back. We came home with nothing, and I'll be at the infirmary door first thing to look at that "
     "finger."),
    ("W", "", "THE CART IN THE LAKE",
     "{A} found a golf cart with a working battery in the cart shed at the Resort today, and {B} drove it down the "
     "slope toward the trucks with {A} in the passenger seat, because neither of them wanted to carry the last "
     "crate. Nobody had checked the brakes. The cart went down the slope, along the dock and into the lake, and the "
     "two of them jumped off just before the end of the planks, but the crate went in with the cart. {A} laughed "
     "about it over the radio all the way home, the FOB took the laughing for an emergency, and they sent out a "
     "second truck. Isaac wants to see both of them in the morning, and I'm going with them, because I'm the one who "
     "let them take the cart."),
]

MAPRAID["Seraphite Camp"] = [
    ("W", "win", "SCAR FISH",
     "We won at Seraphite Camp and came home with three crates of the Scars' own dried fish from the smokehouse, two "
     "crates of rifle rounds and a sack of their flour. {A} wouldn't touch the fish at first, saying it was Scar "
     "food and might be poisoned, so {B} ate a whole one in front of {A_him} to prove it wasn't. {B} spent the "
     "evening in the latrine, and {A} has been bringing {B} water and laughing at {B_him} in turns. {Medic} says the "
     "fish is fine and {B} simply ate it too fast after a week of half bowls. That fish is nine days of food, and "
     "I'll eat it for nine days and not complain once."),
    ("S", "win", "NEW STRINGS FOR EVERY BOW",
     "We won at the Seraphite Camp today, and the best of what we carried home came from the shed behind the archery "
     "lane: forty arrows with good heads, six waxed bowstrings and a pot of glue that had not dried out. Our archers "
     "have been shooting with knotted strings for two weeks because there were none to trade, so tonight {A} went "
     "down the line of bows in the prayer house and restrung every one. {B} sat beside {A_him} cutting the old "
     "strings off and laying each knotted piece in a pile, because {B_he} said a string that broke for us had done "
     "its work and should be burned with respect. {A}'s thumbs are bleeding from the wax, and {A_he} will not stop "
     "until the last bow is done. Tomorrow the archers practise together for the first time this month, and I mean "
     "to stand in the line with them."),
    ("*", "win", "THE GREY-LEAVED HERB",
     "We won at the camp in the cedars today, and the most useful thing we brought home was not in the {enemy}'s "
     "supplies at all. On the way out {B} stopped at the herb terraces above the huts and knelt among the overgrown "
     "plants with a knife, because {B_he} recognised the grey-leaved one that brings a fever down, and {A} stood "
     "guard over {B_him} until {B_he} had cut three armfuls. Two children in {camp} have had fevers for four days, "
     "and {medic} had nothing left to give them but water. Tonight {medic} boiled the leaves into a bitter tea, and "
     "both children drank it holding their noses while {A} promised them sugar if they finished. By midnight the "
     "younger one was sleeping properly for the first time in days. The next time we are near those terraces, I'm "
     "bringing sacks."),
    ("W", "loss", "AN ARROW THROUGH {B}'S CHEEK",
     "We lost at the Seraphite Camp today and came home without a single sack. {B} went down by the shrine of "
     "stacked stones with a Scar arrow through {B_his} face, and {A} dragged {B_him} back to the trucks by the "
     "collar because {B} could not see through the blood. The arrowhead had gone in under the cheekbone and come out "
     "below the jaw, and it took two back teeth with it. {Medic} cut the shaft in the infirmary and pulled it "
     "through while {A} held {B_his} head still against the table, and then closed the two holes with eleven "
     "stitches. Tonight {B} is drinking water through a rag because {B_he} can't close {B_his} mouth. {A} washed the "
     "blood out of that jacket three times and kept scrubbing the collar after it was clean. We needed the lamp oil "
     "and the dried fish from that camp, and now the lamps under the east stand go out at nine. I told everyone this "
     "morning that it would be an easy day."),
    ("S", "loss", "A FLAP OF SCALP",
     "The Wolves took the supplies at the Seraphite Camp today, and {B} came home with the top of {B_his} head sewn "
     "back on. {B} went down at the boat landing between the overturned skiffs when a bullet tore across {B_his} "
     "skull and lifted a flap of scalp the size of a palm. {A} pressed the flap back down with a bare hand and held "
     "it there all the way home, because we had no clean cloth left to bind it. {Medic} shaved the hair around it "
     "tonight and sewed it back with nineteen stitches, and the smell of the washing sent one of the young ones "
     "running outside. {B} keeps reaching up to touch the stitches, and {A} keeps pulling {B_his} hand down again. "
     "We brought home nothing, and the nets alone will not feed the village for long. I prayed for the strength to "
     "lead better, and then I sat up working out how many days we have."),
    ("S", "loss", "{A}'S ARM IS BROKEN",
     "The Wolves beat us at the Seraphite Camp today, and we came back with nothing in the carts but our wounded. "
     "{A} went down by the cold fire pit in the clearing with a Wolf bullet through {A_his} upper arm, and the bone "
     "above the elbow is broken in two. {B} tied the arm to {A_his} chest with a bowstring and walked beside {A_him} "
     "the whole way home, holding {A_his} belt so {A_he} would not fall. In the prayer house tonight {medic} set the "
     "bone while four of us held {A} down on the bench, and {A} bit through the leather strap that was put between "
     "{A_his} teeth. If the wound turns bad, the arm will have to come off above the elbow. The stores hold six days "
     "of dried fish and nothing else. I asked the Elders to let us go out again tomorrow, and I will lead it myself."),
    ("*", "", "A WHISTLE FOR THE YOUNGEST",
     "{B} brought home a child's wooden whistle from the longhouse at the camp in the cedars today. It was lying "
     "under one of the sleeping mats, half carved, with the finger holes marked but never cut, and {B} put it in "
     "{B_his} pocket while {A} checked the next room. {B} is good with a knife, so tonight {B_he} sat by the lamp "
     "and cut the holes with the point of it, and {A} held the lamp closer every time {B_he} squinted. The first "
     "note came out flat and the second was right. At breakfast {B} gave it to the youngest of the children, who has "
     "been blowing it in the yard for an hour. I keep thinking about whoever was carving it and had to stop."),
]

MAPRAID["Houses"] = [
    ("W", "win", "THREE SACKS OF POTATOES",
     "We beat the Scars at the Houses today and came home with a crate of rifle rounds, three sacks of potatoes and "
     "a box of tools the QM has been asking for since we got here. {A} arrived with a Scar arrow still in the meat "
     "of {A_his} upper arm, snapped short so it wouldn't catch, and sat on the tailgate showing it to everyone until "
     "{medic} took {A_him} inside by the good arm. {B} carried one of the potato sacks the whole way on {B_his} "
     "head. Three sacks of potatoes is a week of soup. The sergeant says we earned a night off, so I'm giving them "
     "one."),
    ("S", "win", "PAPER BIRDS FOR THE CHILDREN",
     "We beat the Wolves at the Houses today and came back with a sack of grain, a crate of tins and two good "
     "knives, and {B} brought home the mobile of paper birds from the nursery of one of the houses. {B} took it down "
     "after the fight and folded it into {B_his} pack between the knives so the birds would not crush, and could not "
     "say why. {A} had a long cut on {A_his} forearm from a Wolf blade and let {medic} stitch it in the boat so that "
     "{A_he} could be at evening prayer on time. The little ones have the birds hanging over their mats now. Tonight "
     "the children fell asleep watching them turn, and none of them woke crying, which has not happened in a week."),
    ("*", "win", "A WIND-UP TORCH",
     "We won at the Houses today, and nobody came home with anything worse than bruises and a few cuts, which hasn't "
     "happened in a while. We brought home two crates of tins, a sack of oats and a bag of batteries. {A} found a "
     "working wind-up torch in the kitchen of the corner house and has been shining it in everyone's face all "
     "evening. {B} spent supper going round the tables with a needle, picking splinters out of people's hands from "
     "the fences. The stores are fuller than they've been all week, so tonight I'm going to sleep without getting up "
     "to check the gate."),
    ("W", "loss", "A SHOULDER OPENED TO THE BONE",
     "We lost to the Scars at the Houses today, and {B} came home with {B_his} shoulder cut open to the collarbone. "
     "A Scar machete came down across the top of it by the tool shed behind the vegetable patch, through the muscle, "
     "and {B} can't lift that arm. {A} packed the wound with {A_his} own shirt and held it closed in the truck while "
     "{B} went grey and stopped answering. Tonight {medic} sewed the muscle in two layers, and says it will be weeks "
     "before {B} can carry a rifle again. We came home with none of the supplies, and the QM cut supper to half "
     "bowls again. I can't keep bringing them home to that."),
    ("S", "loss", "A PLANK IN THE LEG",
     "The Wolves beat us at the Houses today, and {B} was carried home with a piece of porch board still in {B_his} "
     "thigh. {B_He} ran onto the porch with the rotted swing, the boards gave way, and a broken plank drove up into "
     "the leg as {B_he} went through. {A} would not let anyone pull it out on the street, because pulling it there "
     "could have opened the big vessel in the leg, so {A} sawed the plank off at the floor with a knife and we "
     "carried {B} to the boats with the wood still in {B_him}. On the island {medic} drew it out by lamplight while "
     "an Elder prayed over the table, and it was as long as my hand. We lost every crate. The Elders have cut "
     "tomorrow's bread by a third, and I will be at the boats before dawn to go back out."),
    ("*", "loss", "THROUGH THE GLASS DOOR",
     "We lost at the Houses, and {A} may never close {A_his} right hand again. {A_He} fell against the glass door "
     "with the faded curtains, {A_his} arm went through it, and a long blade of glass opened the inside of the "
     "forearm from the wrist halfway to the elbow. {B} held the arm up over {A_his} head and pressed on the wound "
     "with both hands for the whole drive home, and {B_his} sleeves were red to the shoulder by the time we got in. "
     "{Medic} picked eleven slivers of glass out of the cut and closed it, but two of the cords that move the "
     "fingers are cut through, and without proper tools there is nothing to sew them back to. We came home without a "
     "single crate, so we have nothing to trade for anyone who could do better. I'm the one who decided we'd make "
     "one last push at those houses."),
    ("W", "", "WIRE IN THE IVY",
     "{B} tore {B_his} palm open on old wire hidden in the ivy of the back fence at the Houses today, and didn't "
     "tell anyone until we were home. The fence was the quickest way from the trucks into the gardens, and the wire "
     "was under the leaves where nobody could see it. {B} wrapped {B_his} hand in a sock and kept going, so by the "
     "time {medic} looked at it tonight the cut was black with dirt and rust, and {medic} spent half an hour "
     "scrubbing it out while {B} bit on {B_his} belt. {A} held the lamp and scolded {B} the whole time, loud enough "
     "for the whole infirmary to hear. {Medic} wants {B} on light duty until the hand heals. The sergeant will say "
     "we can't spare {B}, and I'll tell the sergeant we can't spare {B}'s hand either."),
]

MAPRAID["Hospital"] = [
    ("W", "win", "A STARTER FOR THE GENERATOR",
     "We beat the Scars at the Hospital today, and {B} brought home the starter motor from the old diesel generator "
     "in the basement, which our own generator in the yard has needed since the week we got here. {B} spent twenty "
     "minutes after the fight down in the generator room with a lamp and a screwdriver, getting it out without "
     "breaking it, while {A} stood at the top of the stairs and called down every minute to hurry {B_him} up. The "
     "rest of the haul was good too: tins, rifle rounds and a sack of rice. Tonight the generator started on the "
     "first pull, and the whole east stand cheered. The QM wants {B} on generator duty for the rest of the week, and "
     "I said yes before {B} could say no."),
    ("S", "win", "MEDICINE FOR THE CHILDREN",
     "We beat the Wolves at the Hospital today and came home with a crate of medicine, three boxes of bandages and a "
     "sack of flour. The medicine is what we needed, because four of the children have had the cough for a week and "
     "{medic} has had nothing to give them but hot water and prayer. {A} cut {A_his} hand open on broken glass in "
     "the operating theatre and wrapped it in a strip torn from {A_his} own robe, so that the clean bandages would "
     "stay clean for the children. {B} held the crate on {B_his} knees in the boat the whole way home, so the "
     "bottles would not break against the hull. The children had their first doses at evening prayer. If they sleep "
     "through the night, I will thank the Prophet on my knees in the morning."),
    ("*", "win", "GOOD LUCK FROM THE LAST CREW",
     "We won at the Hospital today, and after the fight {B} found a sealed satchel of medical supplies under the "
     "seat of the ambulance in the bay. Inside were nine dressings, twelve syringes still in their paper, and a note "
     "on a prescription pad from whoever had hidden it there: GOOD LUCK. We kept the note, and it's pinned over the "
     "medicine shelf now. {B} carried that satchel home inside {B_his} coat so nobody could knock it, and was in a "
     "better mood at supper than I've seen {B_him} in weeks. Nine dressings and twelve syringes won't last long "
     "here, but tonight it's the most we've had."),
    ("W", "loss", "A HAND UNDER A HAMMER",
     "We lost to the Scars at the Hospital today, and {B} came home with {B_his} left hand smashed. A Scar hammer "
     "came down on it in the chapel with the fallen cross, and every bone between the knuckles and the wrist is "
     "broken. {A} held {B}'s hand together in a wet rag in the truck, and {B} bit through {B_his} lip trying not to "
     "scream on the bumps. Tonight {medic} set what could be set and splinted it to a board, but says the fingers "
     "will probably never open properly again. {A} said a prayer at the trucks this morning, the first time in years "
     "anyone has seen {A_him} pray, and I made a joke about it. I'm not making jokes tonight."),
    ("S", "loss", "A ROUND NEAR THE SPINE",
     "We lost to the Wolves at the Hospital today, and {A} came home with a rifle round lodged near {A_his} spine. "
     "It went in under {A_his} shoulder blade by the intensive care bay and stopped somewhere close to the bone, and "
     "{A} cannot feel {A_his} left foot. {B} and I carried {A} to the boat on a door we took off its hinges, keeping "
     "{A_him} flat the whole way. {Medic} will not cut for it, because without anything to make {A} sleep, the pain "
     "alone could kill {A_him}. We came back with nothing, not even food. I prayed beside {A} until the lamps went "
     "out, and I will be there again at first light."),
    ("S", "loss", "A CUT FROM EAR TO MOUTH",
     "We lost to the Wolves at the Hospital today, and {B} came home with {B_his} cheek laid open from {B_his} ear "
     "to the corner of {B_his} mouth. A Wolf blade did it in the maternity ward, among the rows of empty cots, and "
     "{A} saw the blood and pulled {B} back. In the boat {A} held the two sides of the cut together with {A_his} "
     "fingers until we reached the village. Tonight {medic} closed it with twenty-two stitches, and {B} will carry "
     "that line on {B_his} face for the rest of {B_his} life. We lost the food and the medicine we went for, and the "
     "Elders have asked me to explain to the village tomorrow what went wrong. I don't know what I'll say to them."),
    ("*", "", "THE VENDING MACHINE",
     "{A} broke open one of the sealed vending machines in the Hospital cafeteria on our way out today, because "
     "{A_he} had been staring at those wrappers through the glass on every raid. The bags inside were twenty years "
     "old and the crisps had turned to grey dust. {B} ate one anyway, made a face, and offered the next bag to {A}. "
     "Neither of them will tell me what it tasted like, and I'm not hungry enough yet to find out."),
]

MAPRAID["Train Station"] = [
    ("W", "win", "THE GENERATOR RAN ALL EVENING",
     "We won at the Train Station today and brought home three crates of tinned food and a drum of diesel from the "
     "freight yard, and the generator under the east stand ran all evening for the first time this week. The dog "
     "handler took two dogs out with us, and the old grey one came back with a deep cut along its flank. {A} carried "
     "that dog to the trucks in {A_his} arms, and {B} held it on the drive home while it bled all over {B_his} "
     "trousers. {Medic} stitched the dog after the people, eleven stitches, and the handler slept in the kennel with "
     "it. The lights were on in the mess hall tonight, and I watched the kids play cards under them until the "
     "sergeant sent them to bed."),
    ("S", "win", "THE BRASS CLOCK FOR THE PRAYER HOUSE",
     "We won at the Train Station today, and with the oil and rope we carried home the brass clock from the "
     "stationmaster's office. {B} took it down from the wall when the fighting was over, because our prayer house "
     "has had no way to keep the hours since the old bell cracked, and {B} wanted the Elders to have something to "
     "call prayers by. {A} carried it home in a net on {A_his} back with a cut over {A_his} eye still bleeding into "
     "{A_his} collar. Tonight {B} wound it and set it with one of the Elders, and it ticked on the shelf by the door "
     "all through evening prayer. The oil will keep the lamps lit for two weeks. I thank Her Light for the win, and "
     "tomorrow I will be the one who winds the clock."),
    ("*", "win", "FORTY-TWO STAIRS",
     "We won at the Train Station today, and every crate we took had to come up the forty-two stairs from the lower "
     "platform. There were six crates of tinned fruit, so everyone carried, even {A}, who had gone down earlier with "
     "a deep cut across the scalp and was still bleeding through the bandage. On the thirtieth stair {A} fainted "
     "with a crate in {A_his} arms, and {B}, who was right behind, caught {A} with one arm and the crate with the "
     "other and sat down hard on the stairs with both. {Medic} put fourteen stitches in {A}'s scalp tonight and told "
     "{A} that carrying with a head wound is stupid, and {A} agreed and ate two tins of peaches. I let {A} carry, "
     "and I shouldn't have."),
    ("W", "loss", "{B}'S KNEE WON'T BEND",
     "We lost at the Train Station today, and {B} may never run again. {B} went down in the waiting room between the "
     "bolted benches with a bullet through the left knee, and the kneecap is shattered into pieces that {medic} "
     "could feel moving under the skin. {A} dragged {B} along the floor between the benches by the back of the vest, "
     "and then carried {B_him} piggyback the whole way to the trucks, swearing at every step. Tonight {medic} took "
     "out three pieces of bone and splinted the leg straight, and says the knee will never bend properly. We brought "
     "home nothing, and the sergeant has us on half rations. {B} asked me whether {B_he} {B_is} still on the raid "
     "list, and I told {B_him} yes because I couldn't make myself say no."),
    ("S", "loss", "{B}'S FINGERS UNDER THE SHUTTER",
     "We lost at the Train Station today, and {B} lost the tips of three fingers on {B_his} left hand. {B} was "
     "reaching under the half-open shutter of the newspaper kiosk for a bag when the rusted spring gave and the "
     "shutter came down on {B_his} hand. {A} levered it up with {A_his} bow, and the bow snapped in two doing it. "
     "Tonight {medic} cut away what was crushed, down to the first joint on three fingers, and {B} prayed through it "
     "while squeezing {A}'s wrist so hard it bruised. We came home with nothing and one bow fewer. {A} has started "
     "carving a new bow by the fire, and I asked the Elders to spare {A} from the nets tomorrow so {A_he} can finish "
     "it."),
    ("*", "loss", "THE CHILD'S COAT",
     "We lost at the Train Station today, and the only thing we brought home was a child's coat from the lost "
     "property room. {A} crawled in there after going down with a cut across both shins, found the coat on a shelf, "
     "and held on to it the whole way back while {B} and I carried {A_him}. It is a good thick coat with a name tape "
     "sewn inside the collar, a little too big for the smallest of our kids. {A} gave it to that kid tonight with "
     "{A_his} legs still bandaged to the knee, and the kid wore it to supper and wouldn't take it off to eat. We "
     "needed food today, not a coat, and I can't bring myself to wish {A} had left it on the shelf."),
    ("W", "", "SOMEBODY BREATHING IN THE CARRIAGE",
     "After the raid at the Train Station today we heard somebody breathing inside the derailed carriage on the "
     "platform. {A} put an ear to the metal and said it sounded like a person hurt badly, wheezing through a broken "
     "chest. {B} wanted to climb in through the windows and look, but it could have been a wounded Scar with a "
     "rifle, or somebody from another crew, and we had two wounded of our own to carry. I told everyone to load the "
     "trucks, and we left. {A} didn't speak to me on the drive home and went to bed without supper. I wrote the "
     "carriage up for the sergeant as empty, and I don't know if that was true."),
]

MAPRAID["Downtown"] = [
    ("W", "win", "THE DOG UNDER THE GRILLE",
     "We won Downtown today, and the handler's smallest dog found the best thing we brought home. It came with us to "
     "sniff out the stores in the pawn shop, and after the Scars ran out of people it crawled under the half-raised "
     "grille and came back dragging a bag by the strap. Inside were two boxes of shotgun shells and a hand-cranked "
     "radio. With the drop of flour and beans, it was a full truck. {A} carried the dog the last mile because its "
     "paws were cut from the glass, and {B} gave it the end of {B_his} jerky, which the handler pretended not to "
     "see. That bag is worth more than anything I found all day, and a dog found it."),
    ("S", "win", "DRIED APRICOTS FOR THE CHILDREN",
     "We won Downtown today and came home with two sacks of grain, a crate of salt fish and a tin of dried apricots "
     "that {B} found behind the newsstand. {A} carried the apricots home inside {A_his} shirt so that nobody would "
     "eat them on the way. The Elders gave them to the children at the evening meal, one each, and three of the "
     "children had never tasted one before. Her Light gave us a good day, and I want us to earn another tomorrow."),
    ("*", "win", "COFFEE FROM THE COURTHOUSE",
     "We won Downtown today, and in the cellar of the courthouse {A} found three sealed tins of coffee behind a "
     "locked door that {B} opened with a crowbar. Along with the drop of rice and tinned meat, that coffee is the "
     "reason everyone at {camp} is still awake at midnight. Half the camp had never tasted coffee, and {cook} made "
     "it far too strong. One of the old ones drank two cups and walked laps round the yard until long after dark, "
     "telling anyone who would listen about a coffee shop that used to sell forty kinds. {B} put the crowbar through "
     "the meat of {B_his} thumb opening that door and is wearing a bandage the size of an egg. I'm going to be "
     "useless tomorrow, and I don't care."),
    ("W", "loss", "THE OFFICE TOWER WINDOW",
     "We lost Downtown today, and {A} came home with {A_his} collarbone snapped and {B} with a scalp wound that bled "
     "down {B_his} whole face. {A} fell through a ground-floor window in the office tower, and the frame came down "
     "across {A_his} shoulder. {B} took a rifle butt to the top of the head and kept going until the blood blinded "
     "{B_him}, then held on to the back of {A}'s belt and let {A} lead the way to the trucks. {Medic} put twelve "
     "stitches in {B}'s scalp and strapped {A}'s arm across {A_his} chest, and says {A} can't carry anything for six "
     "weeks. We came home with nothing, and Isaac wants to know why. So do I. Shit."),
    ("S", "loss", "DOWN THE SUBWAY STAIRS",
     "The Wolves beat us Downtown today, and {B} fell the length of the subway stairs and broke {B_his} leg below "
     "the knee. The stairs are slick with moss, and {B} went down them backwards with {B_his} pack still on. {A} "
     "climbed down after {B}, splinted the leg with two arrows and a belt and carried {B} up all forty steps alone. "
     "{Medic} pulled the leg straight while four of us held {B}, and {B} prayed out loud through all of it, so "
     "loudly that the children were taken out of the hall. We have had dried kelp and nothing else for days. "
     "Tomorrow I lead us out again with one fewer, and we have to come back with a full share."),
    ("*", "loss", "THE TRAM WIRE",
     "We lost Downtown today, and an old tram wire cut {B}'s right shin down to the bone. The cable lay loose across "
     "the tram wire alley and caught round the leg when {B} ran over it, and by the time {A} cut {B} free, it had "
     "sawn through the muscle. {Medic} spent most of the night picking rust out and says that if it goes bad, {B} "
     "loses the leg. We came home with nothing to keep it clean with tomorrow."),
    ("S", "", "A PAGE FROM THE NEWSSTAND",
     "{B} brought a picture home from Downtown today, a page from one of the old magazines at the newsstand on the "
     "corner. The magazines have swollen into grey blocks with the damp, and {B} pried one open with a knife and "
     "found a page with a woman laughing in a shop window, as clear as the day it was printed. {A} told {B} to throw "
     "it away, because the Elders teach that the old world's pictures are vanity. {B} folded it into {B_his} coat "
     "instead, and tonight I saw {B} looking at it by the fire when {B_he} thought everyone was asleep. I haven't "
     "told the Elders, and I'm not sure that I should."),
]

MAPRAID["Jackson Suburbs"] = [
    ("W", "win", "EIGHT COTS FOR THE INFIRMARY",
     "We won at Jackson Suburbs and came home with two crates of rifle rounds, a sack of oats and eight folding cots "
     "from the church hall. The cots were {A}'s idea, because the infirmary has four beds and nine patients, and {A} "
     "and {B} carried them out two at a time while the rest of us loaded the crates. Tonight nobody in the infirmary "
     "is sleeping on the floor. {B} lay down on one of the cots to test it and fell asleep before {medic} could put "
     "a patient in it, and {A} let {B_him} sleep for an hour before shaking {B_him} awake. The rounds should last us "
     "a week of raids, and I want to go back for the rest of those cots."),
    ("S", "win", "A WALL OF HARNESS",
     "We won at Jackson Suburbs today, and the boats came home low in the water with flour, salt and two crates of "
     "lamp oil. When the Wolves had nobody left to send, {A} and {B} searched the stable behind the last house, "
     "because {B} said a place that once kept horses would have kept leather too. One whole wall was hung with it: "
     "harness, reins, straps and a saddle gone hard with age. The fishermen will cut the straps into oar loops, and "
     "{A} has already claimed one to mend {A_his} sandals. The Elders said a prayer of thanks over the oil at "
     "supper, because it means light in the prayer house for a month. I nearly told {B} there was no time to search "
     "that stable, and I'm glad I kept my mouth shut."),
    ("*", "win", "ONE COURSE OF ANTIBIOTICS",
     "We won at Jackson Suburbs, and for once most of what we carried home was medicine: a box of gauze, three "
     "bottles of iodine and one strip of antibiotics, enough for a single full course. {B} has had a wet cough for "
     "nine days, and {A} wanted the pills given to {B} tonight. {Medic} refused, because a cough is no reason to "
     "spend the only course we have when somebody may come home with a wound next week, and {A} argued until {medic} "
     "walked out of the infirmary and slammed the door. Later I found {A} at the stove, heating water with a spoon "
     "of {A_his} own sugar in it for {B}. {Medic} is right, but if {B} is still coughing on Sunday, I'll take the "
     "pills over myself."),
    ("W", "loss", "AN ARROW THROUGH THE THIGH",
     "We lost at Jackson Suburbs today, and {A} came home with an arrow through {A_his} thigh. {B} snapped the shaft "
     "off short and dragged {A} along the gate wall to the trucks, because {A} couldn't put any weight on the leg "
     "and nobody else was fit enough to carry {A_him}. At the FOB {medic} pushed the arrowhead out through the back "
     "of the leg, since pulling it back would have torn the muscle worse, and {A} bit through the leather strap we "
     "gave {A_him}. It went through the meat of the leg and missed the bone by a finger's width. {B} has scrubbed "
     "{A}'s blood off {B_his} jacket three times tonight and it is still pink. We came home empty, so the "
     "quartermaster cut the evening ration for the whole block, and the people who stayed home are already asking "
     "who decided to keep fighting for that long. I did."),
    ("S", "loss", "THE NET MENDER'S HAND",
     "The Wolves beat us at Jackson Suburbs today, and {A} was shot through the right hand. The bullet went in "
     "through the palm and broke the bones behind the knuckles, and the hand swelled so fast that {B} had to cut "
     "{A_his} prayer cord off the wrist with a fish knife. {A} mends the nets for half the village, and {medic} says "
     "those fingers may never close around a netting needle again. On the boat home {A} kept trying to make a fist "
     "in {B}'s lap and watching the fingers not move. I led us into that street, and until the hand heals I will sit "
     "at the nets and tie {A}'s knots myself."),
    ("*", "loss", "A WOUND THAT WHISTLES",
     "We lost at Jackson Suburbs, and {B} came home with a knife wound under the ribs that whistles when {B_he} "
     "breathe{B_s}. {B} was stabbed in the kitchen of one of the houses, and {A} saw it from the doorway, dragged "
     "{B} out by the collar and pressed a palm flat over the hole all the way to the trucks, because every time "
     "{A_he} lifted it {B} couldn't get any air. {Medic} taped a square of plastic over the wound so the lung could "
     "fill again, and says the next two days will decide it. {A} has not let go of {B}'s hand since. If that wound "
     "turns bad there is nothing in the stores to fight it with, so tomorrow I'm going out for antibiotics whether "
     "the crew likes it or not."),
    ("W", "", "PEACHES AND A CANDLE",
     "It was {B}'s birthday today, and {B_he} spent it fighting at Jackson Suburbs like the rest of us. {A} had "
     "carried a tin of peaches in the bottom of {A_his} pack for three weeks for this, and on the drive home {A_he} "
     "opened it in the back of the truck with a stub of candle pushed into the fruit. The sergeant lit the candle "
     "from a cigarette, and we sang badly over the engine. {B} shared the peaches out, one slice each, and there "
     "were exactly enough. I didn't know it was {B}'s birthday until today, and I should have."),
]

MAPRAID["Suburbs"] = [
    ("W", "win", "THE TOOL WALL",
     "We won at the Suburbs today and brought home the whole tool wall from the three-car garage workshop: two saws, "
     "a set of chisels, three hammers, a hand drill and every screwdriver on the pegboard. Our workshop under the "
     "east stand has been getting by with one hammer and a bent saw since we got here. {A} carried the pegboard "
     "itself out to the trucks on {A_his} back, because the shape of each tool is drawn on it in marker and {A} "
     "wanted to hang it up exactly as it was. Tonight {B} helped {A} screw it to the workshop wall and hang every "
     "tool in its outline, and they argued over each one. The quartermaster came by, counted the tools twice and "
     "wrote them into the book. Tomorrow we start on the gate hinges, which have been held up with rope for a week."),
    ("S", "win", "SEEDS IN A KITCHEN DRAWER",
     "We won at the Suburbs today, and the best of what we carried home was in a kitchen drawer: thirty packets of "
     "seeds still sealed in their paper, beans, squash and onions, with pictures on the front. {B} found them while "
     "{B_he} {B_was} tying a bandage round {A}'s forearm in that kitchen after {A} went down with a long cut from a "
     "Wolf's knife. Tonight the Elders opened two of the packets in the prayer house and counted the seeds into a "
     "bowl, and one of them wept, because half of our own bean seed rotted in the damp store. {A} wants to dig the "
     "first row tomorrow, bandaged arm or not, and the Elders have given {A_him} the strip by the well. I will dig "
     "beside {A_him}."),
    ("*", "win", "REAL COFFEE",
     "We won at the Suburbs today, and everyone in {camp} is talking tonight about the tin of real coffee {A} found "
     "at the back of a cupboard in the kitchen with the bay window. It was still sealed, and when {A} opened it at "
     "supper the smell went across the whole yard and people came out of their bunks to see what it was. {Cook} made "
     "one pot, thin enough to see the bottom of the cup through it, and split it into thirty cups, a mouthful each. "
     "{B} had not tasted coffee in years, pulled a face, and then asked whether {B_he} could have {A}'s share as "
     "well. We also brought home four sacks of tins, enough for five days. I can't remember the last time a raid "
     "sent everyone to bed happy."),
    ("W", "loss", "A JOIST THROUGH {B}'S LEG",
     "We lost the raid at the Suburbs, and {B} came home with a piece of porch joist through {B_his} leg. The back "
     "porch with the broken barbecue was rotten all the way through, and when {B} ran across it, it gave way and "
     "dropped {B_him} into the crawlspace onto a snapped joist. {A} crawled in after {B_him} with a saw, cut the "
     "wood above and below the leg so {B} could be lifted out with the piece still in, and carried {B_him} to the "
     "trucks. Tonight {medic} pulled out a stake as thick as two fingers and black with rot, and washed the hole "
     "through with boiled water while {B} cursed every one of us by name. We came back with nothing, and the "
     "sergeant has us on half rations again. I hate that porch, and I hate even more that I sent {B} across it."),
    ("S", "loss", "{A}'S FACE THROUGH THE GLASS",
     "The Wolves beat us at the Suburbs today, and {A} came home with {A_his} face opened from the corner of the eye "
     "down to the lip. {A} went down in the basement rec room when one of them drove {A_him} face first through the "
     "glass of a cabinet, and the cut is so deep that you can see the gum through the cheek. {B} held the cheek "
     "closed with two fingers all the way back to the boats, and {B_his} hand was stiff with blood by the time we "
     "landed. {Medic} stitched the face tonight with the finest thread we have, twenty-six stitches, and {A} asked "
     "for a mirror and then would not look into it. We brought home nothing. I prayed tonight for {A}'s face to heal "
     "straight, and for the judgement not to lead us into that basement again."),
    ("*", "loss", "A TOY FRYING PAN",
     "We lost at the Suburbs today and came home with nothing but our wounded. {B} went down in the playroom with "
     "the plastic kitchen when a hooked blade caught {B_his} left ear and tore it half away from the head. {Medic} "
     "sewed it back on tonight with eleven stitches and still doesn't know whether it will take or turn black and "
     "have to come off. When {B} emptied {B_his} pockets in the infirmary, out came a tiny toy frying pan from that "
     "playroom, which {B} had grabbed off the floor while lying there bleeding. {B} gave it to the youngest child in "
     "{camp}, who has been frying stones in it all evening. We needed food today and brought home a toy, and I'm the "
     "one who has to tell the kitchen."),
    ("S", "", "HONEY GONE HARD IN THE JAR",
     "{A} and {B} brought home nine jars of honey from the shed behind the cedar fence at the Suburbs today, set "
     "hard in the glass but as sweet as the day it was made. {B} chipped one open with a knife on the way back, and "
     "{A} tasted a crumb and had to sit down, because {A_he} had not eaten anything sweet in three years. {Medic} "
     "took four jars at once, because honey keeps a wound clean when there is nothing else, and the Elders gave the "
     "rest to the children, a spoonful each after evening prayer. The children lined up twice, and one of them got "
     "away with it. I let it happen, and I will answer for it to the Elders tomorrow."),
]

MAPRAID["Bookstore"] = [
    ("W", "win", "A SEALED MEDICAL KIT",
     "We won at the Bookstore today, and we came home with three crates: tinned beans, ammunition, and a sealed "
     "medical kit with sutures and two bottles of iodine. {A} carried the medical kit the whole way home held to "
     "{A_his} chest, because {A} had promised {medic} we'd bring one back this week. {B} limped in last with a knife "
     "wound right through the calf, and {medic} closed it with the new sutures before anything else was unpacked. "
     "Isaac came down to the trucks and counted the crates himself. The ammunition means the patrols go out full "
     "tomorrow, and the iodine means the next bad wound has a chance. I'm sending the same people out again in the "
     "morning."),
    ("S", "win", "SIX DAYS OF FULL SHARES",
     "We won the supplies at the Bookstore today and carried home enough salt fish, flour and lamp oil to put the "
     "village back on full shares for six days. The Wolves kept sending their people in until they had nobody left. "
     "{B} came out with a gash across the top of the head that bled into both eyes, and {A} led {B} by the hand the "
     "whole way home because {B} couldn't see the ground. {Medic} washed the cut and closed it with fourteen "
     "stitches tonight while {A} held the lamp. {B} asked for a second bowl of fish soup before the last stitch was "
     "tied. Six days of full shares is the most we've brought home this month, and I want the same again tomorrow."),
    ("*", "win", "THE LIGHTHOUSE BOOK",
     "We took the supplies at the Bookstore today and carried home a crate of tinned fish, a sack of rice and a full "
     "box of antibiotics, the first medicine we've brought home in nine days. {A} was the worst hurt of ours, with a "
     "deep stab wound in the side, and on the way home {B} kept {A} awake and talking by reading aloud from a book "
     "about a lighthouse that {B} had picked up off the window seat in the reading nook. {Medic} cleaned the wound "
     "and started {A} on the new antibiotics straight away, so the box was already paying for itself before it was "
     "unpacked. {B} is still reading to {A} in the infirmary, and the two beds next to them have stopped talking to "
     "listen. I'd like to know how the lighthouse book ends, so I'm going to ask for a chapter tomorrow."),
    ("W", "loss", "AN ARROW UNDER THE SHOULDER BLADE",
     "We lost at the Bookstore today, and {B} came home with a Scar arrow still in {B_his} back. It went in under "
     "the left shoulder blade, and {A} snapped the shaft off short so {B} could be carried, then carried {B_him} "
     "most of the way back to the trucks. {Medic} cut it out tonight on the infirmary table. It had gone in close to "
     "the lung, and every time {B} breathed in there was a wet sucking sound until {medic} got the hole closed. {B} "
     "lost a lot of blood, and we have none to give and no antibiotics, because the supplies went to the Scars. {A} "
     "sat on the floor beside the table and held on to {B}'s boot the whole time. If {B} gets a fever, we lose {B}, "
     "and I'm the one who kept sending people in when we should have pulled back. Shit."),
    ("S", "loss", "AN ARROW THROUGH THE THIGH",
     "The Wolves took the supplies at the Bookstore today, and we came home with nothing but our wounded. {A} went "
     "down with an arrow through the thigh, and {B} dragged {A} out by the collar, with {A} leaving a long smear of "
     "blood across the floor behind them. The arrow had gone through the big muscle and out the other side, and "
     "{medic} had to cut the head off and pull the shaft back through while four of us held {A} down on the table. "
     "{A} prayed out loud the whole time, louder and louder, until {A_he} fainted. If the leg goes bad, {A} could "
     "lose it, and we came home without a single clean dressing. The Elders have cut the shares to half for the next "
     "three days. I asked for that raid, so I'll give my share to {A} tomorrow."),
    ("*", "loss", "A FACE CUT OPEN",
     "We lost at the Bookstore today, and we came home with nothing and with {A} badly hurt. {A} took a blade across "
     "the face in the fight, from the hairline down through the left eyebrow and the cheek to the jaw, and the eye "
     "only survived because {A_he} turned {A_his} head in time. {B} held the cut shut with both hands the whole way "
     "back to {camp}, with {A}'s blood running down {B_his} wrists. {Medic} put forty stitches in it tonight with "
     "nothing for the pain, and {A} bit through a leather strap to keep from screaming. We have three days of food "
     "left and nothing to clean that wound with after tomorrow. I sent {A} in when I could see {A} was exhausted, so "
     "I'm the one sitting up with {A} tonight."),
    ("W", "", "WHAT FELL OUT OF THE FRIDGE",
     "{B} opened the old fridge in the Bookstore's staff kitchenette this morning, while we were setting up the back "
     "room for our wounded, and years of rotten food slid out over both of {B_his} boots. {A} laughed so hard that "
     "the sergeant came in to tell us to shut up, then smelled it and walked straight back out. {B} went through the "
     "whole raid in those boots. Tonight the smell is all over the barracks, nobody will sleep near {B}'s bunk, and "
     "{B} has been sent to sleep in the kennel corridor with the dogs, who love it. {A} took a blanket down there an "
     "hour ago and hasn't come back. They can both stay down there until the boots dry."),
]

MAPRAID["Hillside"] = [
    ("W", "win", "CHAIN-LINK FOR THE EAST FENCE",
     "We beat the Scars on Hillside today and brought home a crate of tinned beef, two boxes of rifle rounds and a "
     "roll of chain-link to patch the east fence. {A} cut {A_his} palm open to the bone vaulting the gate at the "
     "foot of the switchback road, and {medic} put nine stitches in it in the yard because the infirmary line was "
     "too long. {B} carried the roll of chain-link on {B_his} shoulder all the way to the trucks because nobody else "
     "wanted to, and has a rust rash all down {B_his} neck now. The sergeant wants that fence patched before dark "
     "tomorrow, and I'm on it with them."),
    ("S", "win", "NETS AND ROPE FROM HILLSIDE",
     "We beat the Wolves on Hillside today and came home with what the village has needed most: two coils of strong "
     "rope, a bale of netting and a crate of tinned food. Half our nets are more knots than mesh now, and the "
     "fishermen have been coming in with a third of the usual catch. After the fight {A} climbed the ladder of the "
     "water tank behind the chapel to cut down a coil of rope tied at the top, and a rung broke under {A_him} on the "
     "way down, so {A_his} wrist is swollen to twice its size. {B} carried the netting home on {B_his} back, folded "
     "like a cloak. Tomorrow the fishermen mend nets in the sheds all day, and I'll be there with them, because I "
     "can't pull a net well but I can tie a knot."),
    ("*", "win", "GONE TO THE CHAPEL, BACK SOON",
     "We won on Hillside today, and after the fight {A} and {B} brought home a quilt from the yellow house along "
     "with the supplies. {B} had to walk along the broken beam where the porch caved in to get up to the bedroom, "
     "{B_his} arms out, while {A} laughed from below. The bed upstairs was still made, and on the pillow there was a "
     "note in pencil that said GONE TO THE CHAPEL, BACK SOON. They took the quilt and left the note on the pillow. "
     "We also brought back two sacks of beans and a box of candles. The quilt is on my bunk tonight because {B} "
     "insisted, and I keep thinking about whoever wrote that note and never came back to that bed."),
    ("W", "loss", "AN ARROWHEAD UNDER THE COLLARBONE",
     "We lost to the Scars on Hillside today, and {B} has an arrowhead still inside {B_his} chest that {medic} won't "
     "cut out until we have something to put {B} to sleep with. It went in under {B_his} collarbone at the bus "
     "shelter at the top, and the shaft snapped when {B} fell. {A} dragged {B} by the pack straps all the way to the "
     "trucks. Every breath moves the arrowhead, so {B} has to sleep sitting up, and {A} is sitting up with {B_him}. "
     "We came home with nothing to trade for the drugs, so tomorrow I'm going to Isaac to ask for some from the main "
     "stores, and I'm not leaving his office until he says yes."),
    ("S", "loss", "A SHIN BONE THROUGH THE SKIN",
     "We lost to the Wolves on Hillside today, and {A} came home with {A_his} shin bone through the skin. The "
     "crumbled stairs down to the lower street gave way under {A} as we pulled back, and {A_his} leg folded under "
     "{A_him} on the broken concrete. {B} caught {A} by the sash before {A_he} went over the edge and held on until "
     "two of us could pull them both back up. Tonight {medic} set the bone by pulling on {A_his} foot while four of "
     "us held {A} on the table, and the bone slid back under the skin with a sound I won't forget. We came home "
     "empty, and {A} won't walk until that bone heals. I chose that way down because it was quicker."),
    ("*", "loss", "RUST IN THE WOUND",
     "We lost on Hillside today, and on the way out {B} slipped in the culvert under the road and opened {B_his} "
     "forearm from wrist to elbow on a torn edge of the pipe. The edge was rusted through, and tonight {medic} "
     "scrubbed the wound with a brush while {B} screamed into {A}'s shoulder and {A} held {B_him} still. {Medic} "
     "says the next three days decide whether {B} keeps {B_his} arm, because rust in a cut that deep turns bad fast, "
     "and we came home without a single packet of antibiotics. I can't do anything about the arm. I can bring back "
     "antibiotics, so tomorrow that's the only thing I'm going out for."),
    ("S", "", "THE LAST OF THE DRIED FISH",
     "{A} gave {B} the last of {A_his} dried fish on the path up to Hillside today, before the raid, because {B} had "
     "eaten nothing since the morning before. {B} had been giving {B_his} own share to the children two days in a "
     "row and telling nobody. {A} only found out because {B}'s hands shook so much on the boat that {B_he} could not "
     "tie the mooring line. {B} tried to refuse the fish, and {A} pushed it into {B_his} mouth with two fingers, the "
     "way you feed a small child, until {B} laughed and chewed. I didn't know about the children's shares either. I "
     "lead these people and I did not notice one of them going hungry in front of me, so tomorrow I count the bowls "
     "at supper myself."),
]

MAPRAID["Capitol Hill Shops"] = [
    ("W", "win", "BATTERIES FOR THE POSTS",
     "We took the supplies at Capitol Hill today and carried home four crates: tinned tomatoes, two sacks of flour "
     "and a sealed box of radio batteries. The batteries matter most, because two of the posts on the north wall "
     "have had dead radios for a week and the sergeant has been running messages up and down the stairs by hand. {A} "
     "split {A_his} knuckles open on a door frame early on and fought the rest of the afternoon with the hand "
     "wrapped in a sock. {B} rode home with the battery box on {B_his} lap and wouldn't let the quartermaster open "
     "it until Isaac had seen it. Tonight every post answered on the first call. The tomatoes will last us six days, "
     "so I want us back out before the fourth."),
    ("S", "win", "SOAP FOR THE SICK HOUSE",
     "We won the supplies at Capitol Hill today, and on the way out {B} found four sealed tubs of washing soap in "
     "the back of the laundromat. The rest of the haul was two sacks of dried beans and a crate of thread for "
     "mending the nets. The soap matters more to me than the beans, because {medic} has been washing wounds in sea "
     "water since the last tub ran out, and two of the children with cuts have gone red and hot around them. {A} "
     "carried one tub against {A_his} chest the whole way back to the boats so that it would not knock against "
     "anything. Tonight {medic} washed every bandage in the sick house twice. I thanked Her Light for the soap at "
     "evening prayer, and then I went and thanked {B}."),
    ("*", "win", "TWELVE BLANKETS ABOVE THE BANK",
     "We won at Capitol Hill today, and after {enemy} had nobody left to send, {A} found a second flat above the "
     "bank that nobody had touched. A bookcase had fallen across its door, so every looter for years had walked "
     "straight past it. Inside were twelve wool blankets folded in a chest, still dry, and a shelf of jars that "
     "turned out to be honey. {A} and {B} carried the blankets down six at a time while the rest of us loaded the "
     "drop, which was two crates of rice and one of tinned fish. Half of our people have been sleeping under their "
     "coats, so tonight the blankets went to the infirmary first and then to the oldest. {B} gave {B_his} own to a "
     "kid with a cough and came back with none. I'll find another one for {B} tomorrow, even if it has to be mine."),
    ("W", "loss", "FORTY STITCHES IN THE THIGH",
     "We lost at Capitol Hill today, and {B} nearly bled to death on the way home. {B} went through the front window "
     "of the bank during the fight, and a sheet of glass opened {B_his} thigh from the hip almost to the knee. {A} "
     "pulled {A_his} own belt tight round the top of the leg and kept a knee on it in the truck the whole way back, "
     "because every time it slipped the blood came out in spurts. {Medic} worked on {B} for two hours on the mess "
     "table, picking out glass and closing it with forty stitches, and {B} is grey and shivering under three "
     "blankets now. We came home with nothing, so supper was half a bowl each, and the quartermaster says it will "
     "stay that way for three days. {A} still has {B}'s blood dried up to the elbows and won't go to the washroom "
     "until {B} wakes up. I kept sending people in when we were already short, and {B} paid for it."),
    ("S", "loss", "THE BULLET IN {A}'S SHOULDER",
     "The Wolves beat us at Capitol Hill today, and {A} came home with a bullet in {A_his} shoulder. It went in "
     "under the collarbone and stayed there, and {B} carried {A} on {B_his} back from the market to the boats "
     "because {A} could not lift the arm or stop shaking. {Medic} cut for the bullet by lamplight in the sick house "
     "while {B} and I held {A} down, and it took three tries with the tongs because it was lodged against the bone. "
     "{A} bit clean through the leather strap we gave {A_him}. If the wound goes bad, {medic} says, the arm will "
     "have to come off, and we have nothing left to keep a wound clean. We came home with nothing for the stores "
     "either, so tonight the Elders cut the fish ration to one piece a day. I will sit with {A} tonight and pray, "
     "and at first light I will lead us out again."),
    ("*", "loss", "A RING FROM THE DONUT SHOP",
     "We lost at Capitol Hill today, and the only thing that came home with us was a wedding ring. {A} found it in "
     "the open till of the donut shop on the way in and put it in {A_his} pocket without thinking. Later in the "
     "fight an arrow went through {B}'s left hand between the bones, and on the walk back {A} snapped the shaft and "
     "pulled it out so that {B} could hold on in the truck. {Medic} says the hand will work again, but two of the "
     "fingers may never close properly. Tonight {A} put the ring on the table in front of {cook} and asked what it "
     "would trade for, and the answer was a sack of meal, if the traders are feeling kind. {B} watched the ring go "
     "round the table and kept flexing the bandaged hand underneath it. A ring and a ruined hand is all I brought "
     "home today."),
    ("W", "", "THE RADIO IN THE THIRTEENTH CAR",
     "{A} took a working radio out of a parked car on Olive Street on the way to the raid at Capitol Hill, and it's "
     "the only radio we have that picks up anything. {A_He} had been tapping on the window of every car we passed, "
     "because people used to leave things in their cars. In the twelfth one somebody had died at the wheel years "
     "ago, with both hands still on it, and {B} told {A} to leave that car alone. {A} did, and pried the radio out "
     "of the dashboard of the next car instead. The sergeant put it at the north post, and tonight half the post sat "
     "round it listening to a man reading out numbers in a language nobody knew. {A} keeps saying {A_he} should have "
     "checked the twelfth car for a wallet or a name, so that somebody could be told. I told {A} there is nobody "
     "left to tell, and I'm not sure I believe that."),
]

MAPRAID["Convention Center"] = [
    ("W", "win", "STAFF BADGE ON THE DOG",
     "We won at the Convention Center today and brought home two crates of rifle rounds, a sack of rice and a box of "
     "dog food in tins, which the handler nearly cried over. {A} took a graze along the ribs that bled through two "
     "shirts, and {B} spent the ride home pressing a wad of old registration forms on it because they were the "
     "cleanest thing in the truck. Somebody pinned one of the old name badges from the registration desks on the "
     "handler's best dog, and it says STAFF. The dog won't let anyone take it off, so for now it outranks the "
     "quartermaster, and the sergeant salutes it at the gate. The rice is eight days, and the rounds mean I can put "
     "two more people on the wall posts."),
    ("S", "win", "NAILS FOR THE DRYING SHEDS",
     "We won at the Convention Center today and came home with two boxes of nails, three hammers and a sack of "
     "flour. The drying sheds on the north shore have been losing boards for a month, and the fishermen have been "
     "tying them up with net cord because there wasn't a nail left on the island. {A} spent the whole ride home "
     "sorting the nails by length into tins and wouldn't let anyone else touch them. {B} took a knife cut across the "
     "palm during the raid and held the hand up all the way home so it would bleed less. Tomorrow the fishermen "
     "start on the sheds, and I want to be there to hand them the nails."),
    ("*", "win", "PEACHES BEHIND THE FOURTH SHUTTER",
     "We won at the Convention Center today, and after the drop was loaded {A} and {B} lifted the food court "
     "shutters one at a time to see what was left. Behind the fourth was a whole counter of sealed cans, sixty-two "
     "of them: peaches, corn, beans and more peaches. {B} read the labels out like a menu while {A} stacked them in "
     "an empty crate. They opened one tin of peaches right there and ate it with their fingers, and {A} got syrup up "
     "to the wrist. Tonight everybody at {camp} had peaches after supper, and {cook} saved the syrup for the "
     "porridge. With the drop and the cans together we have twelve days of food, which is the most we've had since "
     "we got here."),
    ("W", "loss", "A KNIFE IN THE SIDE",
     "We lost at the Convention Center today, and {A} came home with a knife wound in {A_his} side, deep enough that "
     "{medic} could see the gut moving through it. {A} was stabbed near the green room and kept going for another "
     "minute before {A_he} noticed the blood filling {A_his} boot. {B} packed the wound with {B_his} own shirt and "
     "held it shut all the way home in the truck. {Medic} washed it out with the last of the boiled water and closed "
     "it in two layers, and says that if the gut was nicked, {A} will be dead within three days and nothing here can "
     "stop it. We came home without a single crate, and the quartermaster has cut supper to a bowl of thin oats. "
     "Isaac came down to the east stand himself to tell us he expected better, and he's right. I'll have us back out "
     "the day after tomorrow, whatever {medic} says about who is fit."),
    ("S", "loss", "THE BULLET IN {B}'S ARM",
     "The Wolves beat us at the Convention Center today, and {B} came home with a bullet hole through the upper arm. "
     "The round chipped the bone on the way through, and by the time we reached the planters {B} could not lift the "
     "arm or close the hand. {A} carried {B}'s bow and pack as well as {A_his} own, so that {B} could hold the arm "
     "against {B_his} chest. {Medic} picked three splinters of bone out of the wound tonight and bound the arm to "
     "{B_his} body. {B} keeps apologising to everyone, because {B_he} had stopped to read the faded plate on the red "
     "wall just before the shot. We came home with nothing, and the stores are down to dried kelp. I told {B} that "
     "the Light does not blame a person for reading, and I said a prayer for the arm."),
    ("*", "loss", "{A}'S EYELID",
     "We lost at the Convention Center today, and {A} nearly lost an eye. A blade split {A_his} left eyelid in two "
     "and cut a line through the eyebrow down to the bone, and the blood filled the eye so fast that {A} thought it "
     "was gone. {B} walked {A} out through the long hall with the yellow hanging signs, holding {A_his} hand on the "
     "wound and telling {A_him} where every step was. Tonight {medic} washed the eye, found it whole under the "
     "blood, and stitched the lid back together with seven tiny stitches. {A} has to keep it shut and covered for "
     "ten days. We came home with nothing, and I had promised the kids meat this week."),
    ("S", "", "A RING OF VINES FOR THE PRAYER HOUSE",
     "{B} wove a ring of vines for the prayer house today from the roof garden under the cracked dome at the "
     "Convention Center. The planters up there have run wild, and the vines are long and soft enough to bend. {A} "
     "kept watch at the top of the stairs while {B} worked and twice told {B} to hurry, because we had a long way to "
     "go to reach the boats. {B} finished it on the boat home, with the ring in {B_his} lap and green stains up to "
     "{B_his} knuckles. Tonight it hangs on the ledge by the window in the prayer house, and the Elder who leads the "
     "evening prayer touched it before beginning. {B} had to look at the floor so nobody would see {B_his} face. I'm "
     "glad we stopped for it, even though it made us late home."),
]

MAPRAID["Overpass"] = [
    ("W", "win", "THE SERGEANT'S RADIO",
     "We won at the Overpass and came home with food for five days and a crate of parts from the radio tower garage: "
     "two spools of copper wire, a box of valves and a handset with the cord still on. The sergeant's radio has been "
     "dead for a week, and by midnight {B} had it working again on the bench in the east stand, while {A} held the "
     "lamp and told {B} what {B_he} {B_was} doing wrong. The first voice we heard was the north gate post asking for "
     "a time check, and the whole room cheered as if it were music. Isaac sent down a bottle for the two of them, "
     "and I let them drink all of it."),
    ("S", "win", "THE PAINTED WHISTLE",
     "We won at the Overpass today, and the boats came home loaded with nets, rope and three sacks of grain. While "
     "the crates went down to the boats, {A} knelt at the concrete pillar with the painted whistle and prayed, "
     "because our people painted it there years ago, before the Wolves took the road. {A} scraped the moss off the "
     "paint with {A_his} knife until the whole whistle showed again. At supper an Elder asked {A} to tell the hall "
     "about it, and {A} did, slowly, with {A_his} hands shaking. The grain will feed us for a week. I let {A} kneel "
     "there when we should have been loading, and I would let {A_him} do it again."),
    ("*", "win", "THE WRONG GLASSES",
     "We won at the Overpass and came home with two crates of tinned meat and a sack of sugar. In the underpass {A} "
     "took a pair of reading glasses off the dashboard of a car for {B}, who squints at every ration list. They are "
     "the wrong strength, and {B} wears them anyway and read every label in the store room twice tonight. Two crates "
     "of meat will feed us for five days."),
    ("W", "loss", "A BARBED ARROW",
     "We lost at the Overpass today, and {A} came home with a Scar arrow in {A_his} calf. It was a barbed one, so it "
     "couldn't be pulled back out, and {B} carried {A} over the corral fence at the west end on {B_his} shoulders "
     "with the shaft still sticking out of the leg. {Medic} had to cut along the shaft to free the barbs, and the "
     "cut is as long as my hand and deep enough to show the bone at the bottom of it. {A} passed out halfway "
     "through, which was a mercy for everyone holding {A_him} down. The quartermaster says we are eleven days short "
     "on food now. That number is mine to fix, and I'm fucking tired of writing it down."),
    ("S", "loss", "THROUGH THE PROPHET'S MARKS",
     "The Wolves beat us at the Overpass today, and a bullet broke {B}'s jaw. It went in through the left cheek, "
     "right through the Prophet's marks, came out under the ear and took three teeth with it. {A} packed the wound "
     "with cloth and held {B}'s head in {A_his} lap the whole way back across the water so {B} would not choke on "
     "the blood. {Medic} has tied the jaw shut with wire from the boat sheds, and {A} has been feeding {B} fish "
     "broth through a hollow reed. We came home with nothing for the stores, and they are down to six days. Tomorrow "
     "the boats go out again, and I will be in the first one."),
    ("*", "loss", "FOUR TEETH IN A HANDKERCHIEF",
     "We lost at the Overpass, and {A} came home with four front teeth gone and {A_his} upper lip split through to "
     "the gum. {B} picked the teeth up off the road and carried them home in a handkerchief, which made {A} laugh "
     "until the lip tore open again and {medic} had to restitch it. We brought back nothing, so tomorrow's bowls "
     "will be half full. I keep telling the crew we were close today, and I don't believe it myself."),
    ("W", "", "NINE STALLS BEFORE THE FIRST BEND",
     "{A} taught {B} to drive the truck today on the road out to the Overpass, because the sergeant says we have too "
     "few drivers. {B} stalled it nine times before the first bend and once more at the FOB gate in front of the "
     "whole yard, and {A} counted every one out loud. On the road home after the raid {B} drove the whole way "
     "without a single stall, with {A} asleep against the door. The sergeant watched {B} park it and said it would "
     "do. We need more drivers than we have, so {B} drives again tomorrow whether {B_he} like{B_s} it or not."),
]

MAPRAID["Chase"] = [
    ("W", "win", "FUEL FOR THE GENERATOR",
     "We won at the Chase today, and after the Scars ran out of people to send, {A} and {B} siphoned the fuel out of "
     "the cars on the garage roof. Between the drop and the cars we came home with nine cans of fuel, a crate of "
     "tinned soup and a box of shotgun shells. The generator under the east stand has been off for eleven days, so "
     "the infirmary has been working by lamplight. Tonight it's running, and {medic} is boiling instruments properly "
     "for the first time this month. {A} swallowed a mouthful of fuel getting the first siphon going and threw up "
     "twice on the ride home, and {B} laughed the whole way. Nine cans is three weeks if we only run it for the "
     "infirmary, and that's how we're going to run it."),
    ("S", "win", "THE NAMES ON THE PADLOCKS",
     "We won at the Chase today and brought home a sack of salt and two crates of dried fish, enough to keep the "
     "drying sheds busy for a week. On the walk back along the harbour railing, {B} stopped at the padlocks that "
     "hang there by the thousand, each with two names scratched into it from the old world. {B} read the names out "
     "loud, one lock after another, until {A} took {B_his} arm and walked {B_him} on, because we had to reach the "
     "boats before dark. Tonight at evening prayer {B} asked the Elder whether the people on those locks are with "
     "Her Light now. The Elder said only the Prophet's people walk in Her Light, and {B} left the hall early. I "
     "don't know what I believe about the names, and I'm not going to say so in the hall."),
    ("*", "win", "A NET FROM THE PIER",
     "We won at the Chase today and came home with two crates of tinned meat, a sack of salt and a fishing net with "
     "hardly a tear in it, which {A} found under the deck of a launch at the pier. {B} carried the net home over "
     "{B_his} shoulders and wouldn't hand it to anyone until {cook} had seen it. {Cook} wants to set it off the old "
     "jetty at first light, and I'm going too, because I want to see what comes up."),
    ("W", "loss", "TWO FLIGHTS DOWN THE STAIRWELL",
     "We lost at the Chase today, and {B} fell two flights in the burnt stairwell of the garage. The banister came "
     "away in {B_his} hand, and {B} landed on {B_his} outstretched arm, which snapped above the wrist with the bone "
     "through the skin, and {B_his} teeth went through {B_his} lower lip. {A} had to drop the bag {A_he} {A_was} "
     "carrying to get {B} up the stairs. {Medic} pulled the bone back in with the sergeant leaning on {B}'s "
     "shoulders, and the scream reached the posts on the north wall. We have two days of food left and one more "
     "person who can't fight. I keep hearing that scream, and I'm the one who sent us up that side of the garage."),
    ("S", "loss", "GLASS IN THE SUNKEN STREET",
     "The Wolves beat us at the Chase today, and {A} came home with both feet cut open. {A} waded the knee-deep "
     "water of the sunken street to reach the boats, and under the water the street was full of broken glass, so "
     "nearly every step went into it. {B} carried {A} the last part on {B_his} back, and by the time we reached the "
     "shore the water behind them had turned pink. {Medic} pulled eleven pieces of glass out of the soles tonight, "
     "one of them as long as a finger, and says the dirty water is the real danger now, because a wound from that "
     "street goes bad within days. We came home with nothing to clean it with. {A} keeps asking to walk, and I keep "
     "saying no. I am praying for those feet, and tomorrow I am going back out for something to wash them with."),
    ("S", "loss", "THE SHIP ON THE POSTCARD",
     "The Wolves beat us at the Chase today, and {B} came home with a cut across {B_his} back from the shoulder to "
     "the hip. A Wolf's knife caught {B} in the gift shop, and {A} pulled {B} out through the stock room by the "
     "collar. {Medic} needed two lamps and most of the evening to close it, and {B} lay face down on the table and "
     "bit on a rolled cloth through all of it. The whole time, {B} had a postcard of a sailing ship in {B_his} fist, "
     "picked up off the gift shop floor just before the knife came. We came home with nothing for the stores, so "
     "tomorrow's ration is kelp and one cup of broth. {B} asked me to dry the postcard on the shelf by the stove, "
     "and I did, and now I have to explain to the Elders why I'm keeping a picture from the old world."),
    ("*", "", "A BOX OF PENS",
     "{A} came back from the Chase today with a box of forty pens from the ticket kiosk by the terminal doors, and "
     "I'm writing this page with one of them. My last pencil was down to a stub I could barely hold. {A} also pulled "
     "a ticket from the machine in the kiosk, a long strip with a number on it, and showed it round at supper as if "
     "it would take {A_him} somewhere. {B} wanted a pen for every kid at {camp}, and {cook} wanted them all kept for "
     "the stores lists, and by the end of supper the kids had ten and the stores had the rest. I got one too, and "
     "I'm not giving it back."),
]

MAPRAID["Supermarket"] = [
    ("W", "win", "NINE DAYS OF FOOD",
     "We won at the Supermarket today, and the trucks came back to the FOB loaded with tinned meat, two crates of "
     "bottled water and a box of batteries for the radios. The quartermaster made us unload it all in the yard and "
     "wrote down every tin, and the count came to nine days of food for the whole crew. {B} went down early with a "
     "bullet graze across the scalp that bled all over {B_his} face and looked much worse than it was, and {B_he} "
     "spent the evening letting the kids touch the stitches for a bite of tinned meat each. {A} carried {B}'s share "
     "of the crates as well as {A_his} own and fell asleep at the table. Nine days. I'll take nine days and be "
     "grateful."),
    ("S", "win", "ELEVEN SACKS OF SALT",
     "We won at the Supermarket today and carried home what the village needed more than food: eleven sacks of salt "
     "from the stockroom behind the swinging doors. Without salt the fishermen cannot cure the catch, and for days "
     "now half of every catch has rotted on the racks before we could eat it. {A} and {B} carried the sacks to the "
     "carts between them, and {A} did it with a Wolf's knife cut along the ribs from earlier in the fight. Tonight "
     "{medic} stitched that cut, and {A} fell asleep on the bench before the last stitch. The fishermen came to the "
     "store after prayer just to look at the sacks. I thank Her Light for the salt, and for {A}, who should not have "
     "been carrying anything with that wound."),
    ("*", "win", "THE PHARMACY BEHIND THE STEEL PLATE",
     "We won at the Supermarket today and opened the pharmacy counter at the back, which nobody had touched in years "
     "because of the steel plate bolted over its door. {A} worked the plate loose with a bar while {B} held the "
     "lamp, and the hinges screamed so loudly that we all stopped breathing for a second. Behind it were shelves of "
     "white bottles still in order: antibiotics, painkillers and a box of clean syringes. {Medic} cried when we "
     "unpacked them on the infirmary table, and then counted every pill twice and locked them away. Two of our sick "
     "have been waiting a week for antibiotics, and they had their first doses tonight. If we had found that door a "
     "week ago, I wouldn't have spent seven nights listening to them cough."),
    ("W", "loss", "A BULLET THROUGH {A}'S HIP",
     "The Scars beat us at the Supermarket today, and {A} came home with a bullet hole through {A_his} hip that "
     "{medic} spent four hours on. {A} went down in the cold aisle between the dead freezers, and {B} pulled {A_him} "
     "behind a freezer by the straps of {A_his} vest and kept {B_his} fist pressed into the hole until we could "
     "carry {A_him} out. The bullet went in at the back of the hip and came out at the front, a hand's width from "
     "the big vessel in the groin, and took a piece of bone with it. {A} lost so much blood in the truck that "
     "{A_his} lips went grey, and tonight {B} gave a pint of {B_his} own blood through {medic}'s tube. We brought "
     "home nothing. We have to go back out tomorrow, and I don't know who I'll send."),
    ("S", "loss", "THE IRON STAIRS",
     "We lost at the Supermarket today, and both {A} and {B} came home hurt. {A} went down on the iron stairs to the "
     "manager's office and fell the whole flight onto the shop floor, and {A_his} right wrist broke so badly that "
     "the hand hung at an angle. {B} took a Wolf blade in the shoulder getting to {A_him}, deep enough that {medic} "
     "could put two fingers in it. Tonight {medic} pulled the wrist straight while {A} prayed aloud through the "
     "pain, and then sewed {B}'s shoulder in two layers. The store has four days of dried fish left. I asked the "
     "Elders for one more chance tomorrow, and they gave it to me."),
    ("*", "loss", "NOBODY MADE A MISTAKE",
     "We lost at the Supermarket today, and I still can't find a single mistake anyone made. {A} went down in the "
     "car park with a hook blade through the back of {A_his} calf, and the hook tore the muscle half off the bone "
     "when {A} pulled free. {B} cut {A_his} boot off to get at it, packed the wound with every cloth in {B_his} bag "
     "and carried {A_him} back, so {A} came home with one boot. {Medic} sewed the muscle back into place tonight "
     "with {B} holding the lamp, and says {A} won't put weight on that leg for three weeks. At supper {A}, {B} and I "
     "went over every step of the day and found nothing we should have done differently. That is worse than finding "
     "a mistake, because I don't know what to change for tomorrow."),
    ("W", "", "A VOICE ON THE RADIO",
     "{B} picked up a stranger's voice on the radio at the Supermarket today, reading out a list of watch shifts, "
     "and we sat in the trucks afterwards and listened to it for half an hour. We were waiting to pull out, and {B} "
     "had jammed the aerial into the cart corral by the entrance to get some height, mostly to pass the time. The "
     "voice was calm and tired and read names and hours, nothing else, and then it went off. {A} wrote the band on "
     "the back of {A_his} hand so it couldn't get lost. Nobody at the FOB has heard another camp on that radio since "
     "we got here. I'll tell Isaac tomorrow, and if he says it's nothing, I'll ask him to let {B} keep listening "
     "anyway."),
]

MAPRAID["Financial Plaza"] = [
    ("W", "win", "BOOTS FROM THE SECURITY DESK",
     "We won at the Financial Plaza today, and behind the security desk in the front hall {A} found a locker of "
     "guards' boots, twelve pairs, still laced together in their boxes. Half our people have been patching their "
     "soles with tyre rubber, and last week the sergeant sent two of the patrol out with their toes showing. The "
     "drop was a crate of rifle rounds and a sack of rice. {A} sat in the security chair while {B} handed the boxes "
     "out of the locker, and announced that {A_he} {A_was} keeping the chair. {B} found a pair that fit on the third "
     "try and wore them home. Twelve pairs isn't enough for everyone, so tonight I have to decide who gets them, and "
     "somebody is going to hate me for it."),
    ("S", "win", "CANVAS FROM THE COFFEE CART",
     "We won at the Financial Plaza today, and {B} came home with the striped umbrella from the coffee cart rolled "
     "up under one arm. The canvas is thick and still whole, and the fishermen say it will patch the sail of the "
     "second boat, which has been tearing a little more every time it goes out. The drop was two sacks of grain and "
     "a crate of lamp oil. {A} cut {A_his} hand on the umbrella's metal ribs taking it apart and bled all over the "
     "stripes, and {B} told {A} it was a sacrifice for the boat. Tonight the fishermen spread the canvas out on the "
     "floor of the prayer house to measure it. We will have two working boats by the end of the week, and two boats "
     "means twice the fish."),
    ("*", "win", "PAPER FOR THE LESSONS",
     "We won at the Financial Plaza today, and on the executive floor {A} found three boxes of printer paper and a "
     "drawer of pencils still in their packets. The kids at {camp} have been doing their sums in the dirt with "
     "sticks, and tonight every one of them has paper and a pencil, and {B} has been sharpening pencils all evening. "
     "The drop was beans and flour for eight days. I'd have carried that paper home even if we had lost."),
    ("W", "loss", "THE DROP AT THE EXCHANGE",
     "We lost at the Financial Plaza today, and {B} came home with {B_his} knee knocked out of its socket. {B} "
     "jumped off the loading dock behind the exchange without looking, and the drop was nine feet onto concrete. The "
     "knee bent sideways, and {A} had to drag {B} through the drain to the trucks by the collar of {B_his} coat. "
     "Tonight {medic} put the knee back in with the sergeant and me holding {B} down, and the sound it made sent "
     "half the infirmary out into the yard. Afterwards {medic} told {B} that the knee will never be what it was. We "
     "came home with nothing, and {B} won't walk without help until the knee heals. Damn it, we needed that drop."),
    ("S", "loss", "THE WIRE ACROSS THE STAIR",
     "The Wolves beat us at the Financial Plaza today, and {A} broke {A_his} wrist and three ribs falling down the "
     "fire stairs. A wire had been strung across one of the treads in the dark, and {A} went down a whole flight "
     "onto the landing below. {B} got {A} down the rest of the stairs with {A_his} good arm over {B_his} neck, and "
     "{A} coughed up blood twice on the way to the boats. {Medic} set the wrist tonight and bound the ribs, and says "
     "the blood came from a bitten tongue and not from the lungs, praise the Light. We came home with nothing for "
     "the stores, and the children had kelp broth for supper. I sat with {A} until the prayers were over, and "
     "tomorrow I'll take {A_his} place in the boat."),
    ("*", "loss", "{B}'S JAW",
     "We lost at the Financial Plaza today, and {B} came home with a broken jaw. A club caught {B} across the face "
     "in the arcade and broke the jaw on the left side, so the teeth no longer meet. {Medic} wired them shut tonight "
     "with fence wire boiled in a pot, and {B} will live on broth until the jaw knits, if we have broth. We brought "
     "home nothing, and {A} sat beside {B} all evening and did the talking for both of them."),
    ("S", "", "TALLY MARKS IN THE TUNNEL",
     "{A} led us down the fire stairs into the old tunnel under the Financial Plaza today, because it comes up two "
     "blocks away and keeps us off the open street. At the bottom the tunnel is brick, with black water on the floor "
     "and a smell of river and rust. On the wall near the stairs somebody long ago scratched rows of tally marks, "
     "hundreds of them, and beside them a drawing of a hanged figure. {B} stopped and said a prayer for whoever had "
     "counted those days, and {A} waited for {B} to finish, though we were already late. Nobody saw us on the way in "
     "or on the way out. I'd rather not go through that tunnel again, but it kept us hidden, and I'll use it again "
     "if I have to."),
]
