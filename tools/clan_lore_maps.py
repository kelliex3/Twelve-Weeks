"""Clan lore: map texts for Twelve Weeks (journal v2).

MAPS[display name] = {
    "art": "" or "the",          # article for {map} / {Map}
    "sites": [...],              # concrete spots, lower case, with article, usable after in / at / by
    "raid": [(scope, req, HEADLINE, body), ...],   # people A, B; {site} {site2} {k} {dn}; req win / loss
    "found": {"inf": [...], "turned": [...], "old": [...], "enemy": [...], "fall": [...]},
}                                # found rows: A dead, B finds A at a real spot of the map
POOLS = generic raid pools (raid.win, raid.loss, raid.big, raid.downs, raid.first).

Rows are (scope, req, HEADLINE, body). Scope "*" any faction, "W" WLF only, "S" Seraphite only.
ASCII punctuation only. Placeholders as in re/clan-lore-1208/SPEC.md.
"""

MAPS = {}

MAPS["Forest"] = {
    "art": "the",
    "sites": [
        "the hunting blind above the deer trail",
        "the fallen fir across the creek",
        "the mossy culvert under the logging road",
        "the burned cabin with the standing chimney",
        "the ranger station's gutted porch",
        "the rusted logging truck sunk in the ferns",
        "the fire lookout's third landing",
        "the creek ford where the planks washed out",
        "the trapper's lean-to under the root wall",
        "the ring of blackened stones at the old campsite",
        "the picnic shelter with the carved tables",
        "the hollow cedar by the stump field",
        "the gravel turnout with the dead payphone",
        "the cattle gate at the end of the logging road",
    ],
    "raid": [
        ("*", "win", "A FULL CART",
         "We won in the Forest today and brought home a full cart: a sack of flour, eleven tins of fish, two packs of "
         "matchboxes and a coil of wire for the snares. {A} went through most of the fight with an arrowhead stuck in "
         "{A_his} calf, because {A_he} would not stop to have it pulled, and {B} cut it out on the tailgate on the way "
         "home while {A} bit down on a glove. Tonight {A} is limping around {camp} showing everyone the arrowhead. "
         "Eleven tins isn't much for all of us, but it's the first full cart in a week, so I'm letting them be proud."),
        ("*", "win", "CRATES OVER THE FALLEN FIR",
         "We took the supplies in the Forest today, and the hardest part was getting them home across the creek. The "
         "trucks were on the far side, so {A} tied a rope round {A_his} waist and crossed the fallen fir first, testing "
         "every step, then tied the rope to a stump so the rest of us had something to hold. We carried six crates over "
         "that trunk one at a time: tins, dried beans and a box of bandages. {B} had been sure all day that the fir "
         "would roll, and when the last crate was over, {B_he} sat down in the mud and laughed until {B_he} cried. Six "
         "crates means full bowls for a week, and I'm not going to pretend I wasn't scared on that trunk too."),
        ("*", "win", "A GOOD DAY AT THE BURNED CABIN",
         "We beat the {enemy} in the Forest today, and {k} of the ones we put down were mine. We came home with three "
         "boxes of medicine, a sack of salt and a crate of tins. {A} and {B} smelled of smoke all evening, because a "
         "firebomb broke near the burned cabin and they had to run through the burning ferns, and {A} lost both eyebrows "
         "and most of the hair on one arm. {B} kept sniffing {A}'s sleeve at supper and laughing, and {A} let {B_him}. I "
         "put {k} people down today so that we could have salt and medicine, and I'm trying not to count them again "
         "tonight."),
        ("*", "loss", "A HAND THAT WILL NOT CLOSE",
         "We lost in the Forest today and came home with nothing. {A} took a blade across the back of {A_his} hand near "
         "the mossy culvert, deep enough to cut two of the tendons, and now {A_his} last two fingers curl into the palm "
         "and will not straighten. {B} wrapped the hand in {B_his} own shirt and held it above {A}'s head all the way "
         "back to the trucks to slow the bleeding. {Medic} sewed the tendons back together with fishing line tonight and "
         "says {A} may never close that hand properly again. {A} spent the evening at the mess table practising with a "
         "spoon, dropping it and picking it up. We need medicine before we need food now, so tomorrow's raid has to "
         "bring it home first."),
        ("*", "loss", "THE RANGER STATION PORCH",
         "We lost in the Forest today, and {A} nearly lost {A_his} foot. {A_He} went through the rotten boards of the "
         "ranger station's porch, and a broken board went up through the side of {A_his} boot and out above the ankle. "
         "{B} sawed the board off on both sides with a knife so we could carry {A} with the wood still in the wound, "
         "because pulling it out there might have opened the vein. Tonight {medic} drew it out on the mess table and "
         "found splinters as long as a finger inside, and {A} screamed through every one of them. {Medic} says the foot "
         "stays on if the wound stays clean, and after tonight we have no clean dressings left. That's on me, because I "
         "kept us out there until we had nobody left to send."),
        ("*", "loss", "BAREFOOT FROM THE FORD",
         "We lost in the Forest today, and {A} took a knife into the side just above the hip. {B} walked the whole way "
         "back holding a rag against the wound with one hand and {A_his} arm over {B_his} shoulder with the other, and "
         "at the creek ford {B} lost a boot in the current and didn't stop to look for it. That left {B} walking the "
         "last two miles barefoot over the stones of the logging road, and tonight the sole of {B_his} foot is cut so "
         "badly that {B_he} can't stand on it. {Medic} says the knife missed {A}'s gut by a finger. That's two people "
         "off the duty list for a week and nothing in the stores, and I picked the ford because it was quicker."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BELOW THE HUNTING BLIND",
             "We found {A} today below the hunting blind in the Forest, where the deer trail drops into the ferns. The top "
             "rung of the ladder was snapped, so {A} had climbed toward the blind to wait for the Runners to move on and "
             "fallen back down among them. There was not much left of {A}, and what there was had held together only because "
             "{A_his} coat was buttoned to the neck. {B} knew {B_his} {A_rel} by {A_item} lying a yard from the body, and "
             "picked it up and wiped it on {B_his} trousers over and over all the way home. Last week I told {A} that the "
             "blind was the safest place to wait in the Forest, and I never once climbed that ladder to check it."),
            ("*", "Anokid", "DRAG MARKS FROM THE TRUCK",
             "We found {A} this afternoon in the Forest, forty paces into the trees behind the rusted logging truck. The cab "
             "door was open and the seat was dark with blood, so {A} had been hiding in the cab when a Stalker pulled "
             "{A_him} out, and the torn moss showed that {A} fought it the whole forty paces. {B} found {A} face down and "
             "rolled {A_him} over with both hands before I could stop {B_him}. Most of {A_his} face was gone. {B} was sick "
             "in the ferns, wiped {B_his} mouth on {B_his} sleeve, and then helped me wrap {A} in my coat without being "
             "asked. Tonight {B} gave {B_his} supper to the kids and went straight to bed. I'm keeping {B} at {camp} "
             "tomorrow, and I'll stand {B_his} watch myself."),
            ("*", "Anokid", "PINK WATER AT THE FORD",
             "We found {A} this morning in the creek in the Forest, caught against the root wall below the ford. {B} saw the "
             "water at the ford running pink and waded upstream until {B_he} reached {A}. The infected had caught {A} on the "
             "bank and torn open {A_his} throat and both arms, and the creek had carried {A} down. {B} would not let me help "
             "lift {A}, so I carried {B_his} pack. I'm the one who told {A} the ford was the safest way home."),
        ],
        "turned": [
            ("*", "Anokid", "THE TRAPPER'S LEAN-TO",
             "{B} put {A} down this afternoon in the trapper's lean-to under the root wall in the Forest, because {A} had "
             "turned. We heard wet, fast breathing inside, and {B} told me to stay back and went up to it alone with the "
             "hatchet raised. {A} was crouched in the corner in {A_his} own jacket, with a bite in the side of {A_his} neck "
             "and the veins black up to the jaw. When {B} said {A_his} name, {A} turned toward the sound, and {B} swears "
             "there was still a person behind {A_his} eyes for a second. Then {A} came at {B_him}, and {B} did it with one "
             "blow. Afterwards {B} dropped the hatchet in the moss and walked away from it, and I went back for it later. I "
             "stood ten feet behind the whole time and didn't help, and I'm not sure that was for {B}'s sake rather than "
             "mine."),
            ("*", "Anokid", "THE SCARF IN THE STUMP FIELD",
             "We found {A} in the stump field in the Forest this morning, already turned. {B} knew {A_him} by {A_his} scarf, "
             "because the face had gone grey and swollen. When {B_he} called {A}'s name once, loudly, the Runner only "
             "screamed and ran at us, and {B} put it down before I had my hatchet up. It took {B} three tries afterwards to "
             "pick up {A_item}, because {B_his} hands would not close. I should have been quicker."),
        ],
        "old": [
            ("*", "Anokid", "INSIDE THE HOLLOW CEDAR",
             "We found {A} today inside the hollow cedar by the stump field in the Forest, too far gone to bring home. {A} "
             "must have crawled in there to hide, because the opening faces away from the logging road and nobody passing "
             "would see it. The cordyceps had grown out of {A_his} mouth and ears into the wood, and when {B} stepped up to "
             "the opening, a cloud of spores came out of the trunk. {B} pulled {B_his} shirt over {B_his} face, backed away "
             "and was sick among the stumps. We left {A} sitting there, because nobody could cut {A} out of that tree "
             "without breathing it in. Before we went, {B} carved {A}'s name into the bark of the next tree with {B_his} "
             "knife, and I kept the road while {B} took as long as {B_he} needed. I walked past that cedar on the first day "
             "of looking and didn't check inside, because I thought nobody could fit in there."),
            ("*", "Anokid", "TOP OF THE FIRE LOOKOUT",
             "We found {A} today at the top of the fire lookout in the Forest, and the cordyceps had already taken {A_him}. "
             "There was blood on the rail all the way up from the bottom, so {A} was already bitten when {A_he} started to "
             "climb. {A_He} had tied {A_his} belt tight above the bite on {A_his} arm and sat down at the very top, so that "
             "if {A_he} turned, {A} would be as far from all of us as {A_he} could get. White threads had grown from {A_his} "
             "body across the floor and down the stairs as far as the third landing. {B} stood on that landing with a wet "
             "cloth over {B_his} mouth and talked to {A} for a while, about the dog and the soup and nothing much, until I "
             "said we had to go. {A} climbed fifty feet of stairs with a bite so that none of us would have to do what {B} "
             "would have had to do. I keep thinking {A} should have come home and let us decide."),
        ],
        "enemy": [
            ("W", "Anokid", "HUNG FROM THE FIR",
             "We found {A} this morning in the Forest, hanging from the lowest branch of a fir beside the logging road. The "
             "Scars had cut {A_him} open from the breastbone to the belt, and they had pushed one of their bone whistles "
             "into {A_his} mouth so that we would know who did it. {A_His} boots were gone and the soles of {A_his} feet "
             "were cut to pieces, so they had made {A_him} walk there barefoot. {B} climbed the fir with a knife in {B_his} "
             "teeth and cut the rope, and I stood underneath and caught {A} so that {A} would not hit the ground. Afterwards "
             "{B} kept the whistle instead of throwing it into the ferns, because Isaac would want to see it, and Isaac has "
             "it now. The rope they used was WLF rope, new, the kind the QM hands out to our own patrols. I want to know "
             "which patrol came home without its rope, and I want the sergeant to ask before I do."),
            ("W", "Anokid", "THREE ARROWS IN THE CREEK",
             "We found {A} in the creek at the Forest this afternoon with three Scar arrows in {A_his} back. {A_His} hands "
             "were tied with strips of cedar bark, so the Scars had caught {A_him} alive at the ford and shot {A_him} "
             "afterwards, from behind. {B} pulled the arrows out before we lifted {A} and carried them home in {B_his} fist "
             "to lay on the sergeant's table. That ford is two hours from our gate, so I've doubled the east post tonight "
             "and I'm taking the first watch."),
            ("S", "Anokid", "THE CATTLE GATE",
             "We found {A} this morning at the cattle gate at the end of the logging road in the Forest, hung from the "
             "crossbar by the wrists. The Wolves had caught {A_him} there, and their dogs had torn both of {A_his} legs open "
             "below the knee, so {A} could not have run even if the cord had broken. {B} cut {A_him} down with {B_his} fish "
             "knife while I watched the road, and held {A_his} head off the gravel with one arm the whole time. {B_He} began "
             "the Prophet's words for the dead, but a rifle shot came from somewhere down the road before {B_he} could "
             "finish, and I made {B_him} stop and take {A}'s legs while I took the shoulders. We carried {A} out between us "
             "at a run. The Elders say the Wolves hang our dead at gates so that we will stop and grieve where they can see "
             "us, and today they nearly had two more of us. I cut that prayer short to save us, and {B} has not forgiven me "
             "for it, and I am not sure {B_he} should."),
            ("S", "Anokid", "AT THE DEAD PAYPHONE",
             "We found {A} this morning at the gravel turnout in the Forest, lying beside the dead payphone with one rifle "
             "shot behind the ear. Both of {A_his} knees were cut open on the gravel, so the Wolves had made {A_him} kneel "
             "first, and someone had pinned a Wolf patch to {A_his} collar afterwards. {A} was still holding {A_item} in a "
             "closed fist. {B} could not bear to break the fingers, so {B_he} opened them one at a time and said a line of "
             "the Prophet's teaching over each one, and it took most of an hour while I watched the road. I tore the patch "
             "off and threw it in the ditch. {B} climbed down and picked it up again to show the Elders, and {B_he} {B_was} "
             "right and I was not."),
        ],
        "fall": [
            ("*", "Anokid", "THE PLANKS AT THE FORD",
             "We found {A} this morning at the creek ford in the Forest, drowned in water no deeper than my knee. The planks "
             "across the ford had broken under {A_him}, and a slab of them had come down on {A_his} leg and pinned {A_him} "
             "face down in the shallows. The leg was broken below the knee, so {A} could not pull free, and the mud around "
             "{A_his} hands showed how long {A_he} had tried. {B} lifted the slab off alone before I could get there to "
             "help, and then sat in the water holding {A} until {B_his} lips went blue and I pulled {B_him} out by the coat. "
             "I crossed those planks last week and felt them move under me, and I thought somebody else would report it. "
             "Nobody checked them, me included."),
            ("*", "Anokid", "IN THE CULVERT",
             "We found {A} today inside the mossy culvert under the logging road in the Forest. {A} had crawled in after the "
             "medicine pouch that slid off {A_his} belt, and the pipe had caved in at the narrow part, so {A} could go "
             "neither forward nor back. {B} went in after {A_him} with a burning rag, came out backwards black with mud to "
             "the shoulders, and told me {A} was jammed head-down where the pipe bends. The concrete in front of {A}'s hands "
             "was scratched white, and two of {A_his} nails were torn off. We had to dig down through the road from above to "
             "get {A} out, and it took us until dark. If we had looked in that culvert on the first day, {A} might still "
             "have been alive."),
        ],
    },
}

MAPS["Gas Station"] = {
    "art": "the",
    "sites": [
        "the pump island under the collapsed canopy",
        "the cooler aisle with the fogged glass doors",
        "the garage bay with the car still on the lift",
        "the dumpster yard behind the kitchen",
        "the office under the price-board sign",
        "the cashier's cage behind the bulletproof glass",
        "the restroom corridor with the swollen doors",
        "the air pump by the road",
        "the tire rack in the back shed",
        "the tow truck with the winch hanging loose",
        "the rack of dead road maps by the register",
        "the car wash tunnel",
        "the diesel pumps on the truck side",
        "the underground tank cover in the cracked lot",
    ],
    "raid": [
        ("*", "win", "THE TOW TRUCK RUNS",
         "We won at the Gas Station today, and {k} of the {enemy} who went down out there were mine. On the way out, {B} "
         "turned the key of the old tow truck by the garage as a joke, and it started. {A} and {B} drove it home behind "
         "our trucks with the winch swinging loose, the two of them shouting the whole way. We also brought back two "
         "crates of tins and a box of bandages. The tow truck needs fuel we don't have, so for now it just sits in the "
         "yard while everyone takes turns climbing into the cab. I put down {k} people today, and the only thing anybody "
         "wanted to talk about at supper was a truck, and I was glad of that."),
        ("*", "win", "MATCHBOXES FROM THE CASHIER'S CAGE",
         "We won at the Gas Station today, and the best thing in the haul was a carton of matchboxes {B} found after the "
         "fight in the cashier's cage behind the bulletproof glass, still dry. We've been lighting the stove from one "
         "coal kept alive overnight, and twice this week it went out and breakfast was late. {A} counted them on the "
         "truck: forty-eight boxes. {B} has a deep cut in {B_his} palm from forcing the cage door with a pry bar, and "
         "{medic} put six stitches in it. Forty-eight boxes will last us past week twelve if nobody wastes them, and "
         "I've told the kids I'll know if they do."),
        ("*", "win", "HOT SOUP FOR ONCE",
         "We won at the Gas Station today and came home with a full can of fuel, two boxes of tins and a bag of "
         "bandages. {B} got a cut across {B_his} forehead from a sheet of the fallen canopy and bled all over {B_his} "
         "shirt, but {medic} says it looks far worse than it is. {A} laughed at {B} the whole way home and then sat "
         "beside {B_him} while {medic} cleaned it. The fuel goes to the kitchen stove first, so tonight's soup was hot "
         "for once."),
        ("*", "loss", "AN EYE AT THE GAS STATION",
         "We lost at the Gas Station today, and {B} lost {B_his} left eye. A trap mine went off in the garage bay, and a "
         "piece of metal from it went straight into the eye. {A} carried {B} out over {A_his} shoulder with {B_his} hand "
         "pressed over the socket, and {B} didn't make a sound until we reached the trucks, and then didn't stop. "
         "Tonight {medic} took out what remained of the eye, because there was nothing to save, and packed the socket "
         "with the last clean gauze we had. {A} held {B}'s other hand while it was done and talked about the dog the "
         "whole time. We brought nothing back, so that gauze was the last, and if anybody else gets hurt before we win "
         "again, we'll be packing wounds with boiled rags."),
        ("*", "loss", "A KNEE IN THREE PIECES",
         "We lost at the Gas Station today, and {A} came home with {A_his} kneecap broken in three pieces. One of the "
         "{enemy} caught {A_him} with a length of pipe in the cooler aisle, and {A} tried twice to stand on that leg "
         "before {B} picked {A_him} up and carried {A_him} out across both shoulders. Tonight {medic} felt the pieces "
         "shift under the skin and says the knee will heal stiff even if it heals well, and it won't heal well on the "
         "food we have. We brought nothing home. {B} sat up with {A} after supper and kept refilling {A_his} water so "
         "{A} wouldn't have to ask. By my count we have three days of food left, and that's with half bowls."),
        ("*", "loss", "DRAGGED BACK UP AT THE AIR PUMP",
         "We lost at the Gas Station today, and I went down {dn} times out there and got dragged back up each time. The "
         "last time it was {A} who got me up, kneeling over me by the air pump with an arrow in {A_his} own shoulder, "
         "hauling on my belt until I could stand. Tonight {medic} took the arrowhead out of {A}'s shoulder and found it "
         "had chipped the bone. I have a gash over my ear and a hip that is black from one side to the other. We brought "
         "nothing home. {A} took an arrow getting me back on my feet, we lost anyway, and I'm supposed to be the one "
         "leading this crew."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE DUMPSTER YARD",
             "We found {A} today behind the kitchen at the Gas Station, jammed between the dumpsters and the back wall. "
             "Runners had come out of the restroom corridor after the raid, drawn by all the noise, and caught {A} in that "
             "corner with no way out. {B} found {A} by following the flies. {B_He} took {A_item} out of {A_his} hand, "
             "counted three bites that went to the bone, and only then let me cover {A} with the tarp from the tow truck. "
             "{A} had a full bag of tins on {A_his} back, the bag we left behind on the way out, so {A} had gone back for it "
             "alone, and I was the one who said we'd leave it. Three bites for a bag of tins. I should have carried it out "
             "myself."),
            ("*", "Anokid", "IN THE INSPECTION PIT",
             "We found {A} this morning in the inspection pit under the lift at the Gas Station. {B} saw {A_his} boots "
             "first, sticking out from under the car. {A} had climbed down into the pit to hide from the Clickers, and it "
             "should have worked, because Clickers are blind, but they hunt by sound and every breath echoes in a concrete "
             "pit. {B} climbed down and lifted {A} out under the arms while I held the lamp, and {A_his} throat was gone. "
             "There was a bandage on {A_his} side soaked through, so {A} had been hurt before {A_he} hid and was probably "
             "breathing hard from the pain. We waited until morning to come back because I decided we should, and {A} didn't "
             "last until morning."),
        ],
        "turned": [
            ("*", "Anokid", "A SOCK ON THE BITE",
             "{B} had to put {A} down today in the cooler aisle at the Gas Station, because {A} was turning when we found "
             "{A_him}. {A} was sitting upright among the empty shelves behind the fogged glass doors, with a bite on {A_his} "
             "forearm wrapped in one of {A_his} own socks, and {A_his} face was already starting to split along the cheek. "
             "When {B} opened the door, {A} looked up, and {B} had time to say {A_his} name once before {A} came off the "
             "floor. On the way home I asked {B} why the sock. {B} said {A} always hated anyone fussing over {A_his} cuts, "
             "and had hidden in there so that none of us would have to watch. I'd rather {A} had come home and let us fuss."),
            ("*", "Anokid", "THE CAR WASH TUNNEL",
             "{B} put {A} down this morning in the car wash tunnel at the Gas Station, because {A} had turned. We heard "
             "screaming in the dark of the tunnel, and when we went in with a lamp there was a Runner among the hanging "
             "brushes, wearing {A}'s jacket. {B} went forward with the hatchet low. Half a second before {B_he} swung, "
             "{B_he} saw that the thing still had {A_item} in its fingers, and {B_he} swung anyway, because it was already "
             "running at {B_him}. Afterwards {B} took {A_item} out of the hand and put it inside {B_his} own shirt. If I had "
             "been the one with the hatchet, I would have stopped for that half second, and it would have had me."),
        ],
        "old": [
            ("*", "Anokid", "THE BACK SHED",
             "We found {A} today in the back shed at the Gas Station, behind the tire rack, rooted to the floor by the "
             "cordyceps. Grey growth covered the concrete all around {A}, and plates of it had pushed up through {A_his} "
             "shirt. {B} knew {B_his} {A_rel} only by {A_his} boots. We didn't check that shed on the first day because the "
             "rack was standing across the door, and {A} must have pulled it there {A_himself}."),
            ("*", "Anokid", "BEHIND THE PRICE BOARD",
             "We found {A} today on top of the price sign at the Gas Station, behind the board, where {A} had climbed to "
             "hide. The cordyceps had grown out of {A_his} back and fixed {A_him} to the metal, so we could not bring "
             "{A_him} down. {B} climbed halfway up the ladder with a wet cloth over {B_his} mouth, close enough to know "
             "{A_his} boots and {A_his} coat, and came down again because the spores were thick up there. Next to {A} there "
             "was a full water bottle and a tin of meat, both unopened, so {A} had been saving them for the walk home. We "
             "stood right under that sign on the first day of looking, and nobody looked up, me included."),
        ],
        "enemy": [
            ("W", "Anokid", "THE CANVAS FROM THE TOW TRUCK",
             "We found {A} this morning at the Gas Station, hanging by the heels from the frame of the pump canopy. The "
             "Scars had carved their mark into {A_his} chest and left the knife standing in the dirt underneath, because "
             "they wanted us to be the ones who found {A_him}. {B} cut {A} down and wrapped {B_his} {A_rel} in the canvas "
             "off the tow truck, and then refused to leave, so I went back to the FOB alone for a cart while {B} sat guard "
             "over the body with a rifle across {B_his} knees for six hours. The cart reached {B} at dusk. Isaac shouted at "
             "{B} afterwards for staying out there alone, and I stood in the corridor and heard all of it without going in. "
             "I should have been the one to stay. I left {B} sitting there with {A} because I wanted to get away from that "
             "canopy, and that's the truth."),
            ("W", "Anokid", "ON THE DIESEL SIDE",
             "We found {A} today on the diesel side of the Gas Station, lying across the underground tank cover with a "
             "hammer wound in the temple. The Scars had stuck a line of arrows into the cracks of the tarmac leading to "
             "{A_him}, so that whoever came looking would walk straight to the body and stand still beside it. {B} walked "
             "the line anyway and pulled {A} off the cover while I watched the roofs with the rifle. There was a Scar "
             "whistle in {A}'s fist, torn off its cord, so {A} had fought the one who killed {A_him}. I'm glad of that. I'll "
             "give the whistle to Isaac in the morning."),
            ("S", "Anokid", "THE DOG COLLAR ON THE PUMP",
             "We found {A} this morning on the pump island at the Gas Station, with {A_his} throat torn out by a Wolf dog. "
             "There were rope marks on {A_his} wrists, so the Wolves had held {A} there for the dog, and afterwards they cut "
             "{A_item} off {A_his} belt and took it with them. They left the dog's collar hanging on the pump instead. {B} "
             "knelt on the oily concrete and said the Prophet's last words over {B_his} {A_rel} with {B_his} hand flat on "
             "{A_his} chest, and then lifted {A} onto {B_his} back and would not let me take a turn the whole way to the "
             "boats. Some Wolf is wearing {A_item} on a belt tonight, and I cannot stop thinking about it."),
            ("S", "Anokid", "IN THE GARAGE PIT",
             "We found {A} this morning in the garage pit at the Gas Station, with a Wolf rifle round through the chest. The "
             "Wolves had nailed one of their patches to the lift above the pit, so that we would know who had done it. There "
             "was a long smear of blood from the doorway to the pit, so {A} had dragged {A_himself} down there after being "
             "shot, and pressed {A_his} own scarf into the hole until the end. {B} climbed down into the black oil at the "
             "bottom and held {B_his} {A_rel} in {B_his} lap like a child for a long time, and then tied the scarf round the "
             "wound again, tighter, as if it could still help. I let {B} do it. Tonight I gave the patch to the Elders and "
             "asked them to let me lead the next raid on the Gas Station myself."),
        ],
        "fall": [
            ("*", "Anokid", "THE LADDER ON THE PRICE SIGN",
             "We found {A} this morning at the Gas Station, lying on the cracked lot under the price sign with a broken "
             "neck. {A} had climbed the sign's ladder to look out over the roads for a way home, and the ladder had torn out "
             "of its rusted bolts and come down with {A_him}. One of {A_his} hands was still closed round a piece of the "
             "rail. {B} kept saying that {A} had come through everything else only to be killed by a ladder, and kicked the "
             "ladder across the lot until {B_his} boot split. I held {B} by the shoulders until {B_he} stopped. I'm the one "
             "who told {A} to get up high and look for the way home if {A_he} ever got cut off, and I never once thought "
             "about how old those ladders are."),
            ("*", "Anokid", "UNDER THE CAR ON THE LIFT",
             "We found {A} this morning in the garage bay at the Gas Station, crushed under the car that had stood on the "
             "lift for twenty years. {A} must have crawled under it to hide, and the rusted lift gave way. {B} spent an hour "
             "working the old jack under the axle after we both knew it was no use, and I let {B_him} go on until {B_his} "
             "palms bled. I told {B} that {A} must have died at once, and I don't know if that's true."),
        ],
    },
}

MAPS["School"] = {
    "art": "the",
    "sites": [
        "the gym with the collapsed bleachers",
        "the east stairwell with the chained doors",
        "the cafeteria under the faded lunch menu",
        "the principal's office with the fish tank",
        "the bus loop with the yellow buses nose to tail",
        "the science lab with the cracked skeleton",
        "the library's second floor under the skylight",
        "the boiler room under the music wing",
        "the art room with the hanging finger paintings",
        "the long locker corridor",
        "the auditorium stage behind the curtain",
        "the janitor's closet by the pool entrance",
        "the football field's visitor bleachers",
        "the roof door above the third floor",
    ],
    "raid": [
        ("*", "win", "PROUD OF THE NUMBER",
         "We won at the School, and I put {k} of the {enemy} down myself, more than anyone else in our crew. The crates "
         "held rice, salt and a box of batteries, enough to fill bowls for a week and keep the lamps lit. On the drive "
         "back {A} cleaned the blood off my boots with a rag without being asked, and {B} kept looking at me as if "
         "{B_he} {B_was} trying to work out who I was. I'm proud of that number, and I'm not proud of being proud of it, "
         "and I don't know which of those is right."),
        ("*", "win", "A BOOK FOR EVERY KID",
         "We won at the School, and along with the oats and tinned fish, {A} and {B} brought back a box of exercise "
         "books and two hundred pencils from a store cupboard in the principal's office. {B} has been teaching the kids "
         "their letters in the dirt with a stick, and now each of them has a book with their own name written on the "
         "front. {A} sharpened pencils with a knife all evening, and by the end {A_his} thumb was grey with lead. The "
         "oats will last nine days. The books will last a lot longer than that, and I want every page of them used."),
        ("*", "win", "A KIT UNDER THE DRIVER'S SEAT",
         "We won at the School, and on the way out {A} found a first aid kit under the driver's seat of one of the "
         "yellow buses, sealed and never opened: bandages, tape, scissors and a bottle of painkillers. {B} found a "
         "child's lunchbox on the seat behind it, put it down, then picked it up again and carried it home. Tonight {B} "
         "gave it to the youngest in the camp to keep crayons in. {Medic} spent the evening sorting the kit at the "
         "infirmary table and smiling. With the crates we won we can feed everyone for a week, and for once {medic} has "
         "enough bandages to be wasteful with them."),
        ("*", "loss", "THREE TOES",
         "We lost at the School, and {A} lost three toes on {A_his} left foot. {A} was knocked into the collapsed "
         "bleachers in the gym, a section of the frame came down on the foot, and it took {B} and two others to lift it "
         "off. The toes were crushed flat, and {medic} took them off tonight with the bone saw while {B} held {A}'s leg "
         "still and talked about the day the two of them got lost on the way home from their first raid. We came home "
         "without the crates. {A} will learn to walk on that foot again, and until then {B} and I are carrying {A_his} "
         "share of the water."),
        ("*", "loss", "HALF A FLIGHT OF STAIRS",
         "We lost at the School, and {B} came home with an ankle broken so badly that the foot pointed the wrong way. "
         "{B} fell down half a flight of the east stairwell when the chained door at the top was yanked open, and the "
         "leg folded under {B_him}. {A} carried {B} the rest of the way down. {Medic} turned the foot back straight "
         "tonight, and {B} won't stand on it until it heals. That's another pair of legs we don't have for the next "
         "raid, and we were already short."),
        ("*", "loss", "{A} KNELT ON THE WOUND",
         "We lost at the School, and {B} nearly bled to death on the way home. A blade went into the inside of {B_his} "
         "thigh in the cafeteria and opened the big vessel there, and the blood came out in spurts. {A} knelt on the "
         "wound with {A_his} whole weight from the cafeteria to the trucks and for the whole drive, and {A_his} knee was "
         "numb for an hour after we lifted {A_him} off. {Medic} tied the vessel off tonight and says {B} lost so much "
         "blood that {B_he} will be grey and dizzy for weeks. We brought nothing home to feed {B} back up. Out there I "
         "went down {dn} times and needed somebody to drag me back each time, so this loss is mine before it is anyone "
         "else's."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "SIX TINS IN THE PACK",
             "We found {A} today in the cafeteria at the School, and the infected had killed {A_him} under the old lunch "
             "menu. Three dead infected lay on the floor around {A}, so {A} fought before going down, and there were bites "
             "up both arms from holding them off. {B} counted the bites and then stopped counting, and wrapped {B_his} "
             "{A_rel} in a cloth from the nearest table. {A_item} was still tied to {A_his} belt, and in {A_his} pack were "
             "six tins of food from the cafeteria store room. {A} was bringing us supper. I sent everyone home early that "
             "day because I was tired, and {A} stayed behind to look in one more room."),
            ("*", "Anokid", "ON THE GYM FLOOR",
             "We found {A} today on the gym floor at the School, below the collapsed bleachers, and Clickers had killed "
             "{A_him} in the dark. {A} had been trying to climb the broken bleachers to the high windows, because there were "
             "scratch marks and blood on the boards halfway up. {B} sat down on the floor next to {B_his} {A_rel} and stayed "
             "there until the high windows went orange, and I let {B_him} sit while two of us watched the doors. Clickers "
             "hunt by sound, and the raid had been loud for hours. We made that noise, and {A} was the one who paid for it."),
        ],
        "turned": [
            ("*", "Anokid", "BEHIND THE CURTAIN",
             "We found {A} today behind the curtain on the auditorium stage at the School, and {A} had turned. {A} had "
             "hidden a bite for two days before going missing, and nobody noticed, me included. {B} found the thing crouched "
             "in the wings with its hands over what was left of {A}'s face, knelt, said what had to be said and finished it "
             "with a knife. Tonight I checked every person who shared a bunkroom with {A} for bites, one at a time, with a "
             "lamp, and there were none. Two days, and I sat next to {A} at supper on both of them."),
            ("*", "Anokid", "THE SKELETON IN THE LAB",
             "We found {A} today in the science lab at the School, and {A} had turned. The Runner was standing with its "
             "forehead against the cracked skeleton in the corner, swaying, and {B} knew {A} from the back, by the set of "
             "the shoulders and the way the left foot turned out. It took {B} a long time to say {A}'s name and longer to "
             "lift the hatchet. {B} won't eat today, and I won't make {B_him}. Tomorrow I'll put the bowl in front of {B} "
             "again."),
        ],
        "old": [
            ("*", "Anokid", "THE BOILER ROOM",
             "We found {A} today in the boiler room under the music wing at the School, nine days after {A_he} went missing, "
             "and the cordyceps had grown through {A_him} into the pipes. The room is still warm, and the warmth kept the "
             "growth thick and white over everything. {A} was sitting against the boiler with {A_his} hands still holding "
             "the rail. {B} stood in the doorway with a wet cloth over {B_his} face, said {B_his} {A_rel}'s name once and "
             "shut the door. We searched the classrooms upstairs for four days and walked over that boiler room every one of "
             "them. I didn't even know there was a basement under the music wing until today."),
            ("*", "Anokid", "LOCKED FROM THE INSIDE",
             "We found {A} today in the janitor's closet by the pool entrance at the School, ten days after {A_he} went "
             "missing. {A} had locked the door from the inside, and the white growth had spread across the floor and out "
             "under the door, which is how we found {A_him}. {B} knew {A} by {A_item} on the shelf inside. We left the door "
             "locked and chalked {A}'s name on it. Ten days is too long, and I'm the one who set the pace of that search."),
        ],
        "enemy": [
            ("W", "Anokid", "FOUR ARROWS IN THE CORRIDOR",
             "We found {A} today in the long locker corridor at the School, face down, with four Scar arrows in {A_his} "
             "back. {A} had been running for the doors at the far end and nearly made it. {B} pulled the arrows out one at a "
             "time, laid them in a row on the floor and then could not stop staring at them. Four arrows, and we heard "
             "nothing, because we were searching the other side of the building."),
            ("W", "Anokid", "CHARCOAL ON THE BLACKBOARD",
             "We found {A} today in a classroom at the School, and the Scars had beaten {A_him} to death with a hammer. They "
             "had written on the blackboard above the body in charcoal, a circle and a line of the Prophet's teaching, so "
             "whoever found {A} would know who did it. {B} wiped the board clean with {B_his} sleeve before the younger ones "
             "on the search could read it, and only then knelt down by {B_his} {A_rel}. Most of the blows were to the hands "
             "and arms, which means {A} held them up in front of {A_his} face until the end. The sergeant says the Scars "
             "only leave a message when they want a fight. If Isaac lets us go after them, I want to be the one who picks "
             "the day, not the Scars."),
            ("S", "Anokid", "THE CLOAK IN THE FISH TANK",
             "We found {A} today in the principal's office at the School, tied to the chair behind the desk. The Wolves had "
             "shot {A_him} once through the forehead, so close that the skin around the hole was burned. A fish tank full of "
             "green water stood behind the chair, and they had pushed {A}'s cloak down into it to mock the way we dress. {B} "
             "pulled the cloak out of the water, wrung it out and wrapped {B_his} {A_rel} in it anyway, because {A} would "
             "have wanted to go home in it. I asked the Elders tonight to let me lead the boats back to the School, and they "
             "said no."),
            ("S", "Anokid", "WORDS CUT INTO THE BLEACHERS",
             "We found {A} today under the visitor bleachers at the football field of the School. A Wolf dog had brought {A} "
             "down from behind, and then a Wolf had shot {A_him} where {A_he} lay. Somebody had cut words into the plank "
             "above {A_him} with a knife: SEE YOU ON THE ISLAND. {B} hacked that plank out with a hatchet before we carried "
             "{A} home, and I brought it back with us so the Elders can see for themselves what the Wolves are planning."),
        ],
        "fall": [
            ("*", "Anokid", "THROUGH THE SKYLIGHT",
             "We found {A} today on the study tables in the library at the School, right under the skylight. {A} had gone up "
             "to the second floor and out onto the skylight frame to see over the roofs, probably looking for the trucks, "
             "and the frame gave way under {A_him}. {A_He} fell through the glass onto the tables twenty feet below, and the "
             "glass cut {A_him} in so many places that {medic} stopped counting. {B} picked the pieces out of {B_his} "
             "{A_rel}'s hair and face one by one for an hour before letting us wrap {A_him}. {A} was looking for the trucks, "
             "and the trucks had already gone, because I didn't want to wait past dark."),
            ("*", "Anokid", "THE DOOR THAT OPENS ON AIR",
             "We found {A} today in the bus loop at the School, two storeys below the roof door above the third floor. That "
             "door opens straight onto air, because the stairs outside it fell away years ago, and {A} must have gone "
             "through it in the dark while getting away from the infected inside. {B} came down the inside stairs slowly, "
             "already knowing. I chained that door shut today, and I should have done it the first time I saw it."),
        ],
    },
}

