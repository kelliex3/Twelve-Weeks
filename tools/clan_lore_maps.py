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
        ("*", "win", "FORTY MINUTES IN THE FERNS",
         "{A} lay flat in the ferns above the deer trail for forty minutes while {B} walked the long way round to the "
         "creek. Neither moved when the Runners came splashing through below. {B} dropped the first with a thrown "
         "hatchet and {A} took the rest from the hunting blind, and when it went quiet the pair were standing in a ring "
         "of bodies with a clean path to the supplies. That is what patience looks like. Take notes."),
        ("*", "win", "FIR AND ROPE",
         "{B} never trusted the fallen fir across the creek, so {A} went over it first with a rope round {A_his} waist, "
         "slow, testing every foot. The bark held. They hauled the crates over one by one and {B} said nothing until the "
         "last one was across, then laughed so hard {B_he} had to sit down. I'd have given a week's tea to see that."),
        ("*", "win", "SMOKE FROM THE CHIMNEY",
         "Burned cabin: {A} lit a rag fire in the chimney's throat to draw the Stalkers out of the trees, and it worked. "
         "{B} counted {k} of them crawling toward the smoke and put each one down at the doorway where the porch used to "
         "be. They came home smelling of pine tar and burnt hair. Wash before you come near the stores."),
        ("*", "loss", "NOBODY SAW THE CULVERT",
         "{B} was already through the mossy culvert when {A} stopped to pick up something dropped on the logging road. "
         "The Clicker was in the pipe behind them, ticking in the dark, and {A} turned too slowly. {B} dragged {A} out "
         "by the collar. Nothing came home with them but a split lip, and {A} won't talk about it."),
        ("*", "loss", "THE RANGER'S PORCH",
         "{A} wanted the radio cabinet at the ranger station and {B} wanted to leave, and for ten minutes they did both "
         "badly. Then the porch gave way under the two of them at once. They got out of the ferns alive, with a cracked "
         "radio nobody can make talk."),
        ("*", "loss", "A BOOT AND A CASE",
         "The creek was higher than yesterday, and {B} lost a boot at the ford trying to catch the case that floated "
         "off. {A} went after the case and not after the bootless {B}, which {B} has not forgotten. The party was downed "
         "four times that morning and came back wet to the neck and empty-handed. {B} brings up the boot every hour. I'm "
         "keeping count."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BELOW THE HUNTING BLIND",
             "{B} found {B_his} {A_rel} below the hunting blind, where the deer trail drops into the ferns. The Runners had "
             "worked on {A} for a night and a morning, and what was left was held together by {A_his} coat. {B} knew {A} by "
             "{A_item} lying a yard away and picked it up before the crows came back. It was the only thing in that clearing "
             "worth taking, {B} says, and I agree."),
            ("*", "Anokid", "THE LOGGING TRUCK",
             "The cab door of the rusted logging truck stood open, with drag marks leading out of it. {B} followed them "
             "forty paces into the trees and found {A} face down in the moss, where a Stalker had left {A_him}. {B_He} "
             "turned {B_his} {A_rel} over with both hands and then wished {B_he} had not. Whoever is on the pot tonight, "
             "give {B} the bigger portion."),
            ("*", "Anokid", "PINK WATER AT THE FORD",
             "The creek ran pink over the stones at the ford this morning. {B} waded up it to the root wall and found {A} "
             "wedged against the roots, where the current had pushed {A_him}. The infected came at {A} from both banks and "
             "weren't gentle about it."),
        ],
        "turned": [
            ("*", "Anokid", "THE LEAN-TO",
             "Something was breathing wet and fast inside the trapper's lean-to, and {B} stopped ten feet off with the "
             "hatchet up. It was {A}, still in {A_his} own jacket, with a bite on the neck and the veins gone black at the "
             "throat. {A} turned {A_his} head at the sound of {B}'s boots and for one second there was still a person behind "
             "{A_his} eyes. Then there wasn't, and {B} did what had to be done. I've only heard it secondhand and I don't "
             "think I could have lasted that second myself."),
            ("*", "Anokid", "FERNS AND FEVER",
             "The Runner crawling out of the stump field wore {A}'s scarf. {B} knew it before {B_he} knew the face, because "
             "the face had gone grey in the week it had been out there. {B} said {A}'s name once, loudly, to give {A_him} "
             "the chance, and the thing only screamed. Afterwards it took {B} three tries to find the strength to carry "
             "{A_item} home. That's the whole report. {A} was careful, and it made no difference."),
        ],
        "old": [
            ("*", "Anokid", "THE CEDAR IS GROWING",
             "{B} found {A} three weeks late, sitting inside the hollow cedar by the stump field with {A_his} back to the "
             "wood. Grey fungus had come out of {A_his} ears and mouth and rooted into the trunk, and when {B} stepped "
             "closer the whole shape puffed out a cloud of spores. {B} backed away with a wet cloth over {B_his} face and "
             "left {A} where {A} was. Nobody could ask {B} to carry a {A_rel} who has grown into a tree. Mark the cedar on "
             "the map and keep off it."),
            ("*", "Anokid", "WHITE THREADS ON THE LOOKOUT STAIRS",
             "The stairs at the fire lookout are wrapped in white threads, thick as rope by the third landing. {A} lies at "
             "the top, where {A} must have crawled to get above the Runners, and the cordyceps has gone on climbing without "
             "{A_him}. {B} stood on the landing with a sleeve over {B_his} mouth and said goodbye to what the forest had "
             "made of {B_his} {A_rel}. The lookout is finished for us. No more watches up there, no more climbing, and I'm "
             "the one who has to tell the rota people. They won't like it."),
        ],
        "enemy": [
            ("W", "Anokid", "HUNG FROM THE FIR",
             "{B} saw it from the logging road: someone hanging from the lowest branch of a fir, boots a hand above the "
             "ferns. It was {A}. The Scars had cut {A_him} open from breastbone to belt and left {A_him} to turn in the "
             "wind. {B} climbed up and cut {A} down with the knife {B} keeps for fish, and found a whistle carved from bone "
             "pushed into {A_his} mouth. {B} brought the whistle home as well. Isaac has it now and I don't want to see it."),
            ("W", "Anokid", "ARROWS IN THE CREEK",
             "Three arrows in {A}'s back, grey-feathered. The Scars dragged {A} to the creek, tied {A_his} hands with cedar "
             "bark and left {A_him} half in the water. {B} pulled the arrows out one by one and carried them home in {B_his} "
             "fist, so everyone could see how close the Scars have come. I've looked at them. They're closer than I'd like."),
            ("S", "Anokid", "THE WOLF SIGN AT THE GATE",
             "The Wolves nailed a paper sign to the cattle gate, a painted wolf's head, and hung {A} under it by the wrists "
             "from the crossbar. Their dogs had been at {A}'s legs. {B} cut the cord with a machete, laid {A} in the grass "
             "and said the Prophet's words over {B_his} {A_rel} as fast as {B_he} could, because rifle shots had started "
             "somewhere down the road. I think the whole thing was a trap meant to hold {B} there. It nearly did."),
            ("S", "Anokid", "FIST AT THE PAYPHONE",
             "{A} was left on the gravel turnout by the dead payphone, one shot behind the ear, a Wolf patch pinned to the "
             "collar. {B} found {B_his} {A_rel} still holding {A_item} in a closed fist and had to open the fingers one at a "
             "time, saying a name of the Prophet for every one. It took a long time."),
        ],
        "fall": [
            ("*", "Anokid", "THE ROTTEN PLANKS",
             "The planks at the creek ford have been rotten since autumn, and I'll own this one: I saw them in October and "
             "assumed somebody else would say something. Nobody did. {B} found {A} in the shallows below the bridge, one leg "
             "bent the wrong way under a slab of it, and the cold water did the rest. The Runners never found {A}, which is "
             "the only mercy in it, and {B} took it with both hands. New planks are being cut. The ford is closed until "
             "they're down, and I'll be there with the saw myself."),
            ("*", "Anokid", "DOWN THE CULVERT",
             "{A} went into the mossy culvert under the logging road after something dropped. {B} followed with a lit rag "
             "and found {A} jammed head-down in the narrow part, where the pipe had caved in. It took a long time. The "
             "scratches on the concrete tell how long. Nobody is to go into that pipe again."),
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
        ("*", "win", "THE TOW TRUCK WINCH",
         "{A} hooked the winch cable to the shutter of the garage bay and {B} drove the tow truck backwards, which "
         "nobody knew still ran. The door tore up like paper. Inside were {k} infected waiting, and the two of them fed "
         "them to the pump island one at a time, then left with a full cart of tyres and tins. The tow truck runs! "
         "Somebody find it some fuel."),
        ("*", "win", "SIX MINUTES IN THE CASHIER'S CAGE",
         "{B} sat inside the cashier's cage with the glass between {B_him} and a Clicker for six minutes, while {A} "
         "counted the shelves and took what was behind the register. Nobody said a word. When the Clicker finally "
         "wandered off, {B} came out with a shaking hand and a carton of matches nobody had touched in twenty years. "
         "Matches! We can ease off rationing the fire."),
        ("*", "win", "CANOPY DOWN",
         "{A} knocked out the last bolt of the pump canopy with a hammer, and the whole sheet of rusted metal came down "
         "on the Runners crowding the island. {B} had been standing under it a moment earlier and said a word I'm not "
         "going to write down. They walked out through the dust, scratched and laughing, with the fuel can full."),
        ("*", "loss", "FIRE IN THE GARAGE BAY",
         "The tank cover blew when {B} tried to burn out the nest in the garage bay, and the bay took the fire with it. "
         "{A} dragged {B} out by both ankles and beat out {B_his} sleeve with a sack of rags. We lost the front half of "
         "the haul. {B} has not spoken to anyone since, not even at supper. I think it's guilt, but fire in a fuel bay "
         "was a bad plan, and I'd have said so if anyone had asked me."),
        ("*", "loss", "NOTHING IN THE COOLER",
         "Nothing in the cooler aisle but fogged glass and a smell. {A} swore {B} had said the shelves were full. {B} "
         "swore {A} had said the back room was cleared. They shouted it out in front of a Stalker that had been "
         "listening the whole time, then counted what they had and walked home short. Whoever says \"full\" next time had "
         "better have seen it."),
        ("*", "loss", "THE AIR PUMP BELL",
         "The old air pump by the road rang when {A} stood on its hose, one flat metal bell across the lot, and "
         "everything in the restroom corridor woke. The party got out, but {dn} of us went down on the tarmac first."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BEHIND THE DUMPSTER",
             "{B} followed the buzzing flies to the dumpster yard behind the kitchen and found {A} jammed between the bins "
             "and the wall. The Runners had come out of the restroom corridor and caught {A} there with nowhere to run. {B} "
             "took {A_item} out of {A_his} hand, counted three bites that went right to the bone, and only then covered "
             "{B_his} {A_rel} with the tarp from the tow truck. {B} wants that restroom corridor sealed before anyone uses "
             "the yard again, and for once I agree with every word. It goes on the list for the next meeting."),
            ("*", "Anokid", "UNDER THE CAR ON THE LIFT",
             "{B} saw {A}'s boots first, sticking out from under the car on the lift. {A} had hidden down in the pit. The "
             "Clickers found {A_him} anyway, by the sound of {A_his} own breath, and {B} had to climb down to bring {B_his} "
             "{A_rel} out."),
        ],
        "turned": [
            ("*", "Anokid", "A SOCK ON THE BITE",
             "A scraping came from the cooler aisle, then a long wet cough, then nothing. {B} slid back the fogged glass "
             "door and found {A} sitting upright among the empty shelves, chin on chest, with a bite on the forearm that {A} "
             "had wrapped in a sock. {A} looked up and the face was already beginning to split. {B} had one clean moment to "
             "say {A}'s name before {B_he} had to finish it. I asked {B} why the sock. {B} said {A} didn't want anybody to "
             "fuss. That is the saddest thing I've heard all week and I'm not exaggerating. Hot soup for {B} tonight, and no "
             "questions."),
            ("*", "Anokid", "SCREAMING IN THE CAR WASH",
             "In the dark of the car wash tunnel something kept screaming at the dripping brushes. It wore {A}'s jacket. {B} "
             "came in on the second scream with the hatchet low, and saw a half-second before swinging that the thing still "
             "held {A_item} in its fingers."),
        ],
        "old": [
            ("*", "Anokid", "GREY FROST IN THE BACK SHED",
             "In the back shed, behind the tire rack, grey fungus has spread across the concrete like frost, and {A} sits in "
             "the middle of it, rooted to the slab by the knees, plates of cordyceps pushed up through the shirt. {B} knew "
             "{B_his} {A_rel} only by the colour of the boots, and left without touching a thing. The shed is off limits "
             "now."),
            ("*", "Anokid", "BEHIND THE PRICE BOARD",
             "{B} found {A} on the roof sign, lying behind the price board where {A} must have climbed to hide. The fungus "
             "has taken {A} to the metal, and a fruiting growth stands up out of the back like a hand. The old prices on the "
             "board still say 1.29."),
        ],
        "enemy": [
            ("W", "Anokid", "THE SIGN ON THE PUMP",
             "The Scars hung {A} by the heels from the frame of the pump island, head a hand above the stained concrete. "
             "They cut our mark into {A}'s chest and left the knife in the dirt, which is how {B} knew they meant {A_him} to "
             "be found. {B} cut {A} down, wrapped {B_his} {A_rel} in the tow truck's canvas and stood guard over {A} until "
             "the camp sent a cart. It arrived at dusk, and Isaac had a word with {B} afterwards that I was not invited to. "
             "{B} never left the body once. We do not leave anyone alone out there, ever."),
            ("W", "Anokid", "THE DIESEL SIDE",
             "On the diesel side of the station {B} found a trail of arrows pinned in the tarmac, leading to the tank cover. "
             "{A} lay across it with a hammer wound at the temple and, in {A_his} hand, a scrap of cloth with a whistle tied "
             "to it."),
            ("S", "Anokid", "WOLF MARK AT THE PUMPS",
             "A Wolf patrol held {A} on the pump island until a dog tore the throat open, then left the dog's collar on the "
             "tank cover. {B} knelt on the oil-black concrete beside {B_his} {A_rel} and found {A_item} cut off {A_his} "
             "belt, a trophy, probably. {B} said the Prophet's last words quietly and took {A} home on {B_his} back."),
            ("S", "Anokid", "PRAYER IN THE OIL",
             "{A} was lying in the garage pit with a rifle round through the chest and a Wolf patch nailed to the lift "
             "above. {B} climbed down into the oil and held {A} like a child for a long time, then wrapped the cloth round "
             "the wound as though it still mattered. It did matter. We buried {A} at dawn, facing the sea."),
        ],
        "fall": [
            ("*", "Anokid", "THE ROOF SIGN LADDER",
             "{A} is dead, and of a ladder. The roof sign's ladder came away from its bolts and {A} went down with it. {B} "
             "found {A} on the cracked lot beside the underground tank cover, still holding a section of the rail. Not one "
             "infected had come near the body. To have died of a ladder was almost the worst of it for {B}, I know. I see it "
             "the other way: nothing else got hurt, nothing came for us, and {A} wasn't alone with anything frightening at "
             "the end. I've told {B} that twice. I'll tell {B_him} again tomorrow. Meanwhile the ladder stays down for good."),
            ("*", "Anokid", "THE RAISED CAR",
             "The car in the garage bay finally gave up its lift. {B} found {A} under the back axle with only the hands "
             "showing and spent an hour trying to jack the chassis up. {B} kept working the jack long after there was no "
             "point, for {B_his} {A_rel}'s sake."),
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
        ("*", "win", "BOTTLES DOWN THE LOCKER CORRIDOR",
         "{A} walked down the long locker corridor with a bottle in each hand and threw them one after the other against "
         "the far doors, and every Runner in the place went the wrong way. {B} waited in the art room with a hatchet. "
         "{k} of them saw the finger paintings on the wall as the last thing they ever saw. Cheap, quick and clever. Do "
         "it again."),
        ("*", "win", "THE FILING CABINET KEY",
         "{B} found the key to the principal's filing cabinet taped under the desk. The fish tank beside it is still "
         "full, green and thick. {A} kept the door and {B} worked the cabinet with shaking hands. The ledgers inside are "
         "the dullest paper we've ever carried home, and the first pages alone are worth three weeks of grain. Whoever "
         "wrote those down was thinking ahead. {A} wants to keep reading them. I told {A_him} to carry them to the shed, "
         "not to bed. If it turns out there's a map in there I'll eat my hat, but there's definitely a list."),
        ("*", "win", "BUS LOOP, ONE SEAT AT A TIME",
         "They crawled along the yellow buses on the bus loop, one seat at a time, because Clickers stood in the middle "
         "of the lot. {A} found a battered first aid kit under a driver's seat. {B} found a child's lunchbox, put it "
         "down, picked it up again."),
        ("*", "loss", "THE BLEACHERS FELL",
         "The gym bleachers waited twenty-five years to come down and chose the afternoon {A} stood on them. {B} dived "
         "and got half of {A} free. We carried both out limping and left the crates. Funny story. {A} isn't laughing "
         "yet."),
        ("*", "loss", "THE CHAIN ON THE STAIRWELL DOOR",
         "{B} heard the chain on the east stairwell door rattling from the other side. {A} said it was the wind. It "
         "wasn't. A Stalker chased us the length of the second floor and we lost two bags. {A} owes the camp two bags."),
        ("*", "loss", "THE HANDBELL",
         "{A} found a brass handbell on the cafeteria counter and rang it to see. The whole building answered. {B} "
         "grabbed {A}'s strap and we ran, taking {dn} falls on the way. The bell's on the floor where {A} threw it. "
         "Nobody touch bells."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE CAFETERIA",
             "{A} lay on the tile in the cafeteria, where the line used to start, under the old lunch menu. {B} counted the "
             "bites and then stopped counting, and wrapped {B_his} {A_rel} in the tablecloth from the nearest table. "
             "{A_item} was still tied to {A_his} belt loop. {A} meant to come home. We're carrying {A_him} home."),
            ("*", "Anokid", "{A} ON THE GYM FLOOR",
             "The painted lines on the gym floor are still crisp under the dust, and {B} walked them to the foul line where "
             "{A} lay. Clickers did it in the dark, and the dark hid most of what they did, which is a mercy. {B} sat on the "
             "floor beside {B_his} {A_rel} until the light in the high windows went orange. I let {B_him} sit."),
        ],
        "turned": [
            ("*", "Anokid", "{A} BEHIND THE CURTAIN",
             "{B} heard a sound behind the auditorium curtain like chalk dragged down a board. {A} was crouched in the wings "
             "with {A_his} hands over {A_his} face, and the face under the fingers wasn't {A_hers} any more. {A} had hidden "
             "the bite for two days. Two days, and nobody noticed, and I include myself. {B} knelt, said what had to be "
             "said, and finished it with {A_item} still in the other hand. Everyone who shared a bunk with {A} sleeps in the "
             "main hut for now. Nobody has the bite, I've checked them myself, one by one, with the lamp."),
            ("*", "Anokid", "{A} IN THE SCIENCE LAB",
             "There was a Runner in the science lab, standing with its forehead against the cracked skeleton as if asking it "
             "something. {B} knew the back, the set of the shoulders, the way the left foot turned out. It took {B} a long "
             "time to say {A}'s name and a longer time to lift the hatchet. It's finished. {B} won't eat today and I won't "
             "make {B_him}."),
        ],
        "old": [
            ("*", "Anokid", "{A} BY THE BOILER",
             "In the boiler room under the music wing the fungus has turned the pipes white and furred. {A} was against the "
             "boiler with cordyceps pushed up through {A_his} mouth and shirt, and the tendons of {A_his} hands still "
             "holding the rail. {B} stood in the warm thick air with a wet cloth over {B_his} face and said {B_his} "
             "{A_rel}'s name once, to the spores. Then {B} went out and shut the door. The valve wheel by the door was warm. "
             "That's the part I can't stop thinking about, the heat that kept {A} growing for months while we looked "
             "elsewhere. We should have searched the music wing earlier."),
            ("*", "Anokid", "{A} UNDER THE LIBRARY SKYLIGHT",
             "There's a long grey growth under the library skylight, reaching for the glass, and {A} is at the foot of it. "
             "{B} knew {A} only by {A_item} lying in the weeds, and took it. That's all of {A} we get back."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} FROM THE FLAGPOLE",
             "The Scars hung {A} from the flagpole in the bus loop and left {A_him} turning over the yellow buses. It was a "
             "bow that did it, four arrows still in {A}. {B} climbed the pole at dusk with a knife in {B_his} teeth and cut "
             "{B_his} {A_rel} down. The rope smelled of smoke. We carried {A} home the long way, to stay off the road."),
            ("W", "Anokid", "CHARCOAL ON THE BLACKBOARD",
             "In the classroom the Scars wrote on the blackboard in charcoal: a circle, a whistle and one line of the "
             "Prophet's. {A} lay under it, beaten with a hammer. {B} wiped the board with {B_his} sleeve before anyone else "
             "saw it and carried {A} out through the east stairwell. Good call. The young ones don't need to see that."),
            ("S", "Anokid", "THE PRINCIPAL'S CHAIR",
             "The Wolves left {A} sitting in the principal's chair with a wolf head scratched into the desk. One rifle shot, "
             "close up. {B} found {B_his} {A_rel} with the fish tank gone green behind {A_him} and a scrap of Wolf cloth "
             "stuffed in {A_his} mouth. {B} spat on it and said the Prophet's words to the empty room. We'll pay them back "
             "for the cloth."),
            ("S", "Anokid", "SEE YOU AT THE ISLAND",
             "A dog went through {A} behind the visitor bleachers, tracks still in the mud. The Wolves ate nearby, and by "
             "the fence {B} found {A}, with SEE YOU AT THE ISLAND cut in the wood by a rifle butt. We will be there."),
        ],
        "fall": [
            ("*", "Anokid", "{A} AND THE SKYLIGHT",
             "{A} went up through the library's second floor to get to the roof and the skylight frame didn't hold. {B} "
             "found {A} on the study tables below with glass scattered all round {A_him}. Nothing else had been in the room. "
             "{B} sat down in the reading chairs a long while and nobody disturbed {B_him}, which I think was right."),
            ("*", "Anokid", "{A} FELL FROM THE ROOF DOOR",
             "The roof door above the third floor opens on air. {A} walked through it in the dark and fell two storeys to "
             "the bus loop, between two yellow buses. {B} came down the stair slowly, already knowing. We chained that door "
             "shut today."),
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
        ("*", "win", "FORTY FEET UP",
         "{A} went up the crane ladder in the dark with the rifle on {A_his} back while {B} stayed below counting "
         "Stalkers in the container maze. From the cab {A} called the turns: left, left, wait, right. {B} went through "
         "the maze like reading a map. Neither of them looked down on the way out. Good shooting, good calling."),
        ("*", "win", "THE TUG ACROSS THE DRY DOCK",
         "The only way across the dry dock was the tug, so {B} cut it loose and {A} poled it over the black water. A "
         "Bloater stood on the half-built hull and watched them go by. They loaded {k} crates of salvage into the tug "
         "without a shot and came back across just as slowly. No one is to ask how they kept so calm."),
        ("*", "win", "THE WELDING TORCH",
         "{A} found a dead torch in the welding shed and, to {B}'s horror, got it lit. They burned out the nest in the "
         "net loft with it. We saw the fire from two piers away."),
        ("*", "loss", "THE GANTRY WALKWAY GAVE",
         "The gantry walkway over the dock held for the first two of us and not for {B}. {A} caught {B}'s wrist as the "
         "plate went and held on for a minute and a half while the Clickers gathered underneath. We hauled both up on "
         "the rope and left the crates. Crates can be replaced. {A} has a sore shoulder and a lot of friends."),
        ("*", "loss", "LOST IN THE CONTAINER MAZE",
         "We got lost in the container maze after the third turn that looked like the second. {A} marked the walls with "
         "chalk and {B} found the marks already crossed over in another hand. It took until dark to find the pier again "
         "and {dn} of us had gone down by then. We map this place before we go back in, whatever anybody says."),
        ("*", "loss", "THE RED CONTAINER DOOR",
         "{B} opened the red container with the open door because it looked like a promise. It was full of the sleeping "
         "dead. {A} slammed the door on them with {A_his} shoulder and held it, shouting. The latch bent. We ran for the "
         "quay and the Runners ran faster. We got most of us out. Never trust a door that's already open."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE RED CONTAINER",
             "{B} found {A} inside the red container with the open door, among a dozen infected that hadn't finished with "
             "{A_him}. Clickers had been lying in the dark when {A} walked in, and the bodies sprawled in the doorway show "
             "how hard {A} fought. {B} took {A_item} off {B_his} {A_rel}'s wrist and shut the door."),
            ("*", "Anokid", "{A} AT THE FUEL JETTY",
             "{A} lay in the loops of the burst hoses on the fuel jetty. Runners came off the tug, and {B} found the gutted "
             "tug rocking alongside with its lines still tied. {B} sat at the end of the jetty an hour with {B_his} "
             "{A_rel}'s hand in both of {B_his} before {B_he} could stand. Then {B} stood and we all carried {A} home."),
        ],
        "turned": [
            ("*", "Anokid", "{A} IN THE DRY DOCK",
             "A Runner was walking tight circles on the floor of the dry dock, round the half-built hull, as if looking for "
             "the way out. {B} knew the walk. {A} hid the bite for a night and a day, then went down into the dock to be "
             "alone with it. {B} came down the steps and called {A}'s name until the thing looked up, and then did what {A} "
             "once asked {B_him} to do."),
            ("*", "Anokid", "SCREAMING IN THE NET LOFT",
             "Something was screaming in the rotten sails of the net loft. {B} cut the netting away and found {A}'s face "
             "inside, bitten raw at the jaw, eyes already milk white. {A_item} was knotted into the net. It was fast."),
        ],
        "old": [
            ("*", "Anokid", "{A} UNDER THE GANTRY",
             "Under the gantry the fungus has grown over the steel in long grey ribbons, and {A} is in the heart of it, "
             "stuck to the plate where {A_he} fell. {B} knew the boots by the red laces. Spores drifted on the harbour wind "
             "and {B} backed away down the steps without a sound. We keep off the gantry now."),
            ("*", "Anokid", "FOUR DAYS FOR {A}",
             "It took {B} four days of searching to find {A} among the gutted turbines in the engine shop. The place has "
             "grown a skin of white and {A} sat in it with hands on the knees, like someone waiting for a ferry. The fungus "
             "came through the chest and into the iron frame. {B} couldn't carry {B_his} {A_rel} home, so {B_he} brought "
             "back the name. We'll say it at the fire tonight. The fungus had the iron frame and was working into the plate. "
             "In a year the whole shop will be white. I'm glad we got {A_him} out of the count, even this late, even like "
             "this."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} HUNG FROM THE CRANE",
             "The Scars strung {A} from the crane's hook with the old anchor chain from the harbour, stripped to the waist, "
             "with the wolf's head cut from {A_his} patch and pinned to the chain. {B} climbed up and lowered the hook hand "
             "over hand, and the chain screamed the whole way. We could hear it from the north quay. That was the point."),
            ("W", "Anokid", "{A} ON THE EAST PIER",
             "The Scars laid {A} out on the east pier with hands tied, the way they lay out trophies. They put an arrow "
             "through each shoulder and none through the heart. {B} found {B_his} {A_rel} still warm and spent the length of "
             "the pier wishing {B_he} had been there an hour earlier. {B} is right to wish it. Nobody else is to say that to "
             "{B_him}."),
            ("S", "Anokid", "WOLF HOOKS",
             "{A} hung from a fish-hook in the harbourmaster's office, one of the Wolves' wire hooks through the collar. "
             "They took the knife and the scarred cheek together so no one could mistake what {A} had been. {B} cut {B_his} "
             "{A_rel} down and carried {A} to the water to say the sea-prayer for the dead. We'll keep that hook."),
            ("S", "Anokid", "A PATCH SEWN ON {A}",
             "A dog left prints in the black mud behind the moored tug, and {A} lay half in the water where a rifle left "
             "{A_him}. {B} turned {A} over and found a Wolf patch sewn onto {A_his} chest, stitched like a joke. {B} cut it "
             "off before anyone saw."),
        ],
        "fall": [
            ("*", "Anokid", "{A} OFF THE NORTH QUAY",
             "{A} went off the north quay in the dark and the water is deep there. {B} found {B_his} {A_rel} on the ferry's "
             "rusted fender, face down in the oil. No bite, no infected. Nothing to blame but the quay. We rail it tomorrow."),
            ("*", "Anokid", "THE PAINT LOCKER",
             "The paint locker at the slipway had been shut tight for twenty-five years and {A} opened it for the cans. {B} "
             "found {A} on the floor of it, eyes open, with the cans untouched. The fumes had settled in the low room and "
             "made it a grave. {B} had to hold {B_his} breath to drag {A} out. If you ever open something that old, prop the "
             "door and wait an hour."),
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
        ("*", "win", "A QUIET GOOD ONE AT THE POOL DECK",
         "{A} sat up in the lifeguard chair over the drained pool, calling out Runners as they came out of the cabanas, "
         "and {B} put each one down at the bottom of the pool where the echo carried. Quiet, clean, very good. We took "
         "the entire pool deck and lost nothing. {A} is insisting the chair is {A_his} now."),
        ("*", "win", "THE SNOW GLOBE",
         "{B} shook a snow globe from the gift shop and it still had snow in it. {A} took it away before anyone could be "
         "foolish and put it in the satchel. The Clickers in the lobby slept through all of it and we took the bar and "
         "the concierge desk without a fight. I want that globe on the shelf in the main hut."),
        ("*", "win", "DOWN THE ROPE FROM THE BALCONY",
         "Clean raid. {A} tied a rope to the east chalet balcony rail and {B} went down it hand over hand with the pack. "
         "The Stalker in the room below never looked up. Forty cans from the kitchen walk-in. I counted twice."),
        ("*", "loss", "THE WALK-IN",
         "The kitchen walk-in has the best food and the worst of the nest. {A} went in first and {B} heard nothing once "
         "the door sealed, which was worse than screaming. We pulled {A} out grey and shaking and ran for the dock. No "
         "food, no answers."),
        ("*", "loss", "THE BALLROOM CHAIRS",
         "Someone knocked over the stacked chairs in the ballroom and the noise rolled round the room twice. {B} turned "
         "on {A}, {A} turned on the chairs, and then it didn't matter whose fault it was. The Clickers came out of the "
         "curtains. We got back to the boathouse with {dn} of us down. I'm not saying who did it. Everyone knows."),
        ("*", "loss", "THE SAUNA DOOR",
         "{A} heard something knocking inside the sauna and went to look, being kind. {B} was already shouting from the "
         "far end of the spa. The door opened outward and the heat that came out was the heat of the dead. We lost the "
         "afternoon and a bag of salt. Rule from now on: if something is knocking, we leave it."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE EMPTY POOL",
             "{A} is dead. {B} found {A} at the bottom of the drained pool, under the lifeguard chair, in dry leaves. "
             "Runners had chased {A_him} off the deck, and the dry end of the pool gave no way to climb out. {B} climbed "
             "down the rusted ladder, stirred the leaves with {B_his} boots and stayed long enough to say goodbye to {B_his} "
             "{A_rel}. Then {B} came up and told us. It's the third one this month, and I'm not going to write down how it "
             "feels. We'll bury {A} in the grass behind the courts, away from the pool, where there's room for a marker."),
            ("*", "Anokid", "{A} AT THE LOBBY BAR",
             "{B} walked into the lobby and found {B_his} {A_rel} slumped over the bar where the Stalkers left {A_him}. The "
             "mirror behind the bar was cracked into a hundred bits, and every one had a piece of {A} in it. One bottle "
             "behind the counter, with a note taped to it: for later. {A_item} was in the pocket. We drank the bottle for "
             "{A}. Those are the rules."),
        ],
        "turned": [
            ("*", "Anokid", "{A} ON THE CHALET BALCONY",
             "{A} was bitten at the boathouse and went up as high as {A_he} could to be away from everyone. {B} found a "
             "figure on the chalet balcony, ten feet over the garden, pressed against the rail and rocking. {B} saw the "
             "hands, the cut sleeve and the green scarf and started up the stairs. {B} got there in time to say one thing "
             "before it was over. I wasn't told what."),
            ("*", "Anokid", "THE PLUNGE POOL RUNNER",
             "A Runner was lying face down in a few inches of green water in the cracked plunge pool of the spa, screaming "
             "and flailing like a fish. {B} knew the wrist where {A_item} should have been hanging. It took {B} a long "
             "minute to stop shaking enough to finish it. It was {A}. I'm sorry. I don't have anything else to write."),
        ],
        "old": [
            ("*", "Anokid", "{A} IN THE SAUNA",
             "The cedar benches in the sauna have gone grey and soft. {A} was sitting among them with fungal plates breaking "
             "out of {A_his} back. The old stones kept it warm and kept it growing. {B} opened the door and the spores came "
             "out in a slow cloud and settled on the snow globes in the gift shop next door. Nobody is to open that door "
             "again. I've put a plank across it. For the record I'm sorry about the gift shop globes. They were nice. I'll "
             "put the sign up, and anyone who goes in there on a dare answers to me."),
            ("*", "Anokid", "{A} IN THE FREEZER",
             "The walk-in freezer hasn't been cold since the outbreak. {A} lay inside with the shelves grown up around "
             "{A_him} and a thick white mat of cordyceps carrying {A}'s shape up to the ceiling. {B} saw the boots and knew "
             "them, and shut the door on {B_his} {A_rel} for good. I won't go in to check. Nor should anyone."),
        ],
        "enemy": [
            ("W", "Anokid", "THE END OF THE BOATHOUSE DOCK",
             "The Scars left {A} at the end of the boathouse dock with a rope round {A_his} neck, the other end tied to a "
             "mooring post. They'd hanged and gutted {A_him} over the water and the planks were black under it. {B} cut the "
             "rope and the body fell in the lake. {B} says {B_he} can still hear the splash. We couldn't get {A} back out."),
            ("W", "Anokid", "{A} ON THE TENNIS COURT",
             "{A} was pinned to the sagging net of the tennis court by a ring of arrows. A Wolf in the middle of the Scars' "
             "joke. {B} pulled the arrows out one at a time and kept the longest to use on the next Scar {B_he} meet{B_s}. "
             "There was a whistle on the baseline, set down like a coin. We buried {A} by the courts."),
            ("S", "Anokid", "THE WOLF CORRAL",
             "The Wolves shut {A} in the golf cart shed and set the dog on {A_him}. {B} followed drag marks from the putting "
             "green through the blackberries and found what was left by the cart with the dead battery. A bullet casing sat "
             "in the corner, polished, as if they wanted it found. Maybe they did. We keep it."),
            ("S", "Anokid", "{A} AT THE CONCIERGE DESK",
             "{A} was behind the concierge desk with a Wolf patch pinned to {A_his} cheek, on the exact spot where the "
             "Prophet's marks had been cut. They sliced the cheek to show everyone what {A} had been. {B} washed {B_his} "
             "{A_rel}'s face in the dead fountain and wrapped {A_him} in the lobby curtain. I have nothing to say to the "
             "Wolves that I can say in this book."),
        ],
        "fall": [
            ("*", "Anokid", "{A} AND THE BALCONY RAIL",
             "The balcony rail on the east chalets was rotten with rust and gave way when {A} leaned on it. {B} found {A} in "
             "the garden below, among the hydrangeas gone wild, with {A_item} still hooked over a branch. First body in "
             "months that looked peaceful. I know how that sounds. We've nailed boards across every east balcony."),
            ("*", "Anokid", "{A} UNDER THE LAKE ICE",
             "There's a gap in the boathouse dock and the lake is black through it. {B} found {A}'s boots first, then the "
             "coat, caught under the planks. {A} went through and couldn't find the hole again. It was cold and quick, {B} "
             "told {B_himself}, and almost believed it. I'll say the same to the others. Nobody goes on the dock after dark."),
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
        ("*", "win", "CUT THE ROPE BRIDGE",
         "{A} cut the rope bridge behind the last sentry and {B} watched them fall into the gully, whistling for help to "
         "nobody. We went through the huts one by one. {k} fell before the cook could wipe {A_his} hands. A clean one. "
         "I'll take it."),
        ("*", "win", "SMOKED OUT OF THE SMOKEHOUSE",
         "We went in through the smokehouse roof and {B} lit wet straw against the vent. The guards came out coughing, "
         "one by one, into {A}'s arms. Three weeks of grey fish still on the racks. We took every strip. Dinner is "
         "sorted."),
        ("*", "win", "BEHIND THE LOOMS",
         "{B} lay behind the idle looms in the weaving shed for most of an hour, listening to the patrol cross the floor "
         "above. At the signal {A} came in through the window and the two of them stripped the shed of cloth and thread. "
         "The patrol was still searching the hall when we were back on the boat. We needed that thread badly and now we "
         "have it."),
        ("*", "loss", "WHISTLES ON THE RIDGE",
         "The whistle post on the ridge saw us before we saw the camp. One long note, then two, and the whole hillside "
         "answered. {A} pulled {B} into the trees and we ran to the landing with arrows in the bark. They know we're "
         "coming. Next time, by water."),
        ("*", "loss", "{B} COULD NOT PASS THE TREE",
         "{B} stopped at the hanging tree and could not go on. {A} had to take {B} by the arm and force {B_him} past "
         "what was swinging there. The delay cost us the way and a sack of dried herb, and {dn} of us were put on the "
         "path before it was over. I don't know what was hanging there and I didn't ask. Neither should you."),
        ("*", "loss", "ROOT CELLAR HAMMER",
         "The root cellar under the kitchen hut was meant to be empty. {A} went down with a torch, {B} heard a hammer "
         "swing once, then {A} yelling for the rope. We pulled {A} out and ran. The stores can stay down there."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE LONGHOUSE",
             "The infected found the longhouse before {B} did. {A} lay among the sleeping mats where the Runners left "
             "{A_him} after a feast. {B} gathered up {B_his} {A_rel}'s hands, folded them and fetched {A_item} from the "
             "corner where it had rolled. The whole hut stank of rot and something sweet. We burn the mats tomorrow."),
            ("*", "Anokid", "{A} ON THE THIRD TERRACE",
             "The herbs on the terraces have run to seed. {A} lay across the third terrace with a Stalker's work all over "
             "{A_him}. {B} brushed the seed heads aside to see {B_his} {A_rel}'s face and wished {B_he} hadn't. Send no one "
             "else up there."),
        ],
        "turned": [
            ("*", "Anokid", "THE RUNNER AT THE SHRINE",
             "A Runner knelt at the shrine of stacked stones as if in prayer, wearing {A}'s cloak. The bite on the neck had "
             "gone black. {B} said the old words slowly, to give the thing time to answer. It didn't. {B} used the stone "
             "from the top of the shrine. We'll rebuild the shrine, and the stone goes back on it."),
            ("*", "Anokid", "WHIMPER IN THE SMOKEHOUSE",
             "{B} heard a thin whimper from the smokehouse and took it for a dog. It was {A}, hiding between the racks of "
             "grey fish with a bite under {A_his} sleeve. {A} had waited there for {B}. {B} knew what {B_he} {B_was} meant "
             "to do. {B} came out alone."),
        ],
        "old": [
            ("*", "Anokid", "{A} IN THE CISTERN",
             "The water is gone from the cistern and the walls are furred white. {A} lay at the bottom among dead leaves, "
             "rooted into the stone, with the fungus breathing out of {A_his} mouth in the cold. {B} climbed down the ladder "
             "with a wet cloth over {B_his} face to say a prayer to what had been {B_his} {A_rel}. We drink from the well "
             "now, not the cistern."),
            ("*", "Anokid", "THE WHITE MAT IN THE ROOT CELLAR",
             "A white mat covers the potatoes, the shelves and the person who was sitting among them in the root cellar. {B} "
             "knew {A} by the shoulders and by {A_item} lying in the mould. Spores rose when {B} lowered the lamp, so {B_he} "
             "lowered it no further. We seal the cellar. The potatoes are lost with it."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} AT THE HANGING TREE",
             "{A} was hanging from the hanging tree at the end of the path, wrists tied, belly opened the way Seraphites do "
             "it. {B} walked three hours through their lines to cut {B_his} {A_rel} down. A cheek-scarred child watched from "
             "the ridge the whole time and never whistled. I can't make sense of that. {B} is back and {A} is with us."),
            ("W", "Anokid", "{A}'S PATCH ON THE WHISTLE POST",
             "They nailed {A}'s Wolf patch to the whistle post on the ridge and left {A} sitting underneath with a bowstring "
             "round {A_his} neck. {B} cut the string and found the Scars' circle drawn on {A}'s forehead in ash. It took {B} "
             "a long time to wipe it off. That's all {B} will say. We bury {A} at the ridge, under the post."),
            ("S", "Anokid", "{A} IN THE ASH",
             "The Wolves burned the longhouse and put {A} in the cold fire pit, shot twice. They took {A}'s whistle and left "
             "{A_item}. {B} knelt in the ash and prayed for {B_his} {A_rel} and for the roof, then went to find the Elders. "
             "They have to hear it from someone who saw it. I'll write the names down tonight."),
            ("S", "Anokid", "{A} AT THE BOAT LANDING",
             "{A} lay among the overturned skiffs at the boat landing with a rifle round in the chest and a dog's bite in "
             "the leg. The Wolves came in from the water and left a trail of cigarette ends along the pier. {B} took off "
             "{B_his} {A_rel}'s cloak, wrapped {A} in it and laid {A_him} in the one skiff the Wolves hadn't holed. May Her "
             "Light go with {A}."),
        ],
        "fall": [
            ("*", "Anokid", "{A} IN THE GULLY",
             "The rope bridge had a frayed strand that nobody noticed, and the gully under it is fifty feet of rock. {B} "
             "found {A} at the bottom among the ferns with the ropes still tangled in {A_his} hands. The camp missed {A}'s "
             "footstep for three days and said nothing. That's on all of us. From now on somebody checks the ropes every "
             "dawn."),
            ("*", "Anokid", "{A} ON THE HERB TERRACE",
             "{A} slipped on the herb terraces after the rain and went down the retaining wall on {A_his} back. {B} found "
             "{A} in the mud with a sprig of thyme crushed in one fist. No villain, no one to blame, which is worse."),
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
        ("*", "win", "OVER THE GARDEN WALL",
         "{A} went over the garden wall and {B} went through the house, and they met in the middle with a Runner each on "
         "a hatchet. After that the street was ours: the nursery, the kitchen, the blue house's garage, and {k} dead "
         "counted on the way."),
        ("*", "win", "A TABLE LAID FOR FOUR",
         "Good day at the Houses. The kitchen table was still set for four, plates gone green, and {B} swept the lot off "
         "with one forearm while {A} tipped the table on its side. Fifteen seconds later the Clickers came through the "
         "door. Best cover we had all day. We held the house and I'd like to thank whoever laid that table, whoever they "
         "were."),
        ("*", "win", "UP THE ATTIC HATCH",
         "{A} pulled down the attic hatch and {B} climbed up before the ladder stopped swaying. Four cans of peaches, a "
         "child's coat and a crate of nails. They carried it all down like thieves and left the hatch hanging open."),
        ("*", "loss", "NAILED THE CELLAR SHUT",
         "Cellar stairs in the corner house were slick with something dark. {B} went down first and {A} heard it from "
         "the top: a lot of mouths, all at once. We got {B} out by the belt, nailed the cellar door shut with whatever "
         "we had on us, and got out with {dn} of us down. Nothing in that cellar is worth it."),
        ("*", "loss", "THE SEDAN",
         "The party took cover behind the sedan in the driveway, and the sedan, it turned out, was full. {A} saw the "
         "Stalker first and told no one for a count of three, which was too long. The street went quiet and then went "
         "loud."),
        ("*", "loss", "THE TUB",
         "The bathroom had a full tub, green and thick, and {B} stopped to look at it. Something in the water looked "
         "back. {A} dragged {B} away by the pack and they ran down the stairs with the whole house behind them."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "BEHIND THE WORKBENCH",
             "The garage door of the blue house stood a hand open, and the oil stain on the floor had a second, darker stain "
             "beside it. {B} went in on {B_his} knees with the torch low and found {A} wedged behind the workbench, where "
             "{A} had dragged the vice and the shelves across to hide. It had not been enough. {B} took {A_item} and left "
             "{B_his} {A_rel} the dignity of the closed door. I think that was right. We don't need to carry everything out. "
             "Close the door behind you, always."),
            ("*", "Anokid", "THE NURSERY MOBILE",
             "The paper birds in the nursery turned in the draught from the broken window, and {A} lay beneath them. The cot "
             "had been pushed against the wall in the struggle. {B} sat on the rocking chair and held {A_item} until {B_he} "
             "could breathe."),
        ],
        "turned": [
            ("*", "Anokid", "BEHIND THE GLASS DOOR",
             "Something was beating soft and steady on the glass door behind the faded curtains. {B} drew the curtain aside "
             "and found {A}'s face pressed against the pane, grey, jaw working, still wearing {A_his} own scarf. {B} stood "
             "with the glass between them for as long as {B_he} dared, and then opened the door."),
            ("*", "Anokid", "THE PORCH SWING TUNE",
             "A Runner sat in the rotten porch swing, rocking on the one good chain and humming something low. {B} knew the "
             "tune. It was the one {A} used to hum at supper. {B} finished it quickly."),
        ],
        "old": [
            ("*", "Anokid", "THE ATTIC HATCH",
             "In the attic the beams have gone white and soft, and {A} lies between the rafters, grown into the floor. {B} "
             "lifted the hatch and was met by a breath of spores and a smell of old fruit. {B_He} did not take {A_item}. "
             "{B_He} could not bring {B_himself} to touch it, so {B_he} touched only the hatch lid, and closed it."),
            ("*", "Anokid", "THE BATH",
             "The tub in the bathroom holds what used to be {A}, grown over with grey like moss on a stone. It sits upright, "
             "mouth open, and a faint shimmer of spores hangs over the water. {B} stood in the door a minute and said "
             "{B_his} {A_rel}'s name softly, so as not to wake the rest of the house."),
        ],
        "enemy": [
            ("W", "Anokid", "ON THE STREET LAMP",
             "The Scars hung {A} from the lamp at the end of the row. {B} walked down the middle of the road to reach {A} "
             "with every window watching. The cut ran from breastbone to belt, and a small whistle was tucked into the "
             "collar to say whose work it was."),
            ("W", "Anokid", "THE VEGETABLE PATCH",
             "{A} lay face down in the vegetable patch behind the tool shed with three arrows in the back. The potatoes had "
             "been dug up around {A_him}, as if the Scars had stopped to eat. {B} turned {B_his} {A_rel} over and wiped the "
             "dirt from {A_his} face with {B_his} thumb."),
            ("S", "Anokid", "THE KITCHEN WALL",
             "The Wolves pinned {A} to the kitchen wall with a bayonet and left the table set around {A_him}. A dog's tooth "
             "had been pushed into the wood beside the knife. {B} sat down on the floor among the green plates and said the "
             "Prophet's prayer until the light turned. It was a long prayer. They are laying tables for us now, the Wolves, "
             "and I think we should take that seriously."),
            ("S", "Anokid", "WOLF PAINT",
             "The Wolves painted a wolf's head in red on the sedan's windscreen, and {A} lay under the sedan with the paint "
             "on {A_his} cheeks. {B} found {A_item} cut from {B_his} {A_rel}'s belt and set on the bonnet, like a present."),
        ],
        "fall": [
            ("*", "Anokid", "THE ROTTEN FLOOR",
             "The dining room floor has been rotten since spring, and {A} went through it into the crawl space below. {B} "
             "found {A} under the fallen arms of the chandelier, neck crooked, in a nest of old newspaper. No infected had "
             "come near. {B} carried {B_his} {A_rel} out into the light and wished it had been anything else, anything. I'd "
             "wish the same. A fall like that is the stupidest kind of ending, and I'm furious about it, and I know that's "
             "no help to {B}. Nobody sets foot on that floor again. I'll nail the door shut myself."),
            ("*", "Anokid", "THE LOOSE COPING",
             "The vaulting wall between the gardens had a loose top, and {A} was found at its foot with the coping stones on "
             "{A_him}. {B} dug through the lot with bare hands, ignoring the sounds in the house behind, and found {A_item} "
             "before {B_he} found the rest."),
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
         "{A} held the corridor outside the pharmacy cage while {B} worked the lock with a bent spoon and a great deal "
         "of language. Inside, the shelves were bare except for one row at the back: bandages, gauze, two dozen brown "
         "bottles. {A} counted them twice, and then stopped counting and just carried. That should see the infirmary "
         "through the month, maybe. Don't anybody waste it on headaches."),
        ("*", "win", "SOCKS IN THE ATRIUM",
         "They crossed the lobby atrium under the broken skylight in socks, with their boots tied round their necks, "
         "because it was the only way past the Clickers. {B} said it was the most frightening ten minutes of {B_his} "
         "life. {A} said it was the quietest {A_he} had ever been paid for."),
        ("*", "win", "THE LEVER BEHIND THE LINTEL",
         "The lead door of the radiology room closed behind {B} and for a bad minute would not open. {A} found the lever "
         "behind the lintel and the door swung. Inside were four metal trunks of dressings and one mouldy teddy bear."),
        ("*", "loss", "THE NINTH DRAWER",
         "{B} opened the morgue corridor's drawers one by one, looking for the keys the old staff left. Behind the ninth "
         "drawer something opened its eyes. {A} dragged {B} down the corridor by the collar, and they left with {dn} "
         "wounds and an empty bag."),
        ("*", "loss", "THE QUICK WAY DOWN",
         "The party took the lift shaft between four and five because it was the quick way. A Bloater was waiting at the "
         "bottom. {A} shouted a warning and {B} did not hear, and the gas rolled over the pair of them in the dark. They "
         "got out coughing blood and came home with nothing."),
        ("*", "loss", "UP WAS THE WRONG WAY",
         "{A} and {B} stood in the stairwell between four and five trying to decide whether the sound below was "
         "breathing. It was. They ran upward, which was wrong, and got stuck on the roof until night."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE EAST WARD",
             "{B} found {A} lying in a bed in the east ward, one of the rows, as though {A} had tried to go to sleep. The "
             "Stalkers came down the aisle in a line and took {A} where {A} lay. The sheets were clean when {A} lay down. "
             "{B} did not look at what colour they were now, and I did not ask. {B} wrapped {A} in the top sheet from the "
             "next bed and carried {A} out by the east stairs. I would have liked to know why {A} chose to lie down. Tired, "
             "I think. We are all tired."),
            ("*", "Anokid", "BEHIND THE AMBULANCE",
             "The Runners gathered round the nose-down van in the ambulance bay long ago. {A} lay behind it, where {A} must "
             "have run to hide. {B} lifted {A_his} hand off {A_item} slowly, because the infected had gnawed so close to the "
             "bone."),
        ],
        "turned": [
            ("*", "Anokid", "THREE BREATHS OF GRACE",
             "Under the theatre lamp, still hanging by one wire, something sat in a surgeon's chair with its head on one "
             "side. {B} recognised {A}'s coat, the cut on the sleeve, and the sound {A} made when frightened. {B} put the "
             "chair between them, said {A}'s name and gave the thing three breaths of grace before ending it. I asked {B} "
             "why three. {B} said one wasn't enough and ten would have broken {B_him}. I can't argue with that arithmetic. "
             "{B} is off the rota for three days, and I don't want to hear a word about it."),
            ("*", "Anokid", "BEFORE THE FALLEN CROSS",
             "In the chapel a Runner stood bent before the fallen cross, trembling. {B} couldn't tell what it had been until "
             "it turned, and the face, bitten away on one side, was still {A}'s. {B} did not say a prayer. {B} said {B_his} "
             "{A_rel}'s name, and finished it."),
        ],
        "old": [
            ("*", "Anokid", "WHITE COTS, MATERNITY WARD",
             "Every cot in the maternity ward has a bloom of white across it. {A} lies at the back by the nurses' station, "
             "rooted into the floor, with fungus rising out of the chest to the ceiling. {B} stood at the door with a cloth "
             "to {B_his} face, saw {A_item} on the floor just out of the spores' reach, and took it."),
            ("*", "Anokid", "GREY STRANDS BY THE GENERATOR",
             "{A} sat against the old generator in the basement, a hundred strands of grey growing out of the back of the "
             "head into the metal. {B} stayed in the doorway just long enough to know. The cloth over {B_his} mouth was wet "
             "through by the time {B_he} reached the stairs."),
        ],
        "enemy": [
            ("W", "Anokid", "THE ATRIUM TREE",
             "The Scars strung {A} from the frame of the broken skylight so that {A} swung above the lobby atrium, dead for "
             "days. They had gutted {A_him} neatly. {B} climbed to the second landing and cut the rope, and {B_his} {A_rel} "
             "fell into the glass and dust with a noise that brought every Clicker in the building. That was what they "
             "wanted, I think, not only the body but the noise. {B} ran and carried {A} out anyway. I've written the lobby "
             "off. Nobody goes in there to look for anything, we don't need it that badly, and I'll say so to Isaac if he "
             "asks."),
            ("W", "Anokid", "THE LEAD DOOR",
             "{A} was laid in the radiology room with the lead door shut behind. One arrow, one whistle on the chest. {B} "
             "found the lever behind the lintel and opened the door on {B_his} {A_rel}, and a smell of old blood and cold "
             "iron."),
            ("S", "Anokid", "THE PHARMACY FLOOR",
             "The Wolves left {A} on the pharmacy floor among spilt brown bottles, with a rifle round through the cheek's "
             "scars. A dog had circled the body, and {B} saw its pad prints in the pills. {B} picked up one bottle, put it "
             "down, and carried {A} out in the blanket from the nearest bed. I understand why {B} put it down. We'd be "
             "thieves, taking medicine off that floor with {A} lying there."),
            ("S", "Anokid", "THE LAUNDRY CART",
             "A laundry cart on the loading dock held {A}, face up, bound with wire. The Wolves had left a card in it, a "
             "scrawl of a wolf. {B} pushed the cart through the fog to the end of the pier and said the sea-prayer over "
             "{B_his} {A_rel}."),
        ],
        "fall": [
            ("*", "Anokid", "NO RAIL ON THE TURN",
             "The stairwell between four and five has no rail on the turn. {A} went over in the dark. {B} found {A} four "
             "floors down on the landing, one hand still on {A_item}, the face turned to the wall as if ashamed."),
            ("*", "Anokid", "A CHAIR IN THE LIFT DOOR",
             "The lift car hasn't worked since the Outbreak, and {A} trusted the shaft anyway. {B} found {A} on top of the "
             "car at the bottom, in a litter of cable and a long dark stain. The doors above had been propped open with a "
             "chair. {B} kicked the chair away."),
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
         "{A} stood under the dead departure board in the Train Station ticket hall and read out the old destinations, "
         "one by one, to cover the sound of {B} working the kiosk shutter. The shutter went up. Behind it: forty tins "
         "and a dozen packs of cigarettes, and not one Clicker stirred. That's a win. {A} says {A_he} would read them "
         "again if we'd let {A_him}. We won't."),
        ("*", "win", "TUNNEL MOUTH",
         "Win. {B} held the tunnel mouth at the end of platform two with the flat face {B_he} keep{B_s} for the dark, "
         "while {A} walked the crate of dressings back along the rails. {k} came out of the tunnel. None reached the "
         "platform."),
        ("*", "win", "THE SUITCASES",
         "Forty suitcases in the baggage cage at the Train Station. {A} went through them with a thief's care and a "
         "mother's patience. Most were clothes. {B} found one with a ring of keys, one with a violin, and one with a "
         "letter that neither of them ever read aloud. We took the keys and the violin back. The letter is still in the "
         "cage."),
        ("*", "loss", "THE BROKEN FOOTBRIDGE",
         "Lost the signal box at the Train Station. Halfway over the footbridge {B} put a foot through a missing plank "
         "and the whole thing swayed. {A} grabbed {B}'s pack strap. A Runner on the platform heard the creak and began "
         "to scream. We came off the bridge on the wrong side and gave up the box. Nobody fell. That's my report, and it "
         "is a thin one, but I'd take it again."),
        ("*", "loss", "THE SLEEPER CARRIAGE",
         "Raid on the Train Station, lost. {A} opened the curtain on a sleeper carriage to look in, and a face looked "
         "back out. The whole carriage woke at once. {B} cut the coupling with an axe so it wouldn't follow us down the "
         "line. It followed us anyway. We outran it on the open track, barely. I'd say never open a curtain in a place "
         "like that, but there is always somebody who has to know what is behind it. That makes two sleeper carriages in "
         "a month, and I don't care for the pattern. Somebody ought to count how many we still haven't opened."),
        ("*", "loss", "THE CAFE CHAIRS",
         "{B} stacked the cafe chairs against the door as a barricade, and {A} watched the barricade fall to the first "
         "push. Clickers came through in a wave. We ran for the lower platform, and by the time we were out {dn} of us "
         "had been down. The stationmaster's clock was still ticking behind us, which seemed rude. Chairs are not "
         "barricades. Write that on the wall."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "PLATFORM TWO",
             "A trail of blood led all the way up from the tunnel to platform two at the Train Station, and {B} followed it "
             "on {B_his} knees. {A} was sitting up against the derailed carriage, tidy, with {A_item} clutched to a broken "
             "chest. Clickers came out of the tunnel in the dark and left {B_his} {A_rel} like that. I don't think they "
             "meant to leave {A_him} tidy. I think {B} needed it to be so, and I'm going to let it stand. {B} sat with "
             "{B_his} {A_rel} until it got dark. Then we took {A} home between us, with {A_item} still in the same hands, "
             "because nobody could make them open."),
            ("*", "Anokid", "LOST PROPERTY",
             "Found {A} in the lost property room at the Train Station, lying among the umbrellas with a mouth full of dust. "
             "A Stalker, {B} thinks, because it was so patient. {B} covered {B_his} {A_rel}'s face with an umbrella. We bury "
             "{A} under it."),
        ],
        "turned": [
            ("*", "Anokid", "WALKING THE YELLOW LINE",
             "A lone Runner was walking the yellow line on the lower platform at the Train Station, one foot after the "
             "other, like a child. {B} knew the gait and the coat. {A} had been bitten at the freight yard and hidden it for "
             "two days, then gone down there to walk the line alone. {B} said {A}'s name, and the walker stopped, and for a "
             "moment looked back. I wasn't there for the rest. I'm told it was quick. It's bad enough to lose someone. To "
             "lose them like that, hiding the bite two days out of fear, hurts in a different place. If it had been me I "
             "might have done the same."),
            ("*", "Anokid", "SCREAM FROM THE SIGNAL BOX",
             "The signal box over the tracks at the Train Station was screaming, and {B} knew the voice. {A} had barricaded "
             "{A_himself} in with the levers and the barricade held. It was the bite that hadn't. {B} went up the iron "
             "stairs and opened the door slowly."),
        ],
        "old": [
            ("*", "Anokid", "THE SLEEPER CARRIAGE",
             "The curtains in the sleeper carriage were drawn. When {B} drew them back, the berth held what was left of {A}, "
             "furred white and flat on the bunk, with fruiting growths in neat little rows on the blanket. The air was sweet "
             "and heavy and {B} breathed it for one second only before backing out. We pulled the curtains shut again. I'll "
             "not be asking for volunteers."),
            ("*", "Anokid", "TUNNEL MOUTH BLOOM",
             "A hundred yards down the tunnel mouth at the Train Station the rails are choked with a pale mat. {A} lay in "
             "the middle of it with spores rising slowly from {A_his} open mouth. {B} stood at the grey margin and said "
             "{B_his} {A_rel}'s name into the dark, and that was all the farewell the place allowed. We can't recover {A}. I "
             "have asked everybody to keep clear of that tunnel and breathe through cloth when passing the mouth. The scouts "
             "say there's another mat further down. I'd rather lose a route than a person, and I'll be drawing that tunnel "
             "off the map tonight."),
        ],
        "enemy": [
            ("W", "Anokid", "THE SIGNAL BOX",
             "Train Station. The Scars hung {A} by the ankles out of the signal box window and left {A_him} swinging over "
             "the rails. They drew the guts out on the tracks in a neat line. {B} found the line first, followed it to the "
             "body, and cut {B_his} {A_rel} down with a trembling knife. I'm telling it all because the post should know "
             "what they do. Never take the signal box alone."),
            ("W", "Anokid", "LEFT IN THE WAITING ROOM",
             "{A} is dead. The Scars tied {A_him} with bowstring to a bolted bench in the waiting room at the Train Station "
             "and put three arrows in {A_his} chest. They painted their circle on the window. {B} read the circle and the "
             "whistle, then sat down on the next bench beside {B_his} {A_rel}, and waited for the courage to untie {A_him}. "
             "That took a good while. I stood at the door and let {B} have it. I stayed at the door, since this was no "
             "business of mine. Someone ought to say a word over {A}, and I'll go and find somebody who knows the right one."),
            ("S", "Anokid", "UNDER THE KIOSK SHUTTER",
             "At the Train Station the Wolves pushed {A} under the kiosk shutter and pulled it down on the lower half of "
             "{A_him}. A shot finished the rest. {B} lifted the shutter and found the dog's collar on the floor."),
            ("S", "Anokid", "THE CLOCK WAS WOUND",
             "We found {A} in the stationmaster's office at the Train Station, sitting beneath the brass clock, with a Wolf "
             "patch pinned to {A_his} hood. The Wolves had wound the clock and set it going. They wanted it ticking while "
             "{B} found {B_his} {A_rel}. {B} stopped it with a thumb and said the Prophet's words over the quiet. I would "
             "have smashed it. {B} was kinder than I would have been."),
        ],
        "fall": [
            ("*", "Anokid", "BETWEEN THE RAILS",
             "{A} fell from the footbridge at the Train Station, where the planks are missing, and was found on the rails by "
             "{B} with old signal wire wrapped round one ankle. No train did it. A broken neck did. It is a quiet way to go "
             "and the tracks were quiet. We'll lay boards over that gap before anybody goes back."),
            ("*", "Anokid", "THE FREIGHT YARD",
             "In the Train Station freight yard a tank wagon rolled slowly when its brake rotted, and {A} was standing in "
             "its path. {B} found {B_his} {A_rel} pinned against the buffers, with the wagon sitting calm and rusted as a "
             "cow. {B} could not lift it, and spent an hour trying anyway. We pulled {B} off at the end. {B_His} hands were "
             "skinned to the bone."),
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
        ("*", "win", "VAULT DOOR AND A DOG PHOTO",
         "{B} held the lantern at the ajar vault door in the bank lobby with the nerve of a patient thief, and {A} went "
         "in and came out with an ammunition tin and, for no reason anybody can explain, a framed photograph of "
         "someone's dog. {k} of the lobby's dead lay quiet the whole time, and the pair were back in the street before "
         "the lantern burned down. The photo is on the wall by the door now."),
        ("*", "win", "INSIDE THE STALLED BUS",
         "Today's route ran down the bus lanes inside a stalled articulated bus. {A} and {B} slid down the aisle on "
         "their bellies, seat to seat, while the Runners went by in the road. {B} laid a hand on the glass and one of "
         "the Runners looked straight at it, and then walked on. {B} is not to do that again."),
        ("*", "win", "WOOL COATS ON THE MANNEQUIN FLOOR",
         "Half the dead on the mannequin floor of the department store turn out to be plastic. {A} learned which with a "
         "hatchet and {B} learned which with a laugh. By the end of the afternoon the two had a whole department's worth "
         "of wool coats, and the real Clickers behind the counters never woke once. Winter coats for the whole camp, "
         "finally. Come and pick a size."),
        ("*", "loss", "THE STALKERS' THIRD RAMP",
         "The third ramp of the parking garage turns out to be the Stalkers' favourite hiding place. {A} was a step "
         "behind {B} and the Stalker was a step behind {A}. We lost the bank, the garage and a good lantern, and {dn} of "
         "us went down before the party reached the avenue. I'll have the full list at first light."),
        ("*", "loss", "THE TRAFFIC LIGHT TICKED OVER",
         "The traffic light on the avenue ticked over while the party was crossing, and a hundred windows heard it. {B} "
         "dived for cover. {A} stood in the middle of the road a half second too long, and then the street opened up "
         "from both sides. It was our own fault for crossing in the open. What are we going to do about the avenue now?"),
        ("*", "loss", "STUCK IN THE REVOLVING DOOR",
         "The hotel's revolving door stuck with {A} inside it and {B} outside. For a full minute they stared at each "
         "other through the glass while the lobby behind {A} began to move. {B} took the rope off the pack and the party "
         "hauled the whole door off its track, but not before the first of the dead got through. {A} is alive because of "
         "that rope."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "FOUNTAIN SQUARE",
             "{A} is dead. The infected ran {A} down in the open at the fountain square, and {A} died at the edge of it with "
             "one hand in the green water. The pigeons had been at the rest. {B} read the scuffs and could see how far {A} "
             "had made it, which was farther than I would have guessed. {B} sat on the rim next to {B_his} {A_rel} and said "
             "all that could be said, which was nothing. We'll fetch {A} with the cart tomorrow."),
            ("*", "Anokid", "AGAINST THE VAULT DOOR",
             "Clickers dragged {A} over the bank lobby's marble to the vault door and left {A_him} sitting against it, "
             "facing out. {B} knelt in the dust and went through {A_item} for the ammunition, and only then understood why "
             "{A} had been carrying it so close. {B} says that is what a person does when they know they won't get out: they "
             "hold on to what the others will need. {B} brought the ammunition home. The rest we are fetching tomorrow."),
        ],
        "turned": [
            ("*", "Anokid", "MUSIC IN THE PAWN SHOP",
             "A Runner in the pawn shop was trying every instrument in the window, one hand after another, a slow awful "
             "music, and {B} stood outside the half-raised grille and knew the elbow, the coat and the walk. It was {A}, who "
             "had gone in to get warm. {B} waited until the music stopped, and then went in under the grille. That is all I "
             "know and all I want to."),
            ("*", "Anokid", "THE REVOLVING DOOR TURNS",
             "{B} watched the hotel's revolving door turn three full times in the wind, a shape going round with it and "
             "bumping the glass, before {B_he} {B_was} sure it was {A}. Then {B_he} put {B_his} shoulder to the door and "
             "stopped it."),
        ],
        "old": [
            ("*", "Anokid", "STANDING AMONG THE MANNEQUINS",
             "{B} found {A} on the mannequin floor, standing among the plastic ones, grown over with white so that you "
             "couldn't tell the two kinds apart. Only the lace on the left boot was {A}'s. A bloom of spores hung over the "
             "cosmetics counter and {B} stayed long enough to be sure and not a breath longer. That was the right call. "
             "Nobody is going back for the body."),
            ("*", "Anokid", "THE SUBWAY STAIRS",
             "{A} is in the sunken subway entrance now, sitting in the middle of the stairs and grown down into the "
             "concrete. The walls are thick with fungus. {B} lit the lamp and the white shone back at {B_him}. {B_He} left a "
             "small stone on {A}'s knee, which is exactly what {A} would have done for anybody. Nobody goes down those "
             "stairs again, and I'll say so at supper."),
        ],
        "enemy": [
            ("W", "Anokid", "THE COURTHOUSE PILLARS",
             "The Scars hung {A} head-down from the courthouse pillars with the circle sign beside, and opened {A_him} for "
             "the whole street to see. {B} walked up the steps in view of every window and cut {B_his} {A_rel} down. Did not "
             "hurry, I'm told. I hope every Scar behind those windows remembers how that looked."),
            ("W", "Anokid", "ARROWS UNDER THE MARQUEE",
             "The Scars rearranged the letters on the cinema marquee to spell some rough word, and hung {A} beneath it with "
             "an arrow in each thigh. {B} cut the cord and caught {A_him} on the way down, an old reflex, as if {A} could "
             "still be hurt. {A} is home now. I never found out what the word was, and nobody offered."),
            ("S", "Anokid", "A JOKE IN THE NEWSSTAND CHAIR",
             "The Wolves propped {A} in the newsstand's chair with a rifle across {A_his} knees, for a joke. Their dog had "
             "been at the thighs. {B} took the rifle and threw it down the drain, then carried {A} out. I would have done "
             "the same. Nothing of theirs goes into the ground with {A}."),
            ("S", "Anokid", "TWO WOLF PATCHES IN THE ALLEY",
             "{B} found {A} in the tram wire alley today, with two Wolf patches sewn to {A_his} chest. Somebody had scraped "
             "the cuts of faith in {A_his} cheeks with a knife. {B} said the Prophet's words over {A}, and the narrow brick "
             "walls said them back. I don't know what the Wolves think they gain by sewing a patch on a dead person. We will "
             "bury {A} at dawn, and the patches will not go in with {A_him}."),
        ],
        "fall": [
            ("*", "Anokid", "NINTH FLIGHT",
             "{A} is dead. {A} went over at the ninth flight of the office tower's fire stairs, where looters stripped the "
             "rail years ago and nobody ever put it back. {B} found {B_his} {A_rel} at the bottom of the stair shaft, with "
             "{A_item} spilled across the concrete and the pigeons already circling. No enemies, no infected, only a missing "
             "rail. Somebody should have strung a rope there months ago, and I'm angry that it's us who didn't."),
            ("*", "Anokid", "THE GARAGE DROP",
             "The third ramp of the parking garage ends in nothing, where the wall has come away, and {A} walked off it in "
             "the dark. {B} found {A} in the lane of the street below, in the middle of the bus lane, lying as though {A} "
             "had stopped to wait for the next bus. I laughed when I heard that, and then I felt sick for laughing. The ramp "
             "needs marking."),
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
        ("*", "win", "MAP IN THE SNOWPLOUGH",
         "{A} dug into the cab of the snowplough with a shovel while {B} stood guard up on the blade, and in the glove "
         "box they found a map of the whole valley. Paper, folded in four, still dry. Then the Runners came down the "
         "cul-de-sac in the white, easy to see against the snow, and {k} of them fell before their legs had finished "
         "running. I'm keeping that map in my own bag. It's an old county road map with the dams drawn in blue. If we "
         "can read it, it might tell us where the water is, and where the valley closes in. We'll go over it tomorrow, "
         "by the lamp, away from anyone with loose lips."),
        ("*", "win", "THE SLED ON THE GARAGE WALL",
         "Funny one. {B} saw a sled hanging on the wall of the snowed-in garage and said it looked just like the first "
         "sled {A} ever owned. {A} took it down, set it on the drift, and they pulled the crates back over the snow on "
         "it like two kids, giggling the whole way to the gate wall. We got everything back. Sleds are on the supply "
         "list now."),
        ("*", "win", "FORTY MINUTES IN THE WOODSHED",
         "Forty minutes in the woodshed lean-to with a Clicker nosing around the cul-de-sac. {A} breathed through a "
         "cloth and {B} counted. When the Clicker turned its head toward the creek, they came out on either side of it "
         "and it never made a sound. Quiet, clean, no cost. That's how I want every one of these to go."),
        ("*", "loss", "THROUGH THE ICE ON THE BRIDGE",
         "Bad raid. The frozen creek bridge cracked on the second step and {A} went through to the knee, so {B} lay flat "
         "on the ice to haul {A_him} out. The whole cul-de-sac must have heard it. A Stalker crossed the white faster "
         "than a person can run. We lost the sled, two bags and a night's sleep, and we got both of them home. Never put "
         "weight on ice we haven't tested. I'm not sure why we're still surprised by ice. Winter is nine days old and "
         "we've already learned this three ways. Test it, twice, before anyone puts a boot on it. A stick works fine."),
        ("*", "loss", "THE BUS KNOCKED BACK",
         "The school bus at the end of the road looked empty under its snow. {B} knocked twice, out of habit, and the "
         "door knocked back. {A} had the sense to run, {B} the sense to follow. {dn} of us went down in the drifts. "
         "Don't knock on things."),
        ("*", "loss", "THE SWING CHAINS SING",
         "The swing chains in the playground sing in the wind, and {A} let the sound pull {A_him} off the path. {B} went "
         "after {A_him}, and the Runners came out of the garages on both sides. We walked home through the snow with no "
         "feeling in our hands, and nobody said a word to {A}. I'll say it: chains are not a path. That was a bad day."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "RED IN THE CUL-DE-SAC",
             "Found {A} in the cul-de-sac, under a light dusting of new snow with one glove sticking out. A long red stripe "
             "ran from the garage to the mailboxes. {B} wiped {B_his} {A_rel}'s face clear with a sleeve and saw the bites. "
             "The infected got there long before the cold did. We buried {A} behind the mailboxes because the ground was too "
             "hard for anywhere else."),
            ("*", "Anokid", "THE THIRD ROW OF THE BUS",
             "{A} was sitting in the third row of the stranded school bus with a hat on {A_his} knee. Clickers had come in "
             "through the emergency door and the seats were torn open. {B} took {A_item} off {B_his} {A_rel}'s lap and sat "
             "down in the seat in front for a while, facing forward, like someone still on the way somewhere. I left {B_him} "
             "to it. {B} will bring {A_item} back to camp tonight. It was a long bus ride for nothing. I keep thinking of "
             "the hat on {A_his} knee, a hat nobody has any use for now. {B} won't put it down."),
        ],
        "turned": [
            ("*", "Anokid", "THE RUNNER AT THE SWINGS",
             "{A} is gone. A Runner was standing in the playground with both hands round the frozen chain of a swing, trying "
             "to rock it and failing. {B} knew the coat. {A} went out there to be where nobody could be hurt, and nobody "
             "told us. {B} called {A}'s name across the snow and the head came up. I'll say no more here."),
            ("*", "Anokid", "{A} IN THE STABLE",
             "{B} found {A} in the straw of the stable behind the last house. {A} had hidden a bite under {A_his} glove and "
             "the fever was already on {A_him}. {B} sat down in the straw with {B_his} {A_rel} and stayed as long as there "
             "was any of {A} left to stay with. I'd call that the right thing. I'm not going to ask what was said."),
        ],
        "old": [
            ("*", "Anokid", "SPORES IN THE ATTIC",
             "The herbs hanging to dry in the attic had gone grey, and not from age. {A} was sitting against the chimney "
             "with white growth coming out through {A_his} shirt and the bundles over {A_his} head were all coated in "
             "spores. {B} saw the shape and the old boots and went straight back down the ladder without taking a breath. "
             "Good. That attic is closed. Whoever wanted yarrow from it can go without. I never liked that attic anyway, "
             "honestly. It smelled wrong two weeks ago and I said so."),
            ("*", "Anokid", "{A} UNDER THE SNOWPLOUGH",
             "Under the buried snowplough, where the cold had kept it, {B} found {A}. Grey, on {A_his} side, with the fungus "
             "laid over {A_him} like frost on a window and a few small stalks coming out of {A_his} ribs. The cold kept the "
             "spores in. {B} knelt there with a stick, then left {A} be. I agree with that. We marked the plough and nobody "
             "is to dig there."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE WATCHTOWER",
             "The Scars hanged {A} from the rail of the empty watchtower on the gate wall and cut {A_him}, to send us a "
             "message. Snow lay on {A_his} shoulders. {B} climbed the ladder and untied {B_his} {A_rel}, who was too cold to "
             "bend. Message received."),
            ("W", "Anokid", "{A} BY THE FIREWOOD",
             "They left {A} on a porch by a stack of split firewood, hands crossed over the stomach wound, a whistle in "
             "{A_his} mouth. Scars. {B} threw the whistle in the snow and carried {A} home on a sled. {B} hasn't said ten "
             "words since."),
            ("S", "Anokid", "{A} FOUND IN THE CHURCH HALL",
             "{B} found {A} in the church hall out in the suburbs. The Wolves had made a bed of cots for {A} and shot "
             "{A_him} while {A_he} lay on it. Dog prints all over the floor. {B} took the blanket off {B_his} {A_rel}'s "
             "chest, closed {A_his} eyes and said the Prophet's words over the stacked cots. I'll tell the Elders the Wolves "
             "are using churches now."),
            ("S", "Anokid", "{A} UNDER THE CREEK BRIDGE",
             "{A} was under the frozen creek bridge. A Wolf patrol shot {A_him} twice and kicked {A_him} down into the ice, "
             "and the new snow covered the stain, so it took us two days to look there. {B} chipped {A} out with {B_his} "
             "hatchet over a full hour and didn't speak the whole time. I could hear {B_him} humming a hymn. We carried {A} "
             "home."),
        ],
        "fall": [
            ("*", "Anokid", "{A} UNDER THE ICE",
             "{A} went through the creek ice in the dark. {B} found {B_his} {A_rel} downstream under the clear ice, one hand "
             "flat against it from below. The cold kept the face. That's the worst part. We chopped {A} out and brought "
             "{A_him} in."),
            ("*", "Anokid", "THE DRIFT BEHIND THE GARAGE",
             "{A} walked into a drift behind the garage in the snow, and the drift had a cellar hatch under it. {B} found "
             "{A} six feet down, curled up and gone, the hatch still shut. It's not a bite, it's not an arrow, it's only "
             "snow. That's what bothers me. Nobody to be angry at. We're roping off every hatch we know of."),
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
        ("*", "win", "A CAN ON A STRING",
         "{B} hung a can on a string from the basketball hoop and {A} lay behind the minivan with the bow. Every Runner "
         "on the street came for the can and stopped on the driveway. {k} lay there at the end and the can kept "
         "swinging. I want that string back."),
        ("*", "win", "OPEN ON EVERY DOOR",
         "The realtor's sign on the front lawn still said OPEN HOUSE and {A} thought that was funny enough to hold the "
         "whole raid together. We went through the house room by room, {B} chalking OPEN on every door that was clear. "
         "By evening there was nothing left unchalked. Best organised raid we've had. I'm making chalk standard."),
        ("*", "win", "BOUNCE AND SWING",
         "{A} bounced a Runner off the trampoline with a hatchet to the knee, which nobody planned, and {B} finished it. "
         "They stood in the wet grass catching their breath, thirteen again for a minute. Wrote it down because I wanted "
         "to."),
        ("*", "loss", "THE GREEN POOL BURST",
         "The above-ground pool had something in it that used to be alive. {B} leaned on the edge to look, and the whole "
         "wall bowed and burst, and the green water poured across the lawn with the dead in it. {A} hauled {B} out of "
         "the current. Nobody wanted to go back for the sacks. We're a sack short and I'm not asking anyone."),
        ("*", "loss", "THE CLOSET WAS SEALED FROM INSIDE",
         "The master bedroom's sealed closet was sealed from the inside. {A} found out first and {B} second, and the two "
         "of them fell down the stairs together with a Stalker laughing behind them. We carried what we could and left "
         "the rest on the carpet. Never again open a door that someone shut on purpose."),
        ("*", "loss", "SEVEN BEHIND THE HEDGE",
         "{B} slipped through a gap in the neighbour's hedge to get behind the garage and {A} followed on a count of "
         "three. Seven were waiting on the other side. By the time we got back to the van we had {dn} of us down, and "
         "one of them was the cook. I don't know who feeds us now. Somebody has to learn fast."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} AT THE POOL TABLE",
             "{A} lay across the pool table in the basement rec room, one cue still in {A_his} hand. The Clickers cornered "
             "{A_him} between the table and the wall, and the green baize is the colour of old wine. {B} took {A_item} from "
             "{B_his} {A_rel}'s belt and set the cue gently in the rack. That was the right thing to do."),
            ("*", "Anokid", "{A} UNDER THE MINIVAN",
             "{A} lay under the abandoned minivan at the mouth of the cul-de-sac. {B} saw the feet and knew the shoes. The "
             "Stalker that did it was probably still in the hedge and {B} knew that too, and slid under the van anyway to "
             "get {B_his} {A_rel} out. I'd have done it. I don't know that I'd have been so calm."),
        ],
        "turned": [
            ("*", "Anokid", "THE PLAYROOM",
             "A Runner sat at the plastic kitchen in the playroom, clattering toy pots. {B} knew the sagging shoulders and "
             "the cloth {A} used to wear, and watched the pots as long as {B_he} could stand, then went in with the hatchet "
             "low. {A} is out of it now."),
            ("*", "Anokid", "ON THE BACK PORCH",
             "Something on the back porch by the broken barbecue turned to the sound of {B}'s boots. It had {A}'s hair and "
             "{A}'s height and nothing else. {B} said the first word of an old promise and finished it with the second."),
        ],
        "old": [
            ("*", "Anokid", "THE SEALED CLOSET OPENS",
             "{B} forced the sealed closet in the master bedroom and the air that came out was damp and sweet. {A} was "
             "standing among the hangers rooted to the floor, an old white coat of growth over the shoulders. {B} stepped "
             "back, and again, and left the door open so the room could breathe. We've put a cross on the house."),
            ("*", "Anokid", "{A} IN THE SHED",
             "The shed behind the cedar fence has been shut for weeks. {B} opened the door and the fungus on the tools was "
             "waist high, and {A} lay among them rooted in the floor. {B} took no step into the spores and said the name of "
             "{B_his} {A_rel} from the lawn. Nobody goes in. We'll burn it when the wind is right."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE BASKETBALL HOOP",
             "The Scars strung {A} from the basketball hoop by the wrists and gutted {A_him} slowly where the whole street "
             "could see. The net under {A} was full of what came out. {B} climbed the pole, cut {B_his} {A_rel} loose and "
             "hid what was in the net before anyone from camp saw it. Good. I'll keep it to myself too."),
            ("W", "Anokid", "A PLACE SET FOR {A}",
             "{B} saw {A} through the kitchen bay window, sitting upright at the table with arrows in the chest and a place "
             "set like for a guest. The Scars have a sense of humour. {B} didn't sit down. {B_He} took the plate away."),
            ("S", "Anokid", "THE GARAGE WORKSHOP",
             "The Wolves used the three-car garage workshop for the work. {A} lay across the bench with vice marks on the "
             "wrists and a rifle round in the temple. {B} looked once at the tools on the wall and not again. They'll hear "
             "from us."),
            ("S", "Anokid", "OPEN HOUSE",
             "The Wolves hung {A} by the neck from the frame of the realtor's sign, a paper wolf stapled to {A_his} chest. "
             "{B} cut the rope and the sign fell with {A_him}. OPEN HOUSE, in letters a foot high. We burned the paper wolf."),
        ],
        "fall": [
            ("*", "Anokid", "{A} UNDER THE GARAGE ROOF",
             "The roof over the three-car garage gave way under {A}. {B} found {A} on the oil-stained floor in a litter of "
             "tile and insulation, eyes open to the hole. No infected, only a rotten rafter and a bad step. This place kills "
             "you with nothing."),
            ("*", "Anokid", "{A} IN THE POOL",
             "{A} went into the above-ground pool after something, and the green water didn't give {A_him} back. {B} found "
             "{A_item} floating at the edge and had to wade in to the chest in the green dark before {B_he} found {B_his} "
             "{A_rel}. I told {B} not to look at the water for a day and {B} didn't listen."),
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
         "{A} hid behind the Bookstore's cafe counter and {B} behind the espresso machine, and between them a Clicker "
         "walked up and down the aisle, ticking, never quite far enough away. {B} threw a paperback at the poetry "
         "shelves. The Clicker went off to read it. They slipped out through the display window with a box of tinned "
         "coffee. Good work, and the coffee is mine."),
        ("*", "win", "THE FIRST EDITIONS WENT ON THE STOVE",
         "{B} broke into the Bookstore's rare books cage with a fire axe and {A} swept every first edition into a bag. "
         "That night we burned one of them, something famous, to keep the stove going. Nobody was sorry."),
        ("*", "win", "UP THE SPIRAL",
         "{A} took the spiral stair behind the register at the Bookstore two steps at a time with {B} after, and the "
         "pair of them ended up on the upstairs gallery looking down on the whole store. {k} of the dead were walking "
         "circles below. They picked them off one at a time. {B} says it was quiet work. Quiet is the good part."),
        ("*", "loss", "THE COOKBOOK AISLE FELL",
         "A shelf fell as {A} reached for a tin in the Bookstore cookbook aisle, and every other shelf went after it. "
         "The noise went through the store. {B} grabbed the pack and ran, and we lost the rest. I've things to say to "
         "{A} about tins."),
        ("*", "loss", "THE FLOODED BASEMENT",
         "The flooded basement under the Bookstore history section looked shallow. {B} stepped down and the water took "
         "{B} to the chest. {A} pulled {B} out by the hair and the party ran, {dn} down before the loading door. {B} is "
         "still coughing."),
        ("*", "loss", "THE CHILDREN'S CORNER",
         "The beanbags in the Bookstore's children's corner moved. {A} laughed, because it's the kind of thing a child "
         "would do. It was not a child. {B} was already running and {A} didn't catch up, and we left a coat behind. It "
         "was a good coat."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "POETRY AT THE BACK",
             "{A} was lying among the poetry shelves at the back of the Bookstore with a book still open on {A_his} chest. "
             "The Runners came through the stock room, and the pages were damp. {B} closed the book, kept the place with a "
             "finger, and put it in {B_his} pocket with {A_item} to read later. I'd like to hear that read. I'd also like "
             "never to hear why {A} was reading it there."),
            ("*", "Anokid", "{A} AT THE GALLERY RAIL",
             "{A} didn't make it. {B} found {A} lying in the middle of the main aisle at the Bookstore, under the upstairs "
             "gallery, with a long dark smear running from the iron rail down the shelves to the floor. It looks like {A} "
             "was dropped from above, or thrown. Runners, probably. {B} came down the spiral stair slowly and covered "
             "{B_his} {A_rel} with a long coat from the cafe hook, then sat there until the party made {B} move. I can't say "
             "what hit {A} up there. We'll hear it from {B} when {B} can talk, and I'd rather not guess in the book."),
        ],
        "turned": [
            ("*", "Anokid", "A RUNNER IN THE READING NOOK",
             "A Runner was sitting in the reading nook at the Bookstore with a paperback in both hands, turning pages and "
             "not seeing them. {B} knew the paperback by its torn corner. {A} used to read it aloud on the long watch "
             "nights. So {B} sat on the arm of the chair, said the first line out loud, and finished it. It was quick, by "
             "all accounts, and {B} said the line to the end first."),
            ("*", "Anokid", "THE LOADING DOOR AT THE BOOKSTORE",
             "The loading door at the Bookstore alley was shoved shut from outside and a low wail came from within. {B} put "
             "a shoulder to it and {A} crawled out on hands and knees. Hurt, not turned. We're watching."),
        ],
        "old": [
            ("*", "Anokid", "{A} IN THE HISTORY SECTION",
             "The party found {A} in the history section at the Bookstore, standing waist-deep in the flooded floor, rooted "
             "into the shelf with fungus growing over the spines. {B} said the titles above the white head of {B_his} "
             "{A_rel} were all about wars. We burned the place behind them as they left, as we've done for the rest. I'm not "
             "sure it helps."),
            ("*", "Anokid", "THE RARE BOOKS CAGE, SHUT",
             "The rare books cage at the Bookstore had been shut a long time, and inside it a pale bloom had settled over "
             "the covers. {A} sat on the floor with a first edition on one knee, the pages fused into a single grey block. "
             "{B} stood at the bars a while and didn't break the lock. I don't blame {B_him}. It's not a thing you open."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} IN THE DISPLAY WINDOW",
             "The Scars put {A} in the display window of the Bookstore, seated among the faded bestsellers, gutted, with a "
             "sign at {A_his} feet. Anyone passing in the street was meant to stop and look. {B} smashed the glass with the "
             "butt of {B_his} rifle and carried {B_his} {A_rel} out through the hole. Damn them. We'll have a patrol on that "
             "street by the weekend."),
            ("W", "Anokid", "{A} BEHIND THE CASH DESK",
             "Scars left {A} behind the cash desk at the Bookstore: bowstring round the throat, arrow through the hand, and "
             "a charcoal sign saying BURN THE BOOKS. {B} turned the sign to the wall. That's all {B} did before bringing {A} "
             "home."),
            ("S", "Anokid", "{A} IN THE STAFF KITCHENETTE",
             "The party found {A} in the staff kitchenette at the Bookstore. The Wolves had propped {A} against the fridge "
             "with a kettle in {A_his} lap and shot {A} through the scar on the cheek. {B} found {A_item} afterward on a "
             "fridge shelf, chilled, like something left for a snack. That is a mockery, and we will answer it in the Light, "
             "not in the dark. {B} won't speak yet. Elder is to sit with {B} tonight and the burial is at first light. I've "
             "told the Elder I'll say the words over {A} myself if nobody else will, and I doubt anyone will refuse me."),
            ("S", "Anokid", "THE KEY DOWN THE STAIR",
             "The Wolves locked {A} in the rare books cage at the Bookstore and dropped the key down the stairwell. {B} "
             "spent the last of the daylight getting the lock off with a fire axe. When the door finally swung, there was a "
             "dog's collar round {A}'s neck. We don't know what that was supposed to say to us. I think it was to say we're "
             "animals. I think they're wrong, and I'll say so at prayer tomorrow."),
        ],
        "fall": [
            ("*", "Anokid", "THE SHELF IN THE COOKBOOK AISLE",
             "A shelf in the Bookstore's cookbook aisle came down on {A} with a hundred pounds of wet paper behind it. {B} "
             "found {B_his} {A_rel} under the tilted frame, one hand reaching out, and spent the whole afternoon lifting "
             "books off, one by one, to reach {A_him}. By the time {B} got there, it was too late. I won't say what I think "
             "of that aisle."),
            ("*", "Anokid", "{A} FELL FROM THE DORMER",
             "The window in the reading nook at the Bookstore has no glass and the sill was rotted through. {A} leaned out "
             "to look at the street and the sill let go. {B} found {A} in the alley on the old crates and then looked up at "
             "the empty frame for a long time. Somebody should have checked that sill. It should have been us."),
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
        ("*", "win", "THE HAIRPIN",
         "{A} waited at the hairpin bend where the guardrail had gone while {B} drove the Runners down the switchback "
         "road toward {A_him} with a string of tin cans. They came round the curve one at a time. {k} of them never saw "
         "the bend again."),
        ("*", "win", "THE BELL IN THE WRONG PLACE",
         "{B} found the chapel's bell rope cut short, so {B} tied a wire to the clapper and led it out to the orchard. "
         "{A} sat in the back pew while the bell tolled in the wrong place and every infected on Hillside went the wrong "
         "way. They cleared the yellow house without a shot."),
        ("*", "win", "CRACKED BINOCULARS",
         "{A} watched the whole slope from the lookout through a pair of cracked binoculars and called the stragglers, "
         "and {B} walked down through the brambles taking them one by one. Not one of them ever knew where {B} was."),
        ("*", "loss", "THE LAST HOUSE CELLAR",
         "The cellar door of the last house on the hill looked sealed. {B} put {B_his} weight on it and it opened on a "
         "sea of grey and clicking. {A} kicked it shut again, too late for the first of them, and the party ran down the "
         "stairs with the hill behind them."),
        ("*", "loss", "NO GUARDRAIL",
         "{A} stood on the switchback road where there is no guardrail, waving the others across, and the edge went "
         "under {A_him}. {B} caught the strap. The bag went down the slope and was gone, and {dn} of us went down on the "
         "gravel before the gate."),
        ("*", "loss", "THE ORCHARD",
         "The road was watched, so the party went through the orchard, and the orchard was worse. {A} stepped on an old "
         "fruit and the whole row stirred. {B} dragged {A} back by the pack through the leaning trees. The afternoon and "
         "the crates are gone."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE BLUE HOUSE GARAGE",
             "{A} lay half under the car on the floor of the blue house's garage. The Stalkers had used the dark and the oil "
             "to come at {A_him} low. {B} crouched and straightened {A}'s collar, which was all {B_he} could straighten."),
            ("*", "Anokid", "THE CHAPEL PEW",
             "{A} sat slumped in the chapel's back pew as if in prayer, and the aisle before the pew was marked with dried "
             "trails. The Clickers had waited out the night under the altar. {B} closed {A_his} eyes and carried {A_item} "
             "against {B_his} chest the whole walk home."),
        ],
        "turned": [
            ("*", "Anokid", "THE LOOKOUT AT DUSK",
             "At the lookout a Runner stood at the stone wall facing the valley, shoulders heaving. {B} saw the coat and "
             "understood. {A} had hidden the bite from everyone and walked up to the best view on Hillside to be there when "
             "it ended. {B} stood next to {B_his} {A_rel} for the last of the light, and then did {B_his} duty. I think {A} "
             "was right to go up there alone. I'd have been angry if I had known, and I'd have been wrong."),
            ("*", "Anokid", "TAPPING BEHIND THE WATER TANK",
             "A patient tapping came from behind the chapel's water tank. {B} stepped round it and found {A}, shaking, a "
             "bite on the back of the hand, hitting the iron with a stone to stay awake. {A} hadn't been gone long. {B} said "
             "what {B_he} could and kept the stone."),
        ],
        "old": [
            ("*", "Anokid", "TALKING TO THE CULVERT",
             "In the culvert under the road the spores came out to meet {B}. {A} was in there, rooted into the wet concrete "
             "with a white crust over the face and a half-circle of fungus spreading round {A_him} on the pipe. {B} did not "
             "go in. {B} sat on the lip of the culvert in the sun and talked to what was left for a good long while. I let "
             "{B} stay. Everybody talks to someone who can't answer; I talk to the stove most evenings. Come home when "
             "you're done, I told {B}, and {B} did, at dusk, and ate."),
            ("*", "Anokid", "UNDER THE YELLOW PORCH",
             "The porch of the yellow house has caved in on a thick grey bloom, and {A} lies under it, grown through the "
             "boards. {B} stood in the garden with a cloth tight round {B_his} nose and read the boots, the belt and "
             "{A_item}, and knew."),
        ],
        "enemy": [
            ("W", "Anokid", "TIED TO THE GATE",
             "{A} was left tied to the gate at the foot of the switchback road, the Scars' mark scratched into the paint. "
             "The cut across the belly says how long they took. {B} came in the grey light and untied {B_his} {A_rel} with "
             "fingers {B_he} couldn't feel."),
            ("W", "Anokid", "THE RETAINING WALL",
             "The Scars dropped {A} from the retaining wall with a bowstring round the neck, so {A} hung halfway down the "
             "face, turning. {B} climbed down through the brambles on a rope and cut {A_him} loose, and the body fell the "
             "last ten feet to the road."),
            ("S", "Anokid", "THE BUS SHELTER BAIT",
             "The Wolves propped {A} on the bench in the bus shelter at the top with a rifle across {A_his} lap and a patch "
             "on the sleeve, and waited for someone to come. {B} did. {B} took the patch off first, then took {B_his} "
             "{A_rel} home."),
            ("S", "Anokid", "FOLDED HANDS",
             "The Wolves dragged {A} into the orchard and left {A_him} under the leaning trees with a dog's collar round the "
             "neck. {B} knew {A} by the way the hands had been folded, in the Seraphite way, by someone who had not wanted "
             "{A} to lie like an animal. {B} wondered who it was and said a prayer for them too. I would like to know that "
             "person's name. Somebody down there has a conscience, and we should remember it."),
        ],
        "fall": [
            ("*", "Anokid", "THE CRUMBLED STAIRS",
             "The crumbled stairs down to the lower street did not hold. {A} lay at the bottom among the concrete, one ankle "
             "twisted back, {A_item} thrown clear. {B} came down on {B_his} backside from step to step, saying {A}'s name, "
             "and then saying it again."),
            ("*", "Anokid", "THE HAIRPIN DROP",
             "{B} found {A} thirty feet below the hairpin bend, on a shelf of rock above the valley. The gravel at the bend "
             "shows where {A} slid. Getting down to {B_his} {A_rel} took the rest of the morning."),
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
        ("*", "win", "THE GLASS CASE",
         "{A} lifted the lid of the glass case in the Capitol Hill donut shop and found a tray of grey stones that were "
         "once something sweet. {B} laughed so hard a Runner turned round in the street. They took it down together."),
        ("*", "win", "THE TELLER LINE",
         "{B} walked the teller line in the bank with a knife, window by window, and at the fourth a Stalker lunged. {A} "
         "had been waiting at the fifth. {k} came out of the vault before they were done. Never so orderly."),
        ("*", "win", "UP THE FIRE ESCAPE",
         "The back alley at Capitol Hill was full of the dead and the roofs were empty, so {A} went up the fire escape "
         "behind the donut shop and {B} fed the crates up after on a rope. By the time the infected found the foot of "
         "the ladder the two of them were three floors up counting loot. Efficient. Dull. I wish every raid were this "
         "boring."),
        ("*", "loss", "THE AWNING DRUMS",
         "The awnings along Olive Street drum in the wind like a hundred fingers on a table. {A} and {B} spent ten "
         "minutes arguing about whether the noise would hide their steps or give them away. It gave them away. The party "
         "came out of the Capitol Hill market with {dn} down and an empty bag. I want it noted that both of them were "
         "sure."),
        ("*", "loss", "THE LISTENING BOOTH",
         "{B} stepped into the record store's listening booth and put on the headphones. Nothing, which was exactly the "
         "trouble. {A} tapped the glass and pointed at the Clicker behind. They dragged {B} out with half the door."),
        ("*", "loss", "THE WALK-IN COOLER",
         "{A} opened the walk-in cooler at the Capitol Hill market a hand's width and every dead thing in the building "
         "leaned on the door. {B} threw {B_his} weight on beside {A} and the latch broke. They ran."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} BEHIND THE JUICE COUNTER",
             "The Runners had trapped {A} in the donut shop at Capitol Hill with nothing but the till to hide behind. {A} "
             "was crouched behind the juice counter by the blender, among the broken glass of the case. {B} found {A_item} "
             "on the counter with a dozen bright old stickers stuck over it, and then sat down on the floor beside {B_his} "
             "{A_rel} and stayed there. I don't think {A} ran, or hid badly. There was just nowhere left. We've put {A}'s "
             "name on the list for the morning, and {B} asked to carry the first spade."),
            ("*", "Anokid", "{A} ON OLIVE STREET",
             "{A} died under an awning on Olive Street, with the awning's drum still sounding over {A_him}. Clickers came "
             "out of the market and caught {A} in the open, and didn't trouble to carry the body in. {B} found a cigarette "
             "stub by {A}'s hand and kept it. {A} never smoked, as far as I know. I wonder whose it is, and I've asked {B} "
             "to show it to me."),
        ],
        "turned": [
            ("*", "Anokid", "THE LAUNDROMAT",
             "{A} went into the laundromat at Capitol Hill to get warm and the fever caught up. In the third dryer, with "
             "every dryer door hanging open, a Runner sat curled up with its knees to its chin. {B} saw the shoes, then the "
             "hem of the coat. {B} knelt by the machine and held the cold hand for a moment before doing what needed doing."),
            ("*", "Anokid", "THE BANK MANAGER'S CHAIR",
             "In the bank manager's office at Capitol Hill the leather chair was turned to face the door, and {A} was "
             "sitting in it, grey and shaking, with the bite wrapped in a tablecloth. {B} came in, saw {B_his} {A_rel}'s "
             "face, and stood in the doorway for the whole of one long breath. It was {A} who asked, quietly, for it to be "
             "done. {B} did it. It was clean, and {B} held on until it was over. {B} has not said one word since the party "
             "came back and I have not made {B} say any."),
        ],
        "old": [
            ("*", "Anokid", "ABOVE THE BANK",
             "{A} is in the flat above the bank at Capitol Hill, rooted into the carpet, fungus climbing the bookcase in "
             "white fans. {B} lifted the lamp and the room shimmered with spores. {B} left the door ajar for the air. We "
             "aren't going back for {A}."),
            ("*", "Anokid", "THE PRODUCE BINS",
             "The produce bins in the Capitol Hill market had gone black, and {A} lay among them grown over with white. {B} "
             "knew the green bag at {A}'s side and the way {A} lay curled round it, guarding it. The spores were rising. {B} "
             "pulled the cloth over {B_his} face and said {A}'s name anyway, and then said it again. I would not have stayed "
             "that long. {B} was there close to an hour. The bag is in the quartermaster's tent, sealed, and nobody has been "
             "told to open it."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} ON THE AWNING POLES",
             "The Scars hung {A} from the awning poles on Olive Street in front of the donut shop at Capitol Hill, and cut "
             "{A_him} open so the street could read it. {B} had to climb a parked car to reach the cord. The dead gathered "
             "below while {B} worked, and it was close. Fuck them. We bring {A} home and then we go back to Olive Street "
             "with something to say."),
            ("W", "Anokid", "{A} IN THE RECORD STORE",
             "The Scars laid {A} on the counter of the Capitol Hill record store with a vinyl disc broken over the chest, "
             "three arrows, one bowstring. {B} took the biggest piece of the disc and means to find whoever did it. I'll "
             "help."),
            ("S", "Anokid", "SHOTS IN THE BACK ALLEY",
             "{A} was in the back alley at Capitol Hill, behind the dumpsters, with a Wolf's rifle round in the chest and a "
             "dog bite in the ankle. A spent casing lay in the gutter, polished. {B} knelt among the dumpsters and said the "
             "Prophet's words very low, so the dead would not turn. The Elders will need to hear this before the next party "
             "goes out."),
            ("S", "Anokid", "THE WOLF PAINTED ON THE GLASS",
             "Somebody had painted a wolf in red on the donut shop window at Capitol Hill, and under it, in the glass case, "
             "lay {A}. {B} wiped the paint off with a sleeve before reaching in for {B_his} {A_rel}, and the paint stayed on "
             "that cuff for a week. {B} wouldn't wash it. I understand that. The Elders ask that nobody act on it until "
             "we've prayed."),
        ],
        "fall": [
            ("*", "Anokid", "{A} UNDER THE LOADING DOCK",
             "{A} went down through the upper floor of the Capitol Hill market onto the loading dock. {B} found {A} under "
             "two tonnes of tins and lifted them one at a time, reading out each label."),
            ("*", "Anokid", "THE FIRE ESCAPE GAVE",
             "The fire escape behind the Capitol Hill donut shop was rusted through and the third landing went out from "
             "under {A}. {B} found {A} in the alley beside the dumpsters. I've asked for every ladder we use to be checked "
             "from now on."),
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
        ("*", "win", "FROZEN ESCALATOR, HIGH GROUND",
         "Good run at the Convention Center. {B} went up the frozen escalator first and {A} followed, step by dead step, "
         "and from the top they had the whole main hall under their eyes. The Stalkers in the exhibition hall never "
         "looked up. By the time they did, {k} of them lay among the toppled stalls. Both came home with a full bag."),
        ("*", "win", "THE BOX TRUCK AND THE RAMP",
         "{A} let the brake off a box truck at the top of the loading ramp and gave it a push. {B} was waiting at the "
         "bottom with the hatchet. The truck rolled into the dark and the dark screamed, and then there was a long clean "
         "quiet, and they took every crate in the place. I want that written down as a plan. If it has wheels and a "
         "hill, we use it."),
        ("*", "win", "AN HOUR ON THE CATWALK",
         "{A} and {B} lay flat on the catwalk over the main hall for a whole hour, passing one bottle of water between "
         "them and not speaking. The Clickers finally filed out to the plaza. First thing {A} whispered after was that "
         "{B} had been breathing too loud. {B} said {A} had snored. I wasn't there, but I'd say they're both right."),
        ("*", "loss", "PLANKS ACROSS A LOW DOORWAY",
         "Bad one at the Convention Center. {B} saw loose planks nailed across a low doorway and dragged them clear "
         "without asking why anybody put them there. Behind them was a corridor with no end, and a sound at the far end "
         "of it. {A} yelled to run and they did, with the planks crashing down behind. Both are back, neither is hurt, "
         "we have nothing to show for it. Somebody nailed those planks up for a reason."),
        ("*", "loss", "THE AMBULANCE ALARM",
         "The ambulance truck outside the Convention Center had been silent for twenty-five years and picked that "
         "afternoon to sound its alarm, one thin scream down the street. {A} dived behind the sedan. {B} didn't. We "
         "carried {B} home with a Runner's marks on {B_his} arm and {dn} of us lighter. I can't think of a single thing "
         "{B} could have done better, and I don't want to hear anyone say otherwise."),
        ("*", "loss", "BEHIND THE LAST COAT",
         "{A} wanted to know what was behind the coats at the coat check and started pulling them off the rail one by "
         "one. Behind the last coat stood a Clicker. {B} shouted, which is what anyone would do, and the whole hall woke "
         "up. They left the plaza running and brought home nothing. If you must look behind a coat, have your knife out "
         "first."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE FOOD COURT",
             "{A} died in the food court at the Convention Center, on the tiles where the pretzel stand used to be. The "
             "Runners pulled the shutters down on the hall and left {A_him} inside. {B} lifted a shutter slowly, and the "
             "light fell on {B_his} {A_rel}, and on {A_item} lying open in the dust. Whoever did it did not need to shut the "
             "hall. It was already done. {B} wants to go back for the rest of {A}'s things. I'll allow it, with two others "
             "along. Whoever goes will carry water and a cloth, not just a bag, and I'll be at the gate when they come back."),
            ("*", "Anokid", "THE REGISTRATION DESKS",
             "{A} lay behind the last registration desk at the Convention Center with a lanyard wound round one hand. The "
             "infected pulled {A_him} down from behind. {B} found that the lanyard card still had a name on it, and it "
             "wasn't {A}'s, and it didn't matter."),
        ],
        "turned": [
            ("*", "Anokid", "THE GREEN ROOM",
             "A Runner sat in the speakers' green room at the Convention Center before a mirror ringed with dead bulbs, "
             "staring at nothing. {B} saw {A}'s hands clenching on the table. A bite had been hidden under a glove, and it "
             "came out in the night. {B} said {A}'s name to the mirror, and the thing behind it said nothing back. {B} is on "
             "leave for three days. I can't say more than that tonight."),
            ("*", "Anokid", "AT THE ESCALATOR FOOT",
             "At the foot of the frozen escalator at the Convention Center a Runner was climbing and climbing and getting "
             "nowhere, its feet sliding on the dead steps. {B} knew the stride and the coat. It took a long minute of "
             "watching before {B} could go to {B_his} {A_rel} and stop the climbing. {A} had hidden a bite, and we didn't "
             "see. I should have."),
        ],
        "old": [
            ("*", "Anokid", "UNDER THE DOME",
             "In the roof garden under the cracked dome at the Convention Center a grey mass has grown across the old "
             "planters, and {A} lies at the heart of it, rooted, with a stalk of fungus standing out of {A_his} chest like a "
             "plant in a pot. {B} came up the stairs with a cloth over {B_his} face and stopped at the edge of the white. It "
             "didn't get any closer. We aren't going to bring {A} down, and I think that's the right call. It's a hard thing "
             "to know. The roof garden goes on the board as closed to everyone. I'll write it big, so nobody can say they "
             "missed it."),
            ("*", "Anokid", "THE CATWALK GROWS",
             "A white thread runs along the catwalk at the Convention Center and {A} is at the end of it, fused with the "
             "rail. {B} knew {A} by {A_item} lying out of reach and left it there."),
        ],
        "enemy": [
            ("W", "Anokid", "THE RED WALL",
             "On the long red corrugated wall at the Convention Center the Scars hung {A} by the wrists, spread-eagled, "
             "under the faded plate. The cut across the belly was neat, the way they do it. {B} stood on the sedan's roof to "
             "reach {B_his} {A_rel} and the dead came to look. I won't write more. It was done to be read, so I refuse to "
             "read it."),
            ("W", "Anokid", "THE BARRICADED DOOR",
             "{A} was in the low doorway at the Convention Center with fallen planks across {A_his} back and three arrows in "
             "it. The Scars barricaded the door from outside and opened it only to leave {A}. {B} lifted the planks off one "
             "at a time."),
            ("S", "Anokid", "WOLF ON THE PLAZA",
             "The Wolves shot {A} in the plaza between the concrete planters at the Convention Center and set a dog on the "
             "body. A Wolf patch had been tucked under the sedan's wiper like a ticket. {B} picked it off, carried {B_his} "
             "{A_rel} to the planter and said the Prophet's words in the open, where anyone could hear. Let them hear."),
            ("S", "Anokid", "THE AMBULANCE",
             "The Wolves shut {A} in the back of the Convention Center ambulance. One rifle round. {B} opened the doors on "
             "{B_his} {A_rel}, the smell of old blood and a wolf's head scratched in the paint. We ask the Light to hold "
             "{A}."),
        ],
        "fall": [
            ("*", "Anokid", "THE CATWALK BOLT",
             "A bolt had gone from the catwalk over the main hall at the Convention Center and {A} came down with the rail. "
             "{B} found {A} among the toppled stalls and counted forty feet up without wanting to."),
            ("*", "Anokid", "THE ESCALATOR SHAFT",
             "{A} put a foot through the dead escalator's steps at the Convention Center and went down into the machinery. "
             "{B} found {A} in the dark under the steps, trapped in the gears, and had to unbolt a plate to bring {B_his} "
             "{A_rel} out. It took an hour. Nobody should have gone first without a rope. That's my fault as much as "
             "anyone's, because I wrote the order and left the rope off the list."),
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
        ("*", "win", "THE SIDEWAYS BUS",
         "The metro bus lies across two lanes on its side like a wall. {A} stood on top of it and {B} hauled the crates "
         "up through the windows one at a time. The Runners that came along the lower road found a sheer wall and "
         "nowhere to climb. {k} of them dropped at the foot of the bus. The two of them drank warm water on the roof "
         "afterwards and seemed happy."),
        ("*", "win", "THE TACO KITCHEN GREASE",
         "The long grill in the taco place has a layer of grease like black glass. {B} slid across it, under the Stalker "
         "that was waiting, and came up behind it. {A} laughed so hard the second Stalker found them both. We took the "
         "kitchen anyway and ate in it that night. Apart from the stink, it's a decent camp."),
        ("*", "win", "WIRE IN THE DITCH",
         "{A} went into the drainage ditch under the deck with a length of wire while {B} fed the line from above. The "
         "Clickers followed the tapping along the pipe, away from our way in. We walked round them. Cheap and quiet. "
         "More of these."),
        ("*", "loss", "THE COLLAPSED SPAN",
         "{B} stepped into empty air at the end of the collapsed span with a full pack. {A} reached out and caught {B}, "
         "and for a long minute neither could pull the other up. We got them both back. The crates went into the dark. "
         "We left the road with {dn} of us hurt. It cost us a week of food and I wish I could say it was avoidable."),
        ("*", "loss", "THE TOLL BOOTH WINDOW",
         "{A} and {B} waited in the toll booth with the shattered window for the road to clear. It didn't. Breathing "
         "filled the booth, then a hand came through the window. They ran out the back, and we ran after. Nothing is "
         "coming out of that booth."),
        ("*", "loss", "THE BLOATER ON THE UNDERPASS",
         "{B} climbed over the wall of stacked cars in the underpass and there was a Bloater on the other side. {A} "
         "yelled and the gas cloud took both of them. We hauled them out of it with our sleeves over our faces and left "
         "the whole haul behind. Nobody is going back there without masks, I'll see to that."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "{A} IN THE DRAINAGE DITCH",
             "{A} lay in the drainage ditch under the deck, water running pink over {A_his} legs. Runners chased {A_him} off "
             "the road above. {B} waded in, turned {B_his} {A_rel} over, and the face was whole, the one kind thing. We "
             "bring {A} in tonight."),
            ("*", "Anokid", "A BOOT IN THE BUS WINDOW",
             "{B} looked through a broken window of the metro bus and saw a boot, then a leg, then {A} curled up in the "
             "angle between two seats. Stalkers came in by the roof door. {B} lifted {B_his} {A_rel} out as gently as the "
             "metal let {B_him}. It's a long way back and {B} wouldn't let anyone else carry {A}."),
        ],
        "turned": [
            ("*", "Anokid", "{A} AT THE GAS STATION",
             "{A} was standing under the gas station deck in the shade, rocking on {A_his} heels, and it's not {A} any more. "
             "The bite came at the toll booth. {B} read the coat and the walk and knew. {B} stepped out of the sun into the "
             "shade, said what {B_he} owed {B_his} {A_rel}, and paid it. I won't write more than that."),
            ("*", "Anokid", "THE SAME TEN STEPS",
             "A Runner was pacing the same ten steps under the road sign that hangs by one bolt. {B} watched until sure, "
             "then called {A}'s name into the wind. The thing stopped and turned its face. It was {A}. Sorry. It's done."),
        ],
        "old": [
            ("*", "Anokid", "THE PILLAR WITH THE WHISTLE",
             "A shape grown over with white sat against the concrete pillar, the painted whistle on the pillar above it gone "
             "to a grey scar. {B} knew it was {A} from {A_item} lying in the dirt at its feet. The spores went up when {B} "
             "came close and hung in the road like frost. {B} took {A_item} and backed away. That's all we have of {A} now."),
            ("*", "Anokid", "{A} IN THE UNDERPASS",
             "The stacked cars in the underpass are covered in a skin of white, and so is {A}, rooted through the windscreen "
             "of a sedan. {B} only knew {B_his} {A_rel} because the growth had made the shape of a hand around the wheel. We "
             "marked it and didn't touch anything. Spores hang in a place like that for weeks."),
        ],
        "enemy": [
            ("W", "Anokid", "{A} HUNG UNDER THE DECK",
             "The Scars strung {A} up from the underside of the elevated deck so {A_he} swung over the road at the height of "
             "a hand. They had cut {A_him} open. {B} climbed the pillar, past the painted whistle, to get to the rope, and "
             "every Scar on this side of the island must have watched. I'd have done it too. It's done. {A} is down."),
            ("W", "Anokid", "{A} AT THE HORSE FENCE",
             "{A} was pinned to the corral fence at the west end with two arrows through the shoulders, and every fence post "
             "had a whistle hung from it on string. They rattled in the wind. {B} cut {B_his} {A_rel} loose and the whistles "
             "sang the whole way down. Scars like to show off. We won't give them the satisfaction of a funeral they can "
             "see."),
            ("S", "Anokid", "THE RADIO GARAGE",
             "The Wolves have made a camp in the radio tower garage. {A} lay by their fire with dog marks on {A_his} throat "
             "and a rifle round in the chest. The tower cable hung right over {A_him}. {B} found {A_item} pinned to the wall "
             "with a knife and took both. We'll want that garage back, for the cable if nothing else."),
            ("S", "Anokid", "WOLF SIGN ON THE SHOULDER",
             "A Wolf sign had been painted on the road shoulder beside the burnt-out van, and under it was a body bag with "
             "{A} in it. {B} unzipped the bag as the wind picked up and said the Prophet's words with the zip still in "
             "{B_his} hand. We bring {A} home. The Wolves want us to find them, so we'll find them."),
        ],
        "fall": [
            ("*", "Anokid", "{A} OFF THE BROKEN SPAN",
             "{A} walked off the end of the collapsed span in the dark and lay forty feet down in the rebar. {B} had to go "
             "round by road and come at the place from below, climbing broken concrete, and it took the whole long morning "
             "to reach {B_his} {A_rel}. {B} did not stop once. We have chalk lines on the span now, wide ones."),
            ("*", "Anokid", "THE SIGN CAME DOWN ON {A}",
             "The road sign hanging by one bolt finally came down, and {A} was standing under it. {B} found {A} flattened on "
             "the shoulder with the sign across {A_him}, painted arrow pointing at the island. We all knew that sign was "
             "loose. I walked under it myself on Tuesday. Somebody should have taken it down. That's on me as much as "
             "anybody."),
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
        ("*", "win", "THE SPIRAL RAMP",
         "{A} ran the spiral ramp in the Chase garage with a Runner on {A_his} heels, and {B} waited behind a pillar at "
         "the bottom. {B} swung once. Forty seconds and the ramp was ours."),
        ("*", "win", "THE FOOTBRIDGE",
         "{B} walked the footbridge over the sunken street at the Chase with a rope round the waist, one rusted line of "
         "metal, while {A} played out the rope. The crates came over on the same rope after. Under the bridge the "
         "Clickers waded in the dark water and never looked up. It took the whole morning, and it's the quietest raid "
         "I've written up. I wanted it on record that quiet is possible."),
        ("*", "win", "THE SUITCASE ON THE BELT",
         "The baggage belt at the Chase was carrying one dead suitcase round and round. {A} opened it and found the "
         "cleanest clothes {A} had seen in a year. {B} looked the other way while {A} changed. The rest of us got dust."),
        ("*", "loss", "THE CHASE",
         "The party was chased the length of the footbridge and the length of the pier by something that never tired. "
         "{A} and {B} turned to hold the gangway and the gangway broke away with the chain. By the time they reached the "
         "garage, {dn} of ours had gone into the water. I'm still working out names. The Chase has cost us more than any "
         "map in a month, and I've told Command so."),
        ("*", "loss", "THE SHUTTLE BUS",
         "The Chase garage shuttle bus looked empty so {A} climbed in. The Clickers inside were hanging from the seats "
         "like bats. {B} dragged {A} out backwards and the bus rocked. Next time we throw a stone first."),
        ("*", "loss", "THE DOCK BEHIND THE RESTAURANT",
         "Behind the restaurant at the Chase, {B} stopped to look at the harbour and {A} stopped to look at {B}. When "
         "they both turned back the loading dock was full. They ran through the kitchen and lost the packs."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "ON THE GARAGE ROOF",
             "There was a car with its doors open at the edge of the parking garage roof at the Chase, and {A} beside it, "
             "face to the sky. The Runners had chased {A_him} up eight levels, and there was nowhere left to go. {B} sat "
             "with {B_his} {A_rel} until the sun went down behind the cruise terminal. Then {B} carried {A} down all eight "
             "levels alone. I would have sent two. I wasn't asked."),
            ("*", "Anokid", "THE SUNKEN STREET",
             "Down in the sunken street at the Chase the water is knee-deep and red along one wall. {A} was lying in the "
             "stairwell with the burnt banister, half under the water, and the Clickers' work was all over the steps. {B} "
             "lifted {A_item} out and the water ran from it like tears. {B} hasn't told that part to anyone and I haven't "
             "asked."),
        ],
        "turned": [
            ("*", "Anokid", "{A} AT THE BOARDING GATE",
             "A Runner was standing at the dead boarding gate at the Chase, holding a hand out to the desk for a ticket "
             "nobody will ever give it. {B} saw the coat, the hand, the line of the neck. {A} had been bitten in the garage "
             "and came here, I think, to be somewhere with an end to it. {B} took a ticket from a pocket, put it in the "
             "hand, and then did the rest. I'd have liked to hear the last words, if there were any. {B} says there weren't, "
             "and I believe {B}. I'm not going to ask again."),
            ("*", "Anokid", "THE PADLOCK RAILING",
             "A Runner stood at the Chase harbour railing among a thousand padlocks, back to {B}, and didn't turn until {B} "
             "said its name. {B} finished it with one hand over the eyes and the other on {A_item}."),
        ],
        "old": [
            ("*", "Anokid", "THE POSTCARD IN THE GIFT SHOP",
             "Postcards were scattered across the floor of the Chase gift shop, and {A} lay among them, rooted to the tiles, "
             "fungus grown through the racks. {B} put a wet cloth over {B_his} face and read a postcard from {A}'s lap with "
             "a thumb: wish you were here. Then {B} walked out. {B} will not be going back. I've put the shop on the map as "
             "closed."),
            ("*", "Anokid", "THE BAGGAGE BELT",
             "{A} is in the baggage hall at the Chase. A grey bloom covers the belt and {A} is part of it, curled in the "
             "bend like a case nobody ever came to claim. {B} touched nothing. {B} read the tag on the wrist and recognised "
             "{A_item} knotted there, and that was enough."),
        ],
        "enemy": [
            ("W", "Anokid", "HUNG FROM THE CRUISE TERMINAL",
             "The Scars hung {A} from the boarding gantry of the cruise terminal on the Chase pier and cut {A_him} for the "
             "gulls. {B} climbed the gangway through the whistle-marked rails and cut {B_his} {A_rel} down in front of the "
             "empty harbour. We've had enough of this. The next time a Scar crosses our line, I won't be the one to talk."),
            ("W", "Anokid", "THE SCARF ON THE PIER",
             "{A} was on the Chase pier with arrows in the ribs and a white scarf tied over the face. The Scars thought that "
             "was respectful. {B} took the scarf off, folded it, and is keeping it for {A}'s people."),
            ("S", "Anokid", "THE RESTAURANT WALL",
             "The Wolves left {A} in the restaurant at the Chase against a wall of cracked windows, shot, with a rifle laid "
             "across the knees. {B} looked out through the cracks at the harbour, then in at {B_his} {A_rel}. A dog's collar "
             "was tied to {A_item}, and {B} cut it away. Whatever they meant by it, it's gone. The prayers will be said "
             "tomorrow at the shore, in the open, where they can hear."),
            ("S", "Anokid", "THE TICKET KIOSK",
             "There was a Wolf patch stuck to the glass of the ticket kiosk by the terminal doors at the Chase. Below it, "
             "{A} sat upright in the booth, shot, bleeding into the little tray where the money used to go. {B} opened the "
             "kiosk door and sat {B_his} {A_rel} down in the sun to say the prayer. It is the last kindness we can give. The "
             "rest we owe the Wolves."),
        ],
        "fall": [
            ("*", "Anokid", "THE GANGWAY GAVE WAY",
             "The gangway on the Chase pier broke from its chain and {A} went into the harbour. {B} found {B_his} {A_rel} "
             "among the pilings at low tide. The tide was gentle, {B} told me. I let it stand."),
            ("*", "Anokid", "THE BANISTER LET GO",
             "{A} fell down the Chase garage stairwell when the burnt banister let go at the turn. {B} found {A} on the "
             "landing three floors down and looked up the shaft, counting. That stair is closed, and anyone using it is on a "
             "charge."),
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
        ("*", "win", "THE TROLLEY BAY",
         "{B} lay under a trolley in the trolley bay for cover. {A} walked out of the snow in the open, as bait. Runners "
         "came across the car park and {B} stood up with a hatchet. {k} of them stayed in the white when the snow "
         "started again. It's a plan I wouldn't let a recruit try, but those two have worked together long enough to do "
         "it."),
        ("*", "win", "THE ROOF HATCH",
         "Supermarket taken. {A} went through the roof hatch and down the snow chimney, {B} followed on the rope, and "
         "they cleared the swing doors from behind, where the dead weren't looking. No losses."),
        ("*", "win", "THE BAKERY",
         "We won the Supermarket. {B} threw a rock-hard bakery roll across the shop floor, it rang off a freezer door, "
         "and every Clicker in the cold aisle went to look. {A} dropped them one by one from the other side. Bread, "
         "finally useful."),
        ("*", "loss", "UNDER THE ICICLES",
         "Raid on the Supermarket, a loss. {A} held the loading bay door while standing under icicles as long as a "
         "person. One came down through {A}'s shoulder and the whole bay woke up. {B} carried {A} out through the snow, "
         "and {dn} of us went down behind them. What I'd like to know is who told {A} to stand there. Nobody. {A} did it "
         "because that's {A_his} sort of fool. The icicles are still up there, every one of them. I'd like a long pole "
         "and ten minutes, and I'd like nobody under them while I use it. {dn} down is too many for one door."),
        ("*", "loss", "THE CEREAL AISLE",
         "{B} brushed the shelving in the cereal aisle and it came down in one long slow crash. The whole shop heard it. "
         "{A} threw {B} out the door, the snow took them both, and the dead came after the noise. Everybody got out, and "
         "nothing else did. Raid lost. I would like the next team to walk the aisles with their hands in their pockets. "
         "It was a stupid way to lose a raid, but I'm told it's the shelving's fault. I'd put the blame on whoever "
         "stacked cereal boxes six feet high in the first place, and then I'd put a bit on {B}."),
        ("*", "loss", "THE STUCK TRUCK",
         "We tried to shift the stuck delivery truck at the Supermarket because it blocked the gate. {A} dug, {B} "
         "pushed, and the Runners found us. We left the truck and the haul and walked home in the dark. Stupid job."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "THE COLD AISLE",
             "{A} lay on a white sheet of frost in the Supermarket cold aisle, and the frost had gone red in a ragged circle "
             "around {A_him}. The infected pulled {A_him} out from the dark behind the freezers. {B} wiped the frost off "
             "{A}'s face and it was hard as glass. We'll not go back down that aisle. Whatever is in the freezers can have "
             "it."),
            ("*", "Anokid", "LEFT BY THE CHECKOUT",
             "Clickers got {A} between the checkout lanes at the Supermarket. {A} was lying across the dead belt when we "
             "came on {A_him}, and the rubber was wet and shiny. {B} took {A_item} off the little tray at the end and left "
             "the till receipt where it was. I am not sure why, but nobody argued. That was a very quiet walk home."),
        ],
        "turned": [
            ("*", "Anokid", "BY THE FROZEN FOUNTAIN",
             "{B} saw a Runner kneeling at the frozen fountain in the Supermarket courtyard, trying to drink. Then {B} saw "
             "the muffler, and the hair. It was {A}. The bite was two days old and the cold had held the fever off for a "
             "night and a day, and then it came in the morning. {B} said {A}'s name softly over the ice, and then did what "
             "{A} had asked {B_him} to do, back on the road. I'm not writing more than that. I think it was kind of {B} to "
             "be there. Someone else might have shot it from the wall. The snow is still marked where {B} knelt, and nobody "
             "has walked over it."),
            ("*", "Anokid", "SOMEONE AT THE DESK",
             "Short one. {B} saw a person through the glass of the manager's office above the Supermarket shop floor, head "
             "down on folded arms, asleep. It sat that way a long time. Then it started to cry out. {B} went up the stair "
             "and unlocked the door. Nobody else went with {B_him}, and {B} has not said what was in there. I won't ask "
             "until {B} wants to say it."),
        ],
        "old": [
            ("*", "Anokid", "GROWN INTO THE FREEZER",
             "{A} died sitting in one of the frosted freezers at the Supermarket. The cold held, but not enough. {A} has "
             "grown into the shelves, with a ruff of pale fungus around the neck, and spores hang just under the frost. {B} "
             "put a gloved hand flat on the glass and said goodbye to {B_his} {A_rel}. We kept well back and breathed "
             "through cloth. I'd like the freezer taped shut on the next trip."),
            ("*", "Anokid", "BLOOM BEHIND THE COUNTER",
             "There's a white mass behind the pharmacy counter at the Supermarket that reaches the ceiling. In the middle of "
             "it is the shape of a person, and that person was {A}. {B} found {A_item} by the counter and carried it out "
             "through the snow without looking back. I understand why. I'll write it plain so nobody has to go and check: "
             "{A} is gone to the growth, and there's nothing there to bring home."),
        ],
        "enemy": [
            ("W", "Anokid", "HUNG IN THE CART CORRAL",
             "{A} is dead. The Scars hung {A_him} by the wrists from the metal bars of the cart corral at the Supermarket "
             "entrance. Snow had drifted over the legs, which was the only kindness anyone did {A_him}. {B} dug {B_his} "
             "{A_rel} out with bare hands, and none of us could make {B_him} stop and take a rest. We carried {A} back at "
             "dusk. Somebody needs to tell the QM we're a man short on the Supermarket rota. I've asked {B} to take two days "
             "off the rota and {B} said no. I asked again. Isaac says to let {B} work it out, and that might be right."),
            ("W", "Anokid", "A WHISTLE IN THE ICE",
             "Found {A} under the loading bay icicles at the Supermarket, sat up with arrows through both knees and a "
             "whistle frozen in {A_his} mouth. Scars' work. {B} chipped the whistle out with a knife and {B_he} {B_is} "
             "keeping it. I told {B_him} that was a bad idea."),
            ("S", "Anokid", "LEFT IN THE CAR PARK",
             "We found {A} in the middle of the Supermarket car park, shot, with the Wolves' boot prints around {A_him} in "
             "the snow, set out in the shape of a cross. They wanted us to see it. {B} kicked the prints into nothing before "
             "the rest of us came up, then carried {B_his} {A_rel} to the trolley bay out of the wind. The Wolves mock the "
             "Prophet's sign with their own feet. I pray they pay for it."),
            ("S", "Anokid", "THE DELIVERY TRUCK",
             "{B} went to look in the stuck delivery truck at the Supermarket and found {B_his} {A_rel} {A} at the wheel, "
             "dead and frozen stiff, with a Wolf patch iced to the windscreen. There were dog marks on the arm. {B} opened "
             "the door and the cold came out, and {A} with it. We said the Prophet's words over {A} in the lee of the truck, "
             "and we are going to bury {A_him} under proper ground, not leave {A_him} out here. {B} says nobody is to touch "
             "that patch. Tomorrow the Elders will want the patch, as proof. I hope {B} lets them have it."),
        ],
        "fall": [
            ("*", "Anokid", "THROUGH THE SNOW CHIMNEY",
             "Fall at the Supermarket. {A} went through the roof hatch and the snow chimney under it didn't hold. {B} found "
             "{A} in the stockroom underneath, among the buried crates, with one hand lifted toward the hole. Dead since the "
             "night before, by the look of the cold. I keep thinking somebody should have tested that snow with a pole "
             "first. Nobody did, and that includes me."),
            ("*", "Anokid", "KILLED BY AN ICICLE",
             "An icicle as long as a man's arm came down on {A} in the loading bay at the Supermarket. {B} found {B_his} "
             "{A_rel} pinned to the concrete by it, with the ice dripping away in the sun. Nothing killed {A} but weather "
             "and bad luck, and that is almost harder to take than a bullet. Nobody to hate. We're knocking down every "
             "icicle we can reach before we go back there."),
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
        ("*", "win", "COUNTING FROM THE BRONZE BULL",
         "{A} stood on the base of the bronze bull in the dry fountain and called the Runners in the plaza by number, "
         "and {B} took each one as the number came. Odd, tidy fight. They held the plaza by noon and the arcade by "
         "supper."),
        ("*", "win", "FLAT ON THE SKYBRIDGE",
         "They crossed the glass skybridge flat on their stomachs, {B} first, {A} pushing the pack, with the Clickers "
         "walking the plaza forty feet below. Neither dared breathe on the glass. We took the second tower while the "
         "first was still asleep. Don't ask me how the glass held, because I can't tell you."),
        ("*", "win", "THE TRADING FLOOR",
         "The blank screens of the trading floor showed {A}, and {B}, and a Stalker coming up behind them. {A} shot it "
         "in the glass first. Then {k} of its kin came over the desks, and the screens broke one by one with a sound "
         "like falling money. The floor is ours now, and so is a great deal of broken glass."),
        ("*", "loss", "THE DOORS TURNED ONCE",
         "The tower's revolving doors turned once, slowly, when {B} pushed, and every head in the lobby came round. {A} "
         "wedged the door with a chair and shouted to run, and they ran down the arcade with the dead behind them. {dn} "
         "of us were put on the marble."),
        ("*", "loss", "THE EMPTY VAULT",
         "The vault door stood open on an empty room, and {A} could not stop laughing. Behind {A_him}, in the dark of "
         "the corridor, the guards of the old bank woke up. {A} came out with one dented lantern and a bruise."),
        ("*", "loss", "ONE MATCH IN THE PARKING RAMP",
         "The underground parking ramp had one lamp, and it went out as {B} stepped under it. {A} struck a match, and "
         "the match showed the whole ramp full. They went up on all fours and left both packs behind. I now have two "
         "packs to replace and a story that gets worse every time somebody tells it."),
    ],
    "found": {
        "inf": [
            ("*", "Anokid", "UNDER THE GREAT ARCH",
             "{A} died in the marble hall of the bank lobby, under the great arch, with the dust settling on {A_his} open "
             "eyes. The Clickers had been up in the high balconies and came down all together. {B} straightened {B_his} "
             "{A_rel}'s coat, and the marble echoed the small sound. We'll get {A} out when the balconies are quiet, which "
             "won't be soon."),
            ("*", "Anokid", "BY THE COFFEE CART",
             "Runners took {A} from three sides beside the coffee cart in the plaza, and there was a ring of cold cups on "
             "the ground around {A_him} that no one set out. {B} sat on the kerb next to {B_his} {A_rel} for a while and "
             "drank nothing. I brought {B} some water. {B} wouldn't take it, and I couldn't make {B_him}."),
        ],
        "turned": [
            ("*", "Anokid", "THE BEST CHAIR IN THE HOUSE",
             "{A} took a bite in the plaza and went to wait in the best chair in the house, at the head of the executive "
             "floor's long table. {B} saw the scarf first, and then the shoulders heaving. {B} walked the long way round the "
             "table to be certain, and then did what {B_he} had promised {A} {B_he} would. I had hoped nobody would have to "
             "keep that promise."),
            ("*", "Anokid", "THE SHOESHINE STAND",
             "{A} went into the arcade to be somewhere with a chair. {B} found a Runner on the shoeshine stand, one foot on "
             "the rest and the other kicking, and knew the boots. {B} didn't hurry, and neither did what was left of {A}. "
             "That's all I'm putting down."),
        ],
        "old": [
            ("*", "Anokid", "THE VAULT IS NOT EMPTY",
             "The vault that stood open and empty last week isn't empty any more. {A} sits at the back with white growth "
             "over the face, and the fungus has climbed the safe-deposit boxes in neat rows. {B} stood at the door in the "
             "spore light and said {B_his} {A_rel}'s name once into the steel, then came back out. That's the end of that "
             "vault. We don't go back."),
            ("*", "Anokid", "GROWN TO THE CHAIR",
             "{A} is sitting behind the dark monitors of the security desk, upright, grown to the chair. A white fruiting "
             "stalk has pushed out through {A_his} collar and bent toward the lamp. {B} took {A_item} off the desk and shut "
             "the glass door. That door stays shut. I've asked for it to be taped, for what that is worth."),
        ],
        "enemy": [
            ("W", "Anokid", "HUNG ON THE BRONZE BULL",
             "The Scars hung {A} from the horns of the bronze bull in the dry fountain so the whole plaza would see. They "
             "were thorough about it. {B} climbed up the cold bronze to the neck, cut the rope and caught {B_his} {A_rel} in "
             "both arms, and brought {A_him} home that way. Isaac wants the bull watched from now on."),
            ("W", "Anokid", "HANGING FROM THE SKYBRIDGE",
             "The Scars hung {A} from the glass skybridge by a rope round the ankles, a hand above the plaza. They'd cut "
             "{A_him} the way they cut all of ours. {B} reached the rope from the tower window and cut it, and afterwards "
             "the whole plaza went silent. I don't know which is worse, how many of ours they've done this to or how little "
             "it surprises me now."),
            ("S", "Anokid", "AN EAR TAG ON THE DOCK",
             "{A} was shot and left on the loading dock of the exchange, with a Wolf's ear-tag clipped to {A_his} cheek like "
             "an animal's. {B} cut the tag away, flung it in the gutter and said the Prophet's words to the empty dock. We "
             "are bringing {A} home tonight."),
            ("S", "Anokid", "THE LAMP ON THE LANDING",
             "The Wolves laid {A} on a landing in the fire stairs to the tunnel, under the one working lamp. Dog bites on "
             "the leg, a rifle round in the chest. {B} saw {A_item} resting on the rail and understood it was set out for "
             "whoever came. {B} came anyway and got {A} out. I'm proud of that and I'm frightened by it. They'll do it "
             "again, and they won't always miss."),
        ],
        "fall": [
            ("*", "Anokid", "THE SKYBRIDGE GLASS",
             "{A} trusted the glass of the skybridge, and the glass cracked in a long star and gave. {B} found {A} in the "
             "plaza below, among the pieces, in the shade of the bronze bull. A hundred little windows lay round {B_his} "
             "{A_rel}, catching the sun. Nobody walks the skybridge now. I want that on the door."),
            ("*", "Anokid", "THE LAST STEP",
             "When the one working lamp in the stairwell went out, {A} missed the last step in the dark. {B} found {A} at "
             "the bottom on the concrete, a spilled lantern beside. {B} sat there in the dark with {B_his} {A_rel} until "
             "morning brought a little light, and I'm told {B} won't be talked out of it. So don't try. Give {B_him} the "
             "day."),
        ],
    },
}

