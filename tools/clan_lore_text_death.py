"""Death pools for the clan journal (lore v2): the day someone does not come back, the search, what is found, what is done
with the body, the camp attacked, bites hidden and ended, sickness, hunger, the old and the young, and deaths nobody was bound
to. A is always the dead, B the one bound to A, C a third camp member. Rows are (scope, req, HEADLINE, body); placeholders
are listed in re/clan-lore-1208/SPEC.md. Every row is a small scene: hands, one sharp detail, and the bond between A and B."""

POOLS = {}

POOLS["gone.missing"] = [
    # ---- par: A is B's parent
    ("*", "par Anokid", "TWO BOWLS",
     "{B} set out two bowls at dark, as {B_he} {B_does} every raid night, and ate from one. The other grew a skin. "
     "{B} told the cook {A} was holed up on {map} waiting out a patrol, and the cook nodded like a person at a lie "
     "they'd like to share."),
    ("*", "par Anokid", "COUNTING THE GAPS",
     "{B} stood at the gate until the watch said go inside, then stood a bit further back and counted the gaps "
     "between barks on the road to {map}. {A} taught {B_him} that the gaps tell you what's out there. They were "
     "long. {B} kept counting."),
    ("*", "par Anokid", "THE BOOTS WEREN'T BY THE DOOR",
     "{B} woke at four because the other bunk was still made and {A}'s boots weren't by the door. {B} went up on the "
     "wall to ask who'd seen the party from {map} come in. The boy on duty couldn't look at {B_him}. \"They're still "
     "straggling.\" Not all were."),
    ("*", "par Anokid", "TWO PEOPLE HELD {B} BACK",
     "{A} is overdue from {map}, and {B} wanted to go out after {B_his} {A_rel} in the dark and had to be held back "
     "by two people while {B_he} argued. {A} has walked out of worse than {map}, {B} said. {A} walked out of "
     "{A_from} with a bad hip and no shoes. It's all true, and it's why nobody let go. We go at first light."),
    ("*", "par Anokid", "AN EMPTY HOOK",
     "{A}'s gear came back with the party, canteen, gloves, {A_item}, and now hangs on the hook by the door. {A} "
     "didn't come back. {B} hung {B_his} own things beside the empty hook, then wiped the dust off the nail for no "
     "reason {B_he} could give."),
    # ---- chi: A is B's child (A is grown: Anokid)
    ("*", "chi Anokid", "A WATCH ON THE WALL",
     "{B} did this once before, when {A} was ten and went missing for a night in the stacks at {A_from}. That ended "
     "with a switch and a hug. Tonight {B} climbed the wall at {camp} with the same switch in {B_his} head and "
     "watched the road to {map} until the sky went grey, rehearsing the shouting {B_he} meant to do. I brought tea "
     "and a coat up at two. {B} took both without looking at me. {A} is grown and a good fighter, and I've told {B} "
     "so, and it helps nobody. We know."),
    ("*", "chi Anokid", "THE CHAIR WITH THE SHORT LEG",
     "At the evening meal {B} kept looking at the chair {A} always takes, the one with the short leg {A} never fixed "
     "because the wobble helps {A_him} stay awake. Somebody pushed a bowl across to it out of habit and pulled it "
     "back. {B} said nothing, finished {B_his} food, and didn't leave the table till it was cleared. {A} didn't come "
     "back from today's run. We send out at first light. I'm telling you now so nobody's surprised."),
    ("*", "chi Anokid", "{A}'S BUNK",
     "{B} sat on the edge of {A}'s bunk and went through the blanket roll the way {B_he} used to go through {A_his} "
     "school pockets, looking for proof of mischief. Spare socks, {A_item}, a drawing of the gate. Nothing else. {B} "
     "told the wall the raiders from {map} would be in by midnight. {B} didn't look up when the door opened for the "
     "others."),
    ("*", "chi Anokid", "SOUP ON THE SILL",
     "{B} made {A}'s favourite soup and set it on the sill to keep warm. It stopped being warm. The raiders came in "
     "from {map} without {A}. {B} said, \"I'll keep it a bit longer,\" and carried the pot back inside."),
    ("*", "chi Anokid", "WHAT THE SCOUT CARRIED IN",
     "The scout who came in last from {map} had {A_item} in both hands, and it was {A}'s. {B} saw it from across the "
     "yard and knew what a person carries in like that, held out front, like something that might wake. \"Found it by "
     "the wall at {map},\" the scout said. \"That's all, {B}. That's all there was.\" I stood next to {B} and couldn't "
     "say a thing. Then I sent for the medic and for tea, because those were the two things I could do."),
    # ---- sib
    ("*", "sib Anokid", "THE SECOND SPOON",
     "{A} and {B} have shared one spoon since {A_from}. It hangs on a cord round {A}'s neck, so tonight {B} ate with "
     "{B_his} fingers. {B} sat by the gate and talked to the empty place at {B_his} side about the raid, as though "
     "{A} were just late. The watch let {B_him} talk. {A} isn't dead. {A} is late. I'm putting that in the book so "
     "it's on record."),
    ("*", "sib Anokid", "{B} IS COMPOSING AN APOLOGY",
     "{B} and {A} fought this morning over a boot, a stupid fight, and {B} said something about {A}'s laziness and "
     "{A} said something back. When the party from {map} came in one short, {B} was already composing the apology, "
     "word by word, the way you do for somebody who's still going to be there to hear it. I told {B} to keep every "
     "word. {A} will want to hear all of it."),
    ("*", "sib Anokid", "A RED SCARF",
     "{B} went down the line of returning raiders at the gate, lifting hoods, looking for {A}'s red scarf, and "
     "lifted every hood twice. The last man in took {B}'s wrist and said, \"Not on {map}, {B}. We'd have seen the "
     "red.\" {B} went to ask the next patrol anyway."),
    ("*", "sib Anokid", "THE SILENCE WHERE THE SNORING WAS",
     "{A} didn't come back today, and it's the quiet keeping {B} awake. For years {A} snored like a saw through a "
     "wet plank and {B} threw things at {B_his} {A_rel} about it. Tonight there's nothing to throw at. {B} lies "
     "there with a boot in hand."),
    ("*", "sib Anokid", "{A} CHALKED ON THE STABLE WALL",
     "{B} chalked {map} on the stable wall from memory, the road in, the buildings, the one dark corner {A} said "
     "{A_he} {A_was} going to check. By morning half the camp had stood and looked at it without a word. Somebody "
     "left a canteen beside it. Somebody else rubbed out a line of the road and drew it again, closer. It's a good "
     "map. It's better than ours. I'm copying it onto paper before the chalk goes."),
    # ---- love
    ("*", "love Anokid", "THE LAMP IN THE WINDOW",
     "{B} kept the lamp burning past curfew, turned high in the window where anyone coming over the field from {map} "
     "could see it. I let it be. {A} is late, {B} says to whoever passes, the same thing {B_he} told the empty room "
     "an hour ago and will say again at dawn. I've told the watch to keep an eye on the field as well as the lamp. "
     "Fuel's short, but that's tomorrow's problem."),
    ("*", "love Anokid", "THE OTHER HALF OF THE BUNK",
     "{B} lay on {B_his} own half of the bunk with {B_his} back to the wall so the other half stayed ready. Around "
     "three {B_he} reached over and touched the blanket. Cold. {B} thought about {A_item}, how {A} hummed while "
     "cleaning it, and didn't sleep."),
    ("*", "love Anokid", "EYES DOWN AT THE GATE",
     "The party from {map} came through the gate in a clump and not one of them would meet {B}'s eyes, which is how "
     "{B} knew before anyone spoke. {B} counted heads anyway, twice, aloud, looking for {A}'s face, while the woman "
     "next to {B_him} said \"Wait, wait,\" like a person talking to a horse. Then {B} stopped counting. I was on the "
     "gate and had no words ready. From now on somebody stands with the family before the party comes in. I'm making "
     "that a rule."),
    ("*", "love Anokid", "THE NAIL RING IN {B}'S POCKET",
     "{B} had been turning a bent nail ring in {B_his} pocket all day, meaning to give it to {B_his} {A_rel} tonight "
     "after the raid on {map}, in the quiet. The raiders came in at dusk. The nail was warm from {B}'s hand when "
     "somebody told {B_him} {A} wasn't with them. {B} closed {B_his} fist around it and asked which road they'd lost "
     "{A_him} on."),
    ("*", "love Anokid", "THE WRONG WHISTLE",
     "Near midnight {B} heard a whistle from the east fence, close enough to {A}'s, and was over the wire before the "
     "watch could grab {B_him}. It was a scavenger's kid calling a dog. {B} sat down in the mud, not hurt, only "
     "emptied, and the boy stood there with the leash saying sorry over and over until {B} had to send the boy home. "
     "Nobody did anything wrong, and I told the watch so."),
    # ---- fri
    ("*", "fri Anokid", "THE BET",
     "{A} and {B} had a bet: whoever got back from {map} last bought the other the first cup of whatever the kitchen "
     "had. {B} sat on the wall steps at dusk with two cups and watched the road, and the second cup went cold in "
     "{B_his} hand. By dark {B} was angry at {B_his} {A_rel} for losing the bet by so long. I'll buy the first cup "
     "myself if that's what it takes."),
    ("*", "fri Anokid", "THE CARD GAME",
     "The card game in the mess went on without {A}, but {B} kept dealing a hand to the empty seat and nobody asked. "
     "When the last raider from {map} stumbled in without {A_him}, {B} swept the cards up so fast the deck cracked."),
    ("*", "fri Anokid", "SEARCHING THE WRONG BAGS",
     "{B} went through the packs the party brought back from {map}, one by one, as if {A} might be rolled up in a "
     "bedroll. {B_He} found a stranger's lighter, three cans, and a pair of kid-sized gloves. The woman who owned "
     "the last pack said quietly, \"{B}, {A} wasn't near us.\" {B_He} put the pack back and didn't say sorry. Nobody "
     "was talking by then, so I said it for {B}."),
    ("*", "fri Anokid", "THE JOKE {A} NEVER FINISHED",
     "{A} was halfway through a joke at the gate this morning, a long one about a horse and a priest, and {B} cut "
     "{A_him} off to check straps. Now {B} stands there repeating the first half to the dark, hoping the end turns "
     "up. The raiders from {map} came in without it."),
    ("*", "fri Anokid", "{A} IS NOT BACK",
     "The party from {map} came in three hours late and short one. {A} isn't back. {B} has been walking the yard "
     "ever since, round and round, past {A}'s bunk every time. I told {B} to sit. {B} said a friend doesn't sit, and "
     "told the dog in the doorway the same, and the dog just looked at {B_him}. If {A} isn't here by dawn I'm "
     "sending a search out, and I'll make sure {B} knows it's not because of the pacing."),
    # ---- any relation
    ("*", "Anokid", "THE LAST ONE THROUGH",
     "The gate was dropped at dusk with one name still missing. {B} stayed to watch it shut and flinched when the "
     "bar fell. Nobody said {A}'s name aloud. Everybody knew whose bunk the folded blanket belonged to."),
    ("*", "Anokid", "THE DOGS AT THE GATE",
     "The dogs wouldn't settle tonight. They stood at the gate with noses to the crack, and {B} sat with them "
     "because it was easier than sitting with people. {A} fed them from {A_his} own bowl when nobody saw. Near dawn "
     "one lay against {B}'s boot."),
    ("*", "Anokid", "A RADIO THAT ONLY HISSED",
     "{B} took the radio up to the roof and went through every band calling {A}'s name. Nothing from {map} but hiss, "
     "once what might have been a woman reading numbers, once what might have been a whistle. {B} held it to {B_his} "
     "ear until the battery died and then held it there longer. I brought a spare battery up at midnight. Not "
     "tonight, {B} said. Tomorrow."),
    ("*", "Anokid", "ONE BOWL FEWER",
     "The cook counted bowls aloud at dawn, like every other day, and stopped at one short. \"Leave it,\" {B} said, "
     "though nobody had asked. \"{A}'ll want it cold.\" The cook put the bowl on the shelf, chip to the wall, and "
     "nobody ate from it for a long time."),
    ("*", "Anokid", "PACKING A BAG",
     "{B} packed a bag at first light to go and find {A}: water, a roll of bandage, a knife, a heel of bread. Then "
     "{B} stood at the gate with the strap in {B_his} fist while everyone kindly explained what {map} looks like in "
     "the morning. {B} didn't unpack. The bag is by the door where it can be found, and so is {B}. If the scouts "
     "report nothing by noon, I'm letting {B} go with two of ours."),
]

POOLS["gone.walkout"] = [
    ("*", "Anokid", "A BED MADE TIGHT",
     "{B} woke to a bunk made tight as a drum, corners tucked, {A_item} square on the pillow with the strap wound "
     "round it twice. Nobody in {camp} makes a bed like that without meaning to be remembered for it. The watch saw "
     "{A} go out through the cut in the south fence around three, walking steady, not looking back. The watch let "
     "{A} go! They say they thought it was a patrol. I'm taking that up with them in the morning. Whatever was on "
     "{A}'s mind, {A} wanted no one following. It's the only thing {B} and I agree on tonight."),
    ("*", "sib Anokid", "TOO MANY MOUTHS",
     "On the shelf above {A}'s bunk {B} found all of {A_his} ration cards tied with a bootlace, and a note in bad "
     "block capitals: THERE ARE TOO MANY MOUTHS IN THIS ROOM. {B} ran the length of the south fence in {B_his} "
     "socks. Frost on the road, one line of prints going west, and then the wind took the rest. Nobody in that room "
     "ever said such a thing. If {A} thought it, somebody made {A} think it, and I'd like to know who."),
    ("*", "par Anokid", "A COAT, A LOAF, A NOTE",
     "{A} put {A_his} own coat over {B} in the night and went out into the cold in a shirt. On the sill: half a "
     "loaf, and a note that says only \"Eat.\" The coat was still warm in the middle. {B} ate. I made sure."),
    ("*", "love Anokid", "EVERY KEY ON THE TABLE",
     "{A} left every key {A_he} owned in a heap on the table: storeroom, armoury cage, the little brass one for the "
     "box under the bunk. That's how {B} knew {A_he} {A_was} not coming back to a job. {A} walked out of {camp} "
     "carrying nothing, not even {A_item}. {B} slept with the keys in {B_his} fist. Somebody has to take over the "
     "storeroom tomorrow, and nobody wants to be the one to pick up those keys. A note would have done. Even a bad "
     "one. A heap of keys is a rude way to say goodbye, though I suppose it was the polite one."),
    ("*", "fri Anokid", "THE TALK WE DIDN'T HAVE",
     "{A} wanted to talk last night and {B} said tomorrow. Now there's only a folded blanket and a carved bird {A} "
     "had been whittling for days. Cut into the base is a name. It's {B}'s."),
    ("*", "Anokid", "{A} NEVER SPOKE AFTER THE RAID",
     "{A} hasn't said a word since the raid at {map}, since whatever went wrong at the door. Nobody was cruel to "
     "{A}, but nobody had to be. This morning {B} found the bunk empty, the water ration untouched and the mess "
     "knife missing, and a trail of crushed grass heading for the old road, steady, like someone who has made up "
     "{A_his} mind. We should have talked to {A} sooner. All of us, me included. It's useless to blame ourselves and "
     "I'm doing it anyway. If {A} comes back, nobody asks about the door. That's my rule from now on."),
    ("W", "Anokid", "THE RIFLE BACK ON THE RACK",
     "{A}'s rifle is on the rack, cleaned, bolt oiled, two spare magazines laid beside it like a payment. {A} signed "
     "the armoury log at 02:10 in tidy level handwriting, and under \"destination\" wrote only \"out\". {B} read the "
     "line three times. The dogs weren't whining, so {A} went quiet. That's the part I keep chewing on. Nobody who "
     "walks out that clean is sneaking. {A} decided."),
    ("S", "Anokid", "THE BOW LEFT ON ITS PEG",
     "{A} left the bow on its peg with the string slackened the way the Elders teach, and the whistle laid beside it "
     "on its cord. A person does not leave a whistle behind unless {A} means never to answer one. {B} knelt by the "
     "empty place and found the prayer cord untied. Fog took the footprints. We prayed for {A} tonight, wherever the "
     "road has taken {A_him}."),
    ("*", "sib Anokid", "THE HOUSE WITH THE PORCH SWING",
     "{A} had been talking for weeks about the house back in {A_from}, the porch swing, the dead apple tree, and {B} "
     "stopped listening. At first light the bunk was bare, with one apple core on the sill going brown at the edges. "
     "{B} wants to hate {B_his} {A_rel} for it and can't, quite. {B} wants to follow, too. I told {B} the road's "
     "long and the porch might be gone. I'm not sure that helped. Maybe the house is still standing. Maybe the swing "
     "is. I hope so, for {A}'s sake, and I'm furious at {A} anyway."),
    ("*", "chi Anokid", "THE GOOD PACK IS GONE",
     "I heard nothing. {B} heard a boot on wire at the edge of sleep and took it for a dream. By morning {A} was "
     "gone and so was the good pack, the one {B} packed for winter. {B} stood in the gap between the stove and the "
     "wall with both hands open. {B} thinks {A} left because {B} is too careful, too much fuss. That's {B}'s theory. "
     "Mine is that {A} was scared of something else and hadn't the words. Nobody asked {A} what was wrong, and now "
     "every one of us is the careful kind, packing and unpacking and counting what's left."),
    ("*", "Anokid", "THE ROPE OVER THE FENCE",
     "Somebody saw {A} at midnight mending a length of rope by the east fence, fussy and unhurried, whistling "
     "nothing. By morning it was knotted to the post and trailing over the top into the dark. {B} climbed up and "
     "found boot prints and a dropped glove and followed them until the trees closed in. Whoever had the east post "
     "is getting an earful from me."),
    ("*", "fri Anokid", "EVERY SPOON COUNTED",
     "{A} counted every spoon, bowl and blanket in camp, piled them up, wrote the totals on a rag, and left. {B} "
     "says it's an apology. A tidy, complete, useless one, very {A_his} style. I checked: the count is right to the "
     "spoon."),
    ("*", "love Anokid", "TAKE MY SHARE",
     "Last night {A} fed all of {B}'s bowl to the camp dog and {B} laughed. At dawn the second bunk had a line "
     "scratched into the slat above it: TAKE MY SHARE. {B} caught {B_himself} counting how many days a person can "
     "walk on nothing, then stopped, then cried into {B_his} sleeve. I'll see {B} gets {A}'s share, like the note "
     "says. {A} isn't here to eat it and I won't have it wasted. I can't tell if {A} meant it as a joke or a "
     "goodbye, and I'm starting to think {A} couldn't either."),
    ("*", "Anokid", "THE HOUR NOBODY KEEPS",
     "It happened in the hour between watches, the one hour of the night nobody keeps, and {A} knew that. {A} went "
     "through it: past the dog run, past the sleepers, out. {B} found the gate latch undone and the frost on the "
     "step scuffed by one set of heels and nothing else. We're changing the watch overlap from tomorrow. Too late "
     "for {A}."),
    ("*", "sib Anokid", "THE NOTE IN THE BOOT",
     "The note was in {A}'s left boot, the one place {A} would never have left behind. It says someone out there "
     "needs {A_him} more than {camp} does, and not to follow. {B} read it, folded it, and followed anyway, as far as "
     "the gate, and sat there with the boot in {B_his} lap until the watch changed. Who is \"someone\"? Nobody here "
     "knows, and I think that's what hurts {B} most."),
    ("*", "par Anokid", "THE LAST VERSE",
     "{B} can't remember the last verse of the song {A} used to sing. This morning {A} was gone and {B} woke humming "
     "the first four lines, stopping on the same note, over and over. A rag doll was lying across the pillow where "
     "{A_item} used to rest, and {B} has carried it everywhere all day, like an unfinished word. I'm leaving {B} "
     "alone about the doll."),
    ("*", "fri Anokid", "THE TRAIL ENDS AT THE WATER",
     "{B} followed {A}'s trail to the flooded street and found boot prints at the lip of the water, and a rowboat "
     "gone from the bank. The dockhand says people who leave by boat stay gone. {B} is still standing there. I'm "
     "taking soup down."),
    ("W", "Anokid", "KIA BECAME AWOL",
     "Somebody put {A} down as KIA on the FOB roster as a joke, the week the rations got cut. This morning {A} is "
     "gone and the roster is pinned to the bunk with a knife, KIA crossed out and AWOL written over it in {A_his} "
     "own hand. {B} found it. Honestly it reads like someone getting the facts right. The captain wants it logged as "
     "desertion. I say leave it a few days."),
    ("S", "Anokid", "A HYMN PINNED TO THE BLANKET",
     "{A} sat through the evening prayer without singing, lips shut, staring at nothing, and the Elders pretended "
     "not to see. By morning the blanket had half a hymn pinned to it, copied out in charcoal on bark. {B} read the "
     "first lines aloud to the empty bunk and {B_his} voice cracked on the third. We should have asked {A} what was "
     "wrong. Her Light forgive us for pretending."),
    ("*", "Anokid", "EVERY JOB FINISHED",
     "{A} spent last evening fixing the cart wheel, the stubborn one, and {B} went to bed thinking nothing of it. "
     "This morning the cart is ready, the harness is oiled and hanging on the wall, and every other job {A} left "
     "half done is done. {B} went round the camp finding them one after another, like a trail of crumbs. It's how a "
     "person tidies up before leaving for good. Nobody said so out loud, and I won't be the first. The camp has "
     "started saying {A} did it out of kindness. I'd say out of a bad conscience, and I don't see why it can't be "
     "both."),
]

