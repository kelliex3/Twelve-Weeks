"""Wave-4 clan lore text: deaths of hunger and of sickness in a starved camp."""
POOLS = {}

POOLS["fade.hungry"] = [
    # ---- any faction ----
    ("*", "", "A PINCH OF SUGAR",
     "The medic called it a common sickness, the kind a fed body throws off in three days. {A} had been living on "
     "broth and promises for a long time. {B} rubbed the last pinch of sugar along {A}'s gums with a fingertip, "
     "because there was nothing else to give. {A} died on the fourth night. The sugar tin is still open on the sill. "
     "Everyone is stepping around it."),
    ("*", "", "THE BELT",
     "{B} borrowed the cobbler's awl and punched a new hole in {A}'s belt, the third in a month. There was never a "
     "fourth. {A} was shaking too hard to notice. By morning the sickness had taken {A}. The belt lay across the "
     "blanket still done up to the last hole, a loop of leather around not very much. {B} won't unbuckle it. Fine, "
     "let {B} keep it."),
    ("*", "", "THE BOWL THAT WAS KEPT WARM",
     "{A} slept through the supper call so {B} took the bowl back to the bunk and set it on the stove lid under a "
     "cloth. Thin stuff, water with a few grains of rice. {B} warmed it again at midnight and again before dawn. By "
     "the time it got light {A} was past eating, and {B} drank it standing, because pouring it out seemed worse. "
     "Don't scold {B} for it. I won't."),
    ("*", "", "SIX BLANKETS",
     "{B} went door to door asking for blankets and the camp, which has nothing, gave six. They were all piled on "
     "{A} until the shape underneath was hard to find. The shaking didn't stop, because the cold was coming from the "
     "inside, where there was no fuel left to burn. {B} knew it by the second night and went on tucking in the "
     "corners anyway. I know some of those blankets were someone's only one. Nobody has asked for theirs back."),
    ("*", "", "FIVE CUPS OF PINE TEA",
     "{B} kept making pine tea hot and {A} kept sleeping through it, so there were five cups on the crate by the "
     "end, each with a green skin. {A} said once, eyes shut, that it smelled like Christmas."),
    ("*", "", "THE ACORN CAKE",
     "{B} had been saving a fist of acorn flour for a day that deserved it. Instead {B} stirred it up with snow "
     "water, flattened it on the stove plate and fed {A} a corner of the grey cake. {A} chewed for a long time, said "
     "it was better than it looked, and went to sleep. {A} died during the night. The rest of the cake dried out on "
     "the plate. I'm eating nothing tonight either."),
    ("*", "", "A HAND TOO LIGHT TO FEEL",
     "Near the end {A}'s hand in {B}'s was so light that {B} kept checking it was still there. {B} pressed a "
     "thumbnail till it went white and waited for the colour to come back. Each time it came back more slowly. The "
     "medic stood in the doorway with an empty satchel and no way to say so. {B} watched the nail until the colour "
     "stopped returning. I can't give any of them another day."),
    ("*", "", "A RAG IN THE SOUP",
     "{A} couldn't lift a spoon, so {B} soaked a clean rag in what we call soup and let {A} suck the corner. That "
     "was {A}'s last meal. {B} washed the rag at the pump and hung it on the nail over the bunk."),
    ("*", "", "\"THERE'S PLENTY\"",
     "\"Is there any of the...\" {A} said, and lost the end of it. \"Yes,\" said {B}, \"there's plenty.\" Both knew it was "
     "a lie. {A} smiled like it was a present. It was the last whole sentence {A} said."),
    ("*", "", "{A}'S BOOTS",
     "{A}'s boots stood by the bunk with the laces knotted because {A} kept saying tomorrow, tomorrow, I'll be up "
     "for the work party. After the burial {B} stuffed the toes with straw and put them on. They don't fit. {B} wore "
     "them the whole of that winter anyway, and we let {B_him}."),
    ("*", "", "THE SMELL OF LENTILS",
     "Through the wall came the smell of boiling, someone's hoarded handful of lentils, and {A} turned {A_his} head "
     "toward it. {B} didn't go and beg. {B} sat down and described the smell back to {A}, onion, bay leaf, a thread "
     "of smoke, until {A} was asleep, and kept on describing it to the dark. I was two bunks away and heard all of "
     "it."),
    ("*", "", "THE LAST MATCH",
     "{B} had one match left and one choice. The stove, for an hour of heat, or the candle stub for the prayer. {A} "
     "always wanted light on {A_his} face, so {B} lit the candle. {A} died with a small flame wobbling on the crate "
     "and the stove cold. {B} says this morning {B_he} still can't say it was wrong. I said it wasn't. It wasn't, "
     "but I'm the one who found {B} a spare box."),

    # ---- WLF ----
    ("W", "", "THE CLINIC UNDER THE EAST STANDS",
     "The clinic has a cabinet of empty brown bottles and a nurse who keeps shaking them anyway, in case one makes a "
     "tablet. {A} lay on a cot built from two benches. {B} stood in the mess line with {B_his} own card, then with "
     "{A}'s, and carried the second bowl down the dark ramp without spilling. {A} never woke to eat it. The bowl "
     "went to the next cot, and that was the right call, and I made it, so it's mine. We need medicine, and we need "
     "it before the next one."),
    ("W", "", "STRIKE THE NAME",
     "{B} brought {A}'s ration card to the QM, who has to strike the name from the list. The pen hung over the page. "
     "\"I can leave it a day,\" the QM said, which both of them knew was a kind way of saying nobody would eat that "
     "bowl. {B} said strike it. The line went through {A}'s name, clean as a fence rail. That's the army for you, "
     "and I mean it kindly."),
    ("W", "", "THE DOGS KNEW",
     "For weeks {A} sat at the end of the dog run in the evenings, and the handlers told me afterwards that {A} once "
     "pressed a single kibble into a palm, sniffed it and put it back, because they count every scoop. The dogs knew "
     "something was wrong. When {B} came down to tell them, the biggest laid its chin on {B_his} boot. We are "
     "cutting our own rations before the dogs'. Isaac won't like it, and Isaac isn't the one carrying {A} to the "
     "south ramp. Write it down in the QM's book."),
    ("W", "", "STATIC FROM JACKSON",
     "{B} sat in the radio shack three nights running asking Jackson for medicine and got static. Once a man's voice "
     "reading a number. One night nothing at all. On the third night the operator lifted the headset off {B}'s ears, "
     "gently. {A} had died an hour before, on the second level, and nobody liked to interrupt. I don't know if "
     "Jackson heard us. The operator's been told to keep the headset off {B}'s head from now on."),
    ("W", "", "{B} BROKE THE LOCK",
     "{B} broke the padlock on the shelf behind the greenhouse where the canned peaches are kept for the officers "
     "and came out with one tin inside {B_his} coat. The syrup went into {A} off a spoon, a thread at a time, and "
     "{A} said it tasted yellow. {B} got a month of latrine duty for it, and, for the record, I'm the one who gave "
     "it. Worth every shovel."),
    ("W", "", "ISAAC ON THE LOUDSPEAKER",
     "Isaac's voice came over the speakers this evening saying the convoys are coming, the stadium will hold, stand "
     "firm. {A} had been listening with eyes shut. \"Turn it down,\" {A} said, quite reasonably. {B} reached up and "
     "pulled the plug from the wall. So the room was quiet when {A} died. If Isaac hears about the plug, I'll say it "
     "was me."),
    ("W", "", "NAMES ON THE LOCKER ROOM WALL",
     "We put {A} on a cot in the old locker room, under the steel hooks where the players' names are still "
     "stenciled. To pass the hours {B} read the names out and {A} laughed at the long ones. The last name before "
     "dawn was one nobody remembered. {B} finished reading it and the cot was quiet. {A} starved. There, I've "
     "written it plainly. We all knew the QM was short and still said nothing, because no one wanted to be the "
     "person who made it real. I'm that person now. Rations are cut, officers first, starting tonight, and anyone "
     "who has a problem can come and say it to my face."),
    ("W", "", "THE MESS LINE, ONE SHORT",
     "The mess line was one short this morning, {A}'s place bare, and the cook, who has counted bowls for months, "
     "looked at the gap before anyone spoke. {B} walked up with an empty tin anyway. The cook filled it halfway and "
     "didn't ask whose. {B} carried it to the bunk and left it by the pillow where it went cold. If anyone's got a "
     "complaint about a half-bowl wasted, bring it to me."),
    ("W", "", "{A}'S NAME ON THE BOARD",
     "{A}'s name stayed on the patrol board for two days, chalk on slate, because nobody on the night shift wanted "
     "to be the one to wipe it. In the end {B} did it, standing on a crate, with the heel of a hand. The chalk is in "
     "the creases and doesn't come off at the pump. By supper everybody knew without being told. I should have done "
     "it myself. I'm the one who writes the board."),
    ("W", "", "THE STRIPE",
     "{B} cut the rank stripe off {A}'s sleeve with a razor to give back to the QM. It took all evening. {B} kept "
     "the sleeve because it's warm. Don't tell the QM."),
    ("W", "", "DIGGING FOR {A}",
     "The ground below the south ramp is frozen, so {B} started alone with a trowel for {A}, and the camp came out "
     "one by one with whatever they had, a bayonet, a mess tin, a boot heel. The grave is shallow and exact. Nobody "
     "had breath for words. The dogs lay down in a line along the fence while we filled it in. We should have "
     "thought to dig before the freeze. We always think of it after."),
    ("W", "", "THE FORAGERS CAME BACK EMPTY",
     "{B} was at the clinic door when the foragers came in with flat packs and their faces turned away, and "
     "understood before they spoke. \"There was a deer,\" the youngest said. \"We lost it at the river.\" {A} died an "
     "hour before the deer would have mattered. I put the patrol on a double ration of silence tonight. Nobody is to "
     "say anything to the youngest forager. It was not the kid's fault."),
    ("W", "", "SIX BISCUITS",
     "The radio operators kept one sealed tin of biscuits under the desk for emergencies and argued all week about "
     "what counted. The morning {A} stopped eating, the operator broke the seal without a word and brought six "
     "biscuits down to the clinic in a cap. {A} turned one over and over in {A_his} fingers, too weak to bite, and "
     "held it to the end. {B} ate the rest in the corridor and cried at the taste of butter. Nobody is to say a word "
     "to the operator about that tin. Nobody."),
    ("W", "", "BRICKS ON THE ENGINE BLOCK",
     "{B} heated a brick on the engine block of the one truck still allowed fuel, wrapped it in a sock and ran it "
     "down the ramp every hour for {A}'s feet. By the second day the driver stopped asking and just had one waiting "
     "on the hood. {A} died with warm feet. This morning the driver put out a brick anyway, out of habit, and I let "
     "it be. The fuel was ours to spend and I'd spend it again."),

    # ---- Seraphites ----
    ("S", "", "THE BOATS CAME IN EMPTY",
     "The fishing boats came in at dusk with the nets folded dry and the whole pier saw it before the ropes were "
     "tied. {B} was on the stairs from the sick house when the whistle passed the news along, one long note and "
     "nothing after. When {B} went back up, {A} had gone. An Elder sat by the bed with both hands around {A_hers}. "
     "We will fast tomorrow, all of us, so the children can eat. It is the least we can do."),
    ("S", "", "{A}'S BOWL AT THE LONG TABLE",
     "{B} put out {A}'s bowl in its usual place at the long table tonight, and nobody said not to. Broth, with a "
     "curl of kelp in it and a few shreds of crab. The Elders let it stand until the meal was done and then the "
     "youngest cleared it, with both hands, as if it were alive. We buried {A} this morning. We are short of food, "
     "and I am ashamed that I counted the crab."),
    ("S", "", "KELP BROTH AND A WHISTLE",
     "{B} boiled kelp for a day and a night, since the Elders say the sea will feed the faithful, and strained the "
     "green water into a cup. {A} drank half and whistled the small two-note call that means thank you, which was "
     "all that was left of a speech. {B} whistled back. Nothing answered. I wouldn't say it to them."),
    ("S", "", "\"A CRAB CLAW\"",
     "An Elder came to the bed and told {A} what the Prophet taught about sharing, and the sea that gives and takes "
     "back. {A} listened politely and then asked for a crab claw to suck on, like a child. There were none. {B} sat "
     "there in the quiet after the Elder left, not sure whether to laugh. I told {B_him} to laugh. {A} would have."),
    ("S", "", "THE SCAR ON A THIN FACE",
     "{B} traced the old scar on {A}'s cheek with a fingertip, the one cut at the commitment. It stood up now like a "
     "ridge in a field with the face sunk under it. {A} let {B} do it. The healer had said it would be soon. It was "
     "soon, and the scar was the last thing in that face that still looked strong. I sat with them a while. It felt "
     "like I shouldn't."),
    ("S", "", "{A} WENT TO THE EARTH",
     "The Elders meant to give {A} to the sea, but the boats are too light to row past the breakers and the faithful "
     "too weak to haul them. So the earth took {A}, on the slope above the village, in a bed of cut ferns. {B} dug "
     "it with a hammer head for a trowel. The prayer was short because breath was short. Her Light will understand. "
     "I believe that, and I am saying it twice to be sure."),
    ("S", "", "THE HEALER'S JARS",
     "The healer sat with {A} all through the dark, taking the dried jars down off the shelf one after another, "
     "every one empty, and putting each back with great care. By dawn every jar had been turned. {B} saw that it was "
     "a courtesy: even failing, the healer was giving {A} the hours. {A} went with the first gull. I am thankful for "
     "the healer. We will ask the boats to look for herbs on the north rocks."),
    ("S", "", "ONE EGG",
     "{B} climbed the north cliff for gull eggs in the wind with a rope round the waist and a basket on the back, "
     "and fell short of the nests twice. The one egg that came down was cracked. {B} held it to {A}'s lips and the "
     "yolk went in. {A} swallowed and said it was salty, and said nothing more. I'll say this to {B}: it was "
     "foolish, and you did it for the right reason, and please do not do it again."),
    ("S", "", "FISH OIL LAMP",
     "The lamp by {A}'s bed burns fish oil and the smell filled the room, which in any other week would have made us "
     "all hungry. {A} turned toward it and breathed in. {B} thought, that is not light, that is dinner, and wanted "
     "to laugh and couldn't. When the oil ran out the room went dark and so did {A}. We will ask the boats for more "
     "fish. Not for the lamp."),
    ("S", "", "{B} WAS SERVED FIRST",
     "The Elder carried the pot to the head of the table tonight, lifted the lid and served the children first, then "
     "the old, then {B}, who has lost {A}, ahead of everybody else. {B} held the bowl in both hands and couldn't "
     "lift it. The Elder waited, and the room waited, and at last {B} ate. It is a good custom and I am glad I live "
     "somewhere that keeps it."),
    ("S", "", "{A}'S BOW",
     "{A}'s bow has hung on the longhouse peg with the string slack for a month, since {A} couldn't draw it, and {A} "
     "still went hunting. {A} pretended, the whole way up the hill. {B} took it down today and the string was "
     "stretched out like something tired. {B} tied a new one by lamplight and hung it back on the peg. Let it stay "
     "there. Someone will draw it again."),
    ("S", "", "ONE LONG, ONE SHORT",
     "The whistle hangs on a nail at the sick house door. {A} blew it every night, one long and one short, which "
     "means water, and {B} came every time. Last night it sounded once, very faint, and {B} ran. Too late by a "
     "breath. It stays on the nail."),
    ("S", "", "SALT ON THE SOUP",
     "We have salt and nothing to put it on, so {B} salted a soup of boiled bones until it stung the tongue. {A} "
     "sipped it and said the sea was in it. It was an old sailors' joke from before the Prophet. {A} laughed, the "
     "laugh turned into coughing, and {B} held {A_his} head until it eased. It didn't come again. I wanted to write "
     "down the joke so we'd have it."),
    ("S", "", "THE OLD WOMEN KEPT WATCH",
     "{A} died overnight. The old women came to sit with {B} and {A} without being asked, and their needles clicked "
     "with no wool on them, the habit of hands. They hummed a verse of one of the Prophet's tunes and then the same "
     "verse again. {A} slept through it. At dawn the needles stopped, one pair at a time, and {B} knew. The hunger "
     "took {A}. We must ask the Elders to open the stores. Everything, not only the tithe."),
]

