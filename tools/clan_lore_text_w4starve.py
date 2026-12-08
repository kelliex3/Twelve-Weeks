"""Wave-4 clan lore text: deaths of hunger and of sickness in a starved camp."""
POOLS = {}

POOLS["fade.hungry"] = [
    # ---- any faction ----
    ("*", "", "A PINCH OF SUGAR",
     "{A} died on the fourth night of a sickness that {medic} says a fed body throws off in three days. After so "
     "many days of thin soup, {A_his} body had nothing to throw it off with. On the last night {B} rubbed our last "
     "pinch of sugar along {A}'s gums with a fingertip, and {A} smiled at the taste. I counted what came home from "
     "today's raid three times, hoping I had got it wrong."),
    ("*", "", "THE BELT",
     "{A} died this morning of the sickness that has been going through the sleeping rooms. A week ago {B} had to "
     "punch a new hole in {A}'s belt, the third this month, while {A} stood there shaking too hard to do it "
     "{A_himself}. Three holes is what day after day of half shares from the raids does to a person. The sickness "
     "came on Monday and {A} was gone in four days. {B} will not take the belt off {A} before the burial, and I'm "
     "not going to make {B}. I watched {A} get thinner every day at supper and told myself everyone was getting "
     "thinner."),
    ("*", "", "THE BOWL THAT WAS KEPT WARM",
     "{A} died at dawn, and {B} had kept {A_his} supper warm all night in case {A} woke for it. It was water with a "
     "few grains of rice, because that is what this week's raids paid for. {B} warmed it at midnight and again "
     "before dawn, and when {A} was past eating, {B} drank it standing up, because pouring it out seemed worse. This "
     "morning {B} apologised to me for it. I told {B} to stop, because the apology for that bowl is mine."),
    ("*", "", "SIX BLANKETS",
     "{A} died this morning under six blankets, one from each of six people in {camp} who have nothing. {B} went "
     "door to door asking for them yesterday, because {A} was shaking so hard the bed creaked. The shaking didn't "
     "stop. {Medic} says the cold was coming from inside, because after so many days of half bowls from our raids "
     "{A}'s body had nothing left to burn. {B} knew it by the second night and went on tucking in the corners "
     "anyway. Some of those blankets were somebody's only blanket, and nobody has come to ask for theirs back. "
     "Tomorrow I'll carry them back myself, so that nobody has to ask {B}."),
    ("*", "", "FIVE CUPS OF PINE TEA",
     "{A} died this afternoon with five cups of pine tea going cold beside the bed. There has been no real food in "
     "{camp} for a week, and the fever went through {A} in two days. {B} kept making fresh cups because pine needles "
     "were all we had, and {A} kept sleeping through them. Once, with {A_his} eyes shut, {A} said the tea smelled "
     "like Christmas. Pine needles were all I gave {B} to work with."),
    ("*", "", "THE ACORN CAKE",
     "{A} died in the night, after eating a corner of the acorn cake {B} had been saving. For weeks {B} had kept a "
     "fistful of acorn flour for a day that deserved it, and with the raids coming home light, no day had. When the "
     "fever took hold, {B} mixed the flour with water, baked it flat on the stove and fed {A} small pieces. {A} "
     "chewed for a long time and said it was better than it looked. {B} won't touch the rest, and I'm not eating "
     "tonight either."),
    ("*", "", "A HAND TOO LIGHT TO FEEL",
     "{A} died this afternoon, and near the end {A_his} hand in {B}'s was so light that {B} kept checking it was "
     "still there. When the fever came, {A} was already worn thin from day after day of half bowls, so {A_his} body "
     "never had a chance. {B} pressed {A_his} thumbnail until it went white and watched the colour come back, again "
     "and again, and every time it came back more slowly. {Medic} stood in the doorway with an empty bag. {B} "
     "watched the nail until the colour stopped coming back, and kept holding the hand after that. Our raids keep "
     "coming home with less than we needed, and I led every one of them."),
    ("*", "", "A RAG IN THE SOUP",
     "{A} died this morning, and {A}'s last meal was soup sucked from the corner of a rag. The fever had left {A} "
     "too weak to lift a spoon, so {B} soaked a clean rag in the bowl and held it to {A_his} lips. What we call soup "
     "right now is mostly water, and I am the one who decides what goes into the packs."),
    ("*", "", "\"THERE'S PLENTY\"",
     "{A} died this morning, and the last whole sentence {A} said was a question about food. \"Is there any of "
     "the...\" {A} asked, and lost the end of it. \"Yes,\" {B} said. \"There's plenty.\" There wasn't, because our last "
     "raids came home with half of what we need. {A} smiled at {B} as if the answer were a present. I've been "
     "telling people the same lie all week."),
    ("*", "", "{A}'S BOOTS",
     "{A} died of a fever last night, after so many days of half bowls, and every morning of them {A} promised to be "
     "up for the work party tomorrow. So {B} kept {A_his} boots by the bed with the laces tied, ready. After the "
     "burial {B} stuffed the toes with rags, because they are two sizes too big, and put them on. Nobody has said a "
     "thing about it, and I'd stop anyone who tried."),
    ("*", "", "THE SMELL OF LENTILS",
     "{A} died in the night, after {B} spent the evening describing a smell of lentils to {A_him}. Someone in the "
     "next room was boiling a handful of lentils they had kept back, and when the smell came through the wall, {A} "
     "turned {A_his} head toward it. {B} didn't go next door to beg. Instead {B_he} sat down and described the smell "
     "back to {A}, onion, bay leaf, a little smoke, until {A} fell asleep, and kept describing it after that. I was "
     "two beds away and heard all of it, and I haven't asked who had the lentils, because I don't want to know."),
    ("*", "", "THE LAST MATCHSTICK",
     "{A} died last night by candlelight, because {B} had one matchstick left and chose the candle. The choice was "
     "between the stove, for an hour of warmth, and the stub of candle, so that {A} could see {B}'s face. {A} had "
     "been feverish for three days, worn down by two weeks of the scraps our raids were bringing home. Because {A} "
     "always wanted light on {A_his} face, {B} lit the candle, and {A} died with it burning on the crate and the "
     "stove cold. This morning {B} asked me if it had been the wrong choice. I said no, and I meant it. Then I went "
     "to the stores and brought {B} a full matchbox, which I should have done a week ago."),

    # ---- WLF ----
    ("W", "", "THE CLINIC UNDER THE EAST STAND",
     "{A} died in the clinic under the east stand last night, without waking for the bowl {B} brought. The clinic "
     "has a cabinet of empty brown bottles, and the nurse still shakes them one by one in case a tablet is left in "
     "one. {A} lay burning with fever on a cot made from two benches, too thin after so many days of short bowls to "
     "fight it. {B} queued in the mess line with {B_his} own card and then again with {A}'s, and carried the second "
     "bowl down the dark ramp without spilling any. {A} never woke to eat it. The bowl went to the next cot, and "
     "that was my call. Tomorrow's raid is for medicine and nothing else, because the next cot is already coughing."),
    ("W", "", "STRIKE THE NAME",
     "{A} died last night of a chest fever after so many days of half rations, and this morning {B} brought {A}'s "
     "ration card to the quartermaster, because a dead soldier's name has to be struck from the list. The "
     "quartermaster held the pen over the page and said, \"I can leave it a day.\" Both of them knew what that meant: "
     "one more bowl for {B}, under {A}'s name. {B} said to strike it. The quartermaster drew the line, and {B} stood "
     "watching the ink dry and then went back on watch. I would have taken that bowl, and I'm not proud of it."),
    ("W", "", "{A} PUT IT BACK",
     "{A} died of the flu this morning, after so many days of spending {A_his} evenings at the end of the dog run. "
     "Our raids had been coming home short, so the soldiers were on half bowls and the dogs were on half scoops, and "
     "the handler counts every one. The handler told me afterwards that one evening {A} picked a single dog biscuit "
     "out of the bin, smelled it for a long time and put it back, because taking it would have meant a hungrier dog "
     "on patrol. When {B} came down to the kennels to tell the handler, the biggest dog walked over and laid its "
     "chin on {B}'s boot. Isaac sent word that {A} will be buried below the south ramp tomorrow. I'm carrying {A} "
     "down there myself, because those raids were mine."),
    ("W", "", "STATIC ON THE RADIO",
     "{A} died on the second level of the stadium an hour before {B} heard about it, because {B} was in the radio "
     "shack asking for medicine. For three nights {B} sat with the headset on, calling the other WLF posts for "
     "antibiotics and getting static, once a voice reading numbers, once nothing at all. {A} had pneumonia on top of "
     "so many days of short rations, and the clinic shelves are bare because our last raids came home without any "
     "medicine. On the third night the operator lifted the headset off {B}'s ears, very gently, and told {B}. Nobody "
     "had wanted to interrupt. I let {B} spend those nights in the shack instead of at the bed, because I wanted "
     "somebody out there to answer as much as {B} did."),
    ("W", "", "{B} BROKE THE LOCK",
     "{A} died this morning, and two nights ago {B} broke into the officers' stores to get {A_him} a tin of peaches. "
     "By then {A} had a fever and had stopped eating, and after so many days of half bowls there was nothing left of "
     "{A_him} to fight with. The peaches sit on a locked shelf behind the greenhouse, and {B} snapped the padlock "
     "with a pry bar and walked out with one tin inside {B_his} coat. {B} fed the syrup to {A} off a spoon, a thread "
     "at a time, and {A} said it tasted yellow. The sergeant found the broken lock, and I had to give {B} a week of "
     "latrine duty in front of the whole yard. {B} did the right thing, and I punished {B} for it, and that's on me "
     "as much as the short raids are."),
    ("W", "", "ISAAC ON THE LOUDSPEAKER",
     "{A} died this evening in a quiet room, because {B} pulled the plug on Isaac. His voice came over the speakers "
     "at supper, saying the convoys were coming and the stadium would hold. {A} had been lying with closed eyes, "
     "burning with the fever that the short rations let in. \"Turn it down,\" {A} said, quite reasonably, and {B} "
     "reached up and yanked the speaker cable out of the wall. If Isaac hears about it, I'll say it was me, and if "
     "he asks why, I'll tell him what we've been bringing home."),
    ("W", "", "NAMES ON THE LOCKER ROOM WALL",
     "{A} starved, and I want that written down plainly, even though {medic} wrote fever on the sheet. We had {A} on "
     "a cot in the old locker room, under the steel hooks where the players' names are still stencilled, and to pass "
     "the hours {B} read the names out loud while {A} laughed at the long ones. The last name before dawn was one "
     "nobody remembered, and when {B} finished reading it, the cot was quiet. Everyone in this camp knew the "
     "quartermaster was short, and nobody said it out loud, because nobody wanted to be the one who made it real. I "
     "came home from raid after raid with half of what we needed, so I'm that person now. Tonight I made the "
     "quartermaster cut the officers' bowls before the soldiers' for this week, and anyone who doesn't like it can "
     "say it to my face."),
    ("W", "", "THE MESS LINE, ONE SHORT",
     "{A} died in the night, and this morning {A}'s place in the mess line was empty. {Cook}, who has counted bowls "
     "for months, saw the gap before anyone pointed at it. Like everyone else, {A} had been on half bowls for nine "
     "days, since the raids started coming back light, and when the fever came {A} had nothing left. {B} walked up "
     "to the hatch with {A}'s empty tin anyway. {Cook} filled it halfway without asking whose it was, and {B} "
     "carried it to {A}'s bunk and left it by the pillow until it went cold. If anyone wants to complain about a "
     "wasted half bowl, they can complain to me."),
    ("W", "", "{A}'S NAME ON THE BOARD",
     "{A} died of the fever on Tuesday, and {A}'s name stayed on the patrol board for two more days, because nobody "
     "on the night shift wanted to wipe it. Tonight {B} climbed on a crate and rubbed it out with the heel of "
     "{B_his} hand, and the chalk won't wash out of the creases. {A} was on half bowls for two weeks before the "
     "fever came, because of the raids I brought home short. I write that board, and I left it for {B}."),
    ("W", "", "THE STRIPE",
     "{A} died of a chest fever this morning, after a week on quarter rations that left nothing in {A_him} to fight "
     "it with. The quartermaster wants the stripe back from every dead soldier's sleeve, so tonight {B} cut it off "
     "{A}'s jacket with a razor blade, and it took {B} all evening because {B_his} hands kept stopping. {B} handed "
     "in the stripe and kept the jacket, and the quartermaster let it go. Without the hunger, that fever would not "
     "have killed {A}, and the hunger is what I brought home."),
    ("W", "", "DIGGING FOR {A}",
     "We buried {A} below the south ramp this afternoon. {A} died of fever in the night, after so many days of half "
     "bowls since our raids started coming back short. The ground below the ramp is packed gravel and broken "
     "concrete, and {B} started alone with a trowel, because every shovel was out with the work crews. One by one "
     "the others came out with whatever they had, a bayonet, a mess tin, the heel of a boot, and nobody had the "
     "breath to talk while they dug. The dogs lay down in a line along the fence while we filled it in. Twenty "
     "people dug that grave with mess tins, and every one of them is hungry because of the raids I brought home "
     "short."),
    ("W", "", "THE FORAGERS CAME BACK EMPTY",
     "{A} died at the clinic this afternoon, an hour before the foragers came back with nothing. The raids came home "
     "short all week, so I sent four people to the river to hunt, and they found a deer and lost it in the water. "
     "{B} was standing at the clinic door when they came through the gate with flat packs, and understood before "
     "anyone spoke. The youngest forager came over to {B} and kept saying \"We lost it at the river,\" again and "
     "again, until the sergeant led the kid away. {A} had pneumonia, and {medic} says one meal would not have saved "
     "{A} today, but a month of full bowls would have. Nobody is to blame that young forager. If anyone gets blamed, "
     "it's the one who planned those raids."),
    ("W", "", "SIX BISCUITS",
     "{A} died in the clinic this morning, holding a biscuit from the radio room's emergency tin. The radio "
     "operators keep one sealed tin under the desk and had argued all week about what counted as an emergency, while "
     "raid after raid came home short and {A} got weaker with the fever. Yesterday, when {A} stopped eating, the "
     "operator broke the seal and brought six biscuits down to the clinic in a cap. {A} was too weak to bite and "
     "turned one over and over in {A_his} fingers until the end. {B} ate the rest standing in the corridor and cried "
     "at the taste of butter. The sergeant wants to know who opened that tin. If it comes to it, I'll take the "
     "blame, because I'm the reason we needed it."),
    ("W", "", "BRICKS ON THE ENGINE BLOCK",
     "{A} died this morning with warm feet, which is the one thing we managed to give {A_him}. The fever came after "
     "so many days of the half bowls our raids have been paying for, and {A}'s feet went cold first. {B} heated a "
     "brick on the engine of the one truck still allowed fuel, wrapped it in a sock and ran it down the ramp to the "
     "clinic every hour. Before long the driver had stopped asking questions and kept a brick ready on the hood. "
     "This morning the driver put out a brick anyway, from habit, and then sat in the cab for a long time. That fuel "
     "was meant for the raids, and when the quartermaster asks where it went, I'm going to say I signed for every "
     "drop."),

    # ---- Seraphites ----
    ("S", "", "THE BOATS CAME IN EMPTY",
     "{A} died in the sick house at dusk, while the fishing boats were coming in with their nets dry. We had already "
     "come home from the raid at midday with less than half a share, so the whole village was waiting on those "
     "boats. {B} was on the stairs from the sick house when the whistle passed the news along, one long note and "
     "nothing after it, which means empty. When {B} went back up, {A} was gone, and an Elder was sitting by the bed "
     "with both hands around {A_his} hand. Tomorrow all of us who can will fast so that the children can eat, and "
     "the day after, I am taking everyone who can stand to the next raid."),
    ("S", "", "{A}'S BOWL AT THE LONG TABLE",
     "We buried {A} this morning, and tonight {B} set out {A}'s bowl in its usual place at the long table. {A} died "
     "of the coughing sickness that the hunger let in, after so many days of the thin shares we have been carrying "
     "home. Nobody told {B} to take the bowl away. {Cook} filled it like all the others, broth with a curl of kelp "
     "and a few shreds of crab. The Elders let it stand until the meal was over, and then the youngest child at the "
     "table carried it away in both hands, very carefully. We are so short of food that I counted the crab in that "
     "bowl, and I am ashamed of it."),
    ("S", "", "KELP BROTH AND A WHISTLE",
     "{A} died this evening, holding a cup of kelp broth that {B} had boiled for a day and a night. Our boats and "
     "our raids have both come home light all week, and the fever found {A} with nothing left to fight it. {B} "
     "boiled the kelp because the Elders teach that the sea feeds the faithful, and strained the green water into a "
     "cup and held it while {A} drank half. {A} could not speak by then, so {A_he} whistled the small two-note call "
     "that means thank you, and {B} whistled it back. Afterwards {B} came down to the landing and asked me why the "
     "sea had given us so little this week. I had no answer, because it was not the sea that came home short, it was "
     "me."),
    ("S", "", "\"A CRAB CLAW\"",
     "{A} died this evening, an hour after asking for a crab claw. An Elder had come to the bed to speak about the "
     "Prophet's teaching on the sea that gives and takes back, and {A} listened politely to all of it. Then {A} "
     "asked for a crab claw to suck on, the way children do. There were none, because the boats and our raids have "
     "both come home light all week, which is why the fever took {A} so easily. After the Elder left, {B} sat by the "
     "bed not knowing whether to laugh or cry, and asked me which. I told {B} to laugh, because {A} would have. Then "
     "I went down to the boats and asked who could go out to the crab pots at first light."),
    ("S", "", "THE SCAR ON A THIN FACE",
     "{A} died tonight, and in the last hour {B} traced the old scar on {A}'s cheek with a fingertip, the one cut at "
     "{A_his} commitment. After weeks of the thin shares we have been bringing home, {A}'s face had sunk so far that "
     "the scar stood up from it like a ridge. {A} let {B} do it. {Medic} had told us that morning it would be soon, "
     "because the fever had gone into {A}'s chest and there was nothing left in {A_him} to fight with. I sat with "
     "them for a while and felt that I shouldn't be there, but I stayed, because I am the reason the shares were "
     "thin."),
    ("S", "", "{A} WENT TO THE EARTH",
     "We buried {A} in the earth this morning, because nobody in the village was strong enough to row {A} out past "
     "the breakers. {A} died two nights ago of a fever that would not have killed a fed body, after ten days on the "
     "short shares our raids have been bringing home. The Elders wanted to give {A} to the sea as the Prophet "
     "taught, but the rowers could barely drag the boats up the beach. So {B} dug the grave on the slope above the "
     "village with a broken hoe and lined it with cut ferns, and the prayer was short because everyone was short of "
     "breath. I believe Her Light understands why it was the earth. I am the one who brought home too little for the "
     "rowers to row."),
    ("S", "", "THE EMPTY JARS",
     "{A} died at first light, after {medic} spent the whole night taking down jars that were already empty. The "
     "fever came after weeks of thin shares from our raids, and the herbs that might have helped ran out long ago. "
     "All through the dark {medic} took the dried jars off the shelf one after another, looked into each one and put "
     "it back with great care, until every jar had been turned. {B} said afterwards that it was a kindness: with "
     "nothing to give, {medic} was giving {A} the hours. Tomorrow I am taking a boat to the north rocks to look for "
     "the herbs myself, because I cannot watch those jars again."),
    ("S", "", "ONE EGG",
     "{A} died this morning, a few hours after {B} climbed the north cliff to bring {A_him} a gull egg. The fever "
     "had been in {A} for five days, and the shares from our raids have been so thin that {A_his} body could not "
     "fight it. {B} went up the cliff alone with a rope round {B_his} waist and a basket on {B_his} back, because "
     "{B} thought an egg might give {A} the strength to get through. {B_He} fell short of the nests twice and came "
     "down with one egg, cracked. {B} held it to {A}'s lips, and {A} swallowed the yolk, said it was salty, slept "
     "and did not wake. Both of {B}'s palms are torn open from the rope, and {medic} has wrapped them. Tomorrow the "
     "boats go out to the gull rocks with nets, and I am going with them."),
    ("S", "", "FISH OIL LAMP",
     "{A} died a little after midnight, soon after the fish oil lamp by {A_his} bed burned out. Any other week the "
     "smell of that lamp would only have made us hungry, but this week our raids brought home so little that {A} "
     "turned toward it and breathed it in as if it were supper. {A_He} had been sick for six days, and the hunger "
     "had left nothing to fight with. {B} saw {A} smelling the lamp and wanted to laugh, and couldn't. When the oil "
     "ran out, {B} sat in the dark holding {A}'s hand and didn't call anyone until morning. Tomorrow the boats go "
     "out for fish, and every fish they bring back goes into a pot, not a lamp."),
    ("S", "", "{B} WAS SERVED FIRST",
     "{A} died yesterday, and tonight at supper the Elder served {B} before anyone else. The Elder carried the pot "
     "to the head of the table, lifted the lid and served the children first, then the old, and then {B}, ahead of "
     "all the rest, which is our way with those who have just lost someone. {A} had been sick for a week, too weak "
     "from the short shares to fight it. {B} held the bowl in both hands and could not lift the spoon. The Elder "
     "waited, and the whole hall waited, and at last {B} ate. There was less in that pot than in any pot this month, "
     "because I turned the crew for home before we had searched the last houses."),
    ("S", "", "{A}'S BOW",
     "{A} died this morning after a month of being too weak to draw {A_his} own bow. The fever came on top of the "
     "hunger, because our raids keep coming back with half shares, and {A} had nothing left. For weeks {A} still "
     "went up the hill with the hunters, carrying the bow with the string slack, and pretended. Today {B} took the "
     "bow down from the peg and found the string stretched and worn, and {B_he} sat by the lamp all evening tying a "
     "new one. Tomorrow {B} goes up the hill with the hunters and {A}'s bow, and I am letting {B} go, because we "
     "need the meat and {B} needs to go."),
    ("S", "", "ONE LONG, ONE SHORT",
     "{A} died in the sick house last night, a breath before {B} reached the bed. The fever lasted six days, and "
     "with the little our raids have been bringing home, {A}'s body was too thin to fight it. There is a whistle on "
     "a nail by the sick house door, and every night {A} blew it, one long note and one short, which means water, "
     "and {B} came every time. Last night it sounded once, very faint, and {B} ran all the way from the drying sheds "
     "and was too late. This morning {B} would not leave the doorway until an Elder led {B_him} away by the arm. I "
     "had {B} working in the drying sheds because we were short of hands, and that is why {B} was so far away."),
    ("S", "", "SALT ON THE SOUP",
     "{A} died tonight, laughing at an old fishermen's joke. Our raids have come home light for days, so there was "
     "nothing to cook but bones, and {B} salted the water until it stung. {A} sipped it and said the whole sea was "
     "in that cup, and laughed, and the laugh turned into coughing that would not stop. {B} held {A_his} head until "
     "it was over. I asked {B} for the rest of the joke so we would have it, and {B} could not remember it."),
    ("S", "", "THE OLD WOMEN KEPT WATCH",
     "{A} died at dawn with {B} and four of the old women of the village around the bed. The women came without "
     "being asked and sat all night with their knitting needles moving, though there was no wool on them, only the "
     "habit of their hands. They hummed one verse of a hymn from the Prophet's teaching, and then the same verse "
     "again. {A} had been sick for days, too weak from hunger to fight it, because our raids keep bringing home half "
     "of what we need. At dawn the needles stopped one pair at a time, and {B} knew before anyone said it. Tomorrow "
     "I will go to the Elders and ask them to open all of the stores, before the hunger takes someone else."),
]