POOLS["gone.search"] = [
    ("*", "Anokid Bnokid", "ONE BOOT UNDER THE STAIRS",
     "{B} went back to {map0} alone at first light, to {site0}, where the last runner saw {A} step in. Under the "
     "stairs: one boot, the left, laces still tied. On the second tread there's a smear that isn't mud. {B} stood "
     "holding the boot a long time before {B_he} could make {B_himself} look at the floor above. {B} came back and "
     "said nothing about what was up there, only that it wasn't {A}. I believe {B}. Mostly."),
    ("*", "Anokid Bnokid", "CASINGS IN THE GUTTER",
     "At {site0} {B} found a brass casing in the gutter, still bright, then another further along, then a third by a "
     "wall. Somebody fought backward down that street. {B} wants it to be {A}. So do I, but that's a lot of shooting "
     "for one person with what {A} was carrying. {B} followed them like beads until they stopped. After that there "
     "was only the street, and {B} alone on it."),
    ("*", "Anokid Bnokid", "A HANDPRINT ON THE RAILING",
     "Blood handprint on the railing outside {site0}. {B} put a hand over it and the print was bigger, so not {A}. "
     "{B} didn't know whether to be relieved or grieve a stranger, so did both. Now somebody else is out there hurt."),
    ("*", "Anokid Bnokid", "THE SECOND FLOOR SMELLED",
     "The second floor at {site0} smelled bad from the landing, sweet and sour, rotten, damp. There was a blanket, a "
     "half-eaten tin, and {A_item} lying on its side. {B} picked it up, found it empty, and began looking in the "
     "corners fast, like for a lost kid. Good sign and bad sign: {A} was here, but {A} wouldn't have left {A_item} "
     "behind. Not willingly."),
    ("*", "Anokid Bnokid", "GOING UP",
     "The door at {site0} was barricaded from inside and the room behind it empty. On the back of the door, "
     "scratched in {A}'s writing: GOING UP. So {A} was alive when {A_he} {A_was} writing it. Up where? There are six "
     "floors."),
    ("*", "sib Anokid Bnokid", "A CLICK ON THE FIFTH LANDING",
     "{B} called {A}'s name up the stairwell of {site0}, softly at first, then not softly. Nothing answered but the "
     "building. So {B} climbed, hatchet in hand, whispering the old call-sign the two of them used back in {A_from}, "
     "a pair of clicks and a hum. On the fifth landing something clicked back. It was not {A}. {B} got down in one "
     "piece. That call-sign is spoiled now, though, and that's a loss too. Nobody goes up that stairwell again until "
     "we have a proper torch and enough people to clear it. That's an order, and I mean it."),
    ("*", "par Anokid Bnokid", "A CAP UNDER THE RADIATOR",
     "{A}'s cap was under a radiator at {site0}, still dented from {A_his} head. {B} sat on the cracked floor in the "
     "dark with it in {B_his} lap and didn't light another candle. We go back with more."),
    ("*", "chi Anokid Bnokid", "{A}'S PACK UNDER A DESK",
     "{B} hadn't been back to {map0} since the day {B_he} lost someone there, and went back anyway for {B_his} "
     "{A_rel}. At {site0} {B} found {A}'s pack under a desk, opened and picked over by someone with nothing to lose. "
     "{B} set it upright, zipped it, and didn't cry, because there's nothing to cry about yet. I'm holding {B} to "
     "that. I've told {B} we go back with four of us, not alone, and {B} said all right far too quickly. There will "
     "be a guard on the gate that night."),
    ("*", "love Anokid Bnokid", "{A}'S SHIRT ON THE FENCE",
     "{A}'s shirt was hanging on the fence behind {site0}, torn down one side, the blue gone grey. {B} took it down "
     "and held it to {B_his} face, which was daft, it smells of street and nothing else. {B} stuffed it inside "
     "{B_his} own coat against the skin and kept searching long after the light went. I made {B} eat something at "
     "least. A shirt on a fence means {A} took it off or lost it, and I don't like either one."),
    ("*", "fri Anokid Bnokid", "SOMETHING CLICKING BEHIND THE WALL",
     "{B} stood very still in {site0} because something behind the plaster started clicking, slow and regular, like "
     "a thumbnail on a tin cup. Clickers don't talk. {B} talked to it anyway, quietly. \"{A}? {A}, is that you?\" The "
     "clicking stopped. {B} backed out with {B_his} heart going and won't be going in again. Nobody is making {B} go "
     "back."),
    ("W", "Anokid Bnokid", "A SCAR ARROW IN THE DOORFRAME",
     "There's an arrow standing in the doorframe of {site0}, grey fletching, shaft cut with a tally of notches. "
     "Scars. {B} pulled it, counted the notches twice, thought about {A} being somewhere ahead of them, wrapped it "
     "in a sleeve and went up the stairs quietly. Right call. Where Scars have been, people get hung. If they were "
     "here this week and they have {A}, we're talking days, not weeks."),
    ("S", "Anokid Bnokid", "THE WOLF MARK ON THE WALL",
     "Someone sprayed the WLF mark on the wall of {site0}, the wolf's head in red, fresh enough to smear. {B} "
     "touched it and the paint came away wet. The Wolves were here, and lately, and {A} was somewhere ahead of them. "
     "{B} whistled once, softly, the signal for danger, and went in with the hammer held low. We pray for {B} "
     "tonight. Her Light go with {B} and with {A}."),
    ("*", "Anokid Bnokid", "A GLOVE ON A NAIL",
     "The only thing {B} found at {site0} was a glove, left hand, torn through the palm. Could be anybody's. Could "
     "be {A}'s. {B} can't tell, so {B_he} can't stop hoping, which is worse than knowing."),
    ("*", "Anokid Bnokid", "SPORES IN THE CELLAR",
     "The air coming up the cellar steps at {site0} was sweet and thick and faintly gold in the lamplight. Spores. "
     "{B} tied a wet cloth over {B_his} face, went down three steps, saw something furred on the far wall, and came "
     "back up. {B} can't look any further for {A} without a proper mask, and we haven't got one. I'll go to the "
     "stores in the morning and ask, though I already know the answer."),
    ("*", "Anokid Bnokid", "THREE DAYS OUT",
     "{B} was out three days at {map0}, sleeping in doorways, eating cold tins. By the third night {B_he} had "
     "searched {site0} twice plus every street between it and the wall, and everything {B_he} found had a story and "
     "none of them was {A}'s. Came back to {camp} with blistered feet and a stranger's scarf, and slept for a day. "
     "Let {B} sleep. The next team goes in two days, and {B} isn't on it. I'd like to say the three days bought us "
     "something. They didn't. The scarf, at least, is warm, and {B} gave it to the kid with the cough."),
    ("*", "Anokid Bnokid", "WHISTLING IN THE ATTIC",
     "{B} went up through the rafters at {site0} chasing a whistle, three thin notes over and over, the same three "
     "{A} used to call the dogs. There are no birds left in {map0}, so it had to be a person. It was a kettle on an "
     "old stove, singing in the draught. {B} stood there with it a while. Told me afterward it was the worst ten "
     "minutes of the whole search, worse than finding nothing."),
    ("*", "par Anokid Bnokid", "ASHES, STILL RECENT",
     "Ashes at {site0}, cold but recent, a ring of stones, and a half-burned stick with strips of {A}'s coat stuck "
     "to the bark. Somebody sat here and warmed {A_item} over the fire, then moved on. {B} followed the stones out "
     "to the road, where the tracks overlap and become too many to read. That's as far as it goes. But {A} got this "
     "far on {A_his} own legs and ate something, and that's more than we knew this morning."),
    ("*", "chi Anokid Bnokid", "THE RAFT",
     "The trail from {site0} ran down to the water and ended. Somebody dragged a raft of crates and rope to the "
     "shore and pushed off, and by the slats floating about it lasted maybe ten metres. {B} stood at the edge in wet "
     "boots calling {A}'s name across flat grey water for an hour. No answer and no body. I won't say what I think "
     "the slats mean. {A} could swim, anyway."),
    ("*", "sib Anokid Bnokid", "TEETH MARKS IN A PLANK",
     "There's a plank in {site0} with bite marks in it, deep and bloody, the wood chewed through as if by a dog. "
     "Beside it two spent flares and a coil of wire. {A} was here and made a stand. The marks go round the room and "
     "out. {B} followed with a lantern held low and a lump in {B_his} throat. Good for {A}. Flares and wire is "
     "clever. Whatever came for {A} didn't get an easy night."),
    ("*", "love Anokid Bnokid", "A MUSIC BOX ON THE STAIRS",
     "Humming in {site0}, a tune only {A} and {B} knew. {B} froze with a hand on the rail. It was a cracked music "
     "box in the rubble and a draught moving its spring. {B} wound it up and played it again till it ran out."),
    ("*", "fri Anokid Bnokid", "TWO SETS OF PRINTS",
     "Two sets of boot prints in the dust at {site0}, one big, one small. {B} crouched over them with a flat palm. "
     "The small pair is {A}'s, going in. The big pair follows, closer than friends walk. Prints go in. Nothing comes "
     "out. I told {B} that proves nothing, a person can leave by a window, and {B} looked at me like I was an idiot. "
     "Fair."),
    ("*", "Anokid Bnokid", "CHALK ARROWS, GETTING SMALLER",
     "{A} chalked a route on the wall of {site0}, an X and a little arrow, scout style. {B} followed it two blocks "
     "and found another arrow, then another, each smaller than the last, as though the chalk was running out. The "
     "last mark is a single dot on a doorstep in {map0}. The door is locked from the inside. {B} knocked. Nothing. "
     "Do we break it down? {B} wants to. I want a second pair of hands first. Nights are bad for walking and the "
     "light goes early now. We lose a day if we wait. We lose more if {B} goes alone, and {B} knows it."),
    ("*", "Anokid Bnokid", "THE DOG WOULD NOT GO IN",
     "{B} brought a camp dog along to {map0} to help find {A}, a rangy brindle that can smell infection through a "
     "wall. At {site0} it stopped, hackles up, sat down in the doorway and wouldn't go in. {B} coaxed and pleaded "
     "and pulled. The dog only looked at {B_him} with one ear tilted. {B} left it there and went in alone. I trust "
     "that dog more than I trust most of us."),
    ("*", "Anokid Bnokid", "A TABLE SET FOR ONE",
     "In {site0} a table was set for one: tin plate, spoon, a bottle of water with the cap still on. Whoever sat "
     "there was interrupted. {B} sat in the chair, looked at the door, and saw what {A} must have seen last, a "
     "narrow slot of daylight and a long way to run. Was it {A}? I say yes, nobody else in a ruin sets a table. {B} "
     "says that's not evidence. It isn't."),
]

POOLS["gone.found.inf"] = [
    ("*", "sib Anokid Bnokid", "THE JAW IN THE GARAGE",
     "{B} found {B_his} {A_rel} at the back of the garage at {site0} on {map0}, where the tool wall meets the floor. "
     "{A}'s jaw had come away on one side and hung by the skin, and {A}'s hands were still closed round a wrench, "
     "white at the knuckle, as if {A} had meant to use it. {B} knelt in the oil and shut the jaw with both palms, "
     "gently, the way you shut a book. Then {B} wiped {B_his} hands and said that was all. The wrench is on the "
     "bench by the door. Nobody's moved it."),
    ("*", "sib Anokid Bnokid", "TWO CLICKERS AND A JACKET",
     "{B} waited an hour at {site0} for two Clickers to drift away from the corner where they stood facing the wall, "
     "rocking. Between them lay what was left of {A}, still in the jacket {B} stitched. {B} crawled in once they'd "
     "gone and took only {A_item}. {B} wouldn't take the jacket. I understand, but it's a good jacket and it'll just "
     "rot there, and I said so, and {B} didn't speak to me for a day."),
    ("*", "par Anokid Bnokid", "A RUNNER ON THE STAIRS",
     "{B} met a Runner on the stairs of {site0}, a skinny thing in a blue coat with its mouth still wet, and put the "
     "hatchet through its skull in one stroke. Then {B} saw the collar of the coat and the pin on it, and went down "
     "on the landing as if shot. The pin was {A}'s. {B} had just killed the thing wearing {A}'s coat and couldn't "
     "have known. The rest of {B_his} {A_rel} was in the room above. I sat with {B} on that landing till it got "
     "dark. I'm taking {B}'s watch tomorrow so {B} can sleep. {B} said no, and I'm doing it anyway."),
    ("*", "chi Anokid Bnokid", "WHAT A STALKER LEAVES",
     "Stalkers eat slowly and hide what they haven't finished, and {B} knows it. {B} found {A} on {map0} in the "
     "pantry of {site0}, tucked behind sacks of flour like a cache, {A_his} face gone from the cheekbones down. {B} "
     "wrapped {B_his} {A_rel} in the flour sacks, went and sat on the stairs and was sick, then came back and "
     "finished the wrapping. I'm proud of {B}, and I don't care who hears me say it."),
    ("*", "love Anokid Bnokid", "LAID OUT ON THE BED",
     "{B} found {A} upstairs in {site0}, laid out on a bed with arms crossed, as though somebody meant it kindly. "
     "I'd like to think somebody did. The Clickers came after, and the sheet was stiff and brown. {B} pulled it "
     "straight anyway and lay down beside {B_his} {A_rel} until the shaking stopped."),
    ("*", "fri Anokid Bnokid", "TWENTY BLOCKS HOME",
     "{A} crawled twenty blocks. {B} followed the track of it through {map0}, a smear on the pavement every few "
     "metres, and found {A} in {site0} against a radiator with {A_his} legs gone below the knee. The Clickers had "
     "been and gone, finished with the quick part. {A_item} was clamped in {A_his} fingers so tight that {B} had to "
     "break the grip. Twenty blocks, no legs, heading for us. If anybody here says we don't look after our own, they "
     "can come and look at that."),
    ("*", "Anokid Bnokid", "SPORES IN THE STOREROOM",
     "{A} lay in the storeroom of {site0} with the shelves tipped over, and in the dark the cordyceps had already "
     "started in {A_his} chest, a pale fur on the ribs. {B} didn't touch {A_him}. {B} stood in the doorway with a "
     "wet cloth over {B_his} mouth until the air made {B_him} dizzy, then took a step back, and another. We're not "
     "recovering {A_him}. Seal the door. That's my call and nobody's arguing with it."),
    ("*", "Anokid Bnokid", "WHAT THE BLOATER LEFT",
     "A Bloater came through the courtyard at {site0}, and {B} could read the whole fight from what it left: the "
     "railing torn out, a ring of burst pods, {A}'s pack split open. {A} had been thrown against the wall hard "
     "enough to leave a shape in the plaster. {B} put a palm to it, dry now, and then went looking for something to "
     "carry {A_him} in. Nothing in {site0} is worth that. We stay out of it from now on."),
    ("*", "sib Anokid Bnokid", "MARKS ON THE CLOSET DOOR",
     "{A} got as far as the closet in {site0} and pulled the door shut, and the Runners found {A_him} anyway. There "
     "were marks on the inside of the door at about the height of a hand. {B} opened it slowly. {B} had heard those "
     "marks described before. {B} thought about the years {A} shared a bunk with {B_him}, and didn't look any longer "
     "than {B_he} had to. Once was plenty for me."),
    ("*", "par Anokid Bnokid", "BACK TO THE COOKER",
     "{B} found {A} in the kitchen of {site0}, back to the cooker, face to the door, a pipe in {A_his} hands. Three "
     "infected lay at {A_his} feet, two of them Clickers, one still twitching. Whatever came after that was too "
     "many. {B} wiped the pipe clean on {B_his} sleeve and took it home. {B} will tell you {A} took more than a fair "
     "share along, and I'm not about to argue."),
    ("*", "Anokid Bnokid", "THE SHAMBLER IN THE WALL",
     "{B} saw the Shambler first, standing in the open wall of {site0} like a swollen coat on a hook, and then the "
     "smear on the floor round its feet. {A_item} lay in the smear. {B} backed out with both hands up, though the "
     "thing never moved, and waited outside for it to burst the next time the wind blew. It hasn't yet. Nobody goes "
     "in for that one thing until it does."),
    ("*", "chi Anokid Bnokid", "LISTENING FOR A STEP",
     "{A} sat propped against the wall of {site0}, head tilted as if listening for {B}'s step. The Runners had been "
     "quick. There was almost nothing on {A_him} that wasn't already closed. If mercy is a word that works on "
     "{map0}, that was it. {B} sat down next to {B_his} {A_rel} and told {A_him} the camp news for an hour, who's on "
     "kitchen, whose boots got stolen, what the dogs did this week. I'd have liked to hear it too."),
    ("*", "love Anokid Bnokid", "THE CAKE TIN",
     "{A} was in the back of {site0} beside an old cake tin, lid off, a crumb of something sweet in the corner. So "
     "{A} was hungry and stopped to eat. {B} read the rest in the dust: a Clicker's tracks around the tin and {A}'s "
     "boot prints going in wrong circles. {B} put the lid back on and brought the tin home. It's on the shelf in the "
     "mess and nobody's touched it. We'll open it on a day we need something sweet."),
    ("*", "fri Anokid Bnokid", "LAUGHING IN THE HAZE",
     "{A} took a lungful of spores at {site0}. {B} tied a cloth over {B_his} face, went through the gold haze with "
     "eyes streaming, and found {A} under a fallen shelf with {A_his} mask off and {A_his} mouth open. {B} held "
     "{B_his} breath, dragged the shelf off, and ran {B_his} {A_rel} out by the armpits, already knowing. The medic "
     "says the spores are fast and don't hurt much, and that {A} was probably laughing at the end, it does that to "
     "people. I hope that's true. I'm going to say it's true."),
    ("*", "Anokid Bnokid", "A TRAIL OF TINS",
     "{A} threw tins across the floor of {site0} to draw the Clickers off, a smart, desperate trick that worked for "
     "about the length of a hall. {B} found {A} where the tins stopped. The last tin, a peach tin, still sealed, is "
     "in {B}'s pocket. I told {B} to eat it. {B} looked at me like I'd said something filthy."),
    ("*", "sib Anokid Bnokid", "THE GATE ON THE SWITCHBACK",
     "{B} went to {site0} on {map0} because it was the last place anyone saw {A} alive. The gate was off one hinge "
     "and the lock was bitten through, which no knife does. {A} lay a few paces up the road on {A_his} side with one "
     "arm stretched toward camp and the other gone. {B} lay down in the road beside {B_his} {A_rel}, in the drying "
     "mud, and stayed there. At dark I sent two out to fetch {B} in. They stayed a while too."),
    ("*", "par Anokid Bnokid", "{A}'S HANDS ON THE COUNTER",
     "{A} was found at the counter in {site0}, hands flat on the wood the way {B} had seen them on the kitchen table "
     "a thousand times, and the rest of {A} on the floor behind it. A Stalker came over the counter, {B} reckons. "
     "{A_item} was under the glass of the till. {B} shut the till drawer, as if it might open on its own, and walked "
     "out. I made tea and {B} didn't touch it."),
    ("*", "Anokid Bnokid", "A COAT LAID OVER {A}",
     "Somebody laid a coat over {A} in {site0} before the infected came back for the rest. A stranger, a scavenger, "
     "maybe a Scar, maybe a Wolf, there's no telling. {B} lifted the coat by the collar, saw what the Runners had "
     "done underneath, and put it back. Then {B} thanked whoever it was, out loud, to the empty building. Whoever "
     "you are, I'll say it too. Thank you."),
    ("*", "chi Anokid Bnokid", "THE NURSERY",
     "{B} found {A} in a room of {site0} that used to be a nursery, a mobile still hanging from the ceiling, the "
     "paper stars gone brown. {A} was on the floor under it and the walls around were furred with something pale. "
     "{B} kept {B_his} mask on, took {A_item}, and sang the first line of a lullaby {B_he} {B_has} not sung in "
     "twenty years. Then {B} stopped, because the rest wouldn't come. Most of us half know that song. Somebody "
     "should finish it."),
    ("*", "love Anokid Bnokid", "A HAND STILL ON THE LOCK",
     "{A}'s hand was still on the lock of the door in {site0}, fingers curled round the turn. On the other side the "
     "Runners had sat down to wait. {B} unpicked the fingers one by one, and the lock turned like it had never been "
     "stuck."),
    ("*", "fri Anokid Bnokid", "FIVE NAILS IN THE FLOOR",
     "{A} drove five nails into the floor of {site0} to hold a rope, and hung over a stairwell where the Clickers "
     "couldn't reach. The rope held. {A} didn't. {B} cut {B_his} {A_rel} down and carried {A_him} down the stairs "
     "like a sleeping child."),
    ("*", "Anokid Bnokid", "A DOG AND THE REST",
     "{A} died at {site0} next to an infected dog with its throat open and a knife still in it. {A} took the dog "
     "with {A_him}. The bites on {A_his} arm told {B} the rest. {B} burned the dog out back, and {A} last, because "
     "there was no safe way to carry {A_him} home with the spores. I signed off on it. It's the rule, it's the right "
     "rule, and it's a lousy one."),
    ("*", "sib Anokid Bnokid", "RAIN IN OPEN EYES",
     "{B} knew from fifty paces, by the boots, the good ones with the patched toes. {A} was face up in the yard of "
     "{site0}, eyes open, rain filling them. {B} closed them with two fingers. The rain got in anyway."),
    ("*", "par Anokid Bnokid", "CLEAR, THEY SAID",
     "{B} was told {site0} was clear. So was {A}. It wasn't. {B} found a tripped wire, spilled cans, {A_item}, and "
     "{A} in the bath behind the shower curtain, the last wall {A} could make. Whoever called it clear answers to "
     "me."),
    ("*", "fri Anokid Bnokid", "CAUGHT IN THE SPORE LIGHT",
     "{A} was up against the ceiling of {site0} where the floor had gone, caught in a drift of spores and webbing, "
     "with gold light coming through the pale growth. {B} couldn't reach, so {B} cut the line holding {A_him} and "
     "caught {B_his} {A_rel} as {A_he} fell. {A} was a lot lighter than {B} expected. People say the dead are heavy. "
     "Not these ones, I'm told."),
    ("*", "Anokid Bnokid", "THREE THINGS TO CARRY",
     "{A} was too far gone to lift, so {B} had to pick what to take back. {B} took {A_item}, a lock of hair cut with "
     "{B_his} knife, and the name. {B} said the name three times over the body in {site0} so it wouldn't be left "
     "behind on {map0}. We'll put it on the wall tomorrow. The hair's in an envelope and I've told everyone it's "
     "{B}'s."),
]

