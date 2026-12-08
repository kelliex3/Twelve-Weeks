"""Wave-2 clan lore text: seekers (arrive, ask, find dead, find turned) and week beats 2..12."""
POOLS = {}

POOLS["seek.arrive"] = [
    ("*", "", "A PLANK OF DOORFRAME",
     "{A} put a plank on the table tonight before eating anything. It's sawn out of a door frame in {A_from}, "
     "covered in pencil lines that climb it in pairs, {A_hers} and {Q}'s, side by side, year after year, until the "
     "pairs stop. \"Anyone shorter than this, or taller, ask them if they know the other half,\" {A} said. The plank "
     "stayed on the table all night and nobody leaned on it. I measured myself against it later when no one was "
     "looking. Too tall for the first mark, too short for the last, so no help to anyone."),
    ("*", "", "A BELL AT DUSK",
     "{A} has a brass bell the size of a fist and rings it once at dusk, outside the gate. Three evenings running, "
     "until the sentry went out to ask what for. \"So anyone who knows the sound can find me,\" {A} said. It used to "
     "hang over the door of a shop where {A} and {Q} shared the counter. The sentry stopped asking and started "
     "counting the strokes. I count them too now. Can't help it."),
    ("*", "", "THE SCARF THAT NEVER ENDS",
     "{A} knits by the fire in the evenings, grey wool unpicked from three old jumpers, one row a night. The scarf "
     "is longer than a doorway now. \"It's for {Q},\" {A} said. \"A cold neck, always.\" Nobody asked how long it will "
     "go on. By the second week people were handing {A} dropped stitches to fix and spare balls of wool, and I've "
     "caught myself unravelling a sock for it. Not my best sock, mind."),
    ("*", "", "LABELS IN THE STOREROOM",
     "{A} offered to help the quartermaster and spent the whole first day reading every label in the storeroom: "
     "tins, crates, boxes scrawled in marker. {A} was hunting a handwriting, {Q}'s, the one that slants backward and "
     "crosses every seven. None matched. {A} did the room twice and restacked it as thanks. The quartermaster has "
     "never seen it so tidy and won't say a word about it, which tells me everything."),
    ("*", "", "THE SOUP WITH TOO MUCH GARLIC",
     "{A} spent the first week cooking {Q}'s soup: same pot, same heavy hand with the garlic, same hour every day, "
     "and carried a bowl round to anyone who would sit. \"Smell that?\" said {A}. \"If {Q} is anywhere downwind, that's "
     "how {Q_he} would find the place.\" Nobody laughed. On the fourth day we ran out of garlic and the cook sent to "
     "the trader for more. That's how far this has gone, and I don't even mind. It's good soup."),
    ("*", "", "A RIDDLE WITH A STUPID ANSWER",
     "{A} asks every stranger the same riddle, one from childhood with a ridiculous answer, because only {Q} would "
     "give the ridiculous answer and not the sensible one. People guess. Some are clever. {A} nods politely and "
     "writes nothing down. By the third day the yard kids knew it by heart and were sending themselves to the gate "
     "to try it on the traders, wrong answers and all. The traders are not amused. Good."),
    ("*", "", "BEANS IN THE WRONG SEASON",
     "{A} dug a strip along the fence and planted beans. Wrong season, anyone can see that. {A} waters them from a "
     "tin cup. \"If {Q} comes, there should be something to eat,\" {A} said. Nobody had the heart to say what the "
     "frost will do. A week on, the cook is out there with a cup of water too, quietly, when nobody's around. I saw. "
     "I'm keeping my mouth shut."),
    ("*", "", "THE SLOW COUNT OF FACES",
     "For the first month {A} stood at the gate in the hour the raiders come in and the traders come through, and "
     "looked at every face under every hood, one by one, like a person counting change. {A} said little. If a "
     "stranger glanced back, {A} nodded an apology and moved on to the next. It's turned into the quietest hour of "
     "the camp's day, and people have started pushing their hoods back before they even reach the post. I do it "
     "myself now. The strangers say it is odd. The regulars say it is the best part of the day."),
    ("*", "", "THE DAY IT WENT WRONG",
     "Tonight {A} told the whole table how {A_he} lost {Q}. All of it, flat, with street names: the corner, the bus "
     "shelter, the moment a hand came loose. Then {A} said, \"That's all I have,\" and picked up a spoon. Nobody said "
     "a word. Finally the oldest hand pushed a loaf across the table and said, \"Tell it again tomorrow. It gets a "
     "little lighter to carry.\" I think the old hand is right. I'd have said the same if I'd been quicker."),
    ("*", "", "THE MEDIC'S REGISTER",
     "The first thing {A} asked of our medic was the register: every body brought in since spring, with the scar, "
     "the tooth, the boot. The medic opened the book and turned it round. {A} ran a finger down every page without a "
     "sound, and at the end closed it gently and said, \"Thank you for writing them all down.\" The medic looked at "
     "the cover for a good while after {A} had gone. I sat with the medic a while after that and we didn't talk "
     "about it. Burying the dead is easier than keeping a book of them."),
    ("*", "", "THE OTHER ONE WITH THAT NAME",
     "A newcomer in camp shares {Q}'s name. {A} went to find them first thing and stood there until they said, "
     "kindly, \"Not me. Sorry.\" {A} said that was fine. But whenever someone shouts that name across the yard, {A} "
     "looks up first. So do I now."),
    ("*", "", "QUARTER PAST FOUR",
     "{A} has a wristwatch with a dead battery, its hands stopped at the minute {A} and {Q} were parted, and winds "
     "it every morning anyway. \"Quarter past four,\" {A} told the cook who asked the time. Within a week the gate "
     "guards were saying it to each other at the change of watch. It doesn't mean anything. Or it means still "
     "looking. Either way I've started saying it too."),
    ("*", "", "MENDING FOR NAMES",
     "{A} had nothing to trade but a needle, so {A} sits by the fire and mends whatever people bring: a split glove, "
     "a torn sleeve. The price is a name, any name, any scrap about {Q}. A week in, there's a heap of mended clothes "
     "and a list of fourteen names, none of them the right one. {A} read the list out with a perfectly straight "
     "face. \"A good start,\" {A} said. My coat has never been so well sewn, and I feel guilty about it."),
    ("*", "", "WHERE A FRIGHTENED PERSON GOES",
     "{A} drew from memory every place {Q} might go when afraid: the library roof, the water tank, the tower with "
     "the bell. The scouts took it for a patrol plan and one drew a circle. \"Check the high places,\" said {A}. "
     "\"{Q_He} always climbed.\""),
    ("*", "", "TEN WORDS ON THE WALL",
     "{A} wrote ten words on the common room wall in charcoal, at eye height: who {A} is looking for, where from, "
     "how long. Left the charcoal on the sill underneath. By the end of the week the wall below was a column of "
     "other people's ten words, each for somebody of their own, and {A} was standing in front of it with a bowl in "
     "each hand, reading. I never knew how many of us were looking. Now I do."),
    ("*", "", "NOT ASKING FOR HELP",
     "{A} asked for nothing the first night. At breakfast, bowls cleared, {A} said to the table, \"My {Q_rel} is out "
     "there. I'm not asking for anything. I'm asking you to look at faces.\" Nobody answered. Today, all over camp, "
     "people looked at faces."),
    ("*", "", "THE NICK IN THE LEFT HEEL",
     "Every morning {A} walks a slow loop of the mud outside the gate and studies the boot prints of whoever came in "
     "overnight: a size, a heel, a drag. {Q}'s left heel has a nick in it. On the third morning the scout who "
     "followed {A} out crouched down in the mud too and asked, \"Which nick?\" That's the first time anyone here has "
     "asked {A} a real question."),
    ("*", "", "THIRTY DOORS",
     "{A} knocked on all thirty doors in camp the first evening, asked each the same question in the same level "
     "voice, and thanked everyone. At the last door an old hand said, \"You should rest.\" \"{Q} would say that too,\" "
     "said {A}, and rested."),
    ("*", "", "A PINCH OF SALT FOR THE ROAD",
     "{A} brought one handful of salt from {A_from}, tied up in a rag, and gives a pinch of it to anyone who stops "
     "to hear about {Q}. \"For the road,\" {A} says, \"and for the people on it.\" By the fifth day the rag was thin. "
     "The cook, without being asked, tipped a measure out of the store into it and handed it back folded."),
    ("*", "", "WHAT THE TRADER KNEW",
     "The first trader through the gate after {A} came was stopped, given tea, and told about {Q}. The trader "
     "sipped, said nothing for a while, then named a town on the coast and said people like to end up there. That's "
     "all. It's nothing. It's a place. {A} scratched the name on the table with a nail, and by evening three raiders "
     "had come asking what the town looks like. So we have a direction, of a kind."),
    ("*", "", "A NAME ON A TIN CUP",
     "{A} scratched {Q}'s name into the lid of a tin cup and drinks from it every morning. When someone asks to "
     "borrow it, {A} says yes and watches them read the name and hand it back more carefully. Half the camp has "
     "drunk from it this week. I held mine with both hands."),
    ("*", "", "TAKING THE GATE",
     "{A} has taken the gate shift for anyone who wants off it, any hour. Nobody's volunteered for the gate in a "
     "month, so they handed {A} the log and ran. {A} read it from the first page, every name that came through in a "
     "season, looking for one name, and didn't find it. Then {A} wrote the next arrival in clean letters. Best gate "
     "log we've ever had. I want {A} to find that name and also keep the job, which is greedy of me."),
    ("*", "", "THE MIDDLE VERSE",
     "{A} taught the yard kids a clapping game from {A_from}. Long rhyme, long middle verse. \"Only {Q} and I knew "
     "the middle,\" {A} told them. \"If anyone ever sings you the middle, come and fetch me.\" They clapped it all "
     "week. Now the gate guards are humming the first half and leaving the middle out, very politely, in case "
     "somebody out there knows it. It is the most annoying song I have ever had stuck in my head."),
    ("W", "", "A REASON ON THE FORM",
     "At intake the sergeant read down the form and stopped at the box marked reason for enlisting. {A} had written "
     "{Q}'s name there. The sergeant said nothing about it, stamped the form, and under the name added the unit and "
     "the gate number, in pencil, in case the name ever comes through from the other side. That's more than the "
     "rules ask for."),
    ("W", "", "PAPERS FROM THREE ZONES",
     "{A} laid a fan of soft, stamped papers on the intake desk: FEDRA ration cards, one from every zone between "
     "{A_from} and here, and on each one, in {A_his} own hand, \"looking for {Q}\". The clerk has seen forgeries. "
     "These were too worn out to be forged. The clerk stamped them all and handed them back in the order they came. "
     "Damn, that's a lot of road."),
    ("W", "", "A CARD ON THE WALL OF THE MISSING",
     "There's a wall of paper under the stands now, by the old ticket booths: scraps, photographs and names pinned "
     "up for the missing. It gets bigger every week. {A} found a clear space at hand height and pinned a white card "
     "with {Q}'s name in square capitals. By dusk somebody had pressed a greasy thumbprint under it. That's what the "
     "old soldiers do when they've read a thing. I did it too, on my way past. It costs nothing and I'd want it done "
     "for mine. Mine's pinned up there too, further down, where the paper is older."),
    ("W", "", "SIX HOURS ON THE STATIC",
     "{A} sat in the corner of the radio room with a spare pair of headphones. The signaller allowed an hour. {A} "
     "stayed six, writing down every name that crossed the air: a number reader, a recipe read at half speed, "
     "stations a hundred miles off, all of it in scraps. At the end the signaller tore off the sheet and said, \"Same "
     "time tomorrow.\" I think the signaller was glad of the company."),
    ("W", "", "NEXT OF KIN",
     "{A} signed for a rifle and a box of rounds at the armory and, on the line marked next of kin, wrote {Q}'s "
     "name. The armorer looked at it. \"That's not who we'd call.\" \"It's who I'd call,\" said {A}. The armorer wrote "
     "it in. Nobody's going to read that book for any other reason now than that one line."),
    ("W", "", "A SEAT ON THE SUPPLY TRUCK",
     "{A} hitched a ride on the supply truck to the depot at the far end of the highway and spent the day asking the "
     "loaders about {Q}. The loaders talked about the road to Tacoma, about who was dead and who had gone west. {A} "
     "came back on the same truck after dark with a list of names written on the back of one hand and a loaf of "
     "bread somebody had thrown in. Names are something. I'll copy them off tomorrow before {A} washes. I'd have "
     "asked to go with {A}, but someone has to keep the books."),
    ("W", "", "THE PATROL LOG READ ALOUD",
     "{A} asked the duty officer to read out the past month's patrol log: every body found, every stranger turned "
     "back. The officer didn't have to, and did, flat, like a menu. Then {A} asked for it again, slower, with the "
     "descriptions. Ugly. I admire it."),
    ("W", "", "SLEEVES TO THE ELBOW",
     "At the gate the guards checked every arm and neck for bites, same as always. {A} held out both arms, sleeves "
     "rolled to the elbow, and gave {Q}'s name to the guard like a rank and number. The guard checked {A}'s neck, "
     "found nothing and waved {A_him} in. \"Take a bunk,\" the guard said. \"I'll ask my squad.\""),
    ("W", "", "THE DROWNED CITY FROM THE UPPER RING",
     "First night, {A} climbed to the top ring with binoculars on loan from the lookout and swept the drowned city "
     "street by street in the dusk. Every light is a camp, every moving shape a boat. {A} marked each one in a small "
     "book, to ask about. When {A} came down the lookout left the binoculars on the rail for the next night. Fine. "
     "Somebody has to check the boats."),
    ("W", "", "A COLD SUPPER AT EVERY TABLE",
     "{A} eats standing, every meal, at a different table in the mess tunnel under the stands, asking whoever's "
     "sitting there where they were before the FOB. Our people answered shortly: a farm outside Olympia, a ferry "
     "crew, a FEDRA cell. Four days in, {A} had eaten with the whole camp and learned nobody's story but one, and it "
     "wasn't the one {A} came for. I'm told {A} is going to start on the night watch next, since they eat late. "
     "Honestly I'd have given up by day two."),
    ("W", "", "DRILL, THEN ONE QUESTION",
     "{A} turned out for morning drill with the new recruits, ran the lap, stripped and rebuilt the rifle inside the "
     "time allowed, and then, sweating, asked the drill sergeant one thing: \"Where do the patrols go?\" The sergeant "
     "had heard that from half the recruits and for once answered properly, with a stick in the dirt: the roads, the "
     "bridges, the places no patrol goes back to. A recruit who asks a useful question is rarer than one who can "
     "shoot. Nobody ever drew me a map, I'll say that."),
    ("W", "", "AN OLD SOLDIER'S NOTEBOOK",
     "The old Fireflies keep to the end of the long table. {A} sat down among them, put the question, and was told "
     "to wait. Next morning one of them set a notebook beside {A}'s bowl: ten years of resistance in Seattle, the "
     "helped and the unhelped, name after name. {A} read it right through, and on the last page wrote one more name. "
     "I'd like to know whose."),
    ("S", "", "THE ROAD WASHED OFF",
     "Tonight the old women washed the road from {A}'s feet in a basin, as we do for everyone who comes to us tired. "
     "While they worked, {A} gave them {Q}'s name and the places {A_he} {A_has} looked. One of the old women said "
     "the name over the water three times and poured it out on the shingle for the sea to carry. Then {A} wept, the "
     "first time in two winters, {A_he} said afterwards. Both feet were still in the bowl. We left {A} alone with it "
     "and fetched dry cloth."),
    ("S", "", "A BOARD OF DRIFTWOOD",
     "{A} carved {Q}'s name into driftwood with a borrowed knife and stood it with the others against the sea wall, "
     "each for somebody missing. \"It won't go out with the tide,\" an old man said. \"That is what the wall is for.\" I "
     "touched it too."),
    ("S", "", "THE CUT CAN WAIT",
     "The Elders asked {A} if {A_he} would take the cut on the cheek, the mark of the faithful. {A} said not yet. "
     "\"Because {Q} will not know me,\" said {A}, \"not until {Q} has seen my face again.\" The Elders were quiet a long "
     "time, and then said the Prophet's door will wait, and the knife with it. I was surprised. I haven't seen the "
     "Elders bend before."),
    ("S", "", "THE FORGE AT THE LANDING",
     "New arrival, {A}, asked for the work nobody else wanted: the hammer at the landing forge, where every boat "
     "that puts in comes to have a rowlock mended. Between strokes {A} asks each boatman the same question, the name "
     "of the one {A} is looking for, and the boatmen answer in time with the blows, a no for every stroke. By "
     "evening the whole shoreline knew it. The smith, who hardly ever speaks, said, \"Tomorrow, again.\" I'd say {A} "
     "has found a place here, whatever else comes of it. The smith has put out a second stool, which is more than "
     "the smith has ever done for a person."),
    ("S", "", "THE SONG FOR THE MISSING",
     "The oldest of the faithful has taught {A} the song for the missing, slow, with a hum for every lost name, and "
     "sat with {A} while {A_he} found the shape of it. \"You sing the name into the hum,\" the old one said. \"That is "
     "the whole of it.\" {A} sang {Q}'s name into the hum and was told to sing it again at dusk, every dusk, for as "
     "long as it takes. I hope {A} has the voice for a long road."),
    ("S", "", "THE QUESTION OF THE APOSTATE",
     "On the first night {A} put a low question to an Elder: if {Q} had gone out among the apostates, would we still "
     "pray for {Q}? The Elder said we pray for all who are lost, even those who turned their backs, and that the "
     "Prophet's door has no lock. {A} went out to the sea wall and said it over, word for word, until it held. I "
     "followed as far as the steps. I did not want to be seen listening."),
    ("S", "", "FIRST SIGHT OF THE LANDING",
     "{A} stepped off the supply boat onto the island and did not look at the huts or the Elders. {A} looked at the "
     "faces on the landing, every one, a long count, and we stood aside and let {A} do it. When {A} had finished, an "
     "Elder said \"No,\" gently, to the question not yet asked. {A} said \"No\" too, and took the offered hand. It was "
     "the right way to arrive. I wish someone had taught me."),
    ("S", "", "BREAD ON THE SILL",
     "{A} leaves a heel of bread every night on the sill of the hut, an old habit from {A_from}, for whoever might "
     "come by hungry. The gulls take it. The children come to count the crumbs. When the baker heard about it the "
     "baker started adding a slice each evening and said the Prophet is the one who feeds, and the sill is as good a "
     "table as any. I think that's fair. I hope someone is feeding whoever {A} is looking for. The gulls have "
     "noticed that there's more now, and they have started bringing friends."),
    ("S", "", "A MAP IN THE WET SAND",
     "At low tide {A} drew the coast in the wet sand with a stick: bay, bridge, inlet, and the places a person could "
     "have gone. People gathered. An old fisher knelt and added an inlet from memory, another added a wreck, and by "
     "the time the tide came in and took it, the sand held a better map than any paper we own. {A} said the sea can "
     "keep it. I wish I had copied it first."),
    ("S", "", "A STRIP OF WEAVING",
     "{A} has a place at the weavers' bench now and learned the loom this week. The cloth {A} is weaving is in {Q}'s "
     "colours: the grey of a sweater, the green of a cap. When it was a hand long the weaver said it was the right "
     "size for a headband, a flag or a bookmark, and let {A} choose. {A} chose none and kept weaving. I think it's a "
     "road, not a thing. The weaver agrees."),
    ("S", "", "A BOW AND A PLACE ON THE WALL",
     "{A} was handed a bow and a place on the north wall and didn't complain, since from there you can see the whole "
     "shore path and any boat that puts in at night. {A} watches each arrival with the string slack and eyes on "
     "faces. The wall captain said nothing about it, and on the second night brought {A} a warmer cloak. We look "
     "after our own, even the new ones."),
]