MAPS["Shipyard"] = {
    "art": "the",
    "sites": [
        "the crane cab forty feet up",
        "the container maze by the east pier",
        "the dry dock with the half-built hull",
        "the welding shed with the burnt-out torches",
        "the harbourmaster's office over the gate",
        "the gantry walkway above the dock",
        "the rusted ferry tied to the north quay",
        "the net loft with the rotten sails",
        "the engine shop with the gutted turbines",
        "the red container with the open door",
        "the tug moored in the black water",
        "the fuel jetty with the burst hoses",
        "the dockers' canteen with the long table",
        "the paint locker below the slipway",
    ],
    "raid": [
        ("*", "win", "{B} CAME HOME ON A DOOR",
         "We won at the Shipyard today, but {B} came home on a door that {A} and I carried between us. {B} went down "
         "under the crane with a deep cut through the muscle of {B_his} thigh, and {A} knelt on the wound with both "
         "knees to hold the bleeding until we could get {B_him} out. We brought back six crates of tinned fish and a "
         "drum of lamp oil, enough to feed {camp} for a week and light it for two. Tonight {medic} found a scrap of "
         "{B}'s trouser cloth driven an inch into the muscle and pulled it out with tweezers while {B} bit down on a "
         "belt. {A} washed {B}'s blood off {A_his} knees in the yard and then sat outside the infirmary door until "
         "morning. The food matters, but I'd hand every crate back to see {B} walk again by next week."),
        ("*", "win", "STEEL PLATE FOR THE ROOF",
         "We won at the Shipyard today, and of the {enemy} we put down, {k} were mine. From the dry dock we carried home "
         "twenty sheets of good steel plate and two spools of copper wire, enough to cover the holes in the roof over "
         "the bunks and rewire the kitchen lamps. {A} and {B} loaded every sheet by hand, and {B} split a thumbnail down "
         "the middle on a sharp edge and showed it to everyone at supper. On the way home {A} fell asleep sitting up on "
         "the load and slept through two potholes and {B}'s singing. Tomorrow the roof comes first, and I'm holding the "
         "ladder for {B} so {B_he} can't use that thumb as an excuse."),
        ("*", "win", "CABLE FOR THE NORTH WALL",
         "We won at the Shipyard today, and we came home with what {camp} has needed for two weeks: two coils of steel "
         "cable, a crate of bolts and a full set of hand tools from the welding shed. {A} and {B} carried the cable "
         "between them, sixty pounds a coil, and {A} sliced the back of {A_his} calf open on a torn sheet of metal on "
         "the way, so {medic} put nine stitches in it tonight. {B} has already started tying back the sagging stretch of "
         "the north wall with the cable, working by lamplight while {A} sits beside {B_him} with {A_his} leg up, telling "
         "{B_him} where each bolt goes. By tomorrow night that wall will stand a push again. That gap has kept me awake "
         "for two weeks."),
        ("*", "loss", "THE GANTRY PLATE GAVE WAY",
         "We lost at the Shipyard today, and we nearly lost {B} too, though not to the {enemy}. A rusted plate on the "
         "gantry walkway gave way under {B}, and {A} caught {B_his} wrist as {B_he} went through and held on until two "
         "others could pull them both back. {B}'s shin caught the torn edge of the plate on the way down and was opened "
         "from the knee to the ankle, deep enough to see the bone, and {A}'s shoulder came out of its socket from the "
         "weight. {Medic} put the shoulder back in tonight with a foot braced in {A}'s armpit, and {A} screamed loudly "
         "enough to wake the children. Then came thirty stitches in {B}'s shin and a warning that the bone may still go "
         "bad. We brought nothing home, and both of them will be off the raids for at least a week."),
        ("*", "loss", "{A}'S COLLARBONE",
         "We lost at the Shipyard today, and I went down {dn} times in the container maze before it was over. Every "
         "time, somebody had to stop fighting to drag me behind a container and get me back on my feet, and the last "
         "time it was {A}, who took an iron pipe across the shoulder while doing it. The pipe broke {A_his} collarbone "
         "so badly that the broken end is pushing up under the skin, and {medic} had to set it tonight with {B} kneeling "
         "on {A_his} good arm to hold {A_him} still. We brought nothing home, and {cook} is stretching the last sack of "
         "flour over five days. {A} took that pipe because of me."),
        ("*", "loss", "{B} LOST AN EYE",
         "We lost at the Shipyard today, and {B} lost {B_his} left eye. {B} went down by the red container near the east "
         "pier when one of the {enemy} hit {B_him} in the face with a club studded with nails, and one of the nails went "
         "into the eye. {A} found {B_him} sitting against the container with both hands over {B_his} face and led "
         "{B_him} back by the elbow, talking the whole way so {B} would know where {A} was. {Medic} took out what was "
         "left of the eye tonight, because it would rot if it stayed in, and stitched the lid shut. {B} keeps asking "
         "whether the stitches look bad, and {A} keeps telling {B_him} they look fine, which is a lie. We came home with "
         "nothing, and I knew an hour before the end that we should pull back."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE RED CONTAINER",
             "We found {A} today inside the red container at the Shipyard, the one whose door has rusted open, and Clickers "
             "had killed {A_him}. {A} must have hidden in there from the infected that came in after the raid, without "
             "knowing the dark at the back was already full of them. There were four dead Clickers in the doorway with their "
             "heads split open, so {A} fought them for a long time with nothing but a hatchet. {B} waited outside until the "
             "last two still moving in there were dealt with, and then went in alone. {B_He} came out with {A_item}, which "
             "{A} had carried every day since we met, and closed the door on the rest. We could have searched the containers "
             "that first night, but I wanted daylight because I was afraid of the dark, and {A} died in it."),
            ("*", "Anokid", "{A} ON THE FUEL JETTY",
             "We found {A} today at the far end of the fuel jetty at the Shipyard, tangled in the burst hoses, and the "
             "infected had killed {A_him}. {A} had stayed behind after the raid to fill two cans from the old tanks under "
             "the jetty, because our lamps had one night of oil left. The noise of the raid had drawn Runners in from the "
             "streets behind the docks, and they caught {A} at the end of the jetty with nowhere to run but the water. "
             "{A_His} hands were cut to pieces where {A_he} had fought them off, and both cans stood full beside {A_him}. "
             "{B} sat at the end of the jetty holding {B_his} {A_rel}'s hand in both of {B_his} for most of an hour before "
             "{B_he} could stand. We carried {A} home with the cans, and the lamps are burning tonight on the oil {A} died "
             "for. I agreed to that oil run, and I didn't send anyone to watch {A_his} back."),
        ],
        "turned": [
            ("*", "Anokid", "CIRCLES IN THE DRY DOCK",
             "We found {A} today at the bottom of the dry dock at the Shipyard, walking in tight circles around the "
             "half-built hull, and {A} had turned. {A} was bitten on the calf when {A_he} went back to the quay for the rope "
             "we dropped after the raid, and {A_he} hid it from all of us for a night and a day before going back to the "
             "Shipyard alone, so that it would happen far away from {camp}. {B} knew the walk from the top of the steps, "
             "because {A} had always dragged {A_his} left foot a little. Then {B} went down and called {A}'s name until the "
             "thing looked up, and then did what {A} had made {B_him} promise to do a long time ago. {A} left a note under "
             "{A_his} pillow that only said not to come looking. We went looking anyway, and I would do it again, but I wish "
             "I had seen that bite before {A} left."),
            ("*", "Anokid", "{A} IN THE NET LOFT",
             "We found {A} today in the net loft at the Shipyard, and {A} had turned. We heard the screaming from the quay, "
             "a voice we all knew gone hoarse and wrong, and {B} went up the loft ladder first. {A} was tangled in the "
             "rotten sails that hang from the beams, the jaw bitten raw down one side and the eyes gone white, still "
             "fighting the netting to reach us. {B} said {A}'s name once, waited long enough to be sure, and then used the "
             "knife. Afterwards {B} cut {A_item} free of the net knots and went on working at the knots long after it was "
             "loose, until {A} came free enough to carry. The bite on {A}'s jaw was at least two days old. {A} went back to "
             "the Shipyard after the raid because I said we couldn't afford to lose those nets, so this one is on me."),
        ],
        "old": [
            ("*", "Anokid", "THE RED LACES UNDER THE GANTRY",
             "We found {A} today under the gantry walkway at the Shipyard, nine days after {A_he} went missing, and the "
             "cordyceps had grown out of {A_him} and onto the steel. {B} knew {A_him} from the red laces in {A_his} boots, "
             "because there was not enough of a face left. A rotten plate had given way under {A} up on the walkway, and "
             "{A_he} fell twenty feet and broke {A_his} hip, so {A_he} lay down there in the dark with the infected that "
             "live under it. The spores were thick enough to taste through cloth, so {B} could not go close, and we could "
             "not carry {A} home. {B} pulled one of the red laces from the boot with a long hook and has it tied round "
             "{B_his} wrist tonight. We searched the gantry on the third day from up on the walkway, and nobody climbed down "
             "to look underneath because I said it was a waste of light."),
            ("*", "Anokid", "{A} WAITED BESIDE THE RICE",
             "It took {B} and me four days to find {A}, and when we did, {A} was sitting against one of the gutted turbines "
             "in the engine shop at the Shipyard with fungus grown out through {A_his} chest and into the iron behind "
             "{A_him}. {A_He} had been bitten on the forearm and had tied a belt tight above the bite, so {A_he} knew what "
             "was coming and went to the darkest corner of the shop to keep it away from us. Next to {A_him} was the sack of "
             "rice we had left behind on the quay, unopened, all four pounds of it. {A} had gone back for that sack and then "
             "sat beside it rather than carry the bite home. {B} wanted to cut {B_his} {A_rel} loose and carry {A_him} home, "
             "and I had to hold {B_him} by both arms at the door, because the spores in there would have killed {B_him} too. "
             "We brought the rice home, and I couldn't eat any of it."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE CRANE HOOK",
             "We found {A} at the Shipyard today, hanging by the wrists from the hook of the big crane thirty feet over the "
             "dock, where everyone on the quay could see. The Scars had caught {A} on the way back from the raid and beaten "
             "{A_him} until {A_his} face was hard to know, and then they cut the WLF patch off {A_his} sleeve and nailed it "
             "to {A_his} chest. {B} climbed to the crane cab and lowered the hook by hand, one turn at a time, and the chain "
             "screamed so loudly that the rest of us stood with our rifles up the whole time. When {A} reached the ground, "
             "{B} untied {A_his} wrists and rubbed them, as if the blood could still come back into them. {Medic} says {A} "
             "was alive when they hung {A_him} up and lasted most of the night. We searched the container maze that night "
             "and never once looked up. Fuck."),
            ("W", "Anokid", "{A} WAS STILL WARM",
             "We found {A} on the east pier at the Shipyard this afternoon, and {A_his} body was still warm. The Scars had "
             "tied {A_his} hands behind {A_his} back, put an arrow through each shoulder so {A_he} could not crawl, and left "
             "{A_him} on the planks to bleed out where we would see it. {B} got there first and pressed both hands on the "
             "wounds out of habit, even though {A} had stopped breathing. Then {B} sat down on the pier with {B_his} "
             "{A_rel}'s head on {B_his} knees and kept checking for a pulse every few minutes, until {medic} took {B_his} "
             "hand away. We spent the morning searching the welding shed on the other side of the yard, because I was sure "
             "that was where {A} would hide. If I had sent us to the east pier first, we would have been there in time."),
            ("S", "Anokid", "THE HARBOURMASTER'S OFFICE",
             "We found {A} today in the harbourmaster's office over the gate at the Shipyard, where the Wolves had hung "
             "{A_him} from a ceiling hook by the collar of {A_his} coat. They had cut the marks of our faith out of both of "
             "{A_his} cheeks with a knife, so the flesh was open to the teeth, and they had left the strips of skin on the "
             "desk. {B} cut {B_his} {A_rel} down and wrapped {A_his} face in {B_his} own shawl before the rest of us came up "
             "the stairs, and asked us not to unwrap it. We carried {A} to the water and gave {A_him} to the sea with the "
             "prayer for the dead, and {B} stood in the shallows until the shawl went under. The Elders told me to wait one "
             "more day before searching that office, because the Wolves use it, and I waited. That day is mine to answer "
             "for."),
            ("S", "Anokid", "A WOLF PATCH ON {A}",
             "We found {A} this morning in the shallow water behind the tug at the Shipyard, and the Wolves had killed "
             "{A_him}. They had shot {A_him} once through the back of the head, and there were dog bites on both of {A_his} "
             "legs, so they had hunted {A_him} with their dogs first. Then they had sewn a Wolf patch onto the front of "
             "{A_his} shirt with fishing line, to mock us. {B} turned {B_his} {A_rel} over in the water, saw the patch and "
             "cut it away with a knife before anyone else could see it, and threw it as far out into the harbour as {B_he} "
             "could. {A} had gone back to the Shipyard after the raid for the net we left on the quay, because without it "
             "the boats cannot fish, and the net was still wrapped round {A_his} arm. At evening prayer I told the fishermen "
             "we could manage without that net for a few days, and {A} heard me and decided otherwise."),
        ],
        "fall": [
            ("*", "Anokid", "{A} OFF THE NORTH QUAY",
             "We found {A} today in the water by the north quay at the Shipyard, caught face down against the fender of the "
             "rusted ferry. {A} had split off from us on the way home from the raid to take the quay path, because it was "
             "shorter and {A}'s bad knee had been giving out all afternoon. There is no railing on that quay and no light, "
             "and one step too far to the left drops you twelve feet into deep water. {Medic} found a gash on {A_his} "
             "forehead where {A_he} hit the concrete edge on the way down, so {A} was probably knocked out before reaching "
             "the water. There were no bites and no wounds from anyone, only a dark quay and a bad knee. {B} pulled {B_his} "
             "{A_rel} out by the coat and then sat on the quay wringing the water out of {A_his} sleeves, one after the "
             "other, for a long time. I saw {A} limping that afternoon and let {A_him} walk home alone."),
            ("*", "Anokid", "THE SHELVES IN THE PAINT LOCKER",
             "We found {A} today in the paint locker below the slipway at the Shipyard, pinned under a rack of steel "
             "shelving that had rusted through at the bolts. {A} had gone back there after the raid for the tins of tar we "
             "needed to seal the roof over the bunks, because {A_he} had seen them on the top shelf. When {A_he} pulled the "
             "first tin down, the whole rack came over and broke both of {A_his} legs below the knee. {A} had tried to dig "
             "{A_himself} out with a paint scraper, and the concrete around {A_him} was scratched white. {B} and I needed "
             "most of an hour with a crowbar to lift the rack off {B_his} {A_rel}. {Medic} thinks {A} lived two days under "
             "there. We walked past that slipway on the first day of the search and decided the locker was too small to "
             "bother with."),
        ],
    },
}

MAPS["Resort"] = {
    "art": "the",
    "sites": [
        "the pool deck with the drained pool and the lifeguard chair",
        "the lobby bar with the mirror full of cracks",
        "the boathouse at the end of the dock",
        "the golf cart shed",
        "the east chalets with the balconies",
        "the grand ballroom with the stacked chairs",
        "the spa with the cracked plunge pool",
        "the kitchen's walk-in freezer",
        "the gift shop with the snow globes",
        "the tennis courts under the sagging net",
        "the concierge desk with the dead bell",
        "the sauna with the cedar benches",
        "the staff corridor behind the laundry",
        "the putting green overgrown with blackberries",
    ],
    "raid": [
        ("*", "win", "THE LIFEGUARD CHAIR",
         "We won at the Resort, and nobody came home badly hurt, which hasn't happened in a while. On the way out {A} "
         "climbed the lifeguard chair over the drained pool and sat up there like a judge while {B} pretended to drown "
         "at the bottom of the empty deep end. Half the crew laughed so hard they had to put the crates down. {A} has "
         "been calling it {A_his} chair ever since. Days like this are rare, and I'm writing it down so I remember there "
         "was one."),
        ("*", "win", "THE GLASS GLOBE",
         "We won at the Resort, and after the trucks were loaded {B} spent five minutes in the gift shop, because {B} "
         "wanted to bring something back for the kids. {B_He} came out with a glass globe that has a tiny town inside it "
         "and white flakes that swirl when you shake it. {A} called it a waste of pack space and then carried it home "
         "wrapped in {A_his} own scarf so it wouldn't break. Tonight the kids passed it round the mess hall and shook it "
         "until {cook} took it away so they would eat. The crates hold eight days of food, but the globe is what the "
         "kids will be talking about tomorrow."),
        ("*", "win", "FORTY TINS THROUGH A WINDOW",
         "We won at the Resort, and {A} and {B} brought home forty tins of beans from the hotel kitchen as well. The "
         "kitchen door was jammed, so {A} tied a rope to an east chalet balcony and {B} climbed down it to the kitchen "
         "window with an empty pack, and they passed the tins up in four loads. I counted the tins twice tonight, "
         "because forty tins is ten days of supper for this camp."),
        ("*", "loss", "WHERE THE EAR USED TO BE",
         "We lost at the Resort, and {A} came home without most of {A_his} left ear. One of the {enemy} caught {A} near "
         "the kitchen's walk-in freezer, and a knife took the ear and opened the scalp above it down to the skull. {B} "
         "wrapped {A}'s head in {B_his} own shirt and walked {A_him} to the trucks with an arm round {A_his} waist, "
         "because {A} kept losing balance. {Medic} cut away what was left of the ear tonight and closed the scalp with "
         "nineteen stitches. {A} keeps touching the bandage where the ear used to be and asking whether it looks bad. We "
         "left the supplies behind, and every time I see the side of {A}'s head I'll know why."),
        ("*", "loss", "THE STACKED CHAIRS",
         "We lost at the Resort, and {A} came home with a broken arm and {B} with a broken nose, both from the same "
         "fall. The stacked chairs in the grand ballroom came down when {A} was knocked into them, and {B} was "
         "underneath when the metal frames landed. {A}'s forearm snapped in the middle, both bones together, and {medic} "
         "had to pull it straight tonight while {B} held {A}'s shoulders down and bled from the nose onto both of them. "
         "{B} keeps telling everyone it was nobody's fault. I was dragged up off the floor {dn} times today, so I know "
         "at least part of it was mine."),
        ("*", "loss", "A HATCHET AT THE COLLARBONE",
         "We lost at the Resort, and {B} came home with a hatchet wound across the collarbone. The blade broke the bone "
         "and went in deep enough that {medic} could put a finger into the cut. {A} walked beside {B} all the way to the "
         "trucks, holding the arm tight against {B_his} chest so the broken ends would not grind. {B} can't lift that "
         "arm, and we're already short of people who can carry, so I'll be carrying {B_his} share on the next raid."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE DEEP END",
             "We found {A} today at the bottom of the drained pool at the Resort, and Runners had killed {A_him}. They must "
             "have chased {A} across the pool deck until {A_he} jumped, and the deep end has smooth walls and a rusted "
             "ladder that stops a yard above the floor, so once {A} was down there, there was no way back up. The Runners "
             "came down after {A_him}. {B} climbed down the ladder, dropped the last yard and tied the rope under {B_his} "
             "{A_rel}'s arms {B_himself}, and would not let anyone else touch the knot while we hauled {A} up. I have told "
             "this crew a hundred times to run uphill and never down, and I never once said it about that pool."),
            ("*", "Anokid", "UNDER THE HOTEL BAR",
             "We found {A} today behind the bar of the old hotel at the Resort, and Stalkers had killed {A_him}. {A} had "
             "wedged {A_himself} into the gap under the counter with a broken chair leg for a weapon, and the mirror on the "
             "wall above was cracked all over from whatever {A} had thrown at them. {B} knelt and pulled {A} out of the gap, "
             "and {A_item} slid out of {A_his} jacket onto the floor. {B_He} put it in {B_his} own pocket and has kept a "
             "hand on that pocket all evening. {A} had nothing but a chair leg against Stalkers and still hurt them, and all "
             "I gave {A} was a search that started a day late."),
        ],
        "turned": [
            ("*", "Anokid", "IN THE BLACKBERRY CANES",
             "We found {A} today on the putting green at the Resort, and {A} had turned into a Runner. It was caught in the "
             "blackberry canes that have taken over the green, tearing at them, and it had been there long enough to strip "
             "its own arms raw. {B} saw the green scarf and the cut sleeve and walked straight into the thorns. {B_He} said "
             "one thing to {B_his} {A_rel} before it was over, and I wasn't close enough to hear it. The bite was on {A}'s "
             "ankle, from the boathouse, on the day {A_he} went missing. {B} came out of the canes bleeding from both hands "
             "and the face and wouldn't let {medic} near the cuts until we were home. I stood at the edge of the green and "
             "let {B} do it alone, and I still don't know whether that was kindness or cowardice."),
            ("*", "Anokid", "IN THE PLUNGE POOL",
             "We found {A} today in the spa at the Resort, and {A} had turned. It was lying in the cracked plunge pool in a "
             "few inches of green water, thrashing, because it had fallen in and could not work out how to climb the step. "
             "It took {B} a long minute of shaking before {B_he} could step into the water and finish it. On the bench by "
             "the door lay {A_item}, set down neatly, so {A} must have taken it off and left it there for us while {A_he} "
             "still knew what was coming. {B} carried it home in both hands. The spa was the only place at the Resort with "
             "standing water, and I should have thought of it on the first day."),
        ],
        "old": [
            ("*", "Anokid", "A PLANK ACROSS THE SAUNA",
             "We found {A} today in the sauna at the Resort, nine days after {A_he} went missing, sitting on the cedar bench "
             "with fungus plates breaking out through the back of {A_his} shirt. The sauna is small, closed and dark, and "
             "the old warmth of the wood kept the growth thick. When {B} opened the door, a cloud of spores rolled out, so "
             "we shut it again at once and backed away with our sleeves over our faces. {B} wanted to go back in with the "
             "mask. I said no, because one old filter is not enough for a room that thick with spores, and I nailed a plank "
             "across the door myself. {B} pulled at that plank until {B_his} nails bled before {B_he} let me lead {B_him} "
             "away. We'll go back for {A} when we have fresh filters, and I've told {B} that I'll be the one who goes in."),
            ("*", "Anokid", "THE WALK-IN FREEZER",
             "We found {A} today in the kitchen's walk-in freezer at the Resort, eight days after {A_he} went missing. The "
             "freezer has had no power since the outbreak, and {A} had shut {A_himself} in there with a bite on {A_his} "
             "neck, and the growth from {A_his} body had climbed the shelves to the ceiling. {B} knew {A}'s boots, shut the "
             "door again and leaned on it with {B_his} forehead against the steel. I gave up on the kitchens on the third "
             "day, and that is where {A} was."),
        ],
        "enemy": [
            ("W", "Anokid", "UNDER THE BOATHOUSE DOCK",
             "We found {A} today in the water under the boathouse dock at the Resort, drowned. The Scars had tied {A_his} "
             "hands behind {A_his} back and a cinder block to {A_his} ankles and pushed {A_him} off the end of the dock, "
             "where the water is barely deeper than a standing person. {B} saw the rope running down into the water from a "
             "mooring post, went in fully clothed and cut it. When {B} brought {A} up, {A_his} chin was tipped back as if "
             "{A_he} had been stretching for the air until the end. {B} sat on the dock with {B_his} {A_rel} in {B_his} arms "
             "until both of them were shaking. Since we got back, {B} has been shivering by the stove and won't change out "
             "of the wet clothes, so I'm going to sit up with {B_him} until {B_he} {B_does}."),
            ("W", "Anokid", "ELEVEN ARROWS",
             "We found {A} today on the tennis courts at the Resort, tied to the post of the sagging net, and the Scars had "
             "used {A_him} for target practice. The arrows were in {A_his} legs and arms first and in the chest last, so "
             "they had taken their time. {B} pulled out every one of them before we lifted {A}, eleven arrows, snapped each "
             "over {B_his} knee and threw the pieces across the court. Isaac says the Scars do this to make us angry and "
             "careless. I'm angry, and I'm going to be careful anyway, because I'm not losing {B} to them as well."),
            ("S", "Anokid", "THE GOLF CART SHED",
             "We found {A} today in the golf cart shed at the Resort, and the Wolves had set their dogs on {A_him}. {A} had "
             "climbed onto the roof of a cart to get away from the dogs, and the Wolves shot {A_him} off it and let the dogs "
             "finish. {B} would not let us cover {A} until {B_he} had bound every wound {B_he} could with strips torn from "
             "{B_his} own robe, as if {A} could still bleed. We carried {A} to the boats wrapped in sailcloth. The Elders "
             "will ask why the Wolves came so far along the shore, and I will tell them it was the noise of our raid, "
             "because that is the truth."),
            ("S", "Anokid", "THE MARKS CUT AWAY",
             "We found {A} today behind the concierge desk at the Resort. The Wolves had cut the Prophet's marks off {A_his} "
             "cheeks with a knife while {A_he} {A_was} still alive, because the blood had run all the way down {A_his} "
             "front. {B} washed {B_his} {A_rel}'s face with water from our flasks and covered it with a curtain from the "
             "front hall. I prayed for the Wolves tonight, because the Elders teach us to, and I did not mean a word of it."),
        ],
        "fall": [
            ("*", "Anokid", "THE RAIL ON THE END CHALET",
             "We found {A} today in the garden under the east chalets at the Resort. The balcony rail on the end chalet had "
             "rusted through, and when {A} leaned on it, probably to watch for us coming up the path, it gave way and {A} "
             "fell two storeys onto the stone edging. {Medic} says the neck broke and it was quick. {B} picked the leaves "
             "out of {B_his} {A_rel}'s hair before letting anyone else touch {A_him}. {A} was watching for us, and we came "
             "up that path a day late."),
            ("*", "Anokid", "THE LAUNDRY CHUTE",
             "We found {A} today at the bottom of the laundry chute behind the staff corridor at the Resort. {A} had climbed "
             "into the chute to hide from the infected the shooting brought in, braced with {A_his} back against one side "
             "and {A_his} feet against the other, and at some point {A_his} legs gave out. {A_He} fell three floors into the "
             "basement laundry and landed across the edge of a concrete washing tub. Both legs were broken, and {A_he} had "
             "dragged {A_himself} to the basement door and found it chained shut from outside. {B} broke the chain with a "
             "crowbar and lay down on the floor beside {B_his} {A_rel} with an arm across {A_his} chest. We called down that "
             "chute on the second day and heard only our own voices coming back, so I decided nobody could be down there."),
        ],
    },
}

MAPS["Seraphite Camp"] = {
    "art": "",
    "sites": [
        "the cistern under the cedar roof",
        "the prayer hall with the bare floor",
        "the rope bridge over the gully",
        "the smokehouse and its racks of grey fish",
        "the weaving shed with the idle looms",
        "the hanging tree at the end of the path",
        "the herb terraces above the huts",
        "the longhouse with the sleeping mats",
        "the whistle post on the ridge",
        "the cold fire pit in the clearing",
        "the archery lane behind the shed",
        "the shrine of stacked stones",
        "the boat landing with the overturned skiffs",
        "the root cellar under the kitchen hut",
    ],
    "raid": [
        ("*", "win", "{A} ON THE ROPE BRIDGE",
         "We won at the camp in the cedars today, and I put down {k} of the {enemy} myself. We carried home two sacks of "
         "dried beans and a crate of lamp oil from the weaving shed. The worst moment was our own: {A} was crossing the "
         "rope bridge over the gully when a plank snapped, and {A_he} hung by one hand from the side rope until {B} "
         "crawled out on {B_his} belly and hauled {A_him} up by the back of the belt. The rope burned the skin off {A}'s "
         "palm in one long strip, and {medic} dressed it with the last of the honey. {B} has spent all evening "
         "pretending {B_his} own hands are steady. The beans will feed us for a week, but if that rope had gone as well, "
         "I would be writing about a funeral tonight."),
        ("*", "win", "NINE DAYS OF SMOKED FISH",
         "We won at the camp in the cedars today, and we brought home every strip of smoked fish from the racks in the "
         "smokehouse. {A} and {B} packed it into four crates, and {B} ate one strip on the way home and then another, "
         "until {A} took the crate lid and sat on it. The fish is grey and hard enough to knock on, but {cook} soaked "
         "some of it overnight and says it will stretch our suppers for nine days. The only blood today was {A}'s, from "
         "the heel of {A_his} hand, which {A_he} cut open on a rack hook, and {medic} closed it with four stitches. Nine "
         "days of fish means nobody goes on half bowls this week, and that is all I wanted from today."),
        ("*", "win", "THREAD AND CLOTH",
         "We won at the old camp in the woods, and besides the crates, {A} and {B} stripped the weaving shed of every "
         "spool of thread and every bolt of cloth they could carry. Half our crew are in clothes patched with sacking, "
         "and tonight {A} sat up cutting cloth by lamplight while {B} handed out needles. The crates hold six days of "
         "food. By the end of the week nobody here will be wearing sacking."),
        ("*", "loss", "{A} AND THE WHISTLE POST",
         "We lost at the camp in the cedars today, and we carried {A} home with {B} pressing two fingers into {A_his} "
         "neck the whole way. {A} went down near the whistle post on the ridge with a cut from the ear down to the "
         "collarbone, and every bandage soaked through in a minute. {Medic} says another inch deeper and it would have "
         "opened the big vessel in the neck. I kept us pushing up that ridge long after it was clear we were losing, and "
         "{A} paid for it."),
        ("*", "loss", "A CUT BEHIND {B}'S KNEE",
         "We lost at the camp in the cedars today, and out there I went down {dn} times and was pulled back up each time "
         "by people who should have been looking after themselves. {B} went down near the hanging tree at the end of the "
         "path with a blade cut across the back of {B_his} thigh, so deep that {medic} could see the cord that bends the "
         "knee. {A} carried {B} the whole way back across {A_his} shoulders and then threw up from the effort. {Medic} "
         "sewed the cut in two layers, twenty-two stitches on the outside, and says {B} may limp for the rest of {B_his} "
         "days if the cord was nicked. We brought home nothing, and there are three days of food left in the stores. "
         "Every time I went down, somebody stopped fighting to drag me clear, and that is part of why we lost."),
        ("*", "loss", "{A}'S JAW IS WIRED SHUT",
         "We lost at the camp in the cedars today, and {A} came home with a broken jaw. One of the {enemy} swung a "
         "hammer into {A_his} face at the root cellar under the kitchen hut, and it broke the jaw and knocked out three "
         "teeth. {B} carried {A_him} out on {B_his} back, and tonight {medic} wired the jaw shut with fence wire. We "
         "came home empty, so the thin soup {A} has to drink is what all of us are eating."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "ONE DOOR, ROTTEN SHUTTERS",
             "We found {A} today in the longhouse at the old camp in the woods, among the sleeping mats, and Runners had "
             "killed {A_him}. {A} had barred the door with a bench, but the shutters on the far side were rotten, and they "
             "came in that way. {B} folded {B_his} {A_rel}'s hands and went looking for {A_item}, which had rolled under a "
             "mat in the corner, and would not let us lift {A} until it was found. The whole longhouse stank of rot. {A} "
             "picked that longhouse because it had one door, and I'm the one who taught this crew to look for a single door "
             "and forgot to tell them to check the windows."),
            ("*", "Anokid", "THE ARCHERY LANE",
             "We found {A} today in the archery lane behind the shed at the old camp in the woods, and a Stalker had killed "
             "{A_him}. {A} had a bow in {A_his} hand and only two arrows left in the quiver, so {A_he} had time to shoot at "
             "least once. {B} brushed the dirt off {B_his} {A_rel}'s face to see it, wished {B_he} hadn't, and asked me to "
             "wrap {A} before anyone else came over. I did. I told {B} it was quick, and I don't know that."),
        ],
        "turned": [
            ("*", "Anokid", "THE STONE FROM THE SHRINE",
             "We found {A} today at the shrine of stacked stones at the old camp in the woods, and {A} had turned. The "
             "Runner was kneeling at the stones as if praying, still in {A}'s coat, and the bite on its neck had gone black. "
             "{B} said the old words slowly to give it time to answer, but it got up and came at us. In the end {B} used a "
             "stone from the top of the shrine. Afterwards {B} put the stone back where it belonged, blood and all, and "
             "asked me to tell nobody what it had been used for. I promised, and I'm only writing it here because {B} will "
             "never read this book."),
            ("*", "Anokid", "AN HOUR TOO LATE",
             "We found {A} today in the smokehouse at the old camp in the woods, and {A} was turning when we got there. {B} "
             "heard a thin whimpering between the racks of grey fish and took it for a dog. It was {A}, curled up with a "
             "bite under {A_his} sleeve, and for a moment {A} still knew {B} and said {B}'s name. Then the shaking started, "
             "and {B} did what {B_he} had to do before it finished. {B} came out alone and sat on the step with {B_his} head "
             "on {B_his} knees, and I sat down beside {B_him}. We were an hour too late, and we were late because I stopped "
             "us to eat."),
        ],
        "old": [
            ("*", "Anokid", "THE DRY CISTERN",
             "We found {A} today at the bottom of the dry cistern under the cedar roof at the old camp in the woods, eleven "
             "days after {A_he} went missing. {A_His} leg was bent under {A_him}, so {A_he} must have fallen in and been "
             "unable to climb out, and the spores down there took {A_him} while {A_he} waited for help. The walls are furred "
             "white now, and {A} was rooted into the stone with the growth coming out of {A_his} mouth. {B} climbed down the "
             "ladder with a wet cloth over {B_his} face and stayed only long enough to touch {B_his} {A_rel}'s hand. "
             "Tomorrow {B} wants to be the one who seals the cistern, and I'm going to let {B_him}."),
            ("*", "Anokid", "THE ROOT CELLAR",
             "We found {A} today in the root cellar under the kitchen hut at the old camp in the woods, nine days after "
             "{A_he} went missing. A white mat of growth covered the shelves, the potatoes and {A}, who was sitting against "
             "the far wall. {B} knew {A} by the shoulders and by {A_item} lying in the mould, and when the spores rose in "
             "the lamplight {B} backed up the steps and shut the hatch. I had sent two people past that hut on the fourth "
             "day, and I told them not to bother with the cellar."),
        ],
        "enemy": [
            ("W", "Anokid", "THE ASH STILL WARM",
             "We found {A} today in the cold fire pit in the clearing at Seraphite Camp, except that it wasn't cold. The "
             "Scars had cut {A_his} throat and then burned the body on their fire, and the ash was still warm when we got "
             "there, so they did it this morning. {B} pulled {B_his} {A_rel} out of the ashes with {B_his} bare hands and "
             "burned both palms doing it. {Medic} has wrapped the hands in wet cloth, and {B} has been sitting up holding "
             "them in a bowl of water. If we had come by the ridge path instead of the shore, we would have smelled that "
             "fire, and I chose the shore."),
            ("W", "Anokid", "UNDER THE WHISTLE POST",
             "We found {A} today at Seraphite Camp, under the whistle post on the ridge, and the Scars had strangled {A_him} "
             "with a bowstring. They had nailed {A}'s WLF armband to the post above {A_his} head and drawn their circle on "
             "{A_his} forehead in ash. The bowstring had cut so deep into the neck that {B} had to pick it out of the skin, "
             "and then {B} scrubbed the ash off {B_his} {A_rel}'s forehead with spit and a sleeve until the skin was red. "
             "{B} wants to go back up that ridge for the Scars who did it, and tonight I want it too."),
            ("S", "Anokid", "THE PRAYER {A} DIDN'T FINISH",
             "We found {A} today in the prayer hall at Seraphite Camp, on the bare floor. The Wolves had shot {A_him} in the "
             "back while {A_he} knelt there to pray, and {A_his} hands were still folded under {A_him}. {B} knelt in the "
             "same place, in {A}'s blood, and finished the prayer for {B_his} {A_rel}. I will tell the Elders myself, "
             "because they will want to hear it from someone who was there."),
            ("S", "Anokid", "THE SKIFF THEY DIDN'T HOLE",
             "We found {A} today at the boat landing at Seraphite Camp, among the overturned skiffs, with a rifle round in "
             "the chest and a dog bite in one leg. The Wolves came in from the water and must have caught {A} as {A_he} "
             "tried to push off in one of the skiffs, because {A_his} hands were still closed round the oar. {B} took off "
             "{B_his} own cloak, wrapped {B_his} {A_rel} in it and laid {A_him} in the one skiff the Wolves had not holed, "
             "and we rowed {A} home in it. If I had sent a boat to the landing on the first day instead of searching the "
             "paths, {A} might have rowed home on {A_his} own."),
        ],
        "fall": [
            ("*", "Anokid", "UNDER THE ROPE BRIDGE",
             "We found {A} today at the bottom of the gully under the rope bridge at the old camp in the woods, fifty feet "
             "down among the ferns. One of the hand ropes had frayed through, and when {A} put {A_his} weight on it, the "
             "bridge twisted and dropped {A_him} onto the rocks. Both legs and the back were broken. {Medic} thinks {A} "
             "lived for a while, because there were marks in the moss where {A_he} had tried to drag {A_himself} toward the "
             "stream. {B} climbed down on a rope tied round {B_his} waist and sat with {B_his} {A_rel} in the ferns until we "
             "could get a stretcher down. Every one of us used that bridge on the day of the raid, and nobody looked at the "
             "ropes."),
            ("*", "Anokid", "THE TOP TERRACE",
             "We found {A} today at the foot of the herb terraces at the old camp in the woods. {A} slipped on the loose "
             "stones of the top terrace, went over the retaining wall and landed head first two terraces below. {B} found a "
             "sprig of thyme crushed in {A}'s fist and has kept it in {B_his} pocket all day. Nobody did this to {A}, and "
             "that is harder to bear than if somebody had."),
        ],
    },
}