POOLS = {}

POOLS["raid.win"] = [
    ("*", "", "THE LONG WAY ROUND",
     "{A} wanted the short road through {site}. {B} wanted the long one and was right. The short road had a Clicker "
     "on it, and by the time we came round behind it we had the whole nest in front of us and the wind at our backs. "
     "I'll leave it to the pair of them to settle who buys supper."),
    ("*", "", "TWO BOTTLES AND A PLAN",
     "{B} threw the first bottle at {site} and {A} threw the second at {site2}, and the dead of {map} ran in two "
     "directions at once. The two of them walked straight down the middle. Nobody had to be carried home."),
    ("*", "", "AN HOUR ACROSS ONE FLOOR",
     "It took {A} an hour to cross the floor of {map} without making a sound, and {B} counted every minute of it. We "
     "took the supplies from {site} while the Stalkers slept three yards away. After, {A} was shaking and laughing "
     "and cold all at once. I couldn't have done it for any amount of tins."),
    ("*", "", "SALT AND A SIGNAL",
     "{B} has a signal, a tap on the shoulder, two and one, and {A} had never learned it. So they fought the whole "
     "raid by guesswork and glances, and it went about as well as you'd expect. By the time we reached {site2} they "
     "had it by heart. Everyone learns it before the next one."),
    ("*", "", "NOBODY LOOKED UP",
     "{A} climbed over the room at {site} by a drainpipe and a bad word, and lay up there watching the dead go back "
     "and forth. {B} fed them one by one under {A}'s hatchet. It was slow and filthy and it worked. I don't care for "
     "the method, but it saved us a lot of ammunition and nobody got touched."),
    ("*", "", "THE HATCHET AND THE CAN",
     "{B} rolled a can across the floor of {site} and every head in the room turned the same way. {A} came in "
     "through the other door with the hatchet. {k} of them never got up again, and the can rolled on until it hit "
     "the wall. Cheap trick, works every time."),
    ("*", "", "THE QUIETEST RAID IN A MONTH",
     "Quiet day. {A} and {B} went through {map} like two people who lived there, one door, one shelf, one door. "
     "Nothing woke up, nothing followed, and the sacks were full at {site}. Nobody trusted it. We all came home "
     "early."),
    ("*", "", "BACK TO BACK IN THE DOORWAY",
     "The doorway at {site} was narrow enough for one person, so {A} and {B} stood in it back to back. Everything "
     "that came went down on one side or the other. We counted heads at dusk and the number was right."),
    ("*", "", "THE DEAD KEPT TIME",
     "{A} hummed under {A_his} breath to stay calm, a thin broken tune, and {B} caught it and hummed the second "
     "line. Down the hall the Runners stopped, like they were listening. {A} stopped humming, and then so did the "
     "Runners. That's how we learned to hear them. It might mean nothing. We're trying it again on the next raid, "
     "quietly, with a rope in reach, and I'm going to be in the party this time. Don't hum in the field unless "
     "you've been told to."),
    ("*", "", "STRAP AND BUCKLE",
     "{B} cut {A}'s pack strap loose from a nail at {site} and the two of them fell through the door into a full "
     "room. They got up back to back with a buckle between them, and we took the room. {B} kept the nail. Don't ask "
     "me why."),
    ("*", "", "THE LAST SHELF",
     "The last shelf at {site} was the only one still stocked. {A} held the corridor while {B} emptied the shelf "
     "into a coat, and then they carried the coat out between them like a baby. {A} reckons it feeds the whole camp "
     "for a week. {B} says that's a long shot. I'm with {B}, but I'm happy to be wrong."),
    ("*", "", "A COURIER'S HABITS",
     "{A} used to be a courier, and went through {map} like one: fast, no talking, hugging the walls. {B} struggled "
     "to keep up and swore all the way. By {site2} they'd become a team, and {k} of the dead were left behind them "
     "on the floor. I'm putting {A} on every scout run from now on."),
    ("*", "", "WE HEARD THEM FIRST",
     "The clicking started before we reached {site}. {A} raised a fist and everyone froze. {B} counted the voices "
     "aloud, softly, and it was five. We went round by {site2} and came back at them from behind. It was neat, I'll "
     "give us that."),
    ("*", "", "GOOD SHOT, BAD KNEES",
     "{A} took the shot from {site} and it was a fine one, a long hard shot through a gap no wider than a hand. Then "
     "{A} tried to stand up and found {A_his} knees had stopped working. {B} laughed and carried the bag. We sat in "
     "the sun and ate the first meal of the day, and I won't deny it was the best one in weeks."),
    ("*", "", "THE PLANK AND THE DROP",
     "{B} laid a plank between two edges at {site} and {A} crossed it first, because someone had to. The plank held "
     "and so did both their nerves. Everything we'd come for was on the other side."),
    ("*", "", "THE SMELL BEFORE THE SIGHT",
     "{A} smelled the spores at {site} before anyone saw them and stopped the whole line with a flat hand. {B} wet "
     "the cloths. We went through in three quick breaths and came out with streaming eyes and the best haul of the "
     "week. Remember who has the nose when we pick the next lead."),
    ("*", "", "A SHARED CANTEEN",
     "Midway through the raid, in a shed no bigger than a closet, {A} and {B} sat down and shared a canteen and a "
     "heel of bread while the dead walked past outside. They didn't say anything. Then they went out and took {map}, "
     "which was owed us."),
    ("*", "", "THE WRONG DOOR WAS THE RIGHT ONE",
     "{B} opened the wrong door at {site} and it turned out to be the right one: a storeroom nobody had touched, "
     "dry, dust still unbroken. {A} sat down on a crate and cried a little, very quietly, at the sight of the tins. "
     "We took everything."),
    ("*", "", "ELEVEN FLIGHTS IN THE DARK",
     "We took the stairs at {site} in the dark with a hand on the shoulder in front, {A} leading and {B} last. "
     "Nobody spoke for eleven flights. At the top there was a window, and light, and all of {map} lying quiet below "
     "us. For a minute it was the nicest view I'd ever heard about, anyway."),
    ("*", "", "ROPE WORK",
     "{A} threw the rope to {B} across the gap near {site} and it fell short, so {A} threw again. The third time {B} "
     "caught it and made it fast. They hauled the whole pack across hand over hand, and not a single crate fell."),
    ("*", "", "THE KNIFE AND THE CLOTH",
     "{B} held a cloth over {A}'s mouth at {site} to keep the cough down, and {A} held a knife at the Stalker's "
     "reach. Neither of them moved for the length of one very long breath. Then the Stalker moved on, and so did we."),
    ("*", "", "THE DOG KNEW",
     "The dog stopped dead at {site} and wouldn't go on. {A} listened, {B} listened, and then the pair of them took "
     "us round. At the end of the way the dog refused there was a Bloater. We've been laughing about it all week, "
     "mostly out of relief, and the dog has been fed twice."),
    ("*", "", "HOME BY LAMPLIGHT",
     "We came home from {map} by lamplight with every pack full. {A} carried {B} the last mile, because {B} had "
     "twisted an ankle and wouldn't say. Nobody told the cook how close it had been, and the cook didn't ask. A good "
     "day. I'd like a lot more of them, please."),
    ("*", "", "THE LOUD ONE FIRST",
     "{A} made a deliberate noise at {site}, a boot kicked against a pipe, and stepped back. The loudest of the dead "
     "came for it and {B} dropped it with a single swing. The rest followed like a queue. {k} in all, and {A} said "
     "it felt like market day. It didn't feel like that to anyone else, but I let it go."),
    ("*", "", "A HAND ON A SLEEVE",
     "In the unlit room near {site} {B} felt a hand close on {B_his} sleeve and nearly screamed. It was {A}. They "
     "crossed the room like that, hand to sleeve, and neither has mentioned it since."),
    ("*", "", "ALONG THE LEDGE",
     "{A} went out of the window at {site} and along the ledge while {B} stayed inside to talk {A_him} through it. "
     "Window, ledge, a Runner, a gust of wind. By the time {A} dropped down into {site2} the Runner was already "
     "dead. {A} says {A_he} {A_does}n't remember how."),
    ("*", "", "A RING OF ASH",
     "{B} poured a ring of ash round the supplies at {site}. It does nothing, and {A} laughed about it for a good "
     "hour. They took the supplies anyway. The ash stayed on {B}'s boots until the third day."),
    ("*", "", "THE COUNT",
     "{A} counted the dead aloud as they fell and {B} corrected the count each time. By the end they disagreed by "
     "one, and the disagreement lasted from {site} all the way back to the gate. The higher number was {k}. Nobody "
     "else cared, but I wrote down both."),
    ("*", "", "A LONG DAY AND A SHORT SUPPER",
     "We took {map} from the top down, floor by floor, and {A} and {B} fought through the last stairwell at dusk. "
     "Seven in, seven out. When we reached {site} the cook had left a pot on the fire, and nobody asked who it was "
     "for, because we all knew."),
    ("*", "", "THE SPARE BOOT",
     "{A} lost a boot to the mud at {site} and went the whole raid with one foot wrapped in sacking. {B} walked "
     "beside {A_him} on the soft side. Neither was hurt. The sacking's still on the peg by the door. Leave it."),
    ("*", "", "A CLEAN ONE",
     "A clean one today: no one down, no one bitten, no sack left behind at {site}. {A} and {B} stood in the doorway "
     "afterwards looking at it like it was a gift. {B} said we shouldn't get used to it. {B} is right, but I'm going "
     "to enjoy tonight anyway."),
]

