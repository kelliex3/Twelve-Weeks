"""Death pools for the clan journal (lore v2): the day someone does not come back, the search, what is found, what is done
with the body, the camp attacked, bites hidden and ended, sickness, hunger, the old and the young, and deaths nobody was bound
to. A is always the dead, B the one bound to A, C a third camp member. Rows are (scope, req, HEADLINE, body); placeholders
are listed in re/clan-lore-1208/SPEC.md. Every row is a small scene: hands, one sharp detail, and the bond between A and B."""

POOLS = {}

POOLS["gone.missing"] = [
    # ---- par: A is B's parent
    ("*", "par Anokid", "THE SECOND BOWL STAYED FULL",
     "{B} set out two bowls at dark, the way {B_he} did every raid night, and ate from one. By the time the lamp guttered the "
     "other had a skin on it. {B_He} told the cook that {B_his} {A_rel} {A} was holed up somewhere on {map} waiting out a patrol, "
     "and the cook nodded the way people nod at a lie they would like to share."),
    ("*", "par Anokid", "COUNTING THE GAPS ON THE ROAD",
     "{B} stood at the gate until the watch said to go inside, and then stood a little further back. {B_He} counted the seconds "
     "between the barks that carried from the road to {map}, because {A} had taught {B_him} that the gaps tell you what is out "
     "there. The gaps were long. {B} kept counting anyway."),
    ("*", "par Anokid", "BOOTS NOT BY THE DOOR",
     "{B} woke at four because the other bunk was still made. {A}'s boots were not by the door. {B_He} put {B_his} "
     "coat on over nothing and went up to the wall to ask the watch who had seen the party from {map} come in, and "
     "the boy on duty could not look at {B_him}. \"They're still straggling,\" the boy said. Not all of them were."),
    ("*", "par Anokid", "TWO MEN AT THE GATE",
     "{B} wanted to go out after {B_his} {A_rel} in the dark, and two people had to hold {B_him} by the arms while {B_he} "
     "argued. {A} had walked out of worse than {map}, {B_he} said. {A} had walked out of {A_from} with a bad hip and no "
     "shoes. It was all true, and it was why nobody let go."),
    ("*", "par Anokid", "A HOOK LEFT EMPTY",
     "By dusk everything {A} took out in the morning came back, and everything {A} took was on a hook by the door: the "
     "canteen, the gloves, {A_item}. {B} hung {B_his} own things beside the empty hook and then, for no reason {B_he} could "
     "have given, wiped the dust off the nail."),
    # ---- chi: A is B's child (A is grown: Anokid)
    ("*", "chi Anokid", "A PARENT'S WATCH ON THE WALL",
     "{B} had done this once before, when {A} was ten and went missing for a night in the stacks at {A_from}. It had ended with "
     "a switch and a hug. {B} climbed the wall at {camp} with the same switch in {B_his} head and watched the road to {map} "
     "until the sky went grey, rehearsing the shouting {B_he} intended to do."),
    ("*", "chi Anokid", "THE CHAIR WITH THE SHORT LEG",
     "At the evening meal {B} kept looking at the chair {A} always took, the one with the short leg that {A} had never fixed "
     "because the wobble helped {A_him} stay awake. Somebody pushed a bowl across to it out of habit and then pulled it back. "
     "{B} said nothing, finished {B_his} food, and did not leave the table until it was cleared."),
    ("*", "chi Anokid", "RADIO LIGHT ON THE BUNK",
     "{B} sat on the edge of {A}'s bunk and went through the blanket roll the way {B_he} had once gone through "
     "{A_his} school pockets, looking for proof of mischief. Nothing but spare socks, {A_item}, a drawing of the "
     "gate. Tonight the raiders from {map} would be in by midnight, {B_he} told the wall. {B} did not look up when "
     "the door opened for the others."),
    ("*", "chi Anokid", "SOUP GOING COLD ON THE SILL",
     "{B} had made {A}'s favourite, a thin thing with the last of the onions, and put it on the sill to keep warm. It stopped "
     "being warm. The raiders came back from {map} without {A}, and a woman put a hand on {B}'s shoulder, and {B} said "
     "\"I'll keep it a bit longer,\" and carried the pot back inside."),
    ("*", "chi Anokid", "WHAT WAS CARRIED IN LIKE THAT",
     "The scout who came in last from {map} had {A_item} in both hands, and it was {A}'s. {B} saw it from across the yard and knew "
     "what a person carries in like that, held out in front, like something that might wake. \"Found it by the wall "
     "at {map},\" the scout said. \"That's all, {B}. That's all there was.\""),
    # ---- sib
    ("*", "sib Anokid", "THE SECOND SPOON",
     "They had shared one spoon since {A_from}, and it hung from a cord around {A_his} neck, so tonight {B} ate with "
     "{B_his} fingers. {B} sat by the gate and talked to the empty place at {B_his} side about the raid, as though "
     "{A} were just late. The watch let {B_him} talk."),
    ("*", "sib Anokid", "AN ARGUMENT WITH NOBODY",
     "{B} and {A} had fought that morning over a boot, a stupid fight, {B_he} had said something about {B_his} "
     "{A_rel}'s laziness and {A} had said something back. When the party from {map} came in light by one, {B} was "
     "already composing the apology, line by line, word by word, the way you do with someone who must still be there "
     "to hear it."),
    ("*", "sib Anokid", "LOOKING FOR A RED SCARF",
     "{B} worked down the line of the returning raiders at the gate, lifting hoods, looking for {A}'s red scarf. {B_He} "
     "lifted every hood twice. The last man in, a big quiet farmhand, took {B}'s wrist and said, \"Not on {map}, {B}. "
     "We would have seen the red.\" {B} nodded and went to ask the next patrol anyway."),
    ("*", "sib Anokid", "THE SNORING BUNK",
     "It was the quiet that kept {B} awake. For years {A} had snored across the room like a saw through a wet plank, and "
     "{B} had thrown things at {B_his} {A_rel} about it. Tonight there was nothing to throw at. {B} lay with a boot in "
     "{B_his} hand, listening to the place where the noise should be."),
    ("*", "sib Anokid", "A MAP DRAWN ON A WALL",
     "{B} chalked {map} on the stable wall from memory, the road in, the buildings, the one dark corner {A} said {A_he} {A_was} "
     "going to check, and by morning half the camp had stood and looked at it without speaking. Someone left a canteen "
     "beside it. Someone else rubbed out a line of the road and drew it again, closer."),
    # ---- love
    ("*", "love Anokid", "THE LAMP LEFT TURNED UP",
     "{B} kept the lamp burning past curfew, turned high in the window where a person coming over the field from {map} could "
     "see it. The watch let it be. {A} {A_is} late, {B} told whoever passed, the way {B_he} had told the empty room an "
     "hour ago, the way {B_he} would tell it again at dawn."),
    ("*", "love Anokid", "STILL WARM ON THE SIDE OF THE BED",
     "{B} lay on {B_his} own half of the bunk with {B_his} back to the wall, so that the other half stayed ready. Around "
     "three {B_he} reached over and touched the blanket. Cold. {B_He} thought about {A_item}, about the way {A} hummed when "
     "{A_he} cleaned it, and did not sleep at all."),
    ("*", "love Anokid", "RAIDERS WITH THEIR EYES DOWN",
     "The party from {map} came through the gate in a clump, and not one of them would meet {B}'s eyes, which was "
     "how {B} knew before anyone spoke. {B} counted heads anyway, twice, aloud, looking for {A}'s face, while the "
     "woman beside {B_him} said \"Wait, wait,\" like a person talking to a horse. Then {B} stopped counting."),
    ("*", "love Anokid", "THE RING IN THE POCKET",
     "{B} had been turning a bent nail ring in {B_his} pocket all day, meaning to give it to {B_his} {A_rel} "
     "tonight, after the raid on {map}, in the quiet. The raiders came in at dusk. The nail was warm from {B}'s hand "
     "when someone told {B_him} {A} was not with them. {B} closed {B_his} fist around it and asked which road they "
     "had lost {A_him} on."),
    ("*", "love Anokid", "A WHISTLE FROM THE WRONG SIDE",
     "Near midnight {B} heard a whistle from the east fence, near enough to {A}'s, and was over the wire before the "
     "watch could stop {B_him}. It was a scavenger's kid, calling a dog. {B} sat down in the mud, not hurt, only "
     "emptied, and the boy with the dog stood there with the leash in hand saying sorry, over and over, until {B} "
     "had to send the boy home."),
    # ---- fri
    ("*", "fri Anokid", "THE BET ON THE WALL",
     "They had a bet, {B} and {A}: whoever came back from {map} last bought the other the first cup of whatever the "
     "kitchen had. {B} sat on the wall steps at dusk with two cups and watched the road, and the second cup went cold "
     "in {B_his} hand, and {B} grew angry at {B_his} {A_rel} for losing the bet by so long."),
    ("*", "fri Anokid", "THE CARD GAME THAT STOPPED",
     "The card game in the mess went on without {A}, because it was always going to, but {B} kept dealing a hand to the "
     "empty seat and nobody asked why. Four of spades, ace of hearts. When the last raider from {map} stumbled in {B} "
     "swept the cards together so fast the deck cracked."),
    ("*", "fri Anokid", "SEARCHING THE WRONG BAGS",
     "{B} went through the returned packs from {map} one by one, as if {A} might be rolled up in a bedroll. {B_He} found "
     "a stranger's lighter, three cans, a pair of kid-sized gloves. The woman who owned the last pack said, quietly, "
     "\"{B}, {A} was not near us.\" {B_He} put the pack back and did not say sorry."),
    ("*", "fri Anokid", "A JOKE LEFT UNFINISHED",
     "{A} had been halfway through a joke at the gate that morning, a long one about a horse and a priest, and {B} had "
     "cut {A_him} off to go and check straps. Now {B} stood at the same gate repeating the first half to the dark, hoping "
     "the end would be supplied. It never is. The raiders from {map} came in without it."),
    ("*", "fri Anokid", "THE LONG WAY ROUND TO THE WALL",
     "{B} took the long way round the yard so as to pass {A}'s bunk, and the long way back so as to pass it again. "
     "The party from {map} was over three hours late. A friend does not pace, {B_he} told the dog in the doorway, "
     "and went on pacing, and the dog, which knew better, stayed where it was."),
    # ---- any relation
    ("*", "Anokid", "THE LAST ONE THROUGH THE GATE",
     "The gate was dropped at dusk with one name still unaccounted for. {B} was in the crowd that stayed to see it shut, "
     "and when the bar fell {B} flinched as if it had been dropped on {B_him}. Nobody said {A}'s name aloud. They all "
     "knew whose bunk the blanket in the corner belonged to."),
    ("*", "Anokid", "WHAT THE DOGS WOULD NOT DO",
     "The camp dogs would not settle. They stood at the gate with their noses to the crack, not whining, only waiting, and "
     "{B} sat with them because it was easier than sitting with people. {A} fed them from {A_his} own bowl when {A_he} "
     "thought no one looked. Near dawn one of them lay down against {B}'s boot."),
    ("*", "Anokid", "A RADIO THAT ONLY HISSED",
     "{B} took the radio up to the roof and turned it to every band, calling {A} by name. Nothing from {map}, only "
     "hiss, and once what might have been a woman's voice reading numbers, and once what might have been a whistle. "
     "{B} held it to {B_his} ear until the battery gave out, and then held it there longer."),
    ("*", "Anokid", "BREAKFAST FOR ONE FEWER",
     "The cook counted bowls out loud at dawn, as on every other day, and stopped at one short. \"Leave it,\" {B} "
     "said, though nobody had asked. \"{A}'ll want it cold.\" The cook put the bowl on the shelf and turned it so the "
     "chip faced the wall, and nobody ate from it for a long time."),
    ("*", "Anokid", "PACKING THE BAG FOR ANOTHER DAY",
     "{B} packed a bag at first light to go and find {A}: water, a roll of bandage, {B_his} knife, a heel of bread "
     "for the walk. Then {B} stood by the gate with the strap in {B_his} fist while the others explained, kindly, "
     "what {map} looked like in the morning. {B} did not unpack. {B} only put the bag down by the door where it "
     "could be found."),
]

POOLS["gone.walkout"] = [
    ("*", "Anokid", "THE BUNK WAS MADE",
     "{B} woke to a bunk made tight as a drum, corners tucked, and {A_item} laid square on the pillow with the strap "
     "wound round it twice. Nobody in {camp} makes a bed like that unless they mean to be remembered for it. The "
     "watch had seen {A} go out through the cut in the south fence at about three, walking steady, not looking back."),
    ("*", "sib Anokid", "TOO MANY MOUTHS",
     "On the shelf above {A}'s bunk {B} found {A_his} ration cards, all of them, tied with a bootlace, and a note in "
     "bad block capitals: THERE ARE TOO MANY MOUTHS IN THIS ROOM. {B} ran the length of the south fence in {B_his} "
     "socks. Frost on the road, a single line of prints going west, and then the wind took the rest."),
    ("*", "par Anokid", "A COAT LEFT ON THE CHILD",
     "{A} had put {A_his} own coat over {B} as {B_he} slept, tucked in at the chin, and gone out in the cold in a shirt. "
     "{B} found it at dawn and smelled it before understanding. On the sill was half a loaf and a note that said only "
     "\"Eat.\" The coat was still warm in the middle."),
    ("*", "love Anokid", "A RING OF KEYS ON THE TABLE",
     "{A} left every key {A_he} owned in a heap on the table, the storeroom, the armoury cage, the little brass one "
     "for the box under the bunk. {B} understood from the pile that {A_he} {A_was} not coming back to a job. {A_He} had "
     "walked out of {camp} carrying nothing, not even {A_item}, and {B} slept with the keys in {B_his} fist."),
    ("*", "fri Anokid", "THE TALK THEY NEVER HAD",
     "{A} had wanted to talk the night before, and {B} had said tomorrow, tired from the wall. In the morning there "
     "was only the blanket, folded, and under it the carved bird {A} had been whittling for days. {B} turned it over "
     "and found a name cut into the base. It was {B}'s."),
    ("*", "Anokid", "WHAT THE GUILT LEFT",
     "{A} had not spoken since the raid at {map}, since the thing that had gone wrong at the door, and nobody had "
     "been cruel but nobody had needed to be. {B} found the bunk empty, the water ration untouched, the mess "
     "knife missing. A trail of crushed grass went toward the old road, steady, as if someone had made up {A_his} mind."),
    ("W", "Anokid", "A RIFLE RETURNED TO THE RACK",
     "The rifle was on the rack, cleaned, bolt oiled, two spare magazines laid beside it like a payment. {A} had "
     "signed the log in the armoury at 02:10 in tidy, level handwriting, as for any patrol, and under 'destination' "
     "had written only 'out'. {B} read the line three times. The dogs were not whining, so {A} had gone quiet."),
    ("S", "Anokid", "A BOW HUNG ON THE PEG",
     "{A} had left the bow on its peg, the string slackened the way the Elders teach, and the whistle laid beside it "
     "on its cord. A person does not abandon a whistle unless they intend never to answer one. {B} knelt by the "
     "empty place and found the prayer cord untied. Outside, the ground fog took the footprints."),
    ("*", "sib Anokid", "THE LONG WALK BACK TO THE HOUSE",
     "{A} had been talking for weeks about the house in {A_from}, the porch swing, the dead apple tree, and {B} had "
     "stopped listening. At first light the bunk was bare and a single apple core sat on the sill, brown at the "
     "edges. {B} wanted to hate {B_his} {A_rel} for the choice and could not, quite. {B} wanted to follow."),
    ("*", "chi Anokid", "THROUGH THE WIRE IN THE DARK",
     "{B} heard it only as a sound at the edge of sleep, a boot on wire, a breath. By morning {A} was gone and so was "
     "the pack that {B} had packed for the winter, the good one. {B} stood in the empty space between the stove and "
     "the wall with {B_his} hands open, a person who had been left for being too careful."),
    ("*", "Anokid", "THREE FEET OF ROPE",
     "{A} had been seen at midnight mending a length of rope by the east fence, fussy, unhurried, whistling nothing. "
     "In the morning the rope was knotted to the post and trailed over the top into the dark. {B} climbed the fence "
     "to look, and found boot prints and a dropped glove, and followed them until the trees closed in."),
    ("*", "fri Anokid", "EVERY SPOON COUNTED",
     "The cook found it first: {A} had counted the camp's spoons, bowls and blankets into neat piles and written the "
     "total on a rag. Then {A} had gone. {B} read the rag by lamplight and understood that {A_he} had meant it as "
     "an apology. A very {A_his}-kind of apology, tidy and complete and no use to anyone."),
    ("*", "love Anokid", "THE BOWL FED TO THE DOG",
     "{A} had fed the whole of {B}'s bowl to the camp dog, and {B} had laughed. That was the night before. At dawn the "
     "second bunk had a single line scratched into the wood slat above it: TAKE MY SHARE. {B} found {B_himself} "
     "counting how many days a person could walk on nothing, and stopped, and cried into {B_his} sleeve."),
    ("*", "Anokid", "THE HOUR BEFORE THE WATCH CHANGED",
     "It happened in the hour between watches, the one hour in the night nobody keeps. {A} went through it like a "
     "needle through cloth: past the dog run, past the sleepers, out. {B} found the gate latch unlatched and the "
     "frost on the step disturbed by one set of heels and nothing else."),
    ("*", "sib Anokid", "THE NOTE IN THE LEFT BOOT",
     "The note was in {A}'s left boot, which {A} had never been fool enough to leave behind. It said that someone "
     "was out there who needed {A_him} more than {camp} did, and not to follow. {B} read it, folded it and followed "
     "anyway, as far as the gate, where {B_he} sat, boot in lap, until the watch changed."),
    ("*", "par Anokid", "THE LULLABY WITHOUT ITS ENDING",
     "{B} could not remember the last verse of the song {A} used to sing, and the morning {A} was gone {B} woke "
     "humming the first four lines and stopping, again and again, on the same note. A rag doll lay across the "
     "pillow where {A_item} used to rest. {B} carried it everywhere, that first day, like an unsaid word."),
    ("*", "fri Anokid", "WHERE THE PATH WENT TO WATER",
     "{B} found {A}'s trail down to the flooded street, and then nothing: boot prints at the lip of the water and a "
     "line of ripples. A rowboat was gone from the bank. People who vanish by boat stay vanished, the dockhand said. "
     "{B} nodded, and kept standing there until the sun had burned the mist off the water."),
    ("W", "Anokid", "KIA CROSSED OUT, AWOL WRITTEN IN",
     "The roster at the FOB had {A} marked 'KIA' in someone's careful hand, as a joke, the week the rations were "
     "cut. The morning {A} was gone {B} found the roster pinned to the bunk with a knife, the letters crossed out, "
     "'KIA' rewritten as 'AWOL' in {A_his} own writing. It looked like someone trying to get the facts right."),
    ("S", "Anokid", "THE PROPHET'S SONG, HALF SUNG",
     "{A} had sat through the evening prayer without singing, lips shut, staring at nothing, and the Elders had "
     "pretended not to see. By morning the blanket had a half-sung hymn pinned to it, copied out in charcoal on bark. "
     "{B} read the first lines aloud to the empty bunk and found {B_his} own voice cracking on the third."),
    ("*", "Anokid", "THE BROKEN SPOKE OF THE WHEEL",
     "{A} had spent the evening fixing the cart wheel, the stubborn one, and {B} had gone to bed thinking nothing of "
     "it. In the morning the cart stood ready and the harness hung on the wall, oiled. Every job {A} had left "
     "half-done was done. {B} went through the camp finding them, one after another, like a trail of crumbs."),
]