MAPS["Houses"] = {
    "art": "the",
    "sites": [
        "the garage of the blue house",
        "the porch with the rotted swing",
        "the back fence with the ivy",
        "the cellar stairs of the corner house",
        "the kitchen with the table still set",
        "the nursery with the mobile of paper birds",
        "the attic hatch above the landing",
        "the sedan abandoned in the driveway",
        "the bathroom with the full tub",
        "the dining room under the chandelier",
        "the tool shed behind the vegetable patch",
        "the vaulting wall between the gardens",
        "the glass door with the faded curtains",
        "the street lamp at the end of the row",
    ],
    "raid": [
        ("*", "win", "OVER THE VAULTING WALL",
         "We won at the Houses today, and when it was over my own count was {k}. {A} and {B} carried the supplies out "
         "over the vaulting wall between the gardens, because the trucks were parked on the next street: two crates of "
         "tins, a sack of salt and a bundle of cloth. Coming down off the wall, {A} slipped and split {A_his} chin open "
         "on the stones, and {B} sat on the bumper of the truck holding a rag on it and laughing at the noise {A} made. "
         "Tonight {medic} put four stitches in {A_his} chin. I don't like how easy {k} felt today."),
        ("*", "win", "FOUR CHINA PLATES",
         "We won at the Houses and came home with three crates of tins, a can of lamp oil and, because of {B}, four "
         "china plates. They were on the table still set for four in one of the kitchens, and {B} wrapped each plate in "
         "a shirt and carried them home in the space where {B_he} could have packed more tins. {A} called it a waste of "
         "a pack the whole way back. Tonight {cook} served supper on the plates to the four people who had been out the "
         "longest, {A} was one of them and ate slowly off a plate with blue flowers round the edge. We need tins more "
         "than plates, but I'm not going to be the one who tells {B} that."),
        ("*", "win", "THE BOX IN THE ATTIC",
         "We won at the Houses today. The supplies alone were worth the trip: tinned meat, two sacks of flour and a box "
         "of bandages still in their wrappers. While the others loaded the trucks, {A} and {B} climbed through the attic "
         "hatch above the landing, because {B} had seen a cardboard box up there on the way in. It held children's "
         "clothes, folded and wrapped in plastic: three coats, four pairs of boots and a stack of wool socks. Tonight "
         "the kids lined up in the mess hall to try everything on, and the smallest boots went to a child who has been "
         "walking around in rags tied over both feet. {B} sat pairing socks long after the kids had gone to bed. Staying "
         "behind those twenty minutes was a risk, and I'd take it again for those boots."),
        ("*", "loss", "THE CELLAR STAIRS",
         "We lost at the Houses, and {B} came home with a leg broken so badly that the bone came out through the skin "
         "below the knee. {B_He} fell down the cellar stairs of the corner house while running for cover, and {A} "
         "carried {B_him} back up those stairs on {A_his} shoulders and all the way to the trucks, with {B_his} foot "
         "swinging loose at every step. Tonight {medic} pulled the bone back into line on the kitchen table while four "
         "of us held {B} down, and all we had to give for the pain was a leather strap to bite on. {A} knelt at the end "
         "of the table the whole time and kept {B}'s head still between {A_his} hands. I went down {dn} times out there "
         "and had to be dragged back up each time, and every one of those times somebody was carrying me instead of "
         "fighting."),
        ("*", "loss", "BEHIND THE KNEE",
         "We lost at the Houses today, and {A} came home with a deep blade wound across the back of {A_his} knee that "
         "cut through the big tendon there. {Medic} says the tendon has pulled up into {A_his} thigh and can't be sewn "
         "back with what we have, so {A} will limp for months, maybe longer. {A} sat on the infirmary bed tonight trying "
         "to bend {A_his} leg and watching it not move. We brought nothing home. {A} asked me if {A_he} will still be "
         "allowed to go out on raids, and I told {A_him} yes, and I don't know if that's true."),
        ("*", "loss", "THE WATER IN THE TUB",
         "We lost at the Houses today, and {B} came home with a split scalp that had been under dirty water. {A} saw {B} "
         "knocked backwards into the bathroom with the full tub, head first, and hauled {B_him} out by the collar while "
         "{B} was still choking. The cut runs from the hairline to the crown, and that water had been standing in the "
         "tub for twenty years. {Medic} scrubbed the wound with boiled water and salt until {B} screamed into a folded "
         "towel, and says that if a fever comes in the next two days, it will be a bad one. We have no antibiotics, "
         "because they were in the crates we didn't win. {A} has been sitting by the bunk all evening with a bucket, "
         "because {B} keeps bringing up the water {B_he} swallowed. I kept sending people into those houses for an hour "
         "after the raid was already lost."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BEHIND THE WORKBENCH",
             "We found {A} today in the garage of the blue house at the Houses, behind the workbench. {A} had dragged the "
             "vice and the shelving across the floor to make a wall and hidden behind it, and it hadn't been enough, because "
             "the infected came over the top. {B} went in on {B_his} knees with the lamp low, took {A_item} from beside "
             "{B_his} {A_rel} and came out again, and then shut the garage door on {A}, because {B} didn't want anyone "
             "carrying {A} home in the state {A} was in. I agreed with {B}. {B_He} asked me to come back with {B_him} in a "
             "few days to bury {A} properly, and I said I would."),
            ("*", "Anokid", "THE NURSERY",
             "We found {A} today in the nursery at the Houses, on the floor under the mobile of paper birds. The cot had "
             "been shoved against the wall, so {A} had fought there, and the Runners had won. {B} sat down in the rocking "
             "chair by the window and held {A_item} against {B_his} chest until {B_he} could breathe properly again. I sat "
             "on the floor next to the chair, because I didn't know what else to do, and I still don't."),
        ],
        "turned": [
            ("*", "Anokid", "BEHIND THE GLASS DOOR",
             "{B} put {A} down today at the Houses, behind the glass door with the faded curtains, because {A} had turned. "
             "We heard a soft, steady knocking on the glass, and when {B} pulled the curtain back, {A}'s face was pressed "
             "against the pane on the inside, grey, {A_his} jaw working, still wearing {A_his} own scarf. {B} stood there "
             "with the glass between them for as long as {B_he} dared, and I let {B_him}, even though the knocking was "
             "getting louder and drawing more of them from the street. Then {B} opened the door and did it in the doorway. I "
             "should have done it for {B}. I offered, and {B} pushed my hand off the hatchet."),
            ("*", "Anokid", "THE PORCH SWING",
             "{B} put {A} down this morning on the porch of one of the Houses, because {A} had turned. The Runner was "
             "sitting in the rotten porch swing, rocking on the one chain that still holds, and {B} knew {A_his} boots "
             "before {B_he} saw the face. {A} must have sat down there when the fever started, so that we would see {A_him} "
             "from the street. {B} did it quickly and wouldn't let me help. I wish we had come a day sooner."),
        ],
        "old": [
            ("*", "Anokid", "THE ATTIC HATCH",
             "We found {A} today in the attic of one of the Houses, lying between the rafters with the cordyceps grown "
             "through {A_him} into the boards. {B} pushed the hatch open from the ladder and a breath of spores came down "
             "over {B_him}, with a sweet smell like fruit going bad. Through the hatch {B} could see {A_item} beside {A_his} "
             "hand, grown over like the rest, and could not make {B_himself} reach for it. {B_He} closed the hatch and came "
             "down the ladder coughing. We burned the clothes {B} had on before {B_he} came inside, and {medic} is listening "
             "to {B_his} chest every hour tonight. {A} climbed up there to get away from the infected, and I keep thinking "
             "about how long {A} waited in the dark for us."),
            ("*", "Anokid", "IN THE BATHTUB",
             "We found {A} today in the bathroom of one of the Houses, sitting upright in the full tub with grey growth over "
             "{A_him} like moss, {A_his} mouth open. {A} must have climbed into the tub to hide behind the curtain. {B} "
             "stood in the doorway for a minute and said {B_his} {A_rel}'s name very quietly, and then we left. On the first "
             "day I opened that bathroom door myself, saw the curtain drawn and didn't pull it back."),
        ],
        "enemy": [
            ("W", "Anokid", "ON THE STREET LAMP",
             "We found {A} this morning at the Houses, hanging from the street lamp at the end of the row. The Scars had "
             "broken both of {A_his} hands before they hung {A_him}, and tucked one of their whistles into {A_his} collar. "
             "{B} walked straight down the middle of the street to reach {A}, with every window in the row looking down at "
             "{B_him}, and I followed with my rifle up, sure we were walking into an ambush. Nobody shot at us. {B} climbed "
             "the lamp post and cut the rope with one hand while holding {A} with the other. I don't know why they let us "
             "take {A}, and I'd feel better if I did."),
            ("W", "Anokid", "IN THE VEGETABLE PATCH",
             "We found {A} this morning at the Houses, face down in the vegetable patch behind the tool shed with three Scar "
             "arrows in {A_his} back. There was a half-full sack of potatoes beside {A_him} and dirt under every one of "
             "{A_his} fingernails, so {A} had gone into that garden to dig up something to bring home, and the Scars shot "
             "{A_him} while {A_he} {A_was} digging. {B} turned {B_his} {A_rel} over and cleaned the dirt off {A_his} face "
             "with {B_his} thumb, very slowly, and then filled the rest of the sack before we left. We ate those potatoes "
             "tonight because we had nothing else. I couldn't eat mine."),
            ("S", "Anokid", "THE KITCHEN WITH THE TABLE SET",
             "We found {A} today in the kitchen of one of the Houses, pinned to the wall with a bayonet through {A_his} "
             "shoulder and shot afterwards. The Wolves had left the old table set around {A_him}, plates and cups, with a "
             "dog's tooth pushed into the wood beside the blade, so that we would see it all the moment we came in. {B} "
             "pulled the bayonet out and lowered {B_his} {A_rel} to the floor, and then sat among the green plates and said "
             "the Prophet's prayer for the dead from beginning to end, slowly, while I stood at the door and watched the "
             "street. It is a long prayer. I wanted {B} to hurry, and I'm ashamed of that."),
            ("S", "Anokid", "PAINT ON THE SEDAN",
             "We found {A} today at the Houses, lying under the sedan abandoned in the driveway, shot twice. The Wolves had "
             "painted a red wolf's head across the sedan's windscreen and smeared the same paint on {A}'s cheeks, and they "
             "had cut {A_item} off {A_his} belt and left it on the bonnet for us to find. {B} wiped the paint off {B_his} "
             "{A_rel}'s face with {B_his} sleeve before {B_he} would let anyone lift {A}, and it took a long time because "
             "the paint had dried. The Wolves wanted us angry, and I am. I will pray about it tonight, because I don't want "
             "to lead anyone out tomorrow feeling like this."),
        ],
        "fall": [
            ("*", "Anokid", "THROUGH THE DINING ROOM FLOOR",
             "We found {A} this morning at the Houses, in the crawl space under the dining room, with {A_his} neck broken. "
             "The rotten floorboards had given way under {A}, and {A} had fallen through with the arms of the old chandelier "
             "coming down on top. No infected had been near. {B} climbed down into the crawl space and carried {B_his} "
             "{A_rel} out into the light alone, and when we got outside {B_he} kicked the porch rail until it broke. A fall "
             "through a floor. After everything {A} came through, it was a floor. I'm so angry about it that I can't sleep, "
             "and my being angry doesn't help {B} at all."),
            ("*", "Anokid", "THE COPING STONES",
             "We found {A} today at the Houses, at the foot of the vaulting wall between the gardens, under the coping "
             "stones that had come off the top. {A} had been climbing over the wall when the top row gave way, and the "
             "stones came down with {A_him} and broke {A_his} back. {B} pulled the stones off with {B_his} bare hands, "
             "faster than I could help, while something moved in the house behind us. {B_He} found {A_item} first and then "
             "{A}. By the time we had {A} out, two of {B}'s fingernails were torn off, and {B} didn't notice until {medic} "
             "cleaned {B_his} hands tonight. {B} wants to go back tomorrow and pull the rest of that wall down with a rope, "
             "and I'm going with {B_him}."),
        ],
    },
}

MAPS["Hospital"] = {
    "art": "the",
    "sites": [
        "the east ward with the beds in rows",
        "the pharmacy cage with the bent bars",
        "the lobby atrium under the broken skylight",
        "the morgue corridor with the drawers open",
        "the ambulance bay with the nose-down van",
        "the operating theatre with the lamp still hanging",
        "the maternity ward with the rows of cots",
        "the stairwell between four and five",
        "the cafeteria with the sealed vending machines",
        "the radiology room with the lead door",
        "the chapel with the fallen cross",
        "the intensive care bay behind the glass",
        "the loading dock with the laundry carts",
        "the generator room in the basement",
    ],
    "raid": [
        ("*", "win", "THE PHARMACY CAGE",
         "We won at the Hospital today, and after the fight {B} got into the pharmacy cage behind the bent bars, where "
         "one row of shelves at the back had never been touched. {B} squeezed through the gap and handed everything out "
         "to {A}: three boxes of gauze, a bag of bandages and twenty-four brown bottles. Tonight {medic} sorted the "
         "bottles on the mess table and found antibiotics, painkillers and something for fevers among them. {B} scraped "
         "the skin off both shoulders squeezing through those bars and didn't notice until supper. The infirmary is "
         "stocked for the first time since we got here, and nobody touches those bottles without {medic} saying so."),
        ("*", "win", "GREEN HOSPITAL TROUSERS",
         "We won at the Hospital today, and {A} came home in a pair of green hospital trousers, because {A_his} own were "
         "torn open from knee to hip on the frame of the broken skylight in the atrium. The cut underneath needed nine "
         "stitches, and {A} sat through them with the green trousers rolled up to {A_his} thigh. {B} has been calling "
         "{A} 'doctor' all evening and asking {A_him} about every ache, and the kids joined in at supper. We also "
         "brought back a crate of tins, two bags of bandages and a box of syringes still in their wrappers. Nobody "
         "laughed this hard all last week, so I'm letting it go on."),
        ("*", "win", "LAUNDRY CARTS FULL OF SUPPLIES",
         "We won at the Hospital today, and we pushed the supplies out in two laundry carts from the loading dock, "
         "because there was too much to carry. {B} found the carts and rubbed the wheels with grease from the lift motor "
         "so they wouldn't squeal. We brought back tins, four trunks of dressings and a sack of oats. {A} rode the last "
         "cart down the ramp of the loading dock like a child and scraped the skin off one of {A_his} elbows, and I "
         "didn't stop {A_him}. After the week we've had, I'd let {A_him} do it again."),
        ("*", "loss", "A BLADE IN THE MORGUE CORRIDOR",
         "We lost at the Hospital today. Out of the {dn} times I hit the floor out there, {A} got me back on my feet "
         "twice, and the second time a blade caught {A} in the stomach while {A_he} {A_was} bent over me in the morgue "
         "corridor. {B} kept both hands pressed on the wound all the way home in the truck, with {A}'s blood running out "
         "between {B_his} fingers. Tonight {medic} opened the wound wider to look inside and says the blade missed the "
         "bowel, but with no antibiotics in the stores, a fever is what we watch for now. {A} got hurt because I kept "
         "going down, and today I was the weakest one we had out there."),
        ("*", "loss", "AN ARROW THROUGH THE LUNG",
         "We lost at the Hospital today, and {A} took an arrow through the top of {A_his} lung near the stairwell "
         "between four and five. {A} coughed blood into {B}'s lap the whole way home while {B} held the shaft still with "
         "both hands, so that it would not move inside {A_him}. Tonight {medic} cut the arrow out and says the lung has "
         "collapsed on that side, and that {A} will breathe with half a chest for weeks if the wound doesn't go bad "
         "first. We came home with nothing. I kept us in that fight long after we should have pulled back, because I "
         "thought we were close, and we weren't."),
        ("*", "loss", "ON THE ROOF UNTIL DARK",
         "We lost at the Hospital today, and {A} and {B} did not reach the trucks with the rest of us. {B} had an arrow "
         "through {B_his} foot and could not run, so when we pulled out they went up the stairwell instead of down and "
         "hid on the roof until dark, with the {enemy} still in the building below. I waited at the trucks three hours "
         "past the time we should have left, and they came limping out of the dark with {A} carrying {B} on {A_his} "
         "back. Tonight {medic} cut the arrowhead out of {B}'s foot; it had gone between two bones and out through the "
         "sole. I was ready to leave without them. Ten more minutes and I would have."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "A BED IN THE EAST WARD",
             "We found {A} today in a bed in the east ward of the Hospital, one bed in a long row, lying on {A_his} side as "
             "if {A} had lain down to sleep. There was a bandage on {A_his} leg that I knew was one of ours, so {A} was hurt "
             "and must have lain down to rest for a minute and fallen asleep. Stalkers came down the row and found {A} in "
             "the bed. {B} took the top sheet from the next bed and wrapped {B_his} {A_rel} in it without lifting the "
             "blanket to look, and carried {A} down the east stairs alone. I tied that bandage. I tied it at the trucks and "
             "told {A} it would hold until we got home."),
            ("*", "Anokid", "BEHIND THE AMBULANCE",
             "We found {A} today in the ambulance bay of the Hospital, behind the van that lies nose-down in the bay. The "
             "gunfire from the raid had drawn Runners in from the streets, and they caught {A} there. {A_His} hand was still "
             "closed on {A_item}, and {A_his} fingers were bitten almost to the bone, so {B} lifted them off one at a time. "
             "We drove right past the ambulance bay on the way home that day, and nobody looked behind the van."),
        ],
        "turned": [
            ("*", "Anokid", "THREE BREATHS",
             "{B} put {A} down today in the operating theatre at the Hospital, because {A} had turned. It was sitting in the "
             "surgeon's chair under the lamp that still hangs from one wire, with its head to one side. {B} knew {A}'s coat "
             "by the tear on the sleeve, and then knew the sound {A} used to make when frightened, a high catch in the "
             "throat. With the chair between them, {B} said {A}'s name and waited three breaths before ending it. On the way "
             "home I asked why three, and {B} said one wasn't enough and ten would have broken {B_him}. I've taken {B} off "
             "the duty list for three days, and anyone who argues can come to me."),
            ("*", "Anokid", "THE CHAPEL WITH THE FALLEN CROSS",
             "{B} put {A} down this morning in the Hospital chapel, because {A} had turned. A Runner was standing bent over "
             "by the fallen cross, shaking, and we didn't know who it had been until it turned round. One side of the face "
             "was bitten away, but the other side was still {A}'s. {B} didn't pray; {B_he} said {A}'s name once and finished "
             "it before it reached us. I was closer, and I let {B} go first."),
        ],
        "old": [
            ("*", "Anokid", "THE MATERNITY WARD",
             "We found {A} today at the back of the maternity ward in the Hospital, by the nurses' station, rooted into the "
             "floor. The cordyceps had grown out of {A_his} chest in a column all the way to the ceiling tiles, and the cots "
             "in their rows were white with it. {B} stood in the doorway with a wet cloth over {B_his} face and saw {A_item} "
             "on the floor just short of the growth, and went in fast, picked it up and came out again holding {B_his} "
             "breath. Then {B} coughed for an hour. Tonight {medic} has {B} sleeping alone in the infirmary to watch for "
             "signs, and I'm sitting outside the door."),
            ("*", "Anokid", "THE GENERATOR ROOM",
             "We found {A} today in the generator room in the basement of the Hospital, sitting against the old generator "
             "with grey strands grown from the back of {A_his} head into the metal. {A} had gone down there to hide where "
             "nothing would hear {A_him}, and in the dark and the damp the cordyceps had grown fast. {B} stayed in the "
             "doorway only long enough to be sure. Tonight I have to tell everyone at supper that we left {A} down there."),
        ],
        "enemy": [
            ("W", "Anokid", "UNDER THE BROKEN SKYLIGHT",
             "We found {A} today in the Hospital, hanging from the frame of the broken skylight over the atrium by the "
             "entrance. The Scars had cut {A_him} open and strung {A_him} up there, high enough that the only way to reach "
             "the rope was from the second-floor landing. {B} climbed up and cut it, and {A} fell two floors into the broken "
             "glass with a crash that went through the whole building. The Clickers came out of the corridors at the sound, "
             "and I think that was what the Scars had wanted all along: not only the body, but the noise of us taking it "
             "down. {B} got {A} onto {B_his} back and ran anyway while I held the stairs. Isaac asked me tonight whether it "
             "was worth it. It was, and if he asks me again I'll say the same."),
            ("W", "Anokid", "BEHIND THE LEAD DOOR",
             "We found {A} today in the radiology room of the Hospital, shut in behind the heavy lead door with one Scar "
             "arrow in {A_his} chest and one of their whistles laid on top of {A_him}. The door has no handle on either "
             "side, and {B} spent twenty minutes feeling along the frame until {B_he} found the release lever above it. The "
             "inside of the door was covered in scratches and blood from {A_his} fingers, so {A} had lived in there for a "
             "long time after the arrow. Nobody could have heard {A} through that much lead. I said that to {B} on the way "
             "home to comfort {B_him}, and it only made it worse."),
            ("S", "Anokid", "THE PHARMACY FLOOR",
             "We found {A} this morning on the pharmacy floor in the Hospital, with a Wolf rifle round through {A_his} cheek "
             "and spilt pill bottles all around {A_him}. {A} must have gone back behind the bent bars of the pharmacy cage "
             "for medicine, because the children have been coughing for a week, and the Wolves had been waiting there. There "
             "were dog prints in the spilt pills. {B} wrapped {B_his} {A_rel} in the blanket from the nearest bed, and then "
             "knelt and gathered every bottle {B_he} could find, because that was what {A} had died for. We brought home "
             "nineteen bottles, and {medic} says six of them are the right kind. Six bottles for {A}. I keep doing that sum "
             "and it never comes out right."),
            ("S", "Anokid", "IN THE LAUNDRY CART",
             "We found {A} today on the loading dock of the Hospital, in one of the laundry carts, with {A_his} wrists and "
             "ankles bound with wire. The Wolves had left a card on {A_his} chest with a wolf scratched on it in pencil. {B} "
             "cut the wire with pliers, very slowly, because it had sunk into the skin, and then pushed the cart with {A} in "
             "it all the way down the road to where the boats were waiting, because {B_he} would not let anyone carry {A} "
             "like a sack. It took us half the day. On the boat I burned the card in the brazier while {B} watched, and then "
             "{B} asked me to say the sea-prayer with {B_him}. I have said the sea-prayer many times, and tonight my voice "
             "would not hold through it."),
        ],
        "fall": [
            ("*", "Anokid", "NO RAIL ON THE TURN",
             "We found {A} this morning at the bottom of the Hospital stairwell, four floors below the turn between four and "
             "five where the rail is gone. {A} must have been coming down in the dark and missed the turn. {B} found {A} on "
             "the landing with one hand still closed round {A_item}. I've walked that turn on every raid at the Hospital, "
             "and I always tell people to keep a hand on the wall there. I never told {A}."),
            ("*", "Anokid", "A CHAIR IN THE LIFT DOOR",
             "We found {A} this morning at the bottom of the lift shaft in the Hospital, lying on the roof of the lift car "
             "among the old cables. The doors on the fourth floor had been propped open with a chair, so {A} had tried to "
             "climb down the cables to get past whatever was on the stairs. Those cables are thick with old grease, and "
             "{A}'s palms were torn open where {A_he} had tried to hold on. {B} climbed the stairs to the fourth floor "
             "afterwards and kicked the chair out of the doorway so the doors would close. I think {A} was trying to get "
             "home to us faster, and that's what I keep coming back to."),
        ],
    },
}

MAPS["Train Station"] = {
    "art": "the",
    "sites": [
        "the ticket hall under the dead departure board",
        "the platform with the derailed carriage",
        "the baggage cage with the unclaimed suitcases",
        "the signal box above the tracks",
        "the footbridge with the missing planks",
        "the waiting room with the bolted benches",
        "the newspaper kiosk with the shutter down",
        "the stationmaster's office with the brass clock",
        "the tunnel mouth at the end of platform two",
        "the freight yard with the tank wagons",
        "the cafe with the stacked chairs",
        "the lost property room",
        "the stairs down to the lower platform",
        "the sleeper carriage with the curtains drawn",
    ],
    "raid": [
        ("*", "win", "THE DEPARTURE BOARD",
         "We won at the Train Station today and came home with forty tins of beans and soup and a dozen packs of "
         "cigarettes from behind the shutter of the newspaper kiosk. While we were loading, {A} stood under the dead "
         "departure board in the ticket hall and read the old destinations out loud in an announcer's voice, and {B} "
         "laughed so hard {B_he} had to sit down on a suitcase. At supper the kids made {A} do it three more times. "
         "Forty tins is four days of food, and the cigarettes will trade for more. Tomorrow {A} does the trading, "
         "because nobody can say no to {A_him} after that voice."),
        ("*", "win", "A CRATE OF CLEAN DRESSINGS",
         "We won at the Train Station today, and I put down {k} of the {enemy} before it was over. We came home with a "
         "crate of clean dressings and two boxes of tinned meat. {A} carried the dressings home on {A_his} lap the whole "
         "way so nothing could crush them, and tonight the first of them went on the cut along {B}'s forearm."),
        ("*", "win", "THE VIOLIN IN THE SUITCASE",
         "We won at the Train Station today, and when the fighting was over {A} and {B} went through the forty suitcases "
         "in the baggage cage one by one. Most held old clothes, which we took for patching, but {B} found a violin in "
         "one, wrapped in a sweater, with all four strings still on. One of the older ones in {camp} played in an "
         "orchestra before the outbreak, and after supper {A} put the violin in those hands. They shook for the first "
         "few minutes and then stopped shaking. Half of {camp} came out to listen, and nobody went to bed until the "
         "strings went out of tune. We brought home nine days of tins as well. Whenever we come home with enough, I'm "
         "going to ask for that music."),
        ("*", "loss", "THE MISSING PLANKS",
         "We lost at the Train Station today, and on the footbridge with the missing planks {B} put a foot through a "
         "gap. The splintered edge opened {B_his} thigh from the knee almost to the hip before {A} caught the strap of "
         "{B_his} pack and hauled {B_him} back up. {Medic} picked eleven splinters out of that cut tonight and closed it "
         "with twenty-eight stitches. I'm the one who sent us over that bridge."),
        ("*", "loss", "A KNIFE NEAR {A}'S KIDNEY",
         "We lost at the Train Station today, and {A} came home with a knife wound low in the back, near the kidney. {A} "
         "went down in the corridor of the sleeper carriage, and {B} pulled {A_him} into a berth and held a pillow "
         "against the wound until we could get {A_him} out. Tonight {A} is passing blood, and {medic} says that means "
         "the blade reached the kidney and that the next two days will decide it. We brought home nothing, so there is "
         "nothing to give {A} for the pain but the last half bottle of spirit. {B} has sat by the cot all night, wetting "
         "{A}'s lips with a rag. I lead these raids, and tonight all I can do for {A} is wait."),
        ("*", "loss", "{A} LAID OPEN ABOVE THE EAR",
         "{A} came home from the Train Station today with the scalp laid open above the ear, and it happened because of "
         "me. I went down {dn} times, and the last time {A} dragged me in behind the stacked chairs in the cafe and took "
         "a blade to the side of the head doing it, deep enough that the bone showed. {B} got us both out, and we came "
         "home with nothing. {A} keeps telling me it was worth it, and I don't agree."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "PLATFORM TWO",
             "We found {A} today on platform two at the Train Station, sitting against the derailed carriage, and Clickers "
             "had killed {A_him}. {B} followed a trail of blood up the steps from the tunnel mouth on {B_his} hands and "
             "knees, because the light was bad and {B_he} didn't want to lose it. {A} had gone into the tunnel after the "
             "raid to hide from the infected the noise had brought in, and Clickers nest in that tunnel. {Medic} thinks {A} "
             "crawled out of there alive and lasted hours on the platform. {A} was holding {A_item} against {A_his} chest so "
             "tightly with both hands that we couldn't open the fingers, so we carried {A} home with it. {B} walked beside "
             "{A} the whole way with a hand on {A_his} knee. We stopped searching that first night to wait for daylight, and "
             "{A} spent those hours bleeding on the platform."),
            ("*", "Anokid", "{A} IN THE LOST PROPERTY ROOM",
             "We found {A} today in the lost property room at the Train Station, among the old umbrellas and coats, and a "
             "Stalker had killed {A_him}. {A} hid there after the raid because the room has one door to watch, but the "
             "Stalker was already behind the shelves. {B} covered {B_his} {A_rel}'s face with a child's coat, the cleanest "
             "thing in the room. That room was on our list for the first day of the search, and I moved it to the second."),
        ],
        "turned": [
            ("*", "Anokid", "{A} ON THE YELLOW LINE",
             "We found {A} today on the lower platform at the Train Station, walking along the yellow line at the edge, one "
             "foot in front of the other, and {A} had turned. {B} knew the walk and the coat from the top of the stairs. {A} "
             "was bitten in the freight yard on the way back from the raid and hid it from us for two days, sleeping in "
             "{A_his} coat with the sleeve pulled down, and then went back to the station alone when the fever started. {B} "
             "said {A}'s name across the platform, and the thing stopped and turned its head, and {B} did the rest quickly "
             "while I held the stairs. If I had made everyone show me their arms that first night, {A} would not have walked "
             "that line alone."),
            ("*", "Anokid", "{A} IN THE SIGNAL BOX",
             "We found {A} today barricaded inside the signal box above the tracks at the Train Station, and {A} had turned. "
             "We heard the screaming from the platform, and {B} knew the voice before anyone else did. {A} had dragged a "
             "cabinet across the door from inside, so {A} must have felt the bite take hold and shut {A_himself} in to keep "
             "it away from whoever came looking. {B} climbed the iron stairs, worked the door open a hand's width at a time, "
             "and did what had to be done with a knife. When {B_he} came down, {B_he} had {A}'s blood up to the elbows, and "
             "{B_he} asked me to wash {B_his} hands, because {B_he} couldn't make them work. I scrubbed them for a long "
             "time. I called off the search early on the first night because I was tired, and {A} was still {A} then."),
        ],
        "old": [
            ("*", "Anokid", "THE SLEEPER CARRIAGE",
             "We found {A} today in the sleeper carriage at the Train Station, behind the drawn curtains of a berth, ten "
             "days after {A_he} went missing. The fungus had grown over {A} until {A_he} {A_was} only a white shape on the "
             "bunk, with growths in rows along the blanket where {A_his} legs were. Bloody bandages on the floor showed that "
             "{A} had been hurt and had climbed into that berth to heal and wait for us. The carriage was thick with spores, "
             "and when {B} drew back the curtain {B_he} breathed in once by mistake before the cloth was over {B_his} face. "
             "{B} has been coughing all evening while {medic} watches {B_him}. We searched the train on the first day and "
             "skipped that carriage because the curtains were drawn and it looked untouched. I made that call."),
            ("*", "Anokid", "THE TUNNEL MOUTH",
             "We found {A} today a hundred yards inside the tunnel mouth at the end of platform two at the Train Station, "
             "lying in a pale mat of fungus that covers the rails, and {A} had been dead for days. Spores were rising slowly "
             "out of {A_his} open mouth in the lamplight. {A} was limping after the raid and must have taken the tunnel "
             "because it is the shortest way home along the rails, and the mat starts just past where the light ends. {B} "
             "stood at the edge of the growth and said {B_his} {A_rel}'s name into the dark once, and could go no further "
             "than that. We could not bring {A} home. {A} asked me that morning whether the tunnel was safe, and I said I "
             "had never heard otherwise."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} OUT OF THE SIGNAL BOX",
             "We found {A} today hanging by the ankles from the window of the signal box above the tracks at the Train "
             "Station, and the Scars had opened {A_his} belly and let it hang down over the rails. {A} had climbed into that "
             "signal box after the raid to watch the line for our two missing scouts, because it is the highest point in the "
             "station, and the scouts walked in the next morning without a scratch. {B} found the blood on the tracks first, "
             "followed it to {A}, and went up the signal box stairs to cut the rope. {B}'s hands were shaking so badly that "
             "{B_he} sliced {B_his} own palm to the bone on the knots and never noticed until {medic} grabbed {B_his} wrist "
             "at the bottom. I'm writing all of it down because the whole post should know what the Scars do to the ones "
             "they catch, and because I'm the one who said somebody should watch from up there."),
            ("W", "Anokid", "{A} IN THE WAITING ROOM",
             "We found {A} today in the waiting room at the Train Station, tied with bowstring to one of the bolted benches, "
             "with three Scar arrows in {A_his} chest. {A} had stayed behind after the raid to cover two of ours who were "
             "carrying a wounded friend out, and both of them made it home because {A} kept the Scars looking the other way. "
             "{B} sat down on the next bench beside {B_his} {A_rel} and took a long time to start on the knots, and then "
             "worked them loose one by one instead of cutting them. I stood at the door with my back to the room. I chose "
             "{A} to cover them because {A} was the best shot we had, and I'd choose the same again, and I hate that I "
             "would."),
            ("S", "Anokid", "UNDER THE KIOSK SHUTTER",
             "We found {A} today under the shutter of the newspaper kiosk at the Train Station, and the Wolves had done it. "
             "They pushed {A} half under the kiosk and pulled the steel shutter down hard on {A_his} legs so {A_he} could "
             "not move, and then one of them shot {A_him} through the head. A torn dog's collar lay on the floor beside "
             "{A_him} and {A}'s knife was red to the handle, so {A} had killed one of their dogs first. {B} lifted the "
             "shutter and lay down on the tiles beside {B_his} {A_rel} for a while before we could lift {A} out. {A} went "
             "back for the good bow we left on the platform, because I said aloud that we could not afford to lose it."),
            ("S", "Anokid", "THE CLOCK IN THE STATIONMASTER'S OFFICE",
             "We found {A} today in the stationmaster's office at the Train Station, sitting against the wall under the "
             "brass clock with a Wolf patch pinned through the skin of {A_his} cheek. They had shot {A_him} in the stomach "
             "and left {A_him} to die slowly, and then they had wound the old clock and set it going, so that whoever found "
             "{A} would hear it ticking. {B} reached up and stopped the hands with {B_his} thumb, and then pulled the patch "
             "out of {B_his} {A_rel}'s cheek and threw it in the cold stove. We carried {A} to the boats on a door and said "
             "the Prophet's words over {A} on the water. The Wolves could only have taken {A} alone on that platform, and "
             "{A} was alone because I sent the others home ahead with the wounded."),
        ],
        "fall": [
            ("*", "Anokid", "THE FOOTBRIDGE WITH THE MISSING PLANKS",
             "We found {A} today on the rails under the footbridge at the Train Station, with {A_his} neck broken. {A} went "
             "over that bridge in the dark after the raid, because it was the quickest way back to the platform where we had "
             "left the medical bag, and {A_his} foot went through a gap where the planks are missing. {B} sat between the "
             "rails holding {B_his} {A_rel}'s head straight in both hands. I knew about those missing planks and never said "
             "a thing."),
            ("*", "Anokid", "{A} IN THE FREIGHT YARD",
             "We found {A} today in the freight yard at the Train Station, crushed between a tank wagon and the buffers at "
             "the end of the track. {A} had gone to the freight yard after the raid for the drums of oil we had seen there, "
             "and the wagon's rusted brake must have let go while {A} was working at the valve between the wagons. It rolled "
             "only a few feet, and that was enough. {B} spent an hour trying to push the wagon back by hand, then with a "
             "crowbar, then with {B_his} shoulder, until {B_his} palms were torn open and {B_he} couldn't close {B_his} "
             "fingers. It took six of us and a jack to move it. {A} was the one who told me those drums were worth the risk, "
             "and I agreed because I wanted the oil."),
        ],
    },
}

MAPS["Downtown"] = {
    "art": "",
    "sites": [
        "the bank lobby with the vault door ajar",
        "the bus lanes with the stalled articulated bus",
        "the fountain square gone green",
        "the parking garage's third ramp",
        "the tram wire alley",
        "the pawn shop with the grille half raised",
        "the newsstand on the corner of the avenue",
        "the sunken subway entrance",
        "the department store's mannequin floor",
        "the hotel doorway with the revolving door stuck",
        "the traffic light still ticking over",
        "the office tower's fire stairs",
        "the courthouse steps",
        "the shuttered cinema with the marquee letters",
    ],
    "raid": [
        ("*", "win", "A PHOTOGRAPH OF A DOG",
         "We won Downtown today, and {k} of {enemy} were mine before they had nobody left to send. Besides the meat and "
         "rice, {A} came out of the bank vault with a framed photograph of somebody's dog, and nobody, {A} included, can "
         "explain why. {B} teased {A} about it the whole way home. The photograph hangs by the mess hall door now, and "
         "people touch the frame on their way in. I'll take a strange day like this over the days we come home bleeding."),
        ("*", "win", "A SUITCASE IN THE STALLED BUS",
         "We won Downtown today, and in the stalled bus in the bus lanes {A} found a suitcase under the back seat with a "
         "medical kit inside: suture thread, scissors, two rolls of tape and a bottle of iodine, still sealed. The drop "
         "was two crates of tinned fish and a sack of oats. {B} carried the kit home inside {B_his} coat, holding it "
         "against {B_his} chest so the iodine would not break. {Medic} unpacked it on the infirmary table and checked "
         "every item against the list inside the lid. That suture thread means {medic} can stop sewing people up with "
         "fishing line, and I would have traded the fish for it."),
        ("*", "win", "WOOL COATS FOR EVERYONE",
         "We won Downtown today, and on top of the drop {A} and {B} carried home a whole rail of wool coats from the "
         "department store. The coats were on the mannequin floor, still in their plastic covers, because nobody had "
         "wanted to spend long enough among those mannequins in the dark to take them. {A} found out why when {A_he} "
         "swung at the first one and then laughed at {A_himself} for it. There are thirty-one coats, more than we have "
         "people, so the spares went to the stores for trading. Tonight everybody at supper sat in a new coat with the "
         "tags still on, and {B} wore two. The drop was tinned beans and lamp oil, a week of each, and I want to go back "
         "for the rest of that floor."),
        ("*", "loss", "{A}'S ANKLE ON THE THIRD RAMP",
         "We lost Downtown today, and {A} came home with an ankle turned so far round that the foot pointed sideways. "
         "{B} carried {A} out from the third ramp of the parking garage on {B_his} back. I went down {dn} times myself, "
         "and each time somebody ran out to get me up. {Medic} pulled the ankle straight tonight with {A} biting on a "
         "belt. The stores have three days left, and by first light I'll know who can still go out."),
        ("*", "loss", "AN ARROW IN THE HIP",
         "We lost Downtown today, and {A} came home with an arrowhead buried in the hip bone. The shaft snapped when {B} "
         "tried to pull it out on the avenue, so tonight {medic} had to cut down to the bone with nothing to make {A} "
         "sleep, while two of us held {A_his} legs. {A} kept apologising to {medic} for kicking. We came home with "
         "nothing at all, and the kids are on half bowls tomorrow. I keep asking myself why I didn't pull us out sooner."),
        ("*", "loss", "TWO FINGERS IN THE REVOLVING DOOR",
         "We lost Downtown today and came home with nothing, and {A} lost two fingers in the hotel's revolving door. The "
         "door jammed, the edge of a glass panel caught {A_his} left hand against the frame, and by the time {B} hauled "
         "it back with a rope, the two smallest fingers were hanging by the skin. {Medic} cut them off tonight while {B} "
         "held the wrist down. {A} keeps telling everyone {A_he} can still hold a knife, and tomorrow I have to decide "
         "whether that's true."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE FOUNTAIN SQUARE",
             "We found {A} today at the edge of the fountain square Downtown, dead, with one hand hanging in the green "
             "water. Runners had run {A} down in the open after the raid. {B} read the scuffs on the paving and could tell "
             "that {A} made it halfway across the square, much farther than I would have guessed. {A} had gone back for the "
             "sack of salt we left behind, and the sack lay split open beside {A_him}, with the salt spilled across the "
             "stones. {B} sat on the rim of the fountain next to {B_his} {A_rel} and wiped the blood off {A_his} face with "
             "the edge of {B_his} sleeve. We'll fetch {A} with the cart tomorrow, because there are too many Runners in the "
             "square today to carry {A} out by hand. I left that salt behind, and somebody had to go back for it."),
            ("*", "Anokid", "AGAINST THE VAULT DOOR",
             "Clickers killed {A} in the front hall of the bank Downtown, and we found {A_him} today sitting against the "
             "vault door, facing out. {A} had gone back after the raid for the bag of bandages we left in the vault, and the "
             "Clickers found {A} by the sound of {A_his} breathing in that echoing room. {A_He} had pulled the bag into "
             "{A_his} lap and folded {A_his} arms over it, so the Clickers had to go through {A_his} arms first. {B} "
             "unfolded the arms and took the bandages out, because {B} knew that was why {A} had held them, and we carried "
             "them home along with {A}. {Medic} has been using them in the infirmary all evening. {A} kept those bandages "
             "for us with {A_his} last strength, and I keep thinking it should have been my strength, not {A_his}."),
        ],
        "turned": [
            ("*", "Anokid", "THE PAWN SHOP GRILLE",
             "{B} put {A} down today in the pawn shop Downtown, behind the grille that has been half raised for years. {A} "
             "had turned and was knocking against the guitars on the wall, and the strings kept ringing, so {B} heard {A} "
             "from the street before seeing anything. {A_He} had gone into the shop after the raid to bandage a bite on the "
             "forearm, and the bandage was still on, neat and tight, because {A} was good at that. {B} waited outside the "
             "grille until {B_he} {B_was} sure of the coat and the walk, then ducked under and went in with the hatchet. A "
             "minute later {B} came out and wouldn't let anyone else look inside. That is all I know, and all I want to "
             "know."),
            ("*", "Anokid", "THE REVOLVING DOOR",
             "{B} put {A} down today in the revolving door of the hotel Downtown, where {A} had got trapped after turning. A "
             "Runner was walking round and round inside the door, pushing it, and {B} watched it go round three times before "
             "{B_he} {B_was} sure it was {A}. Then {B} put {B_his} shoulder to the glass to stop the door and used the knife "
             "through the gap. {A} had been bitten after the raid and gone into the hotel to wait it out alone, without "
             "telling anyone. Afterwards {B} broke a glass panel to get {A} out and cut {B_his} wrist on it badly enough "
             "that {medic} put in six stitches. I'd have gone in with {B}, and {B} wouldn't let me."),
        ],
        "old": [
            ("*", "Anokid", "AMONG THE MANNEQUINS",
             "We found {A} on the mannequin floor of the department store Downtown, standing among the plastic figures and "
             "so grown over with white that you couldn't tell {A} from them. {B} knew {A} only by the red lace on the left "
             "boot, which {B} had given {A} when {A}'s own broke. Spores hung over the whole floor, so {B} stayed only long "
             "enough to be sure. We aren't going back for the body, and I'm ashamed of how relieved I am about that."),
            ("*", "Anokid", "THE SUBWAY STAIRS",
             "{A} is in the sunken subway entrance Downtown, sitting halfway down the stairs and grown into the concrete, "
             "and we can't bring {A_him} out. The walls down there are thick with fungus, and the air was so full of spores "
             "that the lamp light went orange. {A} had gone down the stairs after the raid because the street was full of "
             "infected and the stairs were the only place out of sight. {B} saw {A}'s face in the white and set a small "
             "stone on {A_his} knee, which is what {A} used to do for anyone we lost. {B_He} came back up coughing, and "
             "{medic} has kept {B} in the storeroom on {B_his} own since. Nobody is going down those stairs, and I'll tell "
             "the whole camp why at supper."),
        ],
        "enemy": [
            ("W", "Anokid", "THE COURTHOUSE STEPS",
             "The Scars hung {A} head-down from the pillars of the courthouse Downtown and opened {A_him} up for the whole "
             "street to see, with their circle painted on the pillar beside {A_him}. {A} had gone back for the water "
             "purifier we left at the fountain, the only one we have, and the purifier was gone too. {B} walked up the steps "
             "in full view of every window and cut {B_his} {A_rel} down, and did not hurry, because {B_he} said {A} had been "
             "stared at long enough. Nobody shot at {B}. Either the Scars had already gone or they let {B} do it, and I "
             "don't know which frightens me more. We're boiling every cup of water again starting tonight, and I'm angrier "
             "about the purifier than I want to be."),
            ("W", "Anokid", "UNDER THE CINEMA MARQUEE",
             "We found {A} today hanging under the cinema marquee Downtown with an arrow through each thigh, and the Scars "
             "had moved the letters above {A_him} to spell WLF DOG. {A} had gone back after the raid for the box of morphine "
             "we left behind. {B} cut the cord and caught {A_him} on the way down, as if the fall could still hurt {A}. The "
             "morphine was gone. {A} died for a box the Scars took anyway, and I'm the one who put it on the list."),
            ("S", "Anokid", "THE NEWSSTAND CHAIR",
             "We found {A} today at the newsstand Downtown, where the Wolves had sat {A_him} in the vendor's chair with a "
             "rifle laid across {A_his} knees, as a joke for whoever came. {A} had been shot twice in the back, and their "
             "dog had been at {A_his} legs afterwards. {A_He} had gone back after the raid for the Elder's prayer book, "
             "which fell out of a pack during the fight. {B} took the rifle off {A}'s knees and threw it down the drain, "
             "then lifted {A} out of the chair in both arms. The prayer book was inside {A_his} coat, buttoned in, and the "
             "Wolves had never looked. I will carry the book back to the Elder myself in the morning and tell the Elder what "
             "it cost."),
            ("S", "Anokid", "TWO PATCHES IN THE TRAM WIRE ALLEY",
             "{B} found {A} today in the tram wire alley Downtown with two Wolf patches sewn to {A_his} chest through the "
             "skin. Somebody had cut across the marks of faith on {A_his} cheeks with a knife, to cross them out. {A} had "
             "gone back after the raid to look for {B}, who was late getting back, and {B} came home an hour later by "
             "another road. {B} cut the stitches one by one with a fish knife so the patches would not tear {A_his} skin any "
             "more than they had, and said the Prophet's words over {A} in the alley and again at the village gate. We will "
             "bury {A} at dawn, and the patches went into the fire. {B} went looking for {A} today knowing that {A} died "
             "looking for {B}, and I can't think of anything to say that would help."),
        ],
        "fall": [
            ("*", "Anokid", "THE NINTH FLIGHT",
             "{A} died at the bottom of the fire stairs in the office tower Downtown, after going over the edge at the ninth "
             "flight, where looters stripped the rail years ago. {A_He} had gone into the tower after the raid to get away "
             "from the infected drawn in by the shooting, and climbed the stairs in the dark because the noise kept "
             "following {A_him} up. {B} found {B_his} {A_rel} at the bottom of the shaft with {A_item} broken on the "
             "concrete beside {A_him}. No infected had touched {A}, and no enemy either, only a missing rail. {B} gathered "
             "every piece of {A_item} into a cap and carried it home that way. I've walked those stairs myself, and somebody "
             "should have strung a rope across that gap months ago, and that somebody was me."),
            ("*", "Anokid", "OFF THE THIRD RAMP",
             "{A} walked off the end of the third ramp in the parking garage Downtown in the dark, and we found {A_him} this "
             "morning in the bus lane below. The wall at the end of that ramp fell away years ago, and there is nothing "
             "there to stop you. {A} had gone back after the raid to look for {B}, who lost the rest of us on the way out, "
             "and {A} had no light, because {B} was carrying our only lamp. {B} got home safe an hour later by the other "
             "road. It was {B} who found {A} this morning, and {B} keeps telling everyone that {A} went back for {B_him}. "
             "It's true, and nothing I say makes it less true."),
        ],
    },
}

