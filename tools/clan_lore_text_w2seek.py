"""Wave-2 clan lore text: seekers (arrive, ask, find dead, find turned) and week beats 2..12."""
POOLS = {}

POOLS["seek.arrive"] = [
    ("*", "", "PENCIL LINES ON A DOOR FRAME",
     "{A} joined us today and laid a plank on the supper table before eating anything. It's a strip of door frame "
     "sawn out of {A_his} old home in {A_from}, covered in pencil lines that climb the wood in pairs, one for {A} "
     "and one for {A_his} {Q_rel}, {Q}, year after year, until the pairs stop. {A} asked everyone at the table to "
     "look at the top line and think hard whether they had met anyone about that height with {A}'s chin and {A}'s "
     "way of standing. Three people said maybe, and none of them was sure. {A} went to bed with the plank under "
     "{A_his} arm. Three maybes is more than {A} had this morning, and tomorrow I'll walk {A} round to each of them "
     "again."),
    ("*", "", "ONE STROKE OF THE BELL",
     "{A} rings a brass bell the size of a fist once at dusk, outside the gate, so that anyone who knows the sound "
     "can find {A_him}. It hung over the door of the shop where {A} and {Q} worked the counter together, and {A} "
     "believes {Q} would know it from a long way off. On the third evening the sentry went out to stop it, because "
     "noise brings the infected to the fence and everybody knows it. They argued at the gate until {A} agreed to one "
     "stroke a night and no more. I count the stroke every evening now, and afterwards I listen at the fence for "
     "anything coming."),
    ("*", "", "THE SCARF THAT KEEPS GROWING",
     "{A} knits by the fire every evening, one row a night, with grey wool unpicked from three old jumpers, and the "
     "scarf is longer than a doorway now. \"It's for {Q},\" {A} said. \"{Q_He} always had a cold neck.\" Nobody asked "
     "how long it will go on. By the second week people were bringing {A} dropped stitches to fix and spare balls of "
     "wool, and tonight I unravelled one of my two socks for it."),
    ("*", "", "LABELS IN THE STOREROOM",
     "{A} joined us today and spent the whole afternoon reading labels in our storeroom, because {A_his} {Q_rel}, "
     "{Q}, used to pack crates for traders and wrote on everything. {Q}'s handwriting slants backwards and crosses "
     "every seven, so {A} went through every tin, crate and box with writing on it, holding each one up to the lamp. "
     "None of it was {Q}'s. Then {A} restacked the whole room, more neatly than it has ever been, to thank us for "
     "letting {A_him} in. This week I've asked everyone who trades with us to bring {A} anything with backwards "
     "writing on it."),
    ("*", "", "TOO MUCH GARLIC",
     "{A} has cooked {Q}'s soup every day this week, in the same dented pot and with far too much garlic, because "
     "{A} says that if {Q} is anywhere downwind, that smell is how {Q_he} would find us. {A} carries a bowl round to "
     "anyone who will sit, and stands over them until they've tasted it. Then the garlic ran out, and {cook} traded "
     "two tins of beans to a passing trader for more. Two tins we can't spare, for soup, and I signed for them "
     "myself."),
    ("*", "", "A RIDDLE WITH A STUPID ANSWER",
     "{A} asks every stranger at the gate the same riddle, one from {A_his} childhood with a stupid answer, because "
     "only {Q} would give the stupid answer instead of the clever one. Most people guess something clever, and {A} "
     "thanks them politely and lets them through. Before long the kids had it by heart and were running to the gate "
     "to try it on the traders themselves, wrong answers and all. This morning a trader with a cart of salt got "
     "asked the riddle four times in a row, turned the cart round and left without trading. We needed that salt. I "
     "told the kids to stop and told {A} to keep going."),
    ("*", "", "BEANS BY THE FENCE",
     "{A} dug a strip along the fence and planted beans in it, in ground the gardeners gave up on because the wall "
     "shades it all day. \"If {Q} comes, there should be something to eat,\" {A} said, and waters them every evening "
     "from a tin cup, kneeling, one plant at a time. Nobody had the heart to tell {A} the beans won't take there. A "
     "week on, {cook} goes out with a cup of water too when nobody is around. Those beans came out of the seed we "
     "were keeping for the main beds, and I haven't reported it."),
    ("*", "", "EVERY FACE UNDER EVERY HOOD",
     "{A} joined us today and spent the whole afternoon at the gate looking at faces. {A_He} lost everyone {A_he} "
     "had in {A_from} and won't say their names yet, but {A_he} {A_is} sure that at least one of them is still "
     "alive. So while our raid crew came back and the traders came through, {A} looked under every hood, one face at "
     "a time, as slowly as somebody counting change. When a stranger looked back, {A} nodded an apology and moved on "
     "to the next one. At dark the guard had to ask twice before {A} heard and came inside. I'm putting {A} on the "
     "gate watch tomorrow, because {A_he} will stand there anyway and might as well get a meal for it."),
    ("*", "", "THE DAY IT WENT WRONG",
     "{A} told the whole table tonight how {A_he} lost {Q}, all of it, flat, with the street names: the corner, the "
     "bus shelter, the crowd running, the moment their hands came apart. Then {A} said, \"That's all I have,\" and "
     "picked up a spoon, and couldn't get it to {A_his} mouth without spilling. The oldest hand pushed a loaf across "
     "the table. \"Tell it again tomorrow,\" the old hand said. \"It gets easier to say.\" I told my own story at that "
     "table once, a year ago, and I haven't managed it since."),
    ("*", "", "THE REGISTER OF THE DEAD",
     "{A} asked {medic} for the register on {A_his} first morning here, the book where every body brought into camp "
     "goes down with its marks, teeth and boots. {Medic} turned the book round on the table, and {A} went through "
     "every page with one finger, forty-one entries, slowly, mouthing the descriptions. The person {A_he} {A_is} "
     "looking for was not in it. {A} closed the book carefully and thanked {medic} for writing them all down, and "
     "{medic} had to go out into the yard for a while after that, because in two years of keeping that book nobody "
     "had ever thanked anyone for it. Eleven of those forty-one are people I sent out on raids. I didn't need the "
     "register to remember them."),
    ("*", "", "THE OTHER ONE WITH THAT NAME",
     "One of the newcomers this week has the same name as {Q}, and {A} went to find them first thing and stood in "
     "front of them until they said, kindly, \"Not me. Sorry.\" {A} said that was fine. But whenever someone shouts "
     "that name across the yard, {A} looks up before anyone else does, and so do I now."),
    ("*", "", "QUARTER PAST FOUR",
     "{A} has a wristwatch with a dead battery, the hands stopped at the minute {A} and {Q} were parted, and {A} "
     "winds it every morning anyway. When {cook} asked the time, {A} said \"Quarter past four\" without looking. "
     "Within the week the gate guards were saying it to each other at the change of watch. I caught myself saying it "
     "this afternoon, and I couldn't tell you whether I meant it as a joke."),
    ("*", "", "MENDING FOR NAMES",
     "{A} had nothing to trade but a needle, so {A} sits by the fire every evening and mends whatever people bring, "
     "a split glove, a torn sleeve, and the price is a name, any name, or any scrap of news that might lead to {Q}. "
     "A week in, there's a heap of mended clothes by {A}'s bunk and a list of fourteen names, and none of them is "
     "the right one. {A} read the list out at supper with a perfectly straight face. \"A good start,\" {A} said. I "
     "paid for a mended glove with a name I already knew was useless, and I feel guilty about it."),
    ("*", "", "THE HIGH PLACES",
     "{A} drew for the scouts every place {Q} might go when frightened: the library roof, the water tower, the old "
     "church with the bell. {A} says {Q} has climbed when afraid for as long as {A} can remember. One scout circled "
     "the water tower, because it stands on the road the {enemy} watch and nobody has been up it. That road will "
     "have to wait until after the next raid, when I have people to spare. I told {A} two days, and I'm keeping to "
     "it."),
    ("*", "", "TEN WORDS IN CHARCOAL",
     "{A} wrote ten words in charcoal on the common room wall on {A_his} first night here: the name of the person "
     "{A_he} {A_is} looking for, where they were last seen, and how long ago. {A_He} left the charcoal on the sill "
     "underneath. By the end of the week there were eleven more lines under it, other people's ten words for their "
     "own missing, and {A} stood in front of the wall at supper with a bowl in each hand and read every one of them. "
     "Nine of those people I had no idea were looking for anyone. I wrote my own line tonight, under {A}'s, and I'm "
     "keeping the name out of this journal."),
    ("*", "", "LOOK AT THE FACES",
     "{A} told the whole table at breakfast that {A_his} {Q_rel}, {Q}, is out there somewhere, and that {A_he} "
     "{A_is} not asking us for food or for a search, only for us to look at faces. {A} had come in the night before "
     "and eaten without a word to anyone, so the table went still. By evening the gate guard had made two traders "
     "lower their hoods, and the kids were following strangers along the fence to get a look at them. {A} went round "
     "after supper and thanked each of them by name, even the kids. Tomorrow we raid, and I'll be looking at the "
     "faces of the {enemy} too, and I don't know what I'll do if one of them is {Q}."),
    ("*", "", "WHICH NICK",
     "{A} joined us today, and before supper {A_he} walked a slow loop through the mud outside the gate, studying "
     "every boot print. {A_His} {Q_rel}, {Q}, wore boots with a nick cut into the left heel so {A} would always know "
     "{Q}'s tracks, and if {Q} has come this way, the print will show it. One of our scouts followed {A} out, "
     "crouched down in the mud beside {A_him} and asked, \"Which nick?\" {A} drew it in the mud with a finger: a small "
     "notch, slanting inwards. The scout has promised to check the prints on every patrol this week, which is more "
     "help than {A} expected from strangers on {A_his} first day."),
    ("*", "", "THIRTY DOORS",
     "{A} knocked on all thirty doors in camp on {A_his} first evening and asked each one the same question about "
     "{Q} in the same level voice. At the last door an old hand told {A} to rest. \"That's what {Q} would say,\" {A} "
     "said, and sat down on the step and fell asleep there, so two of us carried {A} to a bunk. Thirty doors and "
     "thirty noes, and one of them was mine."),
    ("*", "", "A PINCH OF SALT",
     "{A} brought one handful of salt into camp, tied up in a rag, and gives a pinch of it to anyone who stops to "
     "hear about {Q}. \"For the road,\" {A} says, \"and for anyone on it who has seen {Q}.\" Before long the rag was "
     "nearly flat. {Cook} took it from {A} at supper, tipped a measure out of the store into it and handed it back "
     "folded, and {A} held it against {A_his} chest with both hands. Salt is what we keep the meat with, and we have "
     "little of it. I wrote that measure off in the stores book as spoiled, so nobody would have to argue about it."),
    ("*", "", "A TOWN ON THE COAST",
     "The first trader through the gate after {A} arrived got stopped, given tea and told about {Q}. The trader "
     "sipped for a while, then named a town on the coast and said that people who have lost everyone like to end up "
     "there. That's all it was. {A} scratched the name of the town into the table with a nail, and by evening three "
     "of our people had come over to ask what the town looks like and how far it is. So we have a direction, of a "
     "kind, and I've told {A} that we can't spare anyone to walk it before the end of the week."),
    ("*", "", "A NAME ON A TIN CUP",
     "{A} scratched {Q}'s name into the side of a tin cup and drinks from it every morning. When someone asks to "
     "borrow it, {A} says yes and watches them read the name, and they always hand it back more carefully than they "
     "took it. I drank from it this morning and gave it back with both hands."),
    ("*", "", "TAKING THE GATE",
     "{A} has taken the gate shift for anyone who wants off it, at any hour, because everybody who comes into this "
     "camp comes through that gate and {A} wants to see every one of them. Nobody has volunteered for the gate in a "
     "month, so they handed {A} the log and ran. {A} read the log from the first page, every name that has come "
     "through since the camp was set up, looking for one name, and didn't find it. Then {A} wrote the next arrival "
     "in clean square letters with the date and where they came from. On {A_his} second night {A} caught a trader "
     "lying about which road the cart had come in on, which none of the last three gate guards ever bothered to "
     "check. It is the best gate log we've ever had. I want {A} to find that name, and I also want {A} to keep the "
     "job, and I know those two can't both happen."),
    ("*", "", "THE MIDDLE VERSE",
     "{A} taught the camp kids a clapping rhyme today, a long one with a middle verse that only {A} and {Q} ever "
     "knew. The point is that the kids sing the first half to every stranger who comes through the gate, and if "
     "anyone ever sings the middle back to them, they are to run and fetch {A}. The kids clapped it until supper, "
     "and by dark the gate guards were humming the first half too and stopping exactly where the middle should "
     "start. The kids have already asked three times to be taught the middle, and {A} keeps saying no, because then "
     "it would stop being proof. It's a good idea, and I'm angry that I never thought of anything like it for the "
     "people I lost."),
    ("W", "", "A REASON ON THE FORM",
     "{A} signed on today, and in the box marked REASON FOR ENLISTING {A_he} wrote {A_his} {Q_rel}'s name, {Q}. The "
     "sergeant read down the form, stopped at that box and looked at {A} for a long time. Then the sergeant stamped "
     "it and pencilled our unit and gate number under {Q}'s name, so that if another post ever sends word about {Q}, "
     "it will lead straight to {A}. I've seen that sergeant tear up forms for less, and I still don't know what was "
     "different today."),
    ("W", "", "SEVEN RATION CARDS",
     "{A} joined the FOB today and laid seven ration cards out on the intake desk, one from every quarantine zone "
     "and outpost {A_he} had passed through, and on the back of each one, in {A_his} own hand, \"looking for {Q}\". "
     "{A} explained that guards read the back of a card when they stamp it, so in every zone the name got read by a "
     "few more people who might have seen {Q}. The clerk has seen plenty of forged cards, but these were too worn to "
     "be forged, the stamps rubbed almost off along the folds. The clerk stamped them all, handed them back in the "
     "order they came, and wrote {Q}'s name at the bottom of our roster too. Seven zones in three years. Damn. I "
     "walk from one end of this city to the other and think that's far."),
    ("W", "", "A CARD ON THE WALL OF THE MISSING",
     "{A} pinned a white card with {Q}'s name in square capitals on the wall of the missing today, the board under "
     "the stands by the old ticket booths where people pin names and photographs. The wall gets bigger every week, "
     "so {A} spent most of the morning finding a clear space at the height where people's eyes would fall. {A} "
     "wouldn't take anything down to make room, even the oldest cards, for people we all know are dead. By dusk "
     "somebody had pressed a greasy thumbprint under the card, which is what the old soldiers do when they have read "
     "one. I pressed mine under it too on my way past. Then I went further down the wall, to where the paper is "
     "older, and looked at the card I pinned there in my first month, which nobody has answered either."),
    ("W", "", "SIX HOURS OF STATIC",
     "{A} sat in the corner of the radio room for six hours today with a spare pair of headphones, writing down "
     "every name that came over the air, in case one of them belonged to the person {A_he} came here to find. The "
     "signaller had said one hour. The air was mostly scraps: a voice reading numbers, a station a hundred miles "
     "off, somebody reading a recipe slowly to someone who was writing it down. By evening {A} had twenty-three "
     "names on the sheet and none of them was the right one. The signaller tore the sheet off the pad, gave it to "
     "{A} and said, \"Same time tomorrow.\" That signaller sits alone in that room every night, and I think {A} is the "
     "first company the signaller has had in a month."),
    ("W", "", "NEXT OF KIN",
     "{A} signed for a rifle at the armoury today and wrote {A_his} {Q_rel}'s name, {Q}, on the line for next of "
     "kin. The armourer looked at it and said that wasn't who we would be able to reach. \"It's who I'd want told,\" "
     "{A} said, and the armourer wrote it into the book. {A} has no idea if {Q} is alive or where to send word. If "
     "that line is ever read for the reason it's there, I want to be the one who goes looking for {Q}."),
    ("W", "", "NINE NAMES ON A HAND",
     "{A} rode the supply truck out to the depot at the far end of the highway today and spent the whole day asking "
     "the loaders about {Q}. The loaders talked about the road to Tacoma, about who was dead and who had gone west, "
     "and one of them remembered somebody from {A}'s old camp. {A} came back on the same truck after dark with nine "
     "names written in pen on the back of one hand and a loaf of bread somebody had thrown in, and held the hand "
     "away from {A_his} body all through supper so the ink wouldn't smear. None of the nine is {Q}, but any of them "
     "might have seen {Q_him}. I'll copy them into this journal in the morning before {A} washes, and then I'll ask "
     "Isaac's clerk about every one."),
    ("W", "", "THE PATROL LOG READ ALOUD",
     "{A} asked the duty officer tonight to read out the last month of the patrol log, every body found and every "
     "stranger turned back, because the one {A_he} came for could be in either list. The officer read it flat, like "
     "a supply list. {A} listened standing, hands locked behind {A_his} back, and then asked to hear it again, "
     "slower, with the descriptions. Fourteen of the bodies in that log were never named, and I can't promise {A} "
     "that none of them is the one."),
    ("W", "", "SLEEVES ROLLED TO THE ELBOW",
     "{A} came to the FOB gate this morning asking to join, and before anything else {A_he} gave the guard {Q}'s "
     "name, the way a soldier gives a rank and number. {A_He} had rolled {A_his} sleeves to the elbow before the "
     "guard asked, because the bite check comes first in every camp and {A} has been through a lot of camps. {A} has "
     "been looking for {A_his} {Q_rel} for three years, through two QZs and more outposts than {A_he} could count "
     "for us, and the FOB is the biggest place left to ask. The guard checked {A}'s neck and arms, found nothing, "
     "and wrote {Q}'s name on the back of the intake card. Isaac takes in people who can fight, not people who are "
     "searching, so I put {A} on my crew for the next raid before anyone could ask what else {A_he} came here for."),
    ("W", "", "THIRTY-ONE LIGHTS",
     "{A} joined us today and spent the first night on the top ring of the stadium with binoculars borrowed from the "
     "lookout, searching the city for {A_his} people. {A_He} lost a whole family in {A_from}, and {A_he} "
     "believe{A_s} that at least one of them made it to Seattle. Every light out there in the flooded streets is "
     "somebody's camp, so {A} marked each one in a small notebook with a direction and a guess at the distance, to "
     "ask the traders about. When {A} came down after midnight there were thirty-one lights in the book. The lookout "
     "let {A} keep the binoculars until morning. Thirty-one is a lot of camps, and I don't know how to tell {A} that "
     "most of those lights belong to Scars."),
    ("W", "", "A DIFFERENT TABLE EVERY MEAL",
     "{A} has eaten every meal this week standing at a different table in the mess tunnel, asking whoever sits there "
     "where they were before the FOB, because the one {A_he} lost could have passed any one of them on the road. The "
     "answers were short: a farm outside Olympia, a ferry crew, a FEDRA cell, a church basement. {A} eats with one "
     "hand and writes the names of places on {A_his} forearm in pen with the other, and by Thursday the writing "
     "reached {A_his} elbow. Four days in, {A} had eaten with the whole camp and heard nothing that helped. Tonight "
     "{A} asked the sergeant if {A_he} could eat with the night watch at two in the morning, since they are the only "
     "people {A_he} {A_has}n't asked. I'd have given up on the second day, and I'm not proud of that."),
    ("W", "", "ONE QUESTION AFTER DRILL",
     "{A} turned out for morning drill on {A_his} second day here, ran the lap, stripped and rebuilt a rifle inside "
     "the time, and then asked the drill sergeant where the patrols go. The sergeant hears that question from half "
     "the recruits, but {A} explained that the person {A_he} lost might be on any road between here and Tacoma, so "
     "for once the sergeant answered properly, squatting with a stick in the dirt: the bridges, the flooded blocks, "
     "the stretches nobody patrols since the Scars started cutting throats on them. {A} copied every line onto the "
     "back of a ration card and asked twice about the bridges. Nobody drew me those roads when I joined. I've put "
     "{A} on the north patrol next week, because it covers the most road."),
    ("W", "", "THE FIREFLIES' NOTEBOOK",
     "{A} sat down with the old Fireflies at the end of the long table on {A_his} first night and asked them about "
     "the one {A_he} lost, and they told {A} to wait. This morning one of them set a notebook beside {A}'s bowl: ten "
     "years of the resistance in Seattle, the people they helped and the people they couldn't, name after name in "
     "four different hands. {A} read it right through without touching breakfast and found nothing. Then {A} wrote "
     "one more name on the last page, and the old Firefly let {A_him}. They don't let anyone outside their own write "
     "in that book. I don't know how Isaac would feel about that, so I'm not going to tell him."),
    ("S", "", "THE BASIN ON THE LANDING",
     "{A} came to the island on the supply boat today, looking for {A_his} {Q_rel}, {Q}. The old women washed the "
     "road from {A_his} feet in a basin on the landing, as we do for everyone who comes to us, and while they worked "
     "{A} told them every place {A_he} had looked in two years: the mainland camps, the ferry towns, a church on the "
     "shore where somebody once thought they had seen {Q}. One of the old women said the name over the water three "
     "times so that the island would know it. Halfway through, {A} started to cry, and kept apologising for making "
     "the water dirty. Nobody on the island has heard of {Q}. I asked the boat crews to say the name at every "
     "landing on the mainland this week, and I didn't tell {A} how many names have been said over that basin and "
     "never come back to it."),
    ("S", "", "A BOARD ON THE SEA WALL",
     "{A} carved {Q}'s name into a board of driftwood today and stood it against the sea wall with the others, "
     "because every missing person on the island gets a board there, where the boats see it when they come in. The "
     "old net mender lent {A} a knife and showed {A_him} how deep to cut so the salt won't eat the letters. After "
     "{A} had gone I put my hand on the board, the way we do for all of them, and prayed {A} never has to be the one "
     "who takes it down."),
    ("S", "", "THE CUT CAN WAIT",
     "{A} came to the village today, and when the Elders asked if {A_he} would take the cut on the cheek, the mark "
     "of the faithful, {A} said not yet. The reason {A} gave was that {A_his} {Q_rel}, {Q}, must be able to know "
     "{A}'s face at a glance, from across the water if need be, and the face {Q} remembers has no marks on it. The "
     "Elders were quiet for a long time. Then they said the Prophet's door would wait for {A}, and the knife would "
     "wait with it. I was sure they would refuse, and I'm glad I was wrong."),
    ("S", "", "THE FORGE AT THE LANDING",
     "{A} asked for the work nobody else wants, the hammer at the landing forge, because every boat that puts in "
     "comes there to have a rowlock mended and {A} can ask every boatman about the one {A_he} came to the island to "
     "find. {A} asks between strokes, and the boatmen answer in time with the hammer, a no for every blow. By "
     "evening the whole shore knew the question. The smith, who hardly ever speaks, said \"Tomorrow, again,\" and put "
     "out a second stool. I had meant to put {A} on the boats, but I'm leaving {A} at the forge, because more "
     "boatmen pass that anvil in a day than I meet in a week."),
    ("S", "", "THE SONG FOR THE MISSING",
     "{A} came to the village today looking for {A_his} {Q_rel}, {Q}, and tonight the oldest of the faithful taught "
     "{A} the song for the missing. It's slow and low, with a hum after each line where you put a lost name. The old "
     "one sat with {A} by the fire and said to sing the name into the hum, and that this was the whole of it. {A} "
     "sang {Q}'s name and was told to sing it again, louder, because a whisper does not carry over water. In the end "
     "{A} sang it six times before the old one was satisfied. I'll sing it with {A} at evening prayer tomorrow, so "
     "{A_he} {A_does}n't have to do it alone in front of the whole hall."),
    ("S", "", "THE PROPHET'S DOOR HAS NO LOCK",
     "{A} came to the village today looking for {A_his} {Q_rel}, {Q}, and on the first night {A} asked an Elder a "
     "hard question. {Q} may have left the faith and gone over to the Wolves, and if so, {A} wanted to know whether "
     "we would still pray for {Q_him}. The Elder said we pray for all who are lost, even those who turned their "
     "backs, because the Prophet's door has no lock on it. {A} went out to the sea wall afterwards and stood there "
     "repeating the words under {A_his} breath until the bell for sleep. When I went to bring {A} in, {A} asked me "
     "to say the words back, to be sure of having them right. I said them twice, and tomorrow I'm taking {A} back to "
     "the Elder to hear them a third time."),
    ("S", "", "EVERY FACE ON THE LANDING",
     "{A} stepped off the supply boat onto the island today and looked at every face on the landing, one by one, "
     "before {A_he} looked at the huts or the Elders. We stood aside and let {A} finish. Then an Elder said \"No\" "
     "gently, to the question {A} had not asked yet, and {A} said \"No\" too and took the Elder's hand. I had "
     "forgotten that arriving here is like that."),
    ("S", "", "A HEEL OF BREAD ON THE SILL",
     "{A} leaves a heel of bread on the windowsill of the sleeping hut every night, because where {A_he} grew up "
     "people did that for travellers, and the one {A_he} came to the island to find may be travelling hungry "
     "tonight. The gulls take it before dawn. When the baker heard about it, the baker started setting aside a "
     "second heel for the sill each evening and said that the Prophet feeds whoever comes, and a sill is as good a "
     "table as any. Our raids keep coming home short, so that heel of bread is half of {A}'s own supper, and {A} has "
     "been tightening {A_his} belt a hole at a time to make up for it. I mean to bring home enough tomorrow that {A} "
     "can feed the gulls and still eat."),
    ("S", "", "THE COAST DRAWN IN THE SAND",
     "{A} drew the mainland coast in the wet sand at low tide today: the bay, the bridge, the inlet, and every place "
     "a person could have gone from the camp where {A} last saw the one {A_he} came here looking for. People "
     "gathered round to watch. An old fisherman knelt and added an inlet {A} had never heard of, another added a "
     "wreck where people shelter, and by the time the tide came in and took it, the sand held a better picture of "
     "that coast than any paper on the island. {A} said the sea could keep it. I should have copied it before it "
     "went, and I didn't, because I was watching {A}'s face."),
    ("S", "", "CLOTH IN THE OLD COLOURS",
     "{A} has taken a place at the weavers' bench and is weaving a strip of cloth in {Q}'s colours: the grey of a "
     "sweater {Q} wore for years and the green of a cap {Q_he} never took off. When the strip was a hand long, the "
     "weaver asked what it was for, and {A} said {A_he} would cut it into pieces and ask the boat crews to tie one "
     "at every landing on the mainland, because {Q} would know those two colours anywhere and would know someone was "
     "looking. Grey wool is hard to come by on the island, and the weaver gave {A} the last of it without asking "
     "anything in return. {A} works the loom until the lamp is put out and has worn a raw patch on the side of one "
     "thumb. The boat crews will take the first pieces on Thursday. I'm going on that boat to tie one myself, "
     "because I want {A} to see that we meant it."),
    ("S", "", "THE BOW ON THE NORTH WALL",
     "{A} was given a bow and a place on the north wall and didn't complain, because from there you can see the "
     "whole shore path and any boat that puts in at night, and {A} watches every arrival for the one {A_he} came "
     "here to find. The trouble is that {A} watches faces with the string slack. The wall captain says that if a "
     "Wolf boat came in, {A} would never draw in time, and the wall captain is right. Tomorrow I'm pairing {A} with "
     "someone who will."),
]