POOLS["gone.search"] = [
    ("*", "Anokid Bnokid", "THE BOOT UNDER THE STAIRS",
     "{B} went back to {map0} alone at first light, to {site0}, where the last runner had seen {A} step in. Under the "
     "stairs lay one boot, the left, laces still done up, and a smear on the second tread that was not mud. {B} "
     "stood a long while with the boot in {B_his} hands before {B_he} could make {B_himself} look at the floor above."),
    ("*", "Anokid Bnokid", "A CASING IN THE GUTTER",
     "At {site0} {B} found a brass casing in the gutter, still bright, and another a little way on, and a third by "
     "the wall. Somebody had fought backwards down this street, and {B} wanted it to be {A}. {B} followed the "
     "casings as if they were a rosary until they stopped, and the street stopped, and {B} was alone with the "
     "silence."),
    ("*", "Anokid Bnokid", "BLOOD ON A RAILING",
     "On the railing outside {site0} there was a handprint in blood, dry now, the fingers spread. {B} put {B_his} own "
     "hand over it, and the print was larger. So not {A}. {B} did not know whether to feel relief or to grieve a "
     "stranger, and so did both, standing in the cold at {map0}."),
    ("*", "Anokid Bnokid", "THE SMELL OF THE SECOND FLOOR",
     "{B} smelled the second floor of {site0} before reaching the landing, the sweet-sour rot, the damp. There was "
     "a blanket there, a half-eaten tin, {A_item} lying on its side. {B} picked up {A_item}, found it empty, "
     "and began to look in the corners, hurriedly, as for a lost kid."),
    ("*", "Anokid Bnokid", "SCRATCHES ON THE DOOR",
     "The door of {site0} had been barricaded from the inside with a dresser and scratched, high and low, with "
     "something metal. {B} pulled the dresser aside with a groan of bad hinges and found the room empty. On the "
     "back of the door, in {A}'s writing, someone had scratched a single line: GOING UP."),
    ("*", "sib Anokid Bnokid", "A CALL-SIGN UP THE STAIRWELL",
     "{B} called {A}'s name up the stairwell of {site0}, softly at first, then not. Nothing answered but the building. "
     "{B} climbed the flights one by one, hatchet in hand, whispering the old childhood call-sign the two of them "
     "had used in {A_from}, a pair of clicks, a hum. On the fifth landing something clicked back, and it was not {A}."),
    ("*", "par Anokid Bnokid", "THE CANDLE BURNED TO THE FINGERS",
     "{B} searched {site0} with a stub of candle until it burned down to the fingers. {A}'s cap lay under a "
     "radiator, still bearing the dent of {A_his} head. {B} sat on the cracked floor in the dark with it in {B_his} "
     "lap and did not light another. Somewhere below, water was dripping, like a clock."),
    ("*", "chi Anokid Bnokid", "THE PACK UNDER THE DESK",
     "{B} had not been to {map0} since the day {B_he} lost someone there, and now went back for {B_his} {A_rel}. At {site0} "
     "{B} found {A}'s pack under a desk, opened and rifled by someone with nothing to lose. {B_He} sat the pack "
     "upright and zipped it and did not cry, since there was nothing yet to cry for."),
    ("*", "love Anokid Bnokid", "THE SHIRT ON THE FENCE",
     "{A}'s shirt hung on the fence behind {site0}, torn along one side, the blue gone grey. {B} took it down "
     "and held it to {B_his} face, which was foolish, because it smelled of the street and nothing else. {B} put "
     "it inside {B_his} own coat against the skin and kept searching, long after the light had gone."),
    ("*", "fri Anokid Bnokid", "THE CLICK BEHIND THE WALL",
     "{B} stood very still in {site0}, for something behind the plaster had begun to click, slow and regular, "
     "like a thumbnail on a tin cup. Clickers do not speak, but {B} spoke to it anyway, quietly: \"{A}? {A}, is "
     "that you?\" The click stopped. {B} backed out with {B_his} heart going, and did not go in again."),
    ("W", "Anokid Bnokid", "A SCAR'S ARROW IN THE DOOR",
     "An arrow stood in the doorframe of {site0}, fletched with grey feathers, its shaft cut with a tally of "
     "notches. Scars. {B} pulled it free and counted the notches twice, thinking of {A} somewhere ahead of them, "
     "then wrapped it in {B_his} sleeve and went up the stairs quietly, because the Scars had been here, and where "
     "Scars had been, people were hung."),
    ("S", "Anokid Bnokid", "A WOLF SIGNAL ON THE WALL",
     "Someone had sprayed the WLF mark on the wall of {site0}, the wolf's head in red, fresh enough to smear. {B} "
     "touched the paint with one finger and it came away wet. The Wolves had been here, and recently, with {A} "
     "somewhere ahead of them. {B} whistled once, softly, the signal for danger, and went in with the hammer low."),
    ("*", "Anokid Bnokid", "MUD AND A SINGLE GLOVE",
     "The only thing {B} found at {site0} was a glove, left hand, caught on a nail, torn through the palm. It could "
     "be anyone's, or {A}'s. {B} turned it over and over, checking the stitching against what {B_he} remembered, and "
     "could not be sure, and so could not stop hoping, which was the worse of the two."),
    ("*", "Anokid Bnokid", "THE SPORE ROOM",
     "{B} stopped at the cellar door of {site0} because the air coming up the steps was sweet, and thick, and "
     "faintly gold in the lamp. Spores. {B} tied a wet cloth over {B_his} face and went down three steps, saw "
     "something furred on the far wall, and came back up. {B_He} would need a better mask to look further for {A}."),
    ("*", "Anokid Bnokid", "THREE DAYS OF LOOKING",
     "{B} had been out for three days at {map0}, sleeping in doorways, eating cold tins. By the third night "
     "{B} had searched {site0} twice and every street between it and the wall. Everything {B_he} found "
     "had a story and none of them was {A}'s. {B} came back to {camp} with blistered feet and a stranger's "
     "scarf, and slept for a day."),
    ("*", "Anokid Bnokid", "A WHISTLE IN THE ATTIC",
     "Somewhere above {B} in {site0} a bird was whistling, which was wrong, for birds had long since left "
     "{map0}. It was a whistle, thin and patient, repeating the same three notes {A} used to call the dogs. "
     "{B} followed it up through the rafters and found a kettle on a stove singing in the draught."),
    ("*", "par Anokid Bnokid", "THE CAMPFIRE ASHES",
     "At {site0} {B} found ashes, cold but recent, a ring of stones, and a half-burned stick with strips of "
     "{A}'s coat stuck to the bark. Someone had sat here, warmed {A_item} over the fire, and gone on. "
     "{B} followed the line of the stones out to the road, where the tracks overlapped and became too many."),
    ("*", "chi Anokid Bnokid", "THE BAD RAFT",
     "The trail led {B} through {site0} to the water's edge, and there it stopped. A raft of crates and rope had "
     "been dragged to the shore and pushed out and had lasted perhaps ten metres, to judge by the floating slats. "
     "{B} stood at the edge with {B_his} boots wet, calling {A}'s name across flat grey water."),
    ("*", "sib Anokid Bnokid", "A BOARD WITH TEETH MARKS",
     "{B} found a plank inside {site0} with bite marks in it, deep, bloodied, the wood chewed as if by a dog. Beside "
     "it lay two spent flares and a coil of wire. {A} had been here, had made a stand. The marks went round the "
     "room, and out. {B} followed with a lantern held low and a lump in {B_his} throat the size of a fist."),
    ("*", "love Anokid Bnokid", "THEIR SONG ON THE STAIRS",
     "In {site0}, as {B} climbed, {B} heard humming from the upper floor, a tune that only {A} and {B} "
     "knew. {B} stopped on the stairs, hand on the rail, afraid. It was a cracked music box in the "
     "rubble, a gust moving its spring. {B} wound it up and played it again, sitting on the step, "
     "till the spring ran out."),
    ("*", "fri Anokid Bnokid", "TWO PAIRS OF PRINTS",
     "Two pairs of boot prints in the dust of {site0}: one large, one small. {B} crouched over them with "
     "{B_his} palm flat. The smaller pair belonged to {A}, going in. The larger followed, closer than "
     "friends walk. The prints went in, and in the dust there was no mark of them coming out."),
    ("*", "Anokid Bnokid", "THE MAP AND THE MARK",
     "{A} had marked a route on the wall of {site0} in chalk, an X and a little arrow, the way scouts do. {B} "
     "followed the arrow two blocks and found another, then another, each one smaller, as though the chalk "
     "had been running out. The last mark was a lone dot on a doorstep in {map0}. The door was locked from inside."),
    ("*", "Anokid Bnokid", "WHAT THE DOGS KNEW",
     "{B} brought a camp dog along to {map0} to find {A}, a rangy brindle that could smell infection through a wall. "
     "At {site0} it stopped, hackles up, and sat down in the doorway and would not go in. {B} coaxed, pleaded, "
     "pulled. The dog only looked at {B_him} with one tilted ear. {B} left it there and went in alone."),
    ("*", "Anokid Bnokid", "A FROZEN COUNTER, A COLD PAN",
     "In {site0} a table had been set for one, a tin plate, a spoon, a bottle of water with the cap still on. "
     "Whoever sat there had been interrupted. {B} sat in the chair, looked at the door, and saw what "
     "{A} had last seen: a narrow slot of daylight, and a long way to run."),
]

POOLS["gone.found.inf"] = [
    ("*", "sib Anokid Bnokid", "THE JAW IN THE GARAGE",
     "{B} found {B_his} {A_rel} in {site0} on {map0}, at the back where the tool wall met the floor. {A}'s jaw had "
     "come away on one side and hung by the skin, and the hands were still closed around the wrench, white at the "
     "knuckle, as if {A} had meant to use it. {B} knelt in the oil and shut the jaw with both palms, gently, the way "
     "you close a book."),
    ("*", "sib Anokid Bnokid", "TWO CLICKERS FACING THE WALL",
     "The place was quiet when {B} arrived at {site0}. Two Clickers stood in the corner with their faces to the "
     "wall, rocking, and between them on the floor lay what was left of {A}, still wearing the jacket {B} had "
     "stitched. {B} waited an hour for them to drift off. Then {B_he} crawled in and took only {A_item}."),
    ("*", "par Anokid Bnokid", "THE LAST RUNNER ON THE LANDING",
     "{B} met a Runner on the stairs of {site0}, a skinny thing in a blue coat, its mouth still wet. {B} put "
     "the hatchet through its skull in one stroke and then saw the coat's collar, and the pin on it, and went "
     "down on the landing as if shot. The pin was {A}'s. The rest of {B_his} {A_rel} lay in the room above."),
    ("*", "chi Anokid Bnokid", "WHAT A STALKER LEAVES",
     "Stalkers eat slowly and hide what they have not finished. {B} found {A} on {map0} in the pantry of "
     "{site0}, behind sacks of flour, tucked away like a cache. {A_His} face was gone from the cheekbones "
     "down. {B} wrapped {B_his} {A_rel} in the flour sacks and sat down on the stairs and was sick, then went "
     "back and finished the wrapping."),
    ("*", "love Anokid Bnokid", "THE BED IN THE UPSTAIRS ROOM",
     "{B} found {A} in {site0} on a bed, laid out, arms crossed, as though someone had meant it kindly. The "
     "Clickers had come later and the bed was wrecked and the sheet stiff and brown. {B} pulled the sheet "
     "straight anyway. Then {B_he} lay down on the bed beside {B_his} {A_rel} for as long as it took to "
     "stop shaking."),
    ("*", "fri Anokid Bnokid", "TWENTY BLOCKS FROM HOME",
     "{A} had crawled twenty blocks. {B} followed the track of it through {map0}, a smear on the pavement "
     "every few metres, and found {A} in {site0} against a radiator with {A_his} legs gone to the knee. "
     "Clickers had been and left, finished with the quick part. {A_item} was clamped in {A_his} fingers "
     "so tightly that {B} had to break the grip."),
    ("*", "Anokid Bnokid", "SPORES IN THE STOREROOM",
     "{A} lay in the storeroom of {site0} with the shelves tipped over, and in the dark the cordyceps had "
     "already begun in {A_his} chest, a pale fur on the ribs. {B} did not touch {A_him}. {B} stood in the "
     "doorway holding a wet cloth to {B_his} mouth until the air made {B_him} dizzy, and then took one "
     "step back, and then another."),
    ("*", "Anokid Bnokid", "THE BLOATER'S WAKE",
     "A Bloater had come through the courtyard at {site0}, and {B} could read the whole fight in what it "
     "left: the railing torn out, a ring of burst pods, {A}'s pack, split. {A} had been thrown against "
     "the wall hard enough to leave a shape. {B} laid {B_his} palm against it, dry now, and then "
     "turned away to look for something to carry {B_his} {A_rel} in."),
    ("*", "sib Anokid Bnokid", "A CLOSET DOOR WITH FINGERNAILS IN IT",
     "{A} had got as far as the closet in {site0} and pulled the door behind {A_him}, and the Runners had "
     "found {A_him} anyway. There were marks on the inside of the door at about the height of a hand. "
     "{B} opened it slowly. {B_He} had heard those marks described, and {B_he} thought of the "
     "years {A} had shared a bunk with {B_him}, and did not look any longer than needed."),
    ("*", "par Anokid Bnokid", "BACK TO THE COOKER",
     "{B} found {A} in the kitchen of {site0}, back to the cooker, face to the door, a pipe in {A_his} "
     "hands. At {A_his} feet lay three infected, two of them clearly Clickers, the third still "
     "twitching. Whatever {A} had met after that had been too many. {B} wiped the pipe clean with "
     "{B_his} sleeve and took it home with {B_him}."),
    ("*", "Anokid Bnokid", "THE SHAMBLER IN THE ROOM",
     "{B} saw the Shambler first, standing in the open wall of {site0} like a swollen coat on a hook, "
     "and then the smear on the floor around its feet. {A_item} lay in the smear. {B} retreated out "
     "of the door with {B_his} hands up, though the Shambler had not moved, and waited for it to "
     "burst the next time the wind blew."),
    ("*", "chi Anokid Bnokid", "LISTENING FOR A STEP",
     "{A} sat propped against the wall of {site0}, head tilted as though listening for {B}'s step. "
     "The Runners had been quick; there was almost nothing on {A_him} that was not already "
     "closed. It was a mercy, if mercy was a word that applied to {map0}. {B} sat down beside {B_his} "
     "{A_rel} and told {A_him} the camp news, all of it, for an hour."),
    ("*", "love Anokid Bnokid", "THE WEDDING CAKE TIN",
     "{A} was lying in the back of {site0} beside an old cake tin, the lid off, a crumb of "
     "something sweet in the corner. {A} had been hungry, then, and had stopped to eat. {B} found "
     "the Clicker's tracks in the dust around the tin and the pattern of {A}'s boots going in "
     "wrong circles. {B} put the lid back on the tin and took it."),
    ("*", "fri Anokid Bnokid", "LAUGHING IN THE SPORE HAZE",
     "A thin gold haze hung in {site0}. {B} tied the cloth, went through the haze with {B_his} eyes "
     "streaming, and found {A} lying under a fallen shelf with {A_his} mask off and {A_his} mouth "
     "open. {A} had taken a lungful of spores. {B} held {B_his} breath, dragged the shelf aside, "
     "and carried {B_his} {A_rel} out by the armpits, running."),
    ("*", "Anokid Bnokid", "THE TRAIL OF TINS",
     "{A} had left a trail of tins across the floor of {site0}, thrown to draw the Clickers off, "
     "a clever, desperate trick. It had worked for about the length of a hall. {B} found "
     "{A} at the end of the trail where the tins stopped. The dust had settled. {B} picked "
     "up the last tin, a peach tin, still sealed, and put it in {B_his} pocket."),
    ("*", "sib Anokid Bnokid", "THE GATE ON THE SWITCHBACK",
     "{B} went to {site0} on {map0} because that was the last place anyone saw {A} alive. The gate was "
     "off one hinge, the lock was bitten through, a thing no knife does. {A} lay a few paces up the "
     "road on {A_his} side, one arm reaching toward the camp, the other gone. {B} lay down in "
     "the road beside {B_his} {A_rel}, where the mud was drying, and stayed."),
    ("*", "par Anokid Bnokid", "CAUGHT BEHIND THE COUNTER",
     "The counter of {site0} still held {A}'s hands, flat on the wood, as {B} had seen them flat on "
     "the kitchen table a thousand times. The rest of {A} was on the floor behind it. A Stalker "
     "had come over the counter, and {A_item} lay under the glass of the till. {B} "
     "closed the till, as though it might open on its own."),
    ("*", "Anokid Bnokid", "A STRANGER'S CARE",
     "Someone had laid a coat over {A} in {site0} before the infected came back for the rest. "
     "A stranger, a scavenger, maybe a Scar, maybe a Wolf. {B} picked the coat up by the "
     "collar. Underneath, the Runners had done what Runners do, and {B} laid the coat down "
     "again and thanked whoever it was, aloud, to the quiet building."),
    ("*", "chi Anokid Bnokid", "THE NURSERY WINDOW",
     "{B} found {A} in a room of {site0} that had once been a nursery, a mobile still hanging from "
     "the ceiling, the paper stars brown. {A} was on the floor beneath it, and the walls "
     "around were furred with something pale. {B} kept {B_his} mask on, took {A_item}, "
     "and sang the first line of a lullaby {B_he} had not sung in twenty years."),
    ("*", "love Anokid Bnokid", "A HAND STILL ON THE LOCK",
     "{A}'s hand was still on the lock of the door in {site0}, fingers bent around the turn, as if "
     "{A} had tried to the last. On the other side of the door the Runners had sat down and "
     "waited. {B} unpicked the fingers one by one, and the lock turned in {B_his} hand "
     "with no trouble, easy as a handshake."),
    ("*", "fri Anokid Bnokid", "FIVE NAILS IN THE FLOOR",
     "{A} had driven five nails into the floor of {site0} to hold a rope, and hung from the rope "
     "over a stairwell where the Clickers could not reach. The rope had held. {A} had not. {B} "
     "cut {B_his} {A_rel} down, caught the weight, and carried it down the stairs in "
     "{B_his} arms like a sleeping child."),
    ("*", "Anokid Bnokid", "DOG TEETH AND MORE",
     "At {site0}, {B} found {A} dead beside an infected dog, its throat open, a knife still "
     "in it. {A} had taken the dog with {A_him}. The bites in {A_his} arm told the rest. "
     "{B} burned the dog behind the building, and {A}, last, because {B_he} could not "
     "stand the thought of spores."),
    ("*", "sib Anokid Bnokid", "RAIN IN OPEN EYES",
     "The Runners had left {A}'s boots alone, the good ones with the patched toes, and so "
     "{B} knew from fifty paces. {A} lay face up in the yard of {site0}, eyes open, "
     "the rain filling them. {B} closed them with two fingers, and the rain went on "
     "falling into the sockets of {B_his} {A_rel}'s face anyway."),
    ("*", "par Anokid Bnokid", "THE HOUSE THAT WAS ALREADY EMPTY",
     "{B} had been told {site0} was clear. It was not. {A} had been told so too. {B} "
     "found the evidence on the second floor, a tripped wire, a spill of cans, {A_item} "
     "in a corner. {A} lay in the bath with the shower curtain pulled across. It was "
     "the last thing {A} could do, {B} supposed, to make a wall."),
    ("*", "fri Anokid Bnokid", "SPORE LIGHT ON THE CEILING",
     "{A} was up against the ceiling of {site0} where the floor had gone, caught in "
     "a drift of spores and webbing, like an insect, and the light came gold through "
     "the pale growth. {B} could not reach {B_his} {A_rel}. {B} cut the line "
     "that held {A_him}, and caught {A_him}, and it was a good deal lighter than "
     "{B} had expected."),
    ("*", "Anokid Bnokid", "THREE THINGS TO CARRY",
     "{A} was too far gone to lift, and {B} had to choose what to take. In the end it "
     "was {A_item}, a lock of hair {B} cut with {B_his} knife, and the name. "
     "{B} said the name over the body of {A}, in {site0}, three times, "
     "so that it would not be lost to {map0} along with the rest."),
]