MAPS["Jackson Suburbs"] = {
    "art": "",
    "sites": [
        "the cul-de-sac under three feet of snow",
        "the playground with the swing chains frozen stiff",
        "the snowed-in garage with the sled on the wall",
        "the gate wall with the empty watchtower",
        "the stranded school bus at the end of the road",
        "the porch with the stack of split firewood",
        "the kitchen with the iced-over window",
        "the mailbox row with the numbers painted over",
        "the stable behind the last house",
        "the frozen creek bridge",
        "the church hall with the stacked cots",
        "the woodshed lean-to",
        "the snowplough buried to its blade",
        "the attic with the drying herbs",
    ],
    "raid": [
        ("*", "win", "MILK POWDER FOR THE LITTLE ONES",
         "We won at Jackson Suburbs, and I put {k} of the {enemy} down myself. We carried home a crate of tools, a sack "
         "of rice and twelve tins of milk powder, and {medic} took the milk straight to the infirmary for the youngest "
         "children. {B} turned an ankle in a pothole on the way back to the trucks, so {A} carried {B_him} the last two "
         "hundred yards piggyback, and {B} laughed the whole way and called it the best part of the day. Tonight the "
         "little ones in the infirmary had warm milk before bed. This is the first day this week I feel I've earned my "
         "bowl."),
        ("*", "win", "THE WHEELBARROW",
         "We won at Jackson Suburbs, and there was more than the trucks had room for, so {A} found an old wheelbarrow "
         "with a flat tyre in one of the garages and we pushed the last two crates out to the road in it. {B} insisted "
         "on pushing. The flat tyre pulled the barrow to the left the whole way, so {B} wrestled it along in a slow "
         "curve while {A} walked beside {B_him} giving advice nobody had asked for. The crates held tinned fish and "
         "dried beans, enough for six days of full bowls. Tonight {B} patched the tyre with a piece cut from an old boot "
         "so the barrow can come with us next time. Six days of full bowls is the best news I've written in here for a "
         "while."),
        ("*", "win", "HOT WATER FOR ONCE",
         "We won at Jackson Suburbs, and afterwards {A} and {B} emptied a woodshed behind one of the houses: dry split "
         "wood, stacked to the roof years ago and never burned. {Cook} has been rationing fuel for two weeks, so tonight "
         "there was a full fire under the big pot and hot water left over for washing. {B} washed {A}'s hair in a bucket "
         "while {A} complained about the soap in {A_his} eyes. That wood will last us nine days."),
        ("*", "loss", "THE KNEE ON THE BRIDGE",
         "We lost at Jackson Suburbs today. On the creek bridge {A} was hit across the knee with a hammer, and the "
         "kneecap broke into pieces you can feel moving under the skin. {B} carried {A} on {B_his} back down the bank "
         "and along the creek bed to the trucks, which took twenty minutes, and {A} screamed every time {B} slipped on a "
         "stone. {Medic} has splinted the leg straight and says the knee may never bend properly again. We have no "
         "painkillers left, so {A} has been biting on a rolled belt since we got home, and {B} sat on the floor beside "
         "the cot humming until {A} fell asleep. I believed the next person we sent in would turn it round, and the one "
         "after that, right up until we had nobody left at the trucks."),
        ("*", "loss", "TWO FINGERS FOR {A}",
         "We lost at Jackson Suburbs, and {B} lost two fingers saving {A}. When one of the {enemy} swung a blade at "
         "{A}'s neck, {B} grabbed it by the edge, and it cut through the two outer fingers of {B_his} left hand down to "
         "the bone. {Medic} took both fingers off at the knuckle tonight, because there was nothing left to sew back on. "
         "{A} held {B}'s other hand through all of it and kept saying thank you, quietly, over and over, until {B} told "
         "{A_him} to stop. The last of the {dn} times I went down today, it was {B} who dragged me back up, with that "
         "hand already wrapped in a rag."),
        ("*", "loss", "A PIPE ACROSS THE FACE",
         "We lost at Jackson Suburbs, and {A} may lose {A_his} left eye. Near the playground one of the {enemy} hit {A} "
         "across the face with a length of pipe, which broke the cheekbone and split the skin from the eyebrow to the "
         "ear. {B} pulled {A} behind the swings and held the cut closed with both hands until we reached the trucks. "
         "{Medic} put twenty-two stitches in it tonight, but the eye is swollen shut and full of blood, and nobody can "
         "say yet whether {A} will see out of it again. {B} has been spooning water into the corner of {A}'s mouth, "
         "because the left side of the jaw won't open. {A} asked me tonight whether it was worth it, and I told {A_him} "
         "the truth, which is that we came home with nothing."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BLOOD IN THE CUL-DE-SAC",
             "We found {A} in the cul-de-sac at Jackson Suburbs, and the infected had got to {A_him} before we did. The "
             "shooting from the raid had drawn them out of the houses all round, and {A} must have run straight into them on "
             "{A_his} way back to the trucks. A trail of blood went from one garage door to the mailboxes, where {A_he} "
             "fell. {B} turned {B_his} {A_rel} over, saw the bites on {A_his} neck and arms, and was sick in the gutter. "
             "Then {B_he} wiped {B_his} mouth and asked for help to lift {A}, because {B_he} would not leave {A_him} in the "
             "street for another night. We drove past the end of that cul-de-sac yesterday and heard a noise. I'm the one "
             "who said it was only a dog."),
            ("*", "Anokid", "THE LENGTH OF THE BUS",
             "We found {A} today in the school bus at the end of the road at Jackson Suburbs. {A} had climbed in to hide "
             "from Clickers and pulled the front door shut, but the emergency door at the back was broken open, and they "
             "came in that way. There was blood on every seat from the back to the front, so {A} fought them down the whole "
             "length of the bus. {B} sat in the seat across the aisle for a long time with {A_item} in {B_his} hands, and "
             "then asked me to leave, so I waited outside with the others and listened to {B_him} talking to {B_his} {A_rel} "
             "through the broken windows. Tonight {B} asked me to wake {B_him} before dawn so {B_he} can wash {A} "
             "{B_himself} before anyone else sees {A_him}, and I said I would."),
        ],
        "turned": [
            ("*", "Anokid", "BY THE SWINGS",
             "We found {A} in the playground at Jackson Suburbs, and {A} had already turned into a Runner. {B} knew {A} from "
             "the jacket, the one with the torn pocket {B} sewed up last week. When {B} called {A}'s name, the head snapped "
             "toward us and the thing ran straight at {B_him}. {B_He} brought it down with a pipe and kept hitting long "
             "after it had stopped moving, until I pulled {B_him} off by the shoulders. {B_His} knuckles are split open "
             "where {B_he} hit the frame of the swings, and {medic} bandaged them tonight while {B} stared at the wall. {A} "
             "was bitten within a day of going missing, so the search was over before it started, and I let {B} hope for six "
             "days."),
            ("*", "Anokid", "BEHIND THE WOODPILE",
             "We found {A} in the woodshed lean-to at Jackson Suburbs, and {A} had turned. The bite was on the back of "
             "{A_his} hand, under the glove, so {A} must have known since the first night and kept going anyway. {B} heard "
             "the sound first, a wet choking from behind the woodpile, and knew what it meant before {B_he} saw the face. "
             "But {B} couldn't lift the axe. I did it with {B} holding the shed door shut behind us, and it took me two "
             "blows because my hands were shaking. Afterwards {B} pulled the glove off and kissed {B_his} {A_rel}'s hand "
             "above the bite. It was my hand on the axe, and I would rather it was mine than {B_hers}."),
        ],
        "old": [
            ("*", "Anokid", "THE LADDER PULLED UP",
             "We found {A} today in the attic with the drying herbs at Jackson Suburbs, eleven days after {A_he} went "
             "missing, and the cordyceps had grown through {A_him} into the rafters. {A} had pulled the ladder up behind "
             "{A_him}, which is why nobody thought to look up there. {B} climbed onto my shoulders to push the hatch open, "
             "breathed the air and dropped back down coughing, because the attic was thick with spores. We had one mask, so "
             "{B} put it on, went up alone and came down with {A_item} and a bundle of dried yarrow that {A} had cut and "
             "tied while {A_he} still could. {Medic} washed the yarrow three times and says it can be used. {A} was up there "
             "gathering medicine for us while we stood in the street below shouting {A_his} name."),
            ("*", "Anokid", "UNDER THE PLOUGH BLADE",
             "We found {A} today under the blade of the old plough truck at Jackson Suburbs, nine days after {A_he} went "
             "missing, and the cordyceps had grown out of {A_him} into the ground. A bite on {A_his} calf was tied off with "
             "a strip of shirt, so {A} knew what was coming, and {A_he} crawled into the gap under the blade where nobody "
             "would walk into {A_him} by accident. With a stone {A_he} had scratched {B}'s name into the paint of the blade, "
             "and nothing else. {B} traced the letters with one finger through the mask and would not let me pull {B_him} "
             "away until the filter started to clog. I stopped the search on the fifth day so the crew could rest, and I'd "
             "like to know who I thought I was protecting."),
        ],
        "enemy": [
            ("W", "Anokid", "THE EMPTY WATCHTOWER",
             "We found {A} this morning in the watchtower on the gate wall at Jackson Suburbs, and the Scars had killed "
             "{A_him} there. They hanged {A_him} from the rail and opened {A_his} stomach, the way they do to any of us they "
             "catch, and they turned the body to face the road we would come in on. {B} climbed the ladder and cut the rope, "
             "and held {B_his} {A_rel} tight against {B_his} chest so the body would not drop to the ground. The blood under "
             "the tower was still wet. {A} was alive at first light, while we stood at the FOB gate arguing about whether "
             "the road was safe enough, and I was the one arguing that we should wait."),
            ("W", "Anokid", "THE PORCH WITH THE FIREWOOD",
             "We found {A} on the porch with the stack of split firewood at Jackson Suburbs, two days after {A_he} went "
             "missing. The Scars caught {A_him} there, beat {A_him} with something heavy, probably a length of that same "
             "firewood, and then cut {A_his} throat. {A_His} hands were still tied in front with a strip of Scar cloth, and "
             "{B} chewed through the knot because {B_his} hands were shaking too hard to use a knife. Someone had carved a "
             "whistle into the porch rail, which is how the Scars sign their work. The sergeant wants a patrol out after "
             "them tomorrow, and I'm going to ask Isaac to let me lead it."),
            ("S", "Anokid", "THE COTS IN THE CHURCH HALL",
             "We found {A} in the church hall at Jackson Suburbs, dead on one of the cots where the Wolves had kept {A_him}. "
             "{A_His} wrists were tied to the frame, and {A_his} face was so swollen that {B} only knew {A_him} by the old "
             "cut on {A_his} chin. The Wolves had questioned {A} for at least a day, because two empty water bottles and a "
             "plate of bones lay on the floor beside the cot, and then they shot {A_him} once in the head and left. {B} "
             "untied the ropes and rubbed {B_his} {A_rel}'s wrists as if the blood could still come back into them. We were "
             "searching the houses across the street that same afternoon. I keep asking myself what {A} told them about the "
             "village, and I am ashamed that it is the first thing I asked."),
            ("S", "Anokid", "UNDER THE CREEK BRIDGE",
             "We found {A} under the creek bridge at Jackson Suburbs, shot twice in the back. The Wolves must have caught "
             "{A_him} on the bridge as {A_he} ran for the road home, because there was blood on the planks above, and the "
             "body had rolled down the bank into the reeds, where the water hid it. We crossed that bridge on the first day "
             "of the search. {B} went down the bank, lifted {A} out of the water and held {B_his} {A_rel} across {B_his} "
             "knees while I said the Prophet's words, because {B} could not get through them. {A}'s pack was still on "
             "{A_his} back with the dried fish and the bandages inside. We walked right over {A} on that bridge, and not one "
             "of us looked down."),
        ],
        "fall": [
            ("*", "Anokid", "THE LADDER IN THE STABLE",
             "We found {A} in the stable behind the last house at Jackson Suburbs, under the hayloft. {A} had climbed up "
             "there to hide from the infected the shooting brought in, and when a rotten rung broke on the way down {A} fell "
             "backwards across the edge of a stall door. {Medic} says {A_his} back broke on it. {A_He} dragged {A_himself} "
             "two yards to the water trough on {A_his} elbows, and {A_his} fingers were still hooked over its rim. {B} held "
             "{A}'s hand the whole way home on the cart. Nobody caught {A} and nobody shot {A}. A rotten ladder did it, and "
             "I don't know who to be angry with."),
            ("*", "Anokid", "THE PIT IN THE GARAGE",
             "We found {A} today at the bottom of the inspection pit in the garage with the sled on the wall at Jackson "
             "Suburbs. The pit had been covered with old boards, and they broke under {A}, so {A_he} fell six feet onto "
             "concrete and broke both ankles. {A_He} could not climb out on those legs. There were scratch marks on the pit "
             "walls as high as {A} could reach, and {A_he} had wrapped {A_himself} in an old tarp against the cold. {Medic} "
             "thinks {A} lived two nights down there. {B} climbed into the pit, sat beside {B_his} {A_rel} and did not come "
             "up for an hour. We searched that street on the first afternoon and never opened that garage, because the door "
             "was stuck and I said it would be empty."),
        ],
    },
}

MAPS["Suburbs"] = {
    "art": "the",
    "sites": [
        "the cul-de-sac with the abandoned minivan",
        "the three-car garage with the open workshop",
        "the back porch with the broken barbecue",
        "the kitchen with the bay window",
        "the mailbox row with the tilted boxes",
        "the basement rec room with the pool table",
        "the master bedroom with the sealed closet",
        "the trampoline in the overgrown yard",
        "the above-ground pool full of green water",
        "the playroom with the plastic kitchen",
        "the neighbour's hedge with the gap",
        "the driveway with the basketball hoop",
        "the front lawn with the realtor's sign",
        "the shed behind the cedar fence",
    ],
    "raid": [
        ("*", "win", "A BALL THAT BOUNCES KNEE HIGH",
         "We beat the {enemy} at the Suburbs today, and {k} of them went down to me. Along with the flour and tinned "
         "tomatoes, {B} took the flat basketball from the driveway with the hoop, and {A} spent the evening patching it "
         "with a bicycle tube and glue so the kids would have something to throw that isn't a stone. It bounces knee "
         "high. I'm glad that for once we brought home something besides food."),
        ("*", "win", "OPEN HOUSE OVER THE BUNKROOM",
         "We won at the Suburbs today and brought home five sacks of tins, a box of candles and two good mattresses tied "
         "on top of the load. {A} also brought back the realtor's sign from the front lawn, OPEN HOUSE in red letters a "
         "foot high, and nailed it over the bunkroom door before anyone could argue. {B} has a split lip from the raid "
         "and laughed so hard at the sign that the lip opened again, and {medic} had to put a third stitch in it. The "
         "tins will feed {camp} for six days, and the mattresses went to the two oldest of us, who have been sleeping on "
         "boards. I want to go out again tomorrow while everyone still has the strength to laugh."),
        ("*", "win", "{A} ON THE TRAMPOLINE",
         "We won at the Suburbs today and came home loaded with tins and blankets. Before we left, {A} climbed onto the "
         "old trampoline in the overgrown yard and bounced on it for a full minute with blood still drying on {A_his} "
         "chin, while {B} stood underneath telling {A_him} to stop being stupid, and then climbed up too. I'm writing it "
         "down because nobody has heard either of them laugh like that in weeks."),
        ("*", "loss", "THE POOL WALL BURST",
         "The above-ground pool at the Suburbs burst under {B} today, and the raid went as badly as that. {B} had "
         "climbed onto its edge to get over the fence, and the rotten wall split and threw {B} and a flood of green "
         "water into the fence posts. {B}'s forearm hit a post and broke so badly that the bone came through the skin, "
         "and {A} pulled {B} out of the mud by the collar and held the arm together with both hands until we got {B_him} "
         "away. We lost and brought home nothing. {Medic} set the bone tonight and says the open wound is full of pool "
         "slime, so the next three days will decide whether {B} keeps the arm. That wound needs boiled water and clean "
         "cloth every few hours, and we have one bar of soap left."),
        ("*", "loss", "{A}'S KNEE",
         "We lost at the Suburbs today, after six hours out there and nothing to show for it. {A} and {B} went down the "
         "stairs of the house with the sealed closet together, tangled up with one of the {enemy}, and {A} landed at the "
         "bottom with {A_his} left leg folded under {A_him}. The knee came out of place and the kneecap split in two, "
         "and {B} dragged {A} out by the arms with two broken fingers of {B_his} own. Tonight {medic} pushed the knee "
         "back while {B} lay across {A}'s hips to hold {A_him} still, and then strapped the whole leg to a board. {A} "
         "will be on crutches until that knee heals. I need to stop telling people it will be an easy day."),
        ("*", "loss", "{B} BREATHING THROUGH THE WOUND",
         "I went down {dn} times at the Suburbs today, and each time somebody dragged me back through the gap in the "
         "neighbour's hedge and got me up again. We lost all the same. The last one to drag me was {B}, and while {B_he} "
         "did it one of the {enemy} put a blade into the back of {B_his} shoulder and twisted it. {A} carried {B} home "
         "on {A_his} back with the wound bubbling every time {B} breathed, which {medic} says means the blade went into "
         "the lung. {Medic} sealed it tonight with a square of oilcloth taped down on three sides, and {B} is sitting up "
         "in bed fighting for every breath. We brought home nothing. Every time somebody came back for me, that was one "
         "fewer of us fighting, and the last time it was {B} who paid for it."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} ON THE POOL TABLE",
             "We found {A} today in the basement rec room at the Suburbs, lying across the pool table with a cue still in "
             "{A_his} hand, and Clickers had killed {A_him}. {A} had gone down there after the raid to hide, because the "
             "noise of the fighting had brought infected into the street from every side and the basement had the only door "
             "with a lock. The Clickers were already waiting in the dark at the back. {A} broke the cue across the head of "
             "one of them before the rest reached {A_him}, and the green cloth of the table had soaked up so much blood it "
             "was nearly black. {B} took {A_item} from {A_his} belt and hung the broken cue back in the rack on the wall. We "
             "searched the street right above that basement and heard nothing, and I don't know whether {A} was still alive "
             "then."),
            ("*", "Anokid", "{A} UNDER THE MINIVAN",
             "We found {A} today under the abandoned minivan in the cul-de-sac at the Suburbs, and a Stalker had killed "
             "{A_him}. {A} must have crawled under the van to hide from the infected that came in after the raid, and the "
             "Stalker waited in the hedge until {A} moved. {B} saw the boots sticking out and knew them, and slid under on "
             "{B_his} back to pull {B_his} {A_rel} out, even though we all knew the Stalker could still be in that hedge. It "
             "was. It came out of the leaves while {B} was still under there, and I put it down with a hatchet two steps "
             "from {B}'s legs. {B} never stopped pulling. I should have ordered {B} out from under that van, and I didn't, "
             "because I wanted {A} out as badly as {B} did."),
        ],
        "turned": [
            ("*", "Anokid", "THE PLAYROOM",
             "We found {A} today in the playroom at the Suburbs, and {A} had turned into a Runner. It was standing at the "
             "plastic toy kitchen in the corner, knocking the toy pots together, and {B} knew {A_him} by the sagging "
             "shoulders and the green scarf {A} always wore. There was a bite in {A_his} forearm from going back to that "
             "house after the raid for the bag of children's clothes we had found there, because the kids in {camp} have "
             "grown out of everything. {B} stood in the doorway for as long as {B_he} could bear it and then went in with "
             "the hatchet held low. The bag of clothes was by the door, packed. We brought it home, and two kids are wearing "
             "those jumpers tonight, and I can't decide whether that makes it better or worse."),
            ("*", "Anokid", "{A} ON THE BACK PORCH",
             "We found {A} today on the back porch with the broken barbecue at the Suburbs, and {A} had turned. It was still "
             "wearing {A}'s jacket, and it turned towards the sound of {B}'s boots on the steps, and {B} knew {A_him} from "
             "the jacket and from nothing else. The bite was through the back of {A_his} neck, so {A} never saw what did it, "
             "most likely a Runner that came in after the raid. {B} and {A} had promised each other long ago that neither "
             "would let the other walk around like that, so {B} kept the promise with the hatchet, quickly. Afterwards {B} "
             "washed the hatchet in the water barrel and sat on the steps with it across {B_his} knees while we dug. If we "
             "had gone back for {A} that first night, {A} might have died as {A} instead of as that."),
        ],
        "old": [
            ("*", "Anokid", "THE CLOSET IN THE MASTER BEDROOM",
             "We found {A} today in the master bedroom at the Suburbs, standing in the closet among the old coats, and the "
             "cordyceps had rooted {A_him} to the floor where {A_he} stood. {A} had shut {A_himself} in there to hide from "
             "the infected after the raid, and the closet was already full of spores from the mould on its back wall. There "
             "was no mask on {A_his} face, because {A_he} gave {A_his} own to {B} that morning when the strap on {B}'s "
             "broke. {B} forced the door, stepped back twice from the smell, and then stood in the bedroom doorway wearing "
             "that same mask, unable to go closer or take it off. We painted a cross on the front door so nobody else opens "
             "that closet. I watched {A} hand over that mask at breakfast and never thought to fix the strap."),
            ("*", "Anokid", "THE SHED BEHIND THE CEDAR FENCE",
             "We found {A} today in the shed behind the cedar fence at the Suburbs, days after {A_he} went missing, and the "
             "cordyceps had grown out of {A_him} into the floorboards. {A} had been bitten on the hand and had wrapped it in "
             "a strip of {A_his} own shirt, so {A_he} knew for days and shut {A_himself} in that shed so that none of us "
             "would have to deal with it. The door was nailed shut from inside with four nails. The spores in there were so "
             "thick that {B} could not take a single step in, so {B} stood on the lawn and said {B_his} {A_rel}'s name "
             "through the gap in the door until {B_his} voice gave out. We burned the shed with {A} inside, because we could "
             "not carry {A} home and could not leave {A} like that. Earlier in the search we walked past that shed, saw the "
             "door was shut, and nobody tried it."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE BASKETBALL HOOP",
             "We found {A} today on the driveway with the basketball hoop at the Suburbs, hanging from the hoop by the "
             "wrists, and the Scars had cut {A_his} belly open while {A_he} hung there. Everything that came out had fallen "
             "into the old net under the rim. {B} climbed the pole, cut {B_his} {A_rel} down, and then pulled the net off "
             "the rim and buried what was in it in the flowerbed with {B_his} bare hands before anyone else came round the "
             "corner. {Medic} says from the blood on the driveway that {A} was alive for the cutting. {A} split off from us "
             "after the raid to check the houses on the next street for medicine, because two of the kids are sick and I had "
             "said in front of everyone that we needed medicine more than anything. I said it, and {A} went to get it. Fuck."),
            ("W", "Anokid", "A PLACE SET FOR {A}",
             "We found {A} today in the kitchen with the bay window at the Suburbs, sitting upright at the table with two "
             "Scar arrows in {A_his} chest and a plate, knife and fork laid out in front of {A_him}, as if for a guest. The "
             "Scars had tied {A_him} to the chair with a curtain cord so {A_he} would not slump. {B} saw {A} through the "
             "window from the street and ran in before any of us could stop {B_him}, and then cut the cord very slowly, "
             "holding {A} up with one arm so {A_he} would not fall onto the floor. {A} had gone back for the medical kit we "
             "dropped in that kitchen during the raid, because {medic} had nothing left for the cut on {B}'s hand that had "
             "gone bad. The kit was gone. I'm the one who dropped it."),
            ("S", "Anokid", "THE VICE IN THE GARAGE",
             "We found {A} today in the three-car garage at the Suburbs, laid across the workbench with {A_his} wrists "
             "crushed flat in the jaws of the old vice and a Wolf bullet in {A_his} temple. The Wolves had wanted something "
             "from {A} before they shot {A_him}, most likely the way to the village or the hours of our watches. {B} opened "
             "the vice slowly, a turn at a time, and held {B_his} {A_rel}'s hands in {B_his} own until they were warm from "
             "{B_his} skin. We do not know what {A} told them, so the Elders have doubled the watch on the landing for the "
             "next few nights. I sent {A} to scout that street alone because nobody else was fit to walk, and I knew the "
             "Wolves had been seen there."),
            ("S", "Anokid", "THE SIGN ON THE FRONT LAWN",
             "We found {A} today at the Suburbs, hanging by the neck from the frame of the realtor's sign on a front lawn, "
             "and the Wolves had put {A_him} there. They had stapled a paper drawing of a wolf to {A_his} chest, and {A_his} "
             "hands were tied behind {A_him} with wire, so {A_he} {A_was} alive when they lifted {A_him}. {A} had gone back "
             "to the Suburbs after the raid to look for {B}, who had been separated from us on the way out, and {B} walked "
             "into the village an hour after {A} left, unhurt. Today {B} cut the rope and caught {B_his} {A_rel} as {A_he} "
             "fell, and the sign came down with {A_him}. We burned the paper wolf on the lawn and carried {A} home between "
             "four of us. {B} is still holding the wire from {A_his} wrists. I counted heads at the boats and said out loud "
             "that {B} was missing, and {A} heard me say it."),
        ],
        "fall": [
            ("*", "Anokid", "THROUGH THE GARAGE ROOF",
             "We found {A} today on the oil-stained floor of the three-car garage at the Suburbs, under a heap of roof tiles "
             "and rotten rafters. {A} had climbed onto the garage roof after the raid to look over the fences, because "
             "{A_he} thought {A_he} had seen stove smoke from one of the houses and hoped it was somebody we could trade "
             "with. The roof gave way, and {A} fell fourteen feet onto the concrete and broke {A_his} back. There were no "
             "bites and no marks of the {enemy}, only the hole above. {B} lifted the tiles off {B_his} {A_rel} one by one "
             "and stacked them against the wall before {B_he} would let anybody touch {A}. The smoke came from a gutter "
             "fire, and I was the one who told {A} it might be traders."),
            ("*", "Anokid", "{A} IN THE GREEN POOL",
             "We found {A} today at the bottom of the above-ground pool at the Suburbs, under four feet of green water. {A} "
             "had gone back after the raid for the sack of tins that one of us dropped into that pool on the way out, "
             "because it held most of a week's food. Then {A_he} must have climbed in and been caught in the old pool cover "
             "that floats loose under the green and wraps round anything that moves. {B} saw {A_item} floating at the edge "
             "and went in up to the chest, feeling along the bottom with {B_his} feet until {B_he} found {B_his} {A_rel}. "
             "When {B_he} came out, {B_he} {B_was} green to the shoulders and wouldn't let anyone wash {B_him} until {A} was "
             "laid out on the grass. The tins were still on the bottom, and we brought them home. I wish I had never told "
             "anyone how many days of food were in that sack."),
        ],
    },
}