POOLS["seek.ask"] = [
    ("*", "", "A FACE ON A RATION SHEET",
     "{A} drew {Q}'s face on the back of a ration sheet tonight, and the raider who draws best fixed it in two "
     "strokes. {A}'s version had the jaw too long and one ear too small. The raider changed the nose and the line of "
     "the mouth and held it up, and {A} pressed a hand over {A_his} own mouth and nodded. By midnight we had eight "
     "copies, one for every pocket on tomorrow's raid."),
    ("*", "", "THE LEAD AT THE FERRY",
     "A trader told {A} today that someone like {Q} works a ferry crossing a day's walk up the coast, and {A} came "
     "straight to me to ask for a detour. I said no, because it's a full day out of our way on a bad road and we "
     "need every hand on the raids this week. {A} said that was fair and that {A} would walk it alone, and started "
     "packing bread while we were still talking. I can't let anyone walk that road alone, so I went to {leader} and "
     "asked for two days, and got them. We leave the day after tomorrow, five of us. If the trader lied to {A}, I'm "
     "going to find that trader again."),
    ("*", "", "THE CRATE OF THINGS FROM THE DEAD",
     "{A} went through the crate of things we have taken from the dead today, piece by piece, looking for anything "
     "that belonged to {Q}. We keep that crate in the stores for the day somebody comes to claim them: tags, "
     "lighters, keys, a pair of glasses with one lens, a wedding ring on a shoelace. {A} took every object out, held "
     "it, and put it back in the same place, and it took the whole afternoon. Nothing in it was {Q}'s. Before "
     "leaving, {A} asked me to paint \"Ask for {Q} here\" on the lid with {A}'s name underneath, and I did it in black "
     "paint. If anything of {Q}'s ever goes into that crate, I'll be the one who has to show {A}."),
    ("*", "", "TEA FOR EVERY TRADER",
     "{A} walked the whole row of traders' tables on market day with a pot of tea, a cup for each trader and a "
     "question about {Q} with every cup, until the pot ran dry. One trader remembered selling boots at a bridge "
     "market two years back to someone with a limp like {Q}'s. \"Might be,\" the trader said. \"People walk different "
     "when they're sad.\" {A} wrote it on {A_his} sleeve in charcoal. That's the third limp this month, and I keep "
     "wanting to tell {A} that half the people on the road limp."),
    ("*", "", "HUM IT FOR THEM",
     "{A} hums a tune for everybody who comes back from a raid, plain and a bit flat, and asks if they've heard it "
     "anywhere. {Q} hummed it while working, while falling asleep and when afraid, and {A} says a person can forget "
     "a face but not a tune. One raider said a busker on a barge played it, once. {A} has been asking about that "
     "barge for three weeks, and so have I."),
    ("*", "", "BLUE WOOL ON THE PACK STRAPS",
     "{A} tied a length of blue wool to every raider's pack strap this morning, so that anyone on the road who asks "
     "about it hears {Q}'s name. Blue was {Q}'s colour, and {A} sat up half the night unpicking an old jumper to get "
     "enough wool for all of us. By supper two raiders who are looking for their own people had tied on strips of "
     "green and yellow with names of their own. I'm wearing the blue on every raid this week."),
    ("*", "", "THE KIND LIE",
     "One of my raiders told {A} tonight that somebody had been seen on a road two valleys over who fit the "
     "description, and the whole squad went quiet. {A} looked at the raider for a while and said, \"You're lying.\" \"I "
     "wanted you to sleep,\" the raider said. \"Don't,\" said {A}. \"Tell me no.\" The raider did, and {A} slept anyway. "
     "I'd have told the same lie, and now I know I can't."),
    ("*", "", "A FAIR TRADE",
     "{A} asked the scout who keeps the drawings of every road in a flat wooden case to mark every place {Q} has "
     "ever been mentioned, so the scouts would know where to look. In return {A} gave the scout a short cut over the "
     "river that {A} knows from the old days. The scout copied it twice. It saves my crew half a day on the way to "
     "the river sites, so the trade was more than fair."),
    ("*", "", "THE FERRYMAN ASKED FOR A WALK",
     "The ferryman at the river crossing asked {A} today to show how {Q} walks instead of describing {Q}'s face, "
     "because faces change on the road but people keep their walk. So {A} walked the length of the dock the way {Q} "
     "does, with a small stoop and one shoulder lower than the other, and walked it again when asked. The ferryman "
     "had not seen that walk but promised to remember it. Our crew watched from the bank and nobody laughed, and I "
     "was proud of them."),
    ("*", "", "THE THIRD NO",
     "{A} came back today from two days following a rumour about {Q}, mud to the thighs and nothing to show for it, "
     "and told us flatly that the person in the rumour wasn't {Q}. We expected {A} to fall apart. Instead {A} asked "
     "for the next rumour. \"That's the third no this month,\" I said. \"Good,\" said {A}. \"It narrows.\" I've given {A} "
     "the next one, which is worse than the last, because it's all we have."),
    ("*", "", "A JAR AT THE FOOTBRIDGE",
     "{A} sealed a note in a jam jar, {Q}'s name, the name of our camp and the words \"we are here\", waxed the lid, "
     "and asked the squad to set it on the post of the footbridge where travellers rest. They did. Weeks later one "
     "of them passed again and found the jar open and the note gone, with a pebble and a feather left in its place. "
     "{A} has carried the pebble in a pocket ever since. I haven't said what I think, which is that anybody at all "
     "could have taken that note."),
    ("*", "", "THE BRIDGE-KEEPER'S HAT",
     "{A} sat down tonight with a raider from the stretch of coast where {Q} was last seen and asked not for names "
     "but for small things: what the market sold, which dogs barked, what the bridge-keeper wore. {A} wants to know "
     "the place well enough to guess where {Q} would have gone in it. The raider talked for an hour, and at the end "
     "said, \"I'm sorry. It's all I have.\" \"It's more than I had this morning,\" {A} said, and thanked the raider for "
     "the bridge-keeper's hat in particular. I didn't understand that until {A} told me {Q} would have noticed the "
     "hat too."),
    ("*", "", "THE NAME SAID AT THE GATE",
     "Before every raid {A} stands at the gate and says {Q}'s name once out loud to the road, and today the whole "
     "crew waited for it before moving off. {A} was late because of a torn boot strap, and nobody stepped through "
     "the gate until {A} got there and said it. It cost us two minutes, and I was the one who told everybody to "
     "wait."),
    ("*", "", "SLOWER AT THE GATE",
     "The gate guards let {A} check every stranger's forearms this morning, because {Q} has an old burn on the "
     "inside of {Q_his} left wrist that nobody could fake. {A} stood beside the guards through the whole morning "
     "check, lifting each wrist to the light and turning it over gently. The line moved slowly and two traders "
     "complained loudly. Nobody had the burn. I let it go on because it only cost us half an hour, and it was the "
     "first morning this week that {A} ate breakfast."),
    ("*", "", "A DAY OF CALLING THROUGH DOORS",
     "{A} asked for one day's search for {Q}, the whole squad in one valley, every door, and I said yes. We went "
     "through the houses in a line an arm's length apart, calling {Q}'s name into each one and then listening. It "
     "was a slow, loud, stupid way to move through country full of infected, and by noon two Runners came out of a "
     "garage at the noise. We put them down, and one of the squad broke an ankle jumping a fence on the way out, so "
     "we called it off there and carried that raider home between us. {A} carried one end of the stretcher the whole "
     "way back and wouldn't let anyone take it. Three of the squad have already asked to go again. It was reckless, "
     "it cost us a raider until that ankle heals, and I'm the one who said yes."),
    ("*", "", "THE MARKERS BEFORE BREAKFAST",
     "{A} read every grave marker in our burial ground aloud this morning before breakfast, one hand on each board, "
     "because some of the dead are strangers we buried before {A} came to us. The gravedigger walked beside {A} and "
     "told what little is known about each stranger: where the body was found and what it was wearing. None of them "
     "was {Q}. At the end {A} went back to the first board and read all the names a second time, slowly, and when I "
     "asked why, {A} said it did not seem fair to read them only to find out who they were not. We ate breakfast an "
     "hour late, and I didn't mind."),
    ("*", "", "FOOD FOR THE WALK HOME",
     "{A} asked the scouts today to carry a small bundle of food on every run, a tin of beans and a strip of dried "
     "meat, to give to {Q} if they ever find {Q_him}, so that {Q} won't have to walk home to us hungry. {A} made up "
     "the first bundle from {A_his} own rations and tied it with a bootlace in a knot {Q} would know. The scout who "
     "took it weighed it in one hand, looked at how thin {A} has got, and tried to give it back. {A} put it into the "
     "scout's pack without a word and buckled the flap shut. That is a tin and a day's meat {A} won't be eating this "
     "week, in a week when our raids have kept everyone short, and I haven't stopped {A_him}. I'm going to bring "
     "back enough from the next raid that the bundle doesn't have to come out of {A}'s bowl."),
    ("*", "", "SHORT STRAW FOR BAD NEWS",
     "The crew drew straws last week to decide who would tell {A} if the worst news ever came, and today {A} found "
     "out about it. A scout let it slip at supper, and everyone at the table stopped eating and waited for {A} to be "
     "angry. {A} put the spoon down and asked who had drawn the short straw. When the oldest raider raised a hand, "
     "{A} said, \"Thank you for planning it,\" and went back to eating. I drew a long straw, and I was relieved, and "
     "I'm not proud of that."),
    ("*", "", "A NIGHT OF NAMES",
     "{A} asked everyone who goes out on the roads to say aloud every name they have heard out there, so the common "
     "room filled up with the missing tonight, {Q}'s hidden in it somewhere. {A} listened with both eyes shut. "
     "\"Again,\" {A} said, and they said them all again. {Cook} joined in, and I said the names of my own people too."),
    ("*", "", "A KNIFE FOR A TRUE WORD",
     "{A} has offered a folding knife with a bone handle to anyone who brings back one true piece of news about {Q}. "
     "It is the only good thing {A} owns, and it sits on the shelf by the bunkroom door where everyone can see it. "
     "The crew passes it round and admires it, and {A} has turned away two raiders who tried to claim it with "
     "guesses. \"Not for a guess,\" {A} told them both. Nobody has won it. {Cook} has been oiling the blade every few "
     "days and putting it back exactly where it was, because {cook} hates watching a good knife go to rust, and {A} "
     "has no idea. I'm not going to tell {A}, because it's the kind of thing that would make anyone cry at the "
     "table."),
    ("W", "", "THE DAYBOOK OF PATROLS",
     "{A} read the whole patrol daybook today, from the first page of the year to yesterday's entries, looking among "
     "the dead for the person {A_he} lost. Every FOB patrol writes one line on the duty desk for every body it "
     "finds: where, when, and what the clothes looked like. {A} read it at the desk standing up, with one finger "
     "moving under each line, and it took six hours. At the end {A} copied out one entry, a body in a blue cap by "
     "the east bridge, and asked whether the patrol that wrote it could be asked about the face. I took the question "
     "to the sergeant myself and the answer was yes. We should have thought of that book weeks ago, and I'm "
     "embarrassed that we didn't."),
    ("W", "", "NINE DAYS IN THE FILE ROOM",
     "{A} asked the clerk this week to be let into the room of old FEDRA files under the south stands, because the "
     "person {A} lost went through a FEDRA zone and every zone kept records. Nobody has ever sorted that room: "
     "ration cards, roll books, boxes of intake forms, all thrown in the year the WLF took the stadium. The clerk, "
     "who has bad eyes and hates the place, let {A} in with a lamp and said there was no order to any of it. {A} "
     "started at the first box. It took nine days, and by the sixth the clerk was sitting on a crate reading the "
     "cards out loud so {A} could sort faster. They found nothing. I gave {A} those nine days off my raid crew, and "
     "we came home short on two of them, so I know exactly what that room cost us."),
    ("W", "", "THE INFIRMARY LIST",
     "{A} asked {medic} today to read out every patient the infirmary has taken in since we arrived, because a "
     "stranger with a bad leg would have ended up there first. Most of the list was our own people or Isaac's: two "
     "broken legs, a burn from the generator, the fevers. One entry was a stranger who came in from the south road "
     "with an infected foot, refused to give a name, and left before dawn three days later heading north. {A} made "
     "{medic} describe that patient twice, then went to the gate log and found the same morning marked with one "
     "departure on foot. The north road runs past two of our raid sites, so I told {A} we would look at the ground "
     "along it after the next raid. I shouldn't have promised that, because I have no idea what we would be looking "
     "for."),
    ("W", "", "A PAINTED PLY BOARD",
     "The lieutenant let {A} look at the big board in the command room today, the painted plywood one that shows the "
     "whole zone with Scar posts crossed out in wax crayon. {A} asked to see it because the person {A} is looking "
     "for could only have left the city to the north or the west, and the board shows which roads are still open. "
     "For most of an hour {A} stood in front of it with both hands clasped behind {A_his} back, because the "
     "lieutenant had said not to touch it. At the end {A} asked what lies beyond the last cross on the west side. "
     "The lieutenant took a long time to answer and then said: a farm with a few families, Scars on two sides, and "
     "nobody from here has been out that far in a year. That's more than the lieutenant has ever told me, and I've "
     "been asking politely for weeks."),
    ("W", "", "THE CONVOY DRIVER",
     "The convoy driver brought {A} a name today, after four runs of saying no. The convoy comes up from the south "
     "twice a month, and every time it pulls into the FOB {A} is waiting in the yard to ask about the person {A_he} "
     "{A_is} searching for. The first two times the driver answered without turning the engine off. The third time "
     "the driver turned it off. Today the driver climbed down with a cap in hand and said that a depot two hundred "
     "miles down the line has a worker who fits {A}'s description, down to the bad leg. {A} sat on the running board "
     "with the depot's name on a scrap of paper and read it over and over until the convoy had to leave. Two hundred "
     "miles is too far for any of us, so tomorrow I'm asking Isaac whether the convoy can carry a letter."),
    ("W", "", "FACES ON THE WANTED SHEETS",
     "{A} asked the gate guard this morning for the old wanted sheets, the ones that came down from the board by the "
     "main gate: smugglers, Scar spies, deserters. {A} reads the current sheets every morning, and the guard had "
     "noticed and asked what for, and {A} said, \"Just looking.\" The guard went into the post and came back with a "
     "stack of the old ones. \"Some of these people were good,\" the guard said. \"Don't hold it against them.\" {A} "
     "went through every sheet twice, holding each up to the light, and twice stopped at a face for a long time "
     "before moving on. {A} found nobody. Tonight {A} asked me what happens to a deserter when the WLF catches one. "
     "I told {A} the truth, and {A} went to bed without eating."),
    ("W", "", "WHAT THE SNIPER SAW",
     "A sniper on the east wall told {A} today about a figure who crossed the old footbridge a month ago at dusk, "
     "with a heavy pack and a limp in the left leg. The one {A} is looking for broke that leg as a child and never "
     "walked straight again, so {A} spent the whole afternoon beside the sniper's post asking the same questions in "
     "different words: how tall, which direction, alone or not. The sniper had no reason to look closely at the time "
     "and said so every time. Before going down, {A} asked the sniper to keep the scope on that footbridge at dusk "
     "for the next few days, and the sniper agreed. I'm putting {A} on the east wall watch tomorrow so the two of "
     "them can do it together."),
    ("W", "", "OTHER BUSINESS",
     "{A} stood up at the morning briefing today and said {Q}'s name out loud in front of Isaac. Isaac had read out "
     "the day's patrols and the losses in the same voice, and at the end, as every day, asked if there was other "
     "business, and {A} took it. Nobody laughed. Isaac looked at {A} for a moment and said, \"Write it down,\" and the "
     "clerk did, so the name went on the morning sheet that goes out to every post. I'd have bet anything that {A} "
     "would be told to sit down. I'd have lost, and I'm glad."),
    ("W", "", "A SHIFT AT THE EAST CHECKPOINT",
     "{A} asked for a shift at the east checkpoint today and got two, back to back, because nobody else wants to "
     "stand there. Every new arrival at the FOB comes through that gate and gets the scanner held against the neck, "
     "so it is the one place where you see every face that comes in. {A} looked at each one so long that the "
     "sergeant pulled {A} aside and asked why {A_he} {A_was} staring at people as if they owed {A_him} money. It was "
     "the other way round, {A} told the sergeant, and went back to the gate. Sixty-one people came through today, "
     "and none of them was the one {A} came here to find. I've signed {A} up for the same two shifts tomorrow, "
     "because I can't think of anything better to offer."),
    ("W", "", "ASKING THE DOGS",
     "{A} asked the kennel master whether the dogs could track the person {A_he} {A_is} looking for, and the kennel "
     "master said no dog can follow a trail that old. {A} didn't argue. {A} sat on the kennel fence all evening "
     "watching the handlers work, and by dark there was a note hanging by the feed rota: \"Any dog that alerts on a "
     "stranger, tell {A}.\" I added my own name under it."),
    ("S", "", "A SHELL ON THE CORD",
     "{A} strung a white shell on the cord in the longhouse today, next to the others, one shell for every name we "
     "are asking after. The hole had to be bored with a hot nail, and {A} burned two fingertips doing it, because "
     "{A} would not let anyone else handle that shell. The oldest of the net menders said the name over it and told "
     "{A} that a shell does not bring anyone back, but it keeps a place for them in our prayers. There are forty-one "
     "shells on that cord now, and I only know the names of nine."),
    ("S", "", "THE QUESTION AT THE GRATE",
     "The Elders let {A} question the Wolf we are holding in the pit today, through the grate and with two guards "
     "standing beside {A}. {A} only wanted to know whether the Wolf had ever heard of {Q}, because the Wolves take "
     "in strays from the mainland and {Q} was last seen walking toward it. The Wolf is thin, with cracked lips and a "
     "rope burn around one wrist, and said no at once. Then the Wolf asked {A} to say the name again and repeated it "
     "twice, slowly, to remember it. {A} came up the ladder shaking and went straight to the prayer house. I do not "
     "trust that Wolf, but I will make sure the prisoner gets water tonight."),
    ("S", "", "NO, NONE",
     "{A} meets every supply boat when it comes back from the mainland, standing on the stones with the same "
     "question, and the oarsmen have started shouting the answer across the water before they land so {A} doesn't "
     "have to wait: \"No, none!\" Today, on the ninth return, the shout was different: \"Not none! Wait!\" {A} went into "
     "the water up to the knees to meet the boat. It was somebody with a name that sounded like the one {A} is "
     "looking for, a fisherman's wife on the north shore, and the oarsmen apologised all the way up the beach. {A} "
     "thanked them for the shout and walked back up to the huts with {A_his} trousers soaked to the thigh. I was on "
     "the landing for that one, and I haven't been able to stop thinking about {A}'s face while the boat was still "
     "too far off to hear."),
    ("S", "", "THE CHIPPED TOOTH",
     "{A} asked {medic} today whether {Q} had ever come through the island, because {medic} remembers people by "
     "their wounds, and {A} described {Q} that way: an old scar over the ear and a chipped front tooth. {Medic} "
     "closed both eyes, went through a hundred faces, and said no. Then, \"Wait. Say the tooth again.\" It wasn't "
     "{Q}'s tooth. {Medic} had once pulled a chipped tooth for a Wolf prisoner on the mainland, years ago, and could "
     "not remember the prisoner's face or name, only the tooth. {A} sat down on the step of the sick house and held "
     "on to that for a long while, even though it means nothing. I sat with {A} until the lamps were lit, and I "
     "didn't tell {A} that I'd have thrown that thread away."),
    ("S", "", "THE PILGRIM FROM THE SOUTH SHORE",
     "A pilgrim from the south shore came across to be fed today, and {A} reached the pilgrim before anyone else "
     "could. The pilgrim did not know the name {A} asked about but said there are many camps along that shore, and "
     "began to list them. {A} gave the pilgrim {A_his} own share of fish and sat listening until the lamps were put "
     "out, saying each camp name back. That was {A}'s whole supper, so I put some of mine aside for {A_him} in the "
     "morning."),
    ("S", "", "THE NAME DOWN THE SHORE",
     "{A} asked the children to pass {Q}'s name down a line along the shore at low tide, whispered from the pier to "
     "the far rocks and back, to see if anyone further down had heard it. It never comes back right. By the end it "
     "is a cat's name, or a fish's, and the children laugh. {A} laughed too, once, and then said it again, slower, "
     "and sent it down the line one more time. I stood at the far rocks to make sure it got there."),
    ("S", "", "A NOTCH IN THE STAVE",
     "The bowmaker cut a notch for {Q} into the stave of a new bow today, because {A} asked for it. We mark bows "
     "that way for the people we pray for, so that every arrow loosed from it carries the name a little way. {A} "
     "stood over the bench the whole time and held the stave steady with both hands. I will be the one carrying that "
     "bow on the next raid."),
    ("S", "", "THE NAME SAID TO THE SEA",
     "{A} stood in the shallows at dawn today and said {Q}'s name to the sea three times, the way we call to our "
     "lost. An Elder waded out and said the name with {A}, because the Elders teach that the sea has a long memory "
     "and no mouth, so we must be its mouth. The water was up to their knees, and {A} stayed in it long after the "
     "Elder went back, until the fishing boats came in. I watched from the sand and said my own prayer for {Q}, "
     "which was shorter, and I am not sure it counts."),
    ("S", "", "THE BOAT FROM THE OTHER SHORE",
     "A boat from one of the far island villages put in at our landing today, and the Elders let {A} go aboard to "
     "ask the crew about {Q}. There were nine of them, tired and salt-burned after two days on the water, and they "
     "listened to {A} one at a time while their boat was being unloaded. Nobody had seen {Q}. We do not write names "
     "down, so {A} asked each of them to say {Q}'s name aloud three times, to keep it in their heads for the "
     "villages they stop at on the way home. Two of the oarsmen were still repeating it when the boat pushed off. "
     "{A} held on to the rope post until the boat was past the point and then came back to help us gut the catch. It "
     "is the first time anyone outside this village has carried the name for {A}."),
    ("S", "", "THE NAMES AT THE PIER LAMP",
     "{A} asked the lamp-keeper to add {Q}'s name to the list that is read on the pier at dusk, when the lamp is lit "
     "for the lost and each name is said as the flame takes. The keeper put it at the end of the list, because the "
     "names go in the order they were given. Now {A} stands on the pier every evening through all the other names, "
     "more than forty of them, and waits for the last one. I've started standing there with {A}, because forty names "
     "is a long time to wait alone."),
]