POOLS["seek.ask"] = [
    ("*", "", "A FACE ON A RATION SHEET",
     "{A} drew {Q} on the back of a ration sheet, jaw too long, one ear too small, and handed it to the raider best "
     "with a pencil. The raider fixed the nose in two strokes. \"Like that?\" {A} made a sound that wasn't a word. It "
     "went in every pocket."),
    ("*", "", "THE LEAD AT THE FERRY",
     "A trader says someone like {Q} works a ferry crossing up the coast. {A} went straight to the squad leader and "
     "asked for a detour. The leader said it's a day out of the way and the road is bad. \"That's all right,\" said "
     "{A}. \"I'll walk it alone.\" The leader looked at {A}'s boots a long moment, then got out the map. We leave "
     "Thursday. I'm told it will rain the whole way."),
    ("*", "", "THE CRATE OF THINGS FROM THE DEAD",
     "The quartermaster keeps a crate of what raiders take from the dead: tags, lighters, keys, a spectacle case, "
     "held for the day someone claims them. {A} asked to see it and went through it item by item, like turning the "
     "leaves of a book. Nothing was {Q}'s. {A} asked the quartermaster to write on the lid: \"Ask for {Q} here.\" "
     "Done, in black marker. I watched it dry."),
    ("*", "", "TEA FOR EVERY TRADER",
     "Market day, {A} walked the whole row of traders' tables with a question and a cup of tea for each dealer, and "
     "traded questions for tea until the pot ran dry. One dealer remembered selling boots at a bridge market two "
     "summers back to someone with a limp like {Q}'s. \"Might be,\" the dealer said. \"People walk different when "
     "they're sad.\" {A} wrote it on a sleeve in charcoal. That's the third limp this month. Half the country limps."),
    ("*", "", "HUM IT FOR THEM",
     "{A} hums a tune for the returning raiders, plain and a bit flat. {Q} hummed it asleep, at work and when "
     "afraid, and a person can forget a face but not a tune. One raider said a busker on a barge played it. A "
     "thread. {A} has pulled on it for weeks."),
    ("*", "", "BLUE WOOL ON THE PACK STRAPS",
     "{A} tied a length of blue wool to every raider's pack strap. If a stranger asks what it's for, the answer is "
     "{Q}. \"It's only a name that gets carried about,\" {A} said. By Friday the blue had run out and somebody began a "
     "second colour, for their own."),
    ("*", "", "THE LIE THAT WAS KIND",
     "A raider told {A} yes, somebody had been seen, on a road two valleys over. The squad went quiet. {A} looked at "
     "the raider and said, \"You're lying.\" \"I wanted you to sleep.\" \"Don't,\" said {A}. \"Tell me no.\" The raider did, "
     "and {A} slept anyway."),
    ("*", "", "A SWAP OF MAPS",
     "The scout keeps maps of every road in a flat wooden case. {A} marked on them every place {Q} has ever been "
     "mentioned, and offered in trade a clear memory of a short cut over the river at {A_from}. The scout copied it "
     "twice. Fair trade."),
    ("*", "", "THE FERRYMAN ASKED FOR A WALK",
     "When {A} asked the ferryman about {Q}, the ferryman didn't shake the head. \"Show me {Q_him} walking away.\" {A} "
     "did the walk across the dock, a little stoop, one shoulder low. \"No,\" the ferryman said. \"But if I ever see "
     "that walk, I'll know it.\""),
    ("*", "", "THE THIRD NO",
     "{A} followed a rumour two days and came back muddy to the thigh with nothing, and told us gravely the person "
     "wasn't {Q}. We expected a collapse. {A} asked for the next one. \"Third no this month,\" said the lead. \"Good,\" "
     "said {A}. \"It narrows.\""),
    ("*", "", "A JAR FOR THE BRIDGE",
     "{A} sealed a note in a jam jar, {Q}'s name, the camp's name and the words \"we are here\", waxed the lid, and "
     "asked the squad to set it on the post of the footbridge where travellers rest. They did. Weeks later one of "
     "them passed again and found the jar open, the note gone, and a pebble and a feather in its place. Somebody "
     "read it, and answered in the only way they could."),
    ("*", "", "TELL ME THE SMALL THINGS",
     "{A} sat down with a raider from the stretch of coast where {Q} was last seen and asked not for names but for "
     "small things: what the market sold, which dogs barked, what the bridge-keeper wore. The raider talked for an "
     "hour, and at the end said, \"I'm sorry. It's all I have.\" \"It's more than I had this morning,\" said {A}, and "
     "thanked the raider for the bridge-keeper's hat."),
    ("*", "", "THE NAME SAID AT THE GATE",
     "Before every raid {A} stands at the gate and says {Q}'s name once, aloud, to the road, like a prayer or a "
     "goodbye. The squad has started waiting for it. When {A} is late they stand a minute longer. It costs nothing, "
     "which is why they do it."),
    ("*", "", "SLOWER AT THE GATE",
     "The guards check every raider's arms and neck for bites each morning, and {A} now stands beside them, looking "
     "at strangers' forearms for any scar that might be {Q}'s. The guards allow it. The checks run slower, and the "
     "raiders agree it's worth it."),
    ("*", "", "A DAY OF CALLING THROUGH DOORS",
     "At {A}'s asking the lead agreed to one day's search: the whole squad, one valley, every door. They went in a "
     "line an arm's length apart, calling {Q}'s name into each house and listening. It was a slow, loud, foolish way "
     "to travel through infected country, and two Runners came out of a garage by noon. The lead called it off. "
     "Three of the squad have asked to go again. It was reckless and I'll say so to anyone. I'd have gone too."),
    ("*", "", "THE MARKERS BEFORE BREAKFAST",
     "{A} asked to read the markers in the burial ground aloud before breakfast, a hand on each board. The "
     "gravedigger let {A}. None was {Q}. At the end {A} read every name a second time, to be fair to the ones who "
     "weren't."),
    ("*", "", "A BET THE SCOUT WANTED TO LOSE",
     "{A} bet the scout a week of rations that {Q} is alive. The scout took the bet and has been setting aside half "
     "of each day's portion, saying nothing. At the end of the week {A} counted it up and said, \"I'll collect in "
     "person.\""),
    ("*", "", "SHORT STRAW FOR BAD NEWS",
     "The squad drew straws for who tells {A} if the worst comes. A veteran got the short one and said, \"I'd rather "
     "it was me.\" A scout let it slip a week later. {A} was quiet a moment, then said, \"Thank you for planning it,\" "
     "and meant it."),
    ("*", "", "A NIGHT OF NAMES",
     "Tonight every raider said aloud every name they've heard on the road, and the common room filled with the "
     "missing, {Q}'s hidden in it somewhere. {A} listened with both eyes shut. \"Again,\" said {A}, and they said them "
     "all again. The cook joined in."),
    ("*", "", "A KNIFE FOR A TRUE WORD",
     "{A} offered a prize for any true word of {Q}: the only good thing {A_he} own{A_s}, a folding knife with a bone "
     "handle. The squad passed it round, admired it, handed it back. \"It isn't for a lie,\" said {A}. \"Or a guess.\" "
     "Nobody has claimed it. But somebody who isn't {A} oils the knife every week and puts it back where it was. I "
     "know who. I won't say."),
    ("W", "", "THE DAYBOOK OF PATROLS",
     "Every FOB patrol logs what it finds in the daybook on the duty desk, a line per body, in the order found, with "
     "a note of the clothes. {A} asked for the book and read it from the first of the year, finger moving under each "
     "line like a child's. At the end {A} copied out one entry, a blue cap by the east bridge, with a question mark, "
     "and asked if the patrol that wrote it could be asked. I took the question to the sergeant myself. The answer "
     "was yes. It's the kind of thing we should have done a year ago."),
    ("W", "", "THE ARCHIVE UNDER THE SOUTH STANDS",
     "Under the south stands, behind a door that sticks, there's a room of FEDRA files nobody ever sorted: cards, "
     "rolls, boxes of ration records. The archivist, a Wolf with bad eyes, let {A} in with a lamp. \"There's no "
     "order,\" the archivist said. {A} began at the first box. It took nine days. By the sixth day the archivist was "
     "reading the cards out loud. Nothing found. But the room is sorted now for the first time, so the camp is "
     "ahead."),
    ("W", "", "THE MED TENT'S LIST",
     "{A} asked the medics for a list of every patient since the thaw. The medic on duty read it out: a broken leg, "
     "burns, a fever, one patient who gave no name. \"That one left at dawn on the third. North. Don't build on it.\" "
     "{A} built on it anyway."),
    ("W", "", "A PAINTED PLY BOARD",
     "The lieutenants keep a board of the whole zone, ply painted with the coastline, Scar posts marked by a wax "
     "crayon cross, friendly camps by a ring. {A} asked leave to look. \"Don't touch it,\" the lieutenant said. {A} "
     "stood in front of it an hour, then asked what lies beyond the last cross, and after a long moment the "
     "lieutenant told {A}. That's a lot more than I'd have got."),
    ("W", "", "THE CONVOY DRIVER",
     "The convoy driver comes up from the south twice a month. {A} waits in the yard for the truck and asks through "
     "the cab window. First run: no, engine running. Second: no, engine off. Third, the driver got out to say it. By "
     "the fourth run the driver had a cap in hand and a name from a depot far down the line. Small things, but "
     "that's how a road starts to talk."),
    ("W", "", "FACES ON THE WANTED SHEETS",
     "The WLF's wanted sheets hang on the board by the main gate: smugglers, Scar spies, deserters. {A} reads them "
     "every morning, and a guard asked what for. \"Just looking,\" said {A}. The guard went into the post and came "
     "back with the older sheets that had been taken down. \"Some of these people were good,\" the guard said. \"Don't "
     "hold it against them.\" Wise guard."),
    ("W", "", "WHAT THE SNIPER SAW",
     "A sniper on the east wall remembered a figure on a footbridge at dusk a month back, with a pack and a stoop. "
     "\"Could be anyone. I had no reason to watch.\" {A} asked the sniper to watch the next one. Nobody had asked that "
     "before. The sniper said yes."),
    ("W", "", "OTHER BUSINESS",
     "At the morning briefing Isaac read out the day's patrols and the day's losses in the same voice, and at the "
     "end, as every day, asked if there was other business. {A} stood up and said {Q}'s name. Nobody laughed. Isaac "
     "said, \"Write it down,\" and the clerk did, and the name went on the morning sheet, where it doesn't belong and "
     "where nobody can rub it out. I'd have bet {A} would be told to sit. I'd have lost."),
    ("W", "", "A SHIFT AT THE EAST CHECKPOINT",
     "{A} took a shift at the east checkpoint, where the spore scanner chirps over every new arrival. Mud, chains, "
     "hundreds of faces, one question. \"You look at them like you owe them money,\" the sergeant said. \"I owe "
     "someone,\" said {A}."),
    ("W", "", "THE DOGS ARE ASKED",
     "The kennel master heard {A} out and said the dogs can't follow a trail that old. {A} didn't argue, just sat on "
     "the fence all evening watching the handlers. By dark a note hung by the feed rota: \"Any dog that alerts on a "
     "stranger, tell {A}.\""),
    ("S", "", "A SHELL ON THE BOARD",
     "On the longhouse wall we keep a board of shells, one for every name asked after. {A} bored a hole in a white "
     "one and strung it on the cord. The oldest of us said the name over it. \"It doesn't make them come back,\" the "
     "old one said, \"but it makes the place for them.\""),
    ("S", "", "THE QUESTION AT THE GRATE",
     "{A} asked an Elder if the captured Wolf in the pit could be questioned about {Q}. The Elders talked it over "
     "and said yes, through the grate, with two guards. The Wolf, thin, lips cracked, had never heard the name and "
     "said so. Then, to the guards' surprise, asked for it to be repeated, and said it twice over to keep it. I have "
     "thought about that Wolf more than I'd like."),
    ("S", "", "NO, NONE",
     "{A} meets each supply boat when it comes back from the mainland, on the stones, with the same question, and "
     "the oarsmen have learned to answer before they land, shouting it across the water: \"No, none!\" It's the "
     "kindest shout on the island. On the ninth return the shout was different: \"Not none! Wait!\" It turned out to "
     "be someone else with a similar name. {A} said the shout alone was worth the cold."),
    ("S", "", "THE HEALER'S MEMORY OF FACES",
     "The island healer remembers faces by their wounds, so {A} described {Q} to the healer: an old scar over the "
     "ear, a chipped tooth. The healer closed both eyes, sorted through a hundred faces, and said no. Then: \"Wait. "
     "Say the tooth again.\" The tooth wasn't {Q}'s. But it was a thread, and {A} sat down on the step and held it. I "
     "stayed with {A} a while."),
    ("S", "", "THE PILGRIM FROM THE SOUTH SHORE",
     "A pilgrim from the southern shore came to the island to be fed, and {A} was in front of the pilgrim before the "
     "pilgrim sat. The pilgrim heard the name and said, \"There are many camps.\" Not a no. {A} gave the larger share "
     "and listened to camp names all night."),
    ("S", "", "THE CHILDREN WHISPER IT DOWN THE SHORE",
     "The kids whisper {Q}'s name down a line along the shore at low tide, pier to far rocks and back. It never "
     "comes back right. By the end it's a cat's name, or a fish's. They laugh. {A} laughed too, once, and said it "
     "again, slower."),
    ("S", "", "A NOTCH IN THE STAVE",
     "{A} asked the bowmaker to cut a notch in the next stave for {Q}, as we mark the ones we pray for. The bowmaker "
     "did, with the small knife, and said every arrow from that bow will carry the name a little way."),
    ("S", "", "THE NAME SAID TO THE SEA",
     "At dawn we stand in the shallows, and {A} said {Q}'s name to the sea three times. The Elder beside {A} said it "
     "too. \"The sea has a long memory and no mouth. We are its mouth.\" I only watched from the sand. My own prayers "
     "were shorter."),
    ("S", "", "THE BOAT FROM THE OTHER SHORE",
     "A boat from a far island camp put in today, and the Elders let {A} go aboard to ask. The crew were tired "
     "faithful with cut cheeks like everyone's, and they listened one by one. None wrote anything down, because we "
     "do not write; each said the name aloud so it would stay in the head. The whole way to the horizon the wake "
     "carried a murmur of {Q}'s name. Better than any notice board."),
    ("S", "", "THE LAMP AT THE PIER",
     "At dusk the lamp-keeper lights the lamp on the pier for the lost, saying each name as the flame takes. {A} "
     "asked for {Q}'s to be added, and the keeper put it last on the list. Now {A} stands there every evening, "
     "cupping the wick against the wind."),
]