MAPS["Bookstore"] = {
    "art": "the",
    "sites": [
        "the poetry shelves at the back",
        "the cafe counter with the dead espresso machine",
        "the stock room with the stacked cartons",
        "the upstairs gallery with the iron rail",
        "the display window with the faded bestsellers",
        "the children's corner with the beanbags",
        "the rare books cage",
        "the spiral stair behind the register",
        "the reading nook under the dormer",
        "the loading door on the alley",
        "the staff kitchenette with the sagging fridge",
        "the cookbook aisle with the collapsed shelf",
        "the stairwell to the rooftop",
        "the flooded basement under the history section",
    ],
    "raid": [
        ("*", "win", "THE CAFE COUNTER",
         "We took the supplies at the Bookstore today, and the best thing we brought home was a box of tinned coffee "
         "that {A} found behind the cafe counter once the {enemy} had nobody left to send. {B} carried it all the way "
         "back on {B_his} shoulder, even with a deep cut across the other forearm that {medic} stitched as soon as we "
         "were home. With it came two sacks of flour, a crate of tinned beans and a bag of clean dressings, which is "
         "about eight days of food for {camp} if we stretch it. {Cook} made a pot of real coffee for the first time "
         "since we got here, and {A} drank three cups and talked half the night. I'm keeping the rest of that coffee for "
         "the days we come home empty."),
        ("*", "win", "THE FIRST EDITIONS WENT ON THE STOVE",
         "We won at the Bookstore today and came home with two crates of tinned meat, a box of candles and a sack of "
         "rare old books. After the fight, {B} broke open the rare books cage with the fire axe from the wall, tearing "
         "the skin off both palms on the handle, and {A} swept every book on the shelves into a sack, because {A} was "
         "sure somebody would trade food for them. Nobody will. So tonight we burned one of them in the stove to boil "
         "the water, and nobody was sorry. The tins and candles will keep the kitchen going for five days. I'm going to "
         "try that trade anyway, and if it fails, we'll have something to burn for a month."),
        ("*", "win", "UP THE SPIRAL STAIR",
         "We won the supplies at the Bookstore today. The {enemy} ran out of people to send before we did, and {k} of "
         "the ones who went down were mine. We came home with a crate of tinned food, a can of fuel and a bag of "
         "medicine, and {A} and {B} carried the fuel can between them the whole way, swapping hands every hundred steps. "
         "{A} has a cut across the back of the hand that opened it to the tendons, and {medic} says two fingers may "
         "never bend properly again. {B} wrapped it on the walk home and didn't let go of {A}'s wrist until we were "
         "through the gate. At supper {A} asked how many I'd put down, and when I told {A_him}, {A_he} stopped eating "
         "for a moment. I'm not proud of the number, but it's why we're eating tonight."),
        ("*", "loss", "TWO FINGERS OFF",
         "We lost the supplies at the Bookstore today, and {A} came home with two fingers crushed. A shelf came down on "
         "{A}'s right hand in the cookbook aisle during the fight, and the two middle fingers were flattened from the "
         "knuckle out. {B} wrapped the hand in {B_his} own shirt, and {A} walked home on {A_his} own feet. {Medic} took "
         "both fingers off at the knuckle tonight because there was nothing left to save, and {A} watched every cut. We "
         "came home with nothing, so supper was thin soup and half a biscuit each. Afterwards {A} asked me whether "
         "{A_he} could still go out with us once the hand heals. I told {A} yes, and I meant it."),
        ("*", "loss", "THE FLOODED BASEMENT",
         "We lost at the Bookstore today. I went down {dn} times and got dragged back up every time, and by the end I "
         "couldn't feel my left arm. {B} was hurt worse: {B_he} fell through the rotten floor into the flooded basement "
         "and came up with a broken collarbone and a gash down {B_his} shin to the bone. {A} went down after {B} and got "
         "{B_him} out by the jacket before {B_he} went under again. {B} has been coughing up dirty water all evening, "
         "and {medic} is worried about {B_his} lungs. We came home with nothing, so there's no medicine for that cough. "
         "If it turns into a fever, I want to be able to say we did everything we could, and right now I can't."),
        ("*", "loss", "{B}'S BROKEN HAND",
         "We lost the supplies at the Bookstore today, and {B} came home with {B_his} left hand broken in four places. "
         "One of the {enemy} caught {B} on the floor and stamped on the hand until the bones came through the skin on "
         "the back of it. {A} got to {B} and dragged {B_him} clear, and held the hand together in a rag the whole way "
         "home. {Medic} set the bones as well as anyone could without the right tools, but two of the fingers are "
         "already turning dark, and if they're still that colour in the morning they'll have to come off. We have no "
         "painkillers left at all, because we came home with nothing. {A} sat with {B} all evening, holding the good "
         "hand. Tomorrow we go out again, and I'm not coming home without painkillers."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "POETRY AT THE BACK",
             "{B} and I found {A} dead this morning among the poetry shelves at the back of the Bookstore, with an open book "
             "still lying on {A_his} chest. The infected had found {A} first. Two Clickers were still in the stock room "
             "behind the shelves, and we heard the clicking before we saw them, so we kept low and silent until they "
             "shuffled off. {A} had a torn trouser leg wrapped tight round a broken ankle, so {A} couldn't walk out, and had "
             "been hiding back there very still for two nights. The bites were on {A_his} neck and shoulder. {B} closed the "
             "book with a finger in the page and put it in {B_his} pocket next to {A_item} to read later. Clickers hunt by "
             "sound, and we spent the first night outside that building calling {A}'s name. I think that might be what "
             "brought them in."),
            ("*", "Anokid", "{A} AT THE GALLERY RAIL",
             "We found {A} dead in the main aisle of the Bookstore today, under the upstairs gallery, and it was the "
             "infected who killed {A_him}. There was a long dark smear from the iron rail down the shelves to the floor, so "
             "{A} went over the rail fighting, and there were bites on {A_his} arms and neck. The shooting from the raid had "
             "brought a pack of Runners in off the street, and they were still moving around upstairs while we were there. "
             "{B} came down the spiral stair slowly and covered {B_his} {A_rel} with a long coat from the hook in the cafe, "
             "then sat on the floor beside {A} until I pulled {B} up, because the Runners had heard us. {A} still had a full "
             "water bottle and two tins of food in {A_his} pack, so {A} was hiding up there waiting for us. We pulled out of "
             "that place too fast after the raid, and that was my call."),
        ],
        "turned": [
            ("*", "Anokid", "A RUNNER IN THE READING NOOK",
             "{A} had turned when we found {A_him} in the reading nook at the Bookstore, still sitting in the armchair with "
             "a paperback in both hands. The pages were moving under {A_his} thumbs, but {A} wasn't reading, and there was a "
             "bite through the side of {A_his} neck that had gone black. {B} knew the book by its torn corner, because {A} "
             "used to read it aloud on the long watch nights. Standing by the chair, {B} read the first line out loud so {A} "
             "would come up out of the chair toward the voice and it could be done quickly, and {B} did it with the knife "
             "while I watched the stairs. Then {B} took the book back and finished reading the page, sitting on the arm of "
             "the chair. {B} has the book under {B_his} pillow tonight. I'm the one who let {A} stay behind alone after the "
             "raid to search the back rooms for medicine."),
            ("*", "Anokid", "THE LOADING DOOR AT THE BOOKSTORE",
             "We found {A} at the Bookstore today, and {A} had turned. The loading door to the alley had been wedged shut "
             "from outside with a crowbar, and when we got close we heard something inside throwing itself against the "
             "steel. {B} knew what it was before we opened it. {A} came out on all fours, still in {A_his} own jacket, with "
             "the bite on {A_his} forearm black and split open, and went straight for the nearest sound, which was me. {B} "
             "ended it with one blow before it reached me. Somebody wedged that door to keep {A} in, maybe because {A} asked "
             "them to, and I want to know who. {B} wouldn't let anyone else help carry {A} out to the truck. I'm standing "
             "here tonight because {B} did that, and I can't look {B} in the face."),
        ],
        "old": [
            ("*", "Anokid", "{A} IN THE HISTORY SECTION",
             "We found {A} today in the history section of the Bookstore, more than a week after {A} went missing, and the "
             "cordyceps had already grown through {A_him}. {A} was standing in the flooded part of the floor, up to the "
             "waist in black water, fixed to a shelf by fungus that had grown out of {A_his} back and across the spines of "
             "the books. {B} told me afterwards that every title on that shelf was about a war, because {B} had read them "
             "all rather than look at {A}. We searched that floor on the second day, but the water was too deep at that end "
             "and we turned back. We burned the room before we left, the way we always do, and {B} asked to be the one who "
             "lit it. If we had waded through on the second day, there might still have been something of {A} to bring home."),
            ("*", "Anokid", "THE RARE BOOKS CAGE, SHUT",
             "{B} and I found {A} today inside the rare books cage at the Bookstore, eleven days after {A} went missing, and "
             "we couldn't bring {A} home. The cage was bolted from the inside, so {A} must have locked {A_himself} in to "
             "hide from the infected after the raid, in the one corner of the building where spores had been growing for "
             "years. The air there was so thick that we stood at the bars with our masks pulled tight and didn't open it. "
             "{A} was sitting on the floor with a book on one knee, and a pale growth had spread over {A_him} and over the "
             "covers around {A_him}. {B} held the bars and wouldn't let go until I pulled {B_his} hands off them one at a "
             "time. I told {B} not to break that lock, and I'd tell {B} the same again, but I'm not proud of it."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} IN THE DISPLAY WINDOW",
             "We found {A} in the front display window of the Bookstore, where the Scars had put {A_him} on show. {A_He} had "
             "been sat up among the faded books and cut open from the chest down, and a sign at {A_his} feet told anyone "
             "passing in the street what the Scars do to Wolves. {B} smashed the glass with the butt of {B_his} rifle, "
             "climbed in over the broken edge and cut both hands open doing it, and carried {B_his} {A_rel} out through the "
             "hole. {Medic} spent an hour tonight picking glass out of {B}'s palms, and {B} sat through it staring at the "
             "wall. We walked past that window on the first day of searching, and it was boarded over then, so {A} was still "
             "alive somewhere while we went by. Damn them, and damn me for not looking twice."),
            ("W", "Anokid", "{A} BEHIND THE CASH DESK",
             "We found {A} behind the cash desk at the Bookstore today, killed by the Scars. They had strangled {A_him} with "
             "a bowstring and pinned one hand to the desk with an arrow, and they left a sign in charcoal on a broken shelf "
             "board that said BURN THE BOOKS. {B} turned the sign to the wall before doing anything else, and then cut the "
             "arrow out of the wood rather than drag it through {A}'s hand. {A_His} knuckles were split and there was skin "
             "under {A_his} nails, so {A} fought them hard. The sergeant thinks the Scars took {A} on the walk home on "
             "Thursday, when {A} fell behind with the bad ankle and we didn't stop to wait. I was the one who said we "
             "couldn't wait. Fuck."),
            ("S", "Anokid", "{A} IN THE STAFF KITCHENETTE",
             "We found {A} this morning in the staff kitchenette at the back of the Bookstore, dead, propped against the old "
             "fridge where the Wolves had left {A_him}. They had shot {A_him} once through the scar on {A_his} cheek, from "
             "close enough to burn the skin, because that is how they show what they think of our faith. {B} found {A_item} "
             "afterwards on a shelf inside the fridge, set there neatly, as if they wanted us to find it. {A} had been "
             "missing for two days, but the blood under {A_him} was still wet, so {A_he} died last night, while we were "
             "asleep in the village. {B} wrapped {A} in {B_his} own cloak and carried {A_him} the whole way to the boat "
             "without letting anyone take a turn. We bury {A} at first light. I'll say the words myself, because I'm the one "
             "who sent {A} to that place."),
            ("S", "Anokid", "THE KEY DOWN THE STAIRWELL",
             "We found {A} today in the rare books cage at the Bookstore, where the Wolves had locked {A_him} in and left "
             "{A_him} to die. {B} and I went back for a second day of searching, and this time we pulled the boards off the "
             "stairs and went up. The cage was padlocked, the key was lying at the bottom of the stairwell where they had "
             "thrown it, and {B} spent the last of the daylight breaking the lock off with the fire axe from the wall. {A} "
             "was sitting against the back of the cage with a dog collar buckled round {A_his} neck, and the water bottle "
             "beside {A_him} was empty. {A_He} had scratched three marks into the floorboards with a nail, one for each day. "
             "Yesterday we searched the floor right underneath that cage, and we didn't go up, because the Wolves had "
             "boarded the stairs. I should have torn those boards down, and I'll say that to the Elders tomorrow."),
        ],
        "fall": [
            ("*", "Anokid", "THE SHELF IN THE COOKBOOK AISLE",
             "{A} was under the shelving in the cookbook aisle of the Bookstore when we found {A_him} this afternoon. A "
             "whole row of shelves had come down with a hundred pounds of wet paper behind them and pinned {A} to the floor "
             "from the waist down. One hand was reaching out into the aisle, and the floorboards were scratched where {A_he} "
             "had tried to pull free. {B} spent three hours lifting the books off an armful at a time, because the frame was "
             "too heavy to move while it was full, and {B_his} fingers were raw by the end. {Medic} thinks {A} lived at "
             "least a day under there. We searched the other half of that floor yesterday and called out {A}'s name the "
             "whole time. I don't know if {A} heard us and was too weak to answer, and I'll never know."),
            ("*", "Anokid", "{A} FELL FROM THE DORMER",
             "We found {A} in the alley behind the Bookstore, on a heap of old crates under the reading nook window. The "
             "sill up there is rotten through and the glass is long gone, and from the marks, {A} had leaned out to look "
             "down the street, maybe watching for us, and the sill broke under {A_his} weight. {A_His} neck was broken, and "
             "{medic} told us tonight that it would have been quick. {B} stood in the alley looking up at the empty frame "
             "for a long time, then climbed the stairs and tore the rest of the sill off with {B_his} bare hands, until "
             "{B_his} fingers bled, so it couldn't happen to anyone else. We stood under that window on the first day and "
             "only checked the street. I should have checked the alley."),
        ],
    },
}

MAPS["Hillside"] = {
    "art": "",
    "sites": [
        "the gate at the foot of the switchback road",
        "the chapel's back pew",
        "the retaining wall above the road",
        "the lookout over the valley",
        "the garage of the blue house",
        "the hairpin bend with the guardrail gone",
        "the yellow house with the caved porch",
        "the water tank behind the chapel",
        "the garden terraces gone to bramble",
        "the culvert under the road",
        "the cellar of the last house on the hill",
        "the bus shelter at the top",
        "the crumbled stairs down to the lower street",
        "the old orchard with the leaning trees",
    ],
    "raid": [
        ("*", "win", "NINE DAYS OF FLOUR",
         "We won on Hillside today, and {k} of the {enemy} who fell out there fell to me. We brought back four sacks, "
         "mostly flour and salt, and a box of bandages. {A} twisted {A_his} knee at the hairpin bend running to the "
         "trucks with a sack on each shoulder, and {B} carried {A} the last stretch while {A} complained about being "
         "bounced. I put down {k} people for nine days of flour, and I'd do it again tomorrow."),
        ("*", "win", "ANTIBIOTICS FROM HILLSIDE",
         "We won on Hillside today and brought home three crates: tins of peaches, a sack of rice and a box of medicine "
         "with antibiotics in it. The antibiotics went straight to the infirmary, where two people have had cuts going "
         "bad for days and {medic} has had nothing but boiled water to clean them with. {B} took an arrow in {B_his} "
         "shoulder near the chapel and pulled it out {B_himself} in the truck before anyone could stop {B_him}, which "
         "tore the wound wider, and {medic} had plenty to say about that while putting in twelve stitches. The two in "
         "the infirmary got their first doses tonight. If those cuts look better in two days, I'll finally stop checking "
         "on them every hour."),
        ("*", "win", "CRACKED BINOCULARS",
         "We won on Hillside today and brought home tins, bandages and a pair of cracked binoculars that {A} picked up "
         "at the lookout over the valley after the fight. One lens is split, but the other is clear, and {A} spent the "
         "evening on the wall showing the kids how far they could see with one eye shut. {B} has a split lip and a black "
         "eye from an elbow and keeps saying it doesn't hurt. I'm taking those binoculars on watch tomorrow."),
        ("*", "loss", "TWO FINGERS AT THE CELLAR DOOR",
         "We lost on Hillside today, and {A} lost two fingers off {A_his} left hand. {A_He} {A_was} holding the cellar "
         "door of the last house on the hill shut when a blade came down through the gap, and the ring finger and the "
         "little finger came off at the middle joint. {B} found both fingers on the cellar step, wrapped them in a rag "
         "and carried them home, but {medic} could only close the stumps. We came home with nothing else. {A} spent the "
         "evening learning to roll a bandage with three fingers. I sent {A} to hold that cellar."),
        ("*", "loss", "THE EDGE AT THE HAIRPIN",
         "We lost on Hillside today. I went down {dn} times and was pulled up again, and the last time it was {B} who "
         "got me back to the trucks. On the way out {A} slipped over the edge at the hairpin bend where there is no "
         "guardrail, and {B} caught the strap of {A_his} pack and hung on until I could grab {A_his} arm. The pack tore "
         "loose and went down the slope with everything in it, our spare bandages included. {A} broke two fingers on the "
         "rocks and dislocated {A_his} shoulder, and tonight {medic} put the shoulder back with a knee in {A_his} "
         "armpit. We lost the supplies and the bandages both, and my going down {dn} times out there is a big part of "
         "why."),
        ("*", "loss", "THROUGH THE ORCHARD",
         "We lost on Hillside today and came home with nothing. {A} took an arrow through {A_his} calf in the old "
         "orchard, and {B} dragged {A_him} back through the leaning trees by the pack while {A} tried to crawl. The head "
         "was barbed, so {medic} pushed the arrow all the way through and out the other side tonight, and {A} passed out "
         "halfway. Tomorrow we have one day of food left."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE GARAGE OF THE BLUE HOUSE",
             "We found {A} this morning on Hillside, in the garage of the blue house, lying half under the old car. {A_His} "
             "pack was folded under {A_his} head like a pillow, so {A} had lain down there to rest, and the Stalkers waiting "
             "in the dark of that garage came at {A_him} along the oily floor. {B} crouched down and straightened {A}'s "
             "collar, which was the only thing about {A} that could still be put right. Before the raid I told everyone that "
             "garage was a good place to rest if anyone got cut off. I said that."),
            ("*", "Anokid", "THE BACK PEW",
             "We found {A} today in the chapel on Hillside, slumped in the back pew as if {A} had sat down to pray. {A} had "
             "gone in there to hide from the Clickers that the raid's shooting brought up the hill, and had sat very still "
             "in the dark. It wasn't enough. The trails on the floor showed they had come out from under the altar and found "
             "{A} anyway. {B} closed {A_his} eyes and carried {A_item} against {B_his} chest the whole way home while I "
             "carried {A}. We could have gone up that hill last night with lamps, but I said it was too dangerous, and {A} "
             "sat in that pew all night while I slept."),
        ],
        "turned": [
            ("*", "Anokid", "THE LOOKOUT OVER THE VALLEY",
             "{B} put {A} down this evening at the lookout over the valley on Hillside, because {A} had turned. We found "
             "{A_him} standing at the stone wall, facing out over the valley with {A_his} shoulders heaving, and {B} knew "
             "{A_his} coat. Under a strip of cloth on {A_his} wrist there was a bite, so {A} had hidden it, walked up to the "
             "lookout and waited there for the end. {B} stood beside {B_his} {A_rel} for a while with the hatchet hanging "
             "down, close enough to touch, and the thing never turned round. Then {B} did it from behind, in one blow, so "
             "that {B_he} would not have to see the face. If {A} had told us about the bite, we'd have kept {A_him} at "
             "{camp}, and somebody would have had to do it in a locked room instead. I think {A} knew that."),
            ("*", "Anokid", "TAPPING ON THE WATER TANK",
             "{B} put {A} down this afternoon behind the water tank by the chapel on Hillside. We heard a slow tapping on "
             "the iron before we saw anything. {A} was sitting against the tank, shaking all over, with a bite on the back "
             "of {A_his} hand and a stone in {A_his} other hand, knocking it against the iron over and over. I think {A} "
             "started doing it to stay awake, and kept doing it after there was nobody left inside to stay awake. When {B} "
             "said {A_his} name, {A} dropped the stone and came at {B_him} with {A_his} teeth bared, and it was over "
             "quickly. {B} put the stone in {B_his} pocket before I could say anything. I'd have told {B} to leave it there."),
        ],
        "old": [
            ("*", "Anokid", "TALKING INTO THE CULVERT",
             "We found {A} today in the culvert under the road on Hillside, rooted into the wet concrete with a white crust "
             "over {A_his} face. The spores were so thick in the pipe that the lamplight looked grey, so none of us went in. "
             "{B} sat down at the mouth of the culvert and talked to {A} for most of the afternoon, about the kids, about "
             "the soup, about nothing, while I kept watch on the road with my back turned so {B_he} could talk without being "
             "watched. At dusk I told {B} it was time, and {B} got up straight away, walked home beside me and ate a full "
             "bowl at supper. I had expected to have to drag {B} away. I wouldn't have got up that easily, and I don't know "
             "what that says about either of us."),
            ("*", "Anokid", "UNDER THE YELLOW PORCH",
             "We found {A} today on Hillside, under the caved porch of the yellow house, and the cordyceps had grown through "
             "{A_him} into the boards. {B} stood in the garden with a cloth tied over {B_his} face and knew {B_his} {A_rel} "
             "by {A_his} boots and {A_item}, still in {A_his} hand. We searched the yellow house on the first day, but not "
             "under the porch, because the gap looked too small for anyone to fit."),
        ],
        "enemy": [
            ("W", "Anokid", "TIED TO THE GATE ON HILLSIDE",
             "We found {A} today on Hillside, tied to the gate at the foot of the switchback road with a cut across {A_his} "
             "belly. The Scars had scratched their mark into the paint of the gate above {A_his} head. The cut was shallow "
             "at one end and deep at the other, so they had done it slowly. {B} cut the ropes with {B_his} knife, and "
             "{B_his} hands were shaking so badly that {B_he} sliced {B_his} own thumb and didn't notice until I pointed at "
             "the blood. We carried {A} home on the gate itself, because we had no stretcher. Isaac wants to know how the "
             "Scars got that close to our side of the hill, and so do I."),
            ("W", "Anokid", "THE RETAINING WALL",
             "We found {A} this morning on Hillside, hanging halfway down the retaining wall above the road with a Scar "
             "bowstring knotted round {A_his} neck. They had tied the other end to the railing at the top and dropped {A} "
             "over the edge. {B} climbed down the face through the brambles on a rope to cut {A} loose, and I was meant to "
             "take the weight from below, but the bowstring parted before I was ready and {A} fell the last ten feet onto "
             "the road in front of me. I heard {A} hit. {B} came down the rest of the rope so fast that {B_his} palms are "
             "burned raw, and after that {B} didn't let me near {A}. I was the one who missed, and I keep hearing it."),
            ("S", "Anokid", "IN THE BUS SHELTER",
             "We found {A} today in the bus shelter at the top of Hillside, sitting on the bench with a rifle across {A_his} "
             "lap and a Wolf patch sewn to {A_his} sleeve. The Wolves had propped {A} there as bait and were watching from "
             "the houses, so we lay in the brambles until dark. Then {B} crawled in, cut the patch off and carried {B_his} "
             "{A_rel} out on {B_his} back. I wanted to go in at noon, and if we had, we would be burying three."),
            ("S", "Anokid", "FOLDED HANDS IN THE ORCHARD",
             "We found {A} this morning in the old orchard on Hillside, under the leaning trees, with a Wolf dog's collar "
             "buckled round {A_his} neck. The Wolves had shot {A} twice in the back. Somebody had laid {A_him} straight "
             "afterwards and folded {A_his} hands on {A_his} chest the way the Elders lay out our dead, and none of us had "
             "been there to do it. {B} knelt and prayed over {B_his} {A_rel}, and then said a second prayer for whoever had "
             "folded those hands. I couldn't. I stood at the edge of the orchard wanting every Wolf on that hill dead, and "
             "I'm writing it down so that I can confess it to the Elders tomorrow."),
        ],
        "fall": [
            ("*", "Anokid", "THE CRUMBLED STAIRS",
             "We found {A} today at the bottom of the crumbled stairs that run down to the lower street on Hillside. The "
             "concrete steps had given way under {A}, and {A} lay among the broken slabs with one of {A_his} ankles twisted "
             "all the way round and a long gash across the back of {A_his} head. {B} came down the broken stairs sitting, "
             "step by step, saying {A}'s name the whole way, and kept saying it after {B_he} reached {A_him}. Four steps up, "
             "{B} found {A_item}, thrown clear in the fall, and put it in {A}'s hand before we lifted {A}. We had all been "
             "using those stairs because they're quicker than the road, and I knew the bottom half was cracked. I should "
             "have said so."),
            ("*", "Anokid", "BELOW THE HAIRPIN BEND",
             "We found {A} this morning thirty feet below the hairpin bend on Hillside, on a shelf of rock above the valley. "
             "The gravel at the bend, where the guardrail is gone, showed where {A_his} boots had slid over. {A} had broken "
             "both legs in the fall and dragged {A_himself} to the back of the shelf, out of sight of the road, which is why "
             "nobody saw {A} from above. It took {B} and me the rest of the morning to climb down with a rope and bring {A} "
             "up. I'm the one who showed {A} that road as the quick way home."),
        ],
    },
}

MAPS["Capitol Hill Shops"] = {
    "art": "",
    "sites": [
        "the donut shop with the juice counter and the glass case",
        "the market's produce bins gone to black",
        "the bank's teller line behind the cracked glass",
        "the awning row along Olive Street",
        "the back alley with the dumpsters",
        "the record store's listening booth",
        "the laundromat with the open dryers",
        "the upper floor of the market over the loading dock",
        "the bank's manager office with the leather chair",
        "the cash register in the donut shop with the drawer open",
        "the parked cars along the kerb with the shattered glass",
        "the market's walk-in cooler",
        "the flat above the bank with the tilted bookcase",
        "the fire escape behind the donut shop",
    ],
    "raid": [
        ("*", "win", "SUGAR DROPS FOR THE KIDS",
         "We won at Capitol Hill today, and besides the two crates of tinned meat, {A} came home with a tin of hard "
         "sugar drops from the back of the donut shop, every one still in its paper. {A} wanted to share them all out at "
         "supper, but {B} said they would be gone in a minute that way, so the two of them agreed on one drop for each "
         "child after the evening meal. There are forty drops and nine children, so I did the sums for them: four nights "
         "each and four drops over. Tonight the kids lined up in front of {A} with their hands out, and two of them "
         "tried to line up twice. The meat keeps us alive for a week, but I needed to see the kids laugh as much as I "
         "needed the meat."),
        ("*", "win", "FLOUR ON THE TRUCK",
         "We won at Capitol Hill today, and {k} of {enemy} went down by my hand before they had nobody left to send. The "
         "supplies were three sacks of flour and a crate of tinned peas, and the flour alone means bread for the whole "
         "camp for a week. {B} got a long knife cut down the forearm and wrapped it {B_himself} with a strip of {B_his} "
         "shirt, so that nobody would make {B_him} sit out the next raid. {A} noticed anyway and told {medic} the moment "
         "we were back. Tonight {B} is in the infirmary with nine stitches, still angry at {A}, and {A} brought {B} a "
         "bowl of supper as if nothing had happened. {k} is the most I've ever put down in one day, and I don't feel the "
         "way I expected to feel about it."),
        ("*", "win", "SEVEN JARS OF LAMP OIL",
         "We won at Capitol Hill today and brought home three crates of food and seven jars of lamp oil. {A} carried two "
         "of the jars on {A_his} back the whole way, and {B} walked behind with a rag ready in case one cracked. Tonight "
         "every lamp at {camp} is lit, and the kids are doing their lessons at the long table instead of in the dark. "
         "Seven jars will last about a month if we're careful, and I'm going to be careful."),
        ("*", "loss", "PULLED UP OFF THE FLOOR",
         "We lost at Capitol Hill today, and I went down {dn} times and got dragged back up every one of them. {A} did "
         "most of the dragging, and the last time {A} hauled me behind the record store counter, {A_his} own shoulder "
         "came out of its socket. {A_He} kept going one-armed all the way to the trucks rather than tell anyone. {B} "
         "took a kick to the mouth that knocked two front teeth loose, and {medic} pulled them both out tonight. Then "
         "{medic} put {A}'s shoulder back with {B} pulling on the arm, and {A} screamed loud enough to wake the kids. "
         "Every time I went down, somebody of mine stood up in the open to reach me, and we still came home with an "
         "empty truck."),
        ("*", "loss", "THE TOP OF {B}'S EAR",
         "We lost at Capitol Hill today, and {B} lost the top half of {B_his} right ear. A blade took it off near the "
         "record store, and {B} didn't feel it until {A} pointed at the blood running down {B_his} neck. {A} picked the "
         "piece up off the floor, wrapped it in a handkerchief and carried it home in a fist, because {A} had heard that "
         "they can be sewn back on. {Medic} said it was far too late for that and stitched what was left. {B} can't hear "
         "much on that side now, and at supper {B_he} kept turning {B_his} whole head to follow the talk. We came home "
         "empty, so that ear bought us nothing, and I don't know what to say to {B} about it."),
        ("*", "loss", "{A}'S CHEEK",
         "We lost at Capitol Hill, and {A} came home with {A_his} left cheek cut open to the teeth. {B} held the cheek "
         "shut with {B_his} palm all the way to the trucks, so that {A} could breathe without the blood running into "
         "{A_his} mouth. {Medic} put in fourteen stitches and says {A} will eat through a straw for a week. The stores "
         "have three days left in them, and tomorrow we go back out whether {A} can talk or not."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} BEHIND THE JUICE COUNTER",
             "We found {A} behind the juice counter of the donut shop at Capitol Hill, dead, with three dead Runners on the "
             "floor around {A_him}. {A} had pulled the glass case across the doorway to the back room, but Runners see you "
             "and rush, and they came straight through the glass. {A_His} knife had snapped off at the handle, and {A} had "
             "kept fighting with the broken handle in {A_his} fist. {B} sat on the floor next to {B_his} {A_rel} and picked "
             "the glass out of {A_his} hands one piece at a time before we lifted {A_him}, and then put {A_item} into "
             "{A_his} coat pocket so it would not get lost on the way home. Three Runners take a long time to kill with a "
             "knife, and all that time we were two streets away, arguing about where to look first."),
            ("*", "Anokid", "{A} UNDER THE AWNINGS",
             "We found {A} this afternoon on Olive Street at Capitol Hill, dead, face down under the awnings with {A_his} "
             "throat torn open. {A} had gone back for the tins of milk powder we left in the market, because the kids at "
             "{camp} had been living on water and crumbs for two days. The shooting had brought Clickers out of the market, "
             "and Clickers hunt by sound, so the first window {A} broke was the end of it. The bag was still on {A_his} back "
             "with eleven tins in it, and only one of them was dented. {B} carried that bag home on top of {B_his} own and "
             "would not let anyone lift it off {B_his} shoulders until the kids had been fed. I'm the one who said those "
             "tins could wait one night."),
        ],
        "turned": [
            ("*", "Anokid", "THE BELT ON THE TABLE LEG",
             "{A} had turned by the time {B} found {A_him} in the laundromat at Capitol Hill, and {A} had made sure {A_he} "
             "could not go far. {A_He} {A_was} bitten on the arm on the way back from the raid, and rather than walk home "
             "with it, {A_he} went into the laundromat and buckled {A_his} own belt round {A_his} wrist and the leg of the "
             "folding table. The Runner that had been {A} pulled at that belt until the skin of the wrist came away, and the "
             "belt still held. From the door {B} knew the coat. {B_He} did it with the hatchet, one blow, and then cut the "
             "belt loose before we wrapped {A} up. {A} buckled that belt so that whoever came would be safe, and I think {A} "
             "knew it would be {B}."),
            ("*", "Anokid", "THE BANK MANAGER'S CHAIR",
             "{B} put {A} down today in the bank manager's office at Capitol Hill, where {A} had sat down to wait for the "
             "end. The bite was on {A_his} forearm, wrapped in a strip of tablecloth, and on the desk blotter {A} had "
             "written in pen: DON'T LET {B} COME IN. That was meant for me, because I'm the one who decides who goes where. "
             "{A} had turned in the leather chair, and it got up out of the chair the moment the door opened. {B} read the "
             "blotter after it was over, folded it into {B_his} shirt and walked the whole way home with one hand pressed "
             "flat over it. I read it first, and I let {B} go in anyway, because {B} would never have forgiven me for "
             "sending somebody else."),
        ],
        "old": [
            ("*", "Anokid", "THE FLAT ABOVE THE BANK",
             "We found {A} in the flat above the bank at Capitol Hill, rooted into the carpet, with white growth over "
             "{A_his} face and fans of it climbing the bookcase. {A} must have gone up there hurt after the raid, because "
             "that flat has the only door on the street that still locks, and the lock was turned from the inside. {B} broke "
             "the door in and lifted the lamp, and the whole room shone with spores. {B_He} backed out with {B_his} sleeve "
             "over {B_his} mouth and sat on the stairs coughing until {B_his} eyes streamed. We aren't going to carry {A} "
             "home, and I'm the one who has to stand up at supper and say so."),
            ("*", "Anokid", "THE GREEN BAG IN THE MARKET",
             "{A} had been dead for days when we found {A_him} in the market at Capitol Hill, lying among the black produce "
             "bins and grown over with white. {B} knew {A} by the green bag, because {B_he} had sewn the strap back on for "
             "{A} the week before, and {A} was curled round it the way you hold something you will not give up. The air in "
             "there was thick with spores and {B} had only a wet cloth over {B_his} mouth, but {B_he} stayed close to an "
             "hour, cutting the strap out of the growth. Inside were the seed packets {A} had gone back for: beans, squash "
             "and onions, enough for two beds. {Medic} has {B} sleeping alone in the storeroom for ten days and checks "
             "{B_his} eyes every morning. I should have pulled {B} out after ten minutes, and I didn't, because I wanted "
             "those seeds too."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE AWNING POLES",
             "We found {A} hanging from the awning poles in front of the donut shop at Capitol Hill, where the Scars had "
             "strung {A_him} up and cut {A_him} open so the whole street could see. {B} had to climb onto the roof of a "
             "burnt-out car to reach the cord, and while {B} sawed at it with a knife, the noise brought infected out of the "
             "shops on both sides of the street. I held the corner with a rifle while {B} cut. We got {A} down and away with "
             "two Runners close behind us, and I had to shoot both of them in the road, which brought more. {A} is lying in "
             "the truck bay under a sheet tonight, and tomorrow we bury {A_him}. Fuck the Scars. When {A} is in the ground, "
             "I want to go back to Capitol Hill and find out which of them did it."),
            ("W", "Anokid", "{A} IN THE RECORD STORE",
             "We found {A} today at Capitol Hill, laid out on the counter of the old record store, killed by the Scars. They "
             "had put three arrows into {A}'s chest and broken a record over {A_him}, and {A}'s hands were tied behind "
             "{A_his} back with a bowstring. {B} cut the bowstring with {B_his} teeth, because {B_his} hands were shaking "
             "too much to hold the knife. There was a water bottle on the counter beside {A}, half full, so the Scars kept "
             "{A} alive for a while before they did it. {B} kept the biggest piece of the broken record and has it inside "
             "{B_his} jacket tonight. Yesterday we were two streets away, searching the wrong side of Capitol Hill, because "
             "I guessed wrong. {A} paid for my guess."),
            ("S", "Anokid", "SHOTS IN THE BACK ALLEY",
             "{B} and I found {A} today in the back alley behind the shops at Capitol Hill, shot through the chest by the "
             "Wolves. There was a dog bite right through {A_his} ankle, so they had run {A} down with their dogs before they "
             "shot {A_him}, and a trail of blood showed that {A} had crawled from the street to the dumpsters to hide. {A} "
             "had wrapped the ankle in a strip torn from {A_his} own shirt and had still been trying to get home. {B} knelt "
             "among the dumpsters and said the Prophet's words very low, because the infected were moving in the shops on "
             "either side, and then we carried {A} out between us. I'm going to the Elders tonight to tell them the Wolves "
             "are hunting with dogs at Capitol Hill, because the next search party needs to know before it goes."),
            ("S", "Anokid", "THE WOLF PAINTED ON THE GLASS",
             "We found {A} today at Capitol Hill, in the glass display case of the old donut shop, where the Wolves had put "
             "{A_him} after they killed {A_him}. They had painted a red wolf on the shop window above the case, so anyone "
             "passing would know who had done it. Both of {A}'s wrists had rope burns down to the raw flesh, so they had "
             "kept {A_him} tied for days. {B} wiped the paint off the glass with {B_his} sleeve before reaching in for "
             "{B_his} {A_rel}, and the red paint came off on {B_his} cuff. Tonight {B} won't wash that cuff, and I haven't "
             "asked {B_him} to. We passed the end of that street on the first day of searching and turned back because the "
             "Wolves had a lookout on the corner. The Elders have told us nobody is to go after the Wolves until we've "
             "prayed on it. I don't want to pray on it, and I will anyway."),
        ],
        "fall": [
            ("*", "Anokid", "{A} UNDER THE LOADING DOCK",
             "{A} died at Capitol Hill when the upper floor of the old market gave way, and we found {A} today on the "
             "loading dock below, pinned under a collapsed shelf of tins. {B} lifted the tins off one at a time, because "
             "pulling at the frame would have crushed {A} further, and read out the label of every tin in a flat voice as "
             "{B_he} went: beans, peaches, beans. {A}'s legs were trapped and {A_his} canteen was empty, and the tins "
             "nearest {A_his} hands were scratched where {A_he} had tried to open one with {A_his} fingernails. In the end "
             "{A} died of thirst under two hundred tins of food. We had come home short day after day, and that's why {A} "
             "went up to that floor alone looking for food."),
            ("*", "Anokid", "THE THIRD LANDING",
             "We found {A} this morning in the back alley behind the donut shop at Capitol Hill, dead under the fire escape. "
             "{A} had stayed behind after the raid to look for the bag of bandages we lost there, and by the time {A_he} "
             "found it the alley had filled with infected drawn in by the shooting, so {A_he} went up the fire escape to "
             "cross over the roofs instead. The third landing was rusted through and gave way under {A_him}. {A_He} fell "
             "three floors onto the lid of a dumpster and broke both legs and {A_his} back. {Medic} says {A} lived for a "
             "while after, because {A_he} had pulled {A_himself} six feet across the alley to the wall and tied {A_his} belt "
             "round the worse leg. {B} knelt in the alley and kept straightening {A_his} legs so they would lie right on the "
             "stretcher, and {B_he} kept doing it until I took hold of {B_his} hands. Last week I told everyone that the "
             "fire escapes at Capitol Hill were safe, because I had climbed one of them. It wasn't that one."),
        ],
    },
}

MAPS["Convention Center"] = {
    "art": "the",
    "sites": [
        "the escalators frozen in mid-climb",
        "the exhibition hall with the toppled stalls",
        "the loading ramp with the box trucks",
        "the registration desks with the lanyard trays",
        "the catwalk above the main hall",
        "the red corrugated wall with the faded plate",
        "the low doorway with the planks across it",
        "the street with the ambulance box truck",
        "the plaza with the concrete planters and the beige sedan",
        "the coat check with the numbered tickets",
        "the speakers' green room",
        "the dark hall with the yellow hanging signs",
        "the food court with the shuttered counters",
        "the roof garden under the cracked dome",
    ],
    "raid": [
        ("*", "win", "CANDLES AND WICKS",
         "We won at the Convention Center today, and I put {k} of {enemy} down myself before they ran out of people to "
         "send. The drop was a crate of candles, a roll of lamp wick and two sacks of dried beans. {A} slipped on the "
         "dead escalator on the way out and took the skin off both shins on the metal teeth, and {B} picked the rust out "
         "of the cuts on the truck with a pin. Tonight there are candles burning in every room at {camp}, and the kids "
         "stayed up past dark playing cards in the light. The beans will last a week, and I've written the candle count "
         "on the stores board so nobody takes more than one a night."),
        ("*", "win", "BOTTLED WATER IN THE BOX TRUCK",
         "We won at the Convention Center today, and in the back of a box truck at the bottom of the loading ramp {A} "
         "found two hundred bottles of water, still sealed in their plastic. {B} worked out that it was more clean water "
         "than {camp} has had at one time since we got here. The drop itself was a sack of rice and a box of bandages. "
         "It took four trips with every pair of hands to carry the bottles to our trucks, and {A} wrenched {A_his} back "
         "lifting the last case and rode home lying flat on the rice. For the next two weeks nobody has to drink from "
         "the water barrels without boiling it first, and {medic} has already set a case aside for the infirmary. I'd "
         "like to know who left that truck full, but mostly I'm glad they did."),
        ("*", "win", "WHO SNORED ON THE CATWALK",
         "We won at the Convention Center today and brought home three sacks of oats and a box of bandages. {A} and {B} "
         "kept watch on the catwalk for an hour while we loaded, and on the truck home {A} did an impression of {B} "
         "breathing like a dog after a run. {B} answered with an impression of {A} asleep and snoring, and by supper "
         "half the camp was doing both. We have nine days of oats, so I can afford a noisy supper."),
        ("*", "loss", "{B}'S NOSE AND TWO TEETH",
         "We lost at the Convention Center today, and {B} came home with a broken nose and two teeth gone. {B} ran "
         "through a low doorway into a fist and then a knee, and {A} got {B} out by the back of {B_his} belt. {Medic} "
         "set the nose by hand tonight with a crack we heard from the yard. We brought home nothing, and the stores have "
         "four days in them. I need us to win the next one."),
        ("*", "loss", "BOTH BONES IN THE FOREARM",
         "We lost at the Convention Center today, and {B} broke both bones in {B_his} forearm getting me back on my "
         "feet. I went down {dn} times out there, and the last time {B} came out from behind the ambulance to reach me "
         "and was knocked flat onto {B_his} own arm. The arm bent where there is no joint. {A} splinted it with a tent "
         "pole on the truck while {B} screamed into {A_his} shoulder. {Medic} set it properly tonight and says it will "
         "be two months before {B} can lift anything heavy. We have nothing new in the stores. I keep counting those "
         "{dn} times, and every one of them cost somebody else something."),
        ("*", "loss", "AN ARROW THROUGH THE CALF",
         "We lost at the Convention Center today, and {A} came home with an arrow through the calf. It went in by the "
         "coat check and came out the other side, and {A} broke the shaft off {A_himself} so {A_he} could run. {B} took "
         "{A_his} weight on one shoulder the whole way across the plaza to the trucks. {Medic} pushed the rest of the "
         "shaft through tonight rather than drag the head back out, and {A} fainted halfway, which was a mercy for "
         "everyone in the room. We came back empty, and tomorrow's breakfast is water and a heel of bread. I'd send {A} "
         "out again tomorrow if {A} could walk, and I know what that says about me."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE FOOD COURT SHUTTERS",
             "{A} died in the food court at the Convention Center, and {B} found {A_him} today behind a shutter that had "
             "been pulled down from the inside. {A_He} had gone in there to hide from the Runners that came after the raid, "
             "and they tore the shutter half off its rail to get at {A_him}. {B} lifted the shutter slowly and saw {B_his} "
             "{A_rel} on the tiles with {A_item} lying beside {A_his} hand, and the floor all round scratched with "
             "fingernails. {B_He} pulled the shutter back down and sat with {B_his} back against it for a while before "
             "letting us in. Tomorrow {B} wants to go back for {A}'s pack, which is still at the pretzel stand. I'm going "
             "with {B}, and two others are coming, and we'll be out of there before dark."),
            ("*", "Anokid", "THE LAST REGISTRATION DESK",
             "{A} was dead behind the last registration desk at the Convention Center when we found {A_him}, pulled down "
             "from behind with the back of {A_his} neck bitten through. A lanyard was wound tight round {A_his} hand, the "
             "kind they used to give out at the door, and the card on it had somebody else's name and face. {B} worked the "
             "lanyard off {A}'s fingers, read the name out, and decided that {A} had grabbed it off the floor just to have "
             "something to hold on to. The infected got in through the loading ramp, because the ramp door was left open "
             "after the raid. I was the last of us out through that door, and I didn't shut it."),
        ],
        "turned": [
            ("*", "Anokid", "THE GREEN ROOM MIRROR",
             "{B} put {A} down today in the speakers' green room at the Convention Center, where {A} had turned in front of "
             "a mirror ringed with dead bulbs. {A} was bitten on the hand after the raid, pulled a glove on over the bite, "
             "and then went into the green room and locked the door from the inside, so {A} knew what was coming. {B} had to "
             "break the lock, and the noise brought {A} up out of the chair and across the room. {B_He} did it in the "
             "doorway with the pipe. Afterwards {B} turned the glove inside out and found the teeth marks right through the "
             "leather. {B} is off the raid list for three days, and I'd give {B_him} more if I could spare anyone."),
            ("*", "Anokid", "AT THE FOOT OF THE ESCALATOR",
             "{B} put {A} down today at the foot of the dead escalator at the Convention Center. {A} had turned and was "
             "trying to climb the stopped steps, slipping back and climbing again, over and over, and {B} knew {B_his} "
             "{A_rel} by the stride and the coat. {B} watched for a long minute before going over, and then did it with the "
             "knife from behind, while {A} was still facing the steps. When we washed {A} for the burial we found the bite "
             "on {A_his} calf, wrapped tight under the sock, and it was older than the raid. {A} was bitten before we ever "
             "went out to the Convention Center, hid it, came with us anyway and stayed behind so that we would not have to "
             "see the rest. I sat next to {A} in the truck on the way there and never noticed a thing."),
        ],
        "old": [
            ("*", "Anokid", "UNDER THE CRACKED DOME",
             "We found {A} today in the roof garden under the cracked dome of the Convention Center, at the heart of a grey "
             "mass that has grown across the old planters, with a stalk of fungus standing out of {A_his} chest as tall as a "
             "child. {A} had gone up there because the planters hold water, and {A} was hurt and thirsty after the raid. {B} "
             "came up the stairs with a cloth over {B_his} face, stopped at the edge of the grey and could not take another "
             "step. {B_He} sat down on the top stair and stayed there until I came to get {B_him}. We are not bringing {A} "
             "down, because touching that growth would fill the whole building with spores. At supper I'm going to tell "
             "everyone exactly where {A} is, so nobody from our camp walks up those stairs by mistake."),
            ("*", "Anokid", "THE WHITE THREAD ON THE CATWALK",
             "We found {A} today at the end of the catwalk over the main hall at the Convention Center, fused to the rail by "
             "a white thread of growth that runs the whole length of the catwalk. {A} had climbed up there after the raid to "
             "get away from the infected below and never came down, and the fungus did the rest over the days we spent "
             "searching. {B} saw {A_item} lying on the grating just out of reach, lay flat and stretched for it with a "
             "hooked pole until {B_his} arm shook, and got it. We washed it in the trough before {B} would put it in {B_his} "
             "pocket. We can't bring {A} down without tearing the growth and filling the hall with spores. Tonight I have to "
             "tell {A}'s friends that {A} stays up there, and I'll take whatever they say to me."),
        ],
        "enemy": [
            ("W", "Anokid", "ON THE RED WALL",
             "The Scars hung {A} by the wrists on the red corrugated wall at the Convention Center and opened {A_his} belly, "
             "and they left {A} there for us to find, so that the next crew would be afraid to come back. {A} had gone back "
             "the morning after the raid to look for the young dog that ran off during the fight, because {A} had raised it "
             "and the handler had already given it up. {B} climbed onto the roof of the sedan to reach {B_his} {A_rel} and "
             "cut the ropes, and {A} came down on top of {B} and knocked {B_him} into the dirt. {B_He} lay there holding {A} "
             "and wouldn't get up until the sergeant came. The dog came home on its own an hour after we did. I'm not "
             "writing down the rest of what they did to {A}, because that's exactly what they wanted."),
            ("W", "Anokid", "THE PLANKED DOORWAY",
             "We found {A} today at the Convention Center in a low doorway the Scars had boarded shut, with three arrows in "
             "{A_his} back. They caught {A} after the raid, shot {A_him} as {A_he} ran, and then nailed planks across the "
             "doorway with {A} still inside, so that whoever came looking would have to tear them off by hand. {B} pulled "
             "the planks off one at a time with {B_his} fingers, because we had left the crowbar at the trucks, and by the "
             "last plank {B_his} nails were split and bleeding. {A} had dragged {A_himself} right up to the planks, so "
             "{A_he} lived for a while after they nailed them in place. I chose to come back for {A} in the morning instead "
             "of that night, because I didn't want to lose a second person in the dark. I still think it was the right call, "
             "and I hate it."),
            ("S", "Anokid", "THE DOG ON THE PLAZA",
             "We found {A} on the plaza at the Convention Center between the concrete planters, shot through the leg and the "
             "throat, and the Wolves had let one of their dogs at the body afterwards. They had tucked one of their patches "
             "under the wiper of the sedan beside {A}, so we would know. {B} pulled the patch off the glass and tore it in "
             "half, then lifted {B_his} {A_rel} into the planter, out of the dirt, and said the Prophet's words out loud "
             "with the whole plaza open around us. I told {B} to keep {B_his} voice down, because the Wolves could still be "
             "close, and {B} only spoke louder. The dog had taken most of {A}'s left arm. I saw it first and covered the arm "
             "with my coat before {B} could look, and {B} still doesn't know."),
            ("S", "Anokid", "THE AMBULANCE DOORS",
             "The Wolves killed {A} with one rifle round to the chest and shut {A_him} in the back of the old ambulance "
             "outside the Convention Center, and they scratched a wolf's head into the paint of the doors so we would know "
             "who did it. {A} had gone back after the raid for the net of fish we dropped by the planters, because the "
             "village had eaten nothing but kelp for days. {B} opened the doors and climbed in beside {B_his} {A_rel}, and "
             "the smell of old blood in that small space made {B} retch, but {B_he} stayed inside and prayed until {B_he} "
             "had said every line. We carried {A} home on a door. The fish were gone, and I'm the one who sent {A} back for "
             "them."),
        ],
        "fall": [
            ("*", "Anokid", "FORTY FEET FROM THE CATWALK",
             "{A} fell forty feet from the catwalk over the main hall at the Convention Center, and we found {A_him} this "
             "morning among the toppled stalls below. A bolt had rusted out of the catwalk, and the rail came away when {A} "
             "leaned on it. {A} had gone up there after the raid to hide from the infected that the shooting drew in, "
             "because the catwalk is the one place in that hall they can't reach. {A_His} back was broken, and {medic} "
             "thinks {A} lived a few hours, because {A_he} had pulled a sheet from one of the stalls over {A_himself}. "
             "Before {B} would help us lift {A}, {B_he} climbed up and found the empty bolt hole and put {B_his} finger in "
             "it. I sent people up that catwalk on the last raid, and I never once checked the bolts."),
            ("*", "Anokid", "IN THE ESCALATOR GEARS",
             "We found {A} today inside the dead escalator at the Convention Center, trapped in the machinery under the "
             "steps. Two steps near the top had rusted through, and when {A} put {A_his} weight on them {A_he} dropped into "
             "the gears up to the chest and could not pull free. {A} had taken the escalator because the stairs beside it "
             "were full of infected after the raid. It took {B} an hour with a wrench to unbolt the side panel and get "
             "{B_his} {A_rel} out, and {B} cut both hands on the metal and never stopped to wrap them. {Medic} says {A} was "
             "crushed and died slowly, probably on the first night. Two days ago {B} told me those steps were loose, and I "
             "said we'd look at them next time."),
        ],
    },
}