POOLS["seek.find.dead"] = [
    ("*", "", "THE BARRICADED STOCKROOM",
     "{Q} starved to death behind a barricaded door at {site}, and the steel shelf {Q} had dragged across it from "
     "the inside was the last thing {Q} did to keep strangers out. We heaved it aside after the raid because {A} had "
     "seen {Q}'s initials scratched into the door frame. Inside, the room was tidy: empty tins in a row, a bedroll, "
     "a dry water jug and a card with the tins ticked off one by one. {Q} lay on the bedroll with a coat pulled up "
     "to the chin. The last line on the card said \"ate the last one. thanks.\" {A} read it and said that was {Q} "
     "exactly, polite to the end. There were fourteen tins ticked off on that card, and nobody came, and I keep "
     "thinking about all the times we passed this building on the way home with full packs."),
    ("*", "", "THE BOOTS BY THE DOOR",
     "We found {Q} dead today at {site}, the last place on {A}'s list, and it was the right place. {Q}'s boots were "
     "lined up by the door with the laces tucked in, the way {Q} always left them, and {Q} was on a cot in sock feet "
     "with the blanket turned back, as if {Q_he} meant to get up in a minute. {A} sat on the edge of the cot and "
     "laid a hand flat on the blanket. \"Somebody should have been here,\" {A} said, and nobody argued. We buried {Q} "
     "behind the building before dark, with the boots. It was the last place on that list because I kept putting it "
     "last, since it's the farthest from our road home."),
    ("*", "", "FIVE PAGES ON A BUS TIMETABLE",
     "We found {Q} dead at {site} today with a letter to {A} tucked under {Q_his} hand: five pages in pencil on the "
     "back of an old bus timetable. The first line is a joke about {Q_his} handwriting. {A} read all five pages "
     "sitting on the stairs while we stood guard, then put the letter inside {A_his} shirt and got up to help us "
     "carry {Q}. I don't know what the other four pages say, and I'm not going to ask."),
    ("*", "", "THE DRY BATH",
     "We found {Q} after the raid in the bathroom at {site}, dead in an empty bathtub with every blanket in the "
     "building packed around {Q_him}. {A} had noticed the bathroom window taped shut from the inside, which is how "
     "{Q} always sealed a room before sleeping, and went up to look as soon as the other crew had gone. From the "
     "empty pill strips on the floor, {Q} had died of a fever, and none of those pills could have helped. There were "
     "no spores in that room, so {A} took off the mask for a minute and pressed {A_his} face into {Q}'s hair, and "
     "then put the mask back on. We wrapped {Q} in the cleanest blanket and carried {Q_him} to the trucks. All the "
     "way home {A} kept saying that {medic} has a full box of antibiotics in the infirmary right now. A month "
     "earlier and that box would have saved {Q}, and I had nothing to say back."),
    ("*", "", "A HOUSE ON THE WALL",
     "We found {Q} dead at {site} after the raid, lying under a charcoal drawing of a house that covered a whole "
     "wall. {A} went in because the drawing showed through the broken window, and {A} knew the house: a door, four "
     "windows, a garden fence and a figure at the gate with one hand raised. Underneath, in careful letters, {Q} had "
     "written the name of the place they both came from, {A_from}. {Q} lay with {Q_his} head toward the drawing, as "
     "if {Q_he} had been looking at it at the end. {A} traced the figure at the gate with one finger and said {A_he} "
     "never knew {Q} could draw. We carried {Q} home, but we couldn't carry the wall, so {A} asked me to go back "
     "tomorrow and copy it onto paper. I'm going, and I'm taking the best two pencils in the camp."),
    ("*", "", "THE WORMS WERE STILL MOVING",
     "We found {Q} dead at {site} after the raid, and by the look of it we missed {Q_him} by a few hours. {Q}'s name "
     "has been on a paper in every raider's pocket for weeks. {Q} was sitting at the edge of the flooded floor with "
     "a fishing line wound on a nail, and the worms in the bait tin were still moving. If we had searched that floor "
     "first instead of last, we would have found {Q} alive."),
    ("W", "", "THE LAST LINE OF THE PATROL SHEET",
     "{Q} is dead, and we found the body at {site} after the raid with a WLF patrol sheet folded in one boot. Two "
     "months ago {Q} went out on patrol from another post and never came back, and {A} has asked about {Q}'s name at "
     "the duty desk every morning since joining us. The last line of the sheet had been filled in by somebody at "
     "that post: \"Returned: no.\" {A} took a pencil, wrote \"Returned\" underneath with today's date, and handed the "
     "sheet to me to give to the desk. We carried {Q} home in a tarp. Anybody at that desk who wants to argue with "
     "what {A} wrote will have to argue with me first."),
    ("W", "", "THE RADIO ON THE FOB CHANNEL",
     "We found {Q} dead at {site} after the raid, at a table beside a hand-cranked radio tuned to the FOB channel. "
     "The crank was wound all the way down and the volume was turned up, so {Q} had been calling us, or listening "
     "for us, until the end. {A} sat down at the table and turned the crank slowly, and the set crackled into the "
     "evening roll call from the stadium, names we all know. Nobody touched the set until the roll call was over. "
     "The radio room swears nobody on that channel ever heard a call from {Q}. I believe them, and it doesn't "
     "fucking help."),
    ("W", "", "A TAG WITH THE NUMBER SCRATCHED OUT",
     "We found {Q} dead at {site} after the raid, lying on a bunk with {Q_his} WLF tag in one hand and a rifle "
     "beside {Q_him} that had never been fired. The number on the tag had been scratched out with a nail and only "
     "the name was left, so at the end {Q} cared more about the name than the rank. {A} read it twice. The sergeant "
     "took the tag out of {A}'s fingers, gently, and wrote {Q} into the roll of those who did not come back. That "
     "roll only counts the ones we find, so it is far too short, and I'm saying so at the next mess meeting."),
    ("S", "", "THE PRAYER CORD STILL TIED",
     "We found {Q} dead at {site} after the raid, with a cord of prayer knots wound twice around one wrist. There is "
     "one knot for every one of the faithful {Q} loved, and the last knot was for {A}, which {A} had never known. "
     "{A} knelt and said the Prophet's words for the dead in the old quiet way, both hands on the cord, while the "
     "rest of us bowed our heads and kept watch on the windows. We carry {Q} home tomorrow, and {A} wants the cord "
     "left where it is. Tonight I tied a knot for {A} on my own cord, because somebody should."),
    ("S", "", "THE BOW ACROSS THE KNEES",
     "We found {Q} dead at {site} after the raid, sitting against the wall with a bow across {Q_his} knees and an "
     "arrow on the string, facing the only door. {A} knew the bow at once, because {A} cut it from ash years ago on "
     "the island and gave it to {Q}. Two dead infected lay in the doorway with arrows in them, so {Q} held that door "
     "to the end, and what killed {Q} was a wound in the side that had gone black. {A} unstrung the bow, as is done "
     "for the dead, and carried it home across both arms. We could not carry {Q} as well as our own wounded, so we "
     "go back in the morning with a litter. Her Light keep {Q} through tonight, because I am the one who decided to "
     "leave {Q_him} there."),
    ("S", "", "A HYMN SCRATCHED INTO THE FLOOR",
     "We found {Q} dead at {site} after the raid, with a hymn of the Prophet's scratched into the floorboards beside "
     "{Q_him} in {Q_his} own hand. {A} went in to search the room for dressings and saw the writing first. {Q} had "
     "scratched the first verse and the second, and the third was begun and left. {A} found the nail where it had "
     "rolled, knelt, and scratched in the rest of the third verse, letter by letter, while the rest of us kept watch "
     "at the door. When {A} finished, we sang the whole hymn quietly from the beginning, and nobody could sing it "
     "well because we were all crying. We carried {Q} home on a door, and it took us until dark."),
]