POOLS["seek.find.dead"] = [
    ("*", "", "THE BARRICADED STOCKROOM",
     "{Q} had dragged a steel shelf across the door of {site} from the inside, and that was all that stood between a "
     "stranger and this ending. {A} and the squad shoved it aside and found the room tidy: tins in a row, a bedroll, "
     "an empty water jug, a card ticked off line by line. {Q} lay on the bedroll with a coat pulled to the chin. The "
     "last line on the card said \"ate the last one. thanks.\" Dying, and still polite. That's {Q}, {A} said."),
    ("*", "", "THE BOOTS BY THE DOOR",
     "We found {Q}. It was the last place on the list at {site}, and it was the right one. {Q}'s boots were lined up "
     "by the door with the laces tucked in, the way {Q_he} always left them, and {Q} was on the cot in sock feet "
     "with the blanket turned back, like {Q_he} meant to get up in a minute. {A} sat on the edge and laid a hand "
     "flat on the blanket. \"Somebody should have been here,\" {A} said. Nobody argued. We buried {Q} behind the "
     "building before dark."),
    ("*", "", "FIVE PAGES ON A ROAD MAP",
     "{Q} left a letter on the back of a folded road map at {site}: five pages in pencil, addressed to {A} by name. "
     "The first line is a joke about {Q_his} handwriting. {A} read all five on the stairs and put the map inside "
     "{A_his} shirt."),
    ("*", "", "THE DRY BATH",
     "We found {Q} in the bathroom at {site}, in the empty tub, with every spare blanket in the building packed "
     "around, as if for a long afternoon. The window was taped shut. No spores in that room, only cold, so the squad "
     "let {A} take the mask off for a minute. {A} used the minute to say the name and nothing else. Then the mask "
     "went back on and we all stood around being useless."),
    ("*", "", "A HOUSE ON THE WALL",
     "We found {Q} in {site}. On the wall, in charcoal, floor to ceiling, {Q} had drawn a house: a door, windows, a "
     "garden, a fence, a figure at the gate with a hand raised, and under it, in careful capitals, the name of "
     "{A_from}. {Q} lay below it with head toward the drawing. {A} traced the figure at the gate with one finger. \"I "
     "never knew you could draw,\" {A} said. It was the right thing to find, and the worst."),
    ("*", "", "THE WORMS WERE STILL ALIVE",
     "{Q} was at the edge of a flooded floor in {site}, shoulders against a pillar, fishing line wound on a nail "
     "beside, and a tin of bait with the worms still moving. So it wasn't days. It was hours, maybe less. We missed "
     "{Q} by hours."),
    ("W", "", "THE LAST LINE OF THE PATROL SHEET",
     "{A} has checked {Q}'s name on the FOB patrol sheet every dawn for weeks. At {site} we found the sheet itself, "
     "folded in a boot, with the last line filled in by hand: \"Returned: no.\" {Q} was lying alongside. {A} signed "
     "the sheet under it, \"Returned,\" and the date, and gave it to the squad leader to take back to the desk. The "
     "desk can file that one properly. I'd like to see anyone argue with it."),
    ("W", "", "THE RADIO ON THE FOB CHANNEL",
     "{Q} was at the table in {site} beside a hand-cranked radio switched to the FOB channel, crank wound down, "
     "volume up. Whoever {Q} called never answered. {A} wound the crank slowly. The set crackled and nobody in the "
     "squad breathed. All that came out of the static was the stadium's morning roll, and {A} let it play to the "
     "end. The radio room swears nobody heard a call on that channel. I believe them, and it doesn't help."),
    ("W", "", "A TAG WITH THE NUMBER SCRATCHED",
     "We found {Q}'s tag on a bunk at {site}, with the number scratched out with a nail and a rifle beside it, never "
     "fired. Somebody cared more about the name than the rank. {A} read the number, then the name under it. The "
     "sergeant took the tag out of {A}'s fingers, gently, and wrote {Q} into the roll of the ones who didn't come "
     "back. Fine. But it's a roll we keep too short. I'll say so at the next mess. The tag goes in the QM's box "
     "until somebody decides what happens to the rifle. I say it goes to {Q}'s bunkmates."),
    ("S", "", "THE PRAYER CORD STILL TIED",
     "{Q} died in {site} with a cord of prayer knots wound twice round one wrist. One knot for every one of the "
     "faithful {Q} had loved, and the last knot was {A}'s. {A} hadn't known. {A} knelt and said the Prophet's words "
     "for the dead, the old quiet way, both hands on the cord, and the rest of us bowed our heads. We carry {Q} home "
     "tomorrow. {A} wants the cord left where it is."),
    ("S", "", "THE BOW ACROSS THE KNEES",
     "{Q} died with a bow across the knees and an arrow nocked, the string slack, in {site}, facing the one door. "
     "{A} knew the bow. {A} cut it from ash with {A_his} own hands years ago on the island. Whatever came through "
     "that door, {Q} could handle, right up until the last. {A} unstrung the bow, as is done for the dead, and "
     "carried it home on both arms. We are going back for {Q} in the morning with a proper litter. Her Light keep "
     "{Q}."),
    ("S", "", "A HYMN SCRATCHED INTO THE FLOOR",
     "There is a line of the Prophet's hymn scratched into the boards at {site} in {Q}'s hand: first verse, second "
     "verse, and a third begun and left. {Q} lay at the last line. {A} found the nail, knelt, and scratched in the "
     "rest, a hymn's worth of letters in a floor. The rest of us sang it low from the start to the end. It wasn't a "
     "good song, we were all crying, but it was finished."),
]