MAPS["Overpass"] = {
    "art": "the",
    "sites": [
        "the collapsed span with the rebar sticking out",
        "the metro bus on its side",
        "the guardrail along the lower road",
        "the underpass with the stacked cars",
        "the toll booth with the shattered window",
        "the taco restaurant with the striped awning",
        "the gas station under the elevated deck",
        "the radio tower garage",
        "the corral at the west end",
        "the burnt-out van on the shoulder",
        "the concrete pillar with the painted whistle",
        "the road sign hanging by one bolt",
        "the drainage ditch under the deck",
        "the restaurant kitchen with the long grill",
    ],
    "raid": [
        ("*", "win", "STILL HUNGRY FOR SUPPER",
         "We won at the Overpass, and I put {k} of the {enemy} down myself. We came home with four cans of fuel and a "
         "crate of tinned meat. On the drive back {B} asked me how I could put down that many people and still be hungry "
         "for supper. {A} told {B} to leave it, but I didn't have an answer anyway, and I ate my supper."),
        ("*", "win", "SPICES FROM THE TACO KITCHEN",
         "We won at the Overpass, and afterwards {A} and {B} searched the kitchen of the taco restaurant for an hour, "
         "because {cook} had asked us to look for spices. Behind the long grill they found a sealed tin of chilli "
         "powder, a jar of cumin and two sacks of dried beans. Tonight {cook} made a pot of beans that tasted of "
         "something for the first time in weeks. {B} ate three bowls, went red to the ears and spent the rest of the "
         "evening drinking water by the cupful while insisting it wasn't too hot. People were still talking about that "
         "pot at bedtime, and none of us would have thought to look for spices if {cook} hadn't asked."),
        ("*", "win", "ONE TAPE, FOUR TIMES",
         "We won at the Overpass, and we came home with a crate of tinned soup, a box of lighters and a car battery that "
         "still holds a charge. {A} and {B} carried the battery between them from the underpass to the trucks, and it "
         "weighs about as much as a ten-year-old. Tonight {B} wired it to an old tape player {A} had found in the toll "
         "booth, and for the first time since we came here there was music in the mess hall, one tape, played through "
         "four times. People danced, badly, and the kids danced on the tables until {cook} chased them off. I danced "
         "too, and for an hour I forgot to do the ration sums in my head."),
        ("*", "loss", "CAUGHT BY ONE WRIST",
         "We lost at the Overpass, and {A} tore {A_his} shoulder out of its socket catching {B} at the edge of the "
         "collapsed span. {B} had stumbled backwards over the broken end with a full pack on, and {A} caught {B_him} by "
         "one wrist and held on until two of us got there, even after the shoulder went with a sound we all heard. "
         "{Medic} put the joint back in tonight, but the muscles around it are torn, and {A} won't lift that arm above "
         "{A_his} head for weeks. {B} has brought {A} every meal since and cut up the food into small pieces for "
         "{A_him}. I was down {dn} times today myself and got dragged up every time, so tomorrow I'm doing {A}'s chores "
         "as well as my own."),
        ("*", "loss", "BLOOD IN THE BOWL",
         "We lost at the Overpass, and {A} has been coughing blood into a bowl since we got home. One of the {enemy} "
         "kicked {A} in the side near the toll booth and broke three ribs, and {medic} thinks a broken end has torn into "
         "the lung. {B} sat behind {A} on the cot all evening, propping {A_him} upright, because lying flat makes the "
         "coughing worse. Every hour {medic} checks the bowl and holds the lamp close to {A}'s lips to see their colour. "
         "We have no surgeon and nothing a surgeon would need, because we came home with nothing, and if that bleeding "
         "hasn't stopped by morning, I don't know what we do."),
        ("*", "loss", "FORTY-FOUR STITCHES",
         "We lost at the Overpass, and {B} came home with {B_his} back opened from the shoulder blade to the hip. "
         "Somebody threw {B} against the stacked cars in the underpass, and the torn edge of a car roof did the rest. "
         "{A} held the lamp for two hours while {medic} sewed, and the light never shook once. That is forty-four "
         "stitches for an empty truck, and we can't keep paying this much for nothing."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE DITCH UNDER THE DECK",
             "We found {A} today in the drainage ditch under the deck at the Overpass, and Runners had killed {A_him}. The "
             "tracks in the mud showed {A} running along the ditch with at least five of them behind, and {A_he} had almost "
             "reached the culvert, where the ditch narrows and they could only have come at {A_him} one at a time. {B} waded "
             "into the water and turned {B_his} {A_rel} over. The face had not been touched, and {B} said that was a mercy "
             "and then could not stop crying. {B} asked me tonight whether {A} would have lived if we had come a day sooner, "
             "and I said no, because I couldn't bear to say I don't know."),
            ("*", "Anokid", "INSIDE THE FALLEN BUS",
             "We found {A} today inside the metro bus lying on its side at the Overpass, and a Stalker had killed {A_him}. "
             "{A} had crawled in through a window to hide, and the thing was already waiting in the dark at the far end. The "
             "bites were across {A_his} throat and both hands, but there was a broken bottle in {A_his} fist with black "
             "blood dried on it, so {A} hurt it before it finished. {B} crawled in through the windows on {B_his} stomach "
             "and dragged {B_his} {A_rel} out by the jacket, an inch at a time, because the frames were too narrow for two "
             "people. {B_His} forearms are scraped raw from the glass. I'm the one who taught this crew that a wreck is the "
             "safest place to wait if you get cut off out there."),
        ],
        "turned": [
            ("*", "Anokid", "BEHIND THE PUMPS",
             "We found {A} today under the deck of the gas station at the Overpass, and {A} had turned. When {B} spoke, the "
             "head came up and the thing behind the pumps made a sound that was nearly {B}'s name, and then it came at us. "
             "{B} told me to look away, so I did, and I heard it instead. Afterwards {B} knelt at the ditch and washed the "
             "knife for a long time. {A} was bitten the day {A_he} went missing, so every day we searched, this is what we "
             "were searching for."),
            ("*", "Anokid", "MY HAND ON THE MACHETE",
             "We found {A} today by the guardrail along the lower road at the Overpass, and {A} had turned. {B} ran to {A} "
             "before I could stop {B_him}, and {A} went for {B_his} throat. I pulled {B} back by the collar and did it "
             "myself with the machete, and {B} hit me in the face twice before {B_he} understood what had happened. {B_His} "
             "jacket is torn open at the shoulder where {A}'s teeth caught the cloth, and {medic} has gone over every inch "
             "of {B_his} skin under a lamp and found no bite. My lip is split where {B} hit me, and I don't care. If it had "
             "to be one of us with the machete, it had to be me."),
        ],
        "old": [
            ("*", "Anokid", "THE WORD ON THE MENU",
             "We found {A} today in the kitchen behind the taco restaurant at the Overpass, ten days after {A_he} went "
             "missing, and the cordyceps had covered {A_him} where {A_he} sat against the long grill. {A} had written "
             "something on the back of a paper menu and laid it on {A_his} knee, but the growth had crept over most of it, "
             "and the only word any of us could still read was {B}'s name. {B} wanted to go back in with the mask and cut "
             "the menu free. I said no, because the seal on our mask is cracked and that kitchen is full of spores, and "
             "tonight {B} slammed the bunkroom door in my face. Nobody will ever know what {A} wrote, and I'm the reason {B} "
             "won't either."),
            ("*", "Anokid", "FOUR DOORS LOCKED",
             "We found {A} today in the underpass at the Overpass, eight days after {A_he} went missing, sitting in the "
             "driver's seat of one of the stacked cars with the cordyceps grown through {A_him} and into the seat. A bite on "
             "{A_his} forearm had been bandaged with care, so {A} knew, and {A_he} had locked all four doors from the inside "
             "so that whatever {A_he} became could not get out at us when we came looking. {B} stood at the window with a "
             "cloth over {B_his} mouth and a hand flat on the glass for a long time. We left the doors shut, because the "
             "spores in there would have killed us too. For eight days I told {B} that {A} was only lost, and all that time "
             "{A} was making sure we would be safe."),
        ],
        "enemy": [
            ("W", "Anokid", "NAILED TO THE PILLAR",
             "We found {A} today at the concrete pillar with the painted whistle at the Overpass, where the Scars had nailed "
             "{A_him} up by both hands and left {A_him} to die. They put an arrow into {A_his} stomach low enough that it "
             "would take hours, and {medic} thinks it took most of a day. {B} climbed onto the roof of a car to reach the "
             "nails and worked them out of the concrete with a claw hammer while I held {A}'s weight. {A} had scraped a "
             "groove into the paint of the pillar with {A_his} boot heel, back and forth, for as long as {A_he} could move. "
             "We spent that day at the other end of the Overpass because a scout swore {A} had been seen near the toll "
             "booth, and I believed the scout because it was the easier place to search."),
            ("W", "Anokid", "DRAGGED TO THE CORRAL",
             "We found {A} today in the corral at the west end of the Overpass. The Scars had tied a rope round {A_his} "
             "ankles and dragged {A_him} there behind a horse, and the skin was gone from {A_his} back and shoulders. Then "
             "they finished {A_him} with a hammer. {B} cut the rope, and {B_his} palms came away raw from the knot. The "
             "hoofprints were a day old, so {A} was dead before we even started looking, and I don't know if that makes it "
             "better or worse."),
            ("S", "Anokid", "ONE SHOT FROM THE GARAGE",
             "We found {A} today in the radio tower garage at the Overpass. The Wolves had tied {A_his} wrists with wire, "
             "made {A_him} kneel facing the wall and shot {A_him} once in the back of the head. {B} could not work the wire "
             "loose with {B_his} shaking fingers, so one of the fishermen did it while {B} held {A_his} head. We heard a "
             "single shot from the direction of that garage on the second morning of the search, and I told everyone it was "
             "a hunter."),
            ("S", "Anokid", "THE SALT SACK",
             "We found {A} today beside the burnt-out van on the shoulder at the Overpass, and the Wolves had killed "
             "{A_him}. Their dogs had tracked {A_him} from the road, and the bites on {A_his} forearms showed that {A} "
             "fought them off with bare hands before a Wolf shot {A_him} in the chest. {B} washed {B_his} {A_rel}'s arms "
             "with the water from our flasks before we wrapped {A_him}, because {B} said {A} would not want to come home to "
             "the village looking like that. {A} still had a sack of salt on {A_his} back. The Wolves had not even bothered "
             "to take it, and I will make sure the Elders know whose salt we are eating this week."),
        ],
        "fall": [
            ("*", "Anokid", "OFF THE END OF THE SPAN",
             "We found {A} today forty feet below the end of the collapsed span at the Overpass, lying across the rebar. {A} "
             "must have run along the deck in the dark, heading for the road home, and gone straight off the broken end. A "
             "bar of rebar had gone through {A_his} thigh, so even if the fall had not killed {A_him}, {A_he} could never "
             "have pulled free. {B} climbed down the broken concrete for an hour to reach {B_his} {A_rel} and cut both hands "
             "open on the steel doing it, and then we lifted {A} off together. {A} was only out on that road at night "
             "because I had told everyone to keep off it in daylight, and {A} did exactly what I said."),
            ("*", "Anokid", "THE SIGN ON ONE BOLT",
             "We found {A} today under the road sign at the Overpass, the one that has been hanging by one bolt since before "
             "any of us came here. The last bolt gave way while {A} was underneath, probably while {A_he} hid from the "
             "infected the shooting had brought in, and the sign came down across {A_his} chest. {A} was pinned to the road "
             "but alive for a while, because {A_he} had clawed at the asphalt until the nails broke. It took {B}, me and two "
             "others to lift the sign off. {B} folded {B_his} {A_rel}'s hands and wiped the grit off them with {B_his} "
             "sleeve. Every one of us has walked under that sign, and I said once that somebody should bring it down, and "
             "then I forgot about it."),
        ],
    },
}

MAPS["Chase"] = {
    "art": "",
    "sites": [
        "the parking garage's spiral ramp",
        "the footbridge over the sunken street",
        "the cruise terminal with the dead boarding gates",
        "the restaurant with the wall of cracked windows",
        "the harbour railing with the padlocks",
        "the ticket kiosk by the terminal doors",
        "the shuttle bus in the garage's second level",
        "the stairwell with the burnt banister",
        "the gift shop with the toppled postcards",
        "the baggage belt in the terminal hall",
        "the loading dock behind the restaurant",
        "the car on the garage roof with the doors open",
        "the pier with the chained gangway",
        "the sunken street with the knee-deep water",
    ],
    "raid": [
        ("*", "win", "SALINE FOR THE INFIRMARY",
         "We won at the Chase today, and the drop had eight bags of saline in it, the kind {medic} hangs above a bed to "
         "put water back into somebody. {A} wrapped each bag in {A_his} own shirt and coat for the ride home so none of "
         "them would split. {B} counted them out on the infirmary table twice. Eight bags is eight people we can keep "
         "alive through a bad night, and I want twenty."),
        ("*", "win", "ANTIBIOTICS OVER THE FOOTBRIDGE",
         "We won at the Chase today, and the best of it came home over the footbridge on a rope. The drop held a sealed "
         "box of antibiotics, forty doses, and two crates of tinned beans. The footbridge over the sunken street is one "
         "rusted beam now, so {B} walked it with a rope round {B_his} waist while {A} paid out the line, and then we "
         "sent the crates across on the same rope one at a time. It took most of the afternoon, and nobody fell. {Medic} "
         "counted the antibiotics twice when we got home and then sat down on the infirmary floor and cried, because "
         "there are two people in there who were going to die this week without them. Forty doses is not much for a camp "
         "our size, and I want more."),
        ("*", "win", "CLEAN CLOTHES ON THE BELT",
         "We won at the Chase today, and while the others loaded the crates of rice, {A} opened the last suitcase left "
         "on the baggage belt and found it full of clean clothes. There were four shirts, two pairs of trousers and a "
         "thick sweater, all folded and wrapped in plastic. {A} changed right there in the baggage hall, because the "
         "shirt {A_he} had on had been worn for five weeks and smelled like it. {B} held a sheet of plastic up in front "
         "of {A} and complained about the smell the whole time. Tonight the sweater went to {cook}, who has been cooking "
         "in a coat with the sleeves cut off. The rice will last us nine days, and I'm already trying to work out where "
         "the next nine come from."),
        ("*", "loss", "AN ARROW THROUGH THE NECK",
         "We lost at the Chase today, and I went down {dn} times on the pier and got dragged back up each time. Somebody "
         "had to run into the open to reach me every time, and the last time it was {A}, who took an arrow through the "
         "side of the neck doing it. The arrow missed the big vessel by the width of a finger, {medic} says, and {A} "
         "walked to the trucks holding the shaft still with both hands. {B} pulled it out in the infirmary while {medic} "
         "pressed, because {B} has the steadiest hands we have. We came home empty, and tonight {A} can only whisper. "
         "Those {dn} times were mine, and {A} paid for one of them."),
        ("*", "loss", "{A}'S HAND IN THE BUS DOOR",
         "We lost at the Chase today, and {A} came home with three fingers crushed. {A} was climbing through the folding "
         "door of the shuttle bus in the garage when it slammed on {A_his} hand, and the edge of the frame broke the "
         "fingers flat. {B} pried the door open with a pipe and pulled {A} out by the collar. {Medic} has splinted two "
         "of the fingers, but the third is broken in so many places that it will have to come off if it turns black, and "
         "{A} keeps lifting the bandage to check the colour. We came home with nothing, so supper was a thin soup of the "
         "last potatoes. I'll look at that finger myself in the morning, before {medic} does."),
        ("*", "loss", "{B}'S KNEECAP",
         "We lost at the Chase today, and {B} came home with {B_his} kneecap split in two. {B} fell hard on the concrete "
         "dock behind the restaurant, and {A} half carried, half dragged {B} all the way to the trucks with nothing in "
         "our hands. {Medic} says {B} won't walk without a crutch until the bone joins, if it joins at all. That's one "
         "fewer person I can send out tomorrow."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "EIGHT LEVELS UP THE GARAGE",
             "{A} died on the roof of the parking garage at the Chase, and we found {A_him} there this afternoon beside a "
             "car with all its doors open. Runners had chased {A} up the spiral ramp, all eight levels, and when the ramp "
             "ran out there was nowhere left to go. {A} climbed into the car and held the doors shut for as long as {A_he} "
             "could, and the windows were covered in handprints from the outside. {B} sat on the roof with {B_his} {A_rel} "
             "until dark and then carried {A} down all eight levels alone, pushing away every hand we offered. On the last "
             "ramp {B_his} knees gave out, and {B_he} went down on them without letting go. If I had sent the search to the "
             "garage first instead of the terminal, we would have been there that night."),
            ("*", "Anokid", "THE SUNKEN STREET",
             "We found {A} today in the sunken street at the Chase, on the bottom steps of the stairwell where the water is "
             "knee-deep. Clickers had caught {A} there in the dark and torn into {A_his} neck and arms so badly that {B} had "
             "to tell us who it was. {A} had taken the stairwell after the raid because it was the quiet way round the "
             "garage, and the water hid the sound of the Clickers moving until they were close. {B} waded in, lifted "
             "{A_item} out of the water and dried it on {B_his} shirt before we carried {A} up. On the way home {B} told me "
             "{A} had always been afraid of deep water and still took that way because it was shorter. I'm the one who "
             "showed everybody that way."),
        ],
        "turned": [
            ("*", "Anokid", "{A} AT THE BOARDING GATE",
             "{B} found {A} at the dead boarding gate of the cruise terminal at the Chase today, turned, standing at the "
             "desk with one hand flat on it. {A} had been bitten in the garage after the raid, and instead of coming home "
             "{A_he} walked to the far end of the terminal, as far from the road home as {A_he} could get, so that nobody "
             "from {camp} would run into {A_him} by accident. From across the hall {B} knew the coat and the line of the "
             "neck. {B} asked me to stay back with the bow, walked up behind {A} and used the knife quickly, before {A} "
             "could turn round. Afterwards {B} wouldn't say whether there was anything of {A} left in the face, and I'm not "
             "going to ask."),
            ("*", "Anokid", "AT THE PADLOCK RAILING",
             "{B} put {A} down today at the harbour railing at the Chase, where thousands of padlocks hang with names "
             "scratched on them. {A} had turned and was standing pressed against the railing with {A_his} back to us, and "
             "did not move until {B} said {A_his} name. Then {A} came at a run, the way Runners do, and {B} swung the pipe "
             "once and put {A_him} down. Afterwards {B} took {A_item} from the body and knelt by the railing for a long "
             "time. When {B} stood up there was a new padlock on the railing with both their names scratched into it. {B} "
             "had carried that padlock in {B_his} pocket, meaning to lock it there with {A} once the twelve weeks were over. "
             "I didn't know about it until today, and I wish I had."),
        ],
        "old": [
            ("*", "Anokid", "POSTCARDS ON THE FLOOR",
             "We found {A} grown into the floor of the gift shop at the Chase, among hundreds of scattered postcards, and "
             "{A} had been dead for days. The fungus had come up through the racks and into {A_his} chest, and the spores "
             "hung so thick in there that the lamp light turned yellow. {B} went in with a wet cloth over {B_his} face and "
             "picked one postcard off {A_his} lap, because there was writing on the back. {A} had written {B}'s name and one "
             "line before the pencil gave out: the medicine is under the counter. It was: two packets of antibiotics, ten "
             "feet from where {A} lay, and {A} had been too weak by then to carry them out. Those antibiotics are in the "
             "infirmary tonight, and I would give them back to have found {A} two days sooner."),
            ("*", "Anokid", "THE BAGGAGE BELT",
             "We found {A} in the baggage hall at the Chase, curled in the bend of the belt and grown into it, with a grey "
             "bloom spread over the rubber and up the wall behind. Most of {A_his} face was gone under the growth, so {B} "
             "knew {A} by {A_item} on {A_his} wrist, the one thing the fungus had not covered. {A} must have crawled in "
             "there hurt after the raid, because a trail of dried blood ran from the doors to the belt. {B} stood at the "
             "edge of the spores with a cloth over {B_his} mouth and asked me twice whether we could cut {A} free, and twice "
             "I said no. {B_He} walked out ahead of all of us and was sick by the doors. We searched the terminal for half a "
             "day before anyone thought of the baggage hall, and I was leading that search."),
        ],
        "enemy": [
            ("W", "Anokid", "CUT DOWN FROM THE GANTRY",
             "We found {A} this morning hanging from the boarding gantry of the cruise terminal on the Chase pier, where the "
             "Scars had strung {A_him} up by the wrists. They had cut {A_him} along both arms first, the long careful cuts "
             "they make on people they want found, and a sheet of paper with their circle drawn on it was nailed to {A_his} "
             "chest. {A} had gone back the night after the raid because {B} dropped the bag with our only set of surgical "
             "tools on the pier, and {medic} had two people waiting for those tools. {B} climbed the gangway to the gantry, "
             "cut the rope and held {B_his} {A_rel} against {B_his} chest the whole way down the ladder. The bag was lying "
             "under the gantry where the Scars had thrown it, so they knew exactly what {A} had come for. I want the ones "
             "who did this, and tomorrow I'm asking Isaac to send us back to the Chase."),
            ("W", "Anokid", "THE WHITE SCARF",
             "We found {A} at the end of the Chase pier with three arrows in {A_his} ribs and a white scarf tied over "
             "{A_his} face. The Scars cover the faces of the people they kill, and they think of it as respect. {A} had gone "
             "back after the raid with {B} for the crate of tinned meat we couldn't carry, and a Scar patrol on the pier "
             "split them up in the dark. {B} got home at midnight, and {A} didn't. This morning {B} took the scarf off {A}'s "
             "face and folded it into a small square, and tonight {B_he} threw it into the burn barrel by the gate when "
             "{B_he} thought nobody was looking. I saw it and didn't stop {B_him}. {B} has been cleaning the same rifle "
             "since supper, and I'm going to sit with {B} until {B_he} stop{B_s}. Fuck the Scars and their respect."),
            ("S", "Anokid", "THE WALL OF CRACKED WINDOWS",
             "The Wolves caught {A} at the Chase after the raid, and today we found {A} in the restaurant there, sitting "
             "against the wall of cracked windows, shot once in the back of the head. {A_His} hands were tied behind {A_him} "
             "with wire, and {A_his} face was so swollen that {B} knew {B_his} {A_rel} only by {A_item}, still tied at "
             "{A_his} neck. They had questioned {A} for a long time before they shot {A_him}, and {A} told them nothing, "
             "because no Wolf has come near the village since. {B} cut the wire with a fish knife, and when the blade would "
             "not fit between the wrists, {B_he} bent the wire open with {B_his} fingers until they bled. We will say the "
             "prayers over {A} at the shore tomorrow. I am going to ask the Elders to speak {A}'s name first, because {A} "
             "kept every one of us safe by keeping quiet."),
            ("S", "Anokid", "THE TICKET KIOSK",
             "We found {A} in the ticket kiosk by the terminal doors at the Chase, shot through the stomach, and {A} had "
             "lived long enough to bolt the kiosk door from the inside. The Wolves had stuck one of their patches to the "
             "glass to mark the spot, and left {A} there to bleed rather than spend another bullet. The blood had run down "
             "into the little tray where tickets used to be paid for. {B} broke the glass with an elbow, unbolted the door "
             "and carried {B_his} {A_rel} out into the open to say the prayer, because {A} had always hated small rooms. The "
             "cut on {B_his} elbow went down to the bone, and {B_he} did not notice it until we were in the boats. If we had "
             "gone looking last night instead of waiting for first light, {A} might still be breathing, and waiting was my "
             "choice."),
        ],
        "fall": [
            ("*", "Anokid", "UNDER THE PIER AT LOW TIDE",
             "{A} drowned at the Chase, and {B} found {B_his} {A_rel} this morning among the pilings under the pier when the "
             "tide went out. The gangway was chained at the foot, and the chain broke when {A} stepped onto it in the dark, "
             "carrying the bag of tinned fish we had left behind on the raid. {A} went into the harbour with the bag "
             "strapped across {A_his} chest, and it was heavy enough to keep {A_him} under. The strap was still buckled when "
             "{B} reached {A_him}, and {B} cut it before doing anything else. Then {B} carried {A} up the shore on {B_his} "
             "back, soaked to the waist, and wouldn't let anyone help. There were six tins in that bag, and {A} died for six "
             "tins because I left them on the pier."),
            ("*", "Anokid", "THE BANISTER AT THE TURN",
             "We found {A} today at the bottom of the burnt stairwell in the Chase garage, three floors down from where the "
             "banister gave way. The stairs were the only way out of the garage that night, because the ramps were full of "
             "infected after all the shooting, so {A} went down in the dark with one hand on the rail. At the second turn "
             "the rail was burnt through, and it came away in {A_his} hand like charcoal. {A} landed on {A_his} head and "
             "neck, and {medic} says it was quick, which is the only good thing in this entry. {B} stood at the bottom and "
             "looked up the shaft for a long time, counting the floors out loud, and then asked me why nobody had tested "
             "that rail. I went down those stairs myself last week, kept to the wall side, and never told anyone the rail "
             "was bad."),
        ],
    },
}

MAPS["Supermarket"] = {
    "art": "the",
    "sites": [
        "the car park under the drifts",
        "the cold aisle with the frosted freezers",
        "the courtyard with the frozen fountain",
        "the checkout lanes with the dead belts",
        "the stockroom behind the swinging doors",
        "the trolley bay with the buried trolleys",
        "the bakery with the stiff rolls",
        "the loading bay under the icicles",
        "the manager's office above the shop floor",
        "the pharmacy counter at the back",
        "the cereal aisle with the collapsed shelving",
        "the roof hatch with the snow chimney",
        "the delivery truck stuck in the lot",
        "the cart corral at the entrance",
    ],
    "raid": [
        ("*", "win", "THE SHOPPING TROLLEY",
         "We won at the Supermarket today, and I put down {k} of the {enemy}, more than I want to remember. With the "
         "beans and tinned fish, {A} pushed home a shopping trolley from the trolley bay, one wheel squealing the whole "
         "way. {B} called it a waste of a good back until {A} moved the whole morning's water in it in one trip. I think "
         "{A} should get first pick of the beans tomorrow."),
        ("*", "win", "NOBODY HURT",
         "We won at the Supermarket today, and for once nobody came home with worse than a bruise. We loaded up from the "
         "stockroom behind the swinging doors: sacks of rice, a crate of tinned peas and a box of candles. {A} counted "
         "the sacks out loud every few minutes on the way home because {A_he} could not believe it, and on the third "
         "time {B} started counting along just to annoy {A_him}. The rice alone will feed {camp} for eight days."),
        ("*", "win", "THE ROLL ON THE COOK'S TABLE",
         "We won at the Supermarket today, and the best of the haul came from the storeroom behind the bakery: six sacks "
         "of flour, sealed in plastic and still dry, and a tin of yeast that {cook} swears is still alive. {B} also "
         "brought back one of the old bread rolls from the bakery shelf, hard as a stone, and set it on {cook}'s table "
         "as a joke. {Cook} soaked it in water for an hour and then ate it in front of {B}, slowly, and said it was not "
         "bad. {A} cut {A_his} hand on a broken shelf getting the sacks down and needed six stitches, and complained "
         "more about missing the roll. Six sacks means bread every other day for two weeks, and the kids get the first "
         "loaves."),
        ("*", "loss", "A BLADE ABOVE {A}'S COLLARBONE",
         "We lost at the Supermarket today, and I went down {dn} times before it was over. The worst of it was {A}, who "
         "went down at the loading bay with a blade driven into the side of {A_his} neck just above the collarbone. {B} "
         "carried {A} out with a thumb pushed into the wound the whole way and never let the pressure off, even when "
         "{B_his} arm started to shake. {Medic} says the blade missed the artery by the width of a finger. {A} can't "
         "turn {A_his} head and can only whisper, and keeps whispering that {A_he} {A_is} fine. Every time I went down, "
         "somebody had to stop and drag me up, and when {A} needed them there was nobody spare."),
        ("*", "loss", "THE SHELF IN THE CEREAL AISLE",
         "We lost at the Supermarket today, and {B} lost two toes in the cereal aisle. {B} grabbed the shelving to pull "
         "{B_himself} up after going down, and the rusted run of it came over and pinned {B_his} foot under a steel "
         "upright. {A} lifted it with a crowbar, and the two smallest toes stayed under the shelf. {Medic} closed the "
         "stumps tonight. {B} keeps apologising for the noise, and I told {B_him} twice that nobody blames {B_him}."),
        ("*", "loss", "{A} HELD THE CUT SHUT",
         "{A} came home from the Supermarket today holding {A_his} own stomach closed, and we came home with nothing "
         "else. It happened by the delivery truck in the lot: {A} went down with a long cut across the belly, and {B} "
         "wrapped {B_his} jacket round it and tied the sleeves behind {A_his} back. {Medic} says the blade opened the "
         "skin and the fat but stopped short of the gut, and put thirty stitches in it. Tomorrow we eat the last of the "
         "oats."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE COLD AISLE",
             "We found {A} today in the cold aisle at the Supermarket, between two rows of dead freezers, and the infected "
             "had killed {A_him}. The noise of the raid had drawn them in from the streets and they had packed into the dark "
             "behind the freezers, and {A} walked into that aisle after the raid looking for the tinned milk the kids need. "
             "They pulled {A_him} down from behind. {A} fought, because two of them lay dead beside {A_him} with their "
             "skulls smashed in by the freezer handle {A} had torn loose. {B} knelt and wiped the blood off {B_his} "
             "{A_rel}'s face with {B_his} sleeve, over and over, long after it was clean. There was not a single tin of milk "
             "in that aisle, and I am the one who said there might be."),
            ("*", "Anokid", "{A} AT THE CHECKOUT LANES",
             "We found {A} today in the checkout lanes at the Supermarket, lying across one of the dead belts, and Clickers "
             "had killed {A_him}. {A} had hidden in the lanes after the raid to wait for the infected to leave the car park, "
             "and Clickers hunt by sound, so one cough would have been enough. And {A} had a cough all week and kept saying "
             "it was nothing. {B} took {A_item} off the little tray at the end of the belt, where {A} had set it down to "
             "have both hands free, and we carried {A} home on a shop door. {Medic} had been giving {A} a spoon of syrup for "
             "that cough every night and asked me twice to keep {A} off the raids until it cleared. I said we needed "
             "everyone."),
        ],
        "turned": [
            ("*", "Anokid", "BY THE FOUNTAIN IN THE COURTYARD",
             "We found {A} today at the dry fountain in the Supermarket courtyard, and {A} had turned into a Runner. It was "
             "kneeling at the stone lip with its face down in the empty basin as if trying to drink, and {B} knew {A_him} "
             "from the striped scarf and the way the hair was tied. The bite on {A}'s wrist was two days old, so it happened "
             "after the raid, when {A} went back for {B}'s pack with {B}'s letters in it. {B} said {A}'s name across the "
             "courtyard, quietly, and the thing looked up. Then {B} did what {A} had asked {B_him} to do long ago, back on "
             "the road, while the rest of us held the gate. I told {A} to leave that pack, but I didn't make {A_him} leave "
             "it."),
            ("*", "Anokid", "THE MANAGER'S OFFICE",
             "{B} ended our search today in the manager's office above the shop floor at the Supermarket, and {B} did it "
             "alone. Through the office glass we could see someone sitting at the desk with their head on their folded arms, "
             "the way a tired person sleeps, and {B} knew the coat before anyone else did. When we called out, the head came "
             "up and the screaming started, and we knew it had turned. {B} asked the rest of us to stay at the bottom of the "
             "stairs, because {B} did not want strangers to be the last thing it saw. Then {B} went up, shut the door, and "
             "came down a few minutes later with a bloody hatchet and the coat over one arm. We buried the coat with the "
             "body tonight. I didn't argue about going up with {B}, and I should have."),
        ],
        "old": [
            ("*", "Anokid", "{A} SEALED IN THE FREEZER",
             "We found {A} today in one of the dead chest freezers at the Supermarket, two weeks after {A_he} went missing, "
             "and the cordyceps had grown out of {A_him} across the inside of the glass lid. {A} had climbed in and pulled "
             "the lid shut after a bite on the shoulder, because a closed freezer was the one place {A} could turn without "
             "hurting anyone, and {A_he} had wedged the handle from inside with a spoon. {B} put a gloved hand flat on the "
             "lid over {B_his} {A_rel}'s face and kept it there until we pulled {B_him} away, because the seal had cracked "
             "and spores were seeping out round the edge. We taped the lid shut with every roll of tape we had. {A} looked "
             "after all of us to the very end, and we spent those two weeks searching the wrong streets because of me."),
            ("*", "Anokid", "BEHIND THE PHARMACY COUNTER",
             "We found {A} today behind the pharmacy counter at the back of the Supermarket, eight days after {A_he} went "
             "missing, and {A} has become part of the growth that fills that corner from floor to ceiling. We knew it was "
             "{A} because {A_item} lay on the counter, set down neatly. {A} must have gone back after the raid for the "
             "antibiotics we had to leave behind, and the spores behind that counter were too thick to breathe. Beside "
             "{A_item} was a sealed bag of antibiotics, packed and tied for carrying, so {A} had found them before the "
             "spores took {A_him}. {B} hooked the bag off the counter with a pole and carried it home without once looking "
             "back. {Medic} has given out three doses from it already tonight. We could not bring {A} home, and I'm writing "
             "it plainly so nobody goes back to check."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} IN THE CART CORRAL",
             "We found {A} today at the entrance of the Supermarket, hanging by the wrists from the metal bars of the cart "
             "corral, where the Scars had left {A_him} for us. There were four arrows in {A_his} legs and none in {A_his} "
             "body, so {A_he} hung there and bled for hours before {A_he} died. {A} had gone back after the raid for the box "
             "of antibiotics we left in a cart when we pulled out, and the antibiotics were gone. {B} cut {B_his} {A_rel} "
             "down and tried to bring the arms down from over the head, where they had set stiff, and kept trying until "
             "{medic} took {B_his} hands and held them. Tonight the quartermaster asked who goes on the next Supermarket "
             "run, and {B} said {B_he} would, and I said no, and {B} walked out of the room. I'll let {B} hate me for a few "
             "days if it keeps {B_him} away from that corral."),
            ("W", "Anokid", "A WHISTLE IN {A}'S MOUTH",
             "We found {A} today in the loading bay at the Supermarket, sitting against the wall with an arrow through each "
             "knee and a Scar whistle pushed between {A_his} teeth. {Medic} thinks {A} lasted a day and a night in there. "
             "{A} had split off from us at the trucks to fetch {B}, who had gone back for a pack, and {B} came back alone "
             "ten minutes later. {B} has the whistle now and won't give it up. Fuck, ten minutes."),
            ("S", "Anokid", "A BOW SNAPPED IN HALF",
             "We found {A} today in the middle of the car park at the Supermarket, shot twice in the back and laid face down "
             "with {A_his} own bow snapped in half across {A_his} shoulders. The Wolves wanted us to see that from the road, "
             "and we did. {A} had gone back to the Supermarket after the raid to look for {B}, who was late to the boats "
             "with a twisted ankle, and the Wolves must have caught {A} crossing the open ground. {B} came limping into the "
             "village two hours later, and since we brought {A} home {B} has been sitting outside the prayer house with the "
             "two halves of the bow across {B_his} knees, refusing food. I should have kept everyone at the boats and sent "
             "nobody back for anyone."),
            ("S", "Anokid", "{A} IN THE DELIVERY TRUCK",
             "We found {A} today in the cab of the delivery van stuck in the lot at the Supermarket, sitting at the wheel "
             "with {A_his} throat cut and a Wolf patch pushed into {A_his} mouth. There were dog bites on {A_his} forearms, "
             "so the Wolves had run {A_him} down with their dogs before they put {A_him} in the cab for us to find. {A} had "
             "stayed behind after the raid to help a wounded fisherman into that van to hide, and the fisherman limped home "
             "alone the next morning and told us where to look. {B} pulled the patch out of {B_his} {A_rel}'s mouth and put "
             "it in {B_his} own pocket, and asked us not to tell the Elders, because they would want it as proof and {B} "
             "could not bear to hand it over. We prayed over {A} beside the van and carried {A_him} home to bury on the "
             "hill. I sent the search to the wrong end of the lot first, because I did not trust a frightened man's "
             "directions."),
        ],
        "fall": [
            ("*", "Anokid", "THE LADDER UNDER THE ROOF HATCH",
             "We found {A} today in the stockroom behind the swinging doors at the Supermarket, lying among split crates "
             "under the roof hatch with {A_his} neck broken. {A} had climbed up to the roof after the raid to look over the "
             "car park, because two of our people were missing and {A} wanted to see which way they had gone. The rusted "
             "ladder under the hatch tore loose from the wall, and {A} fell twenty feet onto concrete. Both of the people "
             "{A} was looking for were back in {camp} before dark. {B} sat on a crate beside {B_his} {A_rel} for an hour, "
             "and when we came to lift {A}, {B} wanted to carry {A_him} alone, so we let {B_him}. I never checked whether "
             "that ladder would hold anyone."),
            ("*", "Anokid", "THE LOADING BAY SHUTTER",
             "We found {A} today under the loading bay shutter at the Supermarket, a steel door as wide as a truck that came "
             "down when its rusted chain snapped. {A} had gone back after the raid for a crate of tinned soup we had seen in "
             "the bay and ducked under the half-open shutter to reach it. It pinned {A} across the hips. {A} scratched at "
             "the concrete until {A_his} fingernails came off, and the crate was just out of reach. {B} and three of us "
             "lifted the shutter with crowbars, and {B} pulled {B_his} {A_rel} out with {B_his} face turned away. I keep "
             "asking myself whether {A} called out for us, and whether we were close enough to hear."),
        ],
    },
}