POOLS["raid.loss"] = [
    ("*", "", "WE LEFT THE SACKS",
     "The dead came out of {site} in a stream and {A} dropped the sacks to run. {B} stayed to pick them up and had "
     "to be dragged away by the collar. We went home with nothing. The cook looked at the floor when we came in, and "
     "I think that was kindness."),
    ("*", "", "A BAD ROOM",
     "{B} said the room at {site} felt wrong. {A} said it was dust. A minute later the floor gave way and the room "
     "underneath was full. We came out of {map} in total silence, and I can tell you the silence at supper was "
     "worse."),
    ("*", "", "THE LOUD ONE",
     "{A} kicked something at {site} that rang like a church bell, and all of {map} came to see. {B} ran. {A} ran. "
     "We counted the downed at the gate: {dn} in all. Nobody wanted to say whose fault it was, so naturally "
     "everybody said it quietly to me."),
    ("*", "", "FEWER THAN WE LEFT WITH",
     "We went in at dawn and came out at dusk, and the count at the gate was short. {A} sat against the wall with "
     "{A_his} knees drawn up. {B} sat next to {A_him} with a canteen and neither said anything. The haul from {site} "
     "was lighter than the grief, and it was a light haul."),
    ("*", "", "THE WRONG TURN",
     "{B} took the left turn at {site} because the right one looked darker. The left was where the nest was. {A} "
     "followed without a word, and afterwards took the blame to spare {B}. We were back at {site2} by midnight with "
     "{dn} wounds to dress. I know who really chose the turn, and so does {A}."),
    ("*", "", "A SPORE CLOUD",
     "A cloud of spores rolled out of the room at {site} and {A} breathed it before {A_he} could stop. {B} wet a "
     "cloth and held it to {A}'s face the whole way home. We burned the cloth, and we've been checking {A} every "
     "hour of the night. So far nothing."),
    ("*", "", "NOBODY HEARD THE SIGNAL",
     "{A} gave the signal to fall back and {B} was too far away to hear it. By the time {B} got the second one it "
     "was too late. We all reached {site2} in the end, minus one pack, and with a friendship that needs mending. "
     "I'll start a conversation tomorrow, when they've both eaten."),
    ("*", "", "OUT OF BOTTLES, OUT OF ARROWS",
     "We were out of bottles to throw and out of arrows to waste, and the dead in {map} knew it. {B} threw {B_his} "
     "canteen at last and it didn't make the sound it should. {A} grabbed {B} and ran, and we reached {site} with "
     "nothing in the packs. Nothing at all."),
    ("*", "", "A SHORT RAID",
     "The raid was over before it began. {A} stepped through the door at {site} and the whole room looked up. {B} "
     "pulled {A} back and we were on the road again inside a quarter of an hour. Nothing brought, nothing lost."),
    ("*", "", "FOG OFF THE WATER",
     "Fog came in off the water over {map} and {A} lost the route at {site}. {B} found it again, then lost it again. "
     "We walked a big slow circle and ended where we started, with {dn} of us hurt and the dead behind us the whole "
     "way. No more raids in fog. I'm saying that now so nobody can claim they weren't told."),
    ("*", "", "A DOOR THAT WOULD NOT OPEN",
     "The door at {site} wouldn't open, and then it did. {B} had been leaning on it. The dead came through with the "
     "door, and {A} caught the first one with a pipe and lost the pipe. The raid ended at the next corner. What I'd "
     "like to know is who told {B} to lean on it."),
    ("*", "", "ALL TALK AT THE GATE",
     "Back at the gate {A} and {B} told everyone the raid had been a draw. Nobody believed it. Half the pack was "
     "still on the floor at {site} and the other half was on {B}. The cook has the true version."),
    ("*", "", "TOO SLOW",
     "{A} moved too slowly through {site} and the dead moved faster. {B} came back for {A_him} twice. The second "
     "time the Runners were already at the door, and we got out with {A} hanging between us by the arms. Everybody "
     "lived. I'm still going to say it: that was one too many for {B}, and I told {B_him} so."),
    ("*", "", "THE WALL OF NOISE",
     "The sound began somewhere above {site} and grew into a wall of noise. {B} put {B_his} hands over {B_his} ears. "
     "{A} drew {A_his} knife and used it twice. We got out through the back door empty-handed with the sound still "
     "in our ears. I hear it when I close my eyes, and I wasn't even there."),
    ("*", "", "THE LANTERN WENT OUT",
     "{A} dropped the lantern at {site} and it went out. The dark in {map} was total. {B} found {A}'s hand and the "
     "two of them crawled to the door by touch with the dead moving on every side. They made it. I'd like to say it "
     "was skill. It was mostly {B} not letting go."),
    ("*", "", "SAME MISTAKE TWICE",
     "It was the same mistake as last time: the stairs at {site}, in the open, in a line. {A} said so out loud at "
     "the bottom, at length. {B} said nothing at all, and the quiet was louder than {A}. Draw the stairs on the "
     "board. In chalk, big."),
    ("*", "", "A LONG WALK BACK",
     "We walked home from {map} slowly because {B} couldn't go faster, and {A} wouldn't leave {B_him} behind. The "
     "sun went down on the road and nobody wanted to say how much we'd left in the dark. {dn} of us went down at "
     "some point during the day, and every one of them knows whose arm pulled them up. I've told the cook to keep "
     "supper warm for the lot."),
    ("*", "", "THE CLOSED COUNTER",
     "{B} found a counter at {site} that nobody had touched and began prying at it. {A} said it was a trap. {B} said "
     "there hadn't been a trap in twenty-five years. It was a trap. The cupboard behind it was full of infected, "
     "waiting. {B} isn't talking about it, and I'd rather leave it that way."),
    ("*", "", "{A}'S WEAPON JAMMED",
     "{A}'s weapon jammed at {site} and {A} swore at it like it was alive. {B} dragged {A} behind a counter and we "
     "were pinned there for an hour, whispering. When the room finally went quiet we crept out without a single "
     "crate. Whoever cleaned that weapon last, I'd like a word."),
    ("*", "", "LOST AT THE DARK END",
     "The dark end of {map} swallowed us. {A} said we'd passed the same door twice. {B} said it was only the same "
     "kind of door. We found the way out in the end by following the sound of the sea, which is the dumbest way to "
     "navigate and also the only one that worked."),
    ("*", "", "THE BITTEN SLEEVE",
     "{A} came out of {site} with a torn sleeve and a face the colour of paper. {B} checked the arm twice in the "
     "lamplight with the whole squad watching. Skin whole, no bite. {A} sat down and shook for an hour. Next time I "
     "want everybody checked at the door whether they like it or not."),
    ("*", "", "MUD TOOK THE BOOTS",
     "The mud at {site} took {A}'s boot, then {B}'s. The Runners took the rest of the afternoon. We came home "
     "barefoot and ashamed, and it's going to be the story of the boots for a month."),
    ("*", "", "THEY KNEW WE WERE COMING",
     "Something in {map} knew we were coming. The doors at {site} were already open and the corridor already full. "
     "{B} swore someone had talked. {A} said nobody needed to, the dead aren't stupid. We left the sacks and ran. I "
     "don't love that theory, but I don't have a better one."),
    ("*", "", "THE SHELVES WERE BARE",
     "Every shelf at {site} was bare, like someone had been through the night before. {A} said it was the dead. {B} "
     "said it was somebody with a trolley. We stood in the empty room for a while not knowing who to be angry with. "
     "I picked {B}'s side, because dead people don't push trolleys."),
    ("*", "", "WE CARRIED {A} OUT",
     "We carried {A} out of {map} by the arms and legs, a yard at a time, with {B} in front clearing the way. {A} "
     "said it was nothing, and then fainted. We can make up the lost haul. We can't make up the night, and I'm "
     "sitting up with {A}."),
    ("*", "", "NO WATER, NO SALT",
     "We had water for half a day and the raid ran a full one. {B} gave {A} the last of the canteen at {site}, and "
     "by afternoon neither of them had the strength to carry what they'd found. We left most of it there. Somebody "
     "was meant to check the canteens before we went out, and I'll find out who."),
    ("*", "", "A CHILD'S SHOE",
     "{A} found a child's shoe at {site} and stopped dead. For three minutes {A} couldn't move. {B} stood in front "
     "of {A_him} with the hatchet and said nothing, and we left {map} without finishing the job. I'm not going to "
     "put that down as a failed raid, and nobody had better say it to me."),
    ("*", "", "STUCK IN THE SMOKE",
     "The fire we set at {site} blew back on us. {A} and {B} were in the smoke for a long minute, coughing, hand in "
     "hand, and the rest of the squad couldn't tell them from the dead. We came out black and bleeding. The haul was "
     "ash. Next time we light a fire, someone checks which way the wind is going first."),
    ("*", "", "THE LINE BROKE BEHIND US",
     "We came out of {site2} and found the line behind us had broken. {A} held the door and {B} held {A}, and "
     "between them they bought everyone else the minutes to run. They came out last. {dn} down, and the pack lost. "
     "They'll both get double rations tonight and I won't hear a word about it."),
    ("*", "", "NOBODY SPOKE ON THE ROAD",
     "Nobody said a word on the road back from {map}. {A} walked at the back and {B} at the front, and the middle "
     "was full of sacks that weren't full enough. At the gate the cook looked at them and said, \"Tomorrow.\""),
]