POOLS["gone.found.turned"] = [
    ("*", "sib Anokid Bnokid", "THE RUNNER IN THE PATCHED COAT",
     "The Runner in {site0} wore {A}'s patched coat and still had the shape of {A_his} walk, the left shoulder low. "
     "It came at {B} screaming, and {B} said {A}'s name once, hoping, and then swung the hatchet with both hands. It "
     "was quick. {B} took {A_item} out of the coat pocket and sat beside {B_his} {A_rel} until the shaking "
     "stopped."),
    ("*", "par Anokid Bnokid", "THE RESOLED SHOES ON THE LANDING",
     "{B} heard the scream before seeing the shoes, the same shoes {A} had resoled with tyre rubber the winter before "
     "last. The thing on the landing of {site0} had a swollen neck and a fever-bright eye, and still turned its head "
     "to the sound of {B}'s boots the way {A} always had. {B} did not use the gun. {B} used the pipe, and cried "
     "through all of it."),
    ("*", "chi Anokid Bnokid", "WHAT A RUNNER STILL KNOWS",
     "{B} found {A} on {map0} in the yard of {site0}, crouched over a dead dog, rocking, the back of {A_his} neck veined "
     "with black. {A} looked up at {B} and for a second made a sound that was almost a word. Then it was only "
     "teeth. {B} was a lot slower than {B_he} should have been, and that slowness cost {B_him} a long scrape on the arm."),
    ("*", "love Anokid Bnokid", "NOT A STALKER YET",
     "{A} was still fast and still pretty, which was what undid {B}. It stood in the dim of {site0}, head tilted, "
     "not charging, only watching, the way a Stalker watches before the leap. {B} laid down the rifle and "
     "took one step with open hands and said \"It's me.\" The leap came anyway. {B} was ready, and wished {B_he} had not been."),
    ("*", "fri Anokid Bnokid", "THE HUMMING THAT STOPPED",
     "In the upper room of {site0} a figure was humming the same tune over and over, and {B} knew the tune, because "
     "{A} used to hum it over {A_item}. The figure's skin had gone the colour of tallow. {B} said the first lines of "
     "the tune aloud. The humming stopped, the head turned, and {B} did what had to be done."),
    ("*", "Anokid Bnokid", "THE BOOKS STILL ON THE SHELF",
     "{A} had turned in the library of {site0}, and the shelves around the body were full of dead paper and "
     "pale fruiting threads. {B} stood at the door for a long time, breathing through cloth. {A} did not hear "
     "{B_him} at first. When {A} did, it was with a click like a thumbnail on glass, and {B} was the one who "
     "had to kneel."),
    ("*", "sib Anokid Bnokid", "THE WHEEZE IN THE DARK",
     "In {site0}, in the dark of the cellar, {B} heard breathing, wet and rough. {B} lit the lantern and saw {A} in "
     "the corner, mouth clotted with black, eyes already cloudy. {A} raised one hand slowly, a greeting. "
     "{B} stood at the stair foot and said everything {B_he} had never said, and then said it again, "
     "and then did the thing."),
    ("*", "par Anokid Bnokid", "NINE KILOMETRES ON A BITE",
     "{A} had been bitten at {map0} and had tried to walk home, and had made it nine kilometres before the fever "
     "dropped {A_him}. {B} found {A_him} in {site0}, on the third day, already changed. {B} set {A_item} on "
     "the floor between them, close enough for {A} to see, and waited for a flicker of knowing. "
     "None came."),
    ("*", "chi Anokid Bnokid", "THE LAST BREATH BEFORE THE SCREAM",
     "{B} had come to look for {A} and found the sound instead: a scream from the floor above, thin and cracked, a "
     "voice that had been {A_hers} a week ago. {B} climbed to the landing of {site0} and found {B_his} {A_rel} bent "
     "double, gnawing the doorframe, mouth bleeding. {B} used the pipe wrench, and then sat on the stairs with it "
     "across {B_his} knees."),
    ("W", "Anokid Bnokid", "TAGGED AND TURNED",
     "The dog tag round the Runner's neck read {A}'s name and rank, and the thing still wore a WLF armband "
     "gone black with blood. {B} had been told to leave anything infected at {site0}, and {B} could not. "
     "{B} put the muzzle of {B_his} rifle to the base of the skull and apologised, loudly, as to a dog."),
    ("S", "Anokid Bnokid", "THE CUT FACE OPENED FURTHER",
     "The scars on {A}'s cheeks had split along their old lines and the fungus was growing out of them like "
     "grey lace. {B} came on it in {site0} praying under {B_his} breath, because there is a prayer for "
     "the unclean dead, and said it through the first strike, and the second, and was still saying it when "
     "the thing had stopped."),
    ("*", "love Anokid Bnokid", "THE NAIL RING ON THE LEFT HAND",
     "The ring was a nail bent into a circle, and {B} had made it. It was on the left hand of a thing that "
     "crawled out of the closet in {site0}, ten days after {A} had last been seen. {B} watched it come "
     "across the floor and held {B_his} breath. {B} had promised {A} once, in bed, and now {B} kept "
     "the promise."),
    ("*", "Anokid Bnokid", "ON ITS KNEES IN THE CHAPEL",
     "{A} was on {A_his} knees in the aisle of {site0}, back to the door, apparently praying, and "
     "{B} nearly cried out with relief. Then the kneeling shape shuddered and the neck bent at an "
     "angle no spine allows, and something wet dripped on the pew. {B} said a short prayer of "
     "{B_his} own, first, and then the rest."),
    ("*", "sib Anokid Bnokid", "THE TRADE OF HATCHETS",
     "{B} knew {A} by the hatchet. {A} had traded for it two winters back, a good Canadian head, "
     "and {B} had been jealous. A Runner in {site0} swung that same hatchet in a long dumb arc, "
     "still gripping it, and {B} ducked and caught the swing and took the hatchet away from "
     "{B_his} {A_rel} the only way a person could."),
    ("*", "par Anokid Bnokid", "AN OLD SONG BEHIND A DOOR",
     "{B} stood outside a door in {site0} and listened to the thing inside it humming. {B} knew the "
     "lullaby, the one {A} had sung over the cradle thirty years ago, back in {A_from}. The "
     "humming did not falter when {B} opened the door. It simply ended in a scream, and {B} "
     "finished the song for it afterwards, in the quiet."),
    ("*", "Anokid Bnokid", "ONE SHOT AND A SILENCE",
     "{B} fired once in {site0}, and the echo went on through the empty building for what felt a "
     "minute. {A} lay at the foot of the stairs with a hole in the forehead and the fever "
     "gone from the face at last. {B} did not move for a long time. Somewhere on "
     "{map0} something heard the shot and began to come."),
    ("*", "love Anokid Bnokid", "THE BLOOD ON THE BRIDAL SHEET",
     "{A} was in the bedroom of {site0}, sitting on the edge of the bed with the sheet "
     "round {A_his} shoulders like a shawl, rocking. The room stank. {B} sat down beside "
     "{A_him} without a weapon in {B_his} hand, because {B_he} wanted one last minute "
     "as a pair. It was the last time {B} was ever that stupid."),
    ("*", "fri Anokid Bnokid", "A SCREAM THAT KNEW A NAME",
     "Before the Runner reached {B} in {site0}, it said something, a hoarse, wet shape of "
     "a word. {B} stopped as if struck. It was {B}'s name. It was not the infection "
     "talking; it was the leftover of {A}, blind with hunger, still looking for the "
     "one voice it trusted. {B} did what had to be done and sat on the stairs afterwards."),
    ("*", "Anokid Bnokid", "THE HUNTER'S TRAP",
     "{A} had been bitten in {site0} and had locked {A_himself} in the pantry, which "
     "was a good, brave, doomed thing to do. {B} found the pantry door bulging from "
     "inside, the bolt bent, and heard the thing behind it begin to understand "
     "the bolt. {B} opened the door a hand's breadth, and shot."),
    ("*", "sib Anokid Bnokid", "THE BITE ON THE FOOT",
     "The bite was on {A}'s ankle, small and clean, and {A} had wrapped it in a scrap of "
     "curtain and walked on it for two days. {B} found the curtain at the bottom of "
     "the cellar stairs at {site0}, black and stiff, then the thing wearing it. "
     "{B} took {B_his} {A_rel}'s boots off the corpse afterwards, because they had "
     "always been the better pair."),
    ("*", "chi Anokid Bnokid", "THE TILT OF THE HEAD",
     "The Runner in the hall of {site0} stopped three paces from {B} and cocked its "
     "head, a gesture so exactly {A}'s that {B} dropped the weapon. It came on slowly. "
     "{B} caught it in both arms and held it as it bit, and the other hand found "
     "the knife. Afterwards {B} rubbed the blood from {B_his} own mouth "
     "and could not tell whose blood it was."),
    ("*", "par Anokid Bnokid", "THE FIELD OF SPORES BEHIND THE HOUSE",
     "At the back of {site0}, in what had been a garden, {A} stood among the dead "
     "sunflowers with {A_his} face in the sun. A Stalker now, still, patient, "
     "waiting for sound. {B} threw a stone at the shed to turn it, walked up "
     "behind {B_his} {A_rel} in the soft earth, and did the work as quietly "
     "as a farmer."),
    ("*", "love Anokid Bnokid", "ONE LAST DANCE ON THE LANDING",
     "{A} swayed on the landing of {site0}, arms raised, face to the broken skylight, "
     "like someone remembering a dance. {B} saw the fungus in the hair and the "
     "eyes gone milk. {B} stepped in and took {A}'s hands, and swayed with "
     "{A_him} a few seconds, humming, before the knife went in under the ribs."),
    ("*", "fri Anokid Bnokid", "THE DOG THAT DID NOT BARK",
     "The camp dog {B} had brought did not bark at the thing in {site0}. It "
     "whined and lay down on its belly with its nose between its paws. Dogs "
     "know infection, and this dog also knew {A}, and for a moment could "
     "not hold both. {B} gave it the lead to hold and went in with the pipe."),
    ("*", "Anokid Bnokid", "A BLANKET FOR THE BODY",
     "When it was done {B} wrapped {A} in {B_his} own blanket, even though "
     "the blood would ruin it. {B} carried {B_his} {A_rel} out of {site0} "
     "slowly, so that the weight would not wake any other thing in the "
     "walls, and set down only at the road to breathe."),
]

POOLS["gone.found.old"] = [
    ("*", "sib Anokid Bnokid", "ROOTED INTO THE WALL",
     "It took nine days to find {A}. By then the infection had taken the wall of {site0} and {A} with it, grown "
     "into the plaster at the shoulders, pale stalks rising out of the ribs. {B} touched the cheek and a "
     "little cloud came away, gold in the lamplight. {B} had a mask. It did not seem to matter. "
     "{B} cut {A_item} loose from the roots and ran."),
    ("*", "par Anokid Bnokid", "THE SHAPE UNDER THE FUNGUS",
     "In the cellar of {site0}, {B} found a mound of pale growth the size of a grown person, and a boot sticking "
     "from it. The boot was {A}'s. {B} knew that if the growth was breathed on it would shed, "
     "and so {B_he} said goodbye in a whisper, on {B_his} knees, ten paces off, and left "
     "the {A_rel} where {A} lay."),
    ("*", "chi Anokid Bnokid", "GROWN INTO THE FLOOR",
     "{A} had lain on the floor of {site0} for twelve days before {B} found {A_him}. The floorboards had "
     "grown through the body, and the body into the floor, so that {B} could not tell where "
     "the one ended. {B} cut one lock of hair from the part still free and took it, and "
     "sat for an hour in the empty room with the gold dust settling."),
    ("*", "love Anokid Bnokid", "THE FLOWERS IN THE CHEST",
     "Out of {A}'s chest, in the corner of {site0}, a bloom of pale fungus had opened, soft, almost pretty. "
     "{B} knelt in front of it, mask tight, eyes streaming. {B_He} said that {A} would have hated the "
     "colour. Then {B} cut {A_item} from the roots with a knife, held {B_his} breath, "
     "and left without turning."),
    ("*", "fri Anokid Bnokid", "A CLOUD FROM ONE TOUCH",
     "{B} touched {A}'s shoulder in {site0} and the whole upper body shed a haze of spores into the "
     "air, so thick that the lamp went orange. {B} reeled back coughing, pulled the cloth "
     "up, and knew that this was what remained of {B_his} {A_rel}: a fruiting, a cloud, "
     "and a friend who would never be buried properly."),
    ("*", "Anokid Bnokid", "THE LITTLE ROOM SEALED",
     "{B} found the door of the room in {site0} sealed with a mat of grey threads, thick as rope. Behind "
     "it {A} sat against the far wall, arms folded in the lap, jaw slack, a pale veil over the face. "
     "{B} laid the back of a gloved hand on the glass of the window, said a few words, and "
     "closed the sealed door with the dust of {A} still in it."),
    ("*", "sib Anokid Bnokid", "A STALK THROUGH THE WINDOW",
     "From the cellar window of {site0} a single stalk had grown, long as an arm, through the glass and "
     "up into the light, and at its base crouched what had been {A}. {B} took in the tidy "
     "geometry of it, the way the roots had made a pattern, and was sick into the "
     "weeds. It was a beautiful thing. That was the worst of it."),
    ("*", "par Anokid Bnokid", "WHERE THE LIGHT CAME THROUGH",
     "{A} was set in the back wall of {site0}, upright, the plaster grown over the legs and the fungus rising in "
     "plates across the face, so that light from a crack fell through the plates and lit {A_his} eyes from behind. "
     "{B} stood in that light a long minute and then went out into the street and told {B_his} own two hands to stop "
     "shaking."),
    ("*", "love Anokid Bnokid", "PALE FINGERS ON THE BANISTER",
     "The banister of {site0} had grown a long white fringe, and {B} followed it up the stairs "
     "with a dread so heavy it felt like a hand on the back. At the top, hair tangled in "
     "the fringe, was {A}, or the garden that had been {A}. {B} saw the ring on "
     "the finger still, shining, under the fur."),
    ("*", "fri Anokid Bnokid", "A TWO-WEEK-OLD FOOTPRINT",
     "{B} found {A}'s footprint on the stairs of {site0}, a perfect heel, preserved in a skin of "
     "pale mould. {B} followed the line of prints up to a door and found the rest, sat in "
     "a corner among the roots, fully rooted, fully gone. The footprint was the "
     "only thing about the scene that looked like someone {B} had known."),
    ("*", "Anokid Bnokid", "THE BOOTS WERE EMPTY",
     "In {site0} the boots stood upright with nothing in them but pale threads, and above them a stained coat on a "
     "hook. {A}'s body had sunk into the wall and was a stain in the plaster, a darkness, a fruiting scatter. {B} "
     "picked up the boots, held them against {B_his} chest, and carried them like a child."),
    ("*", "chi Anokid Bnokid", "THE LITTLE GARDEN IN THE ATTIC",
     "{A} lay in the attic of {site0} under a sprawling garden of grey caps, and {B} saw it "
     "from the hatch and did not climb the last rung. Instead {B} stayed on the ladder, "
     "head and shoulders in the hole, talking to {B_his} {A_rel} like a parent at a "
     "bedside, until the oil in the lamp had burned out."),
    ("*", "sib Anokid Bnokid", "SITTING WHERE THEY SAT AS KIDS",
     "{A} was sitting in the window seat of {site0}, exactly where {A} used to sit as a child in "
     "{A_from}, when the two of them hid from the grown-ups with a tin of biscuits. The fungus "
     "had made a crown of {A_his} head. {B} could not get close for the spores, so {B} "
     "slid one biscuit across the floor, and went."),
    ("*", "par Anokid Bnokid", "TOO LATE FOR THE MASK",
     "{B} had brought a mask, a real one with filters, saved up for a year, and by the time {B} "
     "reached {A} in {site0} it was not needed: there was nothing there that could be saved, "
     "nothing that could be carried. {B} stood in the spore-light holding the mask "
     "in both hands, like something that might yet be given to someone."),
    ("*", "Anokid Bnokid", "THE WALL THAT BREATHED",
     "The wall of {site0} breathed. Slow, soft, a fine haze coming off it in pulses, and in the "
     "wall, under a coat of grey bloom, was the outline of {A}. {B} counted ten of the pulses "
     "and understood that {A} would go on doing this for years, for decades, "
     "an old body in an old house, giving the dark its air."),
]

POOLS["gone.found.enemy"] = [
    # ---- W: our clan is the WLF, the enemy is the Scars
    ("W", "sib Anokid Bnokid", "HUNG FROM THE SIGN",
     "The Scars had hung {A} by the ankles from the sign outside {site0} on {map0} and opened {A_him} from throat "
     "to belt, the way they do to every Wolf they catch. {B} cut the rope with the combat knife and caught {B_his} "
     "{A_rel} before the body hit the ground. It weighed nothing. {B} laid it on the grass and turned {B_his} "
     "back, and the whistling began in the hedges."),
    ("W", "par Anokid Bnokid", "FOUR ARROWS AND A JOKE",
     "{A} had been shot four times with arrows, grey-fletched, nailed to the door of {site0}. The Scars had left the "
     "shafts in. {B} pulled them one by one and counted them into the dirt, and found that the last one had "
     "been driven in through the WLF patch on the shoulder, on purpose, a joke someone had laughed at."),
    ("W", "chi Anokid Bnokid", "THE WHISTLE FROM THE TREES",
     "{B} found {A} in {site0} laid out on a table with the hands tied, and from the dark ahead came a whistle, "
     "two short, one long. The Scars were still there, watching. {B} did not draw. {B} lifted {B_his} {A_rel} "
     "in both arms, walked the whole length of the street under their eyes, and nobody shot."),
    ("W", "love Anokid Bnokid", "THE DOG TAG BETWEEN THE TEETH",
     "The Scars had put {A}'s dog tag between the teeth, a message in the language they use, and gutted {A_him} "
     "afterwards, thoroughly, in the loading bay of {site0}. {B} wiped the tag clean on {B_his} sleeve and "
     "hung it round {B_his} own neck, next to the one {B_he} already wore, and carried {A} out through the "
     "bay doors in a tarp."),
    ("W", "fri Anokid Bnokid", "THREE WOLVES ON ONE ROPE",
     "At {site0} three Wolves hung from one rope, {A} the last, still wearing the boots {B} had once "
     "traded a rifle sling for. The Scars had cut the faces off the other two. {B} cut {B_his} "
     "{A_rel} down first and the two strangers after, because a rope is a rope, and carried "
     "three bodies out in three trips."),
    ("W", "Anokid Bnokid", "A KNIFE IN THE FLAG",
     "A Scar's knife pinned the WLF flag to the wall of {site0}, with {A} under it, a long way "
     "from the others. {B} read the scene as a soldier reads a map: ambush, bows, a short fight "
     "against many. {A} had taken three with {A_him}. {B} pulled the knife, folded the flag, "
     "and found three Scars dead in the rubble on the way out."),
    ("W", "sib Anokid Bnokid", "WHAT THE HAMMER LEAVES",
     "A Scar hammer breaks a skull from the side, and {B} knew that sound from the radio logs. {A} "
     "lay in {site0} with the left side of the head gone in, an eye open, the other shut. {B} "
     "turned {B_his} {A_rel} over, and straightened the collar, and said, \"You owe me "
     "a rifle, you stupid bastard,\" and laughed, and could not stop."),
    ("W", "love Anokid Bnokid", "THE SCARS HAD BEEN KIND",
     "The Scars had killed {A} quickly, an arrow, one, and had laid {A_him} on the altar of {site0} "
     "with the hands crossed, like one of their own. {B} stood at the rail, furious at the "
     "kindness. {B} lifted {A} down, and spat on the altar, and then, because {A} would "
     "have wanted it, put the arrow in {B_his} pocket and did not curse."),
    ("W", "chi Anokid Bnokid", "THE COLLAR OF A COAT",
     "{B} knew the collar of {A}'s coat on the hook outside {site0}, the way a hanged "
     "Wolf's gear is hung up beside the body. The Scars had gutted {A_him} where "
     "{A_he} stood and left the gate open. {B} cut the straps with a hand that did "
     "not feel like {B_his} own, and took {B_his} {A_rel} down gently."),
    ("W", "Anokid Bnokid", "THE HOWL FROM THE FOB RADIO",
     "{B} keyed the radio at {site0} and reported what was there: {A}, a Wolf, hanged, gutted. {B} did not say the "
     "name aloud. The man at the FOB paused, and then the line carried back a single dog's howl, long, for a "
     "soldier. {B} cut the rope and heard the line go on for a while after the howl had ended."),
    # ---- S: our clan is Seraphite, the enemy is the Wolves
    ("S", "sib Anokid Bnokid", "SCAR PAINTED ON A SIGNPOST",
     "The Wolves had tied {A} to a signpost on the road past {site0} with a sign hung round the neck in "
     "red paint: SCAR. The dogs had been at {A_him} before the end. {B} cut the cord and said the "
     "dying words over {B_his} {A_rel}, in the cold, with a sniper somewhere in the ruins "
     "who could have taken {B_him} and did not."),
    ("S", "par Anokid Bnokid", "SHOT IN THE BACK, FACE TO THE ROAD",
     "{A} had been shot from behind, three rounds, the mark of a Wolf rifle, and had fallen on the road "
     "to {site0} with {A_his} face turned to the island, toward home. {B} knelt in the "
     "frost and turned {B_his} {A_rel} over. The eyes were open. The whistle, the prayer "
     "cord, everything was still there, and nothing had been taken."),
    ("S", "chi Anokid Bnokid", "DOG BITES AND A WOLF MASK",
     "Dogs had killed {A} in the courtyard of {site0}, and the Wolves had laid a mask over "
     "the ruined face, a joke, a cruelty. {B} peeled the mask off and threw it in "
     "the gutter and said every prayer for the dead that {B_he} had ever learned, "
     "in the wrong order, and made {B_himself} start again."),
    ("S", "love Anokid Bnokid", "THE BOWSTRING STILL TIGHT",
     "{A}'s bow lay in {site0} with the string still tight, a fresh arrow nocked and not loosed. "
     "Wolves had taken {A_him} before the shot, probably a rifle from the roof. {B} "
     "unstrung the bow and wrapped the cord around {B_his} wrist and carried the "
     "body out wrapped in the cloak, praying through every step."),
    ("S", "fri Anokid Bnokid", "TWO DEAD LOCKED AT THE WRISTS",
     "A Wolf lay dead beside {A} at {site0}, the two of them locked at the wrists, "
     "bleeding into the same stain. {B} pulled them apart. It was not simple; they "
     "had died holding on. {B} dragged the Wolf aside and laid {B_his} {A_rel} "
     "straight, and said no prayer for the other, and then said one."),
    ("S", "Anokid Bnokid", "A LIGHT OUT ON THE ISLAND ROAD",
     "{B} found {A} on the causeway road, in the sleet, with a Wolf patch pinned on the chest where "
     "the scarred cheek had been cut away. A message, then. A face taken for a "
     "trophy. {B} stood over {A} for a while, then took off {B_his} own cloak and "
     "laid it across, and whispered to the Prophet."),
    ("S", "sib Anokid Bnokid", "THE WOLVES' ROPE",
     "The Wolves had left a rope at {site0} and a stool, and {A} had been a long time dying. "
     "{B} found the stool kicked over and the dogs' paw prints in the blood. {B} cut {A} "
     "down and carried {B_his} {A_rel} out of {map0} on {B_his} back, singing under "
     "{B_his} breath, because the song was the only thing that would carry."),
    ("S", "love Anokid Bnokid", "A WOLF'S COAT ON A SCAR",
     "They had stripped {A} and dressed {A_him} in a Wolf's grey coat, backwards, buttoned "
     "wrong, to mock. In {site0} {B} found {A_him} sitting upright at a table, "
     "a spoon in the hand. {B} took the coat off and burned it in the stove, "
     "and washed {B_his} {A_rel} with water from {B_his} own flask."),
    ("S", "Anokid Bnokid", "THE BODY THEY HAD NOT FINISHED",
     "The Wolves had been interrupted, perhaps by Clickers, perhaps by their own fear. {A} lay "
     "in {site0} half-hanged, the noose slack, alive for a short while after the cut. {B} "
     "found the scrape marks on the wall where {A} had dragged {A_himself}. It "
     "was a small mercy that {B} could not accept and did anyway."),
]