POOLS["seek.find.turned"] = [
    ("*", "", "THE QUIET CLICKER",
     "{A} knew the Clicker at the end of the corridor at {site} would hunt by sound alone. So {A} didn't speak. "
     "Didn't call {Q}'s name, which was the hardest thing {A} has ever done. {A} crept the length of the wall, one "
     "slow foot after another, came up behind what had been {Q}, and ended it in the dark before it turned. Then, "
     "kneeling, {A} said the name, finally, in a whisper to the empty corridor. I'd rather have been anywhere else. "
     "So would {A}."),
    ("*", "", "THROUGH THE DOOR",
     "The Runner in the back room of {site} couldn't open the door, only throw itself at it. Over and over. {A} sat "
     "with a back against the wood on the other side and talked to it for an hour. The small, dull, safe things they "
     "used to do. The thudding never slowed. {A} kept going anyway, until there were no words left, and then opened "
     "the door. We heard it from the hall. It was quick. I think {A} thinks it was the right hour to spend."),
    ("*", "", "A SHOVEL IN THE YARD",
     "A Stalker dropped off the fence at {site} straight at {A}, fast and silent, face split open, and {A} swung the "
     "shovel before there was time to know it. It was the way it fell that told. The head dropped to one side, and "
     "in the open mouth the front tooth was chipped, as {A} had known it for years. {A} laid the shovel down very "
     "carefully. Then {A} went and sat in the yard. The shovel is still where it was, and I'm leaving it."),
    ("*", "", "THE NOTE NAILED TO THE DOOR",
     "Somebody nailed a page to the door at {site}, in {Q}'s hand: \"Bitten. Do not open. Burn it after.\" {A} read it "
     "twice and opened the door anyway. What was inside was already past hearing. {A} did what the page asked, with "
     "the squad's oil can, and stayed to watch it burn. {A} kept the page, scorched along one edge. {Q} knew what "
     "was coming and wrote it down so nobody else would have to decide. That's a hard kind of care."),
    ("*", "", "THE ONE THAT PLAYED DEAD",
     "The Stalker was crumpled on the floor at {site} like a corpse. {A} knelt to close the eyes, and the eyes "
     "moved. {A} didn't flinch. {A} held still for a count of three, then put the blade in hard under the jaw and "
     "kept the hand there. It's one person's weight afterwards, {A} said. Just one person. And it stays. I've told "
     "{A} to sit by the fire tonight. I don't think it will help but it's what we have. The eyes are what {A} keeps "
     "going back to. I'd be the same."),
    ("*", "", "THE TUNE IN THE DARK",
     "In the dark at {site} something in {Q}'s shape stood swaying with a Clicker's rattle in its throat. {A} hummed "
     "the tune that used to calm {Q} in storms, and for a count of ten the swaying stopped. Was it a mistake or a "
     "mercy? I can't tell. {A} used the ten. And I think that's what the tune was for, in the end, and I wish I "
     "didn't think so."),
    ("W", "", "ONE ROUND FROM THE RAMP",
     "{A} had the rifle at the shoulder at {site}, and the Runner in the sights, running: one round, a clean line, "
     "no further than the length of the stadium fence. Best shot of {A}'s life and the worst. The Runner dropped. "
     "The crack kept going across the dead street a long while, until the patrol dogs came up whining and a handler "
     "took hold of {A}'s sleeve. I'm putting {A} on kitchen for a week. Nobody's allowed to say it's a punishment."),
    ("W", "", "THE RATION CARD IN THE LINING",
     "The thing in the corner at {site} wore a quilted FEDRA jacket with a ration card still sewn into the lining. "
     "{A} knew the card by its water stain. It stood up when {A} did. The hand scanner on {A}'s strap was chirping "
     "and {A} switched it off with a thumb, so as not to hear it, and did the rest by hand. Hard to say what the "
     "card is worth now. {A} took it. I'm not going to ask for it back for the ration board. The card goes in a box "
     "for lost things. There isn't a box for lost things. I'm making one."),
    ("W", "", "THE DOG SAT DOWN",
     "The patrol dog stopped at a door at {site} and sat, tail still, the way it's trained to when it smells the "
     "turned. {A} told the handler to hold the leash, and opened the door alone, and found {Q} inside, past "
     "answering. It took one stroke. The dog stayed seated, and licked the back of {A}'s hand, once. Good dog. I put "
     "a bone aside for it, and the QM can take it up with me."),
    ("S", "", "THE LIGHT IS NOT PUT OUT",
     "At {site} {A} said the prayer for the turned out loud, the way the faithful do before the hammer is lifted: "
     "\"The Light is not put out by this.\" Then it was done, quickly, with one blow. {A} laid the hammer down on the "
     "boards and washed both hands in a bucket of rain. {A} was still washing when they were clean. We let {A} wash. "
     "I think it was the prayer."),
    ("S", "", "ASH FROM THE HEARTH",
     "It was done at {site}, and {A} took a pinch of ash from the burned hearth and marked the forehead of what lay "
     "on the floor. The old blessing the Elders give to the dead. A thumb and a smudge, that's all it is. The ash "
     "was still warm, and {A} stayed kneeling until it was cold. We stood outside. We didn't want to hurry the "
     "Light, or {A}."),
    ("S", "", "THE ARROW KEPT",
     "{A} knew it by the sound: the sharp falling note of a Runner. In the doorway of {site} stood {Q}, and {A}'s "
     "bow was already drawn for a Wolf, and then there was no Wolf. \"Forgive me,\" {A} said. The arrow went true. {A} "
     "drew it out, wiped it in the grass, and bound it to {A_his} own bow with a strip of sleeve. It will stay there "
     "as long as the bow lasts. Her Light have mercy on {Q}."),
]

