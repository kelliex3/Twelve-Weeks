"""Wave-3 clan lore text: gone.missing.atk (the camp was attacked; A is not among the dead, not in camp)."""
POOLS = {}
POOLS["gone.missing.atk"] = [
    # ---- "*" : infected horde (5) ----
    ("*", "", "{A} IS NOT IN THE COUNT",
     "{B} counted the dead at the fence twice, once by the boots and once by the faces, the way the medic showed "
     "{B_him}. Both counts came out the same, and {A} wasn't in them. {B} found {A_item} out past the wire, half "
     "sunk in the mud, and next to it a lane of trampled ground running away toward {map}. So {A} isn't dead, not "
     "here at least. I'm putting that first and everything else after."),
    ("*", "", "A POT LID AND A POST",
     "The last Runners didn't die at the wall. They turned and went screaming off toward {map}, after a clatter that "
     "rang out there in the dark, and the watch let them go because the gate wouldn't have held another rush. Later "
     "the boy from the lean-to said {A} grabbed a pot lid and ran the other way, banging it on every post {A_he} "
     "passed. {B} stood at the wire until the screaming thinned out in the trees, and nobody could say what came "
     "after the noise. If that's true, {A} saved the gate with a pot lid. I'm putting that on the wall in chalk."),
    ("*", "", "THE WRONG COLOUR OF BLOOD",
     "Dawn showed a smear of blood leading from the gate to the road, and for a bad minute {B} knelt in it with two "
     "fingers out. Black, sticky, sour. Infected blood, not {A}'s. The boot prints beside it point toward {map}, the "
     "only boots that way."),
    ("*", "", "{A}'S COAT ON THE WIRE",
     "{A}'s coat was hanging off the top strand on the east side, one sleeve torn. {B} turned it over three times in "
     "the grey light and couldn't find any blood on it. The horde came through that spot and went back out the same "
     "hole toward {map}. The cook said a coat on a fence can mean a hundred things. {B} folded it over {B_his} arm "
     "and kept saying that to {B_himself} all morning, and I heard it every time I walked past. A hundred things, "
     "and one of them is the bad one. It was the good coat too, the lined one, and {A} wouldn't take it off in this "
     "cold for anything short of a very bad reason. That's what I keep coming back to."),
    ("*", "", "A VOICE PAST THE BURNED CART",
     "{B} heard a hoarse voice before dawn from past the burned cart, calling something like {B}'s name. Maybe {A}. "
     "The infected were still thick out there, so two of us sat {B_him} down on the wall steps. It called twice more "
     "and quit."),
    # ---- "*" : raiders (5) ----
    ("*", "", "TWO LANES OF BOOT PRINTS",
     "The {enemy} came out of {map} in the dark and went back into it before first light, and left their road in the "
     "mud: two lanes of boot prints, thick and sure. In the middle of the left lane one pair dragged its heels, like "
     "the owner, who might have been {A}, didn't want to go. {B} knelt in the heel marks with a stub of candle and "
     "didn't get up until the cook put a blanket round {B_his} shoulders. I'm keeping the fire up. We'll send a team "
     "out when it's light. I won't pretend that's much."),
    ("*", "", "{A}'S KNIFE IN THE GATEPOST",
     "Somebody drove a knife into the gatepost at shoulder height, hard enough that it took two of us to work it "
     "out. It's {A}'s, the one with the wire-wrapped grip. The blade was angled toward {map}, on purpose or not. {B} "
     "put it in {B_his} own belt and asked the watch, very politely, how many of the {enemy} they saw leaving by "
     "that side. {B} gets polite when {B_he} {B_is} furious. Nobody had a number."),
    ("*", "", "ROLL CALL AT DAWN",
     "The roll was called at dawn by the fire and every name got an answer except one. The cook called it a second "
     "time, and a third, slower. By then the {enemy} were well gone, back into {map}, and the dead were laid in a "
     "row by the wall. {A} wasn't in the row. {B} walked it end to end anyway, and at the far end found {A_item} "
     "lying face down in a puddle. Nothing else there. We're widening the search."),
    ("*", "", "THE COOK SAT ON THE BOOTS",
     "{B} had the pack loaded and the strap on one shoulder before the wall was even swept, and the cook calmly took "
     "{B_his} boots off the bench and sat on them. The {enemy} were still pulling back toward {map}, and {A} is out "
     "there somewhere, not among the dead, not in camp. \"In the morning,\" the cook said. \"I'll walk you out myself.\" "
     "{B} sat in {B_his} socks till the stars went. Good call. Nobody finds anybody in the dark."),
    ("*", "", "TRACKS THROUGH THE GAP",
     "{B} took the one good lantern down the whole length of the wall tonight, past the splintered boards and the "
     "dark stains, looking for a body and hoping not to find one. What {B} found was tracks going out through the "
     "gap the {enemy} broke, one set smaller and closer together than the rest, stumbling. They head toward {map}. "
     "Somebody behind {B} said {A}'s name and then nobody said anything. We follow them at first light, if the wall "
     "holds that long."),
    # ---- W (15): 7 relation rows, 8 blank ----
    ("W", "sib", "TWO LONG AND ONE SHORT",
     "Right as the firing eased at the stadium wall a Scar whistle went up from the tree line toward {map}, two long "
     "and one short, and a second answered it from farther off. {B} knew that call. It means they have what they "
     "came for. {B} counted the squad twice at the sally port and the count came up one short. It was {B_his} "
     "{A_rel} {A}. The dogs started to whine. Isaac is calling it a raid. I'm calling it a snatch, and I want that "
     "in the log. We'll know more by noon. Until then it's a good sign, and I'm calling it one."),
    ("W", "par", "THE ROLL HAD A BLANK",
     "Sergeant read the casualty log out at the gate tonight. Nine names, each with a line beside it: dead, wounded, "
     "or in camp. {A} wasn't in any of the three, just a blank. {B} had already walked the stretcher rows and the "
     "dog run before the reading, so {B_he} knew what was coming. The Scars broke off toward {map} at the end of the "
     "fight, and one of the handlers said, carefully, that they sometimes take people with them. Nobody wanted to be "
     "the one to say it twice. {A} goes down as unaccounted for, which is true and which I can stand behind. If the "
     "Scars really do take people, then {A} may be alive, and that's harder on {B} than the other thing. I'd want to "
     "know either way."),
    ("W", "chi", "THE RIFLE IN THE CULVERT",
     "A patrol dog found {A}'s rifle in the culvert below the east gate, the bolt still dry, so it hadn't lain there "
     "long, and the handler carried it up to the lights in both hands. {B} took it and checked the chamber without "
     "thinking, the way {A} always did. Spent. Behind it the mud was scored with a long drag toward {map} that the "
     "floodlights didn't quite reach. {A} fired everything, and that's not nothing. I'd call that fighting."),
    ("W", "love", "RADIO CHECK, NO ANSWER",
     "{B} sat in the radio shack through the grey hours with the headset on one ear, giving the call sign over and "
     "over. All night the squelch gave back nothing, and once, thin and very far off toward {map}, somebody "
     "whistling. The Scars hit the stadium wall at dusk and went back the way they came, and {A} isn't on the list "
     "of the dead or on the cots. The duty officer finally pulled the cable out. I understand why. I'm still angry "
     "about it."),
    ("W", "fri", "TWO SETS OF TAGS",
     "{B} wore two sets of dog tags this morning, {B_his} own and {A}'s, taken from the locker where {A} kept a "
     "spare set for exactly this. The Scars came over the wall at dusk and went back to {map} at midnight, and {A}'s "
     "name isn't on any list the medics keep. Isaac's second sat {B} down by the generator and said what everybody "
     "knows: the Scars drag prisoners off to hang them. Then came the order, nobody goes out tonight. I agree with "
     "the order. I wish to hell I didn't."),
    ("W", "sib", "THE ROPE BURN IN THE SOD",
     "{B} saw it by the generator light, a long smooth scar in the sod behind the east barracks, like something "
     "heavy had been hauled along on a rope. It ended at the fence and started again outside the wire, heading for "
     "{map}. A Scar arrow lay snapped across the first stretch. {B} found {A_item} there, {A}'s, and sat down on the "
     "ground with it, and the dog sat down next to {B_him}. The Scars came in over the east fence tonight and took "
     "{A} out through it. Isaac has been told. That fence needs a second line of wire, and I've been asking since "
     "the summer."),
    ("W", "par", "HAMMER MARKS ON THE GATE",
     "The Scars hit the gate with hammers and the iron still rings a little when the wind gets in it. {B} ran a hand "
     "over the dents and found a clump of {A}'s hair caught on a bent hinge. The squad says {A} held the gap until "
     "it was gone, and after that nobody saw. The raiders fell back into {map} with something between them. {B} took "
     "first watch before anyone could order it. I wasn't going to."),
    ("W", "chi", "WREN CAME BACK",
     "Wren, the old tracker dog, ran out through the broken gate after the Scars and was gone two hours. Wren came "
     "back at dawn alone, lame in one foot, with {A}'s glove between the teeth. The handler let {B} hold it. The "
     "scent trail, the handler says, leads toward {map} and stops at the edge of a stream. {B} slept an hour in the "
     "kennel with Wren's head on {B_his} knee. Good dog. I'm putting extra rations in the kennel book, and the QM "
     "can take it up with me."),
    ("W", "", "NO LETTER BESIDE {A}",
     "Every name on the roster had a letter by dawn: K for killed, W for wounded, S for sound. {A}'s square is still "
     "empty. The captain won't write M for missing until the log is sure, and that's fair, but {B} stood over that "
     "blank all through the burial detail. The Scars ran for {map} at first light and any of them could have {A} on "
     "a rope. My vote is write the M. It's a worse letter than S, but at least it's a letter. We'll know more by "
     "Thursday. Until then {B} sits by the roster, and I'm not going to move {B}."),
    ("W", "", "A SPENT SHELL ON THE PARAPET",
     "{B} climbed the parapet before sunrise and found a single brass shell under the sandbags, still bright, with a "
     "thumbnail scratch on it, {A}'s mark on every round {A_he} loaded. Past the sandbags the grass was flattened "
     "down the slope toward {map}. Nothing else on the hill, living or dead. {B} put the shell in {B_his} pocket and "
     "kept {B_his} hand on it."),
    ("W", "", "THE SPEAKER WENT QUIET",
     "The speaker on the north pole called for stragglers all night and went quiet around four. {B} went on "
     "whispering {A}'s name toward {map}. A handler told {B} the Scars pulled back too neatly, like it was ordered, "
     "and that prisoners mean ropes."),
    ("W", "", "THE ARROW IN THE BUNK POST",
     "An arrow stood in the post of {A}'s bunk, driven so deep the shaft had split. No blood on the blanket, only a "
     "smear on the sill where somebody went out the window. Green fletching, the Scar kind. {B} worked it free, and "
     "on the tip was a scrap of {A}'s sleeve. The Scars went back across the field to {map}, and none of the "
     "sentries saw the window. Not one. Somebody was asleep or somebody's lying, and I'm going to find out which."),
    ("W", "", "THE FLOODLIGHTS DID NOT REACH",
     "The floodlights swept the dead ground in long slow arcs, and every arc stopped at the same ragged line of "
     "trees toward {map}. {B} stood at the sally port with a rifle, waiting for {A}, and was told, kindly, that one "
     "rifleman alone in the dark is how the Scars make more prisoners. I'm the one who said it. I'd say it again. It "
     "doesn't feel any better. {B} watched the beam go over the trees again, and again."),
    ("W", "", "THE FIELD PHONE RANG",
     "The field phone in the kennel block rang just after midnight and every head came up. A patrol at the rail yard "
     "had seen a column on the road to {map}, bound people walking between hooded ones. They couldn't make out faces "
     "or say whether {A} was one of them. {B} held the receiver a long time after the line went dead, then rang back "
     "and asked for the patrol's route twice. Isaac's been told, and I'd bet my boots he does nothing until light. "
     "I'd love to be wrong. Somebody should be on that road already."),
    ("W", "", "THE CORPORAL'S ORDER",
     "The corporal stood in the sally port and said nobody goes out tonight. {B} said {A}'s name to the corporal's "
     "face and got it said back. The Scars melted into {map} with prisoners, and they hang what they take. {B} went "
     "and sat with the dogs."),
    # ---- S (15): 8 relation rows, 7 blank ----
    ("S", "sib", "THREE SHORT WHISTLES",
     "{B} stood on the platform above the gate and whistled the three short notes the faithful use to ask where are "
     "you, and then again, and then once more. Out in the trees toward {map} a dog barked, and then didn't. The "
     "Wolves had come with their dogs and gone back the same way, and the Elders counted every body at the wall "
     "twice. {A} was not among them. So {A} is out there, and {B} is up here, and we whistle again at first light. "
     "I'll stand beside {B} for it."),
    ("S", "sib", "THE WOLF DOG'S TRACKS",
     "{B} read the ground the way the Elders teach: the heavy tread of a Wolf boot, the clawed marks of dogs, and "
     "between them, small and light and unsteady, the bare heel of {A}. They all led off together toward {map} "
     "through the reeds. The bow-priest held {B} by the shoulders and said the Prophet had not taught us to follow "
     "into a Wolf's mouth. {B} nodded. I don't believe {B} agrees. I don't agree either."),
    ("S", "par", "A HAMMER LEFT IN THE YARD",
     "The hammer lay in the yard with its handle bound in {A}'s red cord, the head clean. The Wolves burst in "
     "through the north palisade and ran again toward {map} before the bells were done ringing. {B} lifted the "
     "hammer and found it too heavy for steady hands. Nobody saw {A} fall. Nobody saw {A} go. I keep wanting there "
     "to be a difference between those two, and maybe there is."),
    ("S", "chi", "A SCARF IN THE THORNS",
     "{B} saw the cloth first, caught in a bramble below the cliff path: blue wool with a darn in one corner, {A}'s "
     "scarf. No blood on it. The Wolves fell back through the brambles toward {map} with their dogs, and one of the "
     "older faithful told {B}, gently, that the Wolves keep their prisoners for a reason. {B} didn't know what that "
     "meant, only that it wasn't a dead word. I don't know what it means either, but I won't tell {B} to stop "
     "hoping. If the Wolves are keeping prisoners there's a chance, and I'm holding on to that until somebody takes "
     "it off me."),
    ("S", "love", "THE LANTERN AT THE SEA GATE",
     "{B} hung a lantern on the sea gate and sat under it with a bow across {B_his} knees, watching the road to "
     "{map}. The sentries say the Wolves came in trucks, shouting through a horn, and left the same way with their "
     "dogs trailing. {A} was seen at the wall and then not. At dawn the Elder asked for the bow and {B} gave it up "
     "one finger at a time. We keep the lantern lit tonight. I pray {A} sees it."),
    ("S", "love", "A TALKING-BOX IN THE REEDS",
     "In the hush after the burying someone heard a hiss out in the reeds and a voice reading numbers. It was a Wolf "
     "radio, dropped or left behind, still going, and the faithful stood round it as round a snake. {B} picked it up "
     "before anyone could stop {B_him} and heard the voice say, once, {A}'s name, then \"{map}\", then nothing. {B} "
     "sat with the thing in {B_his} lap until it went quiet for good. The Elders want it smashed. I've asked them to "
     "wait. It spoke {A}'s name, and that's all we have."),
    ("S", "fri", "AN EMPTY PLACE AT THE LITANY",
     "At the evening litany each of the faithful calls out the name of the one beside them, and when it came to {B} "
     "there was nobody beside. {A} stood there all those years. The Wolves cut through the south palisade at dusk "
     "and went back toward {map} with their dogs, and {B} said {A}'s name into the silence, and the Elder didn't "
     "tell {B} to stop. I was two places down and I said it with {B}. Then others did."),
    ("S", "fri", "THE SCRAP AND THE BOW",
     "Under a splintered rail {B} found a scrap of grey patch cloth, the kind Wolves sew on their shoulders, and "
     "next to it {A}'s bow, still strung, one arrow gone. The Wolves ran into {map} at the end, and not one of the "
     "faithful was counted among the dead by the rail. {B} walked the whole wall twice with the bow, and at the "
     "second turning heard a whistle from the trees, one long note, answered by no one. Whoever whistled, I hope it "
     "was {A}. If it was a Wolf, I hope it was careless."),
    ("S", "", "SALT ON THE STEPS",
     "In the morning the faithful sprinkled salt along the gate as they do when a body is carried out, and {B} stood "
     "watching, because there was no body to carry. {A} wasn't in the row, or the huts, or the boats. The Wolves "
     "left in a column toward {map} while the bells were still tolling. An Elder laid a hand on {B}'s head and {B} "
     "said {A}'s name, not the prayer. I think Her Light heard it anyway."),
    ("S", "", "A HORN IN THE REEDS",
     "Before light a horn sounded in the reeds toward {map}, flat and harsh, not one of ours. The Wolves calling "
     "their own back. {B} listened for {A}'s whistle answering, and none came. The Elder said sleep. {B} sat on the "
     "step with the lamp unlit."),
    ("S", "", "THREE LOOPS IN THE NET",
     "The fish net still hung in the yard where it was mended yesterday, and in the middle somebody had tied a knot "
     "that isn't a fisher's knot: three loops, the sign the faithful use for I am taken. The Wolves came over the "
     "water at dusk and went back toward {map} with their dogs. {B} untied nothing. Whoever tied it, {A} I think, "
     "did it in a hurry and under a hand. I've told the children to leave the net alone. The Elders need to see it."),
    ("S", "", "THE ELDERS SAID NO",
     "{B} asked leave to follow the Wolves who took {A} toward {map}, and the Elders said no, as {B} knew they "
     "would. The faithful don't go out into a Wolf's dark. {B} nodded and sat by the gate with the bow, and when the "
     "watch changed nobody asked what {B} was doing there. The night was long and the whistles stayed silent. The "
     "Elders are right. I've told {B} so, and I'll sit with {B} tomorrow night."),
    ("S", "", "A WHISTLE ON A WET CORD",
     "{A}'s whistle lay by the trampled gate on its wet cord, the bone mouthpiece split. {B} picked it up and blew "
     "it once, and the note came out cracked and thin across the cleared ground toward {map}. A very long way off a "
     "whistle answered, or something shaped like one. Then only wind. The Elder took the cord from {B}'s hand and "
     "tied it round {B_his} wrist, and {B} hasn't taken it off. I hope it was {A} out there. I hope it with my whole "
     "heart, and I'm afraid it was a Wolf's trick."),
    ("S", "", "WOLF DOGS AT THE TREE LINE",
     "The dogs barked at the tree line toward {map} until after midnight, and then they went quiet, and the quiet "
     "was worse. {B} listened from the roof of the great hut with a hammer in one fist. The Wolves hit the south "
     "side at dusk and withdrew with a catch of their own. {A} isn't in the row of the dead, and the Elders haven't "
     "yet decided what that means. Neither have I. I'd like to say I have faith. I have a headache."),
    ("S", "", "THE TIDE TAKES THE TRACKS",
     "At low water {B} found the prints leading down the beach from the broken gate: the flat soles of Wolf boots, "
     "and among them the narrow bare track of {A}'s feet, close together, as though the owner was being walked. The "
     "sea had already started taking them. {B} knelt and drew a line in the wet sand toward {map} so the sea "
     "couldn't have them all. I watched {B} do it and didn't stop {B_him}."),
    # ---- "*" : five more with a bond ----
    ("*", "par", "{A}'S BEDROLL ON THE WALL",
     "{B} took {A}'s bedroll up on the wall walk to use as a pillow and sat there with the road to {map} in front of "
     "{B_him}. The {enemy} came over the yard at dusk and went back out at dark, and when it was over {A} was simply "
     "not anywhere. All {B} found was {A_item} in the trampled garden. Two of the watch came at midnight to take the "
     "walk and {B} wouldn't shift, so they left. Fine by me. {B} can have the wall tonight."),
    ("*", "chi", "{A} WALKED OUT ON FOOT",
     "Rain left the ground soft enough to read. {B} read it on {B_his} knees at sunrise: a dozen boots heading for "
     "{map}, and one narrow track, {A}'s, that stumbled and was picked up again. {A_item} lay in the mud where it "
     "began. {B} put it in {B_his} coat."),
    ("*", "love", "A LAMP LEFT BURNING",
     "The lamp was still burning in the storeroom window, and {A} has a habit of leaving one on to say {A_he} {A_is} "
     "coming back. {B} went in and found the lamp, a heel of bread, and {A_item} on the shelf. Everything else was "
     "gone and the rear door hung open to the field. The {enemy} came this way and went back toward {map}. The shelf "
     "doesn't say whether {A} went with them or just ahead of them. I'm telling {B} it's the second until we know "
     "different. I'm not rubbing that line out. It stays up."),
    ("*", "fri", "SEVEN ANSWERS, ONE DIRECTION",
     "{B} went from fire to fire asking who saw {A} last and got seven different answers: at the well, at the gate, "
     "in the yard hauling kids to the cellar. The only thing they agreed on was the direction. {A} was seen running "
     "for the broken fence and the dark beyond it, toward {map}, with {A_item} swinging off one arm. {B} wrote all "
     "seven answers on the inside of a ration box. Seven people saw {A} and not one saw what happened next. That "
     "bothers me more than a clean \"nobody saw\". I'm sending two scouts along the fence at first light to find where "
     "{A} went through, and I've told {B} to sleep until they're back. {B} won't."),
    ("*", "", "THE CUP NOBODY WAS GIVEN",
     "After a bad night the cook pours a cup of the sour brew for every empty place, so the line at the pot was long "
     "today. {B} stood in it. When {B} got to the front the cook asked whose cup it was and {B} couldn't say, so "
     "{B_he} got nothing. I understand that. If {B} says {A}'s name for a cup, then {A} is one of the empty places, "
     "and nobody knows that yet. The raiders from {map} were still a smudge of smoke on the road at noon. {A} is out "
     "there somewhere or {A_he} {A_is} not, and I won't guess which. Everyone else on the list got a cup or a "
     "funeral. {A} got neither, and it's making the camp edgy."),
]