POOLS["fade.starve"] = [
    # ---- any faction ----
    ("*", "Anokid", "THE SNARE LINE",
     "{A} ran the snare line every dawn and brought back rabbits, skinned them at the trough and handed them to the "
     "cook, and never once sat down to the stew. {B} noticed that the pelts piled up in {A}'s corner and the meat "
     "never did. After the burial {B} found a pair of mittens stitched from the soft ones, folded on the pillow. I'm "
     "wearing nothing of {A}'s. {B} can have the lot."),
    ("*", "Anokid", "A WATCH FOR THREE EGGS",
     "{A} swapped the wristwatch to a passing trader for three eggs and boiled every one for {B}. Later {B} asked "
     "what time it was, out of habit, and {A} held up a bare wrist. \"Late enough.\" They kept that joke going for "
     "weeks. It stopped being funny when {A}'s wrist got too thin to hold a watch anyway. Three eggs! I'd have held "
     "out for a chicken."),
    ("*", "Anokid", "THE DRY SPOON",
     "{A} asked for every shift at the stove, since the cook gets a taste. {B} thought nothing of it until tonight, "
     "when {B} looked properly at the tasting spoon. Bone dry. It's been dry for a month. {A} stood in the steam "
     "stirring, all kindness, and didn't turn round when {B} said {A_his} name. The stove roster was mine. I'm "
     "sorry."),
    ("*", "Anokid", "RECIPES ON TIN LABELS",
     "{A} wrote recipes on the backs of old tin labels with a stub of pencil, for {B}, for when things got better. "
     "Stew with dumplings. A way with dried apples. Bread with no yeast. {B} read them aloud at night and {A} "
     "corrected the pinches. After the funeral {B} made the stew the first day there was meat, burned it, and ate it "
     "anyway. I had a spoonful."),
    ("*", "Anokid", "THE FAR END OF THE BENCH",
     "{A} always took the far end of the bench so the seconds, when there were seconds, went the other way. {B} "
     "watched the pot stop short of {A} week after week and said nothing, because {A} had a way of raising one "
     "eyebrow. {A} isn't raising it now. Nobody has moved the bench, and newcomers sit at the other end, and I "
     "haven't told them why."),
    ("*", "Anokid", "A BOOK FOR TURNIPS",
     "{A} owned one book, a paperback with the cover gone and the pages swollen from damp, and knew most of it by "
     "heart. One morning it was gone and a sack of turnips stood in its place beside the bunk. {B} ate the turnips. "
     "{A} told the story of the book from memory all that winter, chapter by chapter, getting slower. I'd give a lot "
     "to know how it ends. {A} never got that far, and nobody else here has read it. If whoever bought the book is "
     "reading this, give it back. We'll pay for it in turnips."),
    ("*", "Anokid", "THE CAT AT THE BACK DOOR",
     "Every evening {A} carried a scrap to the back door for the stray cat that lives in the woodpile. {B} teased "
     "{A} for it, since that cat looks better fed than anyone in camp. The scrap was always the better part of {A}'s "
     "bowl. We buried {A} this week and the cat is still waiting at the door. {B} goes out every night and stands "
     "there with it. I've put a heel of bread out too, and I'm not telling anyone. The woodpile is going down fast "
     "anyway, but I haven't had the heart to touch that corner."),
    ("*", "Anokid", "THE TIN OF PEACHES",
     "A tin with no label turned up on the shelf. {A} shook it, announced peaches, and said it again at every meal "
     "after, holding the tin up to the lamp. It was beans. {B} knew by the second week and ate the beans anyway, and "
     "{A} drank the juice and called it the sweetest peach juice in the whole city. I laughed at the time. {A} is "
     "gone now, and I'd give a lot for one tin of real peaches to put on the grave. Beans, peaches, who cares. I "
     "miss being lied to that well."),
    ("*", "Anokid", "THE HAND MILL",
     "{A} ground acorns on the hand mill all week, in the corner where the draught is worst, and the flour went into "
     "every bowl but {A}'s. When {A}'s arm began to shake, {B} took the crank. {A} stood behind and counted the "
     "turns out loud and stopped at forty. {B} turned until dawn. We need a second mill. We also need somebody who "
     "tells us when a person is working themselves to death, because I didn't."),
    ("*", "Anokid", "THE TOOTH IN THE BREAD",
     "{A} bit into the heel of a loaf one evening and left a tooth in it. {A} held it up and laughed a small bright "
     "laugh and said it was a very hard loaf. {B} didn't laugh. The teeth went one at a time over the next month, "
     "all of them into bread {A} was told to eat, and then the bread went uneaten. Eat the bread, all of you. It's "
     "not a suggestion."),

    # ---- WLF ----
    ("W", "Anokid", "A CARD WITH NO HOLES",
     "The cook punches a hole in your ration card for every meal. When {B} went through {A}'s coat for the "
     "pocketknife {B} found the card nearly clean, a few holes at the top and then just paper. {A} had been showing "
     "the card at the line and carrying the bowl away to somebody else, and none of us noticed, and we should have. "
     "{B} stood at the cook's counter and punched out the whole card, hole by hole, one for every meal missed. The "
     "cook let {B}. Cards get checked against bodies from now on."),
    ("W", "Anokid", "THE HOUND'S COAT",
     "We buried {A} this morning. For a month {A} fed the old hound at the end of the dog run out of {A_his} own "
     "bowl, because the handlers' rations were cut and the hound was no use any more. The hound's coat shone. {B} "
     "saw the two of them side by side at the graveside, the dog sleek and {A} wrapped in a blanket that was too "
     "big, and the hound lay at the foot of the grave and wouldn't be called. Somebody signed the order that cut "
     "handler rations. Whoever it was, they should come and look at that hound."),
    ("W", "Anokid", "THE LAST TOMATO",
     "{A} asked for the greenhouse detail because it's warm. {A} picked only what the sick could be given, left the "
     "best fruit on the vine for them, and ate none, in case it counted as theft. The last tomato was still on the "
     "stalk when {A} died, ripe to bursting. {B} took it to the clinic cupped in both hands. It isn't theft, and "
     "somebody should have told {A} so before the winter did. That's the QM's job as much as anyone's."),
    ("W", "Anokid", "ISAAC CAME TO THE BUNKS",
     "Isaac came down to the bunks this morning, which he never does. He stood at the foot of {A}'s bed with his cap "
     "in both hands and said, \"I would have fed you if I could.\" {A} was already gone. {B} had never seen him "
     "without the cap. Nobody is talking about it, and the QM asked me if it was true, so I'm putting it here: it's "
     "true. He's not the cold man people say he is."),
    ("W", "Anokid", "THE BOWL BEHIND THE POT",
     "The cook kept a bowl hidden behind the big pot every night for {A}, because {A} would never take one in the "
     "open, and {A} carried it out under a coat each evening to somebody down in the tunnels. {B} followed once and "
     "saw whose it was, and hasn't told me. The cook went on filling the hidden bowl for a week after {A} died, then "
     "put the ladle down and sat on an upturned bucket. Somebody should find out who is down there and who is "
     "feeding them now. From now on every bowl in the kitchen has a name on it, so we can see where each one goes."),
    ("W", "Anokid", "WEIGHING DAY",
     "Weighing day at the clinic. {B} stood by and watched the needle lift a little less every week when {A} stepped "
     "up, while {A} made a game of it, balancing on one toe as if that would help. The medic wrote the figure down "
     "and folded the page so {A} couldn't read it. This week the needle hardly moved. {A} stepped off and bowed. I "
     "asked the medic for the numbers and I'm sorry I did."),
    ("W", "Anokid", "THE SCOPE FOR A LOAF",
     "{A} traded the scope off the rifle to a trader in the tunnels for a loaf of dark bread and gave the loaf to "
     "{B}, who tore it in half and tried to give half back. {A} stood the bare rifle in the corner and said iron "
     "sights were good enough for anyone. {B} has cleaned that rifle for years and never put a scope on it. For the "
     "record, the trader got the better deal."),
    ("W", "Anokid", "THE DIGGING DETAIL",
     "{A} is dead, and everybody knows what of. Hard work earns an extra bowl, so {A} signed up for every digging "
     "detail we had, the latrine trenches, the long pit behind the south lot, and took the bowl to {B} every time, "
     "still warm. {B} ate it and never asked. Nobody asked how the arms kept swinging. {A} fell asleep at the bottom "
     "of a trench one noon and the others left {A} be all afternoon, waiting for the sleep to end. After this I'll "
     "pick the diggers myself, and nobody on short rations."),
    ("W", "Anokid", "SUN FOR FREE",
     "{A} climbed to the top bleachers every noon to sit in the sun. The sun costs nothing, the stove costs wood. "
     "{B} went along once and it's true: you can see the whole harbour from up there, flat and silver, and the sun "
     "sits on your back like a hand. {A} told {B} to come again tomorrow. It was the last place {A} was warm. I've "
     "left a note on the QM's board about wood and I'm not expecting an answer."),
    ("W", "Anokid", "A DIRECT ORDER",
     "The captain ordered {A} to eat before the scouts went out, in front of everybody, and {A} saluted and ate "
     "every scrap, fast, standing straight. Then {A} went round the back of the mess and was sick against the wall, "
     "because the body had forgotten how. {B} held {A}'s shoulders."),

    # ---- Seraphites ----
    ("S", "Anokid", "A FEAST OF FISH HEADS",
     "{A} has been taking the heads and bones from the village fish, the parts people call no good, and eating them "
     "by the fire as if they were a treat. {B} thinks it's an act and so do I. {A} wants us to believe {A_he} {A_is} "
     "content, so we let {A} have it. That was a mistake. By the first frost the heads were all the appetite {A} had "
     "left, and then none. Her Light forgive us, we all watched and let it be."),
    ("S", "Anokid", "THE CRAB TRAPS",
     "{A} tended the crab traps at low tide, hauling them up with bare hands in the cold, and every crab went in the "
     "village pot. {B} waded out this morning and pulled {A}'s hands out of the water. White to the wrist and stiff "
     "as the claws. {A} flexed them in {B}'s grip and said they'd warm up on the walk back. We're meant to look "
     "after each other, the Elders say it every day, and I was looking at the crabs. I've asked the Elders for wool "
     "gloves for the trap crew. They said they would pray on it. I'd prefer wool."),
    ("S", "Anokid", "THE BROKEN LOAF",
     "The Prophet taught that bread is blessed when it is broken, and {A} took that to heart. {A} broke every loaf "
     "into so many pieces that each was a mouthful and {A_his} own was a crumb. {B} argued with {A}, and {A} only "
     "smiled and broke the next one finer. At the burial the Elders broke a loaf over the grave, as is right, and "
     "{B} couldn't take a piece. I took mine and it stuck in my throat. I think the teaching is about sharing, not "
     "about vanishing. Next loaf I cut myself, and I'll see everyone gets a proper piece."),
    ("S", "Anokid", "KELP ON THE LINES",
     "{A} hung kelp on the drying lines in the wind for the sick house, long green ribbons that stiffened with salt "
     "and cracked when you bent them. {A} ate none, saying the sea would provide, and it did, for everyone else. We "
     "buried {A} in the first week of spring. {B} took down the last ribbon and it fell apart in {B_his} fingers. "
     "Her Light, forgive us for letting {A} give it all away."),
    ("S", "Anokid", "THE HAMMER STOPPED",
     "The hammer stopped on the beach this afternoon. {A} had been knocking new rails onto the fish racks all day, "
     "skipping the noon meal, and the village had learned to set its work by the sound. {B} heard it from the boats, "
     "and then didn't. {B} ran down the sand and found the hammer lying in the shavings, the handle still warm. I "
     "heard it stop too. I thought {A} had gone to eat."),
    ("S", "Anokid", "WATER FOR THE SEA BEET",
     "{A} planted sea beet up on the bluff in the thin soil and watered the seedlings every morning from {A_his} own "
     "drinking cup, a mouthful at a time, because the cistern is kept for the sick. {B} found out when the beet came "
     "up green and {A} couldn't bear to look at it. Nobody in the village will pull a leaf. The Elders will say when "
     "we eat it, and whoever eats the first one should say {A}'s name."),
    ("S", "Anokid", "THE LOUD HYMNS",
     "{A} led the singing at the long table again, so loudly that nobody noticed the bowl in front of {A} had gone "
     "untouched. {B} noticed that the singing was too loud. Through the winter the hymns got louder and rounder, and "
     "this evening somebody else had to start them. {B} sang the first line and couldn't finish it, so we finished "
     "it for {B}. The Elders say Her Light doesn't ask us to starve for each other. Then why does it keep happening? "
     "Tomorrow I'm sitting next to {B} at the long table, and I'll start the first line myself."),
    ("S", "Anokid", "THE ELDER ASKED THREE TIMES",
     "An Elder asked {A} at the table tonight whether {A_he} had eaten, and {A} smiled and said yes. Twice. The "
     "third time the Elder put the bowl in {A}'s hands and stood there until the spoon went up. Three mouthfuls, and "
     "{A}'s body threw them back, it has been empty too long. {B} carried {A} out. The Elder wept in front of the "
     "whole table, which I have never seen. We should have pushed sooner, all of us. From tomorrow the cooks watch "
     "every bowl go in and every bowl come out, and I've told the Elders so."),
    ("S", "Anokid", "THE UNRAVELLED SWEATER",
     "{A} unpicked {A_his} own sweater, row by row, to knit mittens for the cliff watch. The sweater went down to a "
     "vest and then to nothing, and {A} went about in a blanket telling anyone who asked it was the fashion. {B} "
     "wore the mittens on watch all winter and still can't decide whether to be grateful or angry. I know which I "
     "am. Angry, and ashamed of it, because the mittens are warm."),
    ("S", "Anokid", "THE OAR IN ITS LOCK",
     "{A} pulled an oar every dawn long after {A_his} arms could manage it, and the crew rowed a little harder on "
     "that side without saying so. This morning {A} wasn't at the pier. We rowed on one side all day, badly."),
]