POOLS["gone.found.turned"] = [
    ("*", "sib Anokid Bnokid", "THE PATCHED COAT",
     "The Runner in {site0} wore {A}'s patched coat and still had {A}'s walk, left shoulder low. {B} said {A}'s name "
     "once, hoping, then swung the hatchet with both hands. {B} took {A_item} from the pocket and sat by {B_his} "
     "{A_rel} till the shaking stopped."),
    ("*", "par Anokid Bnokid", "THE RESOLED SHOES",
     "{B} heard the scream before seeing the shoes, the ones {A} resoled with tyre rubber the winter before last. "
     "The thing on the landing of {site0} had a swollen neck and a fever-bright eye, and still turned its head to "
     "the sound of {B}'s boots the way {A} always did. {B} didn't use the gun. {B} used the pipe, and cried through "
     "all of it. I wouldn't think less of {B} if {B_he} cried till spring."),
    ("*", "chi Anokid Bnokid", "WHAT A RUNNER STILL KNOWS",
     "{B} found {A} in the yard of {site0} on {map0}, crouched over a dead dog, rocking, the back of {A_his} neck "
     "veined with black. {A} looked up and for a second made a sound that was almost a word. Then it was only teeth. "
     "{B} was slower than {B_he} should have been, and it cost {B_him} a long scrape down the arm. The medic says "
     "it's a scrape. I'm choosing to believe the medic."),
    ("*", "love Anokid Bnokid", "NOT A STALKER YET",
     "{A} was still quick and still pretty, which is what undid {B}. It stood in the dim of {site0}, head tilted, "
     "not charging, only watching, the way a Stalker watches before the leap. {B} put down the pipe, stepped in with "
     "open hands, and said, \"It's me.\" The leap came anyway."),
    ("*", "fri Anokid Bnokid", "THE HUMMING STOPPED",
     "A figure was humming the same tune over and over in the upper room of {site0}, and {B} knew the tune, because "
     "{A} used to hum it over {A_item}. {B} sang the first lines aloud. The humming stopped, the head turned, and "
     "{B} did what had to be done."),
    ("*", "Anokid Bnokid", "THE LIBRARY",
     "{A} turned in the library of {site0}, and the shelves around the body were full of dead paper and pale "
     "fruiting threads. {B} stood at the door a long time breathing through cloth. {A} didn't hear {B_him} at first. "
     "When {A} did, it was with a click like a thumbnail on glass, and {B} was the one who had to kneel. Whatever "
     "came after, {B} walked out clean and quiet. Nobody's pushing."),
    ("*", "sib Anokid Bnokid", "THE WHEEZE IN THE CELLAR",
     "{B} heard breathing in the cellar of {site0}, wet and rough, and lit the lantern. {A} sat in the corner, mouth "
     "clotted black, eyes cloudy, one hand raised in a slow greeting. {B} said everything {B_he} had never said, "
     "twice, and then did what had to be done."),
    ("*", "par Anokid Bnokid", "NINE KILOMETRES ON A BITE",
     "{A} was bitten at {map0} and tried to walk home, and got nine kilometres before the fever put {A_him} down. "
     "{B} found {A_him} in {site0} on the third day, already changed. {B} set {A_item} on the floor between them, "
     "close enough for {A} to see, and waited for a flicker of knowing. None came. {B} says that's fine. {B} said it "
     "four times at supper."),
    ("*", "chi Anokid Bnokid", "THE SCREAM ON THE STAIRS",
     "{B} went looking for {A} and found the sound first: a scream from the floor above, thin and cracked, in a "
     "voice that was {A_hers} a week ago. {B} climbed to the landing of {site0} and found {B_his} {A_rel} bent "
     "double, gnawing the doorframe, mouth bleeding. {B} used the pipe wrench, and afterwards sat on the stairs with "
     "it across {B_his} knees. {B} has the wrench still. I told {B} to put it down and {B} said soon. A week ago {A} "
     "was fine. One week."),
    ("W", "Anokid Bnokid", "TAGGED AND TURNED",
     "The Runner had a dog tag round its neck with {A}'s name and rank, and a WLF armband gone black with blood. {B} "
     "had been told to leave anything infected at {site0}, and couldn't. {B} put the rifle muzzle to the base of the "
     "skull and apologised, loudly, the way you would to a dog. Standing orders say leave it. Nobody's getting "
     "written up for it."),
    ("S", "Anokid Bnokid", "THE CUT FACE OPENED",
     "The scars on {A}'s cheeks had split along their old lines and the fungus was growing out of them like grey "
     "lace. {B} came on it in {site0} praying under {B_his} breath, because there is a prayer for the unclean dead, "
     "and said it through the first strike, and the second, and was still saying it after the thing had stopped. Her "
     "Light, take {A}. {A} was ours."),
    ("*", "love Anokid Bnokid", "THE NAIL RING",
     "The ring was a bent nail, and {B} made it. It was on the left hand of the thing that crawled out of the closet "
     "in {site0}, ten days after {A} was last seen. {B} watched it come across the floor and held {B_his} breath. "
     "{B} had promised {A} something once, in bed, and now {B} kept it. {B} won't say what, and I'm not asking."),
    ("*", "Anokid Bnokid", "KNEELING IN THE AISLE",
     "{A} was kneeling in the aisle of {site0}, back to the door, apparently praying, and {B} nearly cried out with "
     "relief. Then the kneeling shape shuddered, the neck bent at an angle no spine allows, and something wet "
     "dripped on the pew. {B} said a short prayer of {B_his} own first, and then did the rest. I've known {B} for "
     "years and never heard {B_him} pray. I won't mention it."),
    ("*", "sib Anokid Bnokid", "THE HATCHET TRADE",
     "{B} knew {A} by the hatchet. {A} traded for it two winters back, a good Canadian head, and {B} was jealous for "
     "a month. The Runner in {site0} swung that same hatchet in a long dumb arc, still gripping it, and {B} ducked "
     "the swing and took the hatchet from {B_his} {A_rel} the only way a person could. {B} carries it now. It's the "
     "best tool in camp, honestly, and nobody has the nerve to say so."),
    ("*", "par Anokid Bnokid", "THE LULLABY",
     "{B} stood outside a door in {site0} listening to the thing inside hum. {B} knew the lullaby, the one {A} sang "
     "over the cradle thirty years ago, back in {A_from}. The humming didn't falter when {B} opened the door. It "
     "just ended in a scream. Afterwards {B} finished the song for it in the quiet. I heard {B} do it from the "
     "stairs, and I won't forget it."),
    ("*", "Anokid Bnokid", "ONE BLOW, THEN SILENCE",
     "{B} did it with one blow of the hatchet in {site0}, and the sound rang through the empty building for what "
     "felt like a minute. {A} lay at the foot of the stairs with the fever gone out of {A_his} face at last. {B} "
     "didn't move for a long time. Somewhere out on {map0} something heard it and started to come. I've doubled the "
     "watch on that side, and I'm going to have words with {B} about going out alone."),
    ("*", "love Anokid Bnokid", "ONE LAST MINUTE AS A PAIR",
     "{A} was in the bedroom at {site0}, sitting on the edge of the bed with the sheet round {A_his} shoulders like "
     "a shawl, rocking. The room stank. {B} sat down next to {A_him} without a weapon in {B_his} hand, because "
     "{B_he} wanted one last minute as a pair. It was the last time {B} was ever that stupid. {B} has a bite mark on "
     "the forearm and a lot to say about it, all of it to the wall. The medic keeps {B} where we can see."),
    ("*", "fri Anokid Bnokid", "A VOICE THAT KNEW A NAME",
     "Before the Runner got to {B} in {site0} it said something, a hoarse wet shape of a word. {B} stopped dead. It "
     "was {B}'s name. It wasn't the infection talking, it was what was left of {A}, blind with hunger, still looking "
     "for the one voice it trusted. {B} did what had to be done and sat on the stairs afterwards. Maybe that's real. "
     "Maybe we all hear what we need to."),
    ("*", "Anokid Bnokid", "THE PANTRY BOLT",
     "{A} was bitten at {site0} and locked {A_himself} in the pantry, brave and doomed. {B} found the door bulging, "
     "the bolt bent, and the thing behind it working out the bolt. {B} opened it a hand's breadth and swung the "
     "hatchet."),
    ("*", "sib Anokid Bnokid", "TWO DAYS ON A BITE",
     "The bite was on {A}'s ankle, small and clean, and {A} wrapped it in a scrap of curtain and walked on it for "
     "two days. {B} found the curtain at the bottom of the cellar stairs at {site0}, black and stiff, and then the "
     "thing wearing it. Afterwards {B} took the boots off {B_his} {A_rel}'s corpse, because they'd always been the "
     "better pair. Practical. {A} would've said the same. But two days of hiding a bite. I'd like us to talk about "
     "why somebody would hide it."),
    ("*", "chi Anokid Bnokid", "THE TILT OF THE HEAD",
     "The Runner in the hall of {site0} stopped three paces from {B} and cocked its head, a gesture so exactly {A}'s "
     "that {B} dropped the weapon. It came on slowly. {B} caught it in both arms and held it while it bit, and the "
     "other hand found the knife. Afterwards {B} rubbed blood off {B_his} own mouth and couldn't tell whose it was. "
     "{B} is in the infirmary and the medic is checking whether it broke the skin. I'm standing at the door. I want "
     "to be wrong about every word of this."),
    ("*", "par Anokid Bnokid", "THE SUNFLOWER FIELD",
     "{A} stood among the dead sunflowers behind {site0} with {A_his} face turned to the sun. A Stalker now. Still, "
     "patient, waiting for a sound. {B} threw a stone at the shed to pull its attention, walked up behind {B_his} "
     "{A_rel} over the soft earth, and did the work as quietly as a farmer. Then {B} sat with the body till dark and "
     "refused water. {B} will need a few days, and I'm giving them."),
    ("*", "love Anokid Bnokid", "ONE LAST DANCE",
     "{A} was swaying on the landing of {site0}, arms raised, face to the broken skylight, like someone remembering "
     "a dance. {B} saw the fungus in the hair and the eyes gone milk. {B} stepped in anyway, took {A}'s hands, and "
     "swayed with {A_him} a few seconds, humming, before the knife went in under the ribs. I asked {B} what the tune "
     "was. {B} said it wasn't one, just something to do with the mouth. I don't believe that."),
    ("*", "fri Anokid Bnokid", "THE DOG WOULDN'T BARK",
     "{B} brought a camp dog to {site0}. It didn't bark at the thing inside. It whined and lay down on its belly "
     "with its nose between its paws. Dogs know infection, and this dog knew {A} too, and for a moment couldn't hold "
     "both. {B} handed the lead to someone and went in with the pipe. The dog's fine. It ate this evening. I gave it "
     "my crust."),
    ("*", "Anokid Bnokid", "IN {B}'S BLANKET",
     "When it was done {B} wrapped {A} in {B_his} own blanket, though the blood would ruin it. {B} carried {A_him} "
     "out of {site0} slowly, so the weight wouldn't wake anything else in the walls, and put {A_him} down only at "
     "the road to breathe."),
]

POOLS["gone.found.old"] = [
    ("*", "sib Anokid Bnokid", "NINE DAYS TO FIND {A}",
     "It took nine days to find {A}. By then the infection had taken the wall of {site0} and {A} with it, grown into "
     "the plaster at the shoulders, pale stalks rising out of the ribs. {B} touched the cheek and a little cloud "
     "came away, gold in the lamplight. {B} had a mask on. It didn't seem to matter. {B} cut {A_item} loose from the "
     "roots and ran. {B} is in the infirmary being watched. I went and sat with {B_him}, and {B_he} {B_was} fine, "
     "annoyed mostly, and asked for a book. Nine days is too long. We're changing how we search."),
    ("*", "par Anokid Bnokid", "BELOW THE FUNGUS",
     "In the cellar of {site0} {B} found a mound of pale growth with a boot sticking out. The boot was {A}'s. {B} "
     "knelt ten paces off, whispered goodbye, and left {B_his} {A_rel} there. It sheds if you breathe on it, so {A} "
     "stays."),
    ("*", "chi Anokid Bnokid", "TWELVE DAYS",
     "{A} lay on the floor of {site0} for twelve days before {B} found {A_him}. The floorboards had grown through "
     "the body and the body into the floor, so {B} couldn't tell where one ended. {B} cut a lock of hair from the "
     "part still free and took it, then sat an hour in the empty room with the gold dust settling. Twelve days. We "
     "looked in all the wrong places, and starting in the east was my idea. I'm saying so here so nobody has to say "
     "it to me. Nobody has blamed me, which is worse."),
    ("*", "love Anokid Bnokid", "FLOWERS IN THE CHEST",
     "A bloom of pale fungus had opened out of {A}'s chest in the corner of {site0}, soft, almost pretty. {B} knelt "
     "in front of it, mask tight, eyes streaming, and said {A} would have hated the colour. Then {B} cut {A_item} "
     "free of the roots, held {B_his} breath, and left without turning round. It's a joke only {B} could make. I'm "
     "glad it was made."),
    ("*", "fri Anokid Bnokid", "ONE TOUCH, A CLOUD",
     "{B} touched {A}'s shoulder in {site0} and the whole upper body gave off a haze of spores, so thick the lamp "
     "went orange. {B} reeled back coughing and pulled the cloth up. That's what was left of {B_his} {A_rel}: a "
     "fruiting, a cloud, and no way to bury it properly. The medic has {B} on a ten-day watch for symptoms. I'll "
     "check on {B} myself every morning."),
    ("*", "Anokid Bnokid", "THE SEALED ROOM",
     "The door of the little room in {site0} was sealed with a mat of grey threads thick as rope. Through the window "
     "{B} could see {A} sitting against the far wall, arms folded in the lap, a pale veil over the face. {B} laid a "
     "gloved hand on the glass, said a few words, and left the door as it was. I've marked the room on the map. It "
     "stays shut."),
    ("*", "sib Anokid Bnokid", "A STALK IN THE WINDOW",
     "A single stalk grew out of the cellar window of {site0}, long as an arm, up through the glass and into the "
     "light, and at its base crouched what used to be {A}. {B} took in the neat pattern the roots had made, and then "
     "was sick in the weeds. {B} says it was beautiful, and that that's the worst of it. I think {B} is right and I "
     "wish {B} wasn't."),
    ("*", "par Anokid Bnokid", "LIGHT THROUGH THE PLATES",
     "{A} was set in the back wall of {site0}, upright, the plaster grown over the legs and fungus rising in plates "
     "across the face, so that light from a crack fell through the plates and lit {A_his} eyes from behind. {B} "
     "stood in that light for a long minute, then went out to the street and told {B_his} own two hands to stop "
     "shaking. They didn't, for an hour."),
    ("*", "love Anokid Bnokid", "THE RING UNDER THE FUR",
     "The banister at {site0} has grown a long white fringe, and {B} followed it up the stairs with a dread so heavy "
     "it felt like a hand in the back. At the top, hair tangled in the fringe, was {A}, or the garden that used to "
     "be {A}. {B} saw the ring still on the finger, shining, under the fur. {B} didn't take it. When I asked, {B} "
     "said you don't take a ring off somebody who's still wearing it. I thought about that all night and I can't "
     "find the flaw. Tell the others to keep clear of {site0}."),
    ("*", "fri Anokid Bnokid", "A FOOTPRINT TWO WEEKS OLD",
     "{B} found {A}'s footprint on the stairs of {site0}, a perfect heel preserved in a skin of pale mould, and "
     "followed the line of prints up to a door. Behind it, in a corner among the roots, fully rooted, fully gone, "
     "was the rest of {A}. {B} says the footprint was the only part of it that still looked like somebody {B} knew. "
     "Two weeks old. If we'd gone out when I first wanted to, we'd have caught up with {A_him}. That's mine to "
     "carry."),
    ("*", "Anokid Bnokid", "THE BOOTS WERE EMPTY",
     "In {site0} the boots stood upright with nothing in them but pale threads, and above them hung a stained coat "
     "on a hook. {A} had sunk into the wall and was a stain in the plaster. {B} picked up the boots, held them to "
     "{B_his} chest, and carried them out like a child. That's what we have to bury. Boots. I've told people no "
     "jokes about it, and so far there haven't been any."),
    ("*", "chi Anokid Bnokid", "GARDEN IN THE ATTIC",
     "{A} lay in the attic of {site0} under a garden of grey caps. {B} saw it from the hatch and didn't climb the "
     "last rung. {B} stayed on the ladder, head and shoulders through the hole, talking to {B_his} {A_rel} until the "
     "lamp ran dry."),
    ("*", "sib Anokid Bnokid", "THE WINDOW SEAT",
     "{A} was sitting in the window seat in {site0}, the exact spot where {A} used to sit as a kid in {A_from}, "
     "hiding from the grown-ups with {B} and a tin of biscuits. The fungus had made a crown of {A_his} head. {B} "
     "couldn't get close for the spores, so {B} slid one biscuit across the floor and left. I'd have cried."),
    ("*", "par Anokid Bnokid", "THE MASK WAS NOT NEEDED",
     "{B} had a mask, a real one with filters, saved up for a year. By the time {B} got to {A} in {site0} it wasn't "
     "needed. There was nothing left to save and nothing to carry. {B} stood in the spore-light holding the mask in "
     "both hands like something that might still be given to somebody, and then brought it home. It's in {B}'s bunk. "
     "The next person who needs it can have it, {B} says, and we all know who it was for."),
    ("*", "Anokid Bnokid", "THE WALL THAT BREATHES",
     "The wall of {site0} breathes. Slow and soft, a fine haze coming off it in pulses, and in the wall under a coat "
     "of grey bloom is the outline of {A}. {B} counted ten pulses and understood that {A} will go on doing this for "
     "years, decades, an old body in an old house giving the dark its air. I don't think that's the worst way to end "
     "up. I know how that sounds. I'm keeping it."),
]