POOLS["gone.found.fall"] = [
    ("*", "sib Anokid Bnokid", "THE ROTTEN FLOOR",
     "The floor of {site0} had gone through under {A}, a square hole in the boards, and the drop had broken {A_his} "
     "back. {B} found {B_his} {A_rel} on the rubble below, face up, the hole a bright square above. {A} had lived a "
     "night, to judge by the scratch marks, and {B} could read the whole of that night in them."),
    ("*", "par Anokid Bnokid", "THE FLOODED BASEMENT",
     "In the basement of {site0} the water stood chest-deep and black, and a boot floated. {B} waded "
     "in with a rope round the waist and found {A} under the stair, wedged by a fallen beam, "
     "hands still up. {A} had been trying to lift it. {B} cut the beam away and floated "
     "{B_his} {A_rel} out through the dark in {B_his} arms."),
    ("*", "chi Anokid Bnokid", "UNDER THE CAR",
     "A car had come down off its jack in the garage of {site0} and pinned {A} at the chest, a slow "
     "death. {B} found the jack, the bent handle, the pry-bar, scratches on the concrete where "
     "{A} had tried to lever {A_himself} free for hours. {B} could have lifted the car "
     "off, now, with two friends. It was an hour too late, or a day."),
    ("*", "love Anokid Bnokid", "THE SHELF AND THE SPORES",
     "A steel shelf in the cellar of {site0} had fallen across {A} and held {A_him} down, and "
     "while {A} lay there something had come out of the walls and found {A_him}. {B} "
     "found the shelf and the stains and nothing else worth reporting. {B} tried "
     "to lift the shelf, stupidly, though there was no reason, and held it up "
     "until {B_his} arms shook."),
    ("*", "fri Anokid Bnokid", "THE STAIR RAIL GAVE",
     "The rail of the open stair at {site0} had come away in {A}'s hand, and {A} had fallen "
     "four floors into the lobby, onto a marble floor shining with a century of "
     "wet. {B} found {A} at the bottom, one hand still gripping the loose rail, "
     "as if to give it back."),
    ("*", "Anokid Bnokid", "ICE ON THE FOOTBRIDGE",
     "The footbridge by {site0} had a skin of ice, and {A} had gone through the rail into "
     "the flooded street below. {B} found a cap in the reeds, then a glove, then "
     "{A} among the debris at the water's edge, quiet and bluish. The infected "
     "had not even bothered. The cold had been enough."),
    ("*", "sib Anokid Bnokid", "STUCK IN THE DUCT",
     "{A} had crawled into an air duct in {site0} to get round a pack of Clickers and had "
     "stuck, the shoulders wedged, the head in front, no way back. {B} could see the "
     "boots from the corridor. {B} spoke to them for a long time, through "
     "the grille, before accepting that there was no one listening."),
    ("*", "par Anokid Bnokid", "A LADDER NOBODY CHECKED",
     "The ladder to the roof of {site0} had rotted at the third rung, and {A} had "
     "been halfway up it. {B} found the broken rung and the long crawl of "
     "blood on the slates and, at the end, {B_his} {A_rel} with a neat, "
     "ordinary look on the face, like a person who had missed a step."),
    ("*", "chi Anokid Bnokid", "THE SEWER GRATE",
     "A sewer grate gave under {A} in the street outside {site0}, and the "
     "water took {A_him} down into the dark. {B} walked the tunnel for "
     "a day, in thigh-high water, with a torch in {B_his} teeth, and "
     "found {B_his} {A_rel} at the first bend, caught on a bar, "
     "where the current had finished."),
    ("*", "love Anokid Bnokid", "THE LAST STEP IN THE DARK",
     "The elevator shaft at {site0} was open, and in the dark {A} had stepped "
     "into it as into any room. {B} looked down the shaft with a torch "
     "and saw the car at the bottom, and a coat. {B} climbed down "
     "by the cable, carefully, so that {A} would not be alone "
     "for the carrying."),
    ("*", "fri Anokid Bnokid", "THE GLASS ROOF",
     "The glass roof of {site0} had held for twenty-five years and had not held for {A}. "
     "{B} found the hole in it, and the fall beneath, and the glass "
     "still in the carpet, glittering, a field of it. {B} stepped "
     "carefully among the pieces and brought {B_his} {A_rel} out "
     "wrapped in a curtain."),
    ("*", "Anokid Bnokid", "A BOAT TURNED OVER",
     "The skiff lay upside down at the foot of {site0}, one oar caught in the reeds. {B} "
     "walked the tideline for hours before finding {A} in the shallows "
     "among the plastic and the gulls. There was nothing to read in it, "
     "no fight, no wound. {B} sat on the skiff and let the tide come "
     "in round {B_his} boots."),
]

POOLS["gone.found.none"] = [
    ("*", "sib Anokid Bnokid", "ONE THING ON A SPLINTER",
     "{B} searched {site0} on {map0} for three days and found only {A_item}, on a stair, caught on a splinter. "
     "No body, no blood, no tracks. {B} sat on the stair holding it and tried to work out whether a "
     "person could vanish from a building that size, and decided, for the sake of {B_his} sleep, "
     "that a person could."),
    ("*", "par Anokid Bnokid", "A SLEEVE WITH BLOOD ON IT",
     "A sleeve, torn from the elbow, hung on a nail by the door of {site0}. {B} knew the pattern: {A}'s. Blood had "
     "dried on it in a brown ring, a lot of it, and inside the sleeve was nothing. {B} folded it in four and put it "
     "inside {B_his} coat and did not return to {map0} again, except in dreams."),
    ("*", "chi Anokid Bnokid", "TRACKS INTO THE SPORE TUNNEL",
     "{A}'s boot prints went into the tunnel under {site0} and did not come out. The tunnel breathed "
     "gold, and the air stood so thick that {B}'s lamp turned to a smear. {B} "
     "stood at the mouth with the cloth over {B_his} face and called, three times, "
     "and the tunnel gave the call back slightly changed."),
    ("*", "love Anokid Bnokid", "THE NOTEBOOK IN THE GUTTER",
     "{B} found {A}'s notebook in the gutter outside {site0}, soaked and curling, and read it "
     "by the window, line after line. The last page held a list for the raid, "
     "and a drawing of {B_him}, rough, with a crooked smile. After that the "
     "ink had run into the rain. {B} kept the book and let the rest of the "
     "street keep the mystery."),
    ("*", "fri Anokid Bnokid", "THE BROKEN FENCE AND NOTHING",
     "The fence behind {site0} had been broken outward, and on the far side the grass was flat in a broad swath "
     "where something big had dragged something else. {B} followed the swath to the edge of the water and no "
     "further. {B} left a candle there for {A}. The wind put it out within the hour."),
    ("*", "Anokid Bnokid", "A TIN WITH A NAME SCRATCHED ON IT",
     "In {site0} {B} found a tin cup with {A}'s name scratched on the base, a "
     "little cold coffee still in it, and a blanket beside it, as if somebody "
     "had been interrupted mid-sip. Whoever it was had gone out the back. "
     "{B} drank the cold dregs, because it seemed to be what {A} would "
     "have wished, and waited a day for {A_him} to come back for the cup."),
    ("*", "sib Anokid Bnokid", "THE SECOND BOOT",
     "{B} had found one of {A}'s boots already, a week ago. Now, on {map0}, in the yard behind {site0}, {B} found "
     "the other, and it did not make the story any clearer. Two boots and a path through the long grass. A person "
     "walks barefoot from here only for one reason. {B} left both boots on the step, side by side."),
    ("*", "par Anokid Bnokid", "A WALL OF CHALK MARKS",
     "{A} had chalked the wall of {site0} with tally marks, dozens of them, "
     "the days {A} had been holed up, and then stopped. {B} counted "
     "them with a finger, twice, and wrote the number on {B_his} "
     "wrist. Nothing else in the room. A bucket, a blanket, "
     "an open door."),
    ("*", "chi Anokid Bnokid", "A WHISTLE FROM NOWHERE",
     "{B} stood in the middle of {map0} and called {A}'s name, and then "
     "whistled the old family whistle, two up, one down. From "
     "somewhere across the water a whistle answered, the same "
     "two up, one down. {B} rowed across and found a gull on "
     "a post, and a bent nail, and no one."),
    ("*", "love Anokid Bnokid", "THE FOOTPRINT AT THE EDGE",
     "A single footprint stood at the edge of a collapsed floor in {site0}, "
     "and then a gap, and below it a pile of rubble that no one "
     "could dig through. {B} dug for two days with a spade and "
     "found a pipe, and a door, and a drift of cans, and no {A}. "
     "{B} filled the hole back in, for tidiness."),
    ("*", "fri Anokid Bnokid", "THE HALF-FINISHED LETTER",
     "{B} found a half-finished letter in {site0}, in {A}'s hand. It "
     "began \"If you read this, don't come after me,\" and "
     "then broke off at a smear. {B} kept it folded in "
     "{B_his} breast pocket and, of course, went after "
     "{A_him} anyway, for another week."),
    ("*", "Anokid Bnokid", "THE LAST TRACKS WENT TOWARD THE SEA",
     "The last tracks led down the slipway behind {site0}, and the "
     "tide had come in over them. {B} waded out up to the "
     "waist and stood in the cold, looking at the "
     "horizon, as if {A} might be walking on it. "
     "The gulls wheeled. {B} turned back, in the end, "
     "because the dark was coming."),
]

POOLS["gone.home"] = [
    ("*", "Anokid", "CARRIED HOME ON A DOOR",
     "There was no stretcher, so {B} took a door off its hinges in {site0} and laid {A} on it, and four of "
     "the raiders carried it the whole way back from {map0}, changing sides at every corner. The dogs met "
     "them a kilometre out. At {camp} the gate opened before anyone had asked."),
    ("*", "Anokid", "A GRAVE UNDER THE APPLE TREE",
     "{B} dug the grave under the apple tree behind {camp}, though the ground was frozen and the spade "
     "rang. It took until dark. Nobody offered to help, which was a courtesy, and at the end three of "
     "them came out with lanterns and stood round it. {B} put {A_item} in with {B_his} {A_rel}, and "
     "said it was a bad tree, and the apples sour."),
    ("*", "Anokid", "BURIED UNDER THE CELLAR BRICKS",
     "{A} was too long dead to carry. {B} dug at {site0} with a trowel and a hatchet, a shallow trench "
     "in the cellar floor, and laid {A} in it with {A_item} under the hands. Then {B} piled bricks "
     "over it, a good many, so that nothing would dig. On the top brick {B} scratched a letter with "
     "a nail."),
    ("*", "Anokid", "WE BURNED THE BODY ON THE ROAD",
     "Anything that has lain with the infected is burned. {B} knew the rule. {B} built the pyre by "
     "the road to {camp} with chair legs and a door frame, and lit it at dusk, and did not "
     "leave, though the smoke drove the others back. At midnight there was a "
     "handful of grey stuff and {A_item}, blackened. {B} took only that."),
    ("*", "Anokid", "THE NAME ON THE LINTEL",
     "{B} carved {A}'s name into the lintel of the bunkroom door with a bent nail, taking half the night. "
     "The letters were rough, the A like a tent, the last letter running off the edge. Passing "
     "people ran their thumbs over it for months. After a while the carved name was the only "
     "thing anyone said about {A}, and that was enough."),
    ("S", "Anokid", "THE TIDE AT FIRST LIGHT",
     "At dawn the Elders took {A} out to the black water in a skiff, wrapped in sailcloth and weighted "
     "with stones from the island beach. {B} rowed. At the place the Prophet's people use, {B} "
     "stopped, and said the old words, and tipped the cloth. {B} sat for a long while after "
     "with the oars across {B_his} knees, and the sea did not look back."),
    ("S", "Anokid", "TWO FINGERS ON THE EYES",
     "One of the Elders came down to the shore to see {A} laid out, and put two fingers to the eyes, and told {B} "
     "that {A_hers} was a death in faith. {B} did not answer. {B} washed the {A_rel}'s hands, the cut cheeks, the "
     "hair, with water from the well, and sang the hymn from {A_from} where nobody could hear."),
    ("W", "Anokid", "THE FLAG ON THE BIER",
     "The FOB gave {A} the flag, folded, and a place in the stadium yard beside the others, and a "
     "bugle from a soldier who could barely play it. {B} stood stiff through it all. When "
     "the officers left, {B} took the flag and put {A_item} inside the folds, and laid "
     "the bundle in the earth with {B_his} own hands, and shovelled."),
    ("*", "Anokid", "A BOWL AT THE EMPTY PLACE",
     "At the next meal the cook set a bowl at {A}'s place and nobody mentioned it. {B} ate across from it, slowly, "
     "eyes on the table, until a boy pushed a bowl across and said it was going spare, and {B} finally took it. It "
     "was thin soup, and salty, and {B} drank every drop."),
    ("*", "Anokid", "WRAPPED IN THE GOOD BLANKET",
     "The good blanket was kept in a chest and used for nothing, and {B} fetched it without "
     "asking. {A} was washed, and wrapped, and the blanket's edge tucked under with "
     "hands that knew how, as for a child. Then {B} fetched a needle and sewed "
     "the shroud shut, in tight neat stitches, and cut the thread with {B_his} teeth."),
    ("*", "Anokid", "FIVE STONES AT THE WALL",
     "Nobody had much to mark graves with, so {B} brought five stones from the riverbank at "
     "{map0}, white ones, smooth, and set them along the wall where {A} was buried. One "
     "a year, {B} told the camp, for every year {B_he} had known {A}. They ran "
     "out of stones. {B} went back for more."),
    ("*", "Anokid", "WHAT WAS SAID AT THE GRAVE",
     "Nobody knew the right words. {B} stood by the open grave with {A_item} in both hands, and "
     "the camp waited, and {B} said, \"{A} was loud, and {A_he} {A_was} funny, and "
     "{A_he} owed me a pair of socks.\" Somebody laughed, then everyone. It "
     "was, {B} decided, the best service anyone could have asked for."),
    ("*", "Anokid", "A SONG FOR THE DEAD ON WATCH",
     "The night after the burial the watch heard {B} on the wall, singing low, one line "
     "over and over: a hymn from {A_from}, wrong in half the words. The watch said "
     "nothing and kept the dogs quiet. Near dawn someone took the other end of the "
     "melody, and then someone else, till the whole wall was singing."),
    ("*", "Anokid", "WHAT WAS KEPT AND WHAT WAS GIVEN",
     "{B} went through what {A} had owned, which took a quarter of an hour: a coat, a "
     "tin of tacks, {A_item}, a drawing of the camp done badly. The coat went to a "
     "newcomer who needed one. The tacks, to the carpenter. {B} kept the drawing "
     "and {A_item}, and put both on the shelf by {B_his} bunk."),
    ("*", "Anokid", "WE DID NOT BURY THE CART",
     "Something about the cart that carried {A} home stayed with {B}. It stood in the yard "
     "for days with the blanket still in it, until {B} dragged it to the burn "
     "pit and set it alight. The wheels lasted longest. When the fire dropped, "
     "{B} turned the embers with a stick and said that was the last thing."),
    ("*", "Anokid", "A DOG LAY ON THE GRAVE",
     "The camp dog that had walked with {A} on watch lay down on the fresh earth and "
     "would not be moved. {B} brought it water. {B} brought it scraps. On the "
     "fourth night {B} sat down beside it with a blanket, and the two of them "
     "kept the grave together until the first frost."),
    ("*", "Anokid", "THE NAME IN THE WALL OF THE GATE",
     "{B} scratched {A}'s name on the inner face of the gate, low, where the "
     "boys who lifted the bar would see it every night. The watch added a "
     "date, in a clumsier hand. By midwinter there were nine names "
     "on the gate and a good many dates, and every one of them "
     "caught the lamplight."),
    ("*", "Anokid", "THE LAST MEAL, SET OUT",
     "The cook made what {A} loved, from nothing, using the last of the dried "
     "apple and the smallest of the potatoes, and set it on the grave "
     "before the camp ate. {B} stood over it. A crow came down for "
     "it, and {B} did not wave it off. It was an honest portion, "
     "and the crow ate it all."),
    ("*", "Anokid", "TOLD TO THE YOUNGEST",
     "When it was over {B} sat the youngest of the camp on the step and told the boy who {A} had been: the faces, "
     "the jokes, {A_item}, {A_from}. The boy listened with chin on knees, and then asked whether {A} had been "
     "afraid. {B} said, \"A little. Not of the right things.\""),
    ("*", "Anokid", "THE WORK OF THE HANDS",
     "{B} washed {A_his} body alone. The cuts and bruises, the "
     "old scar on the knee, the cracked thumbnail that had never "
     "healed. {B} did it with a rag and warm water, steadily, "
     "like a mechanic going over an engine, until it was done "
     "and there was nothing left to wash, only the shape."),
]