POOLS["lone.starve"] = [
    # ---- any faction ----
    ("*", "C Anokid", "THE CLEAN PLACE",
     "There's a dent in the bench where {A} sat, and a clean place on the table in front of it. {C} noticed the "
     "clean place the morning after, because every other place has crumbs and {A}'s never had any, not once in all "
     "those weeks. Nobody was watching what wasn't there. {C} wiped it with a sleeve and then stopped. Neither of us "
     "has wiped it since."),
    ("*", "C Anokid", "A COAT TOO BIG",
     "When {C} took {A}'s coat off the nail to give to the next cold person, the sleeves came to the knuckles and "
     "the belt had been pulled round twice. It fitted once. {C} couldn't remember when it stopped, which is the "
     "worst of it, because the whole camp walked past it every day. Nobody said anything. I didn't. Everyone's coat "
     "is looser than it was."),
    ("*", "C Anokid", "THE TIN OF PEARS",
     "{A} knew where the last tin of pears was kept and never touched it, saving it for a bad day. {C} found it in "
     "the cupboard this morning, sealed, the label gone soft. The bad day came and went. {C} opened it at the long "
     "table and cut every slice thin so the whole mess got one. Nobody ate quickly. I wanted to bolt mine. I didn't."),
    ("*", "C Anokid", "WHO PASSED THE PLATE",
     "A week of the camp talking about {A} as a lesson, the one who gave too much and so on. {C} ended it at supper "
     "by asking out loud who last passed {A} a plate, and how long {A} sat there with nothing to pass on. The spoons "
     "stopped. Nobody could answer. The talk didn't start again. Good. I should have been the one to say it."),

    # ---- WLF ----
    ("W", "C Anokid", "THE MESS SERGEANT STOOD UP",
     "The mess sergeant came out from behind the counter, which never happens, and stood in front of {A}'s empty "
     "place with the ladle at order arms like a rifle. Nobody laughed. {C} understood it as an apology to a bench, "
     "and took off the cap to the ladle. I took mine off too. Quietly. Nobody saw."),
    ("W", "C Anokid", "THE YOUNG DOG WOULD NOT EAT",
     "The young dog that used to trail {A} refused its bowl for two days. {C} had been angry about the waste and "
     "finally went and sat on the floor beside it. Handlers say dogs know. {C} didn't answer. On the third day the "
     "dog took a mouthful from {C}'s hand. Don't tell the handlers I let {C} feed it from the kennel stock."),
    ("W", "C Anokid", "THE RATION CARD",
     "{A}'s ration card went to the next recruit off the transport, and the recruit wouldn't take it, staring at the "
     "clean paper like a coat off a body. {C} made the recruit take it. \"That's what it's for,\" {C} said. The "
     "recruit used it, then cried in the line. Fair enough. I've done worse."),
    ("W", "C Anokid", "CUPS IN THE LOCKER",
     "Went through {A}'s locker today. A spoon, and a dozen or more tin cups, rinsed and stacked, the empties {A} "
     "kept from every distribution. The kids in the east tunnels have been drinking from tins that were too big for "
     "them, and lately from tins that fit. Now we know why. {C} took the rest of the stack down to them."),

    # ---- Seraphites ----
    ("S", "C Anokid", "THE OAR",
     "The oar in {A}'s place on the boat stayed where it was for days. Nobody liked to be the one to take it up. "
     "This morning {C} did, when the boat wouldn't move on four oars. The grip is worn into two pale hollows and {C} "
     "fitted both hands into them. We made the catch. The boat rows even again."),
    ("S", "C Anokid", "THE ANSWER THAT DID NOT COME",
     "At table the grace whistle goes round and each of the faithful answers in turn. {A}'s answer, soft and a "
     "little flat, always came third. This evening it didn't. The whistle waited. {C} whistled it in {A}'s place, "
     "and the whole table turned, and the Elder nodded and let the next one start. That was right. Her Light heard "
     "it."),
    ("S", "C Anokid", "A WEEK LATE FOR THE SERMON",
     "The Elder preached today that sharing doesn't mean giving everything, and said it plainly, looking at the "
     "faces of the village. {C} sat at the back and thought it a week too late for {A}. Maybe a day. Maybe an hour. "
     "It was the truest thing said in that hall all winter and it was said to nobody. I'm angry, and I think I'm "
     "allowed."),
    ("S", "C Anokid", "THE NET NEEDLE",
     "The net needle was still in the half-mended seine on the drying frame, wound with tarred twine, the knot "
     "unfinished. {C} sat down at the frame at dusk and finished the row as {A} would have, and the next, and the "
     "next. By dark the net was whole. It went out with the boats at dawn and came back full for once. I'm not "
     "saying that means anything. I'm saying we'll use the net. The old net-mender watched from the bench and said "
     "nothing, which from that one is a speech."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "I ATE, IN THE ASH",
     "{A} wrote I ATE in the ash on the hearthstone with one finger, big uneven letters, so {B} would see it coming "
     "in from work. {B} saw it. {B} rubbed it out with a sleeve before anyone else could read it, then sat on the "
     "hearth with both hands in the ash and wrote nothing. I got there before {B} did, so I know what it said, and "
     "I'll keep that to myself."),
    ("*", "Akid chi", "THE PEBBLE SWEET",
     "{A} kept a smooth pebble in one cheek these last weeks and called it a sweet. {B} pretended to be jealous and "
     "asked for a lick, and {A} let {B} hold it a moment, very serious. It was in {A}'s hand at the end, rubbed "
     "shiny. {B} has it now."),
    ("*", "Akid kin", "THE LULLABY SENT BACK",
     "On the last night {A} sang {B}'s lullaby back to {B}, thin and off the note, with the words wrong in two "
     "places. {B} never corrected them and still sings it that way. I've caught myself humming it wrong too."),
    ("*", "Akid sib", "A BELT BUCKLED TWICE",
     "{A} wore {B}'s old belt, buckled twice round the middle and tied off with a bootlace, and was very proud of "
     "the extra length. Sailor's rope, {A} called it. {B} let {A} have it and let {A} tell the whole camp. After the "
     "burial {B} found the bootlace in the dust, still in its small neat loop, and tied it round {B_his} own wrist. "
     "I saw. I looked away so it could stay private."),
    ("W", "Akid kin", "THE THICK END OF THE POT",
     "The cook ladled {A}'s bowl from the very bottom of the pot, where it's thickest, every day, and winked over "
     "the counter as if it were a secret between them. The bowl was never quite full. {B} carried it to the bunk, "
     "and {A} ate a few spoonfuls for the cook's sake and pushed it away, smiling, to be polite. The cook says it "
     "was never about the food. I believe that."),
    ("W", "Akid chi", "A PUP ON THE BLANKET",
     "The handlers let a new pup sleep on {A}'s blanket in the last weeks because the stadium is cold and the little "
     "body gives off heat. {A} fed it a crumb at a time from a pocket that was always empty, and the pup licked the "
     "pocket anyway. {B} lay awake listening to the two of them breathe. By morning there was one breath. The pup is "
     "with the kennel crew now and I've told them it stays warm, whatever it takes. The kennel crew asked if the pup "
     "should keep sleeping there. I said let it. It knows the smell."),
    ("W", "Akid sib", "A CARD WITH GOLD STARS",
     "The quartermaster pencilled a small star on {A}'s ration card every day because {A} liked stars, and by the "
     "end the card was a field of them. {A} showed them to everyone in the mess line. {B} keeps the card in a coat "
     "pocket now and the stars are rubbing grey against the lining. The QM asked me whether to go on drawing them "
     "for the next kid. Yes."),
    ("S", "Akid kin", "SEA GLASS FOR A FISH",
     "{A} gathered sea glass and took it to the pier to trade for a fish, the way grown people do. The fishers kept "
     "straight faces and handed over a herring, and {A} carried it to {B} in both hands like a king. I told the "
     "fishers they did right."),
    ("S", "Akid chi", "THE ANEMONES ARE EATING WELL",
     "{A} knelt over the tide pool at every low tide to watch the anemones open, and kept saying they were eating "
     "well. {B} knelt beside {A} and agreed that they were. \"Tomorrow we'll be fat too,\" {A} said, in the voice you "
     "use for prayer. {B} stayed on the rocks until the tide came in over the pool. I went and fetched {B} home. We "
     "don't leave a person to the sea."),
    ("S", "Akid sib", "A WHISTLE EVERY HOUR",
     "In the last days {A} whistled every hour from the bunk, the small call that means I am here, and {B} whistled "
     "back from wherever the work was, at the nets, at the rack, in the yard, so {A} would never have to wonder. {B} "
     "kept answering past the hour it was needed. This morning I heard {B} at the racks whistling to an empty room, "
     "and I let {B} go on until {B_he} {B_was} done."),
]