POOLS["week.2"] = [
    ("W", "", "APPLES FROM THE ROOFTOPS",
     "First apples from the east rooftop beds came in today. Small, brown in the middle, wormy, and gone by the "
     "weekend. The cooks stewed every one in a drum, worms included if I'm honest. {n} of us ate stewed apple three "
     "meals running. Not one complaint. I'd like that noted somewhere, so here it is."),
    ("W", "", "THE LAST WARM NIGHT",
     "The recruits slept out on the ramp tonight, the last warm night of the year, shoulder to shoulder, passing a "
     "flask of tea down the line. By morning there was dew in everyone's hair. Isaac walked the wall at six and, "
     "passing the ramp, woke none of them. I saw it. I'm not going to tell the recruits."),
    ("W", "", "MASKS TO THE GATE AGAIN",
     "Wind came off the water this afternoon and brought that sweet rotten smell with it from the drowned blocks. "
     "The dogs all stood up at once. Orders: masks on the way to the gate and back, no exceptions, and I mean the "
     "sergeant's mask too. The old hands say the cold will settle the spores by December. Fine. Until then I'm "
     "breathing through a rag that tastes of other people's breath."),
    ("S", "", "LAST OF THE BLACKBERRIES",
     "The children went along the shore path with pails for the last blackberries. They came back scratched and "
     "purple to the elbows with about a third of what they'd picked, and you can guess where the rest went. The "
     "Elders didn't scold. One of them said the Prophet once lived a week on less than that. Fair enough, but the "
     "Prophet didn't have to sit through the children's singing."),
    ("S", "", "NETS DRYING ON THE STONES",
     "Nets are spread on the stones to dry. More nets than fish this week, which is a poor joke. The Elders blessed "
     "the mending anyway, and so we mend."),
    ("S", "", "THE WIND HAS SWUNG NORTH",
     "The wind went round to the north in the second week. The Elders had the longhouse shutters tightened and fresh "
     "turf laid on the roof. Then the old whistle went down the shore from post to post, the one that says the "
     "season has changed, and every watcher whistled it back. I felt that one in my chest. Winter is here, whatever "
     "the calendar says."),
]