POOLS["gone.found.enemy"] = [
    # ---- W: our clan is the WLF, the enemy is the Scars
    ("W", "sib Anokid Bnokid", "{B} CUT {A} DOWN FROM THE SIGN",
     "{B} found {A} at {site0} on {map0}. The Scars had hung {A_him} by the ankles from the sign out front and "
     "opened {A_him} from throat to belt, the way they do to every Wolf they catch. {B} cut the rope and caught "
     "{B_his} {A_rel} before {A_he} hit the ground. {B} says {A_he} weighed nothing. {B} laid {A_him} on the grass, "
     "turned around, and that was when the whistling started in the hedges. {B} got out with {A} over {B_his} "
     "shoulder and hasn't said a word since except to ask for water. Nobody goes near that sign again without a full "
     "squad."),
    ("W", "par Anokid Bnokid", "FOUR ARROWS",
     "Four Scar arrows in {A}, nailed to the door of {site0}. {B} pulled the shafts one by one and counted them into "
     "the dirt. The last went in through the WLF patch on the shoulder, on purpose. Somebody thought that was funny. "
     "I'd like five minutes with them."),
    ("W", "chi Anokid Bnokid", "THE WHISTLE FROM THE TREES",
     "{B} found {A} in {site0} laid out on a table with the hands tied, and from the dark ahead came a whistle, two "
     "short, one long. The Scars were still there, watching. {B} didn't draw. {B} picked up {B_his} {A_rel} in both "
     "arms and walked the whole length of the street under their eyes, and nobody shot. I'd have drawn."),
    ("W", "love Anokid Bnokid", "THE DOG TAG BETWEEN THE TEETH",
     "The Scars put {A}'s dog tag between the teeth, a message in the language they use, and gutted {A_him} "
     "afterwards, thoroughly, in the loading bay of {site0}. {B} wiped the tag clean on a sleeve, hung it round "
     "{B_his} own neck next to the one {B_he} already wore, and carried {A} out through the bay doors in a tarp. "
     "They mean it as a message. The only question is how we answer."),
    ("W", "fri Anokid Bnokid", "THREE ON ONE ROPE",
     "Three of ours were hanging from one rope at {site0}, {A} the last of them. {A} still had on the boots {B} once "
     "traded a rifle sling for. The Scars had cut the faces off the other two. {B} cut {A} down first, then the two "
     "strangers, because a rope is a rope, and made three trips carrying them out. That's the whole report. {B} gave "
     "it twice in the same words, like reading it off a card. Isaac wants the other two identified, and I've no idea "
     "how you do that with no faces."),
    ("W", "Anokid Bnokid", "A KNIFE IN THE FLAG",
     "A Scar knife pinned the WLF flag to the wall of {site0}, with {A} under it, a long way from the others. {B} "
     "read it like a map: ambush, bows, a short fight against many. {A} took three of them along. {B} pulled the "
     "knife, folded the flag, and counted three dead Scars in the rubble on the way out. Three for one, that's how "
     "the log will read."),
    ("W", "sib Anokid Bnokid", "WHAT THE HAMMER LEAVES",
     "{B} brought {A} home from {site0}. A Scar hammer breaks a skull from the side, and {B} knew that sound from "
     "the radio logs. {A} lay with the left side of the head gone in, one eye open and one shut. {B} turned {B_his} "
     "{A_rel} over, straightened the collar, and said, \"You owe me a rifle, you stupid bastard,\" and laughed, and "
     "couldn't stop. I let {B} laugh. Nobody near said a word."),
    ("W", "love Anokid Bnokid", "THE SCARS HAD BEEN KIND",
     "The Scars killed {A} quickly, one arrow, and laid {A_him} on the altar of {site0} with the hands crossed, like "
     "one of their own. {B} stood at the rail furious at the kindness, then lifted {A} down, spat on the altar, and "
     "put the arrow in {B_his} pocket without a curse. I don't understand the kindness either. I'd rather they'd "
     "been cruel. Then I'd know what to feel."),
    ("W", "chi Anokid Bnokid", "THE COLLAR OF A COAT",
     "{B} knew the collar of {A}'s coat on the hook outside {site0}, the way the Scars hang a Wolf's gear up beside "
     "the body. They had gutted {A_him} where {A_he} stood and left the gate open. {B} cut the straps with a hand "
     "that didn't feel like {B_his} own and took {B_his} {A_rel} down gently. They left the gate open on purpose, "
     "for the next one of us. We won't be going back that way."),
    ("W", "Anokid Bnokid", "THE HOWL FROM THE FOB RADIO",
     "{B} keyed the radio at {site0} and reported what was there: {A}, a Wolf, hanged, gutted. {B} didn't say the "
     "name aloud. The man on the FOB end paused, and then the line carried back a single dog's howl, long, the one "
     "we give a soldier. {B} cut the rope and heard the line stay open a while after the howl had ended. I was on "
     "the other desk. I put my hand over the mic, which I'm not supposed to do, so nobody else would hear me. I'll "
     "log the howl as a courtesy call. It's the nearest honest description."),
    # ---- S: our clan is Seraphite, the enemy is the Wolves
    ("S", "sib Anokid Bnokid", "SCAR PAINTED ON A SIGNPOST",
     "The Wolves tied {A} to a signpost on the road past {site0} with a sign round the neck in red paint: SCAR. Dogs "
     "had been at {A_him} before the end. {B} cut the cord and said the dying words over {B_his} {A_rel} in the "
     "cold, with a sniper somewhere in the ruins who could have taken {B_him} and didn't. We don't know why {B} was "
     "spared. {B} hasn't asked Her Light, and neither have I, though I've thought of little else all evening."),
    ("S", "par Anokid Bnokid", "SHOT IN THE BACK, FACING THE ROAD",
     "{A} was shot from behind, three rounds, the mark of a Wolf rifle, and fell on the road to {site0} with {A_his} "
     "face turned toward the island, toward home. {B} knelt in the frost and turned {B_his} {A_rel} over. The eyes "
     "were open. The whistle, the prayer cord, everything was still there and nothing had been taken. So it wasn't "
     "for loot. It was only to kill, and the Elders will want a reason, and there isn't one."),
    ("S", "chi Anokid Bnokid", "DOG BITES AND A WOLF MASK",
     "Dogs killed {A} in the courtyard of {site0}, and the Wolves laid a mask over the ruined face, a joke and a "
     "cruelty. {B} peeled the mask off, threw it in the gutter, and said every prayer for the dead that {B_he} had "
     "ever learned, in the wrong order, then made {B_himself} start again. I stayed and said the responses."),
    ("S", "love Anokid Bnokid", "THE BOWSTRING STILL TIGHT",
     "{B} found {A} in {site0} today. {A}'s bow lay beside the body with the string still tight and a fresh arrow "
     "nocked, never loosed. The Wolves must have taken {A_him} before the shot, probably a rifle from a roof. {B} "
     "unstrung the bow, wound the cord round {B_his} wrist, and carried {A} out wrapped in the cloak, praying every "
     "step of the way. I want that roof found, not to do anything about it, only so that someone knows which one. "
     "The Elders will decide what we do. I hope they decide slowly."),
    ("S", "fri Anokid Bnokid", "LOCKED AT THE WRISTS",
     "{B} found {A} at {site0} with a dead Wolf beside {A_him}, the two of them locked at the wrists and lying in "
     "one stain. {B} had to pull them apart, and it wasn't easy, because they'd died holding on. {B} dragged the "
     "Wolf aside and laid {B_his} {A_rel} out straight. {B} said no prayer for the Wolf, then said one anyway. I "
     "think Her Light will forgive that. So did I, quietly, when {B} had gone."),
    ("S", "Anokid Bnokid", "A LIGHT OUT ON THE ISLAND ROAD",
     "{B} found {A} on the causeway road in the sleet, with a Wolf patch pinned to the chest where the scarred cheek "
     "had been cut away. A message, then, and a face taken as a trophy. {B} stood over {A} a while, took off {B_his} "
     "own cloak, laid it across, and whispered to the Prophet. If the Prophet answered, {B} hasn't said."),
    ("S", "sib Anokid Bnokid", "THE WOLVES' ROPE",
     "{A} was a long time dying at {site0}. The Wolves left a rope and a stool. {B} found the stool kicked over and "
     "the dogs' paw prints in the blood, cut {A} down, and carried {B_his} {A_rel} out of {map0} on {B_his} back, "
     "singing under {B_his} breath, because the song was the only thing that would carry. The Elders needn't ask how "
     "long. {B} says so."),
    ("S", "love Anokid Bnokid", "A WOLF'S COAT ON {A}",
     "The Wolves had dressed {A} in one of their grey coats, backwards and buttoned wrong, to mock us. {B} found "
     "{A_him} sitting at a table in {site0} with a spoon in {A_his} hand. {B} took the coat off, burned it in the "
     "stove, and washed {B_his} {A_rel} with water from {B_his} own flask. Nobody asked {B} to. Nobody here will say "
     "a word against it either."),
    ("S", "Anokid Bnokid", "{A} WAS NOT FINISHED",
     "{B} found {A} in {site0} this afternoon. The Wolves had started to hang {A_him} and been interrupted, by "
     "Clickers or by their own nerve, I can't say which. The noose was slack. {A} lived a little while after the "
     "cut. {B} found the scrape marks on the wall where {A} had dragged {A_himself} along it, trying to get out. "
     "It's a small mercy and {B} won't take it as one, and I don't blame {B_him}. We buried {A_him} at dusk with the "
     "Elders' words. I sat with {B} afterwards. {B} asked if the Wolves were afraid of anything. I said Clickers, "
     "and {B} said that was an honest answer."),
]

POOLS["gone.found.fall"] = [
    ("*", "sib Anokid Bnokid", "THE ROTTEN FLOOR",
     "The floor of {site0} gave way under {A}, a square hole in the boards, and the fall broke {A_his} back. {B} "
     "found {B_his} {A_rel} face up on the rubble with the hole bright overhead. From the scratch marks {A} lived "
     "through the night, and {B} read the whole night in them and then told me, because {B} had to tell somebody. "
     "I'm leaving it out of this book."),
    ("*", "par Anokid Bnokid", "CHEST-DEEP IN THE BASEMENT",
     "The basement of {site0} was flooded chest-deep and black. {B} went in on a rope and found {A} under the stair "
     "with a fallen beam across {A_him} and both hands still up. {A} had been trying to lift it. {B} cut the beam "
     "away and floated {B_his} {A_rel} out through the dark. It took two hours. {B} came out blue and shaking and "
     "wouldn't let go until three of us pried {B_his} fingers open."),
    ("*", "chi Anokid Bnokid", "UNDER THE CAR",
     "{A} died in the garage at {site0}. A car came off its jack and pinned {A_him} across the chest, and by the "
     "scratches on the concrete {A} spent hours trying to lever {A_himself} out. {B} found the bent jack handle and "
     "the pry bar. With two friends {B} could lift that car in a minute, and that's the part {B} can't get past. An "
     "hour too late, or a day. Nobody can tell."),
    ("*", "love Anokid Bnokid", "THE SHELF IN THE CELLAR",
     "{A} was trapped under a steel shelf in the cellar of {site0}, and whatever lives in the walls down there got "
     "to {A_him} before anyone else could. {B} found the shelf, the stains, and not much else. Then {B} tried to "
     "lift the shelf, which is stupid, there was nothing under it, and held it up until {B_his} arms shook. Nobody "
     "stopped {B_him}. I wouldn't have either."),
    ("*", "fri Anokid Bnokid", "THE RAIL CAME AWAY",
     "The rail on the open stair at {site0} came off in {A}'s hand and {A} fell four floors onto marble. {B} found "
     "{A} at the bottom with one hand still gripping the loose rail, as if to give it back. I keep seeing that. We "
     "all lean on things like that rail without thinking. From now on anyone going up a stair tests it first, and "
     "I'm going to be annoying about it."),
    ("*", "Anokid Bnokid", "ICE ON THE FOOTBRIDGE",
     "{A} went through the rail of the footbridge by {site0}, into the flooded street below. {B} found a cap in the "
     "reeds, then a glove, then {A} at the water's edge among the debris, quiet and blue. The infected hadn't even "
     "bothered with {A_him}. The cold was enough. Winter's only starting, so I've told everybody: salt the bridges, "
     "rope up at the rails, nobody crosses alone."),
    ("*", "sib Anokid Bnokid", "STUCK IN THE DUCT",
     "{A} went into an air duct in {site0} to get round a pack of Clickers and wedged at the shoulders, with no way "
     "forward or back. {B} saw the boots from the corridor. {B} sat at the grille and talked for a long time before "
     "accepting that nobody was listening. I'm not writing down what was said. We're going back with a saw and rope "
     "in the morning to get {A_him} out."),
    ("*", "par Anokid Bnokid", "A RUNG NOBODY TESTED",
     "The ladder to the roof of {site0} was rotten at the third rung and {A} was halfway up when it went. {B} found "
     "the broken rung, a long smear of blood down the slates, and at the end of it {B_his} {A_rel}, with a plain "
     "ordinary look on {A_his} face, like someone who'd missed a step. That's all it was. Twenty years of living "
     "through everything, and then a rung. Somebody should have checked that ladder, and the somebody is all of us. "
     "I went up and tested every other rung myself, in the dark, and three more are soft. They're being replaced "
     "tonight."),
    ("*", "chi Anokid Bnokid", "THE FIRST BEND",
     "A sewer grate gave under {A} in the street outside {site0} and the water took {A_him} down. {B} spent a whole "
     "day in that tunnel in thigh-deep water with a torch in {B_his} teeth, and found {B_his} {A_rel} caught on a "
     "bar at the first bend, where the current gave up. The first bend. That's all {B} keeps saying when anybody "
     "asks. We've stopped asking."),
    ("*", "love Anokid Bnokid", "{A} STEPPED INTO THE SHAFT",
     "The elevator shaft at {site0} was open, and in the dark {A} walked into it like walking into any room. {B} "
     "looked down with a torch and saw the car at the bottom, and a coat. Then {B} climbed down the cable by hand so "
     "{A} wouldn't be alone for the carrying. It took an hour to bring {A_him} up, three of us on the rope. I was "
     "one of them, and I wasn't any use."),
    ("*", "fri Anokid Bnokid", "THE GLASS ROOF",
     "The glass roof of {site0} held for twenty-five years and didn't hold for {A}. {B} found the hole, the drop "
     "under it, and glass glittering all over the carpet. {B} picked a way through the pieces and carried {B_his} "
     "{A_rel} out wrapped in a curtain. {B}'s hands are cut to ribbons and {B_he} won't let anybody dress them until "
     "the burying is done."),
    ("*", "Anokid Bnokid", "THE SKIFF WAS UPSIDE DOWN",
     "{B} found the skiff upside down at the foot of {site0}, one oar caught in the reeds, and walked the tideline "
     "for hours before finding {A} in the shallows among plastic and gulls. No wound, no fight, nothing to read. {A} "
     "just went in and didn't come out. {B} sat on the boat and let the tide come in over {B_his} boots, and I let "
     "{B_him}. We bring {A_him} home on the next low water."),
]

POOLS["gone.found.none"] = [
    ("*", "sib Anokid Bnokid", "ONE THING ON A SPLINTER",
     "{B} searched {site0} on {map0} for three days and found only {A_item}, caught on a splinter on a stair. No "
     "body, no blood, no tracks. {B} sat on the stair holding it and tried to work out whether a person can vanish "
     "from a building that size, and decided, for the sake of {B_his} sleep, that a person can. I think {B} is "
     "right. I think {A} is somewhere alive and annoyed. That's what I'm going with."),
    ("*", "par Anokid Bnokid", "A TORN SLEEVE",
     "A torn sleeve hung on a nail by the door of {site0}. {B} knew the pattern, it was {A}'s. Blood had dried on it "
     "in a brown ring, a lot of it, and inside the sleeve was nothing. {B} folded it in four, put it inside {B_his} "
     "coat, and hasn't been back to {map0} since, except in dreams, {B} says. {B} wants somebody to go and look, and "
     "wants nobody to. I understand both."),
    ("*", "chi Anokid Bnokid", "INTO THE SPORE TUNNEL",
     "{A}'s boot prints go into the tunnel under {site0} and don't come out. The tunnel breathes gold, and the air "
     "was so thick that {B}'s lamp turned to a smear. {B} stood at the mouth with a cloth over {B_his} face and "
     "called {A}'s name three times, and the tunnel gave the call back slightly changed. Nobody goes in after. "
     "That's my order. {B} hates me for it and that's fine."),
    ("*", "love Anokid Bnokid", "{A}'S NOTEBOOK",
     "{B} found {A}'s notebook in the gutter outside {site0}, soaked and curling, and read it by the window, line "
     "after line. The last page is a list for the raid and a drawing of {B_him}, rough, with a crooked smile. After "
     "that the ink ran into the rain. {B} kept the notebook and said the street could keep the mystery. I told {B} "
     "it's the best portrait in the camp and {B} laughed, the first time in days."),
    ("*", "fri Anokid Bnokid", "THE FENCE AND THE WATER",
     "The fence behind {site0} was broken outward, and beyond it the grass lay flat where something big dragged "
     "something else. {B} followed the drag to the water and left a candle for {A}. The wind put it out. {B} lit it "
     "again. Stubborn is the word."),
    ("*", "Anokid Bnokid", "THE CUP WITH THE NAME",
     "In {site0} {B} found a tin cup with {A}'s name scratched in the base, a little cold coffee still in it, and a "
     "blanket beside it, as if somebody had been interrupted mid-sip. Whoever it was had left by the back. {B} drank "
     "the cold dregs, because that seemed like what {A} would have wanted, and waited a day for {A_him} to come back "
     "for the cup. Nobody came. Leave a mouthful next time, that's all I'd ask."),
    ("*", "sib Anokid Bnokid", "THE SECOND BOOT",
     "{B} found one of {A}'s boots a week ago. Today, in the yard behind {site0} on {map0}, {B} found the other, and "
     "it doesn't make the story any clearer. Two boots and a path through long grass. Nobody walks barefoot out of "
     "there for a reason I like. {B} left both boots on the step, side by side, and won't say why. They're a good "
     "pair. They're a good pair, and boots don't grow on trees."),
    ("*", "par Anokid Bnokid", "TALLY MARKS",
     "{A} chalked a tally on the wall of {site0}, one mark a day holed up, and then stopped. {B} counted twice and "
     "wrote the number on {B_his} wrist. Nothing else there but a bucket, a blanket, an open door. Somebody opened "
     "it. I say it was {A}."),
    ("*", "chi Anokid Bnokid", "TWO UP, ONE DOWN",
     "{B} called {A}'s name across {map0}, then whistled the old family whistle, two up, one down. A whistle "
     "answered from across the water, the same. {B} rowed over and found a gull on a post, a bent nail, and no one. "
     "I believe {B}, or I want to."),
    ("*", "love Anokid Bnokid", "ONE FOOTPRINT",
     "One footprint at the edge of a collapsed floor in {site0}, then rubble nobody could dig through. {B} dug two "
     "days with a spade and found a pipe, a door, cans and no {A}. Then {B} filled the hole in again, for tidiness. "
     "Nobody believed that."),
    ("*", "fri Anokid Bnokid", "THE HALF-FINISHED LETTER",
     "{B} found a half-finished letter at {site0} in {A}'s handwriting. It starts \"If you read this, don't come "
     "after me\" and stops at a smear. {B} folded it into {B_his} breast pocket and went after {A_him} anyway, of "
     "course, for another week."),
    ("*", "Anokid Bnokid", "THE TIDE CAME IN OVER THE TRACKS",
     "The last tracks went down the slipway behind {site0}, and the tide had come in over them. {B} waded out to the "
     "waist and stood in the cold looking at the horizon, as if {A} might be walking on it. The gulls wheeled. In "
     "the end {B} turned back because it was getting dark. That's the end of the search. I'll have to say so soon "
     "and I don't want to."),
]

POOLS["gone.home"] = [
    ("*", "Anokid", "CARRIED HOME ON A DOOR",
     "There was no stretcher, so {B} took a door off its hinges in {site0} and laid {A} on it, and four of the "
     "raiders carried it the whole way back from {map0}, changing sides at every corner. The dogs met them a "
     "kilometre out. At {camp} the gate opened before anyone asked. I held it. Not one of them would hand me a "
     "corner of the door, so I held the gate."),
    ("*", "Anokid", "THE APPLE TREE",
     "{B} dug the grave under the apple tree behind {camp} though the ground was frozen and the spade rang. It took "
     "until dark. Nobody offered to help, which was a courtesy, and at the end three of them came out with lanterns "
     "and stood round it. {B} put {A_item} in with {A_him} and said it was a bad tree and the apples were sour. They "
     "are. I've eaten them."),
    ("*", "Anokid", "UNDER THE CELLAR BRICKS",
     "{A} was dead too long to carry. At {site0} {B} dug a shallow trench in the cellar floor, laid {A} in it with "
     "{A_item} under the hands, and piled bricks over, so nothing would dig. On the top brick {B} scratched one "
     "letter."),
    ("*", "Anokid", "THE BURNING BY THE ROAD",
     "Anything that's lain with the infected gets burned, and {B} knew the rule. {B} built the pyre by the road to "
     "{camp} out of chair legs and a door frame and lit it at dusk, and didn't leave even when the smoke drove the "
     "others back. By midnight there was a handful of grey ash and {A_item}, blackened. {B} took only that. I stayed "
     "upwind with a bucket, and {B} knew why, and let me."),
    ("*", "Anokid", "THE NAME ON THE LINTEL",
     "{B} carved {A}'s name into the lintel of the bunkroom door with a bent nail. It took half the night. The A "
     "looks like a tent and the last letter runs off the edge, and everybody who goes through puts a thumb on it."),
    ("S", "Anokid", "THE TIDE AT FIRST LIGHT",
     "At dawn the Elders took {A} out onto the black water in a skiff, wrapped in sailcloth and weighted with stones "
     "from the island beach. {B} rowed. At the place the Prophet's people use, {B} shipped the oars, said the old "
     "words, and tipped the cloth. Then {B} sat a long while with the oars across {B_his} knees. The sea gave "
     "nothing back, which is how it should be. May Her Light keep {A}."),
    ("S", "Anokid", "TWO FINGERS ON THE EYES",
     "One of the Elders came down to the shore to see {A} laid out, put two fingers to the eyes, and told {B} that "
     "{A_hers} was a death in faith. {B} didn't answer. {B} washed {A}'s hands, the cut cheeks and the hair with "
     "well water, and sang the hymn from {A_from} where nobody could hear. I heard. I'll never say so to {B}."),
    ("W", "Anokid", "THE FLAG ON THE BIER",
     "The FOB gave {A} the flag, folded, a place in the stadium yard beside the others, and a bugle from a soldier "
     "who could barely play it. {B} stood stiff through all of it. When the officers left, {B} took the flag, put "
     "{A_item} inside the folds, laid the bundle in the earth with {B_his} own hands, and shovelled. Isaac let it go "
     "without a word. I'll say that for the boss."),
    ("*", "Anokid", "A BOWL AT THE EMPTY PLACE",
     "At the next meal the cook set a bowl at {A}'s place and nobody mentioned it. {B} ate across from it, eyes on "
     "the table, until a boy pushed it over and said it was going spare. {B} took it. Thin salty soup. {B} drank "
     "every drop."),
    ("*", "Anokid", "THE GOOD BLANKET",
     "The good blanket lived in a chest and was used for nothing, and {B} fetched it without asking. {A} was washed "
     "and wrapped and the edge tucked under by hands that knew how, as for a child. Then {B} took a needle and sewed "
     "the shroud shut in tight neat stitches and bit the thread off. Nobody said a word about the blanket. We'll "
     "need another, and it's on my list for the next trade."),
    ("*", "Anokid", "FIVE STONES",
     "Nobody had much to mark graves with, so {B} brought five stones from the riverbank at {map0} and set them "
     "along the wall where {A} is buried. One for every year {B} knew {A}, {B} told us. {B} ran out of stones, so "
     "{B} went back for more."),
    ("*", "Anokid", "SOCKS",
     "Nobody knew the right words. {B} stood at the grave with {A_item} in both hands and said, \"{A} was loud, and "
     "funny, and owed me a pair of socks.\" Somebody laughed, then everybody did. Best service anyone could've asked "
     "for."),
    ("*", "Anokid", "A HYMN ON THE WALL",
     "The night after the burial the watch heard {B} singing on the wall, low, one line over and over, a hymn from "
     "{A_from}, wrong in half the words. The watch said nothing and kept the dogs quiet. Near dawn somebody picked "
     "up the other end of the tune, then somebody else, and by first light the whole wall was singing. I was up "
     "there too. I didn't know the words. I hummed."),
    ("*", "Anokid", "WHAT WAS KEPT AND WHAT WAS GIVEN",
     "{B} went through what {A} owned, which took a quarter of an hour: a coat, a tin of tacks, {A_item}, a badly "
     "drawn picture of the camp. The coat went to a newcomer who needed one. The tacks went to the carpenter. {B} "
     "kept the drawing and {A_item} and put both on the shelf by {B_his} bunk. Fair enough. Though I'd have fought "
     "for the tacks."),
    ("*", "Anokid", "THE CART",
     "The cart that brought {A} home stood in the yard for days with the blanket still in it, and nobody would touch "
     "it. Then {B} dragged it to the burn pit and set it alight. The wheels lasted longest. When the fire dropped "
     "{B} turned the embers over with a stick and said that was the last of it. I'd wanted the wheels. I didn't say "
     "so."),
    ("*", "Anokid", "THE DOG ON THE GRAVE",
     "The dog that walked with {A} on watch lay down on the fresh earth and wouldn't be moved. {B} brought it water "
     "and scraps. On the fourth night {B} sat down next to it with a blanket. We let them keep the grave till the "
     "first frost."),
    ("*", "Anokid", "NINE NAMES ON THE GATE",
     "{B} scratched {A}'s name low on the inside of the gate, where whoever lifts the bar will see it every night. "
     "The watch added a date in a clumsier hand. That's nine names on that gate now. New rule: nobody adds one "
     "without telling us who it was."),
    ("*", "Anokid", "A MEAL ON THE GRAVE",
     "The cook made what {A} loved out of nothing, the last dried apple and the smallest potatoes, and set it on the "
     "grave before the camp ate. {B} stood over it. A crow came down and {B} let it. It was an honest portion and "
     "the crow ate every bit."),
    ("*", "Anokid", "TOLD TO THE YOUNGEST",
     "When it was over {B} sat the youngest of the camp on the step and told the boy who {A} had been: the jokes, "
     "{A_item}, {A_from}. The boy asked whether {A} had been afraid. {B} said, \"A little. Not of the right things.\""),
    ("*", "Anokid", "THE WORK OF THE HANDS",
     "{B} washed {A}'s body alone: the cuts and bruises, the old scar on the knee, the cracked thumbnail that never "
     "healed. {B} did it with a rag and warm water, steadily, like a mechanic going over an engine, until there was "
     "nothing left to wash, only the shape. I offered to help. {B} said no, this is mine. I carried the water out "
     "afterwards."),
]

