"""Wave-2 clan lore text: owe (B saved A's life) and raid.first (first raid on a map)."""
POOLS = {}

POOLS["owe"] = [
    # ------------------------------------------------------------ "*" with a relation
    ("*", "sib", "{B} CAUGHT {A} ON THE LADDER",
     "The ladder at the back of {site} pulled off the wall with {A} halfway down it. {B} was underneath before the "
     "first bolt hit the floor and took all of {A}'s weight on {B_his} shoulders. Walking home {B} said a {B_rel} "
     "was supposed to be a softer landing than that. {A} carried both packs the whole way and wouldn't give one "
     "back, and I'm not going to argue with {A} about it."),
    ("*", "sib", "WHO TOOK THE WINDOW BUNK",
     "{A} always slept by the window and always said it was for the air. The night after {site}, {B} found the "
     "window bunk made up with a clean blanket and {A} very busy with a boot across the room. It was never "
     "mentioned. By morning {A} was on the bunk by the wall, snoring, and the window belonged to {B}."),
    ("*", "sib", "THE PIPE AND THE TEMPER",
     "A Runner had {A} by the collar in the stairwell at {site} and {B} didn't stop to aim. {B} swung a pipe "
     "two-handed, from low, like a kid with a stick, and kept swinging after the thing was down. Out in the open air "
     "{A} said, \"You got Mother's temper.\" {B} laughed until it turned into something else, and {A} held the back of "
     "{B_his} neck, the way they used to as children. Both are asleep now. We left them alone. They'd had a fight "
     "the week before over something to do with the bunks. That's finished. I can say that much from the kitchen, "
     "where I heard the laughing."),
    ("*", "sib", "THE SYRUP IN THE SPOON",
     "Half a tin of pears came to {A} at the evening meal, which was {B}'s half, spooned across with a steady hand "
     "and no word. That's how {A} pays, because {A} can't say it and {B} won't hear it. They've done this since they "
     "were small. After {site} it just went on, and {B} ate the syrup off the spoon and called the pears a "
     "disappointment."),
    ("*", "par", "WHAT A CHILD MAY DO",
     "{A} did the saving for all of {B}'s life and got used to it. At {site}, with a Runner across {A}'s legs and "
     "both hands pinned, it was {B} who got there. Afterward {A} sat in the dust and couldn't decide whether to be "
     "proud or sick. In the end {A} was both, quietly, behind the water tank. I saw. I said nothing."),
    ("*", "par", "THE KNIFE WITH THE BONE HANDLE",
     "{A} gave {B} the good knife tonight, the one with the bone handle that {A} wouldn't lend for ten years. \"It "
     "was going to be yours anyway,\" {A} said. {B} knew perfectly well it was a thank-you for {site}, and that {A} "
     "never learned to do that with words. {B} slept with the knife under the pillow like a small child. I'm not "
     "teasing {B} about it."),
    ("*", "chi", "{B} CARRIED {A} DOWN THREE FLIGHTS",
     "{A} came to on the floor at {site} with {B}'s shoulder under {A_his} arm and a burning in one leg. The stairs "
     "were behind them and the shouting was in front. {B} didn't let go for three flights, and put {A} in the cart "
     "like a sack of oats. Tonight {A} sent {B} to bed first and washed {B}'s boots by the fire. The leg will be "
     "fine. I asked. {B} had a nasty gash across the palm from the stair rail and didn't mention it until I saw the "
     "blood on the side of the cart. I made {B} sit down and wrapped it myself. {B} complained the whole time. It "
     "was almost nice."),
    ("*", "chi", "{A} WOULDN'T SIT DOWN",
     "{A} wouldn't sit and be looked at, until the lamp showed the back of {A_his} coat torn to ribbons from {site}. "
     "\"You're a poor liar,\" said {B}. {A} sat. {B} stitched until the thread ran out."),
    ("*", "love", "{A} WOULDN'T LET GO OF {B}",
     "{A} went down at {site} with a Runner on {A_his} chest and {B} went in after {A}, shouting, bare-handed. "
     "Tonight {A} hasn't let go of {B}'s sleeve, not even to eat. We all pretend not to see."),
    ("*", "love", "THE LAST SWEET",
     "{A} had one boiled sweet left and had been saving it since the harvest. After {site} it went into {B}'s hand. "
     "\"For the stairs,\" {A} said. {B} ate it slowly, sitting very close."),
    ("*", "love", "THE ROPE BURNS",
     "{B}'s hands were raw to the wrist from the rope at {site}, where {A} went over the edge and {B} held on. {A} "
     "spent the evening cleaning them with a rag and a bottle of the bad spirit, cursing the whole time and kissing "
     "each palm in between. {A} has never done that in front of the camp. Nobody looked up from the fire. Good for "
     "us."),
    ("*", "love", "{B} KEPT {A} COMPANY AT NIGHT",
     "{B} has woken at three every night since {site}. Tonight {A} was awake too. \"I keep seeing the door,\" {A} "
     "said. {B} put a cold foot against {A}'s calf, their old signal for it's all right, and {A} slept."),
    ("*", "fri", "{A} OWES {B} AGAIN",
     "Those two have owed each other small things for twenty years: a coat, a lie, a bed in a cold winter. Now {A} "
     "owes {B} for {site}, and there's no small way to pay it. So {A} took out the last twist of real tobacco and "
     "divided it by eye. \"That's a start,\" {A} said. {B} said it was a bad start and a good friend. I'd say that's "
     "about right."),
    ("*", "fri", "THE ONE WHO CAME BACK",
     "At {site} {B} went back for {A} when nobody in the party would have blamed {B} for going on. {A} has turned it "
     "over ever since. Over tea {A} said, \"I thought you had run,\" and {B} said, \"So did I. Drink your tea.\" That's "
     "the oddest thing, to find out after all this time that one of them can still surprise the other."),
    ("*", "men", "{A} SAID \"GOOD\"",
     "{A} taught {B} to watch the ceiling. At {site} {B} did, and shoved {A} clear of the beam just before it fell. "
     "\"Good,\" {A} said. That's the highest word {A} has."),
    ("*", "men", "THE STUDENT TAKES THE PACK",
     "On the walk home from {map} {B} took {A}'s pack, then {A_his} water bottle, then {A_his} turn at the lead. The "
     "old rule says the teacher walks in front. {A} allowed it once, for {site}, and decided once was a rule too."),
    # ------------------------------------------------------------ "*" no relation
    ("*", "", "A CRACKER ALMOST KILLED {A}",
     "{A} choked on a dry cracker in the dark at {site} with a Clicker working along the wall six feet away and no "
     "way to cough. {B} hit {A} on the back with the flat of a hand, so soft it was barely a sound, over and over "
     "until the crumb came loose. The Clicker went on by. {A} says it's the only time a biscuit has nearly killed "
     "{A_him}. {B} says it won't be the last. I've told both of them to stop laughing about it. It was a good noise, "
     "honestly, in a bad week, and I hadn't heard it in days. We are down to one tin of crackers now, and I've said "
     "nobody eats them in the dark again."),
    ("*", "", "{B} CUT {A}'S SLEEVE OFF",
     "A Runner got a hand on {A}'s sleeve at {site} and its teeth came after it. {B} cut the cloth off from the "
     "shoulder in one pull of the knife and kicked the thing down the stairs. Then they stood in the yard on {map} "
     "while {B} turned {A}'s arm to the light, finger by finger, hunting for a break in the skin. There wasn't one. "
     "{A} cried a bit and so did {B}, and they both said it was dust."),
    ("*", "", "SOMEONE TOOK THE WATCH",
     "{A} fell asleep on watch at {site}. At first light {A} woke to find a dead Runner across the doorway and {B} "
     "sitting next to it with a knife across {B_his} knees. {B} said it had got bored. {A} looked at the body, and "
     "at the blood on {B}'s cuffs, and understood what the night had been. {A} has never slept on watch again. "
     "Nobody was told. {B} is the one who told me."),
    ("*", "", "{B} GAVE {A} A WORKING MASK",
     "The filter in {A}'s mask clogged in the closed rooms at {site} and each breath got harder. {B} tore off "
     "{B_his} own mask, shoved it over {A}'s face and took the dead one without saying anything. {B} coughed for two "
     "days. Now {A} cleans the spare filter every night with a rag and a stick and leaves it next to {B}'s boots. "
     "It's a pitiful thanks and a good one. {B} says it was no trouble. I could hear the cough from the other end of "
     "camp, so I know it was trouble. I've put a note to the stores for two new filters, and told them {B} gets "
     "first pick."),
    ("*", "", "THE WIRE ON THE THIRD STEP",
     "There was a wire across the third step at {site} and {A} was about to walk into it. {B} grabbed {A}'s collar. "
     "We found the one who set the trap at the bottom of the stairs, dead a long time. {A} left a tin of peaches on "
     "{B}'s bunk."),
    ("*", "", "THE CURRENT IN THE STREET",
     "The street at {site} had flooded knee-deep overnight, and there was a current under the surface that none of "
     "us had seen. It took {A} off {A_his} feet and carried {A} thirty yards toward the open drain. {B} threw the "
     "coil of wire and missed, and threw again. {A} came out holding it in both fists, and slept in {B}'s coat that "
     "night. Next time somebody tests the water first, please."),
    ("*", "", "THE SWOLLEN DOOR AND THE STALKER",
     "The door at {site} had swollen shut with {A} on the wrong side of it and a Stalker working out what to do "
     "about {A}. {B} tried a boot, then a shoulder, then a fire axe, and the frame finally went with a crack like a "
     "gunshot. {A} came through without needing to be asked twice. Nobody talked much on the way back. {A} has taken "
     "over {B}'s mending for a month and I intend to hold {A} to that."),
    ("*", "", "THE SHELF AND THE JACK",
     "A steel shelf came down across {A}'s legs at {site} and pinned {A} to the floor in a cloud of old flour. {B} "
     "didn't try to lift it. {B} went through three rooms for a car jack, came back with one, and worked it in an "
     "inch at a time while {A} talked and talked to stay awake. The jack went home on {B}'s belt. {A} oils it every "
     "week."),
    ("*", "", "FIRE IN THE STOREROOM",
     "The storeroom at {site} was already burning when {A} went in for the crate, and the door swung shut behind. "
     "{B} came through the smoke with a wet blanket over {B_his} head and hauled {A} out by the ankles. The crate "
     "stayed inside and burned with everything in it. \"Worth it,\" {A} said. That's a lie, and {B} laughed, which was "
     "another. I want a list of what was in that crate."),
    ("*", "", "THE WALK IN THE DARK",
     "{A}'s lamp went out at {site}, deep in a corridor full of Clickers. {B} took {A}'s hand and walked {A} out "
     "room by room, whispering the turns. Left. Step down. Stop. At the door {A} didn't let go, and {B} didn't ask."),
    ("*", "", "THE BEAM AND THE DUST",
     "The ceiling over {A} at {site} gave a crack and then a long groan, and {B} shoved {A} clear with a flat palm. "
     "The beam came down where {A} had been standing. When the dust settled, {B}'s hair was white with plaster, and "
     "{A} was laughing and couldn't stop and had to sit down in the road. {B} said it wasn't funny. It was a little "
     "funny."),
    ("*", "", "ROPE AND GLOVES",
     "The harness held for years and failed at {site}, with {A} forty feet up and swinging. {B} took the rope in "
     "both gloves and let it run, and the leather smoked. Then {B} wrapped it round a post and lowered {A} like a "
     "bucket. The gloves were ruined. A week later {A} found a pair in a drawer at camp, and said they'd been lying "
     "about."),
    ("*", "", "{A} WALKED INTO BAD AIR",
     "Somebody left a generator running in a shut room at {site} and {A} walked in after a tin and sat down on the "
     "floor, smiling. {B} knew that smell and dragged {A} out by the straps, then slapped {A_his} face in the yard "
     "until the colour came back. Fair enough. {A} is going to be a pain about this though. All week {A} has said "
     "what {A} can smell before going through any door, out loud, whether we ask or not."),
    ("*", "", "THE LOOTER'S PRICE",
     "A looter with a pipe stood in the doorway of {site} wanting a coat, a bag, perhaps {A}'s boots. {B} stepped in "
     "front of {A} and gave up the coat and the bag in a steady voice, and a knife besides, and the looter went off "
     "down the road with the lot. {A} said {B} was a fool. {B} said {A} was alive. That night the evening ration "
     "went the other way, with no word said, and I have decided not to see it. {B} won't say whether {B_he} {B_was} "
     "afraid. I think the looter was more afraid of {B}, standing there so calm. I'd rather have a calm one in front "
     "of me than a brave one."),
    ("*", "", "{A} LOST A BOOT",
     "{A}'s boot caught in a white root at {site} that puffed gold dust at every pull, so {B} cut the laces and "
     "dragged {A} out of the boot. The boot's still in there. {A} walked home in {B}'s spare socks."),
    ("*", "", "FLAT ON THE ICE",
     "The old lot at {site} has a skin of ice over deep water, and it opened under {A} like a trapdoor. {B} lay flat "
     "on the ice and pushed a rake across to {A}'s hands. It took three tries. When {A} was out, blue and "
     "speechless, {B} took off {B_his} own coat, gave it over, and didn't ask for it back until the thaw."),
    ("*", "", "DOGS ON THE ROAD",
     "There was a feral pack loose on the road at {site}, eight or nine, ribs showing. {A} had no idea how to run "
     "from them. {B} did, and hauled {A} up onto the bed of a rusted truck and stood over the tailgate with a fence "
     "post until the pack lost interest. \"I owe you a good dog,\" {A} said. {B} said the dogs were not the problem. "
     "Fair. We counted nine dogs, for what it's worth. We used to eat the ones that ran, and I don't want to write "
     "more about that, so I won't. I've told the post to keep a fence post by the tailgate of every truck from now "
     "on."),
    ("*", "", "{B} USED A ROCK",
     "{A} was down in a ditch at {site} with a Runner on top and a jammed pistol. {B} brought a rock down on its "
     "skull. Three tries. \"I wanted to say something,\" {A} said, \"and I can't think what.\""),
    ("*", "", "{B} COUNTED THE STEPS",
     "{B} counted the steps out loud across the ledge at {site}, because {A} can't look down and can't stop looking. "
     "A Runner screamed below and {B} kept counting. {A} says {B}'s voice is better than any weapon."),
    ("*", "", "THE CUP AT DAWN",
     "Every dawn since {site} there's been a cup of hot water by {B}'s bedroll with a pinch of the good tea in it. "
     "{B} asked the cook who left it, and the cook shrugged. {B} asked the guard, and the guard grinned. {B} drinks "
     "it and says nothing. I know whose tea it is, because I have seen the tin go down. I'm not telling either."),
    # ------------------------------------------------------------ W with a relation
    ("W", "sib", "THE SERGEANT'S STRIPE",
     "{B} broke the line at {site}, against orders, and ran in under the rifles to haul {A} out of the crossfire. "
     "The sergeant took {B}'s stripe that evening. Next morning {A} walked up to the sergeant's tent and offered "
     "{A_his} own, which the army doesn't allow. They were both on latrine duty by noon and neither would swap. I'd "
     "say the sergeant lost that one."),
    ("W", "par", "{A} GAVE {B} THE RIFLE",
     "{A} has cleaned the same rifle every Sunday for fifteen years and never let {B} touch it. After {site} {A} "
     "laid it on {B}'s bunk with the sling oiled and the bolt wrapped in a clean rag. \"You're faster on the draw,\" "
     "{A} said. That isn't true and {B} had the sense not to say so. The gate sentry says {B} saw nothing, and so "
     "did I. Between us, I think {A} has been waiting years for a reason. Now {B} has the rifle and the weight of "
     "it, and I hope {B} wears it well. The quartermaster wants the rack tag changed. I told the quartermaster to "
     "wait a week."),
    ("W", "love", "{A} TOOK {B}'S WATCH",
     "{A} took {B}'s watch at the gate last night and again tonight, so {B} could sleep off {site}. The sergeant "
     "asked why. \"A matter of rank,\" said {A}. It went in the log as a swap."),
    # ------------------------------------------------------------ W no relation
    ("W", "", "THE RADIO IN THE FOG",
     "{A}'s radio died at {site}, and {A} was standing in the open yard with the Scars' whistles coming closer and "
     "no word from the rest of the line. {B} kept to the frequency on {B_his} own set and talked {A} through the "
     "alleys, street by street, call-sign after call-sign. {A} came in at the rally point and put the dead radio "
     "into {B}'s hands like a gift. We're keeping it for parts. The radio was dead because of the battery, not the "
     "set, so we've fixed that. I'd put {B} in for a mention, but I know what {B} will say."),
    ("W", "", "THE DOG THAT SAT DOWN",
     "The patrol dog stopped at the door of {site} and wouldn't go in. {A} swore at it and reached for the latch, "
     "and {B} pulled {A} back by the belt. Behind the door was a nest of Stalkers, already stirring. That night {A} "
     "gave the dog the whole ration."),
    ("W", "", "TWICE IN THE MUSTER",
     "At the evening muster {A}'s name was read out twice, as an error. It was no error. {B} pulled {A} off the "
     "street at {site} after the clerk had already marked {A} lost. The clerk struck the line through and wrote it "
     "again, and {A} stood in the rank with a red face. {B} wouldn't meet {A}'s eye, and not out of shame."),
    ("W", "", "{A} GAVE UP THE BEST SCOPE",
     "The scope on {A}'s rifle was the best in the FOB, taken off a dead FEDRA marksman and won at dice. After "
     "{site} {A} unscrewed it, wrapped it in an oily rag, and left it on {B}'s rifle rack with a note: \"It sees "
     "better than I do.\" {B} mounted it and has shot worse for a week from pure embarrassment. QM has the serial "
     "number logged, in case anyone asks. I'm told {A} cannot shoot nearly as straight with the old scope and won't "
     "hear a word about it, so nobody dares mention it. Quartermaster has the serial logged and the dice game still "
     "in dispute. I don't expect that to end."),
    ("W", "", "OVER THE WALL",
     "{A} was halfway over the wall at {site} when a Scar's arrow struck the stone beside {A_his} hand, and {A} "
     "froze. {B} took the back of {A}'s belt and flipped {A} over like a sack onto the far side. The landing was "
     "bad. The rest of the patrol laughed. {A} limped the whole way home with a grin that didn't leave until we were "
     "inside the gates."),
    ("W", "", "A CHAIR AT THE TOP OF THE STAIRS",
     "{A} never liked to ask for things, and the stadium stairs are long. After {site} {B} found a chair waiting at "
     "the top of them, set where the patrol comes in, with a mug on the seat. {A} stood nearby, pretending to polish "
     "a lamp. \"Sit,\" {A} said. {B} sat. The lamp didn't need polishing, and by midnight it had been done three "
     "times."),
    ("W", "", "WHO DID THE STITCHING",
     "The medic dug a splinter of brick the size of a thumb out of {B}'s shoulder, and looked up. \"Who did the "
     "dressing in the field?\" the medic said. {A} looked at the floor. It was quick work in a doorway at {site}, "
     "with shaking hands, and it held. The medic wrote nothing down and gave {A} a tin of bandages for next time."),
    ("W", "", "{B} USED THE BAYONET",
     "A Scar had {A} down on the cobbles at {site} with a hammer up over {A_his} head. {B} came in with the bayonet. "
     "It was ugly and it was quick. Later in the mess {A} sat with a heel of bread, tore it in half and put one half "
     "in front of {B} without a word. They ate in silence with the hammer sitting on the table between them. "
     "Quartermaster wants it logged as captured equipment, and I'm told that's the end of it."),
    ("W", "", "A STRIPE NOBODY ASKED FOR",
     "When the ranks were read out, {A} found a new stripe on the roll and a note from the QM: \"At the request of "
     "one who would not give a name.\" {A} knew the name. {B} spent a month of rations and a good deal of pride on "
     "that stripe, after {site}, and said not a word. {A} wears it with the sleeve rolled down. I'd give {B} a "
     "stripe myself if I could."),
    ("W", "", "A SHOT FROM THE ROOFTOP",
     "Went down the road on {map} today with {A} and {B}. The shot came from the roof across from {site}, from a "
     "place {A} hadn't thought to look, and it took a Scar off the wall before the arrow ever left the string. {B} "
     "lowered the rifle and went on down the road without turning round. {A} caught up and fell in step. They walked "
     "the length of {map} with their shoulders touching, like a pair of old horses, and I'm told {A} has not stopped "
     "saying thank you."),
    ("W", "", "THE BRASS WOLF",
     "{A} has a new belt buckle that wasn't there before {site}: a small brass wolf cut from a casing. {B} made it "
     "in the armoury and won't say why. When the QM asked, {A} said it was regulation, and the QM, who knew better, "
     "stamped it."),
    ("W", "", "THE FLASK WAS STILL FULL",
     "In the truck coming back from {map} {B} held out a flask without looking at {A}. {A} drank, passed it back, "
     "and found it still full. {B} had been keeping it for one bad hour and hadn't touched a drop. {A} turned it "
     "over in both hands and said the hour had been a good one. {B} said that was the last of it. It was the good "
     "stuff, too."),
    ("W", "", "ABSOLUTELY NOT",
     "\"Absolutely not,\" {A} said, when {B} would name no price for {site}. \"You don't get to leave me owing.\" {B} "
     "has no price. That's the problem. {A} walked the kennels for a whole evening with the dogs tilting their "
     "heads, trying to think of a debt that could be paid in kind. I've offered to help and was told to mind my own "
     "work."),
    ("W", "", "THE HOUND IN THE STAIRWELL",
     "A hound broke loose from its handler at {site}, went for {A}'s throat in the dark, and {B} got a forearm in "
     "between. The teeth went through the sleeve. The handler hauled the dog off, white in the face. {B} has a ring "
     "of blue marks on that arm and will for a month, and {A} walks about with a ring of blue marks on {A_his} "
     "conscience. It's a good conscience to have."),
    # ------------------------------------------------------------ S with a relation
    ("S", "love", "BEFORE THE ELDERS",
     "{A} stood before the Elders and said {B} had saved {A} at {site}, and asked that a prayer be said. The Elders "
     "heard it with grave faces. Then they gave {A} the right to say it before the whole village at the evening "
     "meal. {A} got up and said it, shaking, and {B} sat with both hands over {B_his} face. It was a good prayer. "
     "Short, for once."),
    ("S", "fri", "THE CARVED BIRD",
     "{A} left a small carved bird on {B}'s bunk, whittled from a splinter of the old boat. \"The Prophet taught us "
     "love is paid back in kind,\" {A} said shyly, \"and I have not much kind.\" {B} set the bird on the sill. It has "
     "stood there since {site}."),
    ("S", "men", "THE HAMMER PASSED ON",
     "{A} taught {B} the long grip of the hammer in the hard winter on the island and was never sure it would be "
     "used well. At {site} {B} used it, twice, over a Wolf who had {A} down. That night {A} gave {B} {A_item}."),
    # ------------------------------------------------------------ S no relation
    ("S", "", "THE LAUGH BEFORE THE BULLET",
     "{A} laughed at something in the street at {site}, and that laugh would have been {A}'s last if {B} hadn't "
     "tackled {A} behind a cart. The Wolf's shot went through the place where {A} had been standing. {A} lay in the "
     "mud and gave thanks in a high cracked voice that made {B} laugh too. I asked what was funny. Neither of them "
     "could tell me."),
    ("S", "", "THE WHISTLE ANSWERED",
     "{A} whistled twice at {site}, the call for help, and heard nothing but the wind. Then, faint, one note from "
     "the roof opposite: {B}. By the time the Wolves had finished searching the wrong rooftop, {B} had come down the "
     "drainpipe. For a week after that {A} whistled the answer back to {B} every evening, until {B} said it was "
     "enough."),
    ("S", "", "THE NEW CUT ON THE CHEEK",
     "{B} has a fresh cut on the cheek from a Wolf's blade at {site}, and the healer says it will scar. {A} touched "
     "it with two fingers and said the faithful carry the Prophet's marks, and now {B} carries {A_hers}, in the same "
     "place."),
    ("S", "", "{B} HELD THE ROPE",
     "{A} is no climber, and the broken wall at {site} has nothing to hold on to. {B} threw a rope and held it until "
     "it burned through {B_his} gloves. {A} came up that wall like a fish on a line. When we got back to the landing "
     "{A} knelt down and kissed the stone, and then kissed {B}'s hands, which I think meant more. The Elders will "
     "hear of this, and it should be said in the village that {B} did not let go. I've put {B}'s name down for an "
     "extra bread ration at the next count, and written to the Elders that the rope held and so did {B}. Nobody on "
     "the wall argued with that, and for once nobody looked away."),
    ("S", "", "{A} SPOKE AT THE FIRE",
     "After evening prayer {A} stood at the fire and said to the whole village, \"{B} stood for me.\" Then sat down "
     "red in the face. {B} said it was only {site}. The Elder said that is exactly what the faithful say."),
    ("S", "", "A WATCH TAKEN IN SECRET",
     "The night after {site}, {A} took {B}'s watch on the wall without leave and stood in the cold with the bow on "
     "{A_his} shoulder, so {B} could sleep. The Elder who found {A} there didn't scold. {B} slept eleven hours and "
     "woke to find {A} still standing there, stiff as a post and proud of it. I'd like {B} to know it was no small "
     "thing to do."),
    ("S", "", "A STONE FROM THE BEACH",
     "{A} cut the sign for a thing given into a flat beach stone and walked it up the hill into {B}'s hand. Too "
     "heavy for a pocket. {B} uses it as a doorstop and steps over it with care every day, as {A} knew {B} would."),
    ("S", "", "{A} PRAYED FOR {B}",
     "Before speaking to {B} again, {A} went to the shrine and said a prayer for {B} by name, which is not done "
     "lightly. The Elder at the shrine raised an eyebrow. \"For {site},\" {A} said. The Elder nodded and added {B}'s "
     "name to the list on the wall, with a hand that shook a little. I watched. It's right that {B} is on that wall."),
    ("S", "", "THE KNIFE HILT FIRST",
     "A Wolf had a knife at {A}'s ribs at {site} when {B} threw a stone at the back of the skull. It wasn't a clean "
     "throw, but it was enough. {A} took the Wolf's knife and kept it, and gave it to {B} the same night with the "
     "hilt toward {B_his} hand, which is how the faithful give a thing that can't be taken back."),
    ("S", "", "THE HONEY JAR MOVED",
     "The jar of winter honey went missing after {site} and turned up by {B}'s bed with the lid on. {A} had been "
     "guarding that jar with a spoon. The Elder over the stores wrote it down as a gift and not a theft."),
    ("S", "", "TOO SHY TO SAY",
     "{A} went to {B}'s door three nights running to say thank you for {site}, and each night stood outside until "
     "the lamp went out. On the fourth night {B} opened the door first and said, \"Come in, then,\" and pulled out the "
     "only chair."),
    ("S", "", "THE PRAYER BEADS",
     "The beads are made of seeds from an island tree, and {A} has worn them since childhood. After {site}, {A} put "
     "them round {B}'s wrist and drew the knot tight. \"They have kept me from harm. Let us see if they can do it "
     "twice.\""),
    ("S", "", "{A} RESTRUNG {B}'S BOW",
     "{B}'s bowstring was down to a thread after {site}, and {A} watched it and said nothing. In the morning there "
     "was a new string, waxed, on {B}'s pillow, twisted from {A}'s own spare hair-cord and tested against a "
     "doorpost. It shoots true. {B} didn't ask where the cord came from and {A} didn't say. That's how the village "
     "does a thank you, and I think it's a good way."),
    ("S", "", "AN OATH AT LOW TIDE",
     "At low tide {A} took {B} out on the wet stones below the village and swore by the Prophet to carry {B_his} "
     "share of the next hard job. The Elders wouldn't approve. {B} said the water was cold. {A} said that was the "
     "point."),
]