POOLS["raid.big"] = [
    ("*", "", "AN AFTERNOON OF THEM",
     "By dusk {k} of the infected lay dead in {map}, and {A} and {B} had done more than their share. They sat down "
     "in the middle of {site} and didn't say a thing. The cook gave them the biggest bowls tonight and nobody "
     "complained about it. They earned both."),
    ("*", "", "THEY CAME ALL DAY",
     "They came all day, out of {site}, out of {site2}, out of the walls. {A} fought with a hatchet until the handle "
     "broke, and then {B} fought with the broken handle. When it stopped {k} lay in the open and the two of them "
     "were standing in the middle of it with hardly a mark between them. I don't understand how, and I'm not going "
     "to push my luck by asking."),
    ("*", "", "WE CLIMBED OUT OVER THEM",
     "{B} held the doorway at {site} while {A} fed {B} the arrows, and the dead kept coming until they made a wall. "
     "{k} in all. We climbed over it to get out. Nobody looked down."),
    ("*", "", "THE NUMBER AT THE GATE",
     "When {A} told the gate guards the number, {k}, they did not believe it. {B} opened the bag and showed them the "
     "proof, one piece at a time, until the guards went quiet and one of them went and sat down on a crate. We ate "
     "well that night and slept badly, and it is now the third time I've noticed that this is how it goes: the "
     "better we eat, the worse we sleep. The cook thinks it's the grease. I think it's the number. Anyway {A} and "
     "{B} are off watch tomorrow. I decided that on my own, and I'll answer for it."),
    ("*", "", "THE NEST AT THE BOTTOM",
     "We thought the nest at {site} held a hundred. It held {k}. {A} burned it from above and {B} met what came down "
     "the stairs. Done by night. Somebody should still check it before anyone moves in."),
    ("*", "", "EVERY LAST ONE",
     "{A} said that for once we should kill every one of them, and for once we did. {k} in {map}, and not one left "
     "standing at {site2}. {B} sat on the ground afterwards, too tired to be proud. I'd say we all are. Ask me again "
     "in the morning."),
    ("*", "", "THE HARDEST KILL YET",
     "Seven Clickers, three Stalkers, and the rest Runners. {k} in all. {A} and {B} were the last two standing on "
     "the stairs, and they sat down together afterwards and didn't get up for a while."),
    ("*", "", "THE DEAD ON THE DOORSTEP",
     "The bodies at {site} lay so thick that {B} had to climb over them to reach the door. {A} counted {k} and then "
     "stopped counting. We haven't had a raid like it since I started this book. I'm asking the others to keep their "
     "reports short, because I have a limited supply of pages, and I don't want them all gone on this."),
    ("*", "", "THE ROPE BY THE GATE",
     "{B} kept the tally in knots on a strip of cloth, and by dusk at {map} it was a rope. {A} carried it home round "
     "{A_his} neck. It hangs by the gate now. The dogs won't go near it."),
    ("*", "", "THE HERD THROUGH THE NARROW",
     "The whole herd came down the road at once. {A} and {B} stood in the narrow bit of {site} and it went through "
     "them like water through a grate. {k} did not come out the other side. {A} and {B} did, and they tell me to "
     "shut up about it."),
    ("*", "", "NOBODY SLEPT",
     "After {k} we couldn't sleep. The sound was still in our heads. {A} sat up on the wall until morning with {B}, "
     "who had fought the whole of it and said nothing since {site2}. At sunrise they finally went to bed. I am glad, "
     "in a selfish way. Tomorrow I'm doubling the watch."),
    ("*", "", "THE BAG OF TEETH",
     "{A} took a tooth off everything {A_he} killed on this raid and kept them in a bag. By tonight it held {k}. {B} "
     "took the bag away and buried it without asking, and {A} was furious about it all day. Tonight {A} thanked {B}, "
     "quietly, at supper. I'm not sure {A} understands yet why {A_he} {A_is} grateful, but {A_he} will."),
]