POOLS["week.3"] = [
    ("W", "", "FOG IN THE BOWL",
     "Fog in the bowl till noon. Patrols walked the wall on a rope. The dogs wouldn't bark in it, which worries me "
     "more than the fog."),
    ("W", "", "BURNING OUR OWN SEATS",
     "Work parties went out to strip the old bleachers for the stoves, a plank at a time, and the clatter of "
     "pry-bars carried over the field from dawn to dusk. A recruit said, \"We're burning our own seats.\" True. The "
     "quartermaster wrote down every plank anyway. I asked the quartermaster why. Somebody will want to know when "
     "the war is over, was the answer."),
    ("W", "", "SOCKS FOR RIFLE OIL",
     "There's a trade running under the stands: three pairs of wool socks for one clean rifle-oil rag. Nobody has "
     "told Isaac. The wool is the best the war left us, and {n} of us are wearing it under our boots, and our feet "
     "are fine. If he finds out I'm saying it was the quartermaster's idea."),
    ("S", "", "THE BUOY BELL",
     "Mist has lain on the strait three mornings, and the boats stayed on the shingle. We sat on the stones and "
     "listened to a buoy bell out on the water, one clang every quarter hour. Nobody hung that bell. Nobody I've "
     "asked remembers a buoy there at all. The Elders say we are not to go out looking. We are not going. I think "
     "the watch will hear it again tomorrow. I'll sit with them, with my coat on. If I'm wrong, I'm wrong, and if it "
     "rings, the Elders will want to know the count of the strokes."),
    ("S", "", "SMOKE ON THE ROOFS",
     "The longhouse chimney draws all day now and the hut roofs wear a thin cap of smoke. The hearth-keeper counts "
     "the logs each evening, out loud, and gets quieter every time. The children were sent for driftwood. It burns "
     "blue from the salt, which they think is wonderful and the hearth-keeper thinks is a nuisance."),
    ("S", "", "THE SALT FISH BARRELS",
     "Barrels of salt fish were rolled up from the shore and stacked along the north wall, and now the camp smells "
     "of brine. Each barrel is branded with the cut of a different blade, so nobody can be accused of taking from "
     "another's. The Elders say the winter will be judged by these barrels. I counted them. I won't say what I "
     "counted. The barrels also tell us how many mouths the winter can feed, and it isn't as many as I'd like. The "
     "Elders will decide what to do about that at the next gathering, and I expect it will not be pleasant for "
     "whoever speaks first."),
]

POOLS["week.4"] = [
    ("W", "", "FROST ON THE FIELD",
     "The field went white overnight. Isaac stood on the ramp and looked at it a long time. First thing in weeks "
     "nobody could argue about."),
    ("W", "", "THE KENNEL STOVE",
     "The kennel master lit the old stove in the dog lines this week, and now every squad finds a reason to walk "
     "past it. There's a brindle bitch lying with her head in somebody's lap, and nobody can say whose. We clean "
     "rifles in that warmth now, with the dogs asleep all round. Isaac hasn't said a thing about it. I'd keep quiet "
     "too."),
    ("W", "", "GLOVES WITH THE FINGERS CUT",
     "The radio's case is cold enough to stick to bare skin. Our signaller wears gloves with the fingertips cut off "
     "to turn the dial. Every message this week came in half-swallowed, and the signaller read the bad parts back "
     "twice, then once more. If you're sending a message up to the east wall, say it slowly and say it three times."),
    ("S", "", "BREATH AT PRAYER",
     "At dawn prayer on the shingle our breath went up in one long grey line, and the Elders said it was the "
     "Prophet's own, going up. Nobody wanted to be the one whose breath was thin. {n} of us stood in the cold a "
     "little longer than the prayer needed. My toes had gone by the end and I'm not sorry."),
    ("S", "", "ICE IN THE WELL",
     "Ice at the edge of the well. The carriers break it with the base of the bucket, thump, then dip. The children "
     "listen for the thump. It means morning, they say."),
    ("S", "", "HOT STONES IN RAGS",
     "The old women heat stones and wrap them in rags, one for every bunk. By dawn they're just stones. Whoever "
     "wakes first carries them back to the hearth. I did it today and didn't mind."),
]