MAPS["Financial Plaza"] = {
    "art": "the",
    "sites": [
        "the plaza with the dry fountain and the bronze bull",
        "the bank lobby's marble hall",
        "the trading floor with the blank screens",
        "the revolving doors of the tower",
        "the underground parking ramp",
        "the glass skybridge between the towers",
        "the coffee cart on the plaza",
        "the lobby security desk with the monitors",
        "the executive floor with the long table",
        "the loading dock behind the exchange",
        "the stairwell lit by the one working lamp",
        "the empty vault with the open door",
        "the fire stairs down to the tunnel",
        "the shoeshine stand in the arcade",
    ],
    "raid": [
        ("*", "win", "A TOOLBOX IN THE BRONZE BULL",
         "We won at the Financial Plaza today, and besides two crates of tinned fish we came home with a toolbox from "
         "the maintenance hatch in the base of the bronze bull. {A} noticed the hatch because the paint round it was "
         "newer than the rest of the bull, and {B} spent ten minutes working it open with a knife and split a thumbnail "
         "doing it. Inside was a full set of spanners, a hand drill and three boxes of screws, all oiled and wrapped in "
         "cloth by somebody who meant to come back for them. Tonight everyone at {camp} who fixes things was crowded "
         "round that toolbox as if it were supper. Whoever left it there never came back for it, and I'm going to make "
         "good use of it."),
        ("*", "win", "WATER FILTERS IN THE SECOND TOWER",
         "We won at the Financial Plaza today, and after {enemy} had nobody left to send, {A} and {B} crossed the glass "
         "skybridge into the second tower to see what was there. They went over on their stomachs, {B} first and {A} "
         "pushing the bag, because the glass is cracked in long lines and they wanted their weight spread out. In an "
         "office on the far side they found a case of water filters, the kind you screw onto a bottle, still sealed. The "
         "drop was rice and lamp oil. {Medic} says those filters mean no more boiling every cup for the sick, and nobody "
         "getting sick from the barrel water. I shouted at {A} and {B} for crossing that glass, and then I thanked them "
         "both."),
        ("*", "win", "PAINKILLERS ON THE TRADING FLOOR",
         "We won at the Financial Plaza today, and {k} of {enemy} went down to me before they ran out of people to send. "
         "The drop was tinned meat, and on the trading floor {A} found a first-aid case behind the blank screens with "
         "forty painkillers in a sealed bottle. {B} took a deep cut across the scalp from a falling screen and bled down "
         "{B_his} face the whole ride home, so {B} was the first to get one of those painkillers. There are three people "
         "in the infirmary who have been lying awake in pain for days, and tonight all three are asleep. I'll count that "
         "bottle again in the morning, because forty is not many."),
        ("*", "loss", "DOWN ON THE MARBLE",
         "We lost at the Financial Plaza today, and I went down {dn} times on the marble floor of the bank. The last "
         "time, {B} slid across the floor to reach me and opened {B_his} palm on broken glass from the heel of the hand "
         "to the fingers. {Medic} says it cut through a tendon, and two of {B}'s fingers won't bend now. {A} won't look "
         "at me, and I can't blame {A}. All of that, and we came home with an empty truck."),
        ("*", "loss", "THE EMPTY VAULT",
         "We lost at the Financial Plaza today, and {A} came home with {A_his} forearm cut to the bone. {A} had run into "
         "the open vault of the bank hoping something was left inside, found only dust, and met a knife at the door on "
         "the way out. {Medic} closed it with twenty-two stitches while {A} laughed, because {A} still can't believe the "
         "vault was empty. We brought home nothing, and I'm not laughing."),
        ("*", "loss", "GLASS IN {A}'S EYE",
         "We lost at the Financial Plaza today, and {A} lost {A_his} right eye. A sheet of glass burst in the "
         "underground parking ramp, a shard went into the eye, and {A} pulled it out {A_himself} before anyone could "
         "stop {A_him}. {B} tied {B_his} sleeve over the eye and led {A} out by the hand, because the blood was running "
         "into the other eye too. {Medic} worked on it for an hour tonight and says the eye is gone, and the danger now "
         "is the fever that comes after. We brought home nothing, so the stores are down to two days. {A} is already "
         "asking when {A_he} can go out again, and I don't have an answer I could say to {A_his} face."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "UNDER THE GREAT ARCH",
             "We found {A} dead in the marble hall of the bank at the Financial Plaza, under the great arch, with dust "
             "settling on {A_his} open eyes. Clickers had been nesting up in the high balconies, and they came down all "
             "together when {A} dropped the lantern. {A} had gone in after the raid for the bag of painkillers we dropped "
             "behind the counter, because it was the only one we had. {B} straightened {B_his} {A_rel}'s coat and closed "
             "{A_his} eyes, and even those small sounds echoed round the marble. We'll get {A} out when the balconies are "
             "quiet, which won't be soon. The painkillers were still in {A_his} hand, and tonight three people in the "
             "infirmary are asleep because of them."),
            ("*", "Anokid", "BY THE COFFEE CART",
             "Runners took {A} from three sides beside the coffee cart at the Financial Plaza, and {B} found {A_him} there "
             "this morning. {A} had stopped at the cart after the raid to fill a bag with the sugar packets still in its "
             "drawer, because {cook} had been asking for sugar for a week, and the Runners came out of the arcade while {A} "
             "was bent over the drawer. {B} sat on the kerb next to {B_his} {A_rel} for the rest of the morning and wouldn't "
             "drink when I brought water. {B_He} wouldn't take the bag of sugar from me either, so I carried it home myself, "
             "and {cook} cried when I handed it over. Some of that sugar went into the porridge tonight, and I couldn't eat "
             "mine."),
        ],
        "turned": [
            ("*", "Anokid", "AT THE HEAD OF THE TABLE",
             "{B} put {A} down today on the executive floor of the tower at the Financial Plaza, at the head of the long "
             "table, where {A} had gone to wait for the end. {A} was bitten in the plaza after the raid. Long before that, "
             "{A} and {B} had promised each other that whoever was bitten first, the other would be the one to do it. {B} "
             "saw the scarf first, and then the shoulders heaving. {B_He} walked the long way round the table so that {A} "
             "would come at {B_him} along it, and did it with the knife when {A} reached the end. Then {B} sat in the chair "
             "beside {A} until we came up. I had hoped neither of them would ever have to keep that promise."),
            ("*", "Anokid", "THE SHOESHINE STAND",
             "{B} found {A} turned in the arcade at the Financial Plaza this morning, sitting up on the old shoeshine stand "
             "with one foot kicking at nothing. {A} had gone in there after the raid to sit down, because the bite on "
             "{A_his} ankle was already burning and {A} knew what it meant. {B_He} knew the boots, because {B_he} had "
             "resoled them for {A} last month, and {B_he} did it with the pipe when {A} came down off the stand. That's all "
             "I'm putting down."),
        ],
        "old": [
            ("*", "Anokid", "THE VAULT AT THE BACK",
             "We found {A} today at the back of the open vault in the bank at the Financial Plaza, sitting against the "
             "safe-deposit boxes with white growth over {A_his} face, and the fungus had climbed the boxes behind {A_him} in "
             "neat rows. {A} had crawled into the vault after the raid with a wound in {A_his} leg, because the vault has "
             "one way in and {A} could watch it. {B} stood at the door in the haze of spores, said {B_his} {A_rel}'s name "
             "once into the steel and came back out with {B_his} eyes streaming. We can't carry {A} out without filling the "
             "bank with spores. I've written down exactly where {A} is, so we can come back for {A} when we have proper "
             "masks."),
            ("*", "Anokid", "GROWN TO THE SECURITY CHAIR",
             "We found {A} behind the dark monitors of the security desk in the tower at the Financial Plaza, sitting "
             "upright and grown into the chair, with a white stalk pushed out through {A_his} collar and bent toward the "
             "glass doors. {A} must have shut {A_himself} in behind the desk's glass to get away from the infected after the "
             "raid, and the spores from the vents did the rest while we searched the wrong streets. {B} went in with a cloth "
             "over {B_his} face, took {A_item} off the desk where {A} had set it out for us, and shut the glass door again "
             "behind {B_him}. We taped that door shut. I picked which streets we searched, and the tower was last on my "
             "list."),
        ],
        "enemy": [
            ("W", "Anokid", "THE BRONZE BULL",
             "The Scars hung {A} from the horns of the bronze bull in the dry fountain at the Financial Plaza, so the whole "
             "plaza would see. They had taken {A_his} boots and cut both feet, so {A} could not have run even if {A_he} got "
             "loose. {A} had gone back after the raid because the youngest dog was still out there, and {A} was the only one "
             "it would come to. {B} climbed the bull, cut the rope, caught {B_his} {A_rel} in both arms and carried {A_him} "
             "home that way, through the gate, without putting {A} down once. The dog came home two days later on its own, "
             "thin and limping. Isaac has asked for my report on how {A} came to be out there alone, and I'm going to tell "
             "him the truth, which is that I let {A} go."),
            ("W", "Anokid", "UNDER THE SKYBRIDGE",
             "The Scars hung {A} by the ankles from the glass skybridge at the Financial Plaza, and we found {A_him} there "
             "this morning, hanging just above the paving. They had cut {A_him} the way they cut all of ours, and the blood "
             "had run down into {A_his} hair and dried there. {A} had gone back after the raid to look for {B}, who got cut "
             "off from us on the way out, and {B} made it home by the river road while {A} was still out looking. {B} "
             "reached the rope from a broken window in the tower, leaning so far out that two of us held {B_his} belt, and "
             "cut it with one stroke. Then {B} went down to the plaza and sat on the ground with {A}'s head in {B_his} lap "
             "until we brought the stretcher. {A} went back for {B}, and {B} was already safe at home, and that's the part I "
             "can't get past."),
            ("S", "Anokid", "THE EAR TAG",
             "We found {A} today on the loading dock of the exchange at the Financial Plaza, shot, with a Wolf's ear tag "
             "clipped through {A_his} cheek like the mark on an animal. {A} had gone back after the raid for the coil of "
             "good rope we left there, and {A} was alone because I had sent the others home ahead with the wounded. {B} cut "
             "the tag out of {A_his} cheek with a fish knife, threw it in the gutter and said the Prophet's words over {A} "
             "on the empty dock, loudly, the way {A} used to say them. We carried {A} home tonight with the rope {A} went "
             "back for wound round {B}'s shoulders. I sent the others home first, and that is the part I will carry."),
            ("S", "Anokid", "THE LAMP ON THE LANDING",
             "The Wolves shot {A} in the fire stairs at the Financial Plaza and laid {A_him} out on the landing under the "
             "one working lamp, with {A_item} set on the rail above {A_his} head to bring us in. They knew we would come for "
             "{A}. There were dog bites on both of {A_his} legs and a bullet in {A_his} chest. {B} went in anyway, against "
             "my word, came out with {A} over {B_his} shoulders and ran the whole way to the river, and a Wolf's shot hit "
             "the stair rail a hand's width from {B}'s head. I'm proud of {B} and angry with {B_him} at the same time, and I "
             "told {B} both. We will bury {A} at first light, and I'm keeping {B} close to me for the next few days."),
        ],
        "fall": [
            ("*", "Anokid", "THROUGH THE SKYBRIDGE GLASS",
             "{A} fell through the glass of the skybridge at the Financial Plaza, and we found {A_him} in the plaza below, "
             "lying among the pieces near the bronze bull. The glass cracked in a long star under {A_his} weight and gave "
             "all at once. {A} was crossing because the ground floor of the tower was full of infected after the raid, and "
             "the skybridge was the only way round them. {B} picked the glass out of {A}'s hair and face before anyone else "
             "could touch {A}, and cut {B_his} own fingers doing it and didn't stop. We'll carry {A} home tomorrow, when the "
             "plaza is quieter. I crossed that skybridge myself and told everyone it held."),
            ("*", "Anokid", "THE LAST STEP IN THE DARK",
             "{A} died at the bottom of the tower stairwell at the Financial Plaza, after the one working lamp went out and "
             "{A} missed the last step in the dark. The fall cracked the back of {A_his} head on the rail. {B} found {B_his} "
             "{A_rel} there this morning and sat in the dark with {A} until daylight reached the bottom of the shaft, and "
             "nobody could talk {B} out of it. I've taken {B} off the list for today. It was one step, and I keep coming "
             "back to that."),
        ],
    },
}

POOLS = {}

POOLS["raid.win"] = [
    ("*", "", "THE LONG WAY ROUND",
     "We won today, and we took the long road home because {B} wouldn't let us take the short one. {B} said that the "
     "{enemy} would be going home along the short road past {site} too, angry and with nothing to show for the day, "
     "and that we'd meet them with full trucks. {A} said the long road would cost two hours and a can of fuel, and "
     "{A} was right about that. Nothing happened on the long road, and we'll never know if anything was waiting on "
     "the short one. I sided with {B}, and I'd do it again tomorrow, even though that can of fuel was one we needed."),
    ("*", "", "LIGHTS IN THE SICK ROOM",
     "We won at {map} today and brought home four cans of fuel for the generator, so the lights are on in the sick "
     "room again tonight. For nine nights {medic} has been stitching by candlelight with somebody holding a second "
     "candle close to the wound. {A} carried two of the cans all the way from {site} and {B} the other two from "
     "{site2}, and {B}'s palms are blistered across the middle from the thin wire handles. Everybody walked home on "
     "their own legs, which hasn't happened in a while. Four cans will run the generator for about twelve nights if "
     "we only use it in the sick room, and that's the only place it's going to be used."),
    ("*", "", "{A} SHOOK FOR AN HOUR",
     "We took the supplies at {map} today, and once it was over {A} shook for an hour and couldn't stop. It was "
     "{A_his} first raid since {A_his} arm came out of the sling, and {A_he} hadn't told anybody how frightened "
     "{A_he} {A_was} about going back. At {site} {A} was steady and did everything right, and the shaking only "
     "started in the truck on the way home. {B} wrapped a blanket around {A_his} shoulders and held a cup of tea to "
     "{A_his} mouth because {A_his} hands couldn't keep it level. We came home with a box of antiseptic and three "
     "rolls of bandage, which {medic} hugged like a baby. I asked {A} if {A_he} wanted to sit out tomorrow, and "
     "{A_he} said no before I'd finished asking."),
    ("*", "", "TWO TAPS AND ONE",
     "We won today and came home with a full sack of salt, so we can finally cure the meat that's been going off in "
     "the cold room. On the drive out {B} taught {A} the shoulder taps {B} uses when it's too loud to talk: two taps "
     "to move, one tap to stop, two and one to fall back. {A} kept getting them wrong and tapped everybody in the "
     "truck to practise, including me. By the time we got to {site2} {A} had them by heart. {Cook} is salting the "
     "meat tonight. I'm asking {B} to teach me the taps tomorrow, because I was the only one in that truck who still "
     "didn't know them."),
    ("*", "", "AMMUNITION ON THE TABLE",
     "We won today, and the haul had three boxes of ammunition in it, which is more than we've brought home in a "
     "month. {A} tipped them out on the kitchen table and sorted the rounds into piles by size, and {B} wiped every "
     "one of them dry with a rag and checked it for dents. They worked until midnight, and nobody else was allowed "
     "to touch the table. Before today we were down to five shots each, and I had started telling people to carry "
     "knives as well. Tomorrow I can send everyone out with a full load, and that's the first time I've been able to "
     "say that since we came here."),
    ("*", "", "A NEW HANDLE",
     "We won today, and {A}'s hatchet came home in two pieces. The handle split at {site}, and {A} carried the head "
     "home in {A_his} pocket and the broken handle under {A_his} arm, because that hatchet came from {A_from} and "
     "has been with {A_him} the whole way. I put {k} of theirs down today and came home without a scratch, while {A} "
     "came home with a bruise the size of a plate on {A_his} side. {B} has been sitting by the stove since supper "
     "carving a new handle from an old chair leg, and {A} hasn't gone to bed either, because {A_he} want{A_s} to "
     "watch every cut."),
    ("*", "", "TOO EASY",
     "We won at {map} today, and it was the easiest raid we've had in a month. Nobody got worse than bruises, we "
     "filled every sack at {site}, and we were home by two in the afternoon. Nobody trusted it. {A} checked the "
     "trucks twice for anything that might have followed us, and {B} stood at the gate until dark with {B_his} hand "
     "on {B_his} weapon. I don't trust it either, so we're doubling the watch tonight."),
    ("*", "", "THREE STRIPS OF ANTIBIOTICS",
     "We won today and brought home three strips of antibiotics, the first we've had in two weeks. One of the kids "
     "has had an ear infection for five days, and {medic} has been sitting up with the kid every night with nothing "
     "to give but warm cloths. {A} carried the strips inside {A_his} shirt the whole way from {site} so they "
     "couldn't get lost or crushed, and {B} walked next to {A_him} and asked every ten minutes if they were still "
     "there. {Medic} gave the first dose before {A} had even taken {A_his} boots off. By supper the kid was asking "
     "for food, and {B} sat on the end of the cot and fed the soup one spoon at a time. Three strips is enough for "
     "two courses, and I already know who the second one will be for."),
    ("*", "", "THE SONG AT THE TRUCKS",
     "We won today, and the waiting at the trucks was easier than usual because {A} hummed. {A} does it when {A_he} "
     "{A_is} nervous, a thin old tune with a few notes missing, and today {B} picked up the second line and hummed "
     "it under {A}'s. Then two more of the people waiting joined in, quietly, until it was {A_his} turn to go in. We "
     "came home with flour and two jars of honey. I don't know the name of the song, and I didn't ask in case it "
     "stopped."),
    ("*", "", "THE NAIL",
     "We won today, and the worst moment came afterwards, when {A}'s pack strap caught on a nail at {site} while "
     "{A_he} {A_was} carrying out the last sack. {A} was stuck with {A_his} back to the room and couldn't turn "
     "around, so {B} cut the strap with one stroke of a knife and they both fell through the doorway together. {B} "
     "pulled the nail out of the wall, brought it home and put it on the shelf above {B_his} bunk, and {B_he} won't "
     "tell me why."),
    ("*", "", "SIX DAYS ON THE SHELVES",
     "We won today and brought home more tins than we had sacks for. At {site} the sacks were already full, so {B} "
     "tied the sleeves of {B_his} coat shut and filled the coat with tins, and {A} and {B} carried it to the trucks "
     "between them like a stretcher. On the drive home {A} said the haul would feed the whole camp for a week, and "
     "{B} said four days at most, and they argued about it all the way to the gate. {Cook} settled it by weighing "
     "everything on the kitchen scale and working it out against our ration: six days. {B}'s coat has a split seam "
     "under one arm now, and {A} has offered to sew it. Six days is the most food we've had in the storeroom at once "
     "this month."),
    ("*", "", "THE COURIER",
     "We won at {map} today, and {A} got our supplies to the trucks faster than I've ever seen anyone do it. Before "
     "the outbreak {A} carried parcels across a city by bicycle, and {A_he} still move{A_s} like it: fast, quiet, "
     "close to the walls, never stopping to look at anything twice. {B} was supposed to carry the other end of each "
     "load from {site2} and swore at {A} the whole way to make {A_him} slow down. {A} didn't slow down once. I put "
     "{k} of theirs down today, and I still think {A} did more for the haul than I did. Tomorrow I'm putting {A} on "
     "carrying again, and {B} can find a partner with shorter legs."),
    ("*", "", "{A} CAN'T HEAR US",
     "We won today, and {A} came home deaf in the left ear. Something blew up close to {A} at {site}, and {A_he} "
     "walked back to the trucks with blood on {A_his} collar and the whole world ringing. All evening {B} has had to "
     "shout everything twice, and the kitchen laughed every time {A} answered a question nobody had asked. We "
     "brought home batteries and a box of nails, and {A} sorted the nails by size at the table without hearing a "
     "word around {A_him}. {Medic} says the hearing should come back within a week but might not come back fully. "
     "{A} laughed along with the rest of us, but I saw {A_him} pressing on that ear when {A_he} thought nobody was "
     "watching, so I'm sending {A_him} back to {medic} in the morning."),
    ("*", "", "PEACHES ON THE TAILGATE",
     "We won today, and when it was over {A} couldn't stand up. {A_He} had been crouched behind a low wall near "
     "{site} for most of the afternoon, and both knees had locked so hard that {A_he} had to crawl the first few "
     "yards. {B} laughed until {B_he} had to sit down, then carried {A_his} bag and let {A} lean on {B_his} shoulder "
     "all the way to the trucks. None of us had eaten since before dawn, so I opened a tin of the peaches from the "
     "haul and we passed it round on the tailgate before we drove off. I'm not sorry about that tin."),
    ("*", "", "GLASSES FOR {A}",
     "We won today, and among the supplies at {site} there was a pair of reading glasses, and they fit {A}. {A_His} "
     "own pair broke a long time ago, and since then {A_he} {A_has} been asking other people to read labels for "
     "{A_him}. {B} found the glasses in a coat pocket and tried them on every one of us on the drive home before "
     "handing them to {A}. Tonight {A} read every tin label in the storeroom out loud, then a page of an old "
     "magazine, then the instructions on a bottle of disinfectant. It was the best thing in the haul, and it weighed "
     "about as much as a spoon."),
    ("*", "", "ELEVEN TINS IN THE PIT",
     "We won today, and {A}'s nose kept half the camp from getting sick. A dozen of the tins we brought home from "
     "{site} had lids that bulged outwards, and {A} opened one, smelled it and threw it straight into the rubbish "
     "pit. {B} wanted to keep the rest and boil them hard, because they were mostly meat. {A} opened every one of "
     "them on the kitchen step and smelled each one, and eleven of the twelve went in the pit. {Cook} took {A}'s "
     "side, and {B} sulked through supper. Eleven tins of meat in the pit hurt to watch, but I'd rather that than "
     "eleven people with their faces in a bucket."),
    ("*", "", "ONE HEEL OF BREAD",
     "We won at {map} today, and {A} and {B} did it on one heel of bread between them. There wasn't enough breakfast "
     "this morning, so they gave theirs to the kids and said they would eat on the road. While they waited at the "
     "trucks for their turn to go in, {A} found the heel of bread in a pocket, broke it in two and gave {B} the "
     "bigger half, and they passed one canteen back and forth until it was empty. We came home with two sacks of "
     "rice, a crate of tinned tomatoes and a tub of lard, and {cook} put a full plate in front of each of them "
     "before anyone else was served. {B} ate so fast that {B_he} had hiccups for an hour. Tomorrow nobody goes out "
     "without breakfast, even if I have to give up mine."),
    ("*", "", "THE ROOM BEHIND THE SIDE DOOR",
     "We won today, and afterwards {B} opened a side door at {site} and found a storeroom that nobody had touched. "
     "It was dry, the dust on the floor had no footprints in it, and there were four shelves of tins nobody had "
     "opened. {A} sat down on a crate and cried quietly at the sight of them, because the last time {A_he} saw that "
     "much food in one place was in {A_from}, before it fell. We took everything, even the dented tins, and {A} "
     "carried the heaviest box to the trucks and wouldn't let anyone help. That room is four extra days that nobody "
     "planned for."),
    ("*", "", "FIVE MINUTES FOR A RING",
     "We won at {map} today, and on the way back to the trucks {B} found that {B_his} ring was gone. It's the only "
     "thing {B} still has from before, and {B_he} think{B_s} it slipped off at {site} when {B_he} pulled {B_his} "
     "gloves off to bandage a cut. After all that noise we couldn't stay long, but {B} begged, so I gave {A} and {B} "
     "five minutes and no more. {A} found it in the dust under a broken crate with a minute to spare, and dropped it "
     "into {B}'s palm. {B} has been turning it on {B_his} finger all evening. I'm glad I said yes, and I know it was "
     "the wrong call to make with a full truck waiting."),
    ("*", "", "ROPE ACROSS THE CREEK",
     "We won today, but getting the supplies home took almost as long as the raid. The bridge over the creek on the "
     "road back has been down for days, so we stopped at the bank with the trucks full and no way across. The crates "
     "couldn't go through water that deep, so {B} waded across first, and {A} threw a rope over from our side that "
     "fell short twice before {B} caught it and tied it to a post. They pulled twelve crates across one at a time, "
     "hand over hand, and not one of them went in the water. {A}'s palms are rope-burned raw from the base of the "
     "fingers to the wrist, and {medic} wrapped them in greased cloth. Tomorrow we take the long road, because an "
     "extra hour of driving costs less than {A}'s hands."),
    ("*", "", "COUGH MEDICINE",
     "We won today, and the haul had the one thing we needed most, two bottles of cough medicine. {A} has had a "
     "chest cough for nine days and shouldn't have come, but we were two people short, so {A} came and {B} spent the "
     "whole wait at the trucks rubbing {A_his} back and keeping a scarf over {A_his} mouth. At {site} {A} coughed "
     "until {A_he} brought up something brown. {Medic} gave {A} a big spoonful the minute we got through the gate, "
     "and tonight {A} has slept for four hours without waking up coughing. If we had lost today, I don't know how "
     "many more nights {A} could have coughed like that."),
    ("*", "", "A SACK OF SUGAR",
     "We won today, and the best thing in the haul was a full sack of sugar. {A} found it at {site} under the rice "
     "and carried it the whole way home in {A_his} arms like a sleeping child, because {A_he} didn't trust the "
     "bottom of the pack with it. {Cook} stirred two spoons into the oats tonight, and the kids went quiet the way "
     "they only do when the food is good. {B} let the smallest one lick the spoon and then pretended to want it "
     "back, and the kid ran around the kitchen table twice with it. Two of the grown-ups asked for a second spoonful "
     "and got told no. I'd go back for another sack tomorrow if I thought there was one."),
    ("*", "", "THE LAST MILE",
     "We won at {map} today and came home with every pack full, but {B} did the last mile on {A}'s back. We leave "
     "the trucks at the old depot a mile out so the engines don't draw anything to the gate, and we carry the packs "
     "the rest of the way. {B} had twisted an ankle during the raid and kept quiet about it until {B_he} tried to "
     "stand up at the depot and went down on one knee. {A} handed {A_his} own pack to me, put {B} on {A_his} back "
     "and walked the whole mile without stopping once. The ankle is the size of an orange tonight and the colour of "
     "a plum. I'm putting {B} on kitchen duty tomorrow, and {B_he} can complain about it to me."),
    ("*", "", "NOT A HOLIDAY",
     "We won today, {k} of theirs went down to me, and {A} wanted to celebrate it. At supper {A} stood up and said "
     "the day had felt like market day, and raised a cup of water to the people who did the most damage at {site}, "
     "and most of the table raised theirs back. {B} put {B_his} cup down and went outside. Those were people who "
     "came out for the same supplies we did, and some of them will be in a bed tonight with a wound like the ones we "
     "treat. I didn't stop {A}, but I didn't raise my cup either."),
    ("*", "", "A HAND ON A SLEEVE",
     "We won today, and while we were loading the last sacks in a dark room at {site}, {B} felt a hand close on "
     "{B_his} sleeve and nearly screamed. It was {A}, who had dropped the lamp and couldn't find the door. They "
     "finished loading like that, {A} holding on to {B}'s sleeve and {B} letting {A_him}. Neither of them has "
     "mentioned it since, so I won't either."),
    ("*", "", "STITCHES ON THE TAILGATE",
     "We won today, and {A} put the first stitches of {A_his} life into {B}'s leg on the back of the truck. {B} had "
     "a cut down the shin from {site}, so deep and bleeding so hard that it couldn't wait the two hours home. "
     "{Medic} wasn't with us, so before we even left {site2} I held the lamp on the tailgate while {B} talked {A} "
     "through every stitch: in here, out there, pull it flat, tie it twice. It took eleven stitches and almost an "
     "hour. {Medic} looked at them tonight and left every one of them in. {A} washed {A_his} hands three times "
     "before supper and still says {A_he} can feel the needle in {A_his} fingers."),
    ("*", "", "A RING OF ASH",
     "We won today, and {B} is sure it was because of the ash. Before every raid {B} pours a ring of ash from the "
     "stove around the trucks, because {B_his} grandmother did it around the house in the old days and nobody in "
     "that house ever got sick. {A} laughed at it all through breakfast and stepped over the ring on purpose. We "
     "came home with two crates of tins and a box of soap, and nobody worse than bruised. {B} has already asked for "
     "the ash bucket for tomorrow, and I'm not going to be the one who says no."),
    ("*", "", "FORTY OR FORTY-ONE",
     "We won today, and {A} and {B} have been arguing all evening about one tin. They counted the haul together at "
     "{site} before loading it, and {A} got forty-one tins while {B} got forty. At home they counted again at the "
     "kitchen table, and the answers came out forty, forty-one and forty, with half the camp watching and calling "
     "out the numbers. I put {k} of theirs down today, and nobody has asked me about that number once. I wrote forty "
     "in the book, because the low number is the one we can count on."),
    ("*", "", "SUPPER AT MIDNIGHT",
     "We took the supplies at {map} today, but we left before dawn and didn't get home until three hours after dark. "
     "{A} and {B} were still loading the last crates at {site} when the light went, and the drive back with no lamps "
     "took twice as long as the drive out. {Cook} had kept a pot of stew on the lowest fire since six, adding water "
     "every hour so it wouldn't burn, and was still sitting next to it when we came in. {A} fell asleep at the table "
     "with the spoon in {A_his} hand, and {B} took the bowl away before it tipped. {Cook} waited up for us until "
     "midnight, so tomorrow I'm doing the breakfast shift myself."),
    ("*", "", "NEW BOOTS",
     "We won today, and {A} did nearly the whole raid with one boot. The sole of {A_his} left boot tore off at "
     "{site} early on, so {A_he} wrapped the foot in sacking, and {B} walked on {A_his} soft side all the way back "
     "to the trucks so {A_he} could lean on {B_him}. There were two pairs of boots in the haul, and one pair fits "
     "{A} if {A_he} wear{A_s} two socks. {A} went to sleep with the new boots on, and I left {A_him} like that."),
    ("*", "", "NOBODY HURT",
     "We won today and nobody was hurt, not even a cut that needed a stitch. We came home from {site} with two "
     "crates of tins, a sack of oats and a box of candles, and {A} and {B} stood at the storeroom door afterwards "
     "just looking at the full shelves. {B} said we shouldn't get used to days like this. {B_He} {B_is} right, so "
     "I'm letting everyone sleep as late as they want tomorrow while it lasts."),
]