POOLS["seek.find.turned"] = [
    ("*", "", "THE QUIET CLICKER",
     "{A} found {Q} at {site} after the raid, turned into a Clicker, and had to end it without saying {Q}'s name. By "
     "then the infected had found the building, the way they always do after a long fight, and we only went back in "
     "because {A} had left the medical bag by the stairs, and that bag held the dressings for two of our wounded. "
     "The Clicker at the end of the corridor was wearing {Q}'s jacket, and a Clicker hunts by sound alone, so {A} "
     "could not call out. One slow step at a time, {A} crept the length of the wall, came up behind what had been "
     "{Q}, and put the knife in before it could turn. Only then, kneeling, did {A} whisper the name. I stood at the "
     "end of that corridor holding the bag and couldn't make myself move to help, and I'm ashamed of that."),
    ("*", "", "AN HOUR AT THE DOOR",
     "{A} found the person {A_he} had been searching for since {A_he} joined us, and it was a Runner shut in a back "
     "room near {site}. We were walking out after the raid when {A} heard it throwing itself at the door and knew "
     "the voice, even changed like that. {A} would not let us open the door. {A_He} sat on the floor with {A_his} "
     "back against the wood and talked through it for an hour, about small things they used to do together, while "
     "the thing on the other side kept hitting the door. I allowed it because the {enemy} were gone and nothing else "
     "had come to the noise yet, but I kept two people watching the street the whole time. When {A} ran out of "
     "things to say, {A_he} opened the door and used {A_his} knife, and it was over in seconds. That hour could have "
     "cost us all, and I would give {A_him} the same hour again."),
    ("*", "", "A SHOVEL IN THE YARD",
     "Today at {site} {A} killed the person {A_he} had searched for ever since joining us, and did not know it until "
     "it was done. The noise of the raid had pulled infected into the yard from the streets around it, and a Stalker "
     "dropped off the fence straight at {A}, fast and silent, so {A} swung the shovel before there was time to "
     "think. Only when it fell did {A} see the front tooth, chipped at the corner exactly the way {A} had known it "
     "for years. {A} laid the shovel down very carefully and sat in the dirt beside the body. We had to carry {A} to "
     "the trucks because more of them were coming over the fence. I made the crew leave the body there, and {A} "
     "hasn't asked me about it yet."),
    ("*", "", "THE NOTE NAILED TO THE DOOR",
     "{A} found {Q} today behind a door near {site}, turned, and {Q} had known it was coming. A page was nailed to "
     "the door in {Q_his} handwriting: \"Bitten. Do not open. Burn it after.\" We only went that way because {A} saw "
     "the writing from across the street on the walk back from the raid, and nobody could have stopped {A_him} "
     "crossing. {A} read the page twice and opened the door anyway, because {A_he} needed to see the face. What was "
     "inside had been a Clicker for a long time, and it came at the sound of the hinges. {A} put it down with two "
     "blows of a pipe, poured our spare lamp oil over it and stayed until the fire went out. {A_He} kept the page. I "
     "should have opened that door myself, so that the page was all {A} had to carry home."),
    ("*", "", "THE ONE THAT PLAYED DEAD",
     "The Stalker lying in the hallway at {site} was the one {A} came here to find, and it opened its eyes when {A} "
     "knelt to close them. After the raid we went back to look for a lost knife, and {A} saw a body by the wall in a "
     "coat {A} knew. {A} held still for a count of three, then put the blade in hard under the jaw and kept a hand "
     "on it until it stopped. Afterwards {A} said it was only one person's weight, but it stays with you. I've made "
     "{A} sit by the fire tonight, and I'm sitting there too, because I don't think {A} should be alone with it."),
    ("*", "", "THE TUNE IN THE STAIRWELL",
     "{A} found {Q} today at the bottom of a dark stairwell near {site}, turned into a Clicker. During the raid {A} "
     "had seen {Q_his} initials cut into a door frame there, fresh enough to matter, so once the {enemy} had gone we "
     "went back with a lamp. The shooting had already drawn the infected into the building. We heard the clicking "
     "below us, and {A} told me to stay still and not make a sound. Then {A} hummed the tune {Q} used to sing to "
     "{A_him} at night, so that it would come to {A_his} voice and not to mine, and it came straight up the stairs. "
     "{A} put the knife in under its jaw and held on until it stopped moving. I should have been the one making the "
     "noise, and I let {A} do it because I was afraid."),
    ("W", "", "ONE ROUND FROM THE RAMP",
     "{A} shot the person {A_he} came here to find today at {site}, one round, after it had turned into a Runner. "
     "After the raid the gunfire had drawn infected toward the ramp, and {A} was covering our wounded from the top "
     "when a Runner came up the street, fast and screaming. {A} took the shot, a clean one, the best shot {A} has "
     "ever made. It was only when we walked down to check that {A} saw the face. A dog handler had to take {A} by "
     "the sleeve and lead {A_him} back to the trucks. I'm putting {A} on kitchen duty for the next two days, and "
     "anybody who calls it a punishment will answer to me."),
    ("W", "", "THE RATION CARD IN THE LINING",
     "{A} found the person {A_he} came to the FOB to look for today, turned, in a doorway near {site}, and {A} was "
     "the one who shot it. After the raid we walked the edge of the site picking up the shells the Scars had "
     "dropped, because we were low, and the gunfire had brought infected in. One came at us out of the doorway in a "
     "quilted FEDRA jacket, and {A} put two rounds in it before {A_he} saw the jacket properly. Sewn into the lining "
     "was an old QZ ration card with a water stain the shape of a thumb, and {A} knew that stain before {A_he} read "
     "the name. {A} sat down in the doorway, read the name out loud three times, and then tore the lining open to "
     "take the card. {A} keeps asking me whether {A_he} would have fired if {A_he} had seen the jacket first. I "
     "don't know, and I don't think either of us is going to sleep tonight."),
    ("W", "", "THE DOG SAT DOWN",
     "The patrol dog found {Q} at {site} after the raid, and {A} ended it alone. We had brought the dog to sniff out "
     "our dropped gear before the infected came in, and at a closed door it stopped and sat with its tail still, the "
     "way it is trained to when it smells the turned. {A} knew the boots lying in the doorway, so {A} told the "
     "handler to hold the leash and opened the door alone. {Q} was inside, turned and past answering. It took one "
     "stroke. When {A} came out, the dog licked the back of {A}'s hand once and stayed sitting. I gave that dog half "
     "my supper, and the handler can take it up with me."),
    ("S", "", "THE LIGHT IS NOT PUT OUT",
     "{A} found the one {A_he} came to the island to look for today, in the brush near {site}, and the Light had "
     "already gone out of that face. When the raid was over and we were carrying our wounded to the boats, the "
     "infected came out of the trees toward the noise, and {A} saw that one of them wore the grey sash of {A_his} "
     "old village. {A} lifted the hammer and could not bring it down, so {A_he} asked me to do it, and said the "
     "prayer for the turned out loud while I did: \"The Light is not put out by this.\" It took one blow. Afterwards "
     "{A} washed both hands in the creek for a long time, though {A_he} had touched nothing. I have put down "
     "strangers before without my hands shaking, and today they shook the whole way home, because {A} was watching "
     "me."),
    ("S", "", "ASH ON THE FOREHEAD",
     "Today {A} found the person {A_he} crossed the water to look for, near {site}, and that person had turned. When "
     "the raid was over and we were loading the boats, {A} saw a strip of blue cloth knotted to a post in the way "
     "{A_his} family marks a path, and begged to follow it before dark. Two of the fishermen and I went with "
     "{A_him}. The shooting had drawn infected out of the trees, and one of them stood in a shed at the end of the "
     "path with the blue headscarf {A} had described to us on {A_his} first night still tied round its neck. {A} "
     "took my hammer and did it with one blow, and would not let any of us do it instead. Afterwards {A} marked its "
     "forehead with ash from a dead fire, the way the Elders mark our own dead, and knelt there until we had to lift "
     "{A_him} by the arms because the light was going. We came through that place on a raid last month, and I would "
     "not let us stop to search the sheds."),
    ("S", "", "THE ARROW KEPT",
     "{A} put an arrow through {Q} at {site} today, after the raid, because {Q} had turned and was running at us. "
     "Infected were already coming toward the noise of the raid, and we were carrying our wounded out when {A} heard "
     "the sharp, falling cry of a Runner behind us. {Q} stood in the doorway, and {A} knew {Q} by the crooked "
     "shoulder. \"Forgive me,\" {A} said, and the arrow went true. Afterwards {A} drew it out, wiped it in the grass, "
     "and bound it to {A_his} own bow with a strip torn from a sleeve. Her Light have mercy on {Q}. I was carrying a "
     "wounded raider and could not have shot, and {A} did what I could not."),
]