POOLS["raid.downs"] = [
    ("*", "", "{B} PULLED {A} FIRST",
     "{dn} of us went down at {site}, and {B} pulled {A} out first, by the collar, through the broken door. Then {B} "
     "went back for the rest. It was the longest ten minutes of the month. {A} hasn't stopped thanking {B}, and {B} "
     "has started hiding from it."),
    ("*", "", "PULLED OUT FROM UNDER A RUNNER",
     "{A} was on the ground with a Runner on top when {B} dragged {A_him} out by the arm. Nothing said. They sat "
     "against the wall at {site2} panting, with {dn} of us still to pull out."),
    ("*", "", "DOWN THREE TIMES",
     "{A} went down three times today and {B} got {A_him} up three times. The third time {B} said, this is the last, "
     "and {A} laughed. Every one of the {dn} who went down got carried by somebody."),
    ("*", "", "THE SMALLEST CARRIED THE HEAVIEST",
     "{A} is the heaviest of us and {B} the smallest, and {B} carried {A} out of {site} on {B_his} back. The rest of "
     "the squad took the packs. We were down {dn} times, and every time, the smallest one went back for the next."),
    ("*", "", "A RAG AND {B}'S TEETH",
     "{B} tied a rag round {A}'s leg at {site} and pulled it tight with {B_his} teeth. {A} screamed once and bit "
     "{A_his} own sleeve. We went down {dn} times that day and that rag held. Pack more of them."),
    ("*", "", "THE COUNT AT THE GATE",
     "{B} counted us down at the gate: {dn}. Then {B} counted us up, and the number was the same, and {B} sat down "
     "on the ground. {A} sat down next to {B}. Everyone went down and everyone came back. I've never been so happy "
     "to be wrong about a day."),
    ("*", "", "ONLY {B}'S NAME",
     "Ask {A} what happened at {site} and {A_he} will say only {B}'s name. {dn} of us were pulled up off the floor "
     "that day, and {B} did the first and the last of it. {A} hasn't found a way to say thank you, so {A_he} "
     "say{A_s} the name instead."),
    ("*", "", "AT THE EDGE OF IT",
     "{A} says {A_he} lay at the edge of {site} with the cold coming up and the noise going away, and then {B}'s "
     "face was above {A_him}, saying a name. {dn} of us went down that day, and {B} reached every one. I asked {A} "
     "what the name was. {A} said it was {A_his} own, which I hadn't expected."),
    ("*", "", "WE ROPE UP NOW",
     "We rope up at {map} from now on. One long line, {A} first, {B} last, everybody tied to the next. When {dn} of "
     "us went down on the stairs, the rope held the whole squad up. {B} cut it with a knife at the top. I like the "
     "rule. It's slow, and it keeps us alive, and I'd say that's the point of a rule."),
    ("*", "", "PICKED UP IN THE DARK",
     "It was pitch dark at {site}. {A} was down and {B} felt for {A_him} with a boot. A cheek, an ear, a hand. {B} "
     "took the hand and pulled. {dn} of us were pulled out that night, and every one of us was found by feel. I'd "
     "call that a bad way to run a raid, and a good way to find out who you can count on."),
    ("*", "", "{A} OWES {B} ONE",
     "{A} wrote it in charcoal on the wall at {site2}: owes {B} one. Then {A} wrote it again, because {dn} of us had "
     "been pulled out and {B} did half the pulling. It's still up there."),
    ("*", "", "THE DEAD DIDN'T WAIT",
     "When {A} went down at {site} the dead didn't wait for {B} to come. {B} came anyway, shouting, with a broken "
     "bottle, and {A} was back on {A_his} feet before {B} had finished. {dn} of us went down in all. {B} got a cut "
     "lip. That's the report."),
    ("*", "", "EVEN AGAIN",
     "{B} pulled {A} out of {site} in the morning and {A} pulled {B} out of {site2} in the afternoon. We went home "
     "even. Neither would let the other say thank you, and {dn} of us had been down."),
    ("*", "", "THE LAST FORTY YARDS",
     "{A} crawled the last forty yards of {map} on {A_his} knees with {B} behind pushing the pack, and neither one "
     "of them let go. We were down {dn} times in all. By the end it was all knees and teeth."),
    ("*", "", "EVERYBODY WAS DOWN",
     "For one moment at {site} the whole squad was on the floor, {dn} of us, and the room went silent. Then {B} "
     "stood up, then {A}, and the rest of us followed. We still aren't sure who gave the order. Maybe nobody did, "
     "and I've decided I like that better."),
]