POOLS["atk.fall"] = [
    ("*", "sib Anokid", "THE SECOND SHIFT ON THE WALL",
     "{A} had traded shifts to cover for a cold, and so {A_he} {A_was} on the wall when the {enemy} came over it at "
     "dusk. {B} was in the yard loading, ten metres below, and heard the first shout and the wet stop of it. "
     "By the time {B} reached the ladder the shout had gone quiet. {B} climbed up through the smoke and found "
     "{B_his} {A_rel} sitting against the parapet, hands in {A_his} lap, as if resting."),
    ("*", "par Anokid", "SHOULDER UNDER THE GATE BAR",
     "{A} threw {A_his} weight on the gate bar and held it while the {enemy} hit the planks, again and again. "
     "{B} stood beside {A_him} with a shoulder under the beam. Something broke through low down, and "
     "{A} said \"Go\" in a quiet, ordinary voice. {B} went. When {B} came back the gate was shut "
     "and {A} was on the ground in front of it."),
    ("*", "chi Anokid", "THE ROOF OF THE MESS",
     "{B} saw {A} go over the edge of the mess roof, not shot, not hit, only startled, a foot on a "
     "wet slate. The yard was full of smoke and shouting and the fall took no more than a second. "
     "{B} ran the whole distance without breathing and knelt in the mud over {B_his} {A_rel}, "
     "who looked mildly surprised, and then did not look like anything."),
    ("*", "love Anokid", "THE KISS AT THE BARRICADE",
     "They were kissing behind the barricade, quickly, with the others laughing, when the {enemy} came "
     "out of the dark. {A} pushed {B} down behind the cart and stood up. It was not a "
     "heroic thing; it was a reflex. {B} heard the sound and lay there with {B_his} "
     "mouth still warm, not understanding yet, one second longer than {B} should have."),
    ("*", "fri Anokid", "WHERE THE BUCKET LINE BROKE",
     "When the roof of the stable caught, the camp formed a line with buckets, and {A} stood "
     "third from the well, next to {B}, passing water hand to hand. An arrow from the "
     "dark went through the line between them. The bucket in {B}'s hands filled "
     "with something that was not water. The line closed up and went on passing, "
     "without {A}."),
    ("*", "Anokid", "THE DOGS ON THE WRONG SIDE",
     "The dogs were out past the fence when the attack came, and the {enemy} took them first. {A} ran "
     "out to cut them loose and was caught between the fence and the road. {B} heard {A_him} "
     "calling the dogs by name, one after another, the way you do to settle them. "
     "It was a long string of names, and then it stopped midway."),
    ("*", "sib Anokid", "A KNEE IN THE YARD",
     "{B} dragged {A} by the collar across the yard, out of the line of fire, and propped {A_him} against "
     "the water barrel. \"Don't,\" {A} said, \"you'll rip it.\" There was a hole in {A_him} that {B} "
     "had not noticed, in the side, low, large enough for a fist. {B} pressed both hands to it "
     "and went on talking about nothing until {A} stopped answering."),
    ("*", "par Anokid", "THE BELL ON THE ROOF",
     "{A} rang the alarm bell from the roof of the shed until the rope was cut. The {enemy} had "
     "not expected anyone to stay up there. The bell rang once more on its own, as the "
     "frame fell. {B} found the clapper in the ash next morning and wore it round {B_his} "
     "neck for a week, until the cord frayed."),
    ("*", "chi Anokid", "A WINDOW FOR THE SMOKE",
     "The shed was on fire, and {A} had gone in after the children's blankets. {B} saw the "
     "doorway fill with smoke and then with sparks. {B} would have gone in after {A_him}, "
     "but the beam fell across the door and the heat was a wall. {B} sat down in the "
     "yard with {B_his} back to it and counted the blankets as they were carried out, "
     "by others, one by one."),
    ("*", "love Anokid", "A HAND LEFT OUT ON THE GROUND",
     "In the grey after the {enemy} withdrew, {B} walked the yard among the bodies looking "
     "for one hand, the left, with the scar at the thumb. {B} found it palm up beside "
     "the pump. The rest of {A} lay beyond, and {B} sat down in the mud and put "
     "the hand in {B_his} lap and held it like a bird."),
    ("*", "fri Anokid", "WATER FOR THE WALL",
     "{A} went up the ladder with the water skin just as the {enemy} came in a second wave. "
     "{B} was at the foot of the ladder, and {A} dropped the skin down to {B_him}, "
     "grinning, saying something about being thirsty. An arrow struck the rung beside "
     "{B}'s hand, and the skin was still falling when {A} stopped grinning."),
    ("*", "Anokid", "THE TIDE OF THE FIRST WAVE",
     "The first wave of the {enemy} was a surprise, the second a slaughter. {B} remembered "
     "afterwards only pieces: the lamp swinging, a dog shrieking, {A}'s voice "
     "saying \"Hold the line\" and then, strangely, \"Hold my cup.\" {B} was holding "
     "the cup when the line broke. {B} held it all night."),
    ("*", "sib Anokid", "CUT OFF AT THE GRANARY",
     "{A} and {B} were at the granary when the wall went, and {A} pushed {B} into the "
     "grain bin and shut the lid. {B} lay in the grain in the dark, spitting dust, "
     "listening to a fight on the other side of the plank, and then to nothing. "
     "When {B} climbed out the grain was still running from a hole in the boards."),
    ("*", "par Anokid", "LAST OUT OF THE HOUSE",
     "{A} was the last to leave the burning bunkhouse, carrying a sack of {A_from} seed "
     "grain that had no business being worth it. {B} saw {A} stagger out of the door "
     "with the sack on {A_his} shoulder and then go down on one knee. The sack burst "
     "in the yard and the seed ran out across the stones and {B} saw {A}'s hand "
     "among it, still holding on."),
    ("*", "Anokid", "THE KID WHO RAN FOR HELP",
     "The messenger boy ran for {leader} and made it. {A}, who had sent the messenger, did not make the twenty steps "
     "back to the gate. {B} had followed the messenger to the door and turned just in time to see the end of it, the "
     "figure in the dark, the unremarkable gesture, {A} folding at the middle like someone bowing."),
    # ---- W
    ("W", "sib Anokid", "SCARS OVER THE STADIUM WALL",
     "The Scars came up the old stadium wall at dusk with ropes and a single whistle for a signal, and the "
     "dogs got three of them before the rest were over. {A} was on the parapet with a rifle. {B} "
     "watched {B_his} {A_rel} take a hammer across the head from a boy no older than sixteen, "
     "scarred cheeks, a face like a wooden saint."),
    ("W", "par Anokid", "BURNING THE KENNELS",
     "The Scars fired the kennels first, to scatter the dogs, and {A} went in after them with a wet "
     "sack over {A_his} head. The dogs came out, one by one, singed, howling. {A} did not. {B} "
     "held the last dog by the collar while it strained toward the smoke and {B} said the "
     "same thing to it over and over: \"I know. I know.\""),
    ("W", "love Anokid", "THE SNIPER ON THE SCOREBOARD",
     "{A} was on the old scoreboard with a rifle when the Scars came up from the south, and for "
     "an hour {A} held them. {B} had a radio at {B_his} ear and heard it all in "
     "{A}'s voice, calm, counting rounds, then the voice changing, then a clatter. "
     "The radio went on hissing. {B} did not turn it off."),
    ("W", "fri Anokid", "THE FLAG CAME DOWN",
     "A Scar arrow cut the rope of the WLF flag over the gate and it came down in the "
     "mud with {A} beneath it, who had been reaching to catch it. {B} pulled the "
     "cloth off {A_him} and found {A} looking at the sky. {B} folded the flag "
     "afterwards in the old way, thirteen folds, crying as {B_he} counted."),
    ("W", "Anokid", "AN OUTPOST WITH NO RADIO",
     "{A} was alone at the north outpost when the Scars hit it, with a dog and a dead radio, and the dog came back "
     "to the FOB by itself at midnight with {A_his} scarf in its teeth. {B} took the scarf. The dog led a patrol "
     "back the way it had come, and the patrol was too late."),
    # ---- S
    ("S", "sib Anokid", "WOLVES ON THE ISLAND BEACH",
     "The Wolves landed at low tide in three boats, and the whistles carried across the "
     "island, one, two, one. {A} met them at the waterline with a hammer. {B} "
     "heard the hammer for a good while, steady as a bell, and then not, and then "
     "{B} ran down the beach through the surf with {B_his} machete high."),
    ("S", "par Anokid", "A PRAYER AT THE PALISADE",
     "{A} stood on the palisade with the whistle between {A_his} teeth and called the "
     "village to arms, and the Wolves' dogs came over the bank like a flood. "
     "{B} watched {A_him} pray, aloud, to the Prophet, between each whistle, "
     "and heard the prayer change to a different kind of sound."),
    ("S", "love Anokid", "THE LOOM AND THE ARROW",
     "{A} was at the loom in the long house when the Wolves fired the thatch, and {B} "
     "saw {A} reach to cut the half-woven cloth free, and the arrow come "
     "through the shutters. The cloth fell in a long bright strip across the "
     "floor. {B} wrapped it round {B_his} {A_rel} afterwards, and "
     "carried {A_him} out through the smoke."),
    ("S", "fri Anokid", "THE RAM AT THE GATE",
     "The Wolves had brought a ram and a truck, impossibly, from the old world, and "
     "the gate buckled on the third hit. {A} stood in front of it with a "
     "spear, shouting. {B} saw the truck's lights wash over {A_him}, bright "
     "as the Prophet's light, and heard what followed."),
    ("S", "Anokid", "WHISTLES IN THE DARK",
     "{A} was out beyond the fence when the Wolves came, setting snares, and the "
     "watch whistled the warning at once: three short. {B} listened to {A}'s "
     "whistle answer, once, then again, fainter, and stop. The watch did not "
     "whistle the all-clear until the sun was well up."),
]

POOLS["bite.hidden"] = [
    ("*", "sib Anokid", "THE LONG SLEEVE IN JULY",
     "{A} had worn long sleeves in the heat for {nd}, and nobody thought about it until {B} saw the cuff "
     "was stuck to the skin. The bite was on the forearm, from {site0} on {map0}, a half-moon gone "
     "black at the edges, with red threads running up the vein. {A} said, \"I was going to tell you "
     "tomorrow.\" {A_He} had said that for {nd}."),
    ("*", "par Anokid", "A GLOVE NEVER TAKEN OFF",
     "For {nd} {A} washed with one glove on. {B} noticed because {A} used to sing at the basin, and "
     "had stopped. When {B} finally caught {A_his} hand and stripped the glove off, the bite from "
     "{site0} was a hand's width, weeping, ringed in violet. {A} looked at {B} with enormous "
     "tired eyes and said {B_his} name, only that."),
    ("*", "chi Anokid", "THE DOGS WOULD NOT GO NEAR",
     "The camp dogs had begun to hang back from {A}, tails low, and the handler said so quietly "
     "to {B}. {B} told {B_himself} it was nothing. At night {B} went to {A}'s bunk with a "
     "lamp and lifted the blanket: a bite on the calf from {site0} on {map0}, {nd} old, "
     "swollen shiny. {A} was awake. \"Don't tell,\" {A_he} whispered."),
    ("*", "love Anokid", "FEVER IN THE SECOND BED",
     "{B} woke at night to a body hot as a stove beside {B_him}. {A}'s shirt was soaked through, "
     "and when {B} pulled it up, on the ribs was a bite {A} had hidden since "
     "{map0}, {nd} ago, in {site0}, the teeth marks clear as a stamp. {B} did not "
     "say anything for a long time. Then {B} lay back down and held on."),
    ("*", "fri Anokid", "THE MEDIC'S LAMP",
     "The medic checked everyone's arms and necks after the raid on {map0}, as always, and {A} "
     "gave a perfect performance of a person with nothing to hide. {B} saw it from three "
     "metres off, and knew {A} too well to believe it. At night {B} found {A} "
     "behind the stable, pressing a rag to a bite from {site0}, {nd} old, and "
     "praying under {A_his} breath."),
    ("*", "Anokid", "A SMELL IN THE BUNKROOM",
     "{B} had been smelling it for a day without naming it, a sweetness under the sweat, "
     "like fruit gone off. Then {B} traced it to {A}'s bunk and found the leg "
     "bound in a strip of petticoat. The bite was from {site0} on {map0}, {nd} "
     "old, black and shining. {A} said it didn't hurt. That was the worst thing "
     "{A_he} could have said."),
    ("*", "sib Anokid", "SCRATCH, NOT BITE",
     "\"It's a scratch,\" {A} said, and for {nd} that was the story, from the day of "
     "{site0} on {map0}. {B} believed it right up to the morning {A} could "
     "not hold a spoon. The scratch was a bite with a ragged edge, hot and "
     "livid. {B} held {A}'s wrist and wished, wished, wished {A} "
     "had been a worse liar."),
    ("*", "par Anokid", "FOR THE CHILD'S SAKE",
     "{A} had hidden the bite so as not to be sent away from {B}. {B} understood "
     "that when {B} found it, on the back of the knee, from {site0}, "
     "{nd} old, wrapped in a sock. A parent hides a thing to stay near "
     "a child. {B} did not even have the heart to be angry."),
    ("*", "chi Anokid", "THE SHAKING HAND AT THE TABLE",
     "At supper {A}'s hand trembled so badly that the soup went over the rim. "
     "{B} took the spoon without a word and fed {A_him}, and the camp looked "
     "away. The bite was under the sleeve, from {site0} on {map0}, {nd} "
     "old. It would not heal. It had been going to turn {A} the whole time."),
    ("*", "love Anokid", "THE BITE UNDER THE RING",
     "{A} wore the ring on the bitten hand so nobody would look at it, and for {nd} "
     "nobody did. {B} noticed that the finger had swollen around the band, "
     "and when {B} tried to turn it, {A} flinched. The wound from {site0} "
     "had closed over the metal, red, hot. {B} did not take the ring "
     "off, ever."),
    ("W", "Anokid", "THE CHECK AT THE FOB GATE",
     "The FOB gate guards checked arms with torches, as the rule says, and {A} showed a "
     "scrubbed, healthy wrist. The bite was higher, under the shoulder-strap, from "
     "{site0} on {map0}, {nd} ago. It was {B} who noticed the dogs go quiet and "
     "press against {A}'s legs as they went past the checkpoint, whining low."),
    ("S", "Anokid", "THE PRAYER CORD TOO TIGHT",
     "{A} wore the prayer cord wrapped three times round the arm, tight, and told {B} it "
     "was for devotion. It was holding a bite shut, from {site0} on {map0}, {nd} "
     "old, which a cut-face Seraphite would have been shamed to show. {B} found "
     "it while helping with the evening washing."),
    ("*", "fri Anokid", "NOT SLEEPING",
     "{A} had not slept in two nights, and {B} found {A} on the roof at dawn with "
     "chattering teeth, shirt open, a livid bite on the shoulder from {site0}. "
     "\"I think I have a fever,\" {A} said, as though announcing the weather. "
     "{nd} of hiding it were written across {A}'s face."),
    ("*", "Anokid", "THE NIGHTMARE TALKER",
     "{B} had heard {A} talking in {A_his} sleep for days, strings of words with no shape. "
     "Then one night the words became clear: \"I'm sorry, I'm sorry, I was "
     "going to say.\" {B} lit the lamp, and found the bite from {site0}, "
     "{nd} old, and {A} awake, staring."),
    ("*", "sib Anokid", "A SHIRT BURNED IN THE STOVE",
     "{A} had burned the bloody shirt in the stove, and {B} had thought it a "
     "tidy habit. It had been the proof. {B} found the second shirt, the "
     "clean one, stiff under the armpit, and knew what was under it: "
     "the bite from {site0} on {map0}, {nd} old, and a clock "
     "that had been running the whole time."),
    ("*", "par Anokid", "THE BLUE VEINS",
     "The veins in {A}'s neck had gone blue and thick, and {A} had been tugging "
     "the scarf up to hide them. {B} pulled the scarf down gently at "
     "supper, in front of everyone, because {B} could not bear "
     "to go on guessing. The bite lay beneath it, from {site0} on {map0}. "
     "Nobody at the table breathed."),
    ("*", "love Anokid", "ONE MORE WEEK, ASKED ON A ROOF",
     "{A} told {B} the whole thing on the roof, quietly: the doorway at {site0}, "
     "the Runner, the little hot snap on {A_his} arm, {nd} of pretending. "
     "\"I wanted one more week,\" {A} said. \"Of this. Of you.\" "
     "{B} sat with {A_him} until the light grew, saying nothing, "
     "holding the bad arm like a thing that might be mended."),
    ("*", "fri Anokid", "COUGHING IN THE NIGHT",
     "{A} coughed in the night, a thin wet cough, and the next morning "
     "there were flecks of black in the handkerchief. {B} confronted "
     "{A} in the stable, and {A} undid {A_his} collar. The bite sat "
     "on the collarbone, from {site0} on {map0}, {nd} old. "
     "\"Don't make a scene,\" {A} said. \"Please.\""),
    ("*", "Anokid", "WHAT THE MEDIC DID NOT SAY",
     "The medic cut away the bandage and the medic's face did not change, which was the worst sign. {B} watched the "
     "medic look at the bite from {site0}, {nd} old, and at {A}, and then at {B}. The medic said \"Sit with {A_him},\" "
     "and put the scissors away, and did not say anything else."),
    ("*", "sib Anokid", "TWO WEEKS OF LAUGHING",
     "{A} had laughed more in those {nd} than in years, a bright, brittle "
     "laughter, and {B} had been glad of it. The bite on {A}'s hip was "
     "from {site0} on {map0}. It came out when {A} fell asleep at "
     "the table and the shirt rode up. {B} drew it down "
     "again and sat very still."),
    ("*", "par Anokid", "A GIFT WITH A TOO-LONG GOODBYE",
     "{A} gave {B} {A_item} the week before it came out, with a long speech, "
     "and {B} thought it odd. After, {B} understood. The bite from "
     "{site0} on {map0} had been {nd} under a bandage, and {A} "
     "had been settling accounts. Every last thing had a new "
     "owner by the time the fever arrived."),
    ("*", "chi Anokid", "A HAND IN THE DARK",
     "{A} came to {B}'s bunk at midnight and put a hot hand on {B_his} arm. \"I got bitten,\" {A} said, \"at {site0}, "
     "{nd} ago.\" It was said as simply as a child confessing a broken cup. {B} sat up and took {A} by both "
     "shoulders, and in the lamp's glow saw how bright the eyes were."),
    ("*", "love Anokid C", "A BITE SHOWN TO THE WRONG PERSON",
     "{A} showed the bite to {C} first, not to {B}, and {B} found out from {C_his} face. {A} said it was because {B} "
     "would not be able to stand it. It was a bite from {site0} on {map0}, {nd} old, and {B} stood it, as it "
     "happened, all of it, until the end."),
]