POOLS["week.5"] = [
    ("W", "", "SNOW ON THE TIERS",
     "Snow lies on the tiered seats like sugar on a cake, and the high-rim sentries are stamping in place for "
     "warmth. The upside: every trace of a patrol's boots shows from the wall. This morning the lookout counted who "
     "went out and who came in, and the count was right. First time in a while I've been glad of the snow."),
    ("W", "", "THE SOUP LINE",
     "The soup line curled down the tunnel by noon, tin cups clacking. The cooks cut the potatoes thinner this week, "
     "so the soup is thinner too, and nobody calls it unfair because the cooks eat it too. {n} of us ate soup all "
     "week. I counted the potatoes in mine. Four slices. That's the whole report. There's a rumour the cooks hold "
     "back a pot for themselves and the sergeants. I've looked. There's no pot. There's a ladle and a tired woman, "
     "and that's all there is. If you're going to complain, go and stand in the line before you do it."),
    ("W", "", "A TARP FULL OF SNOW",
     "A tarp on the dugout roof gathered three inches of snow. Two recruits swept it off and buried a dog. The dog "
     "came out shaking and got cheered. The recruits got nothing. That sums up the chain of command."),
    ("S", "", "THE PROPHET'S ROAD",
     "Snow settled on the shingle in a thin skin, and the faithful walking the shore left a line of prints, one "
     "behind another, all the way round the island. By dusk so many had walked it that it's a path. The Elders have "
     "named it the Prophet's road. I walked it twice. It is easier to go where someone has gone before. By now the "
     "path is deep enough that a child can follow it in the dark, and a child did, yesterday, from the huts to the "
     "landing, with no light. The Elders praised the child and scolded the parents. I think they got it right."),
    ("S", "", "THE FIRE IS NEVER LET FALL",
     "The Elders have ruled that the longhouse fire is never to fall below embers, not even in sleep. A watch is "
     "kept on it all night in turns of an hour. The children asked for the job and were refused, which was right, "
     "but they sulked about it. Whoever sits with the fire talks softly to it. Last night it was me, and I won't say "
     "what I told it."),
    ("S", "", "ONE COAT BETWEEN TWO",
     "We ran short of coats in the fifth week, so now it's one coat between two, taking turns on the wall. Nobody "
     "argued about it. The coat comes off at the changing of the watch still warm and goes straight onto the next "
     "back, and no one asks whose it was. I'll say what I think: this is Her Light, and I'm not too proud to say so. "
     "Nobody knows who started it. I did wear the coat on the wall this morning that I'd worn last night and it was "
     "warmer than my own. That can't be the coat. It must be the person who wore it before me."),
]

POOLS["week.6"] = [
    ("W", "", "THE FROZEN TAP",
     "The one working tap in the FOB froze solid. All the water for the camp now comes from snow melted in drums. "
     "Three people were burned on the kettle in a single night, since cold makes everyone careless, and the medic "
     "has started saying \"slow\" as a greeting. Good morning, slow. Fine, slow. It's grown on me."),
    ("W", "", "COUNTING CLICKS",
     "Sound carries in the cold. From the wall at night you can hear the infected moving in the flooded blocks, the "
     "soft clicking of a Clicker three streets off, and the sentries have stopped talking altogether. {n} of us lay "
     "awake in the tunnel and counted the clicks. I got up to eleven. Please don't ask me what that means. Isaac "
     "knows. He had us all moved two bunk rows away from the north wall, which helped for about an hour. If the "
     "clicking comes closer, I'm going to say it, and I'll say it out loud: we have to move the post."),
    ("W", "", "SOCKS ABOVE THE STOVE",
     "Every stove in the FOB now has a line of socks drying above it, a dozen pairs at once, and the tunnel is thick "
     "with wet wool. Fights over the good spots get settled by coin toss. The coin is a bottle cap and has been in "
     "service since August. It has never once been kind to me."),
    ("S", "", "THE BLANKET AT THE DOOR",
     "The longhouse door stays shut from dusk with a blanket inside. The children slip through the gap like cats. "
     "Cold comes in every time. The Elders pretend not to count. I counted nine."),
    ("S", "", "THE HUM IN THE BEAMS",
     "The wind found a note in the longhouse beams this week, a low hum that rises and falls all night. The old ones "
     "say it's the Prophet breathing. The young ones lay under it and discovered they could sleep. I think it's the "
     "beams and the wind, but I slept too, so who am I to say."),
    ("S", "", "FROST FERNS ON THE GLASS",
     "Frost grows ferns on the inside of the hut windows. The children breathe holes in them to see out. A hole "
     "stays open as long as somebody watches it. I stood at one for an hour."),
]

POOLS["week.7"] = [
    ("W", "", "THE FIRE IN THE DRUM",
     "A steel drum burns in the middle of the tunnel now, with a dozen people round it, hands out, backs to the "
     "dark. The talk is short. A sergeant feeds the fire from a pile of broken chairs, and says each chair was "
     "somebody's grandmother's, and burns them anyway. I took the seat nearest the drum tonight, by seniority, and "
     "nobody argued."),
    ("W", "", "CARDS FOR BOILED SWEETS",
     "A card game has run all week in the east tunnel, three decks gone soft and furry from handling, stakes in "
     "boiled sweets. Nobody plays well. Someone read the whole deck's faces out loud as a joke and it went on for an "
     "hour. {n} of us watched. For an hour it wasn't winter. I lost two sweets and I'd do it again."),
    ("W", "", "THE HAND THAT WOULD NOT CLOSE",
     "One of our scouts has a cut hand that hadn't closed in two weeks. The medic changed the dressing every dawn "
     "and said nothing. This week the scout was taken off the roster, and the cut started to heal that very night. "
     "As if it had been waiting for permission. I told the medic. The medic said a hand knows what you tell it. The "
     "medic says the roster is in no hurry for the scout's return. I think the scout knew and didn't want to say it. "
     "Something about being let go made the hand open. I'll tell the scout to put it in a letter, if there's ever "
     "someone to send it to."),
    ("S", "", "THE LONGEST STORY",
     "The longest stories on the island are saved for the seventh week, and tonight an old hand told the one about "
     "the first boat across the strait, all of it, in one night, with a cup of warm brine in each hand. The children "
     "fell asleep on the boards. A young hand carried every one to bed. I'd like to say I stayed awake to the end. I "
     "stayed awake to the middle. The old hand got one detail wrong tonight, the number of oars, and was corrected "
     "by three children at once. Then the old hand told it again from the start, with the right number, and I didn't "
     "mind a bit. That's how it's kept."),
    ("S", "", "FEATHERS FOR THE SICK",
     "A dead gull on the shingle was plucked for a bolster for the sick. Whatever dies gives, say the Elders. "
     "Nobody's sick yet, thanks be, but the bolster will be wanted."),
    ("S", "", "TALLOW FOR THREE THINGS",
     "Tallow candles are rationed, one to a hut. The Elders ruled that in the seventh week's long dark they're lit "
     "only for the sick, for the writing of names, and for births. Everything else is done by the fire. The rooms "
     "look wider that way, and gentler. I didn't expect to like it, and I do."),
]

POOLS["week.8"] = [
    ("W", "", "SINGING OUT THE NAMES",
     "A blizzard came across the water and hid the whole east wall. Sentries tied themselves to the rail with rope "
     "and sang out their names every minute, so that nobody would be lost off the edge. The singing went down the "
     "line like a hymn nobody had agreed on. I was on the rope. I sang my name about forty times and couldn't tell "
     "you what my voice sounded like. Nobody wants to say it, but I'll write it: we should have started the names "
     "sooner. The sentry on my left went quiet for two minutes and I thought, that's it, that's the one, and then "
     "the voice came, and it was all right. I'm still shaking."),
    ("W", "", "A TOOTH BY LANTERN LIGHT",
     "The medic pulled a tooth with pliers on the tunnel floor today, by lantern light, in front of a crowd of "
     "recruits. Nobody fainted. A spoonful of brandy afterwards, for the patient, though I'd like it noted that "
     "three recruits asked for one as well. The crowd drifted off looking like people who'd been handed a story to "
     "keep."),
    ("W", "", "ICE BALLS BETWEEN THE TOES",
     "The patrol dogs came back with balls of ice between their toes, and the handlers knelt on the tunnel floor to "
     "melt them out with their breath. One dog bit nobody. Another bit everybody. The kennel master says that's "
     "winter. I say a dog that bites everybody is a dog with opinions, and I'd put it on the next patrol."),
    ("S", "", "BREAD WITH ASH IN IT",
     "The bakers ran out of salt and used hearth ash instead, which gives the loaves a grey crust. The children ate "
     "it and said it tasted of fire. The Elders told them that was exactly right. I tasted it too. It tastes of ash. "
     "But I ate it all, and I'll eat the next one."),
    ("S", "", "FOREHEADS AT THE CHANGE",
     "Watch is cut to half an hour, the cold allows no more. At each change the two watchers touch foreheads. The "
     "Elders once forbade it as sentiment and now allow it as medicine. Keep the rule."),
    ("S", "", "THE STARS ARE LOUD",
     "Last clear night of the eighth week, the whole island came outside to look at the stars. They were enormous. A "
     "child laughed at them, and the whole shore laughed with the child. It lasted about a minute. It was the best "
     "sound we've heard in a month, and I want to hear it again before the next storm."),
]