POOLS["fade.starve"] = [
    # ---- any faction ----
    ("*", "Anokid", "THE SNARE LINE",
     "{A} died two nights ago, and this morning we buried {A_him} beside the snare line {A_he} used to run. Since "
     "the raids began coming back light, {A} had gone out every dawn to check the snares, brought back two or three "
     "rabbits most days, skinned them at the trough and handed them to {cook}, and never once sat down to the stew. "
     "{A_He} told everyone {A_he} ate while skinning. {B} noticed that the pelts piled up in {A}'s corner while none "
     "of the meat went near {A_his} mouth, and {B} meant to say something at supper the night {A} didn't come back "
     "from the line. That night {B} went out with a lamp and found {A} lying beside the last snare with a rabbit "
     "still in it. After the burial {B} found a pair of mittens on {A_his} pillow, stitched from the softest pelts, "
     "with {B}'s name scratched into the cuff. {B} hasn't taken them off since. I should have checked who was eating "
     "the rabbits {A} brought home, and I didn't, because I was eating them."),
    ("*", "Anokid", "A WATCH FOR THREE EGGS",
     "{A} died last night, three weeks after {A_he} traded {A_his} wristwatch to a passing trader for three eggs. "
     "Our raids had come back with batteries and bandages and nothing to eat, so {A} boiled all three eggs for {B}, "
     "who had been too weak to work, and drank the crushed shells in water {A_himself}. After that, whenever {B} "
     "asked the time out of habit, {A} held up a bare wrist and said, \"Late enough,\" and {B} laughed every time. By "
     "the end {A_his} wrist was so thin that the watch would have slid off it anyway. {B} got back on {B_his} feet "
     "last week because of those eggs, and {A} never did. Three eggs kept one of them alive, and one good raid would "
     "have kept both."),
    ("*", "Anokid", "THE DRY SPOON",
     "{A} starved, and it happened right next to the stove. Day after day {A} had been asking for every kitchen "
     "shift, and everyone thought it was because the kitchen gets a taste. Tonight, after the burial, {B} picked up "
     "the tasting spoon and looked at it properly for the first time. It was dry, and {cook} says it has been dry "
     "for as long as {A} had those shifts. {A} stood in the steam every day stirring food for the rest of us and "
     "never put a spoonful in {A_his} own mouth, because our raids were coming home light and {A} had decided the "
     "others needed it more. I wrote that kitchen roster every week, and I was glad {A} wanted the shifts."),
    ("*", "Anokid", "RECIPES ON TIN LABELS",
     "{A} died quietly in {A_his} bunk last night, and this morning {B} found the recipes under {A_his} pillow. "
     "Since the stores ran thin, {A} had been writing recipes on the backs of old tin labels with a pencil stub, "
     "stew with dumplings, dried apple cake, bread without yeast, so that {B} would have something to cook when "
     "there was food again. In the evenings {B} read them out loud and {A} corrected the amounts from {A_his} bunk. "
     "All that time {A} was eating less so that there would be more for {B}, and {B} only learned it when {cook} "
     "mentioned that {A} had been sending back {A_his} bowl half full. Tonight {B} sorted the labels into the order "
     "{A} had numbered them and tied them together with string. I'm going to bring home flour and meat so {B} can "
     "cook the first one, and I want to be sitting at that table when {B} does."),
    ("*", "Anokid", "THE FAR END OF THE BENCH",
     "{A} died this afternoon at the far end of the mess bench, where {A_he} had sat every evening since our raids "
     "started coming home short. {A_He} chose that end on purpose, because {cook} ladles from the other one, and "
     "when the pot runs low the bowls at the far end are the ones that come up thin. {B} noticed after a few days "
     "and offered to swap places, and {A} refused and slid even further down. Today {A} put {A_his} head down on the "
     "table after the first spoonful, and {B} thought {A_he} {A_was} only resting. When {B} touched {A_his} "
     "shoulder, {A} was already gone. {B} stayed on the bench beside {A} until {cook} came over with a blanket. I "
     "ate at the other end of that bench every night, and I never once looked at whose bowl was thin."),
    ("*", "Anokid", "A BOOK FOR TURNIPS",
     "{A} died yesterday, two weeks after {A_he} traded the only book {A_he} owned for a sack of turnips. That "
     "paperback had been with {A} since before the outbreak, and {A_he} knew most of it by heart, but the raids had "
     "brought back nothing for days, so {A} sold it at the gate and came back with turnips for {B} and the kids and "
     "none for {A_himself}. To make up for the book, {A} told the story from memory every night after lights out, a "
     "chapter at a time, while {B} and the kids listened from their bunks. Each night {A_he} told a little less, "
     "because {A_he} had to stop and catch {A_his} breath. {A} died two chapters before the end. Today {B} asked "
     "everyone in camp whether they knew the book, and nobody did. I want to know how it ends, but I want {A} back "
     "far more, and turnips are what my raids should have been bringing home in the first place."),
    ("*", "Anokid", "THE CAT AT THE BACK DOOR",
     "{A} died of hunger this week, and every evening since the food got short {A} had carried the better part of "
     "{A_his} bowl out to the stray cat in the woodpile. {B} used to tease {A} about it, because that cat looked "
     "better fed than anybody in {camp}. Nobody knew how much {A} was giving it until the night after the burial, "
     "when the cat was waiting at the back door and the kids told {B} what {A} had been doing. Now {B} goes out "
     "every evening and stands there with the cat for a while. I've put a heel of bread out for it too, and I'm not "
     "telling anyone. If our raids had brought home enough, {A} could have fed the cat and {A_himself}."),
    ("*", "Anokid", "THE JOKES IN THE RATION LINE",
     "Hunger killed {A} last night, and the ration line was quiet this morning for the first time in weeks. Since "
     "our crates started coming back half empty, {A} had stood in that line every evening making jokes about the "
     "food, giving the watery soup the names of fancy dishes and reading the label on a tin of beans out loud like a "
     "menu, so that the kids would laugh instead of staring at the size of their bowls. None of us knew that {A} was "
     "handing most of {A_his} own bowl to the two people behind {A_him} in the line. {B} sleeps on the other side of "
     "{A}'s bunk wall and heard {A_him} being sick at night, and when {B} finally dragged {A} to {Medic}, {A_his} "
     "legs were already swollen with water. Tonight {B} stood in {A_his} place and tried to tell one of the jokes, "
     "and nobody could laugh. I laughed at every one of them, and I never asked why the person telling them was "
     "getting thinner."),
    ("*", "Anokid", "FORTY TURNS OF THE MILL",
     "{A} died this morning beside the hand mill in the storeroom, where {A_he} had been grinding acorns for a week. "
     "Acorn flour was all we had to stretch the stores after three raids came home empty, and {A} took the job "
     "because nobody else had the patience for it, turning the crank in the draughtiest corner of the building from "
     "dawn to dark. The flour went into every bowl in camp, and {A} skipped {A_his} own so it would go further. Two "
     "nights ago {A_his} arm began to tremble on the crank, so {B} took over, and {A} stood behind {B} counting each "
     "turn aloud and stopped at forty, because forty turns make one bowl. {B} turned the mill until dawn while {A} "
     "slept on the sacks, and {A} did not wake up this morning. Nobody had to tell me {A} was working {A_himself} to "
     "death, because I saw {A_him} at that mill every day."),
    ("*", "Anokid", "A TOOTH IN THE BREAD",
     "{A} died this morning, a month after {A_he} left a tooth in the heel of a loaf at supper. {A_He} held it up "
     "and laughed and said it was a very hard loaf, and most of the table laughed along. {B} didn't, because {B} had "
     "seen {A_his} gums bleeding for days. {Medic} told us later that teeth go loose when people live too long on "
     "bread and broth with no fruit or meat, and bread and broth is all our raids have brought home this month. Over "
     "the next weeks {A} lost four more teeth and then stopped eating bread altogether, because chewing hurt too "
     "much. Every evening {B} soaked it in water and fed it to {A} with a spoon. It has been a long time since we "
     "came home with tinned fruit, and I can't remember why we didn't go back for more."),

    # ---- WLF ----
    ("W", "Anokid", "A CARD WITH NO HOLES",
     "{A} starved, and none of us noticed until it was too late. {Cook} punches a hole in your ration card for every "
     "meal, and when {B} went through {A}'s coat this morning for the pocketknife, {B} found the card nearly clean: "
     "a few holes at the top, and then nothing. {A} had been showing the card at the hatch and carrying the bowl "
     "away to give to someone else, probably the kids. {B} stood at the counter and punched out the whole card, hole "
     "by hole, one for every meal {A} missed, and {cook} let {B} do it. There were forty-three of them, forty-three "
     "meals {A} gave away because what I brought home from the raids wasn't enough to go around. Fuck."),
    ("W", "Anokid", "THE OLD HOUND",
     "We buried {A} this morning, and the old hound from the end of the kennel run lay down at the foot of the grave "
     "and would not get up. When the handlers' rations were cut after our raids kept failing, the hound was the "
     "first dog taken off the feed list, because it is too old to work. {A} could not stand hearing it whimper, so "
     "{A_he} scraped a third of {A_his} own bowl into a tin and carried it down to the kennels every evening. The "
     "hound got stronger and {A} got thinner, and nobody put the two together until {A} collapsed on the kennel "
     "steps with the tin in {A_his} hand. {B} carried {A} up to the infirmary and stayed until the end. After the "
     "burial {B} walked the hound back to the kennels and fed it from {B_his} own bowl, and I let {B} do it. A tin "
     "of food a day should never be the difference between living and dying, and it was, because of how little we "
     "brought home."),
    ("W", "Anokid", "THE LAST TOMATO",
     "{A} died this afternoon in the greenhouse behind the east stand, kneeling between two rows of tomato plants. "
     "We came home light raid after raid, so those tomatoes were the only fresh food in the FOB, and the "
     "quartermaster had posted a notice that anyone caught eating from the greenhouse would lose a week of rations. "
     "{A} worked that detail for nine days and picked every ripe tomato for the infirmary without eating a single "
     "one, even when {A_his} hands shook so badly that {A_he} dropped them in the dirt. {B} found {A} slumped over a "
     "full basket and ran {A_him} to {Medic}, but it was too late. Afterwards {B} took the basket to the "
     "quartermaster's desk and tipped it out across the ration ledger. The notice was meant for thieves, not for a "
     "starving person picking food for the sick, and I never told {A} the difference. That one is on me."),
    ("W", "Anokid", "ISAAC CAME DOWN TO THE BUNKS",
     "{A} died of hunger before dawn, and Isaac came down to our bunks this morning, which he almost never does. He "
     "stood at the foot of {A}'s bed with his cap in both hands and told {B} that he would have fed {A} if the FOB "
     "had anything left to feed people with. We came home short from the last raids, and the stores have been bare "
     "for days. {B} had been sitting on the end of that bed since {A} died, and when Isaac held out his hand, {B} "
     "took it and could not let go, so he stood there and let {B} hold on. Half the camp says Isaac doesn't care "
     "about anyone below the rank of sergeant, so I'm writing down that he cared about {A}. It doesn't change the "
     "fact that my crews brought home nothing four times running, and that is mine to fix, not his."),
    ("W", "Anokid", "THE BOWL BEHIND THE POT",
     "{A} died last night, and only then did {B} tell me where {A}'s supper had been going. {Cook} had kept a bowl "
     "behind the big pot for {A} every evening, because {A} would not take food in front of people, and {A} carried "
     "it out under {A_his} coat. {B} followed {A} once, down into the tunnels under the south stand, and saw {A} "
     "hand the bowl to an old man who used to work on the wall crews until a fall crushed one leg and the "
     "quartermaster took away the ration card. For three weeks, while our raids came home light, {A} fed the old man "
     "and ate nothing {A_himself}. {B} promised to keep it quiet so the old man would not be thrown out, and kept "
     "that promise until {A} was dead. Tonight {B} carried the bowl down to the tunnels in {A}'s place. I'm taking "
     "the old man's card to the quartermaster in the morning. {A} should never have had to choose between that bowl "
     "and {A_his} own life, and with full raids {A_he} wouldn't have."),
    ("W", "Anokid", "WEIGHING DAY",
     "{A} died of hunger last night, and every weighing day {B} watched the needle drop. The clinic weighs everyone "
     "on Fridays, and {A} made a game of it, standing on one toe on the scale as if that would help. {Medic} wrote "
     "the number down and folded the page so {A} couldn't read it. Last Friday the needle hardly moved, and {A} "
     "stepped off and bowed to the line, and {B} laughed because everyone else did. Our raids have come back short "
     "again and again. Today I asked {medic} for those numbers, and {A} lost a third of {A_his} weight while I was "
     "telling everyone we were managing."),
    ("W", "Anokid", "THE SCOPE FOR A LOAF",
     "{A} died in {A_his} sleep last night, four days after {A_he} traded the scope off {A_his} rifle for a loaf of "
     "dark bread. Nobody on our side of the stands shot better than {A}, but the last raids brought home nothing, "
     "and {B} had a cough that would not settle, so {A} took the scope down to a trader in the tunnels and gave the "
     "whole loaf to {B}. {B} tore it in half and tried to make {A} eat the other half, and {A} said iron sights were "
     "good enough for anybody and pushed the bread back into {B}'s pack. This morning {B} found that half loaf "
     "there, gone hard. All afternoon {B} has been cleaning {A_his} bare rifle. The best shot we had sold {A_his} "
     "scope for bread because my raids couldn't put flour in the stores, and I have to live with that."),
    ("W", "Anokid", "THE EXTRA BOWL FOR DIGGING",
     "{A} died at the bottom of a latrine trench this afternoon, with the shovel still in {A_his} hands. The "
     "quartermaster gives an extra bowl for every digging shift, and once our raids started coming back empty, {A} "
     "signed up for every shift there was and carried the extra bowl to {B} each time, still warm, because {B} has "
     "been sick since the fever in the east block. {B} ate it and never asked where it came from. Around noon the "
     "crew saw {A} sit down in the trench and left {A_him} to sleep, because everyone on that detail is worn out. "
     "When they called {A} for supper, {A_he} did not get up. {B} keeps saying {B_he} should have asked about the "
     "bowls, and I keep telling {B} it isn't {B_his} fault. It's mine. My raids brought home so little that a sick "
     "person was eating a dying person's food, and only one of them knew it. Shit."),
    ("W", "Anokid", "AWAY FROM THE SMELL OF THE KITCHEN",
     "{A} was found dead this afternoon in the top row of the east stand, where {A_he} had gone every day at supper "
     "time for two weeks. {A_He} told {B} it was the only place in the FOB where you cannot smell the mess hall, and "
     "that the smell of other people's soup was worse than the hunger. Since the raids started failing, {A} had been "
     "giving {A_his} bowl to the kids in {B}'s block, and {A_he} climbed the stands so nobody would see {A_him} not "
     "eating. {B} went up with {A_him} once and said you can see the whole harbour from up there. Today {B} climbed "
     "up at supper with a bowl for {A} and found {A_him} sitting against the railing, dead. {B} carried {A} down all "
     "those steps on {B_his} back and would not let anyone help. Nobody here should have to hide at the top of the "
     "stands to get away from the smell of food, and the reason {A} did is that I keep coming home short."),
    ("W", "Anokid", "A DIRECT ORDER",
     "{A} died this evening, a day after the sergeant gave {A_him} a direct order to eat. For two weeks {A} had been "
     "giving {A_his} rations to the scouts, because our raids were coming home light and {A} thought the people who "
     "go out needed food more than someone who stays at the FOB mending gear. The sergeant saw {A_his} belt pulled "
     "to the last hole, made {A} stand at attention and eat a full bowl, fast, while everyone watched. {A} finished "
     "every scrap, then went behind the mess hall and threw it all up against the wall, because {A_his} stomach "
     "could not take it any more. {B} held {A_his} shoulders through all of it and then sat beside {A_him} in the "
     "infirmary until {A} went quiet this evening. The sergeant came to the infirmary door twice and went away both "
     "times. That bowl came a week too late, and there was no bowl a week earlier because my raids kept coming home "
     "with crumbs. Fuck."),

    # ---- Seraphites ----
    ("S", "Anokid", "THE FISH HEADS",
     "{A} died of hunger in the night, in the drying shed where {A_he} had been sleeping to stay close to the catch. "
     "For three weeks, ever since our raids began coming home with half shares, {A} had taken only the heads and "
     "bones from the gutting table, the parts the village throws to the gulls, and boiled them into a grey broth so "
     "that the good fish could go to the families. {A_He} called the heads the best part and laughed when people "
     "pulled faces. {B} believed {A_him} at first. Last week {B} found {A} curled up on the floor of the shed with "
     "both arms around {A_his} stomach, and from then on {B} carried a proper piece of fish to {A_him} every "
     "evening, but by then {A} could keep down only a few mouthfuls. After {A} died, {B} gutted the whole morning "
     "catch alone, without once looking up, until an Elder took the knife out of {B_his} hand. We let {A} eat the "
     "scraps because arguing with {A_him} was harder than letting it go, and I was the one who decided that."),
    ("S", "Anokid", "THE CRAB TRAPS",
     "{A} died late last night with {B} holding {A_his} hands. Once the boats became the only food we could count "
     "on, {A} worked the crab traps at every low tide, hauling them up off the rocks bare-handed, and every crab "
     "went into the village pot. At supper {A} carried {A_his} own bowl to the children's end of the table and "
     "tipped half of it into theirs. The other day {B} found {A} on the rocks, too weak to pull the last trap, with "
     "{A_his} fingers split and bleeding and so stiff that they would not open. {B} carried {A} home and spent the "
     "last two nights rubbing those hands and spooning broth that {A} could no longer swallow. The trap crew goes "
     "out at the next low tide one person short. The children ate well this month because of {A}, and I never asked "
     "what it was costing until it was too late."),
    ("S", "Anokid", "THE BREAD BROKEN TOO SMALL",
     "{A} died in the prayer house last night, and the Elders buried {A_him} this morning on the hill above the "
     "boats. The Prophet taught that bread is blessed when it is broken and shared, and since our raids began "
     "bringing home half shares of flour, {A} had been the one who broke the loaves at the long table. {A_He} broke "
     "them into so many pieces that everyone got a mouthful and {A_his} own piece was a crumb or nothing at all. {B} "
     "argued with {A_him} at every meal, and {A} only smiled and broke the next loaf finer. At the burial the Elders "
     "broke a loaf over the grave, as is right, and {B} could not take a piece. I took mine and could not swallow "
     "it. The teaching is about sharing, not about giving yourself away until nothing is left, and it was our empty "
     "raids that made the loaves that small. Tomorrow I break the bread myself, and {B} gets a proper piece."),
    ("S", "Anokid", "KELP ON THE LINES",
     "{A} died of hunger this morning, after a month of hanging kelp on the drying lines for the sick house and "
     "eating none of it. Every day {A} hung long green ribbons of it on the lines and turned them until they "
     "stiffened with salt, and every day {A} said the sea would provide. It did provide, for everyone else. Our "
     "raids have come home light for weeks, and {A} gave {A_his} share to whoever looked weakest. This morning {B} "
     "took down the last ribbon {A} hung, and it broke apart in {B_his} fingers. Her Light, forgive us for letting "
     "{A} give it all away while we watched."),
    ("S", "Anokid", "THE HAMMER STOPPED",
     "{A} died of hunger on the beach this afternoon, with the hammer still in {A_his} hand. All day {A} had been "
     "nailing new rails onto the fish racks, skipping the noon meal as {A_he} had for weeks, because our raids have "
     "been coming home light and {A} wanted the children to have {A_his} share. The whole village had learned to set "
     "its work by the sound of that hammer. {B} heard it from the boats, and then didn't hear it, and rowed in and "
     "ran up the sand. {A} was lying in the shavings, and the handle was still warm. I heard the hammer stop too, "
     "and I thought {A} had finally gone to eat."),
    ("S", "Anokid", "SEA BEET ON THE BLUFF",
     "{A} died this morning up on the bluff, beside the sea beet bed {A_he} had dug in the thin soil there. Our "
     "raids had brought back so little grain that {A} decided the village needed food that grows without us, so day "
     "after day {A_he} traded {A_his} own share of dried fish to the fishermen for seed and carried baskets of "
     "rotting seaweed up the path to feed the ground. {A_He} lived on kelp broth and nothing else. {B} only found "
     "out when {A} fainted on the path and {B} lifted {A_him} and felt how little there was left of {A_him}. The "
     "beet came up green last week, and {A} would not pick a single leaf because it was not ready yet. Since dawn "
     "{B} has been on the bluff pulling weeds out of that bed with bare hands. The Elders say the first leaves will "
     "be eaten at the burial. I would rather {A} had eaten the fish."),
    ("S", "Anokid", "THE LOUDEST VOICE AT SUPPER",
     "{A} died before evening prayer, and tonight the hall had to start the hymn without {A_him}. For two weeks {A} "
     "had led the singing at the long table louder than anyone, and the noise covered the fact that {A_his} bowl "
     "went back to the cookhouse untouched, because {A} was passing {A_his} share down the bench to the children "
     "while the raids kept bringing home half of what we need. {B} was the one who noticed that the voice was too "
     "loud. When {B} went to the Elders, they ordered {A} to eat, but by then {A_his} stomach could not hold more "
     "than a few spoonfuls. Tonight {B} stood up to begin the hymn as {A} always did, sang the first line and sat "
     "down again with both hands over {B_his} face. We finished it for {B}. Tomorrow I sit beside {B} at the long "
     "table and watch every spoonful go in."),
    ("S", "Anokid", "THE ELDER ASKED THREE TIMES",
     "{A} died tonight in the infirmary, two hours after an Elder made {A_him} eat in front of the whole table. For "
     "days {A} had answered yes whenever anyone asked if {A_he} had eaten, because the raids have filled only half "
     "the cookhouse pots and {A} wanted the children to have the rest. Tonight the Elder asked three times, and the "
     "third time put the bowl into {A}'s hands and stood there until the spoon went up. After three mouthfuls "
     "{A_his} body threw the food back up, because it had been empty too long. {B} carried {A} to the infirmary and "
     "held a cloth to {A_his} mouth while {Medic} worked. The Elder wept at the table in front of everyone, which I "
     "have never seen an Elder do. I had watched {A} pass {A_his} bowl along the bench at least twice this week, and "
     "I let it go because I was hungry too."),
    ("S", "Anokid", "THE UNRAVELLED SWEATER",
     "{A} died of hunger this morning, and {B} was wearing the mittens {A} knitted from {A_his} own sweater. For "
     "weeks {A} had unpicked that sweater row by row to knit mittens for everyone on the cliff watch, and went about "
     "in a blanket telling anyone who asked that it was the new fashion. {A} did the same thing with food. Whenever "
     "our raids came home light, {A} took the smallest share and gave half of it to the children, and nobody stopped "
     "{A_him}, because nobody noticed. {B} has not taken the mittens off since this morning. I am angry at {A} for "
     "it, and ashamed that I am angry, because I am the one who brought home too little to share."),
    ("S", "Anokid", "ONE OAR SHORT",
     "We lost {A} in the night, and this morning {A_his} place at the oars was empty. Every day {A} had rowed with "
     "the dawn crew, even after {A_his} arms got too thin to pull properly, because the fish are what keeps the "
     "village fed when the raids come home without grain, and {A} would not let the boat go out short-handed. For a "
     "week the rowers on {A_his} side had been pulling harder to cover for {A_him}. Today we went out one oar short "
     "and came back with half a catch. I saw how weak {A} had become, and I let {A_him} keep rowing because we "
     "needed the fish."),
]