POOLS["week.2"] = [
    ("W", "", "APPLES FROM THE ROOFTOPS",
     "The first apples from the rooftop trees came in today: small, brown in the middle and full of worms. {Cook} "
     "stewed every one of them in an oil drum, worms included if I'm honest, and our crew ate stewed apple at three "
     "meals in a row. Not one person complained, and one of the kids ate the cores as well. The apples are all gone "
     "now, so tomorrow's raid has to bring home something that lasts longer than three meals."),
    ("W", "", "ASLEEP ON THE RAMP",
     "Two of ours fell asleep on the ramp during their watch last night, because I had put them on the morning raid "
     "and the night watch on the same day. Isaac found them on his walk at six and didn't wake them, and he told the "
     "sergeant to let it go. The sergeant let it go as far as the yard and then shouted at them in front of everyone "
     "until one of them was shaking. They didn't make a single excuse. I made that rota, so I went and told the "
     "sergeant so, and got shouted at too, and the whole yard watched that as well. We are only {n}, and I can't "
     "keep putting the same people on both jobs. Damn it, I'll stand one of those watches myself tomorrow."),
    ("W", "", "MASKS TO THE GATE AGAIN",
     "The patrols are wearing masks all the way to the gate and back this week, because spores have been drifting "
     "out of the flooded blocks to the east and two of the dogs came back sneezing. The sergeant checked every mask "
     "in our crew this morning and found three with cracked filters. Filters are the one thing the quartermaster "
     "won't give a new crew, so until our raids bring some home, those three breathe through damp rags folded four "
     "times. One of them coughed all through supper and wouldn't let {medic} look, out of fear of being taken off "
     "the raids. At the raid site tomorrow, every mask we pass gives up its filter before I look at anything else."),
    ("S", "", "BLACKBERRIES",
     "The children went along the shore path with pails for blackberries this morning, because the raids have "
     "brought home nothing sweet in two weeks. They came back scratched and purple to the elbows with about a third "
     "of what they had picked, and everyone could guess where the rest had gone. The Elders didn't scold them. One "
     "Elder told them the Prophet once lived for a week on less, and the smallest child asked whether the Prophet "
     "ever found the bush by the old wall. The berries made one pot of jam for {n} people, and it was gone by the "
     "second evening. The children shouldn't have to climb through thorns for something sweet, and that is my job, "
     "not theirs."),
    ("S", "", "MORE NETS THAN FISH",
     "There were more nets drying on the stones this week than fish on the racks, and the fishers have stopped "
     "joking about it. The Elders blessed the mending anyway. Until the nets bring something in, everything we eat "
     "comes from the raids, so tomorrow I'm taking the strongest fisher with us."),
    ("S", "", "A HUT OF OUR OWN",
     "The Elders gave our crew a hut of our own this week, the one by the drying sheds that has stood empty since "
     "the family who built it was lost to the Wolves. Until now we slept wherever there was room on the hall floor. "
     "All {n} of us sleep in it now, and it is too small, and nobody minds. On the first night the children from the "
     "next hut brought us a pot of kelp broth, because they had heard we had nothing to cook with, and they stood in "
     "the doorway until we had eaten every drop so that they could take the pot back. Before this week is over I "
     "mean to send a full pot back to them, and that takes a better raid than our last one."),
]