POOLS["raid.loss"] = [
    ("*", "", "THE BARLEY FOR THURSDAY",
     "We lost today's raid, and {B} came home holding {B_his} own scalp on. {B_He} fell on the stairs at {site}, and "
     "the edge of a step tore the skin back from {B_his} eyebrow almost to the crown, a flap the size of a hand. {A} "
     "held it down with a folded shirt all the way home and kept talking so that {B} would stay awake. {Cook} met us "
     "at the gate, looked at the empty truck bed and went straight back to the kitchen, and twenty minutes later "
     "there was a pot of barley soup for the wounded. That barley was meant for Thursday. {Medic} shaved half of "
     "{B}'s head and put twenty-two stitches into it by lamplight. We have no Thursday supper now unless tomorrow "
     "goes better than today."),
    ("*", "", "THE FLOOR {B} DIDN'T TRUST",
     "We lost at {map} today, and {A} fell through a floor at {site}. {B} had said the boards there felt soft, and "
     "{A} said it was only rot on the top layer and walked out onto them anyway. The floor dropped {A} about ten "
     "feet into the room underneath, onto a heap of broken furniture, and the shin bone of {A_his} right leg came "
     "out through the skin. {B} climbed down after {A_him} and held the leg straight while two of us lowered a door "
     "to use as a stretcher. Tonight {medic} pushed the bone back in and splinted it from the ankle to the knee, and "
     "says that if a fever starts in the next three days, the leg will have to come off. Supper was the quietest "
     "I've heard it. {B} said the floor felt wrong, and none of us listened, me included."),
    ("*", "", "THEY ALL CAME TO ME ABOUT {A}",
     "We lost at {map} today, and since we got home, four people have come to me one by one to blame {A}. This "
     "morning {A} argued that we should go to {map} instead of somewhere closer, because the supplies there are "
     "usually better, and everybody agreed with {A_him} at the time. {A} came home with {A_his} right ear torn half "
     "off at {site}, and {B} held the loose part against {A_his} head with two fingers the whole way back. {Medic} "
     "sewed it on tonight with nine stitches and says it might die and turn black in a few days anyway. I went down "
     "{dn} times myself, so I'm hardly the one to talk about anybody's day. I told each of them the same thing: I'm "
     "the one who decides where we go, so if they want somebody to blame, they can blame me."),
    ("*", "", "GLASS IN THE EYE",
     "We lost today, and {A} may lose the sight in {A_his} left eye. A window burst next to {A_him} at {site}, and a "
     "sliver of glass went into the eye itself, right through the coloured part. {A} kept it shut all the way home "
     "and didn't complain once, and {B} sat beside {A_him} in the truck bed holding a wet cloth over it. {Medic} got "
     "the glass out tonight with tweezers while {B} and I held {A_his} head still against the table. The whole eye "
     "is red to the edges, and {A} can only see light and shadow through it. {Medic} wants clean drops for it twice "
     "a day, and we don't have any, so tomorrow I'm going to trade the radio for some if anybody will take it."),
    ("*", "", "THE DRESSINGS STAYED IN THE TRUCK",
     "We lost today's raid, and {A} came home with a stab wound in the thigh that we couldn't pack until we reached "
     "the trucks. A blade went into {A_his} leg at {site}, deep enough that you could see the muscle move. The bag "
     "of dressings should have been on {B}'s back, but it was still under the seat of the second truck, because {B} "
     "had swapped it for an extra water can before we left. {B} pressed both hands on the wound all the way back "
     "from {site2} and was still shaking when {medic} took over. It needed eleven stitches inside the muscle and "
     "fourteen in the skin. I went down {dn} times myself and got dragged back up every time, so I never saw any of "
     "it happen. Tonight {A} told everyone that the bag had been {A_his} job. It was {B}'s, and I'm letting {A} take "
     "the blame tonight because {B} threw up twice behind the kitchen while the stitching was going on."),
    ("*", "", "WAKING {B} EVERY HOUR",
     "We lost today, and {B} took a blow to the side of the head at {site} that knocked {B_him} out cold for longer "
     "than I want to think about. {B_He} threw up twice in the truck and kept asking what day it was, and every time "
     "we told {B_him}, {B_he} asked again a minute later. {Medic} says {B} mustn't sleep for long tonight, so {A} "
     "has been waking {B_him} every hour and asking {B_his} name, my name and where we are. At midnight {B} got all "
     "three right. The left pupil is still bigger than the right, and {medic} says the next two nights decide it. We "
     "have nothing for the pain stronger than willow tea, so tomorrow we go out for painkillers before anything "
     "else."),
    ("*", "", "SOUP THROUGH A CLOTH",
     "We lost today, and {A} came home with {A_his} lower jaw broken in two places. {A_He} went down near {site2} "
     "and hit the edge of a concrete step face first, and {B} dragged {A_him} back to the trucks by the collar while "
     "{A_he} spat blood and pieces of tooth onto the ground. {Medic} wired the jaw shut tonight with fence wire "
     "boiled in the kettle, so for at least four weeks {A} will have to drink everything through the gaps in {A_his} "
     "teeth. {B} spent the evening pushing beans through a cloth with the back of a spoon to make something thin "
     "enough, and {A} got half a cup down before it hurt too much to swallow. We came home with nothing to mash, so "
     "tomorrow we need a win more than I've needed one all week."),
    ("*", "", "TWO WEEKS OF AMMUNITION",
     "We lost at {map} today and came home with less than we took out. Before we left I counted out two weeks of "
     "ammunition and arrows, and we spent nearly all of it, so the shelf in the store room is down to a single box. "
     "{A} was shot through the left calf at {site}. The hole at the front is the size of a fingertip, but the one at "
     "the back is as wide as a fist, with torn muscle pushed out through it. {B} tied a belt above the knee and half "
     "carried {A} to the trucks, and when {medic} cut the trouser leg away tonight, the whole calf had gone black "
     "and purple. What's left on that shelf comes to nine shots each, and with that we have to go out again the day "
     "after tomorrow."),
    ("*", "", "BACK BEFORE NOON",
     "We lost today's raid in less than an hour and were back at the gate before noon. {A} came home with a cut "
     "along the scalp that bled through three cloths, and {B} with a little finger bent sideways at {site}, which "
     "{medic} pulled straight while {B} bit down on a belt. We spent the rest of the day in the yard with nothing to "
     "unload, and {cook} didn't bother starting supper early. I keep adding it up: we burned a morning's fuel to "
     "lose in an hour."),
    ("*", "", "DRAGGED UP AGAIN",
     "We lost at {map} today, and I'm writing this left-handed because two fingers of my right hand are broken and "
     "splinted together. I went down {dn} times out there. The first time {A} pulled me up behind {site}, and the "
     "other times it was {B}, and once {B} took a blow across the back doing it that left a welt as wide as a belt. "
     "Every time somebody dragged me back up, that was somebody who couldn't do anything else while they did it. {A} "
     "split {A_his} lip open to the nose today and didn't say anything about it until we were home. I need to be "
     "better at staying on my feet, because they keep paying for it when I'm not."),
    ("*", "", "THROUGH THE HAND",
     "We lost at {site} today, and {B} came home with a blade wound clean through the left hand. It went in between "
     "the knuckles of the two middle fingers and came out of the palm, and {A} dragged {B} behind a wall with the "
     "blade still in it, because pulling it out there would have opened the vessels. {Medic} took it out tonight "
     "while {A} and I held {B}'s arm flat on the table, and the blood soaked through two towels before it slowed. "
     "{B} may never close those two fingers again. We came home with nothing, and the store has three days of food "
     "left in it. {B} told me before the raid that {B_his} hands were shaking, and I sent {B} in anyway."),
    ("*", "", "A SECOND TRUCK THAT ISN'T COMING",
     "We lost today, and {A} and {B} told the children at the gate that we had won and that the supplies were coming "
     "on a second truck. They said it because the kids had been waiting at the gate since noon, and neither of them "
     "could face it. {B} kept {B_his} right hand in {B_his} coat pocket the whole time so the kids wouldn't see it. "
     "A knife went through the palm at {site} and out the back, and {B} can't close the last two fingers. At supper "
     "one of the little ones asked me when the second truck would get here, so I told all of them the truth. I would "
     "rather they hate me tonight than wait at that gate tomorrow for a truck that doesn't exist."),
    ("*", "", "I ASKED {A} TO COME",
     "We lost today, and {A} broke {A_his} hip at {site}, and that one is my fault. {A} doesn't usually go out on "
     "raids, but two of our regulars were sick in bed this morning, so I asked {A} to come, and {A_he} said yes "
     "because {A_he} never say{A_s} no to me. {A_He} went down hard on a concrete edge and couldn't get up again, "
     "and {B} and another of ours carried {A_him} to the trucks between them with {A_his} arms over their shoulders. "
     "{Medic} thinks the top of the thigh bone is cracked through. We have nothing to fix it with but a board and "
     "rope, so {A} will lie flat for as long as it takes, and even then it may never heal straight. {B} has been "
     "sitting by the bed since supper, holding {A_his} hand. I needed one more person, and I picked the one who "
     "wouldn't refuse."),
    ("*", "", "{B} HELD THE JAW TOGETHER",
     "We lost the raid today and came home with nothing but our wounded. {A} went down at {site} with a bullet that "
     "shattered {A_his} lower jaw, and {B} carried {A} out with a hand cupped under {A_his} chin to hold the pieces "
     "together. Since {A} could not swallow, {B} kept {A} bent forward the whole way home to let the blood run out "
     "of {A_his} mouth instead of down {A_his} throat. Tonight {Medic} took out three pieces of bone and five teeth "
     "and wired what was left. Until the jaw heals {A} can take nothing but thin broth, and tonight there was not "
     "even broth, because the pot was empty. We go back out tomorrow, and I'm going in first."),
    ("*", "", "OPENED TWICE",
     "We lost at {map} today, and {A} came home with a bullet in the stomach that {Medic} has already had to open "
     "twice. {A} went down near {site}, and {B} pulled {A} out under the arms, leaving two long smears of blood "
     "across the floor. Tonight {Medic} found the bullet lodged in the muscle of the back, cut it out and closed the "
     "hole, and then the bleeding started again inside and the whole thing had to be opened a second time. {A} is "
     "breathing, grey and sweating, with {B} on a stool beside the cot changing the wet cloth on {A_his} forehead. "
     "We came home with no medicine and no food, and the last of the boiled water went into that wound. If {A} gets "
     "through the night, I'm going back out at first light to find what we should have brought home today."),
    ("*", "", "TIRED BEFORE WE LEFT",
     "We lost today, and I think we lost it before we even reached the trucks. Half the crew had been on night watch "
     "until four in the morning, because two of the night shift were sick, and I took them out anyway at seven. At "
     "breakfast {A} said in front of everyone that we were sending sleepwalkers, and {B}, who had been up all night, "
     "threw {B_his} bowl into the wash tub hard enough to crack it. By the afternoon {B} had a shoulder knocked out "
     "of its socket at {site}. {Medic} had to brace a boot in {B_his} armpit and pull on the arm until it went back "
     "in with a sound I can still hear. {A} was right. Tomorrow nobody who stood watch tonight goes on the raid, "
     "even if it means we go out short."),
    ("*", "", "SIX MILES ON {A}'S BACK",
     "We lost at {map} today, and then the second truck died on the road, so we walked the last six miles home. {B} "
     "couldn't walk at all. A pipe caught {B_him} across the kneecap during the raid and split it, and by the time "
     "we left, the knee was swollen to twice its size and wouldn't bend. {A} carried {B} on {A_his} back the whole "
     "way and wouldn't hand {B_him} over to anyone, even when {A_his} legs were shaking so badly that we had to stop "
     "every few hundred steps. I went down {dn} times today, and {A} was the one who pulled me up twice, so {A_he} "
     "had nothing left before the walk even started. We got in after dark. {Medic} says the kneecap is in at least "
     "two pieces, and {B} won't walk without a crutch until the knee heals. I'm getting that truck fixed tomorrow "
     "before I do anything else."),
    ("*", "", "THIRTY-EIGHT PELLETS",
     "We lost the raid today, and {B} lost an eye at {site}. {B} took a blast of pellets across the face and chest, "
     "and {A} pulled {B} out by the ankles while {B_he} screamed that everything had gone dark. Tonight {Medic} dug "
     "out thirty-eight pellets with a bent needle, and one came out of the white of the left eye. That eye is gone. "
     "We brought home nothing, so there was nothing for the pain except a bottle of spirits {Medic} had been saving, "
     "and {A} sat on the floor by the table and held {B}'s hand for all thirty-eight. I kept us fighting long after "
     "I knew we were beaten, and {B}'s eye is what it cost."),
    ("*", "", "SAND IN THE SPRING",
     "We lost today, and {A}'s weapon jammed at {site} when {A_he} needed it most. Somebody from the other side got "
     "close and hit {A} in the face with the butt of a weapon, and now {A_his} nose is broken flat and two teeth are "
     "gone. {B} dragged {A} behind a counter and stayed there with {A_him} until we could get them both back to the "
     "trucks. Tonight {A} took the weapon apart on the kitchen table and found sand packed into the spring. {B} was "
     "the one who cleaned it two nights ago, and {B_he} {B_has} been sitting on the step outside since {A} found the "
     "sand. Before anybody sleeps tonight, I'm checking every weapon in this camp myself."),
    ("*", "", "LOST ON THE WAY HOME",
     "We lost at {map} today, and then we got lost on the way home, which cost {A} four more hours with an open "
     "wound. A torn sheet of metal had caught {A} down the outside of the thigh during the raid, a long ragged cut "
     "that wouldn't stop seeping. Our only lamp broke when {B} dropped it getting into the truck, and in the dark we "
     "took the wrong road twice. In the end {B} got us home by following the sound of the sea, because the water is "
     "always on our left when we're heading the right way. By then {A} was grey and shivering, and {medic} had to "
     "cut away the edges of the cut before closing it. Four hours of bleeding because I didn't bring a second lamp. "
     "I'm packing two tomorrow."),
    ("*", "", "THE HAND THAT WON'T CLOSE",
     "We lost today, and {A} may lose the use of {A_his} right hand. {A_He} went down at {site} on top of a broken "
     "window, and the glass opened {A_his} forearm from the wrist almost to the elbow, so deep that the white cords "
     "inside were showing. {B} held the lamp for two hours while {medic} cleaned and closed the cut, and {B_he} only "
     "looked away once, when a sliver of glass as long as a finger came out of the wound. Tonight {A} can move the "
     "thumb but not the other four fingers. {Medic} says it depends on whether the cords were cut through or only "
     "bruised, and we'll know in about a week. I wanted those supplies too badly to see that we were losing, and if "
     "that hand never closes again, that's on me."),
    ("*", "", "{A} CAME HOME BAREFOOT",
     "We lost at {site} today, and {A} came home barefoot with a bullet through the foot. The boot had to be cut off "
     "on the spot because the foot swelled so fast, and {B} carried {A} on {B_his} back the rest of the way while "
     "{A} held the ruined boot in {A_his} lap. {Medic} says the bullet broke two of the long bones in the foot and "
     "{A} will not walk on it for six weeks. There is not a spare pair of boots in the camp that fits {A}, and we "
     "came home with nothing to trade for one. Tomorrow {A} gets my boots, and I'll wear the old ones with the split "
     "soles."),
    ("*", "", "THE TRADER WHO LEFT EARLY",
     "We lost at {map} today, and {B} is sure the {enemy} knew we were coming. Two days ago a trader stayed one "
     "night with us, asked a lot of questions about where we go for supplies and left before breakfast. Since we got "
     "home {B} has been telling everyone that the trader sold us, and {B_he} kicked the water bucket across the yard "
     "while saying it. {A} thinks we were simply beaten and that there's no more to it. {B} paid for the day with "
     "{B_his} face: a blade opened {B_his} left cheek at {site}, right through to the teeth, and before {medic} "
     "closed it with nineteen stitches inside and out, {B_he} could push {B_his} tongue through the hole. I don't "
     "know who is right, so if a trader comes to the gate this week, I'm making them sleep outside the fence."),
    ("*", "", "THE STOREROOM COUNT",
     "We lost today, so tonight {A} and {B} counted everything left in our storeroom, and it comes to three days of "
     "food. {A} did the counting with {A_his} left hand, because the right one has a blade cut across the palm from "
     "{site} that {medic} closed with eight stitches. {B} wrote the numbers down and kept stopping to press a hand "
     "against the bruise along {B_his} ribs. Fourteen tins of beans, a sack of flour about half full, two jars of "
     "oil, a bag of oats and some sugar. They counted it twice because neither of them believed the first total. "
     "Three days if nobody gets extra, and the wounded need extra."),
    ("*", "", "WE CARRIED {A} IN",
     "We lost at {map} today, and {A} hid a stab wound from us for three hours. A blade went into {A_his} lower back "
     "during the raid, and {A} told us the blood on {A_his} coat belonged to somebody else, so we let {A_him} walk "
     "to the trucks and sit up front. At the gate {A} fainted, and {B} and I carried {A_him} into the sick room by "
     "the arms and legs. {Medic} found a hole a finger deep just under the ribs, and the shirt underneath was soaked "
     "through to the belt. It's closed now, but {medic} can't say yet whether anything inside was cut. {A} lied "
     "because {A_he} didn't want to slow us down, and I believed {A_him} because I wanted to get home. I'm sitting "
     "up with {A} tonight."),
    ("*", "", "THE CANTEENS WERE EMPTY",
     "We lost today's raid, and part of the reason is that we went out with half the water we needed. The filter at "
     "camp clogged last night, nobody refilled the canteens after it was cleared, and I didn't check them before we "
     "left. By the afternoon {B} had given the last of {B_his} water to {A}, and an hour later {A} went down at "
     "{site}, grey in the face and throwing up nothing. {A_He} fell face first onto concrete, split {A_his} chin to "
     "the bone and broke both front teeth off at the gum. {B} carried {A} out on {B_his} back, and tonight {medic} "
     "pulled the roots of the teeth with pliers while {A} gripped the table. Somebody was meant to fill those "
     "canteens, and so was I."),
    ("*", "", "A CHILD'S SHOE",
     "We lost at {map} today, and on the way out {A} found a child's shoe at {site} and stopped where {A_he} stood. "
     "{A} had a child once, before {A_he} came to us, and I think the shoe was the same small red kind. {B} stood "
     "next to {A_him} with a hand on {A_his} back until {A_he} put the shoe inside {A_his} coat and started walking "
     "again. {B_He} {B_was} hurt worse than anyone today: a blade had opened {B_his} forearm along the bone, and "
     "{B_he} held it shut with {B_his} other hand the whole time so that {A} wouldn't notice and hurry. It took "
     "seventeen stitches tonight. I'm not going to ask {A} about the child until {A_he} want{A_s} to tell me."),
    ("*", "", "FOUR DRESSINGS LEFT",
     "We lost today, and {A} and {B} both came home coughing up black. A firebomb burst near them at {site}, and "
     "they were caught in the smoke long enough that {B} threw up from coughing and spat black into the basin until "
     "midnight. {A} got the worse of it. The back of {A_his} neck blistered from the ear down to the shoulder, and "
     "when {medic} cut the collar away, skin came off with the cloth. Burns like that need clean dressings changed "
     "every day, and after tonight we have four left. Four dressings is two days, so whatever we bring home tomorrow "
     "had better include cloth."),
    ("*", "", "DOUBLE RATIONS",
     "We lost today, and {A} and {B} came home hurt badly enough that I'm giving them double rations tonight out of "
     "my own share. {B} went down near {site2}, and when {A} went to drag {B_him} back, a blade went through the "
     "meat of {A_his} shoulder and out the other side. On top of that, {B} has three broken fingers on {B_his} left "
     "hand and a cut across the forehead that needed twelve stitches. I went down {dn} times today, and both of them "
     "dragged me back to cover at least once before it all went wrong. {Medic} packed {A_his} shoulder with the last "
     "clean cotton we had. It's my share, so nobody else gets a say in it."),
    ("*", "", "THEY GO OUT AGAIN TOMORROW",
     "We lost at {map} today, and tomorrow I'm sending {A} and {B} out again, hurt as they are. A blade peeled a "
     "strip of skin off the back of {A}'s hand from the knuckles to the wrist, and {B} has a broken nose packed with "
     "cloth and two black eyes that are almost shut. I would leave them both in bed for a week if I could, but only "
     "seven of us can walk properly right now, and we have three days of food. {A} heard the plan at supper and "
     "nodded, and then went to rewrap the hand so it would fit inside a glove. {B} asked me if {B_he} could have the "
     "first watch tonight so {B_he} could sleep in the morning. If either of them comes home worse tomorrow, I'll "
     "have done it with my eyes open."),
]

POOLS["raid.big"] = [
    ("*", "", "THE TWO BIGGEST BOWLS",
     "I put down {k} of their people at {map} today, but I spent most of the fight behind {A} and {B}, who kept them "
     "off me at {site} while I did the shooting. {A} took a knife along the ribs doing it, a long shallow cut that "
     "{medic} closed with fourteen stitches, and {B} has a front tooth snapped off at the gum from an elbow and "
     "keeps running {B_his} tongue over the broken stump. They came back to {camp} and sat down in the middle of the "
     "yard, because neither of them could face the stairs to the bunks. {Cook} carried the two biggest bowls in the "
     "pot out to them, and nobody in the line complained. Everyone keeps telling me my number tonight, but {A} and "
     "{B} paid for it."),
    ("*", "", "BOTH OF THEM AND NOT ME",
     "{A} and {B} were both hurt today, {A} at {site} and {B} at {site2}, and they came home leaning on each other "
     "because neither could walk alone. {A} has a hatchet cut across the back of the hand that went down to the "
     "tendons, so three of {A_his} fingers won't close. {B} has a broken collarbone that {medic} could only strap, "
     "and {B_he} {B_has} to sleep sitting up. I put down {k} of theirs today and walked home on my own two feet. "
     "They keep asking me how the day went for me, and I keep saying fine, because I can't explain why that feels "
     "like the worst part."),
    ("*", "", "A FIST IN THE WOUND",
     "{A} was cut deep across the thigh at {site} today, and {B} kept a fist pressed into the wound the whole way "
     "back. The blade had opened the leg from the hip almost to the knee, and every time {B} eased off, the blood "
     "came out in a pulse. {B} walked bent over beside {A}, holding on, and when {A} could not walk any more, {B} "
     "still would not let go while two others carried {A} between them. {Medic} put nineteen stitches in that leg "
     "tonight and said that if {B} had let go for even a minute on the way, {A} would have bled out before we got "
     "home. {B}'s right arm is shaking so hard now that {B_he} can't hold a cup. My own count today was {k}, and "
     "nobody has asked me about it once, which is how it should be."),
    ("*", "", "THE GATE GUARDS LAUGHED",
     "I put down {k} of their people today, and when {A} told the gate guards the number, one of them laughed in "
     "{A_his} face. {B} had been at my shoulder for most of the day, passing me rounds and calling out where they "
     "were coming from, so {B} said the number again, slowly, and the guard stopped laughing. At supper people kept "
     "looking over at our table, and somebody put an extra piece of bread beside my bowl. I gave it to {A}, because "
     "I couldn't get it down, and I lay awake half the night going through faces I only saw for a second. {A} and "
     "{B} are off watch tomorrow, since they spent the whole day keeping me alive while I did the shooting. I "
     "decided that on my own, and I'll answer for it."),
    ("*", "", "TWO TEETH IN A RAG",
     "{B} lost two front teeth at {site} today, and carried them home wrapped in a rag in case {medic} could put "
     "them back. {Medic} couldn't. {B} took it better than anyone expected, was eating soup through the side of "
     "{B_his} mouth by supper, and kept grinning so everyone could see the gap. {A} was the one who couldn't stand "
     "it, because {A} had been right next to {B} when it happened and had not been fast enough to pull {B} clear. "
     "{A} spent the evening carving a false tooth out of a bit of bone with a pocketknife, and {B} let {A_him} try "
     "it in three times before admitting it hurt. Nobody had better tell me it was my best day just because {k} of "
     "theirs went down in front of me, when I didn't save a single tooth."),
    ("*", "", "{A} PULLED ME DOWN TWICE",
     "I put down {k} of their people at {map} today, and {A} is the reason I was still standing to do it. Twice at "
     "{site2} I stayed up too long to take one more shot, and twice {A} grabbed my belt and pulled me down hard "
     "enough to bruise my hip, and tonight the bruise is the size of a plate. The second time a round went through "
     "the place where my head had been. On the ride home {B} fell asleep against my shoulder with {B_his} mouth "
     "open, and I didn't move for an hour so I wouldn't wake {B_him}. {A} hasn't mentioned the belt once. If {A} had "
     "been one second slower I'd be on a table in the infirmary tonight, or worse, and I don't like how good the "
     "shooting felt right up until then."),
    ("*", "", "THE COUNT I LIED ABOUT",
     "{A} asked me at supper how many of theirs I put down today, and I said nine, which was a lie. The real number "
     "is {k}. I lied because {B} was at the table, and {B} flinched last week when somebody read a count out loud, "
     "and I didn't want to watch it again. {A} saw through it straight away, because {A} had been waiting next to me "
     "before we ran in and had kept count of me the whole afternoon. Afterwards {A} caught me at the water barrel "
     "and asked why I had lied. I didn't have a good answer. I'm not proud of {k}, and I'm not proud of lying about "
     "it either, and I don't know which one I'm more ashamed of."),
    ("*", "", "THE KIDS WANTED TO KNOW HOW",
     "The kids had already heard by supper that I put down {k} of theirs today, and they wanted me to tell them how. "
     "I didn't. {A} sent them off to bed early and then sat with me, because {A_he} had seen my hands shaking on the "
     "cup. {B} came in late from the infirmary with {B_his} arm in a sling, after a shoulder knocked out of its "
     "socket at {site} that {medic} had to put back by pulling on the arm with a foot braced in {B}'s armpit. {B} "
     "asked me how many, too, and when I told {B_him}, {B} only nodded and started eating with {B_his} left hand. "
     "I'm not telling the kids anything tomorrow either, and I'll ask the others not to."),
    ("*", "", "A KNOT FOR EACH OF OURS",
     "{B} tied a knot in a strip of cloth for every one of ours who came back hurt from {map} today, and by the end "
     "it was long enough to go round {A}'s neck twice. {A} carried it home. Tonight the two of them went along the "
     "cots in the infirmary and untied one knot for every person {medic} said would be fit to go out again tomorrow. "
     "There are still nine knots in it. I counted every one of theirs I put down today, and I didn't count ours "
     "once."),
    ("*", "", "I DIDN'T TURN ROUND",
     "{A} has {A_his} arm strapped to {A_his} chest tonight, because a blow from an iron bar at {site} tore the "
     "shoulder muscle half off the bone. {B} cut {A}'s food into small pieces at supper and pretended it was for "
     "{B_himself}. I put down {k} of theirs today. I was ahead of {A} for most of it, and when {A} went down I "
     "didn't turn round, because I was counting. Next time, I turn round."),
    ("*", "", "{B} FLINCHED AT EVERY PAN",
     "None of us could sleep after the raid, even though I put down {k} of their people and everybody kept telling "
     "me it was a good day. {B} had been beside me at {site2} the whole time, close enough to get the hot cases from "
     "my shots down {B_his} collar, and tonight {B_he} sat on the wall with a blanket and flinched every time "
     "somebody dropped a pan in the kitchen. {A} climbed up and sat with {B} until it got light, telling {B_him} "
     "about {A_from}, the people and the food and the long walk out of it, until {B} finally fell asleep sitting up. "
     "I watched them from the window most of the night. Tomorrow I'm putting {B} on kitchen work instead of a raid, "
     "and I'll take {B_his} place myself."),
    ("*", "", "A NUMBER TO BEAT",
     "{A} asked me at supper how I put down {k} of theirs today, because {A} wants to beat it, and {B} threw a full "
     "cup at the wall behind {A_his} head. {B} had spent the afternoon holding the hand of one of ours while {medic} "
     "tried to save the arm. {A} went red, refilled the cup and gave it to {B}. I didn't answer. I don't want anyone "
     "in this camp trying to beat that number, me included."),
]

POOLS["raid.downs"] = [
    ("*", "", "{B} PULLED {A} OUT FIRST",
     "{B} pulled {A} out of {site} first today, before the other two who were down beside {A_him}, and one of them "
     "has not forgiven {B} for it. It was {A} that {B} chose, because {A} was the only one not moving. A bullet had "
     "gone into {A}'s chest under the collarbone, and {A_he} had stopped answering. The other two waited, one of "
     "them with a broken arm, cursing {B} the whole time. {Medic} got the bullet out of {A} tonight and says five "
     "more minutes and the blood filling the chest would have stopped {A}'s heart. I went down {dn} times myself "
     "today, so I know what it is like to lie there and watch somebody choose. I'd have chosen {A} too, and tomorrow "
     "I'm going to say that to the one with the broken arm."),
    ("*", "", "THE TOP OF {A}'S EAR",
     "{B} dragged {A} out from under {enemy1} at {site2} today by one arm, while the blade was still coming down, "
     "and the blade took the top off {A}'s left ear instead of opening the throat. I went down {dn} times myself "
     "before it was over, and the last time it was those two who got me back up, {A} pressing a rag to the side of "
     "{A_his} head with one hand and pulling me with the other. Tonight {medic} trimmed what was left of the ear and "
     "sewed it closed. {A} keeps reaching up to touch the bandage, as if to check the ear is still there. I owe both "
     "of them for today, and I haven't thanked either one yet."),
    ("*", "", "UP THREE TIMES",
     "{A} went down three times today and {B} got {A_him} back up all three times, and the third time {B} said, "
     "\"This is the last one,\" and {A} laughed with blood on {A_his} teeth. I went down {dn} times myself, and "
     "somebody got me up every time as well, though I couldn't tell you who for most of them. {A} came home with a "
     "bullet crease across the ribs and a broken nose, and {B} with a dislocated finger that {medic} pulled back "
     "into place at supper with a loud crack. Nobody who went down today was left where they fell. I'm going round "
     "the bunks tonight until I know who picked me up each time."),
    ("*", "", "THE SMALLEST CARRIED THE HEAVIEST",
     "{B} carried {A} out of {site} on {B_his} back today, even though {A} is the heaviest of us and {B} the "
     "smallest, because a bullet had gone through {A}'s calf and {A} couldn't put any weight on it. Halfway to the "
     "trucks {B}'s knees gave out and both of them went down in the dirt, and {B} got up and lifted {A} again "
     "without asking anyone for help. I went down {dn} times today, and every one of those times I got up faster "
     "than {B} did that once. Tonight {B} can't straighten {B_his} back and is lying on the bunkroom floor with a "
     "rolled blanket under the knees, and {A} has been hopping over on the good leg every hour to bring {B} water. I "
     "should have sent somebody to help them, and I was too busy getting myself back up."),
    ("*", "", "A RAG AND {B}'S TEETH",
     "A rag tied by {B} held {A}'s leg together today. {A} went down at {site} with the shin split open below the "
     "knee, and {B} wrapped it with the only rag left and pulled the knot tight with {B_his} teeth. I went down {dn} "
     "times myself before it was over, and all I remember of that part is {A}'s scream when the knot bit. {Medic} "
     "needed twenty-two stitches to close the shin. We had one rag between all of us because I packed the bags in a "
     "hurry."),
    ("*", "", "THE COUNT AT THE GATE",
     "I went down {dn} times today, and {A} was the one who got me back on my feet nearly every time, even after a "
     "bullet clipped {A_his} own hip. At the gate {B} counted the crew off the trucks and then counted again, "
     "because {B_he} had seen me go down so often that {B_he} couldn't believe I was standing there. Then {B} sat "
     "down in the dirt and stayed there. {A} sat down next to {B} with the hip bleeding through the bandage, and I "
     "had to go and fetch {medic} to them, because neither one would move. {A} is on light duty for the rest of the "
     "week, and I'll do the heavy jobs myself."),
    ("*", "", "ONLY {B}'S NAME",
     "{A} can't talk about {site} without saying {B}'s name, because {B} was the one who pulled {A} back up every "
     "time {A} went down there today. {A} has a knife cut through the eyebrow and down the cheek that {medic} closed "
     "with nineteen stitches, and every time somebody asks about it, {A} just says {B}'s name and nods at {B} across "
     "the room. I went down {dn} times myself, and {B} got to me for one of those as well, with blood from {A}'s "
     "face still on {B_his} hands. {A} hasn't found a way to say thank you, so {A_he} say{A_s} the name instead. "
     "I've decided to do the same thing, because I haven't found a better way either."),
    ("*", "", "{B} KEPT SAYING {A}'S NAME",
     "{B} knelt over {A} at {site} today and kept saying {A}'s name until {A_he} opened {A_his} eyes. {A} had been "
     "hit high in the chest, and the breathing was so shallow that {B} had to put an ear to {A_his} mouth to be sure "
     "there was any at all. Tonight {A} told me {A_he} remember{A_s} the noise going far away and a feeling of "
     "sinking, and then {B}'s voice getting louder until it hurt. I went down {dn} times in that raid and never got "
     "anywhere near where {A} went. {Medic} says the bullet stopped against a rib and the lung is whole. I keep "
     "thinking about what would have happened if {B} had been sent in a minute later, and I'm the one who decides "
     "when people go in."),
    ("*", "", "LOWERED FROM THE WINDOW",
     "{B} lowered {A} out of a second-floor window at {map} today on a rope tied under {A_his} arms, because {A}'s "
     "leg was broken and the window was the only way down. {B} braced {B_his} feet against the sill and let the rope "
     "out hand over hand, and it burned both of {B_his} palms down to raw meat. I was at the bottom for the last of "
     "it, after going down {dn} times myself, so I caught {A}'s legs and we both fell over in the dirt. {Medic} says "
     "{B}'s hands will take two weeks to heal. I've taken {B} off every job that needs hands until then."),
    ("*", "", "FORTY MINUTES WITH A THUMB IN THE WOUND",
     "{B} kept a thumb pressed into the side of {A}'s neck for forty minutes today. {A} was cut just below the ear "
     "at {site}, and when {B} got there the blood was jumping out of the cut with every heartbeat, so {B} pushed a "
     "thumb into the wound until it stopped. {B} kept it there while two of us carried {A} to the trucks, the whole "
     "way home, and across the yard to {Medic}'s table. I went down {dn} times out there and was hauled back up each "
     "time, and none of that was anything like what {A} went through. {Medic} tied off the vessel with {B}'s thumb "
     "still in the way until the last moment, and afterwards {B} could not bend it for an hour. I don't know how "
     "many people in this camp could hold on that long, and I'm not sure I'm one of them."),
    ("*", "", "{B} PULLED {A} OVER THE WALL",
     "{B} tore {B_his} own shoulder out of its socket hauling {A} over a wall at {site2} today. {A} had gone down on "
     "the far side with a knee that would not hold, and the wall was as high as my chest. {B} reached down, took {A} "
     "by both wrists and pulled {A} up and over in one go, and the pop of {B}'s shoulder was loud enough to hear "
     "from where I was. I went down {dn} times today and somebody got me up each time, and nobody had to tear "
     "anything to do it. {Medic} put {B}'s shoulder back in tonight with a knee in {B_his} armpit, and {A}'s knee is "
     "so swollen that the skin shines. That's two fewer of us for the next raid, and I'll have to send people who "
     "aren't ready."),
    ("*", "", "A BROKEN BOTTLE",
     "{A} went down at {site} today with {enemy1} standing right over {A_him}, and {B} ran straight at them with "
     "nothing in {B_his} hand but a broken bottle, shouting the whole way. Whoever it was backed off, and {A} was on "
     "{A_his} feet again before {B} got there. {B} came home with the bottle neck still in {B_his} fist and a cut "
     "across the palm from gripping it so hard, and {medic} needed nine stitches to close it. I went down {dn} times "
     "myself, and nobody had to charge anyone with a bottle for me. If {B} had tripped on the way, I'd be writing a "
     "very different entry tonight."),
    ("*", "", "EVEN AGAIN",
     "{B} pulled {A} out of {site} early in today's raid, and later {A} pulled {B} out of {site2}, so the two of "
     "them came home even. {A} had a cut across the forehead pouring blood into both eyes, and {B} dragged {A} clear "
     "by the coat and tied a strip of shirt round {A_his} head. Later {B} went down with a bullet through the meat "
     "of the upper arm, and {A}, still half blind with blood, found {B} and dragged {B_him} back the same way. I "
     "went down {dn} times in that raid, and it was {A} who got me up the last time. {Medic} stitched them side by "
     "side tonight while they argued about whose wound was worse. I don't care who owes whom, as long as both of "
     "them can hold a weapon by the end of the week."),
    ("*", "", "THE LAST FORTY YARDS",
     "{A} crawled the last forty yards to the trucks at {map} today on {A_his} knees, with a bullet through the "
     "foot, and {B} crawled behind, pushing {A_his} pack so {A} didn't have to drag it. They stayed low the whole "
     "way, because anything taller was getting shot at. I went down {dn} times myself and was dragged back up each "
     "time, and I never had to crawl anywhere. Both of {A}'s knees are skinned to the meat tonight, and {medic} "
     "picked gravel out of them for an hour. I told {A} to go first today, and I'll think harder about that before "
     "tomorrow."),
    ("*", "", "NOBODY LEFT STANDING",
     "I went down {dn} times at {site} today, and the worst was the time {A} and {B} were down beside me, so that "
     "for a minute none of the three of us was standing to pull anyone up. {B} got up first, with a bullet crease "
     "along the forehead pouring blood into {B_his} eyes, pulled {A} up, and then the two of them pulled me. Tonight "
     "{medic} closed {B}'s forehead with fifteen stitches. None of us knows how {B} saw where {B_he} {B_was} going. "
     "I'm not letting {B} go out tomorrow, whatever {B_he} say{B_s} about it."),
]

POOLS["raid.first"] = [
    ("*", "", "THE PLAN UPSIDE DOWN",
     "None of us had been to {map} before our first raid there, and it showed. {A} held the plan {B} had drawn from "
     "a trader's description upside down for the first ten minutes and led half of us the wrong way round {site} "
     "before {B} noticed and shouted. Nobody was hurt by it, only embarrassed. {A} has offered to carry the water "
     "for a week to make up for it, and I've said yes."),
    ("*", "", "{A} KNEW THE STREET",
     "{Map} was new to all of us except {A}, who lived near there before the outbreak and had not been back since. "
     "{A} kept stopping to look at things the rest of us walked straight past, and at {site} {A_he} stood still so "
     "long that {B} had to pull {A_him} down behind cover by the coat. A blade caught {A} across the back of the "
     "hand anyway, and {Medic} says a tendon is cut and one finger may not bend again. Tonight {A} told us there was "
     "a bakery on that street once and that {A} used to be sent there for bread. Nobody asked {A} before the raid "
     "whether {A_he} wanted to go back there at all, and that was my job."),
    ("*", "", "{A} CAN'T HEAR ON ONE SIDE",
     "{A} could not hear anything for the rest of the day after a blast went off close to {A_his} head on our first "
     "raid at {map}. {B} led {A} out by the hand and on the way home wrote everything {A} needed to know on scraps "
     "of paper. Tonight the right ear has come back and the left one only rings, and {Medic} says it may take weeks "
     "or may not come back at all. {A} keeps saying \"what?\" and laughing at {A_himself}. I'm keeping {A} home from "
     "raids until we know, because out there {A} won't hear anyone coming on that side."),
    ("*", "", "STRANGER'S GROUND",
     "Our first raid at this place went badly for {A}, who got turned round twice on the way in and came out of "
     "{site} with a broken nose. {B} straightened it on the spot with two thumbs, and {A} cursed {B} until {A_his} "
     "voice cracked. Not one of us knew the ground, and I should have waited until somebody did."),
    ("*", "", "FIRST IN, FIRST HURT",
     "{B} was the first of us to set foot in {map} on our first raid there, and the first of us to be hurt. A bullet "
     "creased {B}'s scalp just above the ear in the opening minutes and took a strip of hair and skin with it, and "
     "{B} went down with blood all over {B_his} face. {A} dragged {B} back by the pack straps and held a sleeve to "
     "the wound until it slowed. {Medic} says one inch lower and we would have carried {B} home under a blanket. I "
     "sent {B} in first because {B} is the bravest of us, which is a bad reason, and I knew it at the time."),
    ("*", "", "CHALK ON THE DOORS",
     "{A} marked every turn in {map} with a stroke of chalk on our first raid there, so we could find our way back "
     "out. The chalk ran out at {site2}, and after that {B} got us out from memory, one wrong turn and all. Next "
     "time there are three sticks of chalk in every pack."),
    ("*", "", "A KIT IN THE GLOVEBOX",
     "{A} found a first aid kit in the glovebox of a wrecked car at {site} on our first raid at {map}, and used most "
     "of it on {B} before the raid was over. A splinter of wood as thick as a pencil had gone into the side of {B}'s "
     "neck, and {A} pulled it out, packed the hole with the kit's gauze and taped it down. {Medic} says {A} did "
     "everything right, and that without the gauze {B} would have bled too much to reach us. Our own kits went out "
     "half empty, and it took a stranger's wrecked car to keep {B} alive."),
    ("*", "", "NOBODY KNEW THE WAY",
     "Nobody in camp had been to {map} before, so for our first raid there we followed a rumour of the way, and the "
     "rumour added three hours to the walk. {B}'s boots had worn through at the heels, and by the time we reached "
     "{site} both heels were raw and bleeding into {B_his} socks. Even so, {B} fought on them. Finding someone who "
     "knew the road was up to me, and I skipped it."),
    ("*", "", "IT WAS {B}'S IDEA",
     "Our first raid at {map} was {B}'s idea, and {B} argued for it until {leader} agreed. At {site} {A} took a "
     "bullet through the forearm that broke both bones, and {B} was the one who carried {A} out, white in the face, "
     "saying sorry the whole way. Tonight {B} sat by {A}'s cot until {Medic} sent {B} to bed, and then sat outside "
     "the door instead. Nobody blames {B} for where we went. I agreed to it too, and I lead this crew, so if {B} is "
     "going to carry that, I'm carrying it alongside."),
    ("*", "", "A CORNER NOBODY KNEW",
     "{Map} was new to all of us, and {A} paid the most for it: a blade across the back of the thigh from a corner "
     "none of us had known was there. {B} held the wound closed all the way home. {Medic} needed thirty stitches, "
     "and {A} will be off {A_his} feet for a week, which leaves us one short for the next raid."),
    ("*", "", "{A} GAVE AWAY BREAKFAST",
     "We left so early for our first raid at {map} that {Cook} got up in the middle of the night to feed us. {A} was "
     "too nervous to eat and gave {A_his} bowl to {B}, and by the time we reached {site} {A} was white and sweating. "
     "Partway through the raid {A} fainted on the way to {site2}, hit {A_his} head on a step and opened the scalp "
     "above the ear. {B} carried {A} out, and tonight {Medic} put in eight stitches. {A} ate two bowls at supper "
     "without being told. I watched {A} hand that bowl away this morning and didn't stop it, and I won't let that "
     "happen again before a raid."),
    ("*", "", "HOME FROM A NEW PLACE",
     "We came home from our first raid at {map} with the smell of the place in our clothes and blood on most of "
     "them. {B} fell asleep in {B_his} boots with a dressing on {B_his} neck still seeping, and {A} sat up holding "
     "it in place until it stopped. I sat up with both of them, because I was the one who said we were ready for a "
     "new place."),
]