POOLS["lone.starve"] = [
    # ---- any faction ----
    ("*", "C Anokid", "THE CLEAN PLACE",
     "{A} died this morning, and at breakfast {C} noticed the clean place on the table where {A} used to sit. Every "
     "other place had crumbs or a ring from a cup, but {A}'s place has never had any, not once in all the weeks {A} "
     "sat there, because {A} licked every crumb off the plate and then off the table. Nobody had ever noticed what "
     "wasn't there. {C} started to wipe it with a sleeve, then stopped halfway. I didn't wipe it either, and I sat "
     "down in that place tonight so it wouldn't be empty."),
    ("*", "C Anokid", "A COAT TOO BIG",
     "{A} died of hunger in the night, and this morning {C} took {A}'s coat off the nail to give to whoever was "
     "coldest. The sleeves came down past {C}'s knuckles, and the belt had been pulled round twice and fastened with "
     "a nail through a new hole. That coat fitted {A} when {A} came to us. {C} tried to remember when it had stopped "
     "fitting and couldn't, and that is what upset {C} most, because all of us walked past {A} in that coat every "
     "day and nobody said a word about it. The raids have come home light for days now. My own belt is two holes "
     "tighter, and I'm the one who decides where we raid."),
    ("*", "C Anokid", "THE TIN OF PEARS",
     "{A} died of hunger this morning, and this afternoon {C} found the last tin of pears in the cupboard, still "
     "sealed, with the label gone soft. {A} worked in the kitchen and knew exactly where it was, and never touched "
     "it, because {A} was saving it for a bad day. {C} opened it at the long table at supper and cut every slice "
     "thin, so that everybody in the mess got one. Nobody ate quickly. {A} starved two rooms away from a tin of "
     "pears, and I still wanted to bolt my slice."),
    ("*", "C Anokid", "WHO PASSED THE PLATE",
     "{A} died this morning, and by supper people were already talking about {A} as a lesson, the one who gave too "
     "much away. {C} listened to it for a while and then asked, loudly enough for the whole table, who had last "
     "passed {A} a plate, and how long {A} had sat there with nothing on it. The spoons stopped. Nobody could "
     "answer. It should have been me who asked."),

    # ---- WLF ----
    ("W", "C Anokid", "THE MESS SERGEANT STOOD UP",
     "{A} died of hunger this morning, and at supper the mess sergeant came out from behind the counter, which I "
     "have never seen happen before. The sergeant walked to {A}'s empty place at the end of the bench and stood in "
     "front of it with the ladle held across the chest like a rifle on parade. Nobody laughed. {C}, who shared a "
     "bunk wall with {A} and barely spoke to {A}, stood up and took {C_his} cap off. Then half the mess did the "
     "same. That sergeant cut the rations twice this month on my numbers, because my raids came home short. I took "
     "my cap off too."),
    ("W", "C Anokid", "THE YOUNG DOG WOULD NOT EAT",
     "{A} died of hunger this morning, and since then the young dog that followed {A} everywhere has refused its "
     "bowl. Even on half rations {A} slipped that dog a spoonful from every meal, and the handler pretended not to "
     "see. Today the dog lay at the kennel door with its nose on its paws and would not touch the food. {C} was "
     "angry about the waste at first and said so loudly, and then went into the kennel and sat down on the floor "
     "beside it. After an hour the dog took a mouthful from {C}'s hand, then another. The handler doesn't know that "
     "{C} fed it from the kennel stock, and I'm not going to tell."),
    ("W", "C Anokid", "THE RATION CARD",
     "{A}'s ration card went to the newest recruit this afternoon, a few hours after {A} died of hunger in the east "
     "bunkroom. The quartermaster handed it over at the hatch, and the recruit would not take it, and stood holding "
     "the clean card at arm's length as if it had been taken off the body. {C} was next in the line, took the card "
     "out of the quartermaster's hand and pushed it into the recruit's fist. \"That's what it's for,\" {C} said. The "
     "recruit used it for supper and then cried into the bowl in front of everyone, and {C} stood beside the bench "
     "until the bowl was empty. If the next raid comes home short too, that card won't be the last one we hand on."),
    ("W", "C Anokid", "THE LOCKER FULL OF BISCUITS",
     "{A} died of hunger this morning with eleven packets of biscuits in {A_his} locker. {C} and I cleared the "
     "locker this afternoon and found them stacked at the back behind a spare shirt, still sealed, each one with a "
     "name written on it in pencil: the names of the kids in the east tunnels. {A} had been drawing biscuits with "
     "{A_his} ration card every distribution and not eating a single one, saving them for the kids in case the food "
     "ran out completely. {C} took the packets down to the tunnels tonight and gave each kid the one with the right "
     "name on it. {A} died with food in reach because {A} thought the kids needed it more, and on the rations my "
     "raids have brought home, {A} was probably right."),

    # ---- Seraphites ----
    ("S", "C Anokid", "THE OAR",
     "{A} died of hunger in the night, and this morning the boat went out with {A}'s oar lying in the bottom. Nobody "
     "wanted to be the one to pick it up, so we rowed on four oars and went round in a slow curve away from the kelp "
     "beds. After a while {C} reached down, took the oar and fitted it into the lock. The grip is worn into two pale "
     "hollows from {A}'s hands, and {C} looked at them for a moment before putting {C_his} own hands into them. We "
     "made the catch, and tonight the whole village eats, one day too late for {A}."),
    ("S", "C Anokid", "THE ANSWER AT PRAYER",
     "{A} died this morning, and at evening prayer the third answer did not come. At our table each of the faithful "
     "answers the Elder's blessing in turn, and {A}'s answer, soft and a little flat, always came third. Tonight "
     "there was only silence after the second voice, and the Elder waited. Then {C} said the words in {A}'s place, "
     "and the whole table turned to look, and the Elder nodded and let the next one go on. {A} had been giving the "
     "children half of every meal for two weeks, and none of us asked why that voice was getting weaker."),
    ("S", "C Anokid", "A WEEK LATE FOR THE SERMON",
     "{A} died of hunger this morning, and at evening prayer the Elder preached that sharing does not mean giving "
     "away everything you have. For two weeks {A} had been giving half of every meal to the children in the next "
     "bed, and the Elders knew it and praised it in this same hall. Tonight the Elder said it plainly, looking at "
     "every face in the village. {C} sat at the back with both hands gripping the bench and left before the last "
     "prayer. It was the truest thing said in that hall in weeks, and it came one week too late for {A}. I am angry, "
     "and I think I have the right to be."),
    ("S", "C Anokid", "THE NET NEEDLE",
     "{A} died of hunger this afternoon at the drying frame, with the net needle still pushed through the "
     "half-mended seine and the last knot not yet pulled tight. {A} had been mending that net for three days, "
     "slowly, because {A_his} hands had started to shake. At dusk {C} sat down at the frame without being asked, "
     "pulled the knot tight and finished the row the way {A} would have, and then the next row, and the next. By "
     "dark the net was whole. It goes out with the boats at dawn. If it comes back full, I will stand up at prayer "
     "and say whose net it is."),
]