POOLS["bite.end"] = [
    ("*", "sib Anokid Bnokid", "THE ORCHARD IN THE LAST LIGHT",
     "{A} asked to go out to the orchard, and {B} walked {B_his} {A_rel} out there in the last of the light, "
     "slowly, the way you walk someone with a bad leg. They sat under the oldest tree. {A} named the "
     "three dogs they had owned in {A_from}, in order, and then asked {B} not to look away. {B} did "
     "not. It took one clean second, and {B} stayed until the stars were out."),
    ("*", "sib Anokid Bnokid", "THE LAST GAME OF CARDS",
     "They played one more hand of cards, {B} and {A}, on an upturned crate by the gate, and {A} won, as {A_he} "
     "always did. Then {A} stood and unlaced {A_his} boots and gave them to {B}. {B} took {A} behind the "
     "stable. When {B} came out {B_he} {B_was} carrying the boots, and the cards, and nothing else."),
    ("*", "par Anokid Bnokid", "A PARENT'S HAND ON THE BARREL",
     "{A} took {B}'s wrist and guided the muzzle to the right place, calmly, the way {A} had once guided a "
     "small hand over a pencil. \"Don't you shake,\" {A} said. {B} shook. \"Then count to three with me.\" "
     "They counted. {B} got only as far as two before the silence took over."),
    ("*", "par Anokid Bnokid", "THE LAST STORY AT THE BED",
     "{A} told {B} the story of the day {B} was born, again, with all the wrong details that {B} had "
     "learned to love, and {B} listened with {B_his} head on the blanket, the knife under {B_his} palm. "
     "The fever turned the story into nonsense about halfway. {B} waited for the end of "
     "the sentence, because {B_he} owed {A} that."),
    ("*", "chi Anokid Bnokid", "THE WHEELBARROW TO THE BACK FIELD",
     "{A} wanted it to be {B}. Nobody else would do. So {B} carried {B_his} {A_rel} to the "
     "back field in a wheelbarrow, since {A} could not walk, and talked about nothing, "
     "the crops, the roof. At the end of the row {A} said, \"Good.\" {B} "
     "pushed the empty barrow home."),
    ("*", "chi Anokid Bnokid", "THE BIRD IN THE PALM",
     "{A} carried a sparrow in {A_his} cupped hands all through that last afternoon, a stunned thing, "
     "which {A} had rescued from the cat. At dusk {A} let it go, watched it away, and turned to {B}. "
     "\"Now,\" {A_he} said. {B} took {B_his} {A_rel} by the shoulders, and held {A_him}, and it was quick."),
    ("*", "love Anokid Bnokid", "THE LAST DANCE IN THE KITCHEN",
     "They danced in the kitchen after the others had gone to bed, slowly, badly, to the sound of no music, "
     "{A}'s forehead hot against {B}'s collarbone. \"Now,\" {A} said, \"while I'm still me.\" {B} "
     "turned, and the lamp went out, and when it was lit again {B} sat on the floor with "
     "{A}'s head in {B_his} lap."),
    ("*", "love Anokid Bnokid", "ONE MORE SUNRISE",
     "{A} wanted to see the sun come up, so they waited on the roof, wrapped in one blanket, with "
     "the sky going grey and the first birds. {A} was shaking by then, in bursts, the cough "
     "wet. \"I can feel it behind my eyes,\" {A} said. The sun cleared the roofline. {B} did "
     "what {B_he} had promised, then, before it could turn."),
    ("*", "love Anokid Bnokid", "THE PROMISE KEPT IN THE KITCHEN GARDEN",
     "{B} had promised years ago, in a cellar in {A_from}, in the dark, with the Runners "
     "banging above: if one of us is bitten, the other. It had been a joke, almost. In "
     "the kitchen garden, among the late beans, {B} held {A}'s face in both hands and "
     "said, \"It's me,\" and kept the promise."),
    ("*", "love Anokid Bnokid", "WITHOUT A WORD",
     "They did not speak. {A} took off the ring and put it in {B}'s hand, and {B} "
     "closed the fingers over it, and they walked together out through the "
     "back gate and across the field to the tree line. It was very "
     "quiet. A single shot, afterwards. The watch on the wall looked "
     "at one another and did not turn around."),
    ("*", "fri Anokid Bnokid", "THE BET PAID",
     "{A} asked {B} to do it with the gun on the left, the one that never jammed, and to "
     "bury {A} facing the water. {B} said it was an odd thing to be fussy about. "
     "\"I'm fussy about all of it,\" {A} said, and grinned. They went down "
     "to the shore. {B} used the gun on the left."),
    ("*", "fri Anokid Bnokid", "THE HARMONICA PLAYED THROUGH",
     "{A} played {A_item} on the steps of the barracks all that last evening, wheezing, "
     "dreadfully out of tune, and the camp let it. When {A} stopped, {B} stood. "
     "\"I'll walk you,\" {B} said. {A} nodded. They walked slowly to the "
     "far wall, still arguing about the song."),
    ("W", "Anokid Bnokid", "THE RIFLE ON THE LEFT SHOULDER",
     "{A} insisted on a soldier's end, and so {B} borrowed the squad's good rifle and "
     "took {A} out beyond the dog run at dawn. {A} stood with {A_his} back "
     "straight and said \"Make it clean,\" and {B} said, \"Sir.\" It was the "
     "wrong rank. It was the only rank {B} could think of."),
    ("S", "Anokid Bnokid", "THE SERAPHITE WAY",
     "The Elders said it must be done in the old way, at the shrine, by the "
     "one who loved {A} best. {B} knelt with {A} in the grass before the "
     "Prophet's stone, and said the words over {A_him}, and when it "
     "was done the whole village whistled, one long note, and "
     "stopped together."),
    ("*", "sib Anokid Bnokid", "THE FIRST AND THE LAST OF THE FAMILY",
     "They were the last of the family from {A_from}, and {B} understood that this "
     "would make {B} the last of it by dusk. {A} said it first, and laughed, "
     "and {B} cried, and {A} said, \"Be useful and stop that.\" "
     "{B} stopped. Then {B} took the family blade, and did it."),
    ("*", "par Anokid Bnokid", "THE LAST NAME SAID",
     "{A} said {B}'s name over and over, very softly, in the last hour, like a "
     "thing being counted. {B} sat on the floor of the tool shed "
     "and answered every time. Near the end the name changed, "
     "became a name {B} did not recognise, {A}'s own "
     "mother's perhaps, and {B} answered to that one too."),
    ("*", "chi Anokid Bnokid", "THE SMALL KNIFE",
     "{A} had carried the same small knife for years, and put it in {B}'s hand "
     "now, handle first, like passing salt. \"You always said it was too "
     "sharp for me,\" {A} said. \"Be quick.\" {B} was not quick. {B} was "
     "as gentle as {B_he} had ever been, and it was done."),
    ("*", "love Anokid Bnokid", "KNEELING IN THE SNOW",
     "The snow had started, thick and slow, and {B} knelt in it with {A} "
     "in the lee of the wall, and neither of them spoke. {A} lifted {A_his} "
     "chin. \"It's all right,\" {A_he} said, \"it's quiet.\" It was. "
     "{B} knelt on in the snow for an hour with the white "
     "settling on both of them."),
    ("*", "fri Anokid Bnokid", "THE COLD TEA",
     "{B} made the tea the way {A} liked it, black, too strong, and set it on "
     "the step. {A} drank half. \"Let's walk,\" {A} said. The tea sat "
     "on the step until morning, and the cup grew a skin of dust, "
     "and no one touched it."),
    ("*", "sib Anokid Bnokid", "THE NEAREST FIELD, CALLED THE SAME ONE",
     "{A} wanted to go back to the field behind the house in {A_from}, which "
     "was a long way, so {B} took {A} to the nearest field instead, "
     "and said it was the same one. {A} knew it was not. {A} said "
     "it was close enough. {B} was glad of the dark."),
    ("*", "par Anokid Bnokid", "THE LAST FISHING TRIP",
     "{A} wanted to fish one more time, and {B} took {B_his} {A_rel} down to "
     "the flooded street with two lines and one hook. They sat for an "
     "hour and caught nothing. \"Good day,\" {A} said, and {B} nodded. "
     "Then {A} laid down the rod."),
    ("*", "love Anokid Bnokid", "THE MENDED SHIRT",
     "{A} wore the shirt {B} had mended the week before, the stitches uneven, "
     "and kept stroking the seam with a thumb. \"You're a terrible "
     "tailor,\" {A} said. {B} said it was true. \"Don't stop.\" "
     "{B} promised {B_he} would not."),
    ("*", "fri Anokid Bnokid", "THE LAST CIGARETTE",
     "{B} had one cigarette left, saved for a year, and gave it to {A} "
     "without a word. {A} smoked it on the wall, slowly, and "
     "blew rings at the moon. Then {A} ground it out and held "
     "out {A_his} hands, wrists together, like someone about to be bound."),
    ("*", "Anokid Bnokid", "THE HOURS BETWEEN",
     "{B} sat up with {A} through the long hours of the fever, and at the "
     "last they were both so tired that the thing seemed like "
     "sleep. It was done in the grey light, simply, and "
     "afterwards {B} found {B_himself} washing {B_his} "
     "hands in the horse trough, again and again."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "THE COUGH THAT WOULD NOT STOP",
     "{A} had been coughing for a week and swearing it was the damp. Then the cough brought up black, and {B} knew "
     "the colour, and so did {A}. The spores had been in {A}'s chest since the cellar at {map0}. That night {A} lay "
     "down on the bunk and asked {B} not to leave, and in the small hours something else looked out of {A_his} eyes. "
     "{B} did what a sibling must."),
    ("*", "par Anokid Bnokid", "WHAT THE LUNGS CARRIED HOME",
     "{A} had breathed the spores in the cellar of {site0} and carried them home inside, quiet, a "
     "slow bloom. By the fifth night the breathing in the bunk had turned to a rattle, and "
     "by the sixth to a click. {B} was already awake and already standing in the door, "
     "with the pipe, with tears running into {B_his} collar."),
    ("*", "chi Anokid Bnokid", "THE CHILD'S SIDE OF THE BED",
     "{B} sat watching {A} sleep, the way {B} had watched {A} as a baby, and saw the first thing: a fine "
     "silver thread at the corner of the mouth. {B} said {A}'s name very softly. {A} woke, and "
     "looked, and looked not quite right. {B} told {B_his} {A_rel} to close {A_his} eyes. {A} did."),
    ("*", "love Anokid Bnokid", "A BREATH THAT SMELLED OF ROT",
     "{A} kissed {B} goodnight and {B} noticed the sweetness of the breath, faint, wrong. By "
     "midnight the bunk shook. By two {A} was crying out in someone else's voice. {B} lit "
     "the lamp and saw the fur on the lips, the eyes. It was not a bite, it was the air. "
     "{B} cut the story short, and the night."),
    ("*", "fri Anokid Bnokid", "THE LAST GOOD HOUR",
     "{A} had been fine at supper, joking and cheerful, and by midnight was hot and cracking "
     "with it. {B} sat on the bunk edge, wiping {A}'s face, and talking, and watched "
     "the pupils slowly blur. When it came, it came all at once, like a switch, "
     "and {B} was already holding the thing that would end it."),
    ("*", "Anokid Bnokid", "THE BUNKROOM SHUT BEHIND",
     "{B} emptied the bunkroom with a lie about a leak, and bolted the door from the outside, "
     "and went in again alone. {A} was on all fours in the corner by then, "
     "clicking against the plaster. {B} had a blanket in one hand and a "
     "hammer in the other. {B} used the blanket first."),
    ("*", "sib Anokid Bnokid", "SOMETHING ELSE IN THE ROOM",
     "The sound woke {B}: a wet gurgle, a creak. {B} sat up in the dark. "
     "Across the room {A} was upright on the bunk with the head "
     "turned strangely, and the faint gold dust of spores sifting "
     "from the mouth. {B} said the old pet name, once. Then the "
     "lamp, then the hatchet."),
    ("*", "par Anokid Bnokid", "THE OLD BLANKET AND THE KNIFE",
     "{B} wrapped {A} in the old blanket first, the green one from {A_from}, and held "
     "{B_his} {A_rel} while the shaking passed through, and then did the "
     "other thing, with the knife, close and quick. The blanket was "
     "what {B} cried into afterwards. It still smelled faintly of "
     "{A}."),
    ("*", "love Anokid Bnokid", "THE CLICK IN THE WALL BETWEEN THEM",
     "{A} had asked to sleep in the stable, apart, because of the cough. {B} lay awake listening through the wall. "
     "The cough became a clicking. The clicking became a thud against the boards. {B} got up, took {A_item} down "
     "from its nail, and went out to the stable, and said {A_his} name in the doorway."),
    ("*", "chi Anokid Bnokid", "THE FINGERNAILS ON THE DOOR",
     "{A} locked {A_himself} in the cold-store when the shaking began, which "
     "was brave. {B} sat with {B_his} back against the door as "
     "the scratching started, softly, a pattern, a child "
     "knocking to be let in. {B} said \"I'm here,\" and kept "
     "saying it until the sound changed."),
    ("*", "fri Anokid Bnokid", "THE SPORE MASK ON THE PILLOW",
     "{A} had worn a mask for weeks, an honest cloth one, and slept with "
     "it on. The night it slipped, {B} was sitting with {A} and "
     "watched it happen: the breath, the gold. They laughed "
     "grimly. Within the hour, {A} was very bad. {B} "
     "stayed until the end of it, mask on, hand ready."),
    ("*", "sib Anokid Bnokid", "THE LAST ANSWER",
     "{B} asked {A} one question as the thing began, a question only the "
     "real {A} could answer: \"What did we call the dog?\" {A} "
     "said, \"Biscuit,\" and then said it again, wrong, and again, "
     "and then said nothing. {B} did what was needed, and "
     "said the dog's name out loud, to the empty room."),
    ("*", "par Anokid Bnokid", "THE BELT AND THE BEDPOSTS",
     "{B} belted {A}'s wrists to the bedposts at midnight, gently, as {A} "
     "had asked, and sat beside the bed holding {A_his} foot. "
     "The belts held until three. After that {B} did not "
     "remember much, only the cold of the hammer, "
     "and morning."),
    ("*", "love Anokid Bnokid", "THE LAST HYMN",
     "{A} sang to {B} through the long night, small songs and hymns, "
     "and by the early hours the singing had cracked in two. "
     "{B} held {A_his} hand through the changing, through the "
     "heat. The tune ended, mid-line, with a howl. "
     "{B} finished the line, in a whisper, and did the rest."),
    ("*", "Anokid Bnokid", "THE WALK AFTER MIDNIGHT",
     "{B} walked {A} out into the field when the fever began, past the "
     "gate and the dogs, because the camp should not hear it. "
     "{A} walked straight, and then not, and then fell, "
     "and {B} knelt in the wet grass and did what "
     "had to be done, with {B_his} own hands."),
]

POOLS["mercy.end"] = [
    ("*", "sib Anokid Bnokid", "THE THIRD NIGHT OF ASKING",
     "On the third night {A} stopped asking in jokes. The pain had been in the gut for a month, a hard lump the medic "
     "had pressed once and then covered with a sheet. {A} said {B}'s name, plainly, and then the thing that "
     "needed saying. {B} went out for water and came back with something else in the other hand. "
     "Afterwards {B} sat on the step until the first birds."),
    ("*", "par Anokid Bnokid", "THE LAST TIME TO TUCK THEM IN",
     "{B} tucked {A} in, tight at the shoulders, the way {A} had once done for a small {B}. \"You know "
     "what I'm asking,\" {A} said. {B} knew. The camp heard nothing in the night. In the morning "
     "the blanket was folded neatly at the foot of the bunk and {A} lay under the "
     "sheet with {A_item} on the chest."),
    ("*", "chi Anokid Bnokid", "A WHISPER THAT ASKED FOR SOMETHING",
     "The disease in the lungs had taken {A} down to a whisper, and one afternoon the whisper asked "
     "for something. {B} pretended not to understand, twice, and the third time said yes. "
     "Then {B} sat holding {B_his} {A_rel}'s hand until the sun left the window, and what "
     "followed, followed. {B} would never say how."),
    ("*", "love Anokid Bnokid", "THE NIGHT THE MORPHINE RAN OUT",
     "When the morphine ran out the screaming started, and {B} sat in the hall with {B_his} hands over "
     "{B_his} ears for an hour. Then {B} went in, closed the door, and sat on the bed. "
     "\"Yes,\" {A} said, \"yes, please.\" The door stayed shut until dawn. "
     "{B} came out with {B_his} sleeves wet to the elbow."),
    ("*", "fri Anokid Bnokid", "THE PROMISE FROM THE OLD DAYS",
     "{A} had made {B} promise in the QZ, long ago, in the dark of the checkpoint queue, "
     "and now {A} called it in. {B} said, \"Not yet.\" {A} said, \"Now.\" They "
     "argued until the lamp burned low, and then, abruptly, {B} stopped "
     "arguing. The camp learned of it at breakfast."),
    ("*", "Anokid Bnokid", "THE MEDIC LOOKED AWAY",
     "The medic left the dose on the table and went out to wash the "
     "instruments, which took a very long time. {B} understood. {B} "
     "knew what {A} had asked for, and what it would cost, "
     "and who would be blamed. {B} said a prayer, then, "
     "for the first time in years, and went in."),
    ("*", "sib Anokid Bnokid", "WITH THE WINDOW OPEN",
     "{A} asked for the window open, and the sound of the yard: the dogs, "
     "the pump, a boy whistling out of tune. {B} sat on the sill "
     "with {A}'s head in {B_his} lap, and they listened. When "
     "the boy stopped whistling, {B} did what {A} had begged "
     "for, and held on till the yard had gone quiet."),
    ("*", "par Anokid Bnokid", "THE WHISPER AT THE BEDSIDE",
     "At the end {A} whispered something to {B}, and {B} did not "
     "repeat it to anyone, ever. It was not a prayer, or a "
     "curse. It was an instruction, and {B} followed it, "
     "slowly, alone, with the shutters closed and the "
     "lamp turned low."),
    ("*", "chi Anokid Bnokid", "A LOAF SET BY THE BED",
     "{B} baked a loaf that morning, from the last flour, and set it by "
     "the bed still warm. {A} could not eat it, only smell it. "
     "That was the arrangement. They sat with the smell between "
     "them for an hour, and then {B} sent everyone away "
     "from the door."),
    ("*", "love Anokid Bnokid", "THE QUIET HOUSE",
     "{B} sent the others to the far field on an errand, and shut "
     "the camp up quiet as a house at Christmas. {A} had asked "
     "for it quiet. They lay side by side on the bed with the "
     "curtains drawn, and {B} read aloud from the only "
     "book left in camp, until the book was done."),
    ("*", "fri Anokid Bnokid", "THE OLD SOLDIER'S DEBT",
     "{A} had once carried {B} three kilometres on {A_his} back, wounded, "
     "and never mentioned it again. Now {A} asked for the debt to "
     "be paid, and nothing else was left to pay it with. "
     "{B} did it, and then went and told the leaders "
     "it was done, and nothing more."),
    ("W", "Anokid Bnokid", "THE DOG HANDLER'S WORD",
     "In the kennel yard, with a dog chain slack between them, {A} asked for one thing, a hand "
     "on {B}'s wrist, and {B} said \"On my honour.\" Behind the kennels, "
     "after dark, with a dog sitting quiet between them, {B} "
     "kept it. The dog howled once, long, when it was over, "
     "and then lay down."),
    ("S", "Anokid Bnokid", "THE PROPHET'S FORGIVENESS",
     "The Elders said pain was a path, and let {A} walk it a full week, and then "
     "{A} begged. {B} went to the shrine and asked the Prophet's "
     "forgiveness first, and after, and then went to {A}'s "
     "bedside with the cord in {B_his} hand, and the "
     "cheek-scars burning."),
    ("*", "sib Anokid Bnokid", "A WORD ABOUT THE DOG",
     "\"Look after the dog,\" {A} said. \"Do it now, before the fever "
     "comes for the rest.\" {B} said \"I will\" and meant it, "
     "though it was not the dog {A} had asked about. The "
     "rest took five minutes. The dog sat outside the "
     "door the whole time."),
    ("*", "par Anokid Bnokid", "THE SHEET PULLED UP",
     "{B} pulled the sheet up to {A}'s chin and smoothed it flat. {A} "
     "looked at the ceiling. \"It's all right,\" {A} said. "
     "\"You were a good one.\" {B} did not remember "
     "what happened after that, and was not meant to. "
     "The sheet was dry in the morning."),
]