POOLS["raid.first"] = [
    # ------------------------------------------------------------ "*" (25)
    ("*", "", "THE SMELL AT THE DOOR",
     "First thing to meet us at {map} was the smell: damp plaster, old smoke, and under both a sweetness we all knew "
     "and none of us wanted to name. {A} tied a wet cloth over {A_his} face. {B} went in first with a hand on the "
     "frame, feeling for give in the boards, and called back that {site} was dry. That was the only good news of the "
     "day, so I'm writing it down."),
    ("*", "", "UNTOUCHED DUST",
     "The dust just inside the door of {map} lay smooth as flour. {B} stood over it a good while before breaking it. "
     "Nobody had walked there in years. {A} said that was either very good or very bad. At {site} it turned out to "
     "be a bit of both, so we're none the wiser."),
    ("*", "", "THE PLAN ON THE CRATE LID",
     "On the way home {B} scratched the floor plan of {map} into the lid of a crate with a nail, door by door. {A} "
     "added what {B} got wrong: the stairs at {site2}, the blind corner, the window that looks like a door. The lid "
     "hangs at the camp entrance now and we read it before every raid. Some of us read it like scripture."),
    ("*", "", "LEFT OR RIGHT AT THE FIRST FORK",
     "First time into {map}, and {A} and {B} argued at the very first fork. {A} wanted left, {B} wanted right. They "
     "went left because {A} was holding the lamp, which isn't a reason, it's just who holds the lamp. Left was "
     "wrong, but it ended at {site}, where we wanted to start anyway. Neither of them has brought it up again."),
    ("*", "", "A SUN IN CRAYON",
     "At {site} there was a drawing on the wall in crayon: a house, a sun with a face, four small figures holding "
     "hands. {A} stood in front of it a long time with the lamp lowered. {B} put a hand on {A}'s shoulder and said "
     "we'd leave it as it was, and we did. Everything else in {map} has been moved or sold or burned. That wall "
     "stays as it is."),
    ("*", "", "ELEVEN KNOTS IN A STRING",
     "{A} brought a length of cord on the first raid at {map} and tied a knot in it for each of the dead that came "
     "for us. Eleven by dusk. {B} read the knots out at the fire tonight and put the string in a jar. It's useful. "
     "You can see from the spacing where the place keeps its worst."),
    ("*", "", "{B} WENT FIRST",
     "Somebody has to go through a new door first and at {map} that was {B}. {A} stayed out in the street with a "
     "rope round {A_his} waist and the other end round {B}, and let it out foot by foot. The boards held. At the end "
     "of the rope was {site}, and {B} grinning back at us in the dark."),
    ("*", "", "FOUR O'CLOCK",
     "By four the light was gone from the windows of {map}. The place goes dark all at once, we learned, like a door "
     "shutting. {A} lit the lamp and {B} blew it out again, because a lamp is a flag. We finished {site} by touch "
     "and came home with a new rule: out before the light goes."),
    ("*", "", "THEY WERE WAITING FOR US",
     "The infected were already at {site2} when we got to {map}, like they'd been told we were coming. {A} says "
     "luck. {B} says anything that stands that still has been taught to. We went out the way we came and spent a "
     "week working out what called them. It was noise, it's always noise, and I'm annoyed we needed a week."),
    ("*", "", "PIGEONS IN THE RAFTERS",
     "A flight of pigeons went up from the rafters of {site} at our first footstep, with a noise like a bedsheet "
     "torn in half. {A} dropped to one knee and {B} stood over {A_him} with a hammer raised, and nothing came. We "
     "laughed all the way to the next room. Then it hit us how far a sound carries in {map}, like a bell, and we "
     "stopped laughing."),
    ("*", "", "THE WRONG STAIRS",
     "{A} took the wrong stairs in {map}. They ended in a wall at {site2}, and the way back was full of infected. "
     "{B} found the second stair, a servant's one behind a cupboard, narrow and black and stinking of rats. That's "
     "why they were home for supper. The cupboard goes on the plan tomorrow."),
    ("*", "", "THE BED WAS STILL MADE",
     "In one room in {map} the bed was made. Blanket square, pillow plumped, a pair of slippers set at the foot. {A} "
     "said the people must have left in good order. {B} said that was worse, and I agree with {B_him}. We took the "
     "blanket and left the slippers. {site} felt like somebody's house for the rest of the day and I didn't like it."),
    ("*", "", "A DOOR THAT LOCKED",
     "{B} found the door at {site2} that still had its lock, a good one, with the key left in it. We took turns "
     "sleeping in that room, two hours each, key in the fist. It was the first time in {map} that anyone had slept "
     "at all. {A} took the last turn and woke us at dawn with a mug of cold tea. I never thought I'd be grateful for "
     "cold tea."),
    ("*", "", "SOMEONE WAS HERE BEFORE US",
     "Someone had been in {map} before us. Marker arrows on the plaster, dates, and a name, \"Dell was here,\" with a "
     "line under it. {A} added a small mark of ours below the last one. {B} said it's the nearest thing to a "
     "signature a stranger can leave. I hope Dell made it out."),
    ("*", "", "LOOKING DOWN FROM THE ROOF",
     "{B} and {A} spent the afternoon on the roof above {site}. From up there {map} lay out like a spilled game: the "
     "roads, the broken bridge at {site2}, the long dark middle. {A} climbed up with a stub of pencil and a torn map "
     "and wrote down whatever {B} read out. It took until dusk. Worth three raids, and nobody got bitten."),
    ("*", "", "SEEDS IN A KITCHEN DRAWER",
     "In a kitchen at {site}, {A} found a drawer of seed packets: tomato, bean, carrot, the paper gone soft as skin. "
     "{A} counted them out like money. {B} carried them home inside {B_his} shirt, against the chest, like something "
     "alive. Best thing anyone brought out of {map} all year, and it's not even food yet. The cook has already "
     "claimed the beans."),
    ("*", "", "THE WRONG KIND OF QUIET",
     "There wasn't a sound in {map}. No wind, no drip, no birds, and we all felt it in our teeth. {A} said it was "
     "the quiet of someone holding a breath. {B} stood at {site} listening so hard {B_his} eyes watered. The first "
     "click came an hour later and honestly it was a relief."),
    ("*", "", "A GREY BLOOM ON THE CEILING",
     "At {site2} something had grown in through the plaster and spread across the ceiling in a soft grey bloom, and "
     "the air under it was thick as milk. We hadn't met that in {map} before. {A} and {B} pulled cloth over their "
     "faces and backed out without saying a word. From now on everyone who goes out carries a mask, no arguments, "
     "and I'll be checking at the gate myself."),
    ("*", "", "FRESH BOOTPRINTS IN THE MUD",
     "Fresh boot prints in the mud outside {site}. A size or two smaller than {B}'s, with the drag of a heavy bag on "
     "the left side. {A} followed them a hundred yards to a wall and a rope and a place where they simply stopped. "
     "We never found out who was in {map} before us. The rope's still there if anyone wants to try it."),
    ("*", "", "WATER AT LAST",
     "The tap at {site} coughed and spat brown and then ran clear. {B} cupped a handful, tasted it and stood there "
     "with eyes shut for a good while. \"Cold,\" {B} said, like reporting a miracle. {A} filled every bottle we had. "
     "After today {map} stops being a place we rob and becomes a place we go back to. I'm already planning the carry "
     "rota."),
    ("*", "", "THE LIST AT THE FIRE",
     "{A} stood at the fire tonight and read out what {map} gave us: salt, a pot, three books with the covers torn "
     "off, and the way to {site2}. {B} corrected two items and the number of books. The cook called it a good start "
     "and wants a longer list next time. We've never had a shorter one, so that's easy."),
    ("*", "", "A DOOR THAT HELD",
     "The door at {site} was oak, three inches thick, and it held against everything that came at it all afternoon. "
     "{B} named it The Gentleman. {A} says the first raid on {map} was won by a piece of furniture, and I can't "
     "argue. We shut it gently on the way out, out of respect."),
    ("*", "", "COUNTING THE FLIGHTS",
     "{B} counted the flights of stairs at {map} out loud, because {A} had bet a ration on the number. {A} lost by "
     "two. They went up to {site2} and down again and found two more on the way. It's a poor way to learn a "
     "building, but every raid since has used the count. I'm keeping the ration {A} owes. I'll put it in the stew."),
    ("*", "", "LATE BACK THROUGH THE GATE",
     "Late. The lamp on the wall had been lit for hours before {A} and {B} came through the gate, grey with dust "
     "from {map}. The guard wouldn't take a word out of either of them until they'd eaten, so they ate. {A} fell "
     "asleep with the spoon still in {A_his} hand. {B} talked about {site} until the fire burned down and nobody had "
     "the heart to stop {B_him}."),
    ("*", "", "THE ROAD RAN INTO WATER",
     "Past {site} the road through {map} just stops at water. Wide, brown, moving, with a roof sticking out of the "
     "middle of it. {A} threw a stone to measure the depth and it never made a sound. {B} said we'd come back with a "
     "boat. Next time we did, so write that up as well."),
    # ------------------------------------------------------------ W (10)
    ("W", "", "ISAAC WANTED A REPORT",
     "On the first raid of {map} the radio carried every word back to the FOB and Isaac asked for {A} by name. \"What "
     "have we got?\" {A} said a roof, a road and a handful of doors. {B} took the radio and added, \"And {site}.\" "
     "Isaac said that would do for a start. From him that's a medal."),
    ("W", "", "A PLAN IN PENCIL ON THE QM'S TABLE",
     "By morning there was a new sheet pinned to the quartermaster's table at the FOB: a plan of {map} in pencil, "
     "drawn from memory by {A} and corrected with a ruler by {B}. It's the first plan of the place the Wolves ever "
     "had. By the end of the week there'll be three more pinned over it, and every one will say the first was wrong."),
    ("W", "", "THE DOGS WOULD NOT GO IN",
     "The dogs wouldn't settle in {map}. The lead hound sniffed along the kerb at {site} with its hackles up, then "
     "sat down and refused to move. {A} read the dog. {B} read the building. We went in by the back door in the end "
     "and got out with all our fingers. Next time I'm trusting the hound before the sergeant."),
    ("W", "", "NEW HAND SIGNALS",
     "{A} taught the patrol the new hand signals at the gate of {map}: closed fist for halt, two fingers for stairs, "
     "flat palm for do not. {B} used the wrong one at {site} and led half the line into a dead end. By evening "
     "everyone had them down. The sergeant says that's how a patrol gets made, by getting it wrong in front of "
     "everybody first."),
    ("W", "", "THE WOLF'S HEAD ON THE FRONT DOOR",
     "{B} chalked the wolf's head on the front door of {map}, big enough for the Scars to read it from the street. "
     "{A} said it was too early to claim the place. {B} said it's never too early to be seen. The door was clean by "
     "the next raid and the wolf's head was back on it by dinner. Fine. {B} wins this one. Next time I'm bringing "
     "the chalk."),
    ("W", "", "NO SHOOTING UNLESS WE HAD TO",
     "Orders for {map} were no shooting unless there was no choice, and we kept to them, with knives, hatchets and a "
     "lot of bad language. {A} dropped three in the hall of {site}. {B} dropped two. The rifles stayed on our "
     "shoulders all day. The sergeant said that's exactly why we all came home."),
    ("W", "", "FIRST NIGHT WATCH",
     "Our first night near {map} {A} took the corner of {site} with a rifle and a flask of cold tea. {B} had the "
     "other corner and a flask of the same. Nothing came all night. At dawn I went round and found the two of them "
     "asleep back to back with the guard dog lying between them, all three snoring. I've put them both on the next "
     "rota, awake."),
    ("W", "", "THE LIEUTENANT WANTED DETAILS",
     "Back at the stadium the lieutenant asked what {map} was like. {A} said, \"Big.\" The lieutenant asked for more. "
     "{B} said it smelled like a church that had a bad year and that {site} had a door worth fighting for. The "
     "lieutenant wrote down \"big\" and \"church\" and nothing else. That's our whole report on the place, so God help "
     "the next patrol."),
    ("W", "", "THE SCARS WERE HERE",
     "Cut into the plaster at {site} was the Scars' sign, a crude sunburst, with a date and a bit of cloth left "
     "under it like an offering. {A} stared at it with the hair up on {A_his} neck. {B} scratched it out with a "
     "bayonet and wrote our number over it. Good. They can try harder."),
    ("W", "", "SUPPLIES FOR THE STADIUM",
     "The FOB trucks came to the edge of {map} at dusk and {A} and {B} loaded them from {site}: tin, rope, a case of "
     "dry matches and a surgeon's saw that nobody wanted. The driver said it was the first honest haul in a month. "
     "We're calling {map} lucky. We mean it, and we'd still like it to be quieter."),
    # ------------------------------------------------------------ S (10)
    ("S", "", "THE ELDER BLESSED US AT THE DOOR",
     "Before we went into {map} the Elder laid two fingers on each of our foreheads and said the Prophet's old "
     "words: a new road is a new trial. {A} bowed. {B} didn't. The Elder said nothing, which is worse than saying "
     "something. At {site} we found the road, and it was a trial, as promised, and we got through it."),
    ("S", "", "KNOTTED CORDS ON THE FIRST DOOR",
     "We went into {map} for the first time today. {A} tied a knotted cord to the lintel of the first door so anyone "
     "coming after would know the faithful had been there, and {B} tied a longer one beside it for the way back. A "
     "third went up at {site2}. The Elder grumbled that the Prophet never asked for this much string and told us to "
     "take the cords home. Next time we'll bring them again, and the Elder knows it."),
    ("S", "", "ASHES AND A STICK",
     "After supper {B} spread the ashes of the fire on the floor of the long house and drew {map} in them with a "
     "stick: the doors, the stairs, the dark part around {site}. {A} kicked out a line where it was wrong and drew "
     "it again, and then {B} kicked out a line of {A}'s. They went on like that till the fire was cold. By morning "
     "the ash had blown away, but everyone knew the map, which was the point."),
    ("S", "", "NEW WHISTLES FOR A NEW PLACE",
     "{map} was too big and too crooked for the old calls, so we made new ones today. {A} gave the call for down, "
     "{B} gave the call for danger behind, and the two of them argued the notes the whole length of {site} until the "
     "party could do them without thinking. By evening it sounded like a flock of very confused birds, and then like "
     "a party. The Elder said a people is the sound it agrees on. I'd add that it's also the sound that stops your "
     "neighbour getting killed."),
    ("S", "", "A PRAYER CUT IN THE PLASTER",
     "{A} cut a short prayer into the plaster at {site2} today, in the crooked island letters, to bless the place. "
     "{B} cut a second one under it for the dead. The infected came for the noise and we met them with hammers. When "
     "it was over the two prayers were still there, one above the other, with a fresh dent between them where a "
     "Runner hit the wall. The Elder says leave the dent."),
    ("S", "", "A SUNBURST OVER THE WOLF'S DOG",
     "On the road to {site} we found a Wolf's sign painted on a wall, a dog with its tongue out and a number in red. "
     "{A} spat on it. {B} drew a sunburst over it with charcoal and we went on. The Elder, hearing of it, said that "
     "by marking it we had named the road, and now the road was ours."),
    ("S", "", "BOWS ARE USELESS ON STAIRS",
     "Lesson from {map}: a bow is no good in a stairwell. The stairs were too narrow to draw in and {A} knocked a "
     "bolt off the wall with an elbow. {B} laughed so hard the whole stair answered back. In the end we left the "
     "bows outside and went in with hammers, and that's how we found {site}. Next party should know before they go."),
    ("S", "", "THE ELDER MADE US SPEAK",
     "The Elder wanted to know what we had seen at {map} and made each of us speak in turn, oldest first. {A} said "
     "the doors. {B} said the dust. The youngest said the quiet at {site}, and the Elder bowed and told us the child "
     "was right. Nobody else had thought of it, and I felt a bit small."),
    ("S", "", "THE LONG HOUSE",
     "There was no word for {map} in the old teachings, so {A} made one: the Long House. {B} said it was a poor "
     "name. The Elder said the Prophet had named worse. By the end of the week everyone was using it, and {site} is "
     "what they call its heart."),
    ("S", "", "OUR FIRST FIRE OUT THERE",
     "We lit our first fire in {map} in the lee of {site2}. Small, with a hammer leaned against the wall and a rag "
     "hung over the glow. {A} stirred the pot and {B} watched the dark. Nobody said a prayer, but when the soup was "
     "ready both of them bowed their heads over it before eating, and so did the rest of us."),
]