POOLS["week.9"] = [
    ("W", "", "THE DRIFT AGAINST THE GATE",
     "Snow drifted against the main gate overnight, a hip-deep bank, and the gate crew dug it out by hand rather "
     "than let the heavy door scream on the ice. It took all morning. Beyond the arch the road has vanished. {n} of "
     "us stood in the cut and looked at the white. If we're going out, we're going out on foot, and we need a way to "
     "find the road again."),
    ("W", "", "THE LAST OF THE COFFEE",
     "The last real coffee turned up at the bottom of a tin. Thimblefuls round the dugout, one sip each, nobody "
     "swallowing fast. A recruit cried. Nobody laughed."),
    ("W", "", "THE SENTRY WHO SAT DOWN",
     "A sentry on the high rim was found at dawn sitting down, too stiff to rise, alive and furious. The medic "
     "rubbed both hands back to colour. A new rule went up: nobody stands a watch longer than an hour. It's written "
     "in grease pencil on the tunnel wall. If you're reading this and you've been on post since midnight, get down."),
    ("S", "", "BONES BOILED AGAIN",
     "The Elders had the bones of every fish boiled again, a second time and a third, and the grey water was passed "
     "round in cups. It tastes of almost nothing and warms everything. The children were given the first cup, the "
     "Elders the last. I got the one after the children, and it was warm, and that was enough."),
    ("S", "", "THE HUSH AFTER SNOW",
     "After three days of snow the island is so quiet a whistle carries the whole shore. Nobody whistled for a "
     "while. Then one did, a plain note, and everyone answered. We're all still here."),
    ("S", "", "ONE STONE FOR EVERY BLADE",
     "This week the faithful sharpened every blade on the island, hatchets, machetes, the long knives, on a single "
     "wet stone, taking turns. A line of people and a long scraping song. When the winter ends, said the oldest "
     "among us, everything we kept will be wanted. I did my own knife twice. I don't like thinking about what it'll "
     "be wanted for."),
]

POOLS["week.10"] = [
    ("W", "", "A NAME IN PENCIL",
     "The duty rota has a gap nobody will fill: a name crossed out in pencil. The sergeants simply moved the line "
     "up. Nobody has touched the pencil mark. {n} of us work a bit harder every shift to cover the shape on the "
     "board, and I couldn't tell you who decided that. It just happened, like most of the things that matter around "
     "here."),
    ("W", "", "THIRTY SECONDS OF A SONG",
     "A signaller found a station playing a scratchy old song, and for thirty seconds before the static took it back "
     "the whole tunnel stopped to listen. Somebody said it was Spanish. Somebody said it was a hymn. When it ended "
     "the signaller turned the dial back, slowly, to where it had been, and nobody said a word, and nobody asked for "
     "it to be found again. It will be. The signaller is going to try again tonight. I'll sit up with the headphones "
     "if the signaller lets me. Hope is a stupid thing and I've still got some."),
    ("W", "", "STROKES ON THE WALL",
     "A recruit started a tally in grease pencil on the wall by the stove, a stroke for each day to go, and by the "
     "end of the week half the wall had joined in. Isaac ordered it painted over. By morning it was back, and this "
     "time it was left alone."),
    ("S", "", "A MEAL IN SILENCE",
     "The Elders asked for it and we did it: one whole meal in silence. Nothing but spoons on wood and the wind in "
     "the roof. By the end the quiet had real weight, like a hand on the shoulder. I thought it would be harder. It "
     "was, a little, for the children. The Elders thanked nobody. Tenth week, and I'm beginning to see what the "
     "silence is for."),
    ("S", "", "ANOTHER BOLT OF CLOTH",
     "The weavers laid out another bolt of burial cloth this week and cut it into lengths, folded and stacked by the "
     "door. \"A provision, not a prophecy,\" said the oldest weaver. Everyone nodded. The children understood the "
     "difference perfectly well, which is more than I can say for myself. Week ten. We do not talk about who it's "
     "for."),
    ("S", "", "THE LAST OF THE HEMP",
     "The last cord of braided hemp was cut and shared out to the huts, a hand's width each, to mend what the cold "
     "has broken. The Elders knotted theirs into the longhouse door-latch. They say a shared thing mends better than "
     "a hoarded one. They're right, as it turns out: my hut's net holds again."),
]

POOLS["week.11"] = [
    ("W", "", "THE PALE SQUARE",
     "The big map of the zone came off the tunnel wall this week and went into a pack. A bare patch is left where it "
     "hung, paler than the rest. Everyone looks at it. Nobody says what it means. It means we aren't staying."),
    ("W", "", "THE DOGS EAT FIRST",
     "The kennel master fed the dogs before the people tonight, which is against the rule, and nobody said so. {n} "
     "of us ate what was left. The dogs lay on the floor with full bellies and watched the door, the only ones in "
     "the stadium who haven't been told what the last week is. Fine by me. They'll be the last to find out. Good."),
    ("W", "", "A LETTER FOR WHOEVER HAS THIS",
     "A letter has been going from hand to hand round the dugout, unsigned, addressed \"whoever has this.\" It says "
     "what the writer wants done with the boots. Everybody has read it, and everybody has put it back in the same "
     "pocket. I read it twice. I think I know whose handwriting it is. It's not mine."),
    ("S", "", "THE LAST OF THE LAMP OIL",
     "The oil in the longhouse lamp is down to a finger's depth, and the Elders have decided to let it burn. A child "
     "asked what would happen when it goes out. The Elder said we would sit in the dark and listen to the sea. The "
     "child nodded and said that sounded fine. It does sound fine, said like that."),
    ("S", "", "THE BANNER SHAKEN OUT",
     "The faded banner of the Prophet was taken down from the longhouse rafters this week, shaken out, and hung on "
     "the north wall where the wind can get at it. The faithful stood beneath it and did not speak. The cloth "
     "cracked in the cold like a sail. Whatever is coming, we will meet it under that cloth, and I am glad of it."),
    ("S", "", "THE ONE WARM BED",
     "The Elders gave up the one warm bed, the one beside the longhouse hearth, to whoever was most worn out. The "
     "choice fell on a night-watcher too tired to argue. A blanket went on. The Elders sat on the boards and were, "
     "for once, a little cold on purpose. I've been the one on watch. I'm not jealous, though I should be a little."),
]

POOLS["week.12"] = [
    ("W", "", "THE LAST ROLL CALL",
     "At dawn the whole garrison fell in on the field, the long line stiff with frost, and the sergeants called "
     "every name aloud. A pause after each, then \"here.\" The pauses were different lengths. Isaac walked the line "
     "once, looking at faces, and said nothing at all. I answered mine a bit too quickly. I was afraid of the pause."),
    ("W", "", "THE FLOODLIGHTS BURN LOW",
     "The generator coughed all night and the floodlights dimmed to a dull orange, with half the bowl in the dark. "
     "Sentries counted their cartridges by feel. {n} of us sat in the tunnel and listened to the engine, the way you "
     "listen to a heart. If it quits, we fight in the dark, the same as we've learned to eat. Hell, we've practiced."),
    ("W", "", "NOTHING LEFT TO SAVE",
     "Everything we'd saved for later was spent on the last day: the good rope, the tin of peaches, the bottle of "
     "rye. {n} of us shared the peaches off a single spoon. The rye went round once and nobody asked for a second "
     "go. Funny how little we had put by, in the end, when you lay it all out."),
    ("S", "", "THE LAST FIRE ON THE SHORE",
     "We built the biggest fire of the winter on the shingle with every spare plank and sat round it from dusk. The "
     "Elders said nothing was to be saved for the morning. The flames lit every cut cheek, every scar, and the sea "
     "beyond was black and quiet. I put my own plank on. It was the end of my bed."),
    ("S", "", "THE NAMES ARE SUNG",
     "Every name of the faithful who died in these twelve weeks was sung in a long chain round the fire, each voice "
     "taking one name and passing it on. It took an hour. It was not sad, exactly. It's the kind of thing that has "
     "to be done before anything else can be. I sang two. I will sing them again tomorrow, and the next day too."),
    ("S", "", "THE ROAD OUT OF THE WINTER",
     "The Elders opened the longhouse door on the gray dawn of the last day and told us to look. The strait was "
     "still frozen at the edges, and a long thin light lay across it. {n} of us walked out and stood on the shore, "
     "as we stood on the first day, and the road ahead is the one we already know. I looked at the faces. I looked "
     "for the missing ones. I will say it plain: I looked too long. It's a long road back, but I know where it "
     "begins."),
]