POOLS["fade.ill"] = [
    ("*", "sib Anokid", "THE FEVER CHART ON THE WALL",
     "{B} chalked the fever on the wall above the bunk, one line a night, and the line climbed. By the sixth "
     "night it ran off the top of the plank. {A} lay with the cracked lips parted, and {B} dripped "
     "water in with a rag, a drop at a time, talking quietly about {A_from}. {A} went at "
     "dawn, between one drip and the next."),
    ("*", "par Anokid", "A LUNG FULL OF WATER",
     "The pneumonia had been a cough in October and a rattle by November, and now each breath was a bucket pulled up "
     "from a well. {B} propped {A} on three pillows and sat holding a bowl of steaming water under {A_his} chin. It "
     "did not help. It was something to hold. In the last hour {A} said {B}'s name and one word more, and the word "
     "was only \"warm.\""),
    ("*", "chi Anokid", "A WOUND THAT SMELLED SWEET",
     "The cut on {A}'s thigh had been small, a nail in a doorframe, and nobody thought. By the "
     "end of the week the leg was a tight, shining stranger and the smell of it filled "
     "the room. The medic had cut twice. {B} held the lamp and did not look away, "
     "and after the third cut there was nothing left to try."),
    ("*", "love Anokid", "THE SHARED PILLOW",
     "{B} moved onto {A}'s bunk when the sickness got bad, and slept with a "
     "cheek on the pillow beside {A_him}, breathing in rhythm with the "
     "rattle. When the rattle stopped, {B} woke. The bunk was warm "
     "a little longer than the body was. {B} lay on until it "
     "was not."),
    ("*", "fri Anokid", "BEANS AND A BASIN",
     "{B} fed {A} bean broth with a spoon, mopped {A_his} face, changed the basin, and talked about nothing, a "
     "rumour about the supply cart, the dog's litter. {A} laughed once, a ghost of the old laugh, and slept. The "
     "basin was the last thing {B} emptied, before the quiet came."),
    ("*", "Anokid", "THE MEDIC RAN OUT OF ANSWERS",
     "The medic stood at the foot of the bunk with the clipboard flat against {B}'s chest, as if shielding it. "
     "\"There is nothing more,\" {B} read. The words were blank. The infection had spread faster than the medic's "
     "stores. {B} took the empty clipboard and sat down beside {A} and put it, absurdly, under {A_his} hand."),
    ("*", "sib Anokid", "THE RIB THAT NEVER KNITTED",
     "{A} had broken a rib in the raid and had been working through it, and the splinter "
     "had gone in. The infection came up from underneath, slow, ruthless, the "
     "skin purple, the pain steady. {B} dragged the bunk to the window "
     "so that {A} could see the road, and {A} watched the road to the "
     "end, as if waiting for someone."),
    ("*", "par Anokid", "TEA WITH THE LAST OF THE HONEY",
     "{B} stirred the last of the honey into the willow-bark tea and "
     "held the cup to {A}'s mouth. {A} swallowed a little. \"That's "
     "good,\" {A} said. It was the last thing {A} said clearly. "
     "{B} set the cup aside, still warm, and sat on the "
     "floor with {B_his} head against the bed frame."),
    ("*", "love Anokid", "BLANKETS ON, BLANKETS OFF",
     "The fever swung. {A} burned, then froze, then burned, and {B} piled "
     "the blankets on and pulled them off by turns, in the dark, "
     "like a dumb ritual. The last time {B} pulled them off, "
     "{A} did not need any. {B} folded them one by one and "
     "put them back on the shelf."),
    ("*", "chi Anokid", "LETTERS FROM THE BED",
     "{A} dictated three short letters in the last week, to people in "
     "{A_from} who were surely dead, and {B} wrote them in tidy "
     "block letters and read them back. {A} nodded. {B} folded "
     "them into {A_item} and kept the bundle. They were "
     "never sent. They were the best things {B} owned."),
    ("*", "fri Anokid", "FOUR NIGHTS ON A STOOL",
     "{B} sat four nights on a stool beside the bunk and slept only in the "
     "gaps, chin on chest. On the fourth night {A} woke, clear-eyed, "
     "and asked for water, and for a moment {B} thought the "
     "fever had broken. It was only the last thing the body "
     "could do. By dawn the stool was a plain stool again."),
    ("*", "Anokid", "THE SMELL OF CAMPHOR",
     "The camp's last camphor was burned in a tin at the foot of the bed, "
     "and its sharp smell hung in the room long after. {B} "
     "would never smell it again without the tight chest and the "
     "small tin lid. {A} had gone quietly, in the middle of "
     "a sentence about nothing, with a hand on {B}'s sleeve."),
    ("*", "sib Anokid", "THE WALK TO THE PUMP",
     "{A} wanted to walk to the pump on the last afternoon, one more time, and {B} "
     "held {A_him} up the whole forty paces. {A} drank from the "
     "spout, spluttering. \"That's better,\" {A} said, and "
     "was carried back, and did not walk again."),
    ("*", "par Anokid", "A BIRTHDAY, MOSTLY",
     "It was {B}'s birthday and {A} knew it, though {A} had not "
     "been awake in two days. {B} found a tin of peaches "
     "under the pillow with a bow of string. {B} ate "
     "one slice, sitting beside {A}, and put the "
     "tin back where it had been."),
    ("*", "love Anokid", "LAUGHING AT THE LAST OF IT",
     "{A} laughed on the last night, at nothing, at a moth by the lamp, "
     "a moth in November, and {B} laughed too until it hurt. "
     "{A} held {B}'s hand very tightly. \"Look at that,\" {A} "
     "said. \"Tough little bastard.\" The moth was still "
     "there at dawn."),
    ("*", "chi Anokid", "THE ROUTINE OF THE BEDSIDE",
     "{B} had a routine, and the routine kept {B} upright: wash, water, turn, comb {A}'s hair. On the last morning "
     "{B} did all four and the hair, still, was warm. {B} washed the face again, and combed the hair once more, "
     "because the routine did not have a last step."),
    ("*", "fri Anokid", "THE MEDICINE FROM JACKSON",
     "Somebody swore a trader had medicine in Jackson, and {B} walked "
     "two days to find it and two more back, and the "
     "medicine arrived in {A}'s mouth a day too late. "
     "{B} sat in the yard with the empty vial "
     "turning it in the light until the cook "
     "took it from {B_his} hand."),
    ("*", "Anokid", "THE BUNK BY THE STOVE",
     "They moved {A} next to the stove for the warmth, and the whole bunkroom "
     "arranged itself around the bunk without being asked: no loud "
     "talk, boots in the corridor, a boy sent for wood every hour. "
     "{A} went in the middle of the night, and nobody woke, "
     "except {B}."),
    ("*", "sib Anokid", "TWO MAP LINES IN THE DUST",
     "{A} drew the road to {A_from} in the dust on the floor with a finger, "
     "and {B} sat on the other side of the drawing and "
     "answered the questions, left or right, how many bridges. "
     "The finger stopped halfway down the page. {B} "
     "finished the road for {A_him}, and walked "
     "it, in {B_his} head, all night."),
    ("*", "par Anokid", "THE SALT BLISTERS",
     "{A}'s mouth had cracked with the fever, and {B} salved it with grease from the kitchen and held {A_his} head. "
     "{A} looked at {B} for a long time, as if trying to memorise. \"You'll do,\" {A} said. {B} would remember it for "
     "years, that small, brusque verdict."),
    ("*", "love Anokid", "THE SPOON THAT STAYED",
     "After {A}'s funeral {B} found the spoon still in the bowl on the shelf, where it had been the whole last week, "
     "with a dried skin of broth in it. {B} washed the bowl with a brush and left the spoon in, and put it back on "
     "the shelf, and left it there."),
]

POOLS["fade.ill.kid"] = [
    ("*", "Akid kin", "THE PAPER BOATS ON THE SILL",
     "{A} folded paper boats in the last week, out of ration labels and the backs of old maps, and lined them along "
     "the sill in a fleet. {B} sat by the bed through every night, and each morning there were one or two more "
     "boats. The morning there were none, {B} sat with the fleet a long time, and then put the boats in a "
     "tin and carried them to the water."),
    ("*", "Akid kin", "NOT EVEN THE SUGAR CUBE",
     "{A} could not keep anything down any longer, not broth, not boiled water, not the sugar-cube from the cook. "
     "{B} held {A_him} anyway, every hour, and sang the only song {B_he} knew all the words of. "
     "{A}'s lips moved on the chorus. By morning the fever had burned out, and the song was "
     "still in the room."),
    ("*", "Akid chi", "THE LAST LOOSE TOOTH",
     "{A} had a loose tooth that week and wiggled it constantly with a thumb, and the whole "
     "camp had been waiting for it. It came out the night before the end. {B} found it "
     "in {A}'s palm, small as a grain of rice, and kept it, in a matchbox, with "
     "{A_item}, afterwards, for the rest of {B_his} life."),
    ("*", "Akid sib", "A LIAR AT THE END",
     "{A} told {B} that the fever was getting better, and that {B} should go and sleep, and "
     "that tomorrow they would go down to the river. {A} was a bad liar. {B} was "
     "a worse one, and said \"Okay.\" They both lay awake and pretended until "
     "it was dawn and the pretending was over."),
    ("*", "Akid kin", "THE DOG ON THE BED",
     "They let the camp dog onto the bed, against every rule, and it lay "
     "along {A}'s legs for three days without eating, breathing in time. "
     "{B} did not shoo it. When it was over the dog got up and walked out "
     "of the room and stayed outside the gate for a week."),
    ("*", "Akid kin", "THE GAME OF COUNTING WINDOWS",
     "{A} was too weak to talk by the end, so {B} played the counting game: how many "
     "windows in the old school, how many steps down to the cellar, how many "
     "dogs in the pack. {A} answered with blinks. The last question "
     "{B} asked had no answer, and {B} asked it softly, anyway."),
    ("*", "Akid chi", "WHAT A CHILD DRAWS",
     "{A} drew until the pencil would not stay in the hand: the camp, the wall, "
     "a long stick-figure line of everyone, all of them with large, careful "
     "hands. {B} pinned the pictures over the bunk afterwards. For years, "
     "people stopped at them, counting the stick-figures, finding "
     "themselves."),
    ("*", "Akid sib", "A BED SHARED, ONE LAST NIGHT",
     "{B} was told to sleep in the other room, and did not. {B} climbed into "
     "{A}'s bunk in the dark, careful, the way a kid does who knows it "
     "isn't allowed, and put an arm round {A_him}. The fever was "
     "so high it was like holding a hot loaf. In the morning "
     "{B} was the one who had to call for help."),
    ("*", "Akid kin", "SOUP WITH A FACE",
     "{B} made the soup into a face, a carrot nose, a pair of "
     "bean eyes, a smile of oil, and set the bowl in front "
     "of {A}. {A} laughed, once, an old laugh, and {B} "
     "nearly dropped the bowl. That laugh was all of it. "
     "{B} took the bowl away."),
    ("*", "Akid chi", "THE STORY WITH NO END",
     "{A} asked for the story about the fox, and {B} told it, and {A} said "
     "tell it again, and {B} told it again, and by the sixth "
     "telling the fox had learned to fly and gone to the moon. "
     "{A} was asleep by then. {B} went on, quietly, "
     "to the ending, until the dawn."),
    ("*", "Akid kin", "A BIRD IN THE WINDOW",
     "A real sparrow landed on the sill the day before {A} died, "
     "the first one in the camp all winter. {A} saw it. "
     "\"It's come to see me,\" {A} said, and {B} agreed "
     "that it must have. The sparrow stayed an hour. "
     "{B} remembered everything about it for good."),
    ("*", "Akid sib", "THE LONG WALK TO THE WINDOW",
     "{B} carried {A} to the window on the last morning, so {A} could see the yard and the washing line, the dogs, "
     "the open gate and the road. \"Big,\" {A} whispered, of all of it. {B} held {A} there until {A_his} weight "
     "changed, and went on holding {A_him}."),
]

POOLS["fade.starve"] = [
    ("*", "sib Anokid", "HALF A RATION IN THE OTHER BOWL",
     "{A} had been tipping half of {A_his} ration into {B}'s bowl for a month, and {B} had not noticed, "
     "or had noticed and let it be, which was worse. The day {A} fainted at the pump the cook "
     "stripped back the sleeve. The arm was a wrist and a bone. {A} lasted nine more days, "
     "refusing every spoon that was not matched."),
    ("*", "par Anokid", "BONES AT THE STOVE",
     "{A} gave the larger half to {B} every night and said it was already eaten. {B} believed it "
     "for weeks. Then {B} saw {A} stand up from the stove, and the way the knees folded, "
     "and understood. After that, every meal began with a quiet fight about the spoon. "
     "{A} won three out of four, and died in the fourth."),
    ("*", "chi Anokid", "A SMALL PARCEL OF FOOD",
     "{A} walked four kilometres each way to a hidden cache, to bring {B} a small parcel of "
     "tinned meat, and ate none of it. {B} found out when {A} did not get up. {B} "
     "sat at the bedside with the parcel in {B_his} lap. The tin was still sealed. "
     "{A} had carried it a long way, and not opened it."),
    ("*", "love Anokid", "THE SPLIT POTATO",
     "They had one potato between them, and {A} cut it in two with the knife, and "
     "{B} watched {A} cut the half for {B} larger. {A} said {A_he} had eaten {A_his} share "
     "earlier. It was not true. It was never true. {B} saw {A} "
     "sipping the cooking water and said nothing, until the end."),
    ("*", "fri Anokid", "THE BOOTS TRADED FOR BREAD",
     "{A} traded the good boots for a loaf of bread and gave the loaf to {B}, "
     "and walked barefoot on the cold floor until the toes went black. "
     "{B} did not find out where the boots had gone until the "
     "trader wore them into the yard. {A} was gone a week later."),
    ("*", "Anokid", "THE EMPTY LADLE",
     "The ladle came up empty the day {A} died, scraping the bottom of the "
     "pot, and the cook put it down and went outside. The camp ate "
     "what there was, a rind of something, a scrap of lard, and "
     "no one spoke. {A} had been the last in the queue "
     "for weeks."),
    ("*", "sib Anokid", "THE WINTER CHEWING",
     "{A} chewed on a strip of leather for the sound of it, the way "
     "{A} had on the road from {A_from}. {B} took the leather "
     "away and fed {A_him} broth, and {A} was angry, and "
     "ate. It was too late. The body had decided. "
     "The leather was still on the sill next day."),
    ("*", "par Anokid", "THE JAR OF SEED",
     "There was a jar of seed corn on the high shelf, and {B} could "
     "not stop looking at it. {A} had said no. The seed was "
     "for spring. Every night that week {B} lay beside {A} "
     "listening to the thin breathing, and the jar stayed "
     "where it was. In the spring, it sprouted well."),
    ("*", "chi Anokid", "FAMINE SOUP",
     "The famine soup was boiled bark and one onion, and {A} "
     "ladled it into {B}'s bowl first, every night, with "
     "a flourish, like a waiter. Then {A} sat very straight "
     "and said not hungry. {B} ate. {B} has not "
     "been able to taste an onion since."),
    ("*", "love Anokid", "A HAND ON AN EMPTY BELLY",
     "{B} laid a hand on {A}'s belly in the dark and felt it hollow, "
     "the skin like a drumhead. \"You said you ate,\" {B} "
     "whispered. \"I did,\" {A} said, \"I ate yesterday.\" "
     "They lay quiet. {A} did not see the next "
     "yesterday."),
    ("*", "fri Anokid", "THE GREEN LAST GRAIN",
     "The last grain in the camp store was half rotten, green at "
     "the edges, and {A} sorted it grain by grain on the table "
     "and gave the good ones to {B}. {B} refused. They sat "
     "at the table all night, shoving the little green "
     "heap back and forth."),
    ("*", "Anokid", "TOO WEAK FOR THE WALL",
     "{A} insisted on a turn at the wall though {A} could "
     "barely stand, since the camp was short of hands. "
     "{B} found {A} sitting against the parapet with the "
     "rifle across {A_his} knees and eyes closed. {A} "
     "had not fallen. {A} had sat down to rest."),
    ("*", "sib Anokid", "BRANCHES FOR THE STOVE",
     "{A} gathered wood for the stove all winter on legs that "
     "could not do it, and {B} found {A} one morning among "
     "the stack, laid out like another log. The wood was "
     "good and dry. It burned that night, and it was "
     "{B}'s own hands that fed it."),
    ("*", "par Anokid", "THE CANDLE BEFORE THE BREAD",
     "Before the last of the bread {A} lit a candle, a "
     "habit from {A_from}, and said grace in a language "
     "{B} did not speak. {B} said \"Amen\" anyway. {A} "
     "smiled. Two days later {B} lit the candle again "
     "over the empty plate."),
    ("*", "love Anokid", "SNOW IN THE PORRIDGE",
     "They ate snow melted with a pinch of salt and called it "
     "porridge, and {A} said it was the best thing {A_he} "
     "had had in years, and {B} agreed. It was a "
     "kind of joke. It carried them through the "
     "week, and then it stopped being one."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "A CHILD'S TIN CUP",
     "{A} carried a tin cup everywhere in the last weeks, and held it out politely at every door. The "
     "cook filled it with whatever there was, and {B} watched the line of water in the cup creep "
     "down as {A} sipped, hour on hour. The cup was still in {A}'s hand when the long sleep came."),
    ("*", "Akid kin", "THE BARK SOUP",
     "{B} made bark soup in the big pot and called it stew, and {A} played along, solemnly eating "
     "with the big spoon. \"More,\" {A} said, and {B} gave {A_him} the rest of {B_his} own. "
     "By the third week {A} could not hold the spoon. {B} fed {A_him} with it, and told {A_him} "
     "it was stew."),
    ("*", "Akid chi", "THE RING FOR TWO TINS",
     "{B} traded the wedding ring for two tins and the tins for ten days, and the ten days "
     "ran out. {A} lay in the bunk very light, very quiet, a bird made of paper. "
     "{B} lay beside {A_him} and sang to {A_him} every hour, and did not stop "
     "until there was no one to hear."),
    ("*", "Akid sib", "THE HALF-SANDWICH",
     "{A} held out half a sandwich, the last, to {B}, and {B} said \"I'm full.\" "
     "A lie both of them knew. They split it again and again, into crumbs, "
     "till a sliver of bread lay between them on the blanket, looked at "
     "and not eaten, a fortune neither could take."),
    ("*", "Akid kin", "THE LITTLE ONE'S STORY OF FOOD",
     "{A} described meals in the dark, endlessly, a feast of eggs and "
     "bacon and sugar, and {B} listened, nodding. \"What else?\" {B} "
     "would say. \"Pancakes,\" {A} said. \"A mountain of them.\" "
     "{A} fell asleep describing syrup. {B} did not move "
     "for hours."),
    ("*", "Akid chi", "THE PLATE LEFT OUT",
     "{B} still set a plate out for {A}, every night for a week, with a crust "
     "on it, and the camp let {B} do it. The mice took the crust. "
     "{B} replaced it, patiently, as though it were a "
     "religion."),
    ("*", "Akid sib", "A SNOWFLAKE ON THE TONGUE",
     "{A} stuck out {A_his} tongue to catch a snowflake in the yard "
     "on the last day, and {B} held {A_his} sleeve to keep "
     "{A_him} from toppling. \"It tastes like nothing,\" {A} "
     "said. {B} said that was how you knew it was "
     "the good kind."),
    ("*", "Akid kin", "THE LAST APPLE CORE",
     "The last apple core in the camp was chewed down to the pips by {A}, "
     "and the pips were saved in a twist of paper by {B}. In "
     "spring {B} planted all five of them in a row "
     "behind the stable. Two came up. Everyone "
     "knew why they were there."),
]