POOLS["week.3"] = [
    ("W", "", "THREE ON COTS",
     "Our crew starts the third week with three people on cots in the infirmary, because last week's raids sent home "
     "a broken ankle, a stab wound through the thigh and a hand crushed flat under a crate. {Medic} keeps them in a "
     "row by the door so that the rest of us can visit without getting in the way. The one with the crushed hand "
     "asks me every time I come in whether those fingers will ever close around a rifle again, and I don't know what "
     "to say. Three on cots out of {n} means everyone else runs in sooner and waits less. All three of them need to "
     "be back on their feet before the week is over, and that means bringing home painkillers and not only food."),
    ("W", "", "BURNING OUR OWN SEATS",
     "Work parties went out today to strip the old bleachers for the kitchen stoves, one plank at a time, and the "
     "noise of the pry-bars carried across the field from dawn to dusk. A recruit said we were burning our own "
     "seats, which is true. The quartermaster wrote down every plank anyway, and when I asked why, the answer was "
     "that somebody would want to know after the war. We are burning seats because the raids haven't brought home a "
     "single drum of fuel. Next week I want the bleachers left alone, and that means a fuel drum on our truck."),
    ("W", "", "SOCKS FOR RIFLE OIL",
     "There is a trade going on under the stands this week: three pairs of wool socks for one clean rag soaked in "
     "rifle oil. Nobody has told Isaac. Our crew is on the socks side of it, because our raids brought home a box of "
     "wool socks and nothing to clean a rifle with, and our rifles were jamming. Now they are clean and the west "
     "stand crew has warm feet. If Isaac finds out, I'm going to say it was the quartermaster's idea."),
    ("S", "", "THE BOAT-KEEPER WANTS TAR",
     "The boat-keeper asked me today to bring home tar, or anything that will seal a hull, because three of our five "
     "boats leak so badly that someone has to bail the whole way out to the kelp beds. Bailing takes a pair of hands "
     "off the nets on every trip. The boat-keeper has been stuffing the seams with rags and pine pitch, and that "
     "holds for about a day. The boats bring in a third of what the village eats. I said I would look, but that food "
     "comes first, and the boat-keeper pointed at the leaking boats and asked me how much food they would bring in "
     "once they sank. Tar goes on the list for tomorrow, right under food."),
    ("S", "", "THE ELDERS TAKE LESS",
     "The Elders have taken half portions at supper since the start of the week, so that the raiders can have a full "
     "bowl, and nobody noticed until one of the children asked why the Elders' bowls were only half full. The oldest "
     "Elder said old people need less. That isn't true, and at morning prayer that same Elder had to hold on to the "
     "bench to stand up, and then sat down again before the prayer was over. The Elders should not go hungry so that "
     "we can fight. I went to the hall tonight and asked them to eat full bowls again, and they refused, so the only "
     "way to change it is to bring home more."),
    ("S", "", "THE SALT FISH BARRELS",
     "Barrels of salt fish were rolled up from the shore this week and stacked along the north wall of the hall, "
     "each branded with a household's mark so that nobody can be accused of taking from another. Our household has "
     "three barrels. The family next to us has seven, because they have been on the island for years and we came two "
     "weeks ago, and their youngest walked past our three today and counted them out loud. I counted the barrels for "
     "the whole village and then counted the mouths, and the barrels will not feed everyone until the twelve weeks "
     "are over. Our {n} mouths get three barrels. Every barrel we fill between now and the twelfth week has to come "
     "from the raids, and three is a poor start."),
]

POOLS["week.4"] = [
    ("W", "", "THE SLOWEST CREW",
     "Isaac stood on the ramp this morning and watched our crew drill on the field for half an hour, and when it was "
     "over he told me we were the slowest crew in the stadium. He didn't say it loudly, but our crew saw his face "
     "and understood. We are slow because we are hungry, and we are hungry because the raids have been bringing home "
     "three days of food for every four we eat. I didn't tell Isaac any of that, because he already knows, and he "
     "wants the next raids to fix it, not my reasons."),
    ("W", "", "THE TABLE BY THE WINDOW",
     "Our crew lost its table in the mess hall this week to the crew from the north gate, because they brought home "
     "more than we did and the sergeant gives the good tables to the crews that feed the camp. We eat on the steps "
     "by the serving hatch now, with the bowls on our knees. The kids think it's a picnic. Everyone else in the crew "
     "knows what it means, and today two of ours walked past the north gate table looking at the floor. That table "
     "goes back to us by the end of the week, and the only way to get it is to fill the trucks."),
    ("W", "", "ONE MORE MOUTH",
     "A recruit from the north gate crew asked me this morning to join ours, because their crew has lost so many "
     "people that the sergeant wants to break it up. The recruit is seventeen, carries well and has never missed a "
     "watch, and I wanted to say yes. But we are {n} on five days of food, and one more person is one more bowl "
     "every day until the end of the twelve weeks. I said no, and the recruit nodded as if no other answer had been "
     "possible. If our next raids bring home enough, I'm going to find that recruit and ask again."),
    ("S", "", "NAMED AT THE WATER",
     "The Elders held a dawn prayer on the shingle for the raiders this morning, and the whole village came down to "
     "stand behind us. The prayer named each raider in turn, so that everyone heard who was going out. One of the "
     "fishers, whose child was on the raid, stood at the water's edge and didn't move until the boats were out of "
     "sight. The village hands its people to me every morning. Tonight every one of them came back, and we brought "
     "two days of food with them, which is not enough to deserve that prayer."),
    ("S", "", "THE WELL IS LOW",
     "The well has dropped so low this week that the carriers lower the bucket on two ropes tied together, and the "
     "water comes up brown. {Medic} says to boil every drop, which uses wood we don't have. The children carry the "
     "buckets up in pairs and spill half of it on the steep path. Our raids have not brought home one clean water "
     "drum. Anything that holds water comes home with us tomorrow, so the carriers can fill it at the spring on the "
     "headland."),
    ("S", "", "HOT STONES IN RAGS",
     "The older ones in the village have been heating stones in the hearth every evening this week and wrapping them "
     "in rags for the raiders, one for each bruised back and stiff knee. They do it before they eat their own "
     "supper. By morning the stones are cold, and whoever wakes first carries them back to the hearth. I did it "
     "today. The raiders need meat more than warm stones, so tomorrow we bring meat."),
]

POOLS["week.5"] = [
    ("W", "", "THE GATE COUNT",
     "The lookout at the gate has started counting every raider out and every raider back, because a crew from the "
     "north gate came home one short last week and nobody noticed until supper. This morning the lookout counted our "
     "raiders out, and tonight counted them back in, two of them on stretchers, and the numbers matched. I have "
     "never been so glad of a number. Until the twelfth week, I need that lookout to say the same number twice every "
     "day."),
    ("W", "", "THE SOUP LINE",
     "{Cook} cut the potatoes thinner this week, so the soup is thinner too, and nobody calls it unfair, because "
     "{cook} eats the same soup. I counted the slices in my bowl at noon, and there were four. There's a rumour in "
     "the line that a pot is kept back for the cooks and the sergeants, so tonight I went and looked. There's no "
     "pot. There's one ladle and a very tired person holding it at the end of a long day. Anybody who wants to "
     "complain about the soup can come on the next raid and help me fill the damn trucks."),
    ("W", "", "THE DOG AND THE BREAD",
     "One of the patrol dogs got into our crew's bread box this morning and ate a whole day's bread for {n} people "
     "before anyone noticed. The handler dragged it out by the collar with crumbs all over its nose, and the kids "
     "cheered the dog. The grown-ups didn't, because that was the only bread until the next issue. {Cook} gave "
     "everyone an extra spoon of beans instead, and at supper the handler came by to apologise and brought half a "
     "loaf from the kennel staff's own share. Tomorrow's raid should bring home enough that a dog stealing our bread "
     "is only funny."),
    ("S", "", "TWO FISHERMEN WANT THE TRUCKS",
     "Two of the fishermen asked to be sent on the next raid instead of out with the boats. Their nets have come up "
     "light all week, and they told me that hauling empty nets while our crew fights for food makes them feel "
     "useless in front of their own children. I said no, because if the boats stop going out, the village loses the "
     "one meal a day it can count on, and our crew of {n} cannot feed everyone from the raids alone. The younger of "
     "the two threw a gaff down on the stones so hard that the hook snapped off, and then had to spend the whole "
     "evening by the hearth fixing it, which did nothing for anyone's mood. In the end I gave them a bargain: if the "
     "boats come home full the day after tomorrow, both of them can wait with the crew on the raid after that. Both "
     "of them were down at the landing at dusk checking every knot in the nets for the morning, and I already regret "
     "the bargain."),
    ("S", "", "THE FIRE IS KEPT",
     "The Elders have asked for the hall fire to be kept burning all week, never lower than embers, because the "
     "raiders have been coming home after dark and need a place to dry their clothes and have their wounds cleaned. "
     "A watch sits with it all night in turns of an hour. The children asked for the job and were refused, which was "
     "right, and they sulked about it. Last night the hour was mine, and I spent it boiling rags for {medic}, "
     "because we have run out of clean bandages and the old ones have to be used again. The cloth we brought home "
     "from the last raid is nearly used up. Tomorrow I'm filling a sack with clean cloth before anything else, even "
     "if it means leaving food behind."),
    ("S", "", "WHAT EACH HUT LACKS",
     "The Elders asked every hut on the island to name the one thing it lacks most, and I was given the job of "
     "writing the answers down. Most of the village came to the longhouse, so the list ran down both sides of the "
     "page. Fish hooks were named by nine huts, lamp oil by seven and needles for the nets by five. The fishermen's "
     "hut asked for nothing at all, because the oldest of them said it would be greedy to ask for hooks while the "
     "children are coughing, and the whole hall turned to look at {medic}. Medicine for that cough is what the "
     "village wants most, and so far our crew of {n} has brought home almost none of it. The Elders folded the list "
     "and handed it back to me. It goes in my coat on the next raid, and medicine goes in the packs before anything "
     "else on it."),
]