POOLS["atk.fall"] = [
    ("*", "sib Anokid", "THE SECOND SHIFT ON THE WALL",
     "{A} traded shifts to cover for a cold, so {A} was on the wall when the {enemy} came over it at dusk. {B} was "
     "in the yard loading, ten metres below, and heard the first shout and the wet stop of it. By the time {B} "
     "reached the ladder the shouting had gone. {B} climbed up through the smoke and found {B_his} {A_rel} sitting "
     "against the parapet, hands in {A_his} lap, as if resting."),
    ("*", "par Anokid", "{A} HELD THE GATE",
     "{A} threw {A_his} weight on the gate bar and held it while the {enemy} hit the planks again and again. {B} had "
     "a shoulder under the beam next to {A_him}. When something broke through low down, {A} said \"Go\" in an ordinary "
     "voice, like asking for the salt, and {B} went. {B} came back later and the gate was shut. {A} was on the "
     "ground in front of it. I don't blame {B} for going. I'm saying that now, so {B} hears someone say it."),
    ("*", "chi Anokid", "OFF THE MESS ROOF",
     "{B} saw {A} go over the edge of the mess roof, not shot, not hit, only startled, a foot on a wet slate. The "
     "yard was full of smoke and shouting and the fall took less than a second. {B} ran the whole distance without "
     "breathing and knelt in the mud beside {B_his} {A_rel}, who looked mildly surprised, and then didn't look like "
     "anything."),
    ("*", "love Anokid", "A KISS BEHIND THE BARRICADE",
     "They were kissing behind the barricade, with the others laughing, when the {enemy} came out of the dark. {A} "
     "shoved {B} behind the cart and stood up. It wasn't heroic, only reflex. {B} lay there one second longer than "
     "{B} should have, still not understanding."),
    ("*", "fri Anokid", "WHERE THE BUCKET LINE BROKE",
     "The stable roof caught, and the camp formed a line with buckets, with {A} third from the well next to {B}, "
     "passing water hand to hand. An arrow from the dark went through the line between them. The bucket in {B}'s "
     "hands filled with something that wasn't water. The line closed up and went on passing, without {A}. The stable "
     "is gone, and so is {A}. I put the fire out first and cried after, and I'm not sorry for the order."),
    ("*", "Anokid", "THE DOGS ON THE WRONG SIDE",
     "The dogs were out past the fence when the attack came and the {enemy} took them first. {A} ran out to cut them "
     "loose and got caught between the fence and the road. {B} heard {A} calling the dogs by name, one after "
     "another, the way you do to settle them. A long string of names, and it stopped halfway. I've put the names of "
     "the dogs we still have on a board by the gate. It's a short list."),
    ("*", "sib Anokid", "A HOLE IN {A}",
     "{B} dragged {A} by the collar across the yard, out of the line of fire, and propped {A_him} against the water "
     "barrel. \"Don't,\" {A} said, \"you'll rip it.\" There was a hole in {A_him} that {B} hadn't noticed, in the side, "
     "low, big enough for a fist. {B} pressed both hands to it and went on talking about nothing, the weather, the "
     "beans, whose turn it was to cook, until {A} stopped answering. I came by after and {B} was still talking. "
     "Somebody has to get {B_him} to stop and I haven't managed it. The talking helps {B_him}, and I can't take that "
     "from {B_him} yet."),
    ("*", "par Anokid", "THE ALARM BELL ON THE SHED",
     "{A} rang the alarm bell from the shed roof until the rope was cut. The bell rang once more on its own as the "
     "frame fell. {B} found the clapper in the ash and has worn it on a cord for a week. The cord is fraying."),
    ("*", "chi Anokid", "A WINDOW FOR THE SMOKE",
     "The shed was on fire and {A} went in for the children's blankets. {B} saw the doorway fill with smoke and "
     "sparks, and then a beam came down across it. Every blanket came out. {A} didn't."),
    ("*", "love Anokid", "{B} FOUND THE HAND",
     "After the {enemy} pulled back, {B} walked the yard among the bodies looking for one hand: the left, scar at "
     "the thumb. {B} found it palm up beside the pump, and the rest of {A} beyond it. {B} sat down in the mud with "
     "the hand in {B_his} lap. I went to fetch {B_him} for the count and came away again. The count can wait. I'll "
     "do it myself."),
    ("*", "fri Anokid", "WATER FOR THE WALL",
     "{A} went up the ladder with the water skin as the {enemy} came in a second wave, and dropped it down to {B}, "
     "grinning, joking about being thirsty. An arrow hit the rung by {B}'s hand. The skin was still falling when {A} "
     "stopped grinning."),
    ("*", "Anokid", "HOLD MY CUP",
     "The first wave of the {enemy} was a surprise and the second a slaughter. {A} shouted \"Hold the line,\" and "
     "then, oddly, \"Hold my cup.\" {B} was holding the cup when the line broke, and held it all night. I washed it at "
     "dawn."),
    ("*", "sib Anokid", "CUT OFF AT THE GRANARY",
     "{A} shoved {B} into the grain bin when the granary wall went and shut the lid. {B} lay in the dark and heard a "
     "fight on the other side of the plank, then nothing. Grain was still running from a hole in the boards when {B} "
     "climbed out."),
    ("*", "par Anokid", "LAST OUT OF THE HOUSE",
     "{A} was the last out of the burning bunkhouse, carrying a sack of {A_from} seed grain that had no business "
     "being worth it. {B} saw {A} stagger out of the door with the sack on {A_his} shoulder and go down on one knee. "
     "The sack burst in the yard and the seed ran out across the stones, and {B} saw {A}'s hand among it, still "
     "holding on. We swept up every grain we could. It's in a jar by my bunk. We'll plant it."),
    ("*", "Anokid", "THE MESSENGER GOT THROUGH",
     "The messenger ran for {leader} and made it. {A}, who sent the messenger, didn't make the twenty steps back to "
     "the gate. {B} had followed to the door and turned in time to see it: a figure in the dark, a plain small "
     "gesture, {A} folding at the middle like someone bowing. Help came because of that run. I'd like the messenger "
     "told that, gently, and soon."),
    # ---- W
    ("W", "sib Anokid", "SCARS OVER THE STADIUM WALL",
     "The Scars came up the old stadium wall at dusk with ropes and a single whistle for a signal, and the dogs got "
     "three of them before the rest were over. {A} was on the parapet with a rifle. {B} watched {B_his} {A_rel} take "
     "a hammer across the head from a boy no older than sixteen, scarred cheeks, a face like a wooden saint. I saw "
     "the boy afterwards, dead on the steps. Sixteen. I'd like to say it made me feel less, but it makes me feel "
     "worse. Isaac wants a count of the boy's kind for the report. I'm not giving one."),
    ("W", "par Anokid", "BURNING THE KENNELS",
     "The Scars fired the kennels first to scatter the dogs, and {A} went in after them with a wet sack over {A_his} "
     "head. The dogs came out one by one, singed and howling. {A} didn't. {B} held the last dog by the collar while "
     "it strained toward the smoke, and said the same thing to it over and over: \"I know. I know.\" We lost the "
     "kennels, and {A}, and four dogs are still missing."),
    ("W", "love Anokid", "{A} HELD THE SCOREBOARD FOR AN HOUR",
     "{A} was up on the old scoreboard with a rifle when the Scars came up from the south, and for an hour {A} held "
     "them off all alone. {B} had a radio at {B_his} ear the whole time and heard it in {A}'s voice, calm, counting "
     "rounds. Then the voice changed. Then a clatter. The radio kept hissing and {B} wouldn't turn it off. An hour "
     "is a long time. The line behind {A} had time to get ready, which is the only reason we have a camp."),
    ("W", "fri Anokid", "THE FLAG CAME DOWN",
     "A Scar arrow cut the rope on the WLF flag over the gate. It came down in the mud with {A} under it, who'd been "
     "reaching to catch it. {B} pulled the cloth off and found {A} looking at the sky. Afterwards {B} folded the "
     "flag the old way, thirteen folds, and cried counting them. I'll find a new rope by tomorrow so the flag goes "
     "back up."),
    ("W", "Anokid", "AN OUTPOST WITH NO RADIO",
     "{A} was alone at the north outpost with a dog and a dead radio when the Scars hit it. The dog came back to the "
     "FOB by itself at midnight with {A}'s scarf in its teeth. {B} took the scarf. The dog led a patrol back the way "
     "it came, and the patrol was too late. Nobody should be posted alone with a dead radio. Whoever signed that "
     "rota is going to hear about it from me."),
    # ---- S
    ("S", "sib Anokid", "WOLVES ON THE ISLAND BEACH",
     "The Wolves landed at low tide in three boats. The whistles went across the island, one, two, one. {A} met them "
     "at the waterline with a hammer. {B} heard it for a good while, then not, and ran down through the surf with a "
     "machete."),
    ("S", "par Anokid", "{A} PRAYED ON THE PALISADE",
     "{A} stood on the palisade and whistled the village to arms while the Wolves' dogs came over the bank. Between "
     "every whistle {A} prayed aloud to the Prophet. {B} heard all of it, and heard the prayer turn into a different "
     "sound near the end. {A} has gone to Her Light. The Elders say a death on the wall is the best kind. {B} said "
     "nothing to that, and I don't blame {B_him}."),
    ("S", "love Anokid", "THE CLOTH ON THE FLOOR",
     "The Wolves fired the thatch while {A} was at the loom. {B} saw {A} reach to cut the half-woven cloth free and "
     "saw the arrow come through the shutters. The cloth fell in a long bright strip across the floor. Afterwards "
     "{B} wrapped {B_his} {A_rel} in it and carried {A_him} out through the smoke. I did not think it was a thing a "
     "person would do. I think it was right. We can weave another."),
    ("S", "fri Anokid", "THE RAM AT THE GATE",
     "The Wolves brought a ram on a truck from the old world and the gate buckled on the third hit. {A} stood in "
     "front of it with a spear, shouting. {B} saw the truck's lights wash over {A}, bright as the Prophet's light, "
     "and heard the rest. I won't write it."),
    ("S", "Anokid", "WHISTLES IN THE DARK",
     "{A} was out beyond the fence setting snares when the Wolves came, and the watch whistled the warning, three "
     "short. {B} listened to {A}'s whistle answer once, then again, fainter, and stop. The watch held the all-clear "
     "until the sun was well up."),
]

POOLS["bite.hidden"] = [
    ("*", "sib Anokid", "LONG SLEEVES IN THE HEAT",
     "{A} has worn long sleeves in this heat for {nd} and nobody thought anything of it until {B} noticed the cuff "
     "was stuck to the skin. The bite is on the forearm, from {site0} on {map0}, a half moon gone black at the edges "
     "with red threads running up the vein. \"I was going to tell you tomorrow,\" {A} said. {A_He} {A_has} been saying "
     "that for {nd}. Honestly I understand. I know what we do to people who tell us, and so does everyone else here. "
     "So maybe it isn't only {A}'s fault that nobody says it out loud. Maybe it's the rule too. I haven't got a "
     "better rule."),
    ("*", "par Anokid", "THE GLOVE",
     "{A} has washed with a glove on for {nd}. {B} noticed because {A} used to sing at the basin and stopped. Today "
     "{B} caught {A_his} hand and pulled the glove off, and there it was: the bite from {site0}, a hand wide, "
     "weeping, ringed in violet. {A} looked up with huge tired eyes and said {B}'s name, only that. I wish I had "
     "seen the glove. I did see the glove."),
    ("*", "chi Anokid", "THE DOGS KEPT AWAY",
     "The camp dogs have been hanging back from {A}, tails low, and the handler told {B} so, quietly. {B} told "
     "{B_himself} it was nothing. Tonight {B} went to {A}'s bunk with a lamp and lifted the blanket: a bite on the "
     "calf from {site0} on {map0}, {nd} old, swollen and shiny. {A} was awake. \"Don't tell,\" {A} whispered. I wasn't "
     "told. I found out the way everybody does, from someone's face at breakfast. I don't know what to say to {B}, "
     "who has been carrying this all night and is still on the wall. I made {B} sit."),
    ("*", "love Anokid", "HOT AS A STOVE",
     "{B} woke in the night with a body hot as a stove next to {B_him}. {A}'s shirt was soaked, and when {B} pulled "
     "it up there was a bite on the ribs, {nd} old, from {site0} on {map0}. The teeth marks were as clear as a "
     "stamp. {A} has had it hidden all that time. {B} lay quiet a long while and then lay back down and held on. I "
     "looked in on them at dawn and neither had moved."),
    ("*", "fri Anokid", "{A} PASSED THE MEDIC",
     "After the raid on {map0} the medic checked everyone's arms and necks, same as always, and {A} gave a perfect "
     "performance of a person with nothing to hide. {B} watched from three metres off and knew {A} too well to buy "
     "it. Tonight {B} found {A} behind the stable pressing a rag to a bite from {site0}, {nd} old, and praying under "
     "{A_his} breath. We are going to talk to {A} in the morning, all of us who have to. I want the medic to look "
     "twice at everybody after every outing, whatever anyone thinks about it. Twice, and under the clothes. That's a "
     "rule from tomorrow."),
    ("*", "Anokid", "THE SMELL IN THE BUNKROOM",
     "{B} had been smelling something for a day and couldn't name it, a sweetness under the sweat, like fruit gone "
     "off. Then {B} traced it to {A}'s bunk. {A}'s leg was bound in a strip of petticoat and under it the bite from "
     "{site0} on {map0} was black and shining, {nd} old. {A} said it didn't hurt. That's when everybody knew."),
    ("*", "sib Anokid", "\"JUST A SCRATCH\"",
     "\"It's a scratch,\" {A} said, and for {nd} that was the story, ever since {site0} on {map0}. {B} believed it "
     "right up to this morning, when {A} couldn't hold a spoon. The scratch is a bite with a ragged edge, hot and "
     "livid. {B} held {A}'s wrist and kept saying {B_he} wished {A} had been a worse liar. So do I."),
    ("*", "par Anokid", "{A} HID IT FOR {B}'S SAKE",
     "{A} hid the bite so as not to be sent away from {B}. {B} found it on the back of the knee, wrapped in a sock, "
     "{nd} old, from {site0}. {B} hasn't got it in {B_him} to be angry. We decide about {A} in the morning."),
    ("*", "chi Anokid", "{A}'S HAND SHOOK AT SUPPER",
     "At supper {A}'s hand shook so badly the soup went over the rim. {B} took the spoon and fed {A_him}. The bite "
     "is under the sleeve, from {site0} on {map0}, {nd} old, and it hasn't healed. {A} knew all along."),
    ("*", "love Anokid", "THE RING ON THE BITTEN HAND",
     "{A} wore the ring on the bitten hand so nobody would look at it, and for {nd} nobody did. {B} saw the finger "
     "swelling around the band and tried to turn the ring, and {A} flinched. The wound from {site0} had closed over "
     "the metal, red and hot. {B} has not taken the ring off and says {B_he} never will. I don't think {B} could now "
     "if {B_he} wanted to."),
    ("W", "Anokid", "{A} PASSED THE CHECKPOINT",
     "The gate guards checked {A}'s arms with a torch as the rule says, and {A} showed a clean wrist. The bite is "
     "higher, under the shoulder strap, from {site0} on {map0}, {nd} ago. The dogs gave it away. {B} saw them go "
     "quiet and press against {A}'s legs on the way through, whining low. Gate guards, it's under the strap too. I'm "
     "adding that to the check from tomorrow, strap off, no exceptions for rank, mine included. And somebody keep a "
     "dog at the checkpoint. They know before we do."),
    ("S", "Anokid", "THE PRAYER CORD",
     "{A} wore the prayer cord wound three times around the arm and told {B} it was for devotion. {B} found out "
     "while helping with the evening washing that it was holding a bite shut, from {site0} on {map0}, {nd} old. A "
     "faithful who bore the scar would be ashamed to show such a thing and I understand that. We prayed with {A} "
     "tonight, but we did not touch {A_him}. The Elders will speak in the morning."),
    ("*", "fri Anokid", "TWO NIGHTS WITHOUT SLEEP",
     "{A} hasn't slept in two nights. At dawn {B} found {A} on the roof with chattering teeth and an open shirt, and "
     "a livid bite on the shoulder from {site0}. {nd} of hiding it showed all over {A}'s face. The roof is closed to "
     "everyone but the watch. I've put {B} on the door."),
    ("*", "Anokid", "{A} TALKS IN THE NIGHT",
     "{B} has heard {A} muttering in {A_his} sleep for days. Last night the words came clear: \"I'm sorry, I'm sorry, "
     "I was going to say.\" {B} lit the lamp and found the bite from {site0}, {nd} old, and {A} awake, staring."),
    ("*", "sib Anokid", "THE SECOND SHIRT",
     "{A} burned a bloody shirt in the stove and {B} thought it was just tidy. It was the proof. Then {B} found the "
     "second shirt, the clean one, stiff under the armpit, and knew what it covered: the bite from {site0} on "
     "{map0}, {nd} old, and a clock that had been running the whole time. Burning the first shirt was clever. Sorry, "
     "that is not the word. It was sad."),
    ("*", "par Anokid", "THE SCARF AT SUPPER",
     "The veins in {A}'s neck had gone blue and {A} kept pulling the scarf up. At supper {B} pulled it down, gently, "
     "in front of everyone. Under it is the bite from {site0} on {map0}. Nobody at the table breathed."),
    ("*", "love Anokid", "\"ONE MORE WEEK\"",
     "{A} told {B} all of it on the roof, quietly: the doorway at {site0}, the Runner, the little hot snap on the "
     "arm, {nd} of pretending. \"I wanted one more week,\" {A} said. \"Of this. Of you.\" {B} sat with {A_him} until it "
     "got light, saying nothing, holding the bad arm as if it could be mended. I don't blame either of them. I blame "
     "the doorway."),
    ("*", "fri Anokid", "THE HANDKERCHIEF",
     "{A} was coughing last night, a thin wet cough, and this morning the handkerchief had black flecks on it. {B} "
     "cornered {A} in the stable and {A} undid {A_his} collar. The bite is on the collarbone, from {site0} on "
     "{map0}, {nd} old. \"Don't make a scene,\" {A} said. \"Please.\" We didn't. That's the most I can say for us."),
    ("*", "Anokid", "THE MEDIC SAID NOTHING",
     "The medic cut off the bandage and {B} watched the medic's face not change, which is the worst sign. A look at "
     "the bite from {site0}, {nd} old, then at {A}, then at {B}. \"Sit with {A_him},\" the medic said, and put the "
     "scissors away."),
    ("*", "sib Anokid", "{A} LAUGHED TOO MUCH",
     "{A} has laughed more these {nd} than in years, a bright, brittle laugh, and {B} was glad of it. Then {A} fell "
     "asleep at the supper table and the shirt rode up, and there was a bite on the hip from {site0} on {map0}. {B} "
     "pulled it down again and sat very still. I can't judge that."),
    ("*", "par Anokid", "{A} GAVE EVERYTHING AWAY",
     "{A} gave {B} {A_item} last week with a long speech and I thought it was odd. Now it makes sense. The bite from "
     "{site0} on {map0} has been under a bandage for {nd}, and {A} was settling accounts. Every last thing has a new "
     "owner already. Whatever we decide about {A}, nobody had better touch {A_his} bunk until we're sure."),
    ("*", "chi Anokid", "\"I GOT BITTEN\"",
     "{A} came to {B}'s bunk at midnight and put a hot hand on {B_his} arm. \"I got bitten,\" {A} said. \"At {site0}. "
     "{nd} ago.\" {B} came and woke me. Nobody else is to be woken."),
    ("*", "love Anokid C", "{A} TOLD {C} FIRST",
     "{A} showed the bite to {C} before {B}. {B} found out from {C}'s face. {A} says {B} couldn't have stood it. "
     "It's from {site0} on {map0}, {nd} old, and {B} stood it fine, all of it, to the end."),
]