POOLS["fade.elder"] = [
    ("*", "Aelder", "THE LAST WINTER IN THE OLD COAT",
     "{A} had worn the same coat since before the outbreak, a tweed thing with leather elbows, and "
     "would not be parted from it in the last cold. {B} tucked it round {A}'s knees and listened to "
     "stories of the old world, of trains and radios and a woman in {A_from} who sold "
     "peaches. By morning the coat had one more story in it."),
    ("*", "Aelder", "A VOICE FROM BEFORE",
     "{A} was the last in camp who remembered a world with traffic lights, and spoke of them "
     "on the last night in a thin rapt voice. \"Red, then green, then amber,\" {A} said. "
     "\"Everyone waited.\" {B} sat with the lamp turned low and asked what they had waited "
     "for, and {A} said, \"Nothing. That was the wonder of it.\""),
    ("*", "Aelder", "THE QUIET OLD HANDS",
     "{A}'s hands had mended every boot in {camp}, and on the last day lay "
     "still on the blanket, spotted, the knuckles huge. {B} took one and "
     "turned it over and remembered the shape of every stitch. "
     "The camp lined up at the door, one by one, "
     "each with a pair of boots to show."),
    ("*", "Aelder", "THE GOODBYE TO THE SEASONS",
     "{A} had asked to see the first snow, and it came the night before the end. "
     "{B} propped {A} at the window and wiped the glass with a sleeve. "
     "\"Twenty-five of them,\" {A} said, \"since the world broke.\" "
     "{A} counted them off on the fingers of the one good hand, "
     "slowly, and lost count, and smiled."),
    ("*", "Aelder", "A BAG OF PEBBLES",
     "In {A}'s pocket {B} found a bag of pebbles, smooth grey river ones, "
     "one for each person {A} had buried. There were forty-one. "
     "{B} tipped them out on the blanket and counted. "
     "Then {B} added one more from the yard, "
     "and no one said whose that was."),
    ("*", "Aelder", "WHAT THE CHILDREN ASKED",
     "The children of the camp filed in to say goodbye to {A}, and "
     "asked the questions children ask. Did it hurt. Where do "
     "you go. {A} answered each, gravely, and when the "
     "last had gone, closed {A_his} eyes. {B} swore "
     "that it had been rehearsed."),
    ("*", "Aelder", "THE LAST RECIPE",
     "{A} dictated the recipe for the camp's winter bread to the cook on the last "
     "night, and corrected the cook's notes with a bony finger. \"Too "
     "much salt.\" The cook cried. {B} sat in the corner "
     "and watched {A} die correcting things."),
    ("*", "Aelder", "THE OLD DOG AT THE FOOT",
     "{A} and {A_his} old dog were the two slowest members of the camp, and "
     "they went within a day of each other. The dog first. "
     "{A} said \"Well, that's that,\" to the empty room "
     "and, in the morning, {B} found the pair of them, "
     "bed and basket, side by side."),
    ("*", "Aelder", "THE CHAIR BY THE WINDOW",
     "{A} sat in the chair by the window every day for years, watching the "
     "yard, and the chair went on facing the yard after {A} was gone. "
     "{B} did not move it. Neither did anyone else. "
     "A sparrow sat on the back of it the "
     "following spring."),
    ("*", "Aelder", "A LIFE IN THE ORDER IT HAPPENED",
     "On the last night {A} told {B} the whole of it, in order, "
     "from {A_from} to the camp: the schools, the quarantine "
     "zone, the long walk, the children lost and the "
     "children kept. It took until the lamp "
     "guttered. {B} did not interrupt once."),
]

POOLS["lone.lost"] = [
    ("*", "C Anokid", "NOBODY WAITED UP",
     "Nobody waited up for {A}, which was the sad part {C} noticed first. The raiders came back from {map} in the "
     "dusk, tired and loud, and it took until the bowls were handed round for anyone to say what was "
     "wrong with the count. {C} went to the bunk by the door, the one with {A_item} hung beside it, "
     "and sat on it a while, so that someone at least had."),
    ("*", "C Anokid", "THE BOOTS BY THE DOOR",
     "{A}'s boots stood by the door long after the raid on {map}, and {C} kept stepping round them. Nobody knew "
     "whose job it was to move them. In the end {C} did, on the fourth morning, and found a folded note in the left "
     "one: a list of tools {A} had borrowed and from whom. {C} returned every one, and told each owner why."),
    ("*", "C Anokid", "A NAME ON THE ROLL",
     "{C} read the roll after the raid on {map} and stopped at {A}'s name. Nobody had seen "
     "{A_him} fall. Nobody had seen {A_him} leave. The roll was only ink on a rag, but "
     "{C} could not bring {C_himself} to strike the line. It stayed there for weeks, "
     "and for weeks the camp counted round it."),
    ("*", "C Anokid", "THE BAG BY THE GATE",
     "{A}'s pack stayed by the gate where the scouts had dropped it, with the strap "
     "broken and {A_item} sticking out of the flap. {C} looked at it every morning "
     "on the way to the pump. A week after {map}, a newcomer asked whose it was, "
     "and {C} had to think for a second before answering."),
    ("*", "C Anokid", "BEANS FOR THE ABSENT",
     "The cook set aside a portion for {A} out of habit, three nights running, "
     "and {C} ate it on the third night so it would not spoil. It was a small "
     "betrayal, and {C} apologised to the wall. The raid on {map} had taken "
     "{A_him}, and the beans had to go somewhere."),
    ("*", "C Anokid", "THE LAUGH FROM THE ORCHARD",
     "{C} still heard {A}'s laugh from the orchard sometimes, in the "
     "evenings, and turned, and found only the wind in the trees. "
     "{A} had gone out on the raid to {map} with {A_item} and "
     "not come back. The laugh, {C} decided, was permitted "
     "to stay."),
    ("*", "C Anokid", "A DOG THAT WAITED",
     "The camp dog sat at the gate each dusk for days after the raid on {map}, "
     "watching the road for {A}. {C} sat with it, once, for an hour, "
     "and decided that it knew things the camp did not. "
     "When the dog finally gave up, {C} did too, and "
     "wrote {A}'s name on the wall."),
    ("*", "C Anokid", "THE STORY NOBODY FINISHED",
     "{A} had been telling a long story about {A_from} to anyone who "
     "would listen, and had died, or vanished, on {map} halfway "
     "through. {C} had heard the beginning. Now {C} told it to "
     "the others, with the ending {C} invented, and in "
     "the end it was better than the original."),
]

POOLS["lone.walkout"] = [
    ("*", "C Anokid", "A BUNK STRIPPED CLEAN",
     "{A} went in the night, taking nothing, and {C} found the bunk stripped to the boards and swept. "
     "Nobody had known {A} well enough to say why. {C} stood in the doorway wondering what "
     "sort of person leaves a place so tidy, and thought it was a kind of manners, and a "
     "kind of despair."),
    ("*", "C Anokid", "THE GATE LEFT AJAR",
     "In the morning the gate stood a hand's breadth open, and {C} followed the prints down "
     "the road as far as the first bridge. They were {A}'s prints. They did not turn back. "
     "{C} came home and told the watch to close the gate, and then, on second thought, to "
     "leave a lamp burning beside it."),
    ("*", "C Anokid", "THE LAST SHARE OF BREAD",
     "{A} left the whole share of bread untouched on the shelf with a scrap of rag on "
     "it, a signal to the next person: take it. {C} took it. {C} wished, later, that "
     "{C_he} had not, but at the time it had seemed what {A} had wanted. "
     "The camp was hungry, and {A} had known it."),
    ("*", "C Anokid", "NOT A WORD TO ANYBODY",
     "{A} said goodbye to no one. {C} worked it out afterwards from the small "
     "things: {A_item} given away, a debt paid, the dog fed twice. A "
     "person who is leaving puts a house in order. {C} said nothing "
     "of it to the others, and let them assume {A} had gone "
     "foraging."),
    ("*", "C Anokid", "THE LONG WALK HOME",
     "People said {A} had gone back to {A_from}, a long way, and {C} chose "
     "to believe it. {C} marked the days on the wall, because it "
     "seemed rude not to. When the days reached a hundred, "
     "{C} took the marks down, and the wall was cleaner "
     "than it had been."),
    ("*", "C Anokid", "A SONG ON THE ROAD",
     "{C} heard {A} on the road that night, humming, walking away, and "
     "did not call out. It would be the thing {C} remembered. A "
     "tune, a pace, a lamp left behind. {C} was not sure that "
     "{C_he} {C_was} wrong, even now, to have kept silent."),
    ("*", "C Anokid", "AN EMPTY CHAIR AT THE FIRE",
     "{A} left a chair empty at the fire, and the camp left it empty "
     "too, for a month, till a visitor from the next valley "
     "sat in it without a second thought. Nobody told the visitor "
     "otherwise. {C} watched the visitor, and was surprised by "
     "how little it hurt."),
    ("*", "C Anokid", "THE KNIFE ON THE TABLE",
     "On the table {A} left a good knife, honed, and {C} took "
     "it as a gift. The camp had no more than twelve of "
     "its kind. {C} used it for years, and only once, "
     "cutting bread, did {C} think about the hand "
     "that had last sharpened it."),
]

POOLS["lone.attack"] = [
    ("*", "C Anokid", "A NAME SAID TWICE AT THE WALL",
     "When the {enemy} had gone, {C} walked the wall with a lamp and said the names of the dead, "
     "{A} among them. There was no one to tell it to. {A} had had no one in camp, and "
     "so {C} said the name twice, once for {A} and once for whoever should have. "
     "The watch looked away and let {C} finish."),
    ("*", "C Anokid", "THE GATE POST WITH A MARK",
     "{A} had fallen at the gate, and {C} cut a notch into the post at the height of "
     "{A_his} head, for no one else would. Someone asked what the notch was for. "
     "\"A friend,\" {C} said, which was a stretch, and then, because it "
     "was true, \"A neighbour.\""),
    ("*", "C Anokid", "NOBODY CAME FOR THE BODY",
     "The {enemy} had gone and the dead were laid in a row, and each had someone bending over them "
     "except {A}. {C} stepped in. {C} closed the eyes, folded the hands, took {A_item} "
     "for the keeping, and sat with {A} through the night. It was not much of a "
     "vigil, but it was a vigil."),
    ("*", "C Anokid", "THE ONE WITH NO ONE",
     "{A} had been a quiet one, the sort who ate at the end of the bench, and in the "
     "attack {A} stood at the gate and did not run. {C} had never exchanged a "
     "hundred words with {A_him}. Afterwards {C} found {C_himself} telling "
     "everyone who would listen that {A} had held the line."),
    ("*", "C Anokid", "A BOWL ON THE GRAVE",
     "The camp buried {A} behind the stables with the rest of the day's dead. "
     "There was no family to leave a gift, so {C} left a bowl of "
     "the evening stew, still hot. A dog drank it. {C} thought "
     "it fitting, for {A} had always liked dogs."),
    ("*", "C Anokid", "THE GAP IN THE YARD LINE",
     "Next morning the yard drill had a gap in the line where {A} used to stand, "
     "and nobody closed it. {C} stood at the end looking at it. A boy "
     "stepped into the gap, and {C} nearly said something. Then "
     "{C} did not, because the line needed filling."),
    ("*", "C Anokid", "BLOOD ON THE WATER BARREL",
     "The water barrel by the gate still had {A}'s handprint on the rim, "
     "dried brown, three fingers and a thumb. {C} could have wiped "
     "it off. {C} left it for a week, and each morning drank "
     "from the barrel on the other side."),
    ("*", "C Anokid", "THE BUGLE THAT NOBODY BLEW",
     "There was a bugle in the camp, a battered one, and {A} had been "
     "the only one who could play it. After the {enemy} came, "
     "{C} took it up the wall and tried a note. It was awful. "
     "It was also, unmistakably, for {A}."),
]

POOLS["lone.bite"] = [
    ("*", "C Anokid", "A DEED DONE AT DAWN",
     "{A} was bitten on {map}, and {C} was the one who saw, and the one who "
     "did what had to be done, in the cold light behind the stable. It "
     "was a duty, not a friendship, and {C} would never be asked "
     "about it. {C} took {A_item} to be sure someone would."),
    ("*", "C Anokid", "THE SLEEVE THEY SAW",
     "{C} saw the sleeve rise as {A} reached for the bread, and the "
     "bite beneath it, a week old and black. {C} said nothing for "
     "an hour. Then {C} said it to the medic, quietly, and "
     "{A} looked at {C} across the fire with something "
     "that was not anger."),
    ("*", "C Anokid", "A FEVER NOBODY WANTED TO NAME",
     "It was {C} who suggested the fever might be the other thing. The "
     "camp had known {A} a few months; nobody wanted to ask for "
     "the arm. In the end {A} rolled up the sleeve without "
     "being asked, calmly, and showed them {map}'s mark."),
    ("*", "C Anokid", "TO THE FIELD",
     "{C} took {A} out to the field behind the camp at dusk. The "
     "camp watched them go, and the camp heard one shot. "
     "{C} came back alone and washed at the pump for a "
     "long while, and then asked for food."),
    ("*", "C Anokid", "THE QUIET HAND",
     "{A} asked for {C}, of all the camp, because {C} had kept {A_his} secret. {C} did not know why that counted as "
     "trust. It did. {C} did the thing, and took {A_item} home, and the secret went with it."),
    ("*", "C Anokid", "A BITE SEEN TOO LATE",
     "By the time anyone saw the bite on {A}'s ankle it had "
     "gone up the leg like a vine. {C} held the lamp while "
     "the medic looked. \"Tonight,\" the medic said. {C} "
     "sat outside the door, because someone had to."),
    ("*", "C Anokid", "THE DOGS KNEW FIRST",
     "The dogs had been uneasy around {A} since the raid at {map}, and {C} "
     "had told the handler so, and the handler had shrugged. "
     "Two days later the dogs were proved right, and {C} "
     "had to be proved right too, by the stable wall."),
    ("*", "C Anokid", "A LETTER FOR NOBODY",
     "{A} wrote a letter before the end, on the back of a ration card, "
     "and gave it to {C} to hold. It was addressed to no one. "
     "{C} read it once, and then burned it, and the "
     "ashes were pale in the stove."),
]

POOLS["lone.ill"] = [
    ("*", "C Anokid", "A BUNK NOBODY SAT BY",
     "{A} died of the winter fever with no one to sit by the bunk, and so {C} did, an hour in the evenings, "
     "bringing the soup that nobody else had thought to bring. {A} said very little. At the end {A} "
     "said \"Thank you for the soup,\" and {C} said it was only soup, and it was not."),
    ("*", "C Anokid", "THE SCRAP OF A HYMN",
     "{C} did not know {A} well, and learned it in the last week. {A} hummed a tune "
     "from {A_from}, again and again, and {C} learned it by ear. At the end "
     "{C} hummed it back. {A} smiled, as if recognising "
     "a very old friend."),
    ("*", "C Anokid", "SOUP FROM THE POT",
     "The medic gave {A} three days. {C} was the one who brought broth "
     "for each. On the third night {C} sat very late, and in the "
     "morning went and told the cook that the pot could be "
     "smaller now, and was ashamed of saying it."),
    ("*", "C Anokid", "THE LAST INVENTORY",
     "{A} gave away everything in the last week, {A_item} to a kid, "
     "the boots to the cook, the blanket to {C}. {C} protested. "
     "{A} was firm. \"It's only wool,\" {A} said, and died "
     "wrapped in nothing, and {C} wrapped in the wool for "
     "the rest of the winter."),
    ("*", "C Anokid", "A COUGH ON THE LONG WALL",
     "{A} coughed through every night of the autumn, a long "
     "lonesome sound along the wall, and {C} had stopped "
     "hearing it by October. When it ended, {C} was the "
     "only one who woke. That silence was what stayed."),
    ("*", "C Anokid", "A STRANGER'S GRAVE, WELL MADE",
     "Nobody had known {A} before the camp, and {C} dug the grave "
     "square, deep, with a spade from the shed, because "
     "a person should be buried properly whoever they were. "
     "The camp stood round, uneasy. {C} said a few words "
     "about {A_from}, which were all {C} knew."),
    ("*", "C Anokid", "THE LAST DOSE",
     "There was one dose of medicine in the box and {A} and another "
     "were sick. The medic chose. {C} stood by, and saw how the "
     "decision cost, and did not speak. {A} died the next "
     "morning, and {C} carried the empty box out."),
    ("*", "C Anokid", "THE BED THAT STAYED WARM",
     "The bunk was still warm when {C} came to strip it, and "
     "{C} stood for a minute with a hand flat on the "
     "blanket. Nobody had loved {A}, perhaps. Nobody "
     "had hated {A_him} either. The bunk was given "
     "to a newcomer that night."),
]

POOLS["lone.starve"] = [
    ("*", "C Anokid", "THE RATION CARD ON THE TABLE",
     "{A} had skipped meals for a week, and the camp thought it was pride. When {A} fell at the "
     "pump, {C} knelt, and looked, and saw a pair of wrists like twigs. {C} fetched food "
     "from the cook, too late, and {A} turned {A_his} face to the wall and said it was fine. "
     "It had never been."),
    ("*", "C Anokid", "A SHARE GIVEN AWAY",
     "{C} finally understood where {A}'s share had been going, when the "
     "kid by the stove, round and rosy, ate a second helping. {A} was "
     "asleep by then, and did not wake. {C} sat down with the "
     "child and told {C_him} to remember who gave it, and "
     "the child, understanding nothing, nodded."),
    ("*", "C Anokid", "CRUSTS IN A POCKET",
     "In {A}'s pocket {C} found crusts, a dozen, saved from every meal, "
     "dry as stone. They had not been eaten. {A} had meant "
     "to give them to someone, and had forgotten, or "
     "been too weak to. {C} gave them to the dogs, "
     "and said so aloud, for {A}."),
    ("*", "C Anokid", "THE LAST TURN AT THE WELL",
     "{A} insisted on drawing water the last morning, as if "
     "it were any day. {C} watched from the doorway, "
     "unable to help without insulting {A_him}. The bucket "
     "came up full. {A} set it down, and sat down "
     "beside it, and stayed."),
    ("*", "C Anokid", "A BONE FOR BROTH",
     "The only bone in the camp went into the pot for the "
     "children, and {A} gave up {A_his} bowl so that "
     "they could have the marrow. {C} watched it happen "
     "and said nothing, then or later. The kids "
     "grew a little. {A} did not."),
    ("*", "C Anokid", "THE ONE WHO NEVER ASKED",
     "{A} would not ask for more, ever, and so did not get more, ever. "
     "{C} had seen it for months and kept meaning to bring it "
     "up with the cook. When the day came, {C} did the "
     "asking for {A}, aloud, in front of the whole mess, "
     "and it was too late for the soup."),
    ("*", "C Anokid", "THE RINGS ON THE WATER",
     "{A} stared into the water barrel for an hour the last "
     "evening, watching the rings from a dripping tap. {C} "
     "sat with {A_him}. Neither spoke. When the last "
     "ring faded, {A} closed {A_his} eyes, and "
     "{C} sat on."),
    ("*", "C Anokid", "AN EMPTY HUNGER-WINTER BOWL",
     "{A}'s bowl was found on the shelf in spring, clean, "
     "tilted to dry. {C} filled it with the first greens "
     "from the garden and set it on the grave. A "
     "pair of sparrows came, and {C} was "
     "surprised to find that it helped."),
]

POOLS["gone.search"] += [
    ("*", "Anokid Bnokid", "THE CHALK ARROW THAT STOPPED",
     "{B} found {A}'s old trick of leaving arrows in chalk on the doorframes of {map0}, and followed them from "
     "{site0} through four buildings and a cellar. The fifth doorframe held no arrow, only a long scrape where "
     "the chalk had been dragged sideways. {B} stood in that doorway for a good while, holding the stub "
     "of chalk {B_he} had found on the stair."),
]
POOLS["gone.found.enemy"] += [
    ("S", "love Anokid Bnokid", "THE PATCH THEY LEFT BEHIND",
     "{B} found {A} at {site0} with a WLF patch stitched to the chest through the skin, thread and all, "
     "and the scarred cheeks stripped of their colours. {B} cut the stitches out with the point of "
     "a knife, patiently, one by one, and washed the wounds, and said the prayer for the faithful "
     "dead as many times as there were stitches."),
]
POOLS["bite.hidden"] += [
    ("*", "par Anokid", "A SMILE ON THE WRONG SIDE OF THE FACE",
     "{A} had been smiling too much for {nd}, a stiff, lopsided thing, and {B} had put it down to "
     "nerves after {map0}. Then the right side of {A}'s face stopped moving with the left. "
     "{B} pulled the collar aside and found the bite from {site0}, under the jaw, a purple "
     "bruise the size of a palm, hot as a coal."),
    ("*", "sib Anokid", "THE CUT BOOT",
     "{B} saw {A} slit the side of a boot at night with a knife, to make room for a swollen foot, "
     "and said nothing, because {B} was tired. In the morning the bandage was black. The bite "
     "was from {site0} on {map0}, {nd} ago. {A} had been walking on it every day, "
     "in line, at the pump, at the wall."),
]
POOLS["bite.end"] += [
    ("*", "par Anokid Bnokid", "THE QUILT ON THE BACK STEP",
     "{A} asked for the quilt from home, and {B} fetched it from the chest and spread it over {A_his} knees on the "
     "back step. They sat in the late sun, not speaking, until the shaking began in {A}'s hands. \"Now,\" {A} said, "
     "and put the quilt into {B}'s arms. {B} did it, and wrapped the quilt round {A}, after."),
]