POOLS["week.6"] = [
    ("W", "", "THE FILTER CLOGGED",
     "The water filter in our block clogged this week, and since then every drop we drink has to be boiled first in "
     "drums at the end of the tunnel. Three people were burned on those drums in a single night because everyone is "
     "tired and careless, and one of ours has a blister the size of a palm across the back of one hand. {Medic} "
     "asked me to look for filter cartridges at the raid sites, or charcoal and clean sand if there are no "
     "cartridges. There are {n} of us and only so much fuel for boiling, and the quartermaster says the fuel will "
     "run out before the water does. Filters go at the top of the list for the next raid, above the tins."),
    ("W", "", "CLICKERS IN THE FLOODED BLOCKS",
     "The sentries on the north wall can hear Clickers moving in the flooded blocks every night now, and the new "
     "recruits have stopped talking on watch so they can listen. Last night one of them came down shaking and asked "
     "me whether the Clickers can get across the water. I told the truth: they can't swim, but they can walk the old "
     "bridges, and two of those bridges are still standing. The recruit went back up and stood the rest of the watch "
     "with one hand on the rail. There are {n} of us, and I want every one of us sleeping through the night by week "
     "twelve. Tomorrow I'm asking the sergeant to put explosives on the list for the next raid, so we can bring "
     "those two bridges down."),
    ("W", "", "BLISTERS GONE BAD",
     "{Medic} lanced two blisters this week that had gone bad, and one of our people may lose a toenail and the skin "
     "around it. Most socks in the block are now darned holes held together with thread, and people have started "
     "wrapping their feet in strips of blanket instead, which rubs even worse. The quartermaster says there are no "
     "socks in the stores and no wool to make any. There are {n} of us, walking on feet that are going to fail us "
     "before the twelve weeks do. We need wool from the raid sites, and that means opening the wardrobes and the "
     "bags we've been skipping because they're slow to search. Skipping them was my call, and I'll be the one "
     "searching them."),
    ("S", "", "ARE YOU AFRAID OF THE WOLVES",
     "A child asked me tonight whether I am afraid of the Wolves. I said yes, because the Elders teach us not to "
     "lie, and the child said that was all right, since I always come back. That child is counting on me to come "
     "back for seven more weeks, and so is everyone else at that table."),
    ("S", "", "A CHILD IS DUE",
     "A child is due in the village before the month is out, and the midwife came to me today because nothing is "
     "ready for the birth. There is no clean cloth left that hasn't been used on wounds, the only good needle "
     "belongs to the net-menders, and there is nothing at all to stop the bleeding if the birth goes badly. The "
     "mother-to-be walks up to the prayer house twice a day now to ask for Her Light on it, slowly, stopping halfway "
     "up the hill to rest. We go into the sixth week with {n} of us on the crew, and I would like the village to end "
     "the twelve weeks with one more soul than it has now. Clean sheets, thread and anything {medic} can use against "
     "bleeding come before food on the next raid, and if that birth goes badly because I came home without them, it "
     "will be my fault."),
    ("S", "", "THE SAME FEW ON EVERY RAID",
     "{Medic} asked me today to stop sending the same people out on every raid, because their wounds never get time "
     "to close. I went through my own lists and saw that it's true: there are {n} of us, and since the first week I "
     "have leaned on the same three because they are the best we have. One of them has a cut on the forearm that has "
     "torn open three times. I'll change the order for the next raid, even if it costs us."),
]

POOLS["week.7"] = [
    ("W", "", "HALFWAY",
     "We are halfway through: six weeks behind us, six ahead, and {n} of us in the block tonight. The quartermaster "
     "marked the day on the ration board in red, and a few people cheered, and then most of them went quiet when "
     "they worked out that halfway also means doing all of it again. One of the older soldiers asked me what my "
     "number is, meaning how many of us I think will walk out at the end. I said all of us. The soldier laughed, not "
     "unkindly, and said every crew leader says that at halfway. I'm writing it down here so nobody can say later "
     "that I didn't: all of us, and that means fuller trucks than we brought home in the first six weeks."),
    ("W", "", "CARDS FOR BOILED SWEETS",
     "A card game has run in the east tunnel all week, with three soft old decks and stakes in boiled sweets the "
     "quartermaster found in a raid crate. Nobody plays well. One recruit lost every sweet in the first hour and "
     "then sat behind the winner for the rest of the night, giving advice nobody wanted. By the end of the week most "
     "of the sweets had made their way to the kids, because the players kept losing on purpose whenever a kid sat "
     "down at the table. I lost four that way myself and didn't mind at all. It was the best week the tunnel has had "
     "since we came, and it cost a handful of sweets, so sweets are going on the raid list for our crew of {n}, and "
     "I don't care if the quartermaster calls it a waste of a bag."),
    ("W", "", "THE CUT THAT WON'T CLOSE",
     "One of our scouts has had a cut across the palm for two weeks that won't close, and this week the sergeant "
     "finally took the scout off the roster. {Medic} has cleaned it every morning with boiled water, because the "
     "antibiotic cream ran out the day after the cut, and every morning the edges are a little redder and the smell "
     "is a little worse. Today the redness had climbed past the wrist. {Medic} says that if it reaches the elbow, "
     "the hand will have to come off to save the arm. The scout sits on the bunk practising making a fist and can't "
     "close it past halfway. We came home from the last two raids without a single tube of cream, and I picked which "
     "rooms we searched both times. I'm not coming home from the next one without antibiotics."),
    ("S", "", "THE STORY OF THE FIRST CROSSING",
     "The oldest fisherman told the whole story of the first boat across the strait tonight, from the Prophet's call "
     "to the landing, and it took until the lamps burned low. The children fell asleep on the boards one by one, and "
     "the young deacons carried them to their beds. Near the end the old fisherman got the number of oars wrong, and "
     "three children woke up at once to correct it and then went straight back to sleep. We are halfway through the "
     "twelve weeks ourselves, {n} on the crew, and the village will tell our story one day too. I want it to be a "
     "story where everyone gets home, and I have six weeks to make it one."),
    ("S", "", "FEATHERS FOR THE SICK BEDS",
     "The children plucked a dead gull on the shingle today to stuff a pillow for the sick beds, because the old "
     "pillows were burned weeks ago with the fever on them. An Elder told them that whatever dies gives something "
     "back. There are {n} of us on the crew, and any of us could be on that pillow next. I want medicine on the "
     "shelf before anyone needs it, so tomorrow I search the pharmacies first."),
    ("S", "", "CANDLES FOR THREE THINGS",
     "We are down to the last tallow candles, so the Elders have asked that this week they be lit only for the sick, "
     "for the writing of names, and for births. Everything else is done by the hearth or not done at all. Last night "
     "a child woke screaming from a bad dream and there was no light to show there was nothing in the room, so the "
     "child's father carried the child down to the hearth and sat with it until morning. We are {n} on the crew, and "
     "on every raid we walk past lamp oil because it is heavy and food is lighter. Next time I'll carry a can of it "
     "home on my back, food or no food."),
]

POOLS["week.8"] = [
    ("W", "", "ROLL CALL",
     "At roll call this morning the sergeant read out our block, and {n} of us answered. One recruit also answered "
     "for a bunkmate who is in the infirmary with a fever, out of habit, and then stood there red in the face while "
     "the sergeant crossed the name off for the day. We have five weeks left. Afterwards the sergeant stopped me to "
     "ask how long that bunkmate will be laid up, because the roster for the next raid has no slack in it. {Medic} "
     "says four days with no medicine and two with it, and that without it the fever could move into the chest. We "
     "have none, so the next raid has to bring it home, and I'll tell the whole crew that at the trucks tomorrow "
     "before anyone gets out."),
    ("W", "", "A TOOTH ON THE TUNNEL FLOOR",
     "{Medic} pulled a tooth today with a pair of pliers on the tunnel floor, by lantern light, because the tooth "
     "had gone black and the jaw around it had swollen to the size of a fist. We had nothing to numb it with, since "
     "our last raids came home without painkillers, so the sergeant and I held the patient's head while {medic} "
     "worked the tooth loose. It took four pulls, and the patient bit through the rag between the teeth on the "
     "third. Afterwards the patient got a spoon of the quartermaster's brandy, and three recruits who had been "
     "watching asked for one too and were told no. There are {n} of us, and the next one of us who needs a tooth out "
     "should get something for the pain. Painkillers are the first thing I look for on the next raid."),
    ("W", "", "THE DOGS ARE THIN",
     "The dog handler came to me today because the patrol dogs are getting too thin to run a full patrol. One of "
     "them lay down halfway round the outer fence this morning and had to be carried back, and you can count every "
     "rib on it. The dogs get what is left after the people eat, and lately nothing is left. What the handler asked "
     "for was anything we bring home that people won't eat: old dog food, bones, the fat we scrape off the tins. "
     "There are {n} of us, and those dogs smell the infected long before any sentry can see them. I'm putting dog "
     "food on the raid list, under the food for people."),
    ("S", "", "BREAD WITH ASH IN IT",
     "The bakers ran out of salt this week and used hearth ash in the dough instead, so every loaf has a grey crust "
     "and a bitter edge. The children ate it and said it tasted of fire, and an Elder told them that was right, "
     "because bread is the work of fire. It tastes of ash. Salt also keeps the fish, and without it the drying sheds "
     "are a race against the flies, so twice this week we threw out racks that had gone bad before they dried. Every "
     "raid site we've been to has had salt in its kitchens, and we left it there each time because it is heavy and "
     "doesn't fill a belly. Those spoiled racks were two days of fish for all {n} of our crew, and I was the one who "
     "said salt could wait."),
    ("S", "", "FOREHEADS AT THE CHANGE",
     "The watchers on the wall have started touching foreheads when they change over, so that each one knows the "
     "other is still all right. An Elder called it foolish at first, then stood a watch and did it too. I touched "
     "foreheads with three of our crew tonight, and I want to be doing it with all {n} of us in week twelve."),
    ("S", "", "THE CHILDREN'S PLAY",
     "The children put on a play of the Prophet's crossing tonight in the prayer house, with a blanket for the sea "
     "and a ladder for the boat, after so many days of practising in secret. The child playing the Prophet forgot "
     "every line and said \"Follow me\" over and over until the others started moving, and even the Elders laughed. At "
     "the end the children asked our crew to stand, all {n} of us, and they sang the blessing for those who go out. "
     "We have been going out for seven weeks, and nobody had done that for us before. I'm bringing every one of "
     "those children something from the next raid, even if it is only a pencil."),
]