POOLS["bite.end"] = [
    ("*", "sib Anokid Bnokid", "THE ORCHARD AT THE LAST OF THE LIGHT",
     "{A} asked to go out to the orchard, so {B} walked {B_his} {A_rel} out there at the end of the light, slowly, "
     "the way you walk someone with a bad leg. They sat under the oldest tree. {A} named the three dogs they owned "
     "in {A_from}, in order, and then asked {B} not to look away. {B} didn't. It took one clean second, and {B} "
     "stayed there till the stars came out. Afterwards {B} came in and ate a full bowl. I was glad to see it."),
    ("*", "sib Anokid Bnokid", "THE LAST HAND OF CARDS",
     "{B} and {A} played one more hand of cards on an upturned crate by the gate, and {A} won, like always. Then {A} "
     "stood up, unlaced {A_his} boots and handed them over. {B} took {A} behind the stable. When {B} came out {B_he} "
     "{B_was} carrying the boots and the cards and nothing else, and I want it noted that {A} cheated at cards for "
     "years and I knew, and I never said a word. I'd give a month's rations to be cheated again."),
    ("*", "par Anokid Bnokid", "\"DON'T YOU SHAKE\"",
     "{A} put the muzzle in the right place with {B}'s own hand. \"Don't you shake.\" {B} shook. \"Then count to three "
     "with me.\" They counted. {B} got as far as two. I heard it from the yard, and nobody is to bring it up with "
     "{B}. That's an order."),
    ("*", "par Anokid Bnokid", "THE STORY OF THE DAY {B} WAS BORN",
     "{A} told {B} the story of the day {B} was born one more time, with all the wrong details {B} had grown to "
     "love, and {B} listened with {B_his} head on the blanket and a knife under {B_his} palm. Around the middle the "
     "fever turned the story into nonsense. {B} waited for the end of the sentence, because {B_he} owed {A} that. I "
     "kept the others out of the room. It took a long time. Somebody should tell {B} the real version of the story, "
     "whatever that is. Once the details are lost, I mean. Someone must know."),
    ("*", "chi Anokid Bnokid", "THE WHEELBARROW",
     "{A} wanted it to be {B} and nobody else. {A} couldn't walk, so {B} wheeled {B_his} {A_rel} out to the back "
     "field, talking about the crops and the roof. At the end of the row {A} said, \"Good.\" {B} pushed the empty "
     "barrow home."),
    ("*", "chi Anokid Bnokid", "{A} LET THE SPARROW GO",
     "All that last afternoon {A} carried a stunned sparrow in cupped hands, one {A} had saved from the cat. At dusk "
     "{A} opened the hands and watched it go. Then {A} turned to {B} and said, \"Now.\" {B} held {B_his} {A_rel} by "
     "the shoulders. It was quick. I'm told the sparrow sat on the fence a long time afterwards. I think that's "
     "nonsense, but I'm writing it down because {B} says it's true."),
    ("*", "love Anokid Bnokid", "ONE LAST DANCE IN THE KITCHEN",
     "After the rest had gone to bed {A} and {B} danced in the kitchen, slow and bad and with no music, {A}'s "
     "forehead hot on {B}'s collarbone. \"Now,\" {A} said, \"while I'm still me.\" {B} turned {A} gently and the lamp "
     "went out. When it was lit again {B} was sitting on the floor with {A}'s head in {B_his} lap. I made soup. "
     "Nobody wanted any. I left it on the stove all the same."),
    ("*", "love Anokid Bnokid", "{A} WANTED THE SUNRISE",
     "{A} wanted to see one more sunrise, so we let {A} and {B} go up on the roof wrapped in a single blanket. The "
     "sky went grey and the first birds started. {A} was shaking by then, in bursts, with a wet cough. \"I can feel "
     "it behind my eyes,\" {A} said. When the sun cleared the roofline {B} did what {B_he} had promised, before it "
     "could turn. It was good of {B}. It was the hardest thing anyone has done in this camp this month."),
    ("*", "love Anokid Bnokid", "A PROMISE FROM THE CELLAR",
     "Years ago in a cellar in {A_from}, in the dark, with the Runners banging overhead, {B} made a promise: if one "
     "of us gets bitten, the other does it. It was almost a joke. Today, in the kitchen garden among the late beans, "
     "{B} held {A}'s face in both hands and said, \"It's me,\" and kept the promise. {A} thanked {B_him}. {B} is "
     "sitting with the beans now. Leave {B} be, and for God's sake nobody mention the beans."),
    ("*", "love Anokid Bnokid", "NOT A WORD",
     "They didn't speak. {A} took off the ring and put it in {B}'s hand, and {B} closed the fingers over it. They "
     "walked out the back gate and across the field. One shot, later. The watch looked at each other and nobody "
     "turned round."),
    ("*", "fri Anokid Bnokid", "{A} WAS FUSSY TO THE END",
     "{A} asked {B} to do it with the knife on the left, the one that never slips, and to be buried facing the "
     "water. {B} said that was a funny thing to be fussy about. \"I'm fussy about all of it,\" {A} said, and grinned. "
     "They went down to the shore together. {B} used the knife on the left. We buried {A} facing the water. I'll say "
     "this for {A}, nobody ever had to guess what {A} wanted."),
    ("*", "fri Anokid Bnokid", "{A} PLAYED TO THE END",
     "{A} played {A_item} on the barracks steps all that last evening. Wheezing, horribly out of tune, and the whole "
     "camp let it go on, for once. When {A} stopped, {B} stood up and said, \"I'll walk you.\" {A} nodded. They went "
     "along to the far wall slowly, still arguing about the song. If anyone wants to know why nobody complained "
     "about the noise tonight, that's why. Tomorrow you can complain again."),
    ("W", "Anokid Bnokid", "\"MAKE IT CLEAN\"",
     "{A} insisted on a soldier's end, so {B} borrowed the squad's good rifle and walked {A} out past the dog run at "
     "dawn. {A} stood up straight and said, \"Make it clean.\" {B} said, \"Sir.\" It was the wrong rank. It was the only "
     "one {B} could think of. The rifle's back in the rack, cleaned and oiled, because {B} insisted on doing that "
     "too. We're all going to pretend we didn't notice {B}'s hands shaking while {B_he} did it. Isaac can complain."),
    ("S", "Anokid Bnokid", "DONE IN THE OLD WAY",
     "The Elders ruled it must be done the old way, at the shrine, by the one who loved {A} best. That was {B}. {B} "
     "knelt in the grass with {A} before the Prophet's stone and said the words, and when it was finished the whole "
     "village whistled one long note and stopped together. It is hard. It is meant to be hard. I have not been able "
     "to stop thinking about it, and I do not think I am meant to."),
    ("*", "sib Anokid Bnokid", "THE LAST OF THE FAMILY",
     "{A} and {B} were the last of their family from {A_from}, and {B} understood that by dusk {B_he} would be the "
     "only one left. {A} said so first and laughed. {B} started crying and {A} said, \"Be useful and stop that.\" {B} "
     "stopped. Then {B} took the family blade and did it. {B} is eating with us tonight. {B} says there's nothing "
     "else to do, and that's true, and I hate it."),
    ("*", "par Anokid Bnokid", "{A} SAID {B}'S NAME",
     "In the last hour {A} said {B}'s name over and over, very softly, like something being counted. {B} sat on the "
     "floor of the tool shed and answered every time. Toward the end the name changed. {A} was saying a name {B} "
     "didn't know, maybe {A}'s own mother's, and {B} answered to that one as well. I asked {B} afterwards whether "
     "that was hard. {B} said no, the hard part was after."),
    ("*", "chi Anokid Bnokid", "THE SMALL KNIFE",
     "{A} gave {B} the small knife, handle first, like passing salt. \"Be quick,\" {A} said. {B} wasn't quick. {B} was "
     "as gentle as I've ever seen anyone be, and then it was done. The knife is on the mess table tonight and should "
     "stay there."),
    ("*", "love Anokid Bnokid", "SNOW ON THE WALL",
     "{B} knelt in the snow beside {A} in the lee of the wall. \"It's all right,\" {A} said. \"It's quiet.\" It was. {B} "
     "stayed kneeling out there an hour after, going blue about the lips, until I went and got {B_him} in."),
    ("*", "fri Anokid Bnokid", "THE COLD TEA",
     "{B} made tea the way {A} likes it, black and far too strong, and put it on the step. {A} drank half and said, "
     "\"Let's walk.\" The cup was still there this morning with dust on it. I moved it. {B} was angry for an hour, and "
     "then thanked me."),
    ("*", "sib Anokid Bnokid", "{B} FOUND THE NEAREST FIELD",
     "{A} wanted to go back to the field behind the house in {A_from}, which is much too far. So {B} took {A} to the "
     "nearest field and said it was the same one. {A} knew it wasn't. {A} said it was close enough. It was dark by "
     "then, and {B} says {B_he} {B_was} glad of that. I hope {A} was too. We buried {A} at the edge of that field in "
     "the morning."),
    ("*", "par Anokid Bnokid", "ONE LAST DAY OF FISHING",
     "{A} wanted to fish one more time, so {B} took {B_his} {A_rel} to the flooded street with two lines and one "
     "hook. An hour, nothing caught. \"Good day,\" {A} said, and put down the rod."),
    ("*", "love Anokid Bnokid", "\"YOU'RE A TERRIBLE TAILOR\"",
     "{A} wore the shirt {B} mended last week, stitches all uneven, and kept stroking the seam. \"You're a terrible "
     "tailor,\" {A} said. {B} agreed. \"Don't stop.\" {B} promised. Then they went out to the wall together and only "
     "{B} came back."),
    ("*", "fri Anokid Bnokid", "THE LAST CIGARETTE",
     "{B} gave {A} the one cigarette {B} had saved for a year. {A} smoked it on the wall, blowing rings at the moon. "
     "Then {A} ground it out and held out both wrists, like someone waiting to be tied. {B} led {A} out through the "
     "gate. Nothing to add."),
    ("*", "Anokid Bnokid", "{B} SAT UP WITH {A}",
     "{B} sat up with {A} through the fever until they were both too tired to tell it from sleep. It was done in the "
     "grey light, quietly. {B} washed {B_his} hands in the horse trough for a long time afterwards. I stood next to "
     "{B_him}. That was all."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "THE COUGH THAT WOULD NOT STOP",
     "{A} had been coughing for a week and swore it was the damp. Then the cough brought up black, and {B} knew the "
     "color, and so did {A}. The spores had been in {A}'s chest since the cellar at {map0}. That night {A} lay down "
     "on the bunk and asked {B} not to leave, and in the small hours something else looked out of {A_his} eyes. {B} "
     "did what a {B_rel} must. I think we should have a plan for this that is better than leaving it to the nearest "
     "person. Nobody's said it, but the cellar at {map0} is the place the sickness comes from, and I'm for staying "
     "out of cellars."),
    ("*", "par Anokid Bnokid", "WHAT THE LUNGS CARRIED HOME",
     "{A} breathed the spores in the cellar at {site0} and carried them home inside, quiet, a slow bloom. Fifth "
     "night, the breathing in the bunk turned to a rattle. Sixth night, a click. {B} was already awake and already "
     "standing in the doorway with the pipe, tears running into {B_his} collar. It's done. I wish I could say I'd "
     "been braver than {B}, but I'd have been in the next room with the door shut."),
    ("*", "chi Anokid Bnokid", "THE CHILD'S SIDE OF THE BED",
     "{B} sat watching {A} sleep, the way {B} used to watch {A} as a baby, and saw the first sign: a fine silver "
     "thread at the corner of the mouth. {B} said {A}'s name softly. {A} woke and looked, and looked not quite "
     "right. {B} told {B_his} {A_rel} to close {A_his} eyes. {A} did. I'd like to say that was easy, but nothing "
     "about it was easy."),
    ("*", "love Anokid Bnokid", "A BREATH THAT SMELLED OF ROT",
     "{A} kissed {B} goodnight and {B} noticed the breath: faint, sweet, wrong. By midnight the bunk was shaking. By "
     "two {A} was crying out in someone else's voice. {B} lit the lamp and saw the fur on the lips and the eyes. It "
     "wasn't a bite. It was the air. {B} cut the story short, and the night. I have written it up as short as {B} "
     "told it, and no longer."),
    ("*", "fri Anokid Bnokid", "THE LAST GOOD HOUR",
     "{A} was fine at supper, joking and cheerful. By midnight {A} was hot and cracking with it. {B} sat on the edge "
     "of the bunk wiping {A}'s face, talking, and watched the pupils slowly blur. When it came, it came all at once, "
     "like a switch, and {B} was already holding the thing that would end it. What bothers me is the supper. {A} ate "
     "two helpings. I gave them to {A}."),
    ("*", "Anokid Bnokid", "THE BUNKROOM SHUT",
     "{B} emptied the bunkroom with a lie about a leak, bolted the door from the outside, and went back in alone. By "
     "then {A} was on all fours in the corner, clicking against the plaster. {B} had a blanket in one hand and a "
     "hammer in the other. {B} used the blanket first. I wish we'd been told the truth. We'd have understood."),
    ("*", "sib Anokid Bnokid", "SOMETHING ELSE IN THE ROOM",
     "A wet gurgle woke {B}, then a creak. {B} sat up in the dark. Across the room {A} was upright on the bunk, head "
     "turned strangely, the faint gold dust of spores sifting from the mouth. {B} said the old pet name, once. Then "
     "the lamp, then the hatchet. Nobody else was in the room. Nobody else would have been fast enough, and I say so "
     "as someone who has been asked."),
    ("*", "par Anokid Bnokid", "THE GREEN BLANKET",
     "{B} wrapped {A} in the old blanket first, the green one from {A_from}, and held {B_his} {A_rel} while the "
     "shaking went through, and then did the other thing, with the knife, close and quick. The blanket is what {B} "
     "cried into afterwards. It still smells faintly of {A}. I told {B} to keep it, and that we will manage without."),
    ("*", "love Anokid Bnokid", "THE CLICKING IN THE WALL",
     "{A} asked to sleep in the stable, apart, because of the cough. {B} lay awake listening through the wall. The "
     "cough became a clicking, and the clicking became a thud against the boards. {B} got up, took {A_item} down off "
     "its nail, and went out to the stable, and said {A}'s name in the doorway. That is all {B} has told us. I think "
     "it's enough."),
    ("*", "chi Anokid Bnokid", "THE SCRATCHING AT THE DOOR",
     "{A} locked {A_himself} in the cold-store when the shaking began. That was brave, braver than most of us would "
     "be. {B} sat with {B_his} back against the door, and when the scratching started it was soft at first, a "
     "pattern, like a child knocking to be let in. {B} said \"I'm here\" and kept saying it until the sound changed. "
     "Then {B} opened the door. I'm not going to write down the rest."),
    ("*", "fri Anokid Bnokid", "THE MASK SLIPPED",
     "{A} wore a cloth mask for weeks, an honest homemade one, and slept in it. The night it slipped, {B} was "
     "sitting right there and saw it: the breath, the gold dust. They actually laughed, grimly, the two of them, "
     "which I can't explain. Inside the hour {A} was very bad. {B} stayed to the end with the mask on and a hand "
     "ready, and then did what we all knew {B} would have to do. I'm sorry. We tell everyone to keep the mask on, "
     "and it still comes down to one piece of cloth."),
    ("*", "sib Anokid Bnokid", "WHAT DID WE CALL THE DOG",
     "As it began, {B} asked {A} one question only the real {A} could answer: \"What did we call the dog?\" {A} said "
     "\"Biscuit,\" then said it again, wrong, and again, and then said nothing. {B} did what was needed, and said the "
     "dog's name out loud to the empty room. I've written it here because someone should remember it. Biscuit, then. "
     "The dog was a good dog."),
    ("*", "par Anokid Bnokid", "THE BELT AND THE BEDPOSTS",
     "{B} belted {A}'s wrists to the bedposts at midnight, gently, because {A} asked, and sat holding {A_his} foot. "
     "The belts held until three. After that {B} says {B_he} {B_does}n't remember much, only the cold of the hammer, "
     "then morning."),
    ("*", "love Anokid Bnokid", "THE LAST HYMN",
     "{A} sang to {B} through the long night, little songs and hymns, and by the early hours the singing had cracked "
     "in two. {B} held {A_his} hand through the heat and the change. The tune ended mid-line with a howl. {B} "
     "finished the line in a whisper, and then did the rest. I hope somebody holds the two of them."),
    ("*", "Anokid Bnokid", "THE WALK AFTER MIDNIGHT",
     "When the fever began {B} walked {A} out into the field, past the gate and the dogs, so the camp wouldn't have "
     "to hear it. {A} walked straight, and then not, and then fell. {B} knelt in the wet grass and did what had to "
     "be done, with {B_his} own hands. Nobody was meant to know. I was on the gate and I know. I won't say a word to "
     "{B}, but I'll leave a hot drink at {B_his} bunk."),
]

POOLS["mercy.end"] = [
    ("*", "sib Anokid Bnokid", "THE THIRD NIGHT OF ASKING",
     "On the third night {A} stopped asking in jokes. The pain had been in the gut for a month, a hard lump the "
     "medic pressed once and then covered with a sheet. {A} said {B}'s name plainly, and then said the thing that "
     "needed saying. {B} went out for water and came back with something else in the other hand. Afterwards {B} sat "
     "on the step until the first birds. We're all too quiet about this, me included. The medic said afterwards that "
     "it was what a good friend does, and I want to believe it. Most of us can't look at {B} yet, so the step stays "
     "empty at night."),
    ("*", "par Anokid Bnokid", "THE LAST TIME TO TUCK THEM IN",
     "{B} tucked {A} in, the way {A} once did for a small {B}. \"You know what I'm asking,\" {A} said. {B} knew. "
     "Nobody heard anything in the night. By morning the blanket was folded at the foot and {A} lay under the sheet "
     "with {A_item} on the chest."),
    ("*", "chi Anokid Bnokid", "A WHISPER THAT ASKED",
     "The disease in {A}'s lungs wore {A_him} down to a whisper, and one afternoon the whisper asked {B} for "
     "something. {B} pretended not to understand, twice. The third time {B} said yes. {B} sat holding {B_his} "
     "{A_rel}'s hand until the sun left the window, and what followed, followed. {A} is gone. {B} will never tell "
     "how, and I'm not going to ask."),
    ("*", "love Anokid Bnokid", "THE NIGHT THE MORPHINE RAN OUT",
     "When the morphine ran out the screaming started, and {B} sat out in the hall with {B_his} hands over {B_his} "
     "ears for an hour. Then {B} went in, shut the door, and sat on the bed. \"Yes,\" {A} said. \"Yes, please.\" The "
     "door stayed shut until dawn. {B} came out with {B_his} sleeves wet to the elbow. We should have had more "
     "morphine. That's the only thing I want to say about it, and I'll say it to anyone who asks. {A} was not a "
     "complainer. That's why it was so loud. We all heard it through the walls and not one of us went in, and that's "
     "on every one of us."),
    ("*", "fri Anokid Bnokid", "A PROMISE FROM THE OLD DAYS",
     "{A} made {B} a promise in the QZ, long ago, in the dark of the checkpoint queue, and now {A} called it in. {B} "
     "said, \"Not yet.\" {A} said, \"Now.\" They argued until the lamp burned low, and then suddenly {B} stopped "
     "arguing. The camp found out at breakfast. We buried {A} that afternoon. I'm only writing down that it was "
     "{A}'s choice, and nobody here is to say otherwise. Some of us are angry about it. I'm not sure that's the "
     "right thing to be angry about. {A} had the right to choose, I think, if anyone does."),
    ("*", "Anokid Bnokid", "THE MEDIC LOOKED AWAY",
     "The medic left the dose on the table and went out to wash instruments, which took a very long time. {B} "
     "understood. {B} knew what {A} had asked for, and what it would cost, and who would be blamed for it. {B} said "
     "a prayer, for the first time in years, and went in. If anyone wants to blame someone, they can blame me. I saw "
     "the medic go."),
    ("*", "sib Anokid Bnokid", "WITH THE WINDOW OPEN",
     "{A} asked for the window open, and for the sound of the yard: the dogs, the pump, some kid whistling out of "
     "tune. {B} sat on the sill with {A}'s head in {B_his} lap and they listened. When the kid stopped whistling, "
     "{B} did what {A} begged for and held on till the yard went quiet. Everybody left them be. I took the dogs "
     "round the long way so they wouldn't bark."),
    ("*", "par Anokid Bnokid", "WHAT {A} WHISPERED",
     "At the end {A} whispered something to {B}, and {B} has never repeated it. Not a prayer, not a curse. An "
     "instruction, and {B} followed it, alone, with the shutters closed. {A} died that night."),
    ("*", "chi Anokid Bnokid", "A LOAF BY THE BED",
     "{B} baked a loaf from the last of the flour and set it by {A}'s bed still warm. {A} couldn't eat it, only "
     "smell it. They sat with the smell between them an hour, then {B} sent everyone from the door. {A} died before "
     "supper."),
    ("*", "love Anokid Bnokid", "THE QUIET HOUSE",
     "{B} sent the rest of us out to the far field on an errand and shut the camp up quiet as a house at Christmas. "
     "{A} had asked for it quiet. They lay side by side on the bed with the curtains drawn, and {B} read aloud from "
     "the only book left in camp, until the book was done. {A} did not wake from the last page. I was annoyed about "
     "being sent away, and now I am not."),
    ("*", "fri Anokid Bnokid", "THE OLD SOLDIER'S DEBT",
     "{A} once carried {B} three kilometres on {A_his} back, wounded, and never mentioned it. Now {A} asked for the "
     "debt to be paid. {B} did it, then told the leaders it was done and nothing more. They didn't push."),
    ("W", "Anokid Bnokid", "THE DOG HANDLER'S WORD",
     "In the kennel yard, with a dog chain slack between them, {A} asked {B} for one thing and put a hand on {B}'s "
     "wrist. {B} said \"On my honour.\" Behind the kennels, after dark, with a dog sitting quiet between them, {B} "
     "kept it. The dog howled once, long, when it was over, then lay down. Dry-eyed kennel hands the next morning, "
     "and nobody spoke of it at the post."),
    ("S", "Anokid Bnokid", "THE PROPHET'S FORGIVENESS",
     "The Elders said pain is a path, and let {A} walk it a full week, and then {A} begged. {B} went to the shrine "
     "and asked the Prophet's forgiveness first, and again after, and then went to {A}'s bedside with the cord in "
     "{B_his} hand and the cheek-scars burning. {A} is at rest. I do not think Her Light will hold it against {B}. I "
     "pray She doesn't."),
    ("*", "sib Anokid Bnokid", "A WORD ABOUT THE DOG",
     "\"Look after the dog,\" {A} said. \"Do it now, before the fever comes for the rest.\" {B} said \"I will\" and meant "
     "it, though it wasn't the dog {A} was asking about. The rest took five minutes. The dog sat outside the door "
     "the whole time."),
    ("*", "par Anokid Bnokid", "THE SHEET PULLED UP",
     "{B} pulled the sheet up to {A}'s chin and smoothed it flat. \"It's all right,\" {A} said. \"You were a good one.\" "
     "{B} doesn't remember what came next, and wasn't meant to. {A} was gone by morning."),
]