POOLS["raid.first"] = [
    ("*", "", "OUR FIRST TIME THERE",
     "None of us had been to {map} before and it showed. {A} read the map upside down and {B} corrected {A_him}, "
     "loudly. We left by the door we came in by with {site} still to be learned."),
    ("*", "", "A NEW PLACE ON THE LIST",
     "{Map} was new to us, so {A} and {B} went in first with the lamp turned low. Everything was strange there. The "
     "smell, the angle of the stairs, {site} being on the left when it should have been on the right. By dusk we'd "
     "all worked out the shape of the place in our heads, which is more than I expected from one day."),
    ("*", "", "WALKING IT AND COUNTING",
     "{B} walked the whole length of {map} counting steps, because somebody should. {A} drew it on the camp wall "
     "that night in charcoal, door by door, and now we have a map. It's wrong in three places."),
    ("*", "", "STRANGER'S GROUND",
     "On new ground the dead are the same and nothing else is. {A} lost the way twice at {site} and {B} found it "
     "once. We came home with a third of what we hoped for, which is enough to learn from."),
    ("*", "", "FIRST BLOOD ON NEW GROUND",
     "{B} was the first of us to set foot in {map}, and the first thing to put a hand on {B} was a Runner. {A} was "
     "there with the hatchet. Both got out unhurt. They're still arguing about who owes whom, and I've stopped "
     "listening."),
    ("*", "", "CHALK ON THE DOORS",
     "{A} marked every door at {map} with a notch of chalk as we passed, so {B} could find the way back. The chalk "
     "ran out at {site2} and {B} found the way back anyway. It was a good first day. I'd like more of them, although "
     "I'm not holding my breath."),
    ("*", "", "NOBODY LOOKED IN THE RIGHT PLACE",
     "We went through {map} like people walking into a dark room, hands out in front. {A} found the stairs, {B} "
     "found the wall, and the supplies turned out to be at {site}, the one place nobody thought to look. Next time "
     "we go straight there. Write that on the board in the hall so I don't have to say it again."),
    ("*", "", "NOBODY KNEW THE WAY",
     "Nobody in camp had been to {map} and nobody had met anyone who had. {A} and {B} went in on a rumour. At {site} "
     "they found out the rumour was right. They came home carrying that news like a trophy, which in fairness it is."),
    ("*", "", "A SMALL FIRST STEP",
     "First raid on {map} didn't bring much home. A sack of salt from {site} and a hand-drawn plan of the floor. {A} "
     "says it's a start. {B} says it's a very small start. They're both right, so I told them to stop and go and "
     "wash."),
    ("*", "", "A CLICKER AT EVERY FIRST DOOR",
     "{Map} welcomed us with a Clicker at the first door. {A} and {B} held their ground. The second door had two "
     "Runners, the third had none. Fine, we'll learn the place by its welcomes, but I'd prefer a different sort of "
     "welcome."),
    ("*", "", "AN HOUR ON A ROOF",
     "Before going into {map} {A} and {B} lay on a roof for an hour just looking at it. They saw the dead walking at "
     "{site} and noticed {site2} was dark. We went in at three with a plan."),
    ("*", "", "HOME FROM A NEW PLACE",
     "We came home from {map} with the smell of it in our clothes. {B} went to sleep in {B_his} boots. {A} sat up to "
     "say goodnight to the guard and promised that next time we'd know the way. The guard said {B} should believe it "
     "when it happens."),
]