POOLS["fade.starve.kid"] = [
    ("*", "Akid kin", "I ATE, WRITTEN IN THE ASH",
     "{A} died this afternoon, and afterwards {B} learned that {A} had not eaten for three days. Every evening that "
     "week {A} wrote I ATE in the ash on the hearthstone with one finger, in big uneven letters, so that {B} would "
     "see it when coming in from the work detail and stop worrying. {B} saw it every night and believed it. Today "
     "one of the other children told {B} that {A} had been leaving {A_his} bowl outside the door of the sick room, "
     "because the old people in there were getting so little since our raids came back short. {B} went to the "
     "hearth, rubbed the last I ATE out with {B_his} sleeve, and sat down with both hands in the ash. A child lied "
     "in the ash so that old people could eat, and the only reason anybody had to choose is that I came home light."),
    ("*", "Akid chi", "THE PEBBLE SWEET",
     "{A} died this morning in {B}'s arms, with a smooth pebble in {A_his} hand. For the last two weeks {A} had kept "
     "that pebble in one cheek and called it a sweet, because sucking on it made {A_his} mouth feel less empty, and "
     "our raids had not brought home anything a child could call a treat in over a month. {B} played along and "
     "pretended to be jealous, and {A} let {B} hold the sweet for a moment, very seriously, and then took it back. "
     "The pebble is in {B}'s pocket now. Real sweets were my job to bring home, and real food before that."),
    ("*", "Akid kin", "THE LULLABY SUNG BACK",
     "{A} died in the night, and the last thing {A} did was sing {B}'s lullaby back to {B}, thin and off the note, "
     "with the words wrong in two places. {B} had sung it to {A} every night since the hungry weeks began, so that "
     "{A} could sleep through the ache, and {B} never once corrected the words. Today at the burial {B} sang it the "
     "way {A} sang it, wrong in the same two places. I led the raids that made those weeks hungry, and I sang along."),
    ("*", "Akid sib", "THE BELT AND THE BOOTLACE",
     "{A} was buried this morning, and at the grave {B} tied {A}'s bootlace round {B_his} own wrist. For four weeks "
     "{A} had been wearing {B}'s old belt, and when {A} got so thin that even the last hole hung loose, {B} wrapped "
     "the belt twice round {A_his} middle and tied it off with that bootlace. {A_He} {A_was} proud of the extra "
     "length and called it a sailor's rope in front of the whole mess hall. Our raids came home short every week of "
     "that month. I saw {B} tie the lace and turned away so {B} could cry without anyone watching, and I can't stop "
     "thinking about how thin a child has to get before a belt goes round twice."),
    ("W", "Akid kin", "THE THICK END OF THE POT",
     "{A} died in the infirmary this afternoon, with {B} asleep in the chair beside the cot. For two weeks {cook} "
     "had been ladling {A}'s bowl from the very bottom of the pot, where the soup is thickest, and winking over the "
     "counter as if it were a secret between them, because after the raids we lost the kids were getting the same "
     "thin soup as everyone else. The bowl was never full, but it was the best one in the mess hall. {B} carried it "
     "to {A}'s bunk every evening, and {A} ate a few spoonfuls for {cook}'s sake and then pushed it away, because "
     "{A_his} stomach could no longer hold more. Tonight {cook} came to the infirmary, stood at the foot of the cot "
     "for a long time, and then went back to scrub the empty pot. I should have brought home enough that the thick "
     "end of the pot was nothing special. Damn it."),
    ("W", "Akid chi", "THE PUP ON THE BLANKET",
     "{A} died in the night with the kennel pup asleep against {A_his} side. For the last week the handlers had let "
     "the pup sleep on {A}'s blanket, because the pup gave off heat and {A} had grown so thin that {A_he} shivered "
     "under two blankets. {A} saved crumbs for it from {A_his} own bowl, which were the only crumbs anybody had "
     "after the raids we lost, and the pup licked {A_his} empty pocket for more. {B} lay in the next bunk listening "
     "to the two of them breathe, and sometime before dawn there was only one breath. This morning {B} carried the "
     "pup back to the kennels and then sat on the kennel floor for an hour. A child was sharing crumbs with a dog "
     "because we gave that child almost nothing, and I am the one who leads the raids."),
    ("W", "Akid sib", "A RATION CARD FULL OF STARS",
     "{A} starved to death last night, and all day {B} has carried {A}'s ration card in {B_his} coat pocket. The "
     "quartermaster had drawn a small pencil star on that card every time {A} came to the hatch, because {A} liked "
     "stars, and by the end the card was covered in them. {A} showed it to everybody in the mess line. Every one of "
     "those stars stood for a bowl that was half what a child needs, because our raids have come home light for most "
     "of this month. At supper tonight {B} took the card out, looked at it and laid it face down on the table. The "
     "quartermaster asked me afterwards if the stars should go on for the next kid in line. I said yes, knowing that "
     "a star is not food."),
    ("S", "Akid kin", "SEA GLASS FOR A HERRING",
     "{A} died in the night, two days after {A_he} carried a herring home to {B} from the pier in both hands. "
     "Earlier that week {A} had spent a whole afternoon collecting sea glass on the beach and took it to the "
     "fishermen to trade for a fish, the way grown people trade, because {A} had heard {B} tell an Elder that {B_he} "
     "had not eaten in two days. The fishermen kept straight faces and gave {A} the best herring in the boat. {B} "
     "cooked it and made {A} eat half, but {A} had been going without for weeks, giving {B} {A_his} bread while the "
     "raids brought home almost no grain. {Medic} says {A_his} heart was too weak by then. The fishermen came to the "
     "burial with the sea glass wrapped in a cloth and asked {B} to keep it. I owe this village better raids than "
     "the ones that made a child trade glass for a fish."),
    ("S", "Akid chi", "THE ANEMONES",
     "{A} died at the tide pool this afternoon, leaning against {B} on the rocks. At every low tide for two weeks "
     "{A} had gone down to watch the anemones open and close, and kept saying they were eating well, because they "
     "caught something every time the water came in. {B} knelt beside {A} every time and agreed. Today {A} said, "
     "\"Tomorrow we'll eat well too,\" in the voice the children use for prayer, and then leaned into {B} and did not "
     "get up again. The raids had brought almost nothing home to the village that week, and the children's bowls "
     "were the first to shrink. {B} sat on the rocks holding {A} until the tide came over the pool, and I waded out "
     "and brought them both home. The village needs a full share from me, and it needs it before another child sits "
     "watching animals eat."),
    ("S", "Akid sib", "A WHISTLE EVERY HOUR",
     "{A} died before dawn, while {B} was out at the nets. In the last days {A} was too weak to leave the bunk, so "
     "every hour {A} whistled the short call the fishermen use to say I am here, and {B} whistled back from wherever "
     "the work was, the nets, the drying racks, the landing, so that {A} would never have to wonder if anyone was "
     "near. This morning {B} came in and found {A} gone, then went straight back out to the racks and kept whistling "
     "the call every hour all day, to nobody. I let {B} go on, because stopping {B_him} seemed worse. {A} grew that "
     "weak because we brought so little grain home this month, and what the village could give its children was not "
     "enough."),
]