POOLS["fade.ill"] = [
    ("*", "sib Anokid", "{B} CHALKED THE FEVER",
     "{B} chalked {A}'s fever on the wall above the bunk, one line a night, and the line kept climbing. By the sixth "
     "night it ran off the top of the plank. {A} lay there with cracked lips and {B} dripped water in with a rag, a "
     "drop at a time, talking quietly about {A_from}. {A} died at dawn, between one drip and the next. Nobody in the "
     "camp has a thermometer, which is why the chalk. We should ask next time anyone goes to a town. The wall stays "
     "as it is until the spring. I don't want anyone painting over it."),
    ("*", "par Anokid", "{A} COULD NOT BREATHE",
     "It started as a cough in October and by November it was a rattle, and then every breath was like hauling a "
     "bucket up a well. {B} propped {A} on three pillows and held a bowl of steaming water under {A_his} chin. It "
     "didn't help. It was something to hold. In the last hour {A} said {B}'s name, and one word after it, and the "
     "word was \"warm.\" I'm putting an extra blanket on every bunk with a cough. No arguing, no matter who it is. And "
     "somebody go and look at the chimney, because the smoke is coming back into the room."),
    ("*", "chi Anokid", "A NAIL IN A DOORFRAME",
     "It was a small cut on {A}'s thigh, a nail in a doorframe, and nobody gave it a thought. By the end of the week "
     "the leg was a tight shining stranger and the smell filled the room. The medic cut twice. {B} held the lamp and "
     "did not look away. After the third cut there was nothing left to try. New rule from tomorrow: any cut, however "
     "small, gets cleaned and shown to the medic. No exceptions, not even for me, and I mean it, because I am the "
     "one who walked past that doorframe a hundred times and never pulled the nail."),
    ("*", "love Anokid", "{B} MOVED INTO THE BUNK",
     "When the sickness got bad {B} moved into {A}'s bunk and slept with a cheek on the pillow, breathing in time "
     "with the rattle. When the rattle stopped {B} woke. The bunk stayed warm a bit longer than the body did, and "
     "{B} lay there until it didn't. We left the two of them alone for most of the morning. Nobody had the heart to "
     "do otherwise."),
    ("*", "fri Anokid", "BEAN BROTH AND A BASIN",
     "{B} spooned bean broth into {A}, wiped {A_his} face, changed the basin and chatted about nothing, a rumour "
     "about the supply cart, the dog's litter. {A} laughed once, a ghost of the old laugh, and slept. The basin was "
     "the last thing {B} emptied before it all went quiet. I keep writing that it's nothing, that it's only a basin."),
    ("*", "Anokid", "THE EMPTY CLIPBOARD",
     "The medic stood at the foot of the bunk with the clipboard held flat against {B}'s chest, like a shield. "
     "\"There is nothing more,\" {B} read. The page was blank. The infection had outrun the medic's stores. {B} took "
     "the clipboard, sat beside {A} and, for no reason I can name, put it under {A_his} hand. We need more stores. "
     "We needed them a month ago."),
    ("*", "sib Anokid", "THE ROAD FROM THE WINDOW",
     "{A} broke a rib in the raid and kept working through it, and a splinter went in. The infection came up from "
     "underneath, slow and merciless, the skin gone purple, the pain steady. {B} dragged the bunk over to the window "
     "so {A} could see the road, and {A} watched it right to the end, like waiting for someone. I asked {B} who. {B} "
     "said nobody, just the road."),
    ("*", "par Anokid", "THE LAST OF THE HONEY",
     "{B} stirred the last of the honey into the willow-bark tea and held the cup to {A}'s mouth. {A} swallowed a "
     "little. \"That's good,\" {A} said. It was the last thing {A} said clearly. {B} put the cup down, still warm, and "
     "sat on the floor with {B_his} head against the bed frame. We're out of honey now. I'd rather it went like that "
     "than to the stores."),
    ("*", "love Anokid", "BLANKETS ON, BLANKETS OFF",
     "The fever kept swinging. {B} piled the blankets on and pulled them off by turns in the dark. The last time {B} "
     "pulled them off, {A} didn't need any. {B} folded them and put them back on the shelf."),
    ("*", "chi Anokid", "THREE LETTERS",
     "In the last week {A} dictated three short letters to people in {A_from}, who must be dead, and {B} wrote them "
     "out in neat block capitals and read them back. {A} nodded. {B} folded them into {A_item} and kept the lot. "
     "They'll never be sent."),
    ("*", "fri Anokid", "FOUR NIGHTS ON A STOOL",
     "{B} sat four nights on a stool beside the bunk, sleeping only in the gaps, chin on chest. On the fourth night "
     "{A} woke up clear-eyed and asked for water and for a moment {B} thought the fever had broken. It hadn't. It "
     "was just the last thing the body could do. By dawn the stool was a stool again."),
    ("*", "Anokid", "CAMPHOR",
     "We burned the last of the camphor in a tin at the foot of the bed and the sharp smell hung around long after. "
     "{B} will never smell it again without a tight chest and a small tin lid. {A} went quietly, in the middle of a "
     "sentence about nothing, with a hand on {B}'s sleeve. Anyone with camphor left, you have a better use for it "
     "than the stores do. Bring it to me."),
    ("*", "sib Anokid", "FORTY PACES TO THE PUMP",
     "On the last afternoon {A} wanted to walk to the pump one more time, and {B} held {A_him} up the whole forty "
     "paces. {A} drank from the spout, spluttering. \"That's better,\" {A} said, and had to be carried back, and "
     "didn't walk again. I wanted to stop them and I'm glad I didn't."),
    ("*", "par Anokid", "{B}'S BIRTHDAY, MOSTLY",
     "It was {B}'s birthday and {A} remembered, though {A} hadn't been awake in two days. {B} found a tin of peaches "
     "under the pillow with a string bow on it. {B} ate one slice sitting beside {A} and put the tin back where it "
     "had been."),
    ("*", "love Anokid", "THE MOTH IN NOVEMBER",
     "On the last night {A} laughed at nothing, at a moth by the lamp, a moth in November, and {B} laughed too until "
     "it hurt. {A} gripped {B}'s hand very hard. \"Look at that,\" {A} said. \"Tough little bastard.\" The moth was "
     "still there at dawn. I left it alone. It's still there now, if anyone wants to know."),
    ("*", "chi Anokid", "{B}'S ROUTINE",
     "{B} has a routine that keeps {B_him} on {B_his} feet: wash, water, turn, comb {A}'s hair. This morning the "
     "hair was still warm when {B} finished. {B} washed the face again, because the routine has no last step."),
    ("*", "fri Anokid", "TOO LATE FOR THE MEDICINE",
     "Somebody swore a trader two towns over had medicine. {B} walked two days to get it and two days back, and it "
     "reached {A}'s mouth a day too late. {B} sat in the yard turning the empty vial in the light until the cook "
     "took it out of {B_his} hand. I never believed that trader. I should have said so before {B} left, and I "
     "didn't, because I wanted it to be true as much as anybody. {B} is a better person than the rest of us for "
     "going. I'm saying that here since I won't say it aloud. We don't trade with that man again."),
    ("*", "Anokid", "{A} BY THE STOVE",
     "We moved {A} next to the stove for the warmth and the whole bunkroom arranged itself around the bunk without "
     "being asked. Nobody talks loud, boots stay in the corridor, a kid goes for wood every hour. {A} died in the "
     "middle of the night. Nobody woke except {B}. It's the best this room has ever behaved, and it shouldn't have "
     "taken this."),
    ("*", "sib Anokid", "{A} DREW THE ROAD",
     "{A} drew the road to {A_from} in the dust on the floor with one finger, and {B} sat on the other side of the "
     "drawing answering questions, left or right, how many bridges. The finger stopped halfway down. {B} finished "
     "the road for {A_him} and then walked it in {B_his} head all night. I know {B} didn't sleep, because I didn't "
     "either, and we could hear each other not sleeping. {A} is gone."),
    ("*", "par Anokid", "\"YOU'LL DO\"",
     "{A}'s mouth had cracked with the fever, and {B} salved it with grease from the kitchen and held {A_his} head. "
     "{A} stared at {B} for a long time, as if trying to memorise something. \"You'll do,\" {A} said. That's the whole "
     "speech. {B} told me it was the nicest thing anyone ever said to {B_him}, and I said that says a lot about the "
     "people {B} knew. We both laughed. First laugh in days."),
    ("*", "love Anokid", "THE SPOON IN THE BOWL",
     "After {A}'s funeral {B} found a spoon still standing in the bowl on the shelf, a dried skin of broth on it, "
     "where it's been the whole last week. {B} washed the bowl and put the spoon back in."),
]

POOLS["fade.ill.kid"] = [
    ("*", "Akid kin", "PAPER BOATS",
     "In the last week {A} folded paper boats out of ration labels and the backs of old maps and lined them up on "
     "the sill, a whole fleet. {B} sat by the bed every night and each morning there were one or two more boats. The "
     "morning there were none, {B} sat with the fleet a long time. Then {B} put the boats in a tin and carried them "
     "down to the water and let them go. I walked down with {B}. We didn't talk. It was cold, and the tin came back "
     "empty."),
    ("*", "Akid kin", "THE ONE SONG {B} KNEW",
     "{A} couldn't keep anything down anymore, not broth, not water, not the cook's sugar cube. {B} held {A_him} "
     "every hour and sang the one song {B_he} know{B_s} all the words to. {A}'s lips moved on the chorus. Cook, the "
     "sugar wasn't wasted."),
    ("*", "Akid chi", "THE LOOSE TOOTH",
     "{A} had a loose tooth all week and wiggled it constantly with a thumb, and the whole camp was waiting for it. "
     "It came out the night before the end. {B} found it in {A}'s palm, small as a grain of rice, and has kept it in "
     "a matchbox with {A_item}. That's the whole entry."),
    ("*", "Akid sib", "{A} LIED, {B} LIED BACK",
     "{A} told {B} that the fever was getting better, and that {B} should go to sleep, and that tomorrow they would "
     "go down to the river. {A} is a bad liar. {B} is a worse one and said \"Okay.\" They both lay awake pretending "
     "until it got light and the pretending was over."),
    ("*", "Akid kin", "THE DOG ON THE BED",
     "Against every rule we let the camp dog onto the bed, and it lay along {A}'s legs for three days without "
     "eating, breathing in time. {B} didn't shoo it. When it was over the dog got up, walked out of the room and "
     "stayed outside the gate for a week. The rule stays. But I let the dog keep that one."),
    ("*", "Akid kin", "THE COUNTING GAME",
     "By the end {A} was too weak to talk, so {B} played the counting game. How many windows in the old school. How "
     "many steps down to the cellar. How many dogs in the pack. {A} answered by blinking. The last question {B} "
     "asked didn't have an answer, and {B} asked it softly anyway. I was in the doorway for the last of it and I "
     "don't think {B} knew."),
    ("*", "Akid chi", "{A}'S DRAWINGS",
     "{A} drew until the pencil wouldn't stay in the hand. The camp, the wall, a long stick-figure line of "
     "everybody, each with big careful hands. {B} pinned them over the bunk afterwards. People stop at them and "
     "count the stick figures to find themselves. I've found myself. I'm standing next to the dog."),
    ("*", "Akid sib", "{B} DISOBEYED",
     "We told {B} to sleep in the other room and {B} didn't. {B} crept into {A}'s bunk in the dark, careful, the way "
     "kids do when they know it isn't allowed, and put an arm round {A_him}. The fever was so high it was like "
     "holding a hot loaf, {B} said. In the morning it was {B} who had to call for help. I am going to ask who put a "
     "kid in there alone at night in the first place."),
    ("*", "Akid kin", "SOUP WITH A FACE",
     "{B} made the soup into a face, a carrot nose, two bean eyes, a smile of oil, and put the bowl down in front of "
     "{A}. {A} laughed, once, the old laugh, and {B} nearly dropped it. That laugh was the whole day. {B} took the "
     "bowl away after."),
    ("*", "Akid chi", "THE FOX STORY",
     "{A} asked for the story about the fox and {B} told it, and {A} said tell it again, and {B} told it again, and "
     "by the sixth telling the fox had learned to fly and gone off to the moon. {A} was asleep by then. {B} kept "
     "going, quietly, to the ending, until it was light. That fox is not in the original. I checked. It's better "
     "now."),
    ("*", "Akid kin", "A SPARROW ON THE SILL",
     "A real sparrow landed on the sill the day before {A} died, the first in camp all winter. {A} saw it. \"It's "
     "come to see me,\" {A} said, and {B} agreed that it must have. It stayed an hour. {B} says {B_he} will remember "
     "every feather of it, and I believe it. I'm leaving crumbs on the sill. Don't tell me it's a waste."),
    ("*", "Akid sib", "TO THE WINDOW",
     "On the last morning {B} carried {A} to the window so {A} could see the yard and the washing line, the dogs, "
     "the open gate and the road. \"Big,\" {A} whispered, meaning all of it. {B} held {A} there until {A_his} weight "
     "changed, and then held {A_him} some more."),
]

POOLS["fade.starve"] = [
    ("*", "sib Anokid", "HALF A RATION",
     "{A} had been tipping half of {A_his} ration into {B}'s bowl for a month. {B} either hadn't noticed or had "
     "noticed and let it be, and the second is worse. {A} fainted at the pump and the cook pushed back the sleeve. A "
     "wrist and a bone. {A} lasted nine more days and turned away every spoon that wasn't matched. Half of this is "
     "on {B}, and the other half is on the rest of us for never counting bowls. The cook has changed the ladle so "
     "bowls can't be quietly halved again, and nobody is allowed to argue with the ladle."),
    ("*", "par Anokid", "THE LARGER HALF",
     "{A} gave {B} the bigger half every night and said {A} had already eaten. {B} believed it for weeks, until {A} "
     "stood up from the stove and the knees folded. After that every meal began with a fight about the spoon. {A} "
     "won three out of four."),
    ("*", "chi Anokid", "THE SEALED TIN",
     "{A} died today. {A} had walked four kilometres each way to a hidden cache to bring {B} a small parcel of "
     "tinned meat, and never opened any of it. {B} only found out when {A} didn't get up this morning. {B} has been "
     "sitting at the bedside with the parcel in {B_his} lap. The tin is still sealed. Somebody has to make sure {B} "
     "eats it, and that will be me."),
    ("*", "love Anokid", "ONE POTATO, TWO HALVES",
     "{A} and {B} had one potato between them tonight. {A} cut it in two and gave {B} the bigger half, then said "
     "{A_he} had eaten {A_his} share earlier. {A_He} hadn't. I watched {A} sip the cooking water instead. {B} saw it "
     "too and kept quiet, and I think {B} is going to regret that for a long time. What do you say to that? I've "
     "been trying all evening."),
    ("*", "fri Anokid", "BOOTS FOR A LOAF",
     "{A} traded the good boots for a loaf and handed the whole loaf to {B}. Then {A} walked the cold floor barefoot "
     "until the toes went black. {B} had no idea where the boots went until the trader strolled into the yard "
     "wearing them. {A} died a week later. I'm angry at the trader, which isn't fair, the trader paid what boots are "
     "worth. Mostly I'm angry at {A}. Tell somebody, anybody, you idiot."),
    ("*", "Anokid", "THE EMPTY LADLE",
     "The ladle came up empty the day {A} died, scraping the bottom of the pot, and the cook put it down and went "
     "outside. We ate a rind and a scrap of lard. {A} had been last in the queue for weeks and I never noticed."),
    ("*", "sib Anokid", "THE LEATHER STRIP",
     "{A} chewed a strip of leather for the sound of it, the way {A_he} had on the road from {A_from}. {B} took it "
     "away and made {A} drink broth. {A} was angry and drank it. It was too late, the body had already decided. The "
     "leather was still on the sill next day. I threw it out, then went and fished it back from the pile, and I'm "
     "not going to explain that."),
    ("*", "par Anokid", "THE JAR OF SEED CORN",
     "There's a jar of seed corn on the high shelf and {B} can't stop looking at it. {A} said no. The seed is for "
     "spring. Every night this week {B} lay next to {A}, listening to the thin breathing, and the jar stayed where "
     "it was. {A} died before the thaw. The corn went in the ground and came up well. I can't decide if {B} should "
     "be proud of that or sick about it. Probably both."),
    ("*", "chi Anokid", "FAMINE SOUP",
     "Famine soup again, boiled bark and one onion. {A} ladled {B}'s bowl first with a flourish like a waiter, then "
     "sat up straight and said not hungry. Every night. {A} is gone, and {B} says onions taste of nothing now."),
    ("*", "love Anokid", "HOLLOW",
     "{B} put a hand on {A}'s belly in the dark and it was hollow, the skin tight as a drumhead. \"You said you ate,\" "
     "{B} whispered. \"I did,\" said {A}. \"Yesterday.\" That's all {B} has told me about it. {A} didn't see another "
     "yesterday."),
    ("*", "fri Anokid", "THE LAST OF THE GRAIN",
     "The last grain in the store was half rotten, green at the edges. {A} sorted it grain by grain on the table and "
     "pushed the good ones toward {B}. {B} refused. They sat at that table all night pushing the little green heap "
     "back and forth. Neither of them won, but {A} is dead and {B} is alive, so I suppose someone did."),
    ("*", "Anokid", "TOO WEAK FOR THE WALL",
     "{A} insisted on a turn on the wall because we're short of hands, though {A} could barely stand. {B} found {A} "
     "sitting against the parapet with the signal horn across {A_his} knees and {A_his} eyes closed. {A} hadn't "
     "fallen. {A} had sat down to rest, and that's where {A} stayed. I should have pulled {A} off the roster a week "
     "ago."),
    ("*", "sib Anokid", "LOGS FOR THE STOVE",
     "{A} gathered wood all winter on legs that couldn't do it. One morning {B} found {A} out among the stack, laid "
     "out like one more log. The wood was good and dry. It burned that night. No one gathers wood alone from now on."),
    ("*", "par Anokid", "THE CANDLE BEFORE THE BREAD",
     "{A} lit a candle before the last of the bread, a habit from {A_from}, and said grace in a language {B} doesn't "
     "speak. {B} said \"Amen\" anyway. Two days later {A} was dead and {B} lit the candle over an empty plate."),
    ("*", "love Anokid", "SNOW PORRIDGE",
     "{A} and {B} ate snow melted with a pinch of salt tonight and called it porridge. {A} said it was the best "
     "thing {A_he} had had in years, and {B} agreed. It's a joke, mostly. It got them through the week, and then it "
     "stopped being one."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "A CHILD'S TIN CUP",
     "{A} carried a tin cup everywhere these last weeks and held it out politely at every door. The cook filled it "
     "with whatever there was, mostly water. {B} watched the line in the cup creep down as {A} sipped, hour on hour. "
     "The cup was still in {A}'s hand when the long sleep came. Every door in camp opened for that cup, and I want "
     "it on record that nobody shut one."),
    ("*", "Akid kin", "BARK STEW",
     "{B} made bark soup and called it stew, and {A} played along, solemn, with the big spoon. By the third week {A} "
     "couldn't hold the spoon. {B} fed {A_him} and told {A_him} it was stew, right to the end. I'd have told the "
     "same lie."),
    ("*", "Akid chi", "THE WEDDING RING FOR TWO TINS",
     "{B} traded the wedding ring for two tins, and the tins for ten days, and the ten days ran out. {A} lay in the "
     "bunk very light and very quiet, like a bird made of paper. {B} lay beside {A_him} and sang to {A_him} every "
     "hour and didn't stop until there was nobody left to hear it. It wasn't a bad trade. I'd like somebody to say "
     "so to {B}."),
    ("*", "Akid sib", "THE HALF SANDWICH",
     "{A} held out half a sandwich, the last one, and {B} said \"I'm full.\" Both knew it was a lie. They split it "
     "again and again until one sliver was left on the blanket and neither would touch it. In the end I put it in "
     "{A}'s mouth myself."),
    ("*", "Akid kin", "A FEAST IN THE DARK",
     "{A} described meals in the dark, night after night: eggs, bacon, sugar. \"What else?\" {B} kept saying. "
     "\"Pancakes,\" {A} said, \"a mountain of them.\" {A} fell asleep halfway through the syrup. {B} didn't move for "
     "hours."),
    ("*", "Akid chi", "THE PLATE LEFT OUT",
     "{B} sets a plate out for {A} every night with a crust on it, and the camp lets {B}. The mice take the crust. "
     "{B} puts down a new one. A week now. I've started saving my own crusts for it."),
    ("*", "Akid sib", "A SNOWFLAKE ON THE TONGUE",
     "{A} stuck out {A_his} tongue to catch a snowflake on the last day, and {B} held {A_his} sleeve so {A_he} "
     "wouldn't tip over. \"It tastes like nothing,\" {A} said. {B} said that's how you know it's the good kind."),
    ("*", "Akid kin", "FIVE APPLE PIPS",
     "{A} chewed the last apple core in camp down to the pips. {B} saved them and planted all five behind the stable "
     "in spring. Two came up. I'm keeping the goats off them myself."),
]