POOLS["week.9"] = [
    ("W", "", "ONE TRUCK LEFT",
     "We are down to one working truck, and the mechanic says it has fuel for four more raid days if nothing else "
     "goes wrong. The second truck broke a connecting rod in its engine last week and is sitting on blocks in the "
     "yard, and the mechanic has been under it every evening looking for a part we don't have. Without a truck we "
     "carry everything home on our backs, and half of whatever we win stays behind at the raid site. There are {n} "
     "of us, with four weeks left. Fuel and a connecting rod go at the top of the list, above food, and I'll explain "
     "that to anyone who goes hungry because of it."),
    ("W", "", "THE LAST OF THE COFFEE",
     "The last real coffee in the block came out of the bottom of a tin today, enough for one sip each if the cups "
     "went round slowly. Nobody swallowed fast. One recruit cried halfway through, and the sergeant took the cup out "
     "of the recruit's hands and held it until the crying stopped. If I find coffee at a raid site, it comes home "
     "before the ammunition, and I don't care who yells at me."),
    ("W", "", "THE SENTRY WHO SAT DOWN",
     "One of our sentries fainted on the high rim this morning and was found sitting against the parapet, awake but "
     "too weak to stand. {Medic} says it was hunger: our sentry had been eating half rations for a week to send the "
     "other half to a sick friend in the infirmary, and nobody knew. Two of us carried the sentry down the stairs "
     "between us, and the whole way down the sentry kept apologising for leaving the post. There are {n} of us, and "
     "four weeks left. I want enough in the stores that nobody has to choose between a friend and their own legs, "
     "and right now there isn't enough. Fuck."),
    ("S", "", "BONES BOILED A THIRD TIME",
     "{Cook} boiled the fish bones a third time today, and the grey water was passed round in cups at supper because "
     "there was nothing else. The children got the first cups and the Elders the last. It tastes of almost nothing. "
     "One of the fishermen drank it down and then sat holding the empty cup in both hands until the hearth burned "
     "low, and when I held out mine, the fisherman pushed it back toward me. We are {n} on the crew with four weeks "
     "to go, and real food has to come from the raids, because the sea is not giving it. Whatever meat this village "
     "eats in the last four weeks has to come home on our backs, and I'm the one who decides where we search."),
    ("S", "", "EVERY HUT ANSWERED",
     "At dusk the watch whistled the long call along the shore, and every hut on the island answered, one after "
     "another, all the way round. It means everyone is inside and accounted for. In four weeks I want our hut to "
     "answer for all {n} of our crew, and the raids will decide whether it can."),
    ("S", "", "ONE STONE FOR EVERY BLADE",
     "This week the whole village sharpened every blade on the island on a single wet stone, taking turns: hatchets, "
     "machetes, the long gutting knives. The line went down the shingle and back, and it took two days to reach the "
     "end of it. The oldest Elder said that in the last weeks everything we have will be needed. I sharpened my own "
     "knife twice, and then a child's knife that is too small for anything but fish. There are {n} of us on the "
     "crew, with four weeks left, and I don't like to think about what those blades are being readied for. I'll make "
     "sure the raids bring home enough that the children's knives stay in the kitchen."),
]

POOLS["week.10"] = [
    ("W", "", "A NAME IN PENCIL",
     "The sergeant rewrote our duty rota this morning for the {n} of us who are left, and every shift on it is now "
     "two hours longer than in the first week. Where a name had been crossed out in pencil, the sergeant simply "
     "moved the lines up, so the rest of us cover the gap without anyone saying out loud whose it was. My own watch "
     "went from four hours to six. Tired people go down faster at the raids, and the ones who go down are the ones "
     "who come home needing stitches; last week {medic} put in more stitches than in the three weeks before it. I "
     "took the extra night watch myself so that the people with fresh stitches can sleep. I can do that for one "
     "week, but there are three left."),
    ("W", "", "THIRTY SECONDS OF A SONG",
     "The signaller caught about thirty seconds of an old song on the radio last night, and everyone in the east "
     "tunnel stopped eating to listen until the static took it back. Then the signaller turned the dial back to the "
     "patrol channel, because the radio is down to its last pair of batteries and those are meant for patrols. One "
     "of the kids asked me afterwards whether the people playing the song have enough to eat, and then whether they "
     "would share it with us. I didn't have an answer to either question. We came home without batteries from every "
     "raid last week, because I keep telling everyone to fill the bags with food first. Tomorrow batteries go on the "
     "list right under food, so the signaller can keep listening for that station."),
    ("W", "", "STROKES BEHIND THE WATER BARREL",
     "One of the kids has started a tally on the wall by the stove, one grease-pencil stroke for every day left in "
     "the twelve weeks, and this morning there were twenty-one. Isaac saw it on his walk through and had it painted "
     "over. By evening it was back, smaller, behind the water barrel, and this time he walked past it. Twenty-one "
     "days is not a lot of raids, and I already know we can't afford to waste a single one of them."),
    ("S", "", "A MEAL IN SILENCE",
     "The Elders asked the whole village to eat tonight's meal in silence for the people we have lost since the "
     "first week, and we did. For the length of the meal there was nothing but spoons on wood and the boats knocking "
     "at the landing. The children found it hardest, and one of them started crying halfway through and was allowed "
     "to go outside. We are {n} at the benches now, and the empty places are easy to see when nobody is talking. I "
     "counted them without meaning to. Some of those places are empty because the raids I led came home short and "
     "the sick had nothing to help them. I'm going to eat my next meal alone, in silence, because I owe them that "
     "much."),
    ("S", "", "ANOTHER BOLT OF CLOTH",
     "The weavers cut a new bolt of burial cloth today and stacked the lengths by the hall door, because the first "
     "bolt is used up. Ten weeks ago that first bolt looked like more than we would ever need. The oldest weaver "
     "told the children it was only being ready, but every child in the village can count, and I watched two of them "
     "counting the lengths with their fingers and then counting heads at supper. Two of the people we wrapped in the "
     "old cloth died of fevers that medicine could have stopped, if the raids I led had brought any home. The {n} of "
     "us who are left walk past that stack every morning. I want it untouched when the twelfth week ends."),
    ("S", "", "THE LAST OF THE HEMP",
     "The last coil of hemp cord in the village was cut up today and shared out, a hand's width to each household, "
     "because after so many days of hard use the nets have more holes than knots. The Elders kept no piece for "
     "themselves. The fishers mended the deep-water net first, since it brings in the most, and even with every "
     "piece tied in there is still a gap in one corner as wide as a child's arm. Without more rope that net cannot "
     "go out, and without it the deep-water catch is lost to the whole village. Tonight I asked the Elders to let me "
     "look for rope on the next raid as well as food. They agreed, as long as the rope does not cost us a single "
     "tin, so I will have to carry both."),
]

POOLS["week.11"] = [
    ("W", "", "THE WEST STAND CREW",
     "The crew from the west stand brought home a full truck today, and our crew stood by the gate and watched it "
     "being unloaded: four crates of tins, a drum of fuel and a whole sack of flour. At supper everyone at our table "
     "ate with their eyes on the west stand table. One of ours asked me what they're doing that we aren't. I said "
     "they have more people, which is true, and that they've had more luck, which is only partly true. The rest of "
     "the answer is that I've pulled us out of the raid sites early on bad days so that nobody else gets hurt, and "
     "we have come home light because of it. Tomorrow we stay until the bags are full, and whoever gets hurt because "
     "of that is on me."),
    ("W", "", "THE DOG HANDLER'S TIN",
     "The dog handler asked me this morning to bring back anything a dog can eat, because the kennels are down to "
     "scraps and two of the patrol dogs can no longer finish a walk along the wall. The handler knows the people "
     "come first and didn't argue about it. But the dogs warn the wall before the Scars get close, and a dog that "
     "can't walk the wall warns nobody. At supper half of our crew put a spoonful of their own stew into the "
     "handler's tin without being asked, and I put in two. We can't feed the kennels out of {n} bowls for long. So "
     "the dogs get a bag of their own from tomorrow's raid, and I'll carry it myself."),
    ("W", "", "A LETTER FOR WHOEVER HAS THIS",
     "An unsigned letter has been going from hand to hand in the east tunnel this week, addressed to whoever has "
     "this. It says what should be done with a pair of boots, a knife and a photograph if the person who wrote it "
     "doesn't make it to the end of the twelve weeks. Everybody has read it, and everybody has put it back in the "
     "same coat pocket on the hook by the stove. I read it twice. I'm fairly sure I know whose handwriting it is, "
     "because only one person in our crew writes a seven with a line through the middle. That person has gone out on "
     "every raid since the first week and has never once asked to wait at the trucks. Tomorrow I'm putting that "
     "person at the back of the line, and I'm not going to explain why."),
    ("S", "", "THE LAST OF THE LAMP OIL",
     "The oil in the hall lamp is down to a finger's depth, and the Elders have decided to let it burn to the end "
     "instead of saving it. A child asked an Elder what would happen when it goes out, and the Elder said we would "
     "sit together in the dark and listen to the sea. The child said that sounded fine. At the last raid site I "
     "passed two oil jars and left them behind because they were heavy and I wanted the space for fish, and nobody "
     "argued with me. The lamp has perhaps eleven nights left in it. I want it burning in the hall on the last night "
     "of the twelfth week, with every one of us under it, so tomorrow I'm looking for oil until the others drag me "
     "back to the boats."),
    ("S", "", "THE BANNER MENDED",
     "The Prophet's banner came down from the hall rafters this week to be mended, because ten weeks of smoke have "
     "rotted the cloth along the top edge. The weavers had nothing left to patch it with, so they unpicked a robe "
     "that came home from one of our raids and used that. The new strip is darker than the rest, and everyone "
     "notices it. An Elder told the children it is right that the banner should carry something the raiders brought "
     "home. The weavers sewed until the light went, and one of them pricked a thumb so often that the last stitches "
     "are rust-coloured. The banner goes back up for the last prayer of the twelfth week. Today's raid sent two of "
     "ours home with deep cuts, so I can't promise that every one of our {n} will be standing under it."),
    ("S", "", "THE BED BY THE HEARTH",
     "The Elders gave up the bed by the hall hearth tonight to whoever in the village is most worn out, and everyone "
     "chose the night watcher who stood the wall all night and then came on the raid this morning. On the walk home "
     "the watcher fell asleep twice on the path and had to be held up by the others. The watcher was asleep again "
     "before the blanket was tucked in, and the Elders slept on the bare boards beside the fire. With only {n} of "
     "us, everyone who can stand is doing two jobs, and I'm the one who asked the watcher to take on the second. I'm "
     "keeping the watcher home from tomorrow's raid, even though we need every pair of hands out there."),
]

POOLS["week.12"] = [
    ("W", "", "THE LAST ROLL CALL",
     "At dawn the whole garrison fell in on the field for the last roll call of the twelve weeks, and the sergeants "
     "read every name out loud. After each name there was a pause, and then \"Here.\" The pauses were not all the same "
     "length, and everybody heard the long ones, where a crew had to remember that somebody was not there to answer. "
     "Isaac walked the line once and looked at faces. When our crew's turn came, {n} of us answered, and the one "
     "with a jaw wired shut for days answered by banging a fist on the rail. I said my own \"Here\" too quickly, "
     "because I was afraid of the pause before it. At the end of this week I want the same number to answer."),
    ("W", "", "THE FLOODLIGHTS BURN LOW",
     "The generator ran out of good fuel last night, and the floodlights dimmed to a dull orange and left half the "
     "stadium wall in the dark until morning. The mechanics are running it on fuel cut with cooking oil, and it "
     "coughs every few minutes. The sentries on our stretch counted their bullets by feel, and one of ours dropped a "
     "magazine over the wall in the dark and had to go down a rope for it. Fuel is one more thing our crew has left "
     "at the raid sites, because the drums are too heavy to run with. If the generator quits, we stand the wall in "
     "the dark, the same way we've learned to eat with less. Hell, we've had practice. Tomorrow two of us carry a "
     "drum home between them, whatever it costs us in tins."),
    ("W", "", "THE PEACHES",
     "I opened the tin of peaches tonight that our crew has been saving since the second week, because I would "
     "rather everyone went into the last week of raids with something sweet in their mouths than kept it for a day "
     "that may not come. It went around the table on a single spoon, a slice for each of {n} people, and the juice "
     "went to the kids. Nobody hurried. {Cook} licked the lid clean and then pretended not to have done it. We have "
     "put almost nothing else by, and when I laid it all out tonight, it fit on one shelf. Whatever we eat after "
     "this week depends on what we bring home in the next seven days."),
    ("S", "", "THE LAST FIRE ON THE SHORE",
     "The Elders lit the biggest fire of the twelve weeks on the shingle tonight and had the last of the smoked fish "
     "cooked over it, because I asked them to: the raiders have eaten half portions for a month, and I wanted them "
     "strong for the last week. Nothing was saved for the morning. The children ate until they had to lie down on "
     "the stones, and one of the old fishers cried into the bowl and kept eating. For one evening nobody in the "
     "village counted spoons, and the raiders went to bed with full stomachs for the first time since the fourth "
     "week. The sheds are empty now. Every meal after tonight comes from the raids I lead this week, and I'm the one "
     "who wanted it this way."),
    ("S", "", "THE NAMES ARE SUNG",
     "Every name of the faithful who have died in these twelve weeks was sung around the fire tonight, each voice "
     "taking one name and passing the chain on to the next. It took most of an hour. I sang two names, both of "
     "people who were hurt on raids I led and died at home because we had nothing to treat them with. Both were "
     "carried back alive and lasted most of a night on {medic}'s table, and I sat with each of them until the end. "
     "My voice went on the second name, and the Elder beside me kept a hand on my back until I finished it. This "
     "week the raids have to bring home enough that nobody needs to learn a new name for that chain."),
    ("S", "", "THE FACES ON THE SHORE",
     "The Elders opened the hall door at dawn on the first day of the last week and told us to go out and look at "
     "each other. All {n} of us stood on the shore in a line, the way we stood on the first day, and the Elders "
     "walked along it slowly and touched every shoulder. I looked at the faces, and then I looked for the missing "
     "ones, and I kept looking for too long. Some of them would still be here if I had kept us out at the raid sites "
     "an hour longer on the bad days, and come home with medicine instead of excuses. The Elders say the last week "
     "is for finishing well. Finishing well, for me, means nobody else missing from that line."),
]