POOLS["fade.elder"] = [
    ("*", "Aelder", "{A}'S TWEED COAT",
     "{A} has worn the same coat since before the outbreak, tweed with leather elbows, and wouldn't be parted from "
     "it in the last cold. {B} tucked it around {A}'s knees and listened to stories of the old days, trains and "
     "radios and a woman in {A_from} who sold peaches. By morning the coat had one more story in it. I'm keeping the "
     "coat. Don't ask me why."),
    ("*", "Aelder", "{A} TALKED ABOUT TRAFFIC LIGHTS",
     "{A} was the last one in camp who remembers traffic lights, and on the last night {A} spoke about them in a "
     "thin, delighted voice. \"Red, then green, then amber. Everyone waited.\" {B} turned the lamp low and asked what "
     "they were waiting for. \"Nothing,\" {A} said. \"That was the wonder of it.\" {A} died before morning. I never saw "
     "one myself."),
    ("*", "Aelder", "THE BOOT MENDER",
     "{A}'s hands mended every boot in {camp}. Yesterday they lay still on the blanket, spotted, knuckles huge. {B} "
     "took one and turned it over and said {B_he} could remember the shape of every stitch. Afterwards the whole "
     "camp lined up at the door, one by one, each with a pair of boots to show. We're going to have to learn this "
     "trade, and soon, since mine are coming apart."),
    ("*", "Aelder", "{A} WANTED TO SEE THE SNOW",
     "{A} asked to see the first snow and it came the night before the end. {B} propped {A} at the window and wiped "
     "the glass with a sleeve. \"Twenty-five of them,\" {A} said, \"since the world broke.\" {A} counted them on the "
     "fingers of the one good hand, slowly, lost count, and smiled. It was a good death, if there is such a thing. "
     "Most of us won't get one that good."),
    ("*", "Aelder", "FORTY-ONE PEBBLES",
     "{B} found a bag of grey river pebbles in {A}'s pocket, one for everyone {A} has buried. Forty-one. {B} added a "
     "forty-second from the yard and nobody has said whose it is. We should add one for {A}."),
    ("*", "Aelder", "THE CHILDREN SAID GOODBYE",
     "The children came in to say goodbye to {A} and asked what children ask. Does it hurt. Where do you go. {A} "
     "answered every one gravely and closed {A_his} eyes after the last. {B} swears it was rehearsed. I hope so."),
    ("*", "Aelder", "THE WINTER BREAD",
     "On the last night {A} dictated the winter bread recipe to the cook and kept correcting the notes. \"Too much "
     "salt.\" The cook cried. {B} watched {A} die correcting things. Recipe's pinned over the oven, salt cut."),
    ("*", "Aelder", "{A} AND THE OLD DOG",
     "{A} and {A_his} old dog were the two slowest members of the camp, and they went within a day of each other. "
     "The dog first. {A} said \"Well, that's that,\" to the empty room. In the morning {B} found them side by side, "
     "the bed and the basket. We buried them together. Somebody had to say it was the right thing, so I did."),
    ("*", "Aelder", "{A}'S CHAIR",
     "{A} sat in the chair by the window for years, watching the yard. {A} is gone and the chair still faces the "
     "yard. {B} won't move it. The sparrows use it now. Somebody sit in it, please, or it'll start to feel like a "
     "grave."),
    ("*", "Aelder", "{A} TOLD IT ALL IN ORDER",
     "On the last night {A} told {B} the whole story in order, from {A_from} to this camp: the schools, the "
     "quarantine zone, the long walk, the children lost and the children kept. It lasted until the lamp guttered. "
     "{B} did not interrupt once. {B} says {B_he} {B_was} going to write it down but can't remember how it started, "
     "and I am afraid that's how these things go."),
]

POOLS["lone.lost"] = [
    ("*", "C Anokid", "NOBODY WAITED UP",
     "Nobody waited up for {A}, and that's the part I noticed first. The raiders got back from {map} at dusk, tired "
     "and loud, and it took until bowls were handed round before anyone said what was wrong with the count. {C} went "
     "to the bunk by the door, the one with {A_item} hung beside it, and sat on it a while so that somebody had. I "
     "sat down next to {C}."),
    ("*", "C Anokid", "{A}'S BOOTS",
     "{A}'s boots have stood by the door since the raid on {map}, and {C} keeps stepping round them. Nobody knew "
     "whose job it was to move them. {C} finally did on the fourth morning and found a folded note in the left one: "
     "a list of tools {A} borrowed and from whom. {C} took every one back and told each owner why. Nobody asked for "
     "a deposit. Good."),
    ("*", "C Anokid", "A NAME ON THE ROLL",
     "{C} read the roll after the raid on {map} and stopped at {A}'s name. Nobody saw {A} fall and nobody saw {A} "
     "leave. The roll is just ink on a rag, but {C} couldn't strike the line. It's stayed there for weeks and for "
     "weeks we've counted round it. Roll call is awkward now. We say it quietly. We shouldn't have to."),
    ("*", "C Anokid", "THE PACK BY THE GATE",
     "{A}'s pack is still by the gate where the scouts dropped it, strap broken, {A_item} sticking out of the flap. "
     "{C} looks at it every morning on the way to the pump. A week after {map}, a newcomer asked whose it was and "
     "{C} had to think a second before answering. That's the part {C} told me about. That second."),
    ("*", "C Anokid", "BEANS FOR AN EMPTY BUNK",
     "The cook set aside a portion for {A} three nights running. On the third night {C} ate it so it wouldn't spoil "
     "and apologised to the wall. The raid on {map} took {A}, and the beans had to go somewhere."),
    ("*", "C Anokid", "{A}'S LAUGH IN THE ORCHARD",
     "{C} still hears {A}'s laugh coming from the orchard some evenings, turns round, and finds only wind in the "
     "trees. {A} went out on the raid to {map} with {A_item} and never came back. {C} has decided the laugh is "
     "allowed to stay. I haven't heard it myself. I've stood out there at the same hour twice."),
    ("*", "C Anokid", "THE DOG WAITED",
     "The camp dog sat at the gate every dusk for days after the raid on {map}, watching the road for {A}. When the "
     "dog gave up, so did {C}, and wrote {A}'s name on the wall. I'd have waited longer."),
    ("*", "C Anokid", "THE STORY WITH NO END",
     "{A} had a long story about {A_from} that {A} told to anyone who'd sit still, and {A} went missing, or died, at "
     "{map} halfway through it. {C} heard the beginning. Now {C} tells it to the others with an ending {C} made up, "
     "and it's better than the original would have been. Probably. If {A} turns up and wants the real ending back, "
     "we'll give it."),
]

POOLS["lone.walkout"] = [
    ("*", "C Anokid", "A BUNK STRIPPED CLEAN",
     "{A} went in the night and took nothing. {C} found the bunk stripped to the boards and swept. None of us knew "
     "{A} well enough to say why. {C} stood in the doorway wondering what sort of person leaves a place so tidy, and "
     "said it was a kind of manners and a kind of despair. Both fit. I swept the floor round it twice."),
    ("*", "C Anokid", "THE GATE LEFT OPEN",
     "This morning the gate stood a hand's breadth open. {C} followed the prints down the road to the first bridge. "
     "They were {A}'s and they didn't turn back. {C} came home, told the watch to shut the gate, and then, on second "
     "thought, to leave a lamp burning by it. The lamp is still lit. We'll see how long the oil lasts."),
    ("*", "C Anokid", "THE LAST SHARE OF BREAD",
     "{A} left the whole share of bread untouched on the shelf with a scrap of rag on it, which is the signal for "
     "the next person: take it. {C} took it. Later {C} wished {C_he} had not, but at the time it seemed to be what "
     "{A} wanted. The camp is hungry, and {A} knew it. Anyone would have taken it. Nobody saw {A} go."),
    ("*", "C Anokid", "NOT A WORD TO ANYBODY",
     "{A} said goodbye to nobody. {C} worked it out afterwards from small things: {A_item} given away, a debt paid, "
     "the dog fed twice. Somebody who is leaving puts the house in order. {C} told no one and let us think {A} had "
     "gone foraging. I'm angry that {C} knew. I'm angrier that I didn't."),
    ("*", "C Anokid", "THE LONG WALK HOME",
     "People say {A} went back to {A_from}, a long way, and {C} chose to believe it. {C} marked the days on the "
     "wall, because it seemed rude not to. At a hundred days {C} took the marks down, and the wall was cleaner than "
     "it had been. I think a hundred days is either far too long or far too short."),
    ("*", "C Anokid", "A SONG ON THE ROAD",
     "{C} heard {A} humming on the road that night, walking away, and didn't call out. {C} isn't sure {C_he} {C_was} "
     "wrong to keep quiet. I think {C} was. I said so, and {C} didn't speak to me for a day."),
    ("*", "C Anokid", "{A} LEFT, AND SOMEONE SAT IN THE CHAIR",
     "{A} walked out a month ago and today a trader from the next valley sat down in {A}'s chair at the fire like it "
     "was any chair. Nobody told the trader whose it was. I almost did. Then I looked at {C}, who was watching the "
     "trader too, and {C} just looked tired, not angry. I think {C} expected to mind a lot more than {C_he} did, and "
     "that seems to be bothering {C_him} worse than the chair would have."),
    ("*", "C Anokid", "THE KNIFE ON THE TABLE",
     "{A} left a good knife on the table and {C} took it as a gift. Cutting bread yesterday was the first time {C} "
     "thought about the hand that last sharpened it. It's a fine knife, sharper than anything we own."),
]

POOLS["lone.attack"] = [
    ("*", "C Anokid", "SAYING THE NAMES",
     "After the {enemy} had gone, {C} walked the wall with a lamp and said the names of our dead, {A} among them. "
     "{A} had no one here to tell it to, so {C} said the name twice, once for {A} and once for whoever should have. "
     "The watch looked away and let {C} finish. I stood at the stairs counting names too, and lost count at nine."),
    ("*", "C Anokid", "A NOTCH IN THE GATEPOST",
     "{A} fell at the gate. {C} cut a notch in the post at the height of {A}'s head, since nobody else would. Asked "
     "what it was for, {C} said \"A friend,\" which was a stretch, and then \"A neighbour.\" The notch stays."),
    ("*", "C Anokid", "NOBODY CAME FOR {A}",
     "The {enemy} is gone and the dead are laid in a row, and every one of them has somebody bending over them "
     "except {A}. {C} stepped in. Closed the eyes, folded the hands, took {A_item} to keep, and sat with {A} all "
     "night. Not much of a vigil, but a vigil. I took the second half so {C} could sleep. {C} didn't."),
    ("*", "C Anokid", "{A} HELD THE GATE",
     "{A} was one of the quiet ones, ate at the end of the bench, and in the attack {A} stood at the gate and didn't "
     "run. {C} says {C_he} never said a hundred words to {A} in all the time {A} was here. Now {C} tells everyone "
     "who'll listen that {A} held the line. I've been wondering why it takes dying for us to say these things."),
    ("*", "C Anokid", "A BOWL FOR {A}",
     "We buried {A} behind the stables today with the rest of the dead from the attack. Nobody had family to leave a "
     "gift, so {C} put out a bowl of the evening stew, still hot. A dog drank it. {C} said that was fitting, {A} "
     "always liked dogs. I think so too. I'm glad it was the dog and not the rats."),
    ("*", "C Anokid", "A GAP IN THE LINE",
     "Yard drill had a gap where {A} used to stand and nobody closed it. A young one stepped in and {C} nearly said "
     "something, then didn't, because the line needs filling. I'd have said it, and I'd have been wrong."),
    ("*", "C Anokid", "THE HANDPRINT ON THE BARREL",
     "{A}'s handprint is still on the rim of the water barrel by the gate, dried brown, three fingers and a thumb. "
     "{C} could have wiped it off. A week on {C} hasn't, and drinks from the barrel on the other side every morning. "
     "I'm not going to wipe it either. Water's water, there's a second barrel."),
    ("*", "C Anokid", "THE BUGLE",
     "The only one who could play our bugle was {A}. After the {enemy} came, {C} took it up on the wall and tried "
     "one note. It was awful. It was also, no question, for {A}. Let {C} get better."),
]

POOLS["lone.bite"] = [
    ("*", "C Anokid", "A DEED DONE AT DAWN",
     "{A} was bitten at {map}. {C} saw it, and {C} was the one who did what had to be done, in the cold light behind "
     "the stable. It was a duty, not a friendship. Nobody will ask {C} about it and I won't either. {C} kept "
     "{A_item}, so that somebody would remember."),
    ("*", "C Anokid", "THE SLEEVE",
     "{C} saw {A}'s sleeve ride up when {A} reached for the bread, and the bite under it, a week old and black. {C} "
     "said nothing for an hour. Then {C} told the medic, quietly. {A} looked at {C} across the fire with something "
     "that wasn't anger. {C} says it was the worst hour of {C_his} life. Who wouldn't hold that back for an hour? "
     "Still, it was an hour."),
    ("*", "C Anokid", "A FEVER NOBODY WANTED TO NAME",
     "It was {C} who said the fever might be the other thing. {A} had only been here a few months and nobody wanted "
     "to ask to see the arm. In the end {A} rolled up the sleeve without being asked, calm as anything, and showed "
     "us the bite from {map}. I never saw anyone so ready. I wish I had been."),
    ("*", "C Anokid", "TO THE FIELD",
     "{C} took {A} out to the field behind the camp at dusk. We watched them go and heard one shot. {C} came back "
     "alone, washed at the pump a long time, and asked for food. We gave {C} the biggest bowl."),
    ("*", "C Anokid", "WHO {A} ASKED FOR",
     "{A} asked for {C} at the end, out of everybody in camp, because {C} was the one who'd kept {A}'s secret. {C} "
     "can't see why that counts as trust. It does. {C} did what was needed, kept {A_item}, and the secret went with "
     "it. I have no idea what it was and I've decided not to ask."),
    ("*", "C Anokid", "BITTEN TOO LATE",
     "Nobody saw the bite on {A}'s ankle until it had gone up the leg. {C} held the lamp while the medic looked. "
     "\"Tonight,\" the medic said. {C} sat outside the door, because somebody had to. {A} had only been here a few "
     "months and knew no one well. I sat with {C} for a while. We didn't talk."),
    ("*", "C Anokid", "THE DOGS KNEW",
     "The dogs have been uneasy around {A} since the raid at {map}. {C} told the handler and the handler shrugged. "
     "Two days later the dogs were proved right, and {C} had to see it through at the stable wall. I'm sorry for it. "
     "Next time a dog won't go near somebody, I'm going to listen."),
    ("*", "C Anokid", "A LETTER FOR NOBODY",
     "Before the end {A} wrote a letter on the back of a ration card, addressed to no one, and gave it to {C} to "
     "hold. {C} read it once and burned it. I asked what it said. {C} said nothing."),
]

POOLS["lone.ill"] = [
    ("*", "C Anokid", "THE SOUP",
     "{A} died of the winter fever with no one sitting by the bunk, so {C} did, an hour each evening, bringing soup "
     "nobody else had thought of. {A} said very little. At the end {A} said, \"Thank you for the soup.\" {C} said it "
     "was only soup. It wasn't, and everyone in the room knew it. Next time I'll bring the soup myself."),
    ("*", "C Anokid", "THE TUNE",
     "{C} didn't know {A} well and got to know {A} in the last week. {A} hummed a tune from {A_from} over and over, "
     "and {C} learned it by ear. At the end {C} hummed it back and {A} smiled, as if at an old friend. I heard it "
     "from the next bunk. I've been humming it since, badly."),
    ("*", "C Anokid", "BROTH FOR THREE DAYS",
     "The medic gave {A} three days. {C} brought broth every day. On the third night {C} sat late, and in the "
     "morning went to the cook and said the pot could be smaller now, and was ashamed of having said it. I told {C} "
     "it was only arithmetic. {C} hasn't spoken to me since."),
    ("*", "C Anokid", "{A} GAVE IT ALL AWAY",
     "In {A}'s last week {A} gave everything away: {A_item} to a kid, the boots to the cook, the blanket to {C}. {C} "
     "protested. {A} was firm. \"It's only wool,\" {A} said. {A} died with nothing round {A_him}, and {C} has been "
     "wrapped in that wool all winter. So I suppose it was only wool."),
    ("*", "C Anokid", "THE COUGH ON THE WALL",
     "{A} coughed every night all autumn, a long lonesome sound along the wall, and by October {C} had stopped "
     "hearing it. When it ended {C} was the only one who woke. I slept through it, same as everybody."),
    ("*", "C Anokid", "A STRANGER'S GRAVE",
     "Nobody knew {A} before the camp. {C} dug the grave square and deep with the shed spade, because a person "
     "should be buried properly no matter who they were. We stood round, uneasy. {C} said a few words about "
     "{A_from}, which was all {C} knew. It was more than most of us would have managed."),
    ("*", "C Anokid", "THE LAST DOSE",
     "There was one dose of medicine left in the box and two people sick, {A} and somebody else. The medic chose. "
     "{C} stood by, saw what it cost the medic, and didn't speak. {A} died in the morning. {C} carried the empty box "
     "out. I'm not writing down who got the dose. The medic had reasons and I've heard them."),
    ("*", "C Anokid", "THE WARM BUNK",
     "When {C} came to strip {A}'s bunk it was still warm. {C} stood a minute with a hand on the blanket. Nobody "
     "loved {A}, probably, and nobody hated {A}. The bunk went to a newcomer tonight. That's how it goes."),
]

POOLS["lone.starve"] = [
    ("*", "C Anokid", "A WEEK OF SKIPPED MEALS",
     "{A} skipped meals for a week and we all said it was pride. Then {A} fell at the pump and {C} knelt down and "
     "saw wrists like twigs. {C} got food from the cook, too late, and {A} turned {A_his} face to the wall and said "
     "it was fine. It was never fine. I said pride. I said it more than once."),
    ("*", "C Anokid", "WHERE THE SHARE WENT",
     "{C} finally worked out where {A}'s share had been going when the kid by the stove, round and rosy, took a "
     "second helping. {A} was asleep by then and didn't wake. {C} sat down with the child and said to remember who "
     "gave it. The child understood nothing and nodded. I wanted to be angry at {A}. I can't manage it."),
    ("*", "C Anokid", "CRUSTS",
     "In {A}'s pocket {C} found a dozen crusts, saved from every meal, dry as stone, none eaten. {C} gave them to "
     "the dogs and said so out loud, for {A}. That was right."),
    ("*", "C Anokid", "THE LAST MORNING AT THE WELL",
     "{A} insisted on drawing the water on the last morning, like any other day. {C} watched from the doorway, "
     "unable to help without insulting {A}. The bucket came up full. {A} set it down, sat beside it, and didn't get "
     "up again. I filled the barrels myself that day. The water was fine."),
    ("*", "C Anokid", "THE ONLY BONE",
     "The one bone in camp went in the pot for the children, and {A} gave up {A_his} bowl so they'd have the marrow. "
     "{C} said nothing. The kids grew a little. {A} didn't. I keep doing that sum."),
    ("*", "C Anokid", "{A} NEVER ASKED",
     "{A} would not ask for more, ever, so never got more, ever. {C} saw it for months and kept meaning to bring it "
     "up with the cook. This time {C} did the asking, out loud, in front of the whole mess. Too late for the soup. I "
     "was in that mess and I saw {A}'s face the day before. I've no excuse."),
    ("*", "C Anokid", "RINGS ON THE WATER",
     "{A} stared into the water barrel for an hour on the last evening, watching the rings from a dripping tap. {C} "
     "sat with {A_him}. Neither spoke. When the last ring faded {A} closed {A_his} eyes, and {C} sat on. I fixed "
     "that tap this morning. I should have fixed it weeks ago."),
    ("*", "C Anokid", "A CLEAN BOWL",
     "We found {A}'s bowl on the shelf this spring, clean, tipped to dry. {C} filled it with the first greens from "
     "the garden and set it on the grave. Two sparrows came. {C} was surprised that it helped. So was I. Nobody has "
     "said what we do with the bowl after."),
]

POOLS["gone.search"] += [
    ("*", "Anokid Bnokid", "THE ARROWS STOP AT THE FIFTH DOOR",
     "{B} found {A}'s old trick, chalk arrows on doorframes, and followed them from {site0} through four buildings "
     "and a cellar in {map0}. The fifth doorframe has no arrow, only a long scrape where the chalk was dragged "
     "sideways. {B} stood in that doorway for a good while holding a stub of chalk picked up off the stair. Either "
     "somebody rubbed it out or somebody grabbed {A} halfway through the mark. Tomorrow we do the fifth building "
     "properly. I don't want the whole party in a place somebody might be watching. Two of us go, quietly, and {B} "
     "is one of them whether I like it or not."),
]
POOLS["gone.found.enemy"] += [
    ("S", "love Anokid Bnokid", "THE PATCH THEY LEFT BEHIND",
     "{B} found {A} at {site0} with a WLF patch stitched to the chest through the skin, thread and all, and the "
     "marks on the cheeks scraped away. {B} cut the stitches out one at a time with the point of a knife, patiently, "
     "washed the wounds, and said the prayer for the faithful dead as many times as there were stitches. I'm told it "
     "took most of the night. {B} won't speak of the Wolves tonight and I don't think anyone should ask. The Elders "
     "will want to, and I mean to stand in the door."),
]
POOLS["bite.hidden"] += [
    ("*", "par Anokid", "{A} KEPT SMILING",
     "{A} has been smiling way too much for {nd}, a stiff, lopsided smile, and {B} put it down to nerves after "
     "{map0}. Then the right side of {A}'s face stopped moving with the left. {B} pulled the collar aside and found "
     "the bite from {site0} under the jaw, a purple bruise the size of a palm, hot as a coal."),
    ("*", "sib Anokid", "THE CUT BOOT",
     "{B} saw {A} slit the side of a boot with a knife in the night, to make room for a swollen foot, and said "
     "nothing because {B} was tired. By morning the bandage was black. The bite is from {site0} on {map0}, {nd} ago. "
     "{A} walked on it every day, in line, at the pump, on the wall. Honestly, I'm impressed, and I'm furious, and "
     "I'm still not sure which one is louder."),
]
POOLS["bite.end"] += [
    ("*", "par Anokid Bnokid", "THE QUILT ON THE STEP",
     "{A} asked for the quilt from home. {B} spread it over {A}'s knees on the back step and they sat in the late "
     "sun until the shaking started in {A}'s hands. \"Now,\" {A} said. {B} did it, and wrapped the quilt round {A} "
     "afterwards."),
]
