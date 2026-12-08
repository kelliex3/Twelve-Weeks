"""Wave-2 clan lore text: raid.downs (many of ours down, B pulled A out) and raid.big (many enemies killed)."""
POOLS = {}

POOLS["raid.downs"] = [
    # ---- any faction (46) ----
    ("*", "", "THE COAT TORE AND HELD",
     "{B} dragged {A} out of the open at {site} today by the collar of {A_his} coat, and the coat tore down the back "
     "seam but held. {A} had a bullet in the hip and couldn't move the leg at all. Tonight {medic} dug the bullet "
     "out while {B} sat on the next bench sewing the coat back together in dark thread. I was twenty yards away when "
     "it happened, and I didn't see any of it."),
    ("*", "", "A BELT AND A SPOON",
     "{B} stopped {A} bleeding to death at {site} today with {B_his} own belt and the handle of a spoon. A blade had "
     "opened the back of {A}'s thigh just above the knee, and there was no cord, so {B} buckled the belt above the "
     "cut and twisted it tight with the spoon until the blood stopped pumping out. {A} shouted until {A_he} had no "
     "voice left. Tonight {medic} says the belt stayed on for almost two hours, and that {A} could still lose the "
     "foot if the blood doesn't come back into it properly. I went down {dn} times today and got back up every time, "
     "and the only thing that saved {A}'s leg was a belt and a spoon. Tomorrow I'm going to the stores, and every "
     "one of us is getting a proper strap."),
    ("*", "", "A DOOR FOR A STRETCHER",
     "We carried {A} out of {site} on a door today, because {A}'s back had gone stiff after the fall and {B} would "
     "not let anyone lift {A_him} by the arms. {A} had been knocked off a ledge onto concrete, and when {A} said "
     "{A_he} could not feel {A_his} toes, {B} kicked a door off its hinges and four of us slid {A_him} onto it. A "
     "door does not turn corners, and we tore our knuckles on every frame. {A} felt {A_his} toes again about halfway "
     "home and cried for the rest of the way. {Medic} says the spine is bruised, not broken, and {A} must lie flat "
     "on a board for a week. That's one more person who can't go out, and we were already short."),
    ("*", "", "{B}'S SHIRT",
     "{B} tore {B_his} own shirt into strips at {site2} today and wound three of them around {A}'s forearm, which "
     "had been opened from the wrist to the elbow on a sheet of broken glass. The red came through the first two "
     "strips and stopped on the third. {B} walked the rest of the way home bare to the waist and let half the camp "
     "whistle at {B_him} at the gate. {Medic} needed twenty-six stitches for the arm and says a tendon in the wrist "
     "may be cut, which would leave {A} with two fingers that won't close. We'll know in a few days. If that tendon "
     "is cut, it was cut on a run I planned."),
    ("*", "", "A CHAIR LEG AND SOME TWINE",
     "{A}'s shin snapped at {site} today, and {B} splinted it on the spot with a leg pulled off a broken chair and "
     "some twine, three turns above the break and three below. {A} bit through the thumb of {A_his} own glove while "
     "{B} pulled the bone straight. {Medic} says the setting was so good that there's nothing to redo. I didn't know "
     "{B} could do that, and I should have known it about my own people."),
    ("*", "", "THE LAST CLEAN DRESSING",
     "The last clean dressing in our bags went into {A}'s shoulder at {site} today, and {B} pushed it in with two "
     "fingers to stop the bleeding. {A} had a bullet hole through the top of the shoulder, front and back, and the "
     "hole at the back was the size of a coin. I went down {dn} times out there, and the other dressings had gone on "
     "me and on the others long before {A} needed one. {B} plugged the back hole with a fold of {B_his} own shirt "
     "and held it there all the way home. {Medic} washed both holes tonight with boiled water and found threads of "
     "{B}'s shirt deep inside. If the shoulder turns bad, it will have to be opened up again. We need dressings more "
     "than food this week, and I'm going to tell {leader} so tomorrow."),
    ("*", "", "BRICKS DOWN THE CORRIDOR",
     "{B} knelt over {A} at {site} today with {B_his} left hand pressed on the wound in {A}'s belly and {B_his} "
     "right hand throwing lumps of brick at anyone who came near, because {B} was out of rounds and there was no "
     "time to reload. When the bricks ran out, {B} threw the broken pieces. {A} opened {A_his} eyes in the middle of "
     "it and asked what all the noise was. Tonight {medic} says the blade went through the muscle and stopped short "
     "of the gut, which is luck and nothing else, and {A} is already sitting up and asking for food that {medic} "
     "won't allow. {B} has a split thumbnail and a shoulder so sore {B_he} can't lift a spoon. Tomorrow I'm making "
     "sure {B} goes out with twice the rounds {B_he} had today."),
    ("*", "", "SIXTY PACES OF GRAVEL",
     "{B} dragged {A} sixty paces across the gravel at {site} today by both ankles, backwards, because there was no "
     "time to lift {A} properly and {A} had a bullet in the back. The gravel took the skin off {A}'s back from the "
     "belt to the shoulder blades. {Medic} spent an hour tonight picking stones out of it with tweezers, and {A} lay "
     "face down on the table and told us that what {A_he} remember{A_s} best is the sky going past. I was angry with "
     "{B} when I first saw that back, and then I saw where the bullet went in, two fingers from the spine, and I "
     "wasn't angry any more. Those dressings are mine to change every morning and every night for the next week."),
    ("*", "", "A RUG FOR A SLED",
     "{B} dragged {A} away from {site2} on a rug today, at a run, with a knot tied in one corner for a handle, "
     "because a blast had left both of {A}'s legs full of metal and there was no time to make a stretcher. {B} was "
     "laughing the whole way in a high, frightened voice none of us had heard from {B_him} before, and the rest of "
     "the crew ran behind with the packs. The ones who saw it say it looked ridiculous and was the smartest thing "
     "anyone did today. {Medic} has been taking pieces of metal out of {A}'s legs since we got back, and the bowl "
     "beside the table has more than thirty in it so far. I'm glad I didn't see the rug, because I think I'd have "
     "laughed too, and {A} would never let me hear the end of it."),
    ("*", "", "TWO HANDS ON THE WOUND",
     "{A} is going to live, and I wanted that written down before anything else. {B} kept both hands pressed flat on "
     "{A}'s side all the way from {site} to the trucks today, while two of us carried them both, because the "
     "bleeding started again every time {B} let up. By the time we reached {camp} the blood had dried around {B}'s "
     "fingers and stuck them to the cloth. {Cook} soaked them in warm water until they came away, one finger at a "
     "time, while {medic} took over the wound. The knife had gone in under the ribs and cut into the liver, and "
     "{medic} spent two hours stitching inside and out. {Medic} told me twice tonight that {A} will make it, and the "
     "second time I made {medic} look me in the eye."),
    ("*", "", "NAME EVERY DOG",
     "\"Name every dog you've ever had,\" {B} told {A} on the way home from {site}, because {Medic} had said {A} must "
     "not fall asleep with a head wound like that. {A} had been hit above the ear hard enough to dent the bone, and "
     "{A_his} eyes kept rolling up. By the fifth dog {A} was slurring the names, and by the ninth {A} was arguing "
     "with {B} about which one had been the best. I went down {dn} times today, and I listened to that list from the "
     "back with my own head pounding. {Medic} says the dent may be pressing on the brain and that we will know in "
     "two days. {A} has had eleven dogs, and I know all their names now, and I'm scared of having to say them back "
     "to {B} if this goes wrong."),
    ("*", "", "OUT THROUGH THE WINDOW",
     "{B} pushed {A} out through a window at {site} today, because the door was blocked and {A} could not climb with "
     "a broken wrist, and the glass cut a flap of skin the size of a hand off {B}'s shoulder on the way through. {B} "
     "didn't even notice until we were on the road home and the blood was dripping off {B_his} fingers. Tonight {A} "
     "insisted on sewing it with {A_his} good hand while {medic} watched, and it took twenty stitches and almost two "
     "hours, and they are the ugliest stitches I have ever seen. {B} keeps calling them perfect. I'm keeping both of "
     "them home tomorrow."),
    ("*", "", "A LADDER WITHOUT RUNGS",
     "{B} turned a ladder into a stretcher at {site} today, knocking the rungs out with a hatchet and lashing a coat "
     "between the rails, because {A} had been stabbed low in the back and {A_his} legs had gone weak under {A_him}. "
     "It took {B} less than two minutes. Four of us carried {A} out on it without hitting a single corner. {Medic} "
     "says the blade went in deep beside the spine and missed it, and the weakness should wear off in a few days. I "
     "want every one of us to learn that from {B} before we go out again."),
    ("*", "", "{B} KEPT {A} BREATHING",
     "{B} kept {A} breathing at {site} today with two fingers in {A_his} mouth. {A} had taken a blow across the face "
     "that broke the nose and knocked two teeth loose, and {A_he} lay on {A_his} back choking on {A_his} own blood. "
     "{B} rolled {A} onto {A_his} side, hooked the teeth and the clots out with two fingers and held {A_his} jaw "
     "forward until air moved in and out again. Two of {B}'s fingers are bitten to the bone, because {A} was half "
     "awake and fighting the whole time. {Medic} packed {A}'s nose with cloth tonight and pulled the last loose "
     "tooth out with pliers. Neither of them can eat anything solid, so I've asked {Cook} for soup for two and given "
     "up my own bowl to make it."),
    ("*", "", "TIED WRIST TO WRIST",
     "{B} tied {A}'s wrist to {B_his} own with a bootlace at {site} today, because {A} could not see. A blow to the "
     "face had driven grit and glass into both of {A}'s eyes, and {A} kept wandering off in the wrong direction "
     "every time {B} let go to help somebody else. With the lace on, {B} had both hands free and could still lead "
     "{A} back out of {map} a step at a time. I went down {dn} times in that raid, and once I came round with {A}'s "
     "boot next to my face and the lace pulled tight between the two of them. {Medic} spent an hour tonight washing "
     "{A}'s eyes and lifting out splinters of glass with tweezers. The left eye is clear. {Medic} can't promise "
     "anything about the right one, and I'm the one who has to tell {A} in the morning."),
    ("*", "", "THE TIME ON {A}'S WRIST",
     "{B} wrote the time on {A}'s wrist in charcoal today, right after tying the tourniquet above {A_his} elbow, so "
     "{medic} would know how long the arm had gone without blood. A bullet had torn open the inside of {A}'s "
     "forearm. The numbers were crooked but right, and {medic} loosened the strap with minutes to spare. I didn't "
     "know to do that, and I'm the one who's supposed to know."),
    ("*", "", "{B}'S COAT",
     "{B} took off {B_his} own coat at {site} today and put it on {A}, because {A} had lost a lot of blood from a "
     "cut across the scalp and was shaking so hard that {A_his} teeth rattled. {Medic} says shock can kill a person "
     "after the bleeding has stopped. {A} wore the coat home and to supper and won't give it back, so {B} has my "
     "spare one until {A} does."),
    ("*", "", "ON TWO, NOT THREE",
     "{B} lifted {A} onto {B_his} shoulders at {site} today on the count of two instead of three, because {A}'s hip "
     "had been knocked out of its socket and {B} knew {A} would tense up if {A_he} saw it coming. {A} yelled and "
     "swore all the way to the trucks, and when {B} admitted there that {B_he} always lies about the three, {A} "
     "threw a canteen at {B} and missed. Tonight {A} made {medic} count all the way to three out loud before putting "
     "the hip back. I laughed, and it was the first time I'd laughed all day."),
    ("*", "", "THE GOOD SHOULDER",
     "{A}'s left arm was broken at the shoulder at {site} today, so {B} got under the right arm and walked {A} out "
     "to the trucks, with every step jolting the broken side. Near the end {A} said {B}'s name in a voice none of us "
     "had heard from {A_him} before, high and thin, and {B} kept walking, because stopping would only have made it "
     "longer. {Medic} says the top of the arm bone is cracked through and {A} will have it strapped to the chest for "
     "six weeks. I don't want to hear that voice again, so tomorrow I'm going over every spot I sent our people to."),
    ("*", "", "FOUR STITCHES AND A FIFTH",
     "{A} talked {B} through sewing up {A}'s own forehead tonight, because {medic} was still busy with worse cases "
     "and the cut was open to the bone above the eyebrow. {A} had gone face first into a doorframe at {site} when "
     "{enemy1} knocked {A_him} down. {B}'s hands shook too much to thread the needle, so {A} threaded it lying on "
     "the cot and told {B} where to push it in and where to bring it out. Four stitches went in that way, and then "
     "{B} put in a fifth on {B_his} own, crooked. When {medic} finally came round and looked at the row, the "
     "stitches stayed in. I spent that hour arguing with the storekeeper about blankets, and I should have been in "
     "that room."),
    ("*", "", "A SHEET OF ROOFING TIN",
     "{B} dragged {A} away from {site2} on a sheet of roofing tin today, because a beam had come down across {A}'s "
     "back and {A} could not feel {A_his} legs. {B} punched two holes in the tin with a knife, tied a rope through "
     "them and pulled, and the tin screamed over the ground the whole way to the trucks. Everyone waiting there "
     "heard it coming. {A} lay on it face down and kept asking us to pinch {A_his} feet, and none of us could tell "
     "{A_him} anything good. The feeling came back tonight in the infirmary, toes first and then the knees, and "
     "{medic} says the spine is bruised, not broken. I've been sitting by {A}'s cot since then, pinching those feet "
     "every hour, and I'll keep doing it until morning."),
    ("*", "", "{A} WOULDN'T LET GO",
     "{A} held on to the front of {B}'s jacket the whole way home today and would not let go, not even when {Medic} "
     "came out to meet us. During the raid {A} had been knocked flat by a blow to the head and could not remember "
     "{A_his} own name for the first hour, but {A_he} knew {B}. In the end {Medic} cut the jacket off {B} and left "
     "it in {A}'s fist so {A} could be carried in. {A} has a split scalp with eleven stitches across it and one "
     "pupil bigger than the other. {B} sat up all night in a shirt, waking {A} every hour because {Medic} said {A} "
     "must not sleep too deeply. I'm afraid of what that pupil means, and I haven't told {B}."),
    ("*", "", "BREATH FOR BREATH",
     "{B} brought {A} back today by pressing on {A_his} chest until {A} breathed again. {A} had been knocked flat at "
     "{site} by a blow straight to the breastbone, and when {B} reached {A_him} the breathing had stopped and the "
     "lips were turning blue. {B} knelt over {A}, pushed down hard with the heel of {B_his} hand, counting out loud, "
     "and blew into {A_his} mouth between counts. It took nearly two minutes. Three of {A}'s ribs broke under {B}'s "
     "hands, and {Medic} says that is what happens when it is done properly. {A} says the ribs hurt worse than the "
     "blow. Nobody in the camp knew how to do that except {B}, so tomorrow {B} is teaching it to the rest of us, "
     "starting with me."),
    ("*", "", "HANGING FROM A BEAM",
     "A rotten floor gave way under {A} near {site} today, and {B} caught {A}'s wrist as {A} went through and held "
     "on, hanging by one arm from a beam, until the rest of us got there with a rope. {A} was dangling over a drop "
     "of two floors with a broken collarbone from the fall onto the edge, screaming every time {B}'s grip slipped. "
     "Neither of them will say how long it lasted. {B}'s shoulder came half out of its socket holding on, and "
     "{medic} pushed it back tonight while {B} bit on a folded towel. {B} keeps telling everyone the shoulder is "
     "fine, and it isn't. {A}'s collarbone is strapped tight and {A} can't lift that arm above the waist. I'm making "
     "{B} rest it for three days, even if I have to sit on {B_him}."),
    ("*", "", "A BAD SONG, LOUDLY SUNG",
     "{B} sang the whole way home from {map} today, flat and loud, because somebody once told {B_him} that a person "
     "who hears a song doesn't drift off, and {A} had lost enough blood from a stab wound in the side to keep "
     "drifting. {A} drifted off twice and got sung back both times. I went down {dn} times today and was still awake "
     "enough to complain about the singing, and {B} took that as a compliment. {Medic} packed the wound tonight and "
     "says the next two days will decide it. If {B} falls asleep, I'll do the singing myself."),
    ("*", "", "A WET POP",
     "{A}'s shoulder came out of its socket at {site} today when {A_he} hit the ground, and {B} put it back on the "
     "spot with a boot in {A}'s armpit and one long pull. The sound was a wet pop that all of us heard. {A} screamed "
     "once and then swore it didn't hurt, which was a lie, and spent the rest of the day at the trucks handing out "
     "water with the arm strapped across {A_his} chest. Tonight the shoulder is black from the collarbone to the "
     "elbow and {A} can't lift a cup to drink. I'll do {A}'s share of the carrying until that arm works again."),
    ("*", "", "WASHING UP AT THE TROUGH",
     "{B} stood at the trough for an hour tonight washing {A}'s blood off {B_his} arms. Earlier {B} had carried {A} "
     "out of the raid over one shoulder with {A}'s thigh laid open, and the blood had run down to {B_his} elbows and "
     "dried there. {B} kept scrubbing with sand long after the water ran clear, until the skin was raw. In the end "
     "{A}, with forty stitches in the thigh, hobbled out on a crutch and took the brush away. I'd been watching from "
     "the doorway the whole time, and I didn't go over."),
    ("*", "", "\"LEAVE ME\"",
     "{A} told {B} to leave {A_him} at {site} today, and {B} refused and carried {A} out anyway. {A} had a bullet in "
     "the hip and couldn't stand, and was sure that the two of them would both go down if {B} tried. It took {B} "
     "twenty minutes to get {A} to the trucks, half carrying and half dragging, and neither of them will tell anyone "
     "what was said on the way. I asked {B} tonight, and {B} only shook {B_his} head and went on scraping {A}'s "
     "blood out from under {B_his} fingernails. I'm not going to ask again."),
    ("*", "", "THE SMALLEST OF US CARRIED {A}",
     "{B} carried {A} out from {site2} today, and {B} is the smallest of us by a full head. {A} had gone down with a "
     "deep cut across the back of the thigh, and the blood was coming so fast that {B} did not wait for anybody "
     "bigger to get there. {B} got {A} up across both shoulders and walked. Halfway to the trucks {B} had to put {A} "
     "down and stand bent over with both hands on {B_his} knees, and then lifted {A} again before anyone could "
     "offer. {Medic} put fourteen stitches in the thigh tonight and says one more inch and the blade would have "
     "opened the big vessel. {B}'s shoulders are bruised black where {A}'s belt buckle dug in. I was twenty yards "
     "away and I let the smallest of us do it."),
    ("*", "", "THE FIRST LINK",
     "The story going round {camp} tonight is that {B} dragged every one of us back up at {site} today, and it isn't "
     "true. {B} got {A} up the first time, after a blow that split {A_his} scalp and filled both eyes with blood, "
     "and then {A}, half blind, got me up, and I went down {dn} times and was pulled up by four different people. "
     "{B} is the one getting the credit for all of it, and {B} hates that so much that {B_he} {B_has} been hiding in "
     "the stores all evening to get away from people thanking {B_him}. {A} is in the infirmary with a towel pressed "
     "to {A_his} head, laughing about it. At supper tomorrow I'm going to tell the whole thing in order, with every "
     "name in it."),
    ("*", "C", "{B} PULLED TWO OUT",
     "{B} dragged both {A} and {C} out of {site} today, one with each hand, because they went down a step apart and "
     "nobody else was close enough. With {A} by the collar and {C} by the belt, {B} went backwards through a doorway "
     "hardly wide enough for one, and their boots left two long red smears on the floor. {A} had a bullet through "
     "the shoulder, and {C}'s ankle was turned almost backwards. Once all three were behind cover, {B} sat down and "
     "shook until {B_his} teeth rattled. Tonight {Medic} set {C}'s ankle with a crack I heard from the yard, and {A} "
     "is asking for food, which {Medic} says is a good sign. I was too far away to help, and I should have been "
     "closer."),
    ("*", "C", "{B} COULD ONLY CARRY ONE",
     "{A} and {C} were both down at {site} today, and {B} could only carry one of them at a time. {B} took {A} "
     "first, because {A} was bleeding from the neck and {C} had only been knocked unconscious, and got {A} to the "
     "trucks with a hand pressed over the wound the whole way. Then {B} went back for {C}, who had come round by "
     "then and was crawling on {C_his} elbows with a broken wrist. Both of them came home. {Medic} says ten more "
     "minutes would have been too long for {A}, and {C} keeps telling everyone that {B} chose right, but {B} hasn't "
     "been able to look at {C} all evening. Tomorrow I'm putting {B} and {C} on the same watch, so they have to talk "
     "about it."),
    ("*", "", "A CURTAIN FOR A BANDAGE",
     "{B} tore down a curtain near {site2} today, rail and all, because it was the only clean cloth within reach, "
     "and wound it four times round {A}'s chest over a knife wound under the arm. {Medic} unwound it tonight and "
     "says the cloth was clean enough that the wound has a real chance. I'm keeping {A} in bed until {medic} says "
     "otherwise."),
    ("*", "", "A FINGER SHORT OF THE BONE",
     "A blade went through {A}'s boot at {site} today and stopped a finger short of the bone, and {B} cut the "
     "leather away, packed the wound with moss and wrapped the foot in {B_his} own scarf. I went down {dn} times "
     "today, and {A}'s foot is the one thing I keep thinking could have been much worse. {A} has already asked me "
     "twice when {A_he} can go out again, and the answer is not this week."),
    ("*", "", "PASSED FROM HAND TO HAND",
     "We carried {A} out of {site} today in relays, because {A} is the heaviest of us and nobody could carry {A_him} "
     "more than twenty yards alone. {A} had gone down with both knees smashed, and {B} took {A_him} first and handed "
     "{A_him} on to the next of us, and so on down the line to the trucks. I was the fourth pair of arms. {A}'s "
     "blood soaked through my sleeves and the front of my shirt in those twenty yards. {Medic} says one knee will "
     "heal, but the other is crushed so badly inside that {A} may not bend it properly for months. {B} sat with {A} "
     "through the whole examination and held {A_his} hand when {Medic} said that. I set up that line too slowly, and "
     "every second of it was more time {A} spent bleeding."),
    ("*", "", "A HAND ON {A}'S CHEST",
     "{B} stayed with {A} behind cover at {site} for the rest of the raid, with one hand flat on {A}'s chest to feel "
     "it rise, because {A} had been knocked unconscious by a blow to the head and wouldn't wake up. {A} came round "
     "on the truck, sick and not knowing where {A_he} {A_was}. When we lifted {A} down at the gate, {B} said, "
     "\"{A_He} {A_is} still here,\" to nobody in particular. {Medic} wants {A} kept awake all night, so I'm taking the "
     "first half and {B} the second."),
    ("*", "", "{A}'S BOOT-HEEL BRUISE",
     "{A} woke up in camp tonight with a bruise on the breastbone the shape of a boot heel and no memory at all of "
     "{site}. {B} told {A} where it came from: {A} had stopped breathing after a blow to the head, and {B} had "
     "pushed on {A}'s chest with both hands until {A} started again. {A} touched the bruise for a long time and then "
     "asked {B} to tell it again from the beginning. {Medic} says {A} may never remember the day. I'm glad, "
     "honestly, because I do."),
    ("*", "", "NOBODY TALKED ON THE ROAD",
     "Nobody talked on the road home from {map} today. I had gone down {dn} times and half the crew had dragged me "
     "back up at least once, and {A} walked the whole way on {B}'s arm with blood running out of {A_his} ear. "
     "{Medic} says the eardrum burst from a blast close by and may not heal. I'm the one who stood up when I "
     "shouldn't have, every time."),
    ("*", "", "DRAG MARKS OUTSIDE THE GATE",
     "There are two long drag marks in the dirt outside our gate tonight, with a dark smear between them, from where "
     "{B} pulled {A} the last hundred yards home on a coat. {A} broke {A_his} pelvis in a fall at the raid and "
     "couldn't sit up, so the coat was the only way to move {A_him}, and {B} pulled it alone because the rest of us "
     "were carrying the others. {Medic} has strapped {A}'s hips together with a sheet and says {A} must lie flat for "
     "six weeks and not try to stand. After supper {B} walked along the marks with a cup of tea all the way back to "
     "the bend in the road, and {A} watched from the infirmary window. Tomorrow I'll rake the marks over myself, "
     "before the kids see them."),
    ("*", "", "A BELT FOR A SPLINT",
     "{B} used the old belt with the silver buckle to splint {A}'s arm at {site} today, and that belt is the only "
     "thing {B} still has from {B_his} family. Both bones of {A}'s forearm had snapped in the fall, and {B} laid two "
     "boards along the arm and pulled the belt tight around them without stopping to think. {Medic} handed the belt "
     "back tonight with the buckle bent flat. I'm finding someone tomorrow who can straighten it, because {B} won't "
     "ask."),
    ("*", "", "{B} CAME TO ME FIRST",
     "{B} came to me before {A} at {site} today, even though {A} was the one who was hurt worse. I had gone down "
     "again, {dn} times by the end, and I was shouting, while {A} lay quiet with a knife wound in the side, so {B} "
     "went to the noise first. {A} counted on {A_his} fingers while {A_he} waited and got to fifty before {B} "
     "reached {A_him}. {Medic} says the quiet ones are usually the worse ones. {A} insists the order was right "
     "because I'm the one leading. I don't think it was right, and I'm going to tell {B} so tomorrow, gently."),
    ("*", "", "ONE MOUTHFUL LEFT",
     "{B} had one mouthful of water left in the canteen at {site} today and gave it to {A}, whose mouth was full of "
     "broken teeth and blood, so {A} could rinse it out and breathe. I went down {dn} times and drank from that same "
     "canteen twice before then, and I never thought to save any. I'm carrying two canteens next time."),
    ("*", "", "IN, HOLD, OUT",
     "{B} talked {A} through every breath on the walk home from {map} today, in, hold, out, because a bullet had "
     "gone through the top of {A}'s chest and every time {A} panicked, {A_his} breathing went short and wet. At the "
     "river crossing {A} complained that {B} was being bossy, and {B} said that was the first complaint in two hours "
     "and the best news of the day. {Medic} was waiting at the gate with a basin and took {A} straight in. The "
     "bullet missed the lung by less than a finger. I'd give {B} a medal if we had any, so instead {B} gets my bunk "
     "by the stove tonight."),
    ("*", "", "{B} SWEPT THE INFIRMARY",
     "{B} swept {A}'s blood off the infirmary floor tonight with {cook}'s broom, then rinsed the broom and swept "
     "again, because {B} could not sit still while {medic} worked. {A} came back from the raid with a knife wound "
     "low in the belly, and {medic} had to open it wider to check that nothing inside was cut. {A} lay on the cot "
     "with the dressing over the middle and watched {B} sweep for most of an hour, and somewhere in that hour {A} "
     "started crying and couldn't stop. Nothing inside was cut. I'm letting {B} sleep on the floor next to the cot "
     "tonight, whatever {medic} thinks of it."),
    ("*", "", "{A} LET {B} CARRY",
     "{A} let {B} carry {A_him} out of {site} today, and {A} has never let anybody carry anything for {A_him}, not "
     "even a bucket of water. A blade had opened {A_his} calf from the back of the knee nearly to the heel, and {A} "
     "tried twice to stand on it before {A_he} gave up and put an arm round {B}'s neck. {B} took {A} the whole way "
     "out on one hip. {Medic} needed two hours and most of our thread to close the calf, and the muscle underneath "
     "was cut so deep that {A} will limp for weeks. At supper {A} thanked {B} in front of everyone, and {B} went red "
     "to the ears. I've known {A} since the day we came here, and that's the first thank-you I have ever heard from "
     "{A_him}."),
    ("*", "", "{A} HELD THE STRAP",
     "{A} came home today holding on to the strap of {B}'s pack, because a blade had gone through {A}'s foot at "
     "{site} and {A} could only move if somebody towed {A_him} along. {B} walked with the pack over one shoulder and "
     "{A} hopping behind, gripping the strap, all the way to the trucks and then from the trucks to the gate. By the "
     "end {A}'s hand had cramped shut around it, and {medic} had to open the fingers one at a time while {A} swore "
     "at everybody in the room. The foot itself is worse: the blade went in on top and came out through the sole, "
     "and {medic} says {A} won't put a boot on it for three weeks. I went down {dn} times today, and I walked home "
     "on two good feet. That should have been me on the end of that strap, not {A}."),

    # ---- W: Wolves (22) ----
    ("W", "", "A POWDER BURN",
     "{B} fired over {A}'s body at {site} today, so close that the muzzle flash burned through {A}'s jacket and "
     "blistered the shoulder underneath, because a Scar was running in at {A} with a machete and there was no other "
     "angle. The Scar went down. {A} has a burn the size of a palm and has been showing it to everyone who walks "
     "past the infirmary as the shot that saved {A_him}. {B} cleaned the rifle twice this evening and wouldn't come "
     "to supper, because {B_he} {B_has} worked out how close that shot came to {A}'s head. I've told {A} to stop "
     "showing the burn around and go and thank {B} properly instead."),
    ("W", "", "A SLING FOR A TOURNIQUET",
     "{B} made a tourniquet out of a rifle sling at {site} today, cutting a new hole in it with a knife point "
     "because it was too long to go tight around {A}'s leg. A Scar arrow had gone through {A}'s thigh, and the "
     "bleeding wouldn't stop. {B} had to leave the rifle lying there to carry {A}, and it never came home. Tonight "
     "{medic} cut the arrow out and says the leg will keep, and I went down {dn} times today and never once had to "
     "wait as long as {A} did. The quartermaster can shout at me about the rifle all day tomorrow, and I'll stand "
     "there and take it."),
    ("W", "", "ONE DOWN ON CHANNEL TWO",
     "{B} called it in on the radio from {site} today: \"One down, bringing {A} out.\" Then {B} dropped the set, got "
     "both hands under {A}'s arms and dragged {A_him} back along the floor toward the trucks, because {A_he} had "
     "been hit low in the stomach and could not stand. I heard the call at the trucks while I waited for my turn to "
     "run in, and after it I heard nothing for four minutes. {Medic} took the bullet out tonight. It had gone in "
     "above the hip and stopped against the bone, and {A} bit clean through a leather strap while it came out. I had "
     "my hand on the door of the truck the whole four minutes, ready to go and look for them, and I'm still not sure "
     "why I waited."),
    ("W", "", "THE DOG FOUND {A}",
     "The handler's dog found {A} today, after we had already counted heads at the trucks and come up one short. "
     "During the raid {B} had pulled {A} behind a low wall and left {A} there for a minute to get help, and then {B} "
     "was knocked down {B_himself} and could not remember which wall it was. {B} shouted until {B_his} voice gave "
     "out. The dog took less than five minutes. It found {A} lying in the weeds with a bullet hole through the calf, "
     "and it stood barking over {A} until we came. {B} keeps apologising to {A}, and {A} keeps telling {B} to stop. "
     "Without that dog we would have driven home without {A}, and I was the one who was about to give the order to "
     "leave."),
    ("W", "", "THE TRIP MINE",
     "{A} set off a trip mine at {site} today, and {B} carried {A} out with what was left of {A_his} right foot "
     "wrapped in {B_his} jacket. The blast took off two toes and laid the sole open to the bone, and {A} was sitting "
     "up staring at it when {B} got there. {B} turned {A}'s face away, tied a sling round the ankle and hoisted {A} "
     "onto {B_his} back. {Medic} cut away what was left of the third toe tonight and cleaned the foot with alcohol "
     "while {A} screamed into a folded blanket. {A} will walk again, {Medic} says, but not this month. I didn't tell "
     "anyone to watch the ground there, and that one is on me."),
    ("W", "", "THE LAST TEN YARDS",
     "{B} carried {A} out of {site} across {B_his} shoulders today, after a Scar's machete opened the back of {A}'s "
     "knee down to the tendon. {A} is usually the one who carries other people, and {A} hated every yard of it, so "
     "at the FOB gate {A} made {B} put {A_him} down so {A_he} could walk the last ten yards in alone. {A_He} fell on "
     "the fourth step and I caught {A_him}. {Medic} says the tendon is half cut and {A} could lose the use of that "
     "leg if {A_he} put{A_s} weight on it before it heals. I watched the first three steps and did nothing, and I "
     "should have stopped {A} at the gate."),
    ("W", "", "THE ROW ON THE CONCOURSE",
     "We laid our wounded out in a row on the concourse tonight, on groundsheets under the old beer adverts, and {A} "
     "was fourth in the line with a bullet hole through the palm. {B} went down the whole row with a canteen, "
     "starting at the far end. I went down {dn} times today and got up every time, and I lay on the end of that row "
     "anyway until {medic} told me to get up and make room."),
    ("W", "", "ISAAC'S JACKET",
     "{B} made a stretcher out of two rifles and {B_his} own jacket at {site2} today, sleeves turned inside out and "
     "the rifles pushed through them, because {A} had a bullet in the thigh and couldn't walk. Four of us carried "
     "{A} out on it, each with a rifle end in one hand, and {A} cried out every time the rifles knocked together. It "
     "held, but the jacket split down the back seam before we reached the trucks, and it was the jacket Isaac gave "
     "{B} the day {B} joined the WLF. {B} says the jacket did its job. Tonight {medic} found the bullet against the "
     "thigh bone and got it out in one piece. I'm going to tell Isaac myself what happened to that jacket, before "
     "somebody else does it worse."),
    ("W", "", "TAPE FROM A RIFLE STOCK",
     "{B} unwound the grip tape from {B_his} own rifle today to hold a dressing on {A}'s hand. {A} had grabbed a "
     "blade by the edge to keep it away from {A_his} throat, and the palm was cut open under all four fingers, deep "
     "enough to show the white of the tendons. Our bandages were long gone by then, so {B} wound the tape three "
     "times round the hand and the dressing held until we reached the trucks. {Medic} says two of the fingers may "
     "never close properly again. {B} spent the evening trying to wind string onto the rifle grip and cursing every "
     "time it slipped. If we bring a single roll of bandages home tomorrow, it's going to {B}."),
    ("W", "", "THE LAST SMOKE",
     "{B} threw our last smoke canister at {site} today and walked into the cloud with one hand out in front, "
     "because {A} was down somewhere inside it with a broken arm and no way to crawl. It took four minutes. {B} came "
     "out carrying {A}, both of them coughing so hard that {B} threw up at the trucks. That was the last smoke we "
     "had, so in the morning I'll be begging the quartermaster for more."),
    ("W", "", "{B} LEFT THE POST",
     "{B} left {B_his} post at {site} today to drag {A} back to the trucks, and the sergeant wants {B} punished for "
     "it. My order was to hold that spot, and {B} heard it. But {A} was lying ten yards away with a bullet through "
     "the jaw, choking on blood and teeth, and {B} decided the order could wait. {A} lost four teeth and part of the "
     "tongue, and tonight {Medic} wired the jaw shut with boiled fence wire. For weeks {A} will be drinking through "
     "a straw. After supper the sergeant came to ask what I'm going to do about {B}. I'm going to tell the sergeant "
     "that I'd rather have {A} alive than my fucking order kept."),
    ("W", "", "THE PLATE VEST",
     "{B} pulled {A}'s plate vest off at {site} today, folded it in four and knelt on it over the wound in {A}'s "
     "thigh with both knees, because it was the heaviest flat thing within reach and the blood was coming out in "
     "spurts. That held until we got {A} to the trucks. I went down {dn} times myself today and I didn't see any of "
     "it. {Medic} says the bullet nicked the big vessel in the leg, and that without {B}'s knees {A} would never "
     "have reached the trucks alive. {A} wants the vest back, holes and all, so I'm scrubbing it myself tonight."),
    ("W", "", "{B} KEPT THE RADIO OPEN",
     "{B} kept the radio open the whole drive home from {map} today, telling the FOB what {Medic} would need for {A} "
     "so it would be ready at the gate. {A} had taken a bullet in the belly, and {B} sat in the back of the truck "
     "with one hand on the wound and the radio in the other: bleeding slower, eyes open, pulse fast and thin. Isaac "
     "came on once and told {B} to stop wasting the battery, and then he stayed on the line and listened all the way "
     "to the gate. {Medic} had the table, boiled water and two lamps waiting, and was cutting within a minute of the "
     "truck stopping. {A} is alive tonight with a row of stitches from the navel to the hip. Those minutes saved at "
     "the gate were {B}'s doing, and Isaac knows it as well as I do."),
    ("W", "", "THE BLADE STAYED IN",
     "A Scar's blade went into {A}'s side at {site} today, and {B} left it in, because pulling it out would have "
     "opened the wound and {A} would have bled out before the trucks. {B} cut the cord off the radio, wrapped it "
     "twice round {A} to hold the handle still and walked {A} out with an arm under {A_his} shoulders. Tonight "
     "{medic} took the blade out on the table with everything ready, and says leaving it in is the only reason {A} "
     "is alive. {B} says {B_he} {B_was} just in a hurry. I would have pulled the fucking thing out myself, and {A} "
     "would be dead."),
    ("W", "", "A BANDOLIER SPLINT",
     "{B} splinted {A}'s wrist at {site} today with an empty bandolier, because there was nothing else stiff within "
     "reach. {A} had landed on the hand when {A_he} went down, and the wrist was bent backwards at an angle that "
     "made me look away. {B} folded the bandolier twice, laid the forearm along it and buckled it tight, and {A} "
     "held the arm against {A_his} chest all the way to the trucks. {Medic} pulled the bones back into line tonight "
     "while {B} held {A}'s elbow, and all of us in the room heard them grate. {A} won't hold a rifle until the wrist "
     "knits, and that is one rifle fewer at every raid until then."),
    ("W", "", "AN ARROW ON THE BOARD",
     "The sergeant chalked the names of everyone who went down today on the board by the armoury, and mine was up "
     "there {dn} times, one mark for each time somebody dragged me back up. After supper {B} went up to the board "
     "and drew an arrow from {A}'s name to {B_his} own, because {B} was the one who carried {A} out with a bullet "
     "lodged under the collarbone. {Medic} got the bullet out tonight and says two inches lower and it would have "
     "gone into the lung. Nobody has rubbed the arrow out, and if anybody tries, they can explain it to me."),
    ("W", "", "THE GATE CHECK",
     "{B} stood beside {A} at the FOB gate check today with one hand on {A}'s dressing the whole time, because the "
     "guards make everybody coming back from a raid strip to the waist and wait in line, bleeding or not. A Scar "
     "arrow had torn a strip of flesh off the back of {A}'s arm above the elbow, and the guard took a long time over "
     "it. {B} explained twice exactly how it happened, and the second time {B}'s voice cracked. The guard let {A} "
     "through in the end, and {medic} had the arrow wound cleaned and closed within the hour, and {B} wouldn't eat "
     "until it was done. I vouched for both of them at the gate, and I'll stand in that line with anyone who comes "
     "home bleeding."),
    ("W", "", "A BULLET THROUGH THE JAW",
     "{B} talked {medic} through {A}'s wound over the radio today from {site}, because {A} couldn't talk at all with "
     "a bullet through the jaw. The jaw is broken on the left side and two teeth came out with the bullet. {B} kept "
     "the radio pressed to {B_his} ear and did exactly what {medic} said, packing the mouth from the inside and "
     "keeping {A}'s head turned so the blood would run out instead of down. On the truck {B} held {A}'s head in "
     "{B_his} lap and hummed the whole way back. Tonight {medic} wired the jaw shut, so {A} will be drinking soup "
     "through the gap in the teeth until the jaw heals. Tonight {A} wrote on a slate that the soup had better be "
     "hot. I'll be the one asking {cook} for that soup every day."),
    ("W", "", "{B} PUT OUT THE FIRE",
     "{B} put out the fire on {A}'s back at {site2} today with {B_his} own jacket and bare hands. A bottle of "
     "burning fuel had burst against the wall beside {A}, and {A} came out of it screaming with {A_his} coat alight "
     "from the collar to the waist. {B} knocked {A} flat, rolled {A_him} in the dirt and beat the flames out, and "
     "both of {B}'s palms blistered white. {Medic} cut the coat away tonight, and some of the skin of {A}'s back "
     "came away with it. The burn runs from the neck to the belt, and {Medic} says the next week decides whether it "
     "goes bad. There is one jar of burn salve in the whole FOB, and it is half gone already. Burn salve is the "
     "first thing I'm looking for on the next raid, and I don't give a damn what else we leave behind for it."),
    ("W", "", "THE LAMP",
     "{B} held the lamp for {Medic} for forty minutes tonight while a bullet was dug out of {A}'s back. The "
     "infirmary generator was being saved for the morning, so that lamp was all the light we had, and {B} stood over "
     "the table without moving while {Medic} cut along the shoulder blade to reach it. The bullet had stopped a "
     "finger's width from the spine, and by the time it came out {A} had fainted from the pain. I went down {dn} "
     "times today, and I spent those forty minutes sitting on the infirmary floor with my back to the wall because "
     "my legs would not hold me. {B} never once asked to be relieved. I'd have handed the lamp to somebody else "
     "after ten."),
    ("W", "", "ISAAC CAME TO THE INFIRMARY",
     "Isaac came down to the infirmary in the middle of the night, which he rarely does, and stood at the foot of "
     "{A}'s cot for a long time. {A} came back from the raid with a bullet through the lung, and {B} had been "
     "sitting beside the cot holding {A}'s wrist since the afternoon. Isaac told {B} that the WLF looks after its "
     "own and that {A} would have whatever {medic} needed. He didn't smile when he said it. I was standing by the "
     "door with a bucket and would have given a week's rations to be somewhere else. Tomorrow I'll find out if Isaac "
     "meant it, because {medic} needs a chest drain we don't have."),
    ("W", "", "THE TRUCK AT THE BRIDGE",
     "The driver kept the truck running at the bridge today against standing orders, and that is why {A} reached "
     "{medic} in time. {B} carried {A} out of {site} with a bullet through the groin, and the blood was coming so "
     "fast that {B}'s trousers were soaked to the knee by the time they reached the bridge. {B} slid {A} into the "
     "back and the truck pulled away before the doors were shut. {Medic} was in the yard with the table already set "
     "up, because the driver had radioed ahead, and half the crew lined up to give {A} blood. I went down {dn} times "
     "today and walked to the bridge on my own. Nobody is going to ask the driver about those orders, and if the "
     "sergeant does, I'll say I gave them."),

    # ---- S: Seraphites (22) ----
    ("S", "", "THE HAMMER HAFT SPLIT",
     "{B} took a Wolf's machete on the haft of {B_his} hammer at {site} today, standing over {A}, who was down with "
     "a broken ankle and could not move. The haft split in two, and {B} swung the head at the Wolf a hand's width "
     "from {A}'s ear until the Wolf backed away. The blade came down the split haft and cut deep across the back of "
     "{B}'s hand, and tonight {medic} closed it with eleven stitches. {A} says it was the Light that held the wood "
     "together long enough. I won't argue with that, and tomorrow I'll carve {B} a new haft from the ash by the "
     "landing."),
    ("S", "", "THREE NOTES RISING",
     "{B} whistled the call for a carry at {site} today, three notes rising, and our people answered from three "
     "sides. {A} lay in the grass with a hole through the meat of {A_his} side, and {B} could not lift {A} alone "
     "because {B}'s own palm had been cut open. The bearers reached them in less than a minute and took {A} out "
     "between them while {B} walked behind with the cut hand pressed into {B_his} armpit. Tonight {Medic} found that "
     "the wound had gone through without touching the gut, and called it a mercy. {B} needed nine stitches in the "
     "palm. Half of the young ones in our party did not know that call, so I'm teaching it to them on the beach "
     "tomorrow."),
    ("S", "", "{B} BREATHED FOR {A}",
     "{B} breathed for {A} at {site} today, kneeling in the open while the Wolves were still shooting, because {A} "
     "had taken the butt of a Wolf rifle across the throat and had stopped breathing. {B} tipped {A}'s head back and "
     "breathed into {A_his} mouth twice, then twice more, and {A} came back gasping and clawing at {A_his} own neck. "
     "Tonight {A}'s throat is so swollen that {A_he} can only whisper, and {medic} says it will go down in a few "
     "days if it doesn't close up first. I watched all of it from too far away to help, and I have never been so "
     "afraid for another person."),
    ("S", "", "THE FOURTH LINE",
     "{B} said the Prophet's words over {A} at {site} today, low and steady, while {A} lay bleeding from a bullet in "
     "the side: that we do not leave the one who is hurt. {A} had gone grey and was not answering. At the third line "
     "{A} opened {A_his} eyes and said the fourth with {B}, and they finished the teaching together while I pressed "
     "on the wound. Tonight {medic} took the bullet out from under the lowest rib. I have doubted some of the "
     "teaching in quiet moments, but I did not doubt that part today, and I will tell the Elders so."),
    ("S", "", "A PLANK AND A LAMP",
     "We carried {A} home from {site} today on a plank, with an Elder walking in front holding up a lamp, because a "
     "Wolf bullet had broken {A}'s hip and {A} could not sit. I went down {dn} times myself and was pulled back up "
     "each time, and {A} was the one who pulled me up for one of them, so I took a corner of that plank. The edge "
     "cut into our hands the whole way down to the boats, and nobody changed sides. {Medic} says the hip will mend "
     "crooked and {A} will walk with a stick. I will carry {A}'s water and firewood until the bone has knit."),
    ("S", "", "THE BOWSTRING",
     "{B} cut the string off {B_his} own bow today and used it as a tourniquet on {A}'s thigh. {A} had taken a blade "
     "high on the leg, and the blood was soaking through {A_his} trousers faster than anyone could press it, so {B} "
     "wound the string three times above the cut and twisted it tight with an arrow shaft. There was no scream, but "
     "{A} bit {A_his} own sleeve until {A_his} gums bled. In the village {Medic} had to cut the string out of the "
     "skin, because it had sunk in so deep. {B} spent the evening at the fire with the unstrung bow across {B_his} "
     "knees, asking everyone for gut to make a new one, and nobody had any to spare. I'm giving {B} the string off "
     "my own bow tomorrow, because {B} would do the same for me."),
    ("S", "", "BITTER HERBS FOR THE PAIN",
     "{B} chewed bitter island herbs into a paste at {site} today and packed it into the hole in {A}'s foot with a "
     "thumb. A bullet had gone in through the top of the foot and out through the sole, and every step {A} took "
     "after that left a red print. {B} keeps a twist of those herbs at the bottom of {B_his} satchel for {B_his} own "
     "bad back, and used all of it. {A} stopped crying within a minute. Tonight {Medic} washed the foot out with "
     "boiled salt water while {A} held on to {B}'s arm, and thinks three of the small bones are broken. The herbs do "
     "nothing to keep a wound clean, only the pain away, and if they had not been in {B}'s satchel I would have had "
     "nothing at all to give {A}."),
    ("S", "", "BETWEEN BREATHS",
     "{B} carried {A} on {B_his} back from {site} to the boats today and prayed the whole way, a few words at a time "
     "between breaths. {A} had been hit in both legs and could not stand, and {B} would not let anybody else take "
     "the weight, even when {B_his} knees started to buckle on the slope down to the water. What {B} kept saying was "
     "\"Light, I am tired. Light, this one is mine to carry.\" At the landing {B} lowered {A} into the boat, then sat "
     "down in the shallows and could not get up for a long time. {Medic} took two pieces of metal out of {A}'s legs "
     "tonight and says both wounds will heal if they are kept dry. I offered to take a turn on the slope, and when "
     "{B} refused, I let {B} refuse."),
    ("S", "", "STITCHED WITH FISHING LINE",
     "{B} stitched {A}'s face with fishing line on the way home from {site}, because the cheek was bleeding into "
     "{A}'s mouth and would not stop. A rifle butt had split it from the cheekbone to the corner of the lip, and "
     "every time {A} tried to speak the edges pulled apart. {B} sat {A} down on a low wall, held the needle in a "
     "candle flame and put in nine stitches with hands as steady as when mending a net. {Medic} looked at the work "
     "in the village and left it as it was. {A} cannot chew, so tonight {A_he} drank {A_his} supper through a reed. "
     "I asked the Elders to keep {A} home from the next raid, and they agreed before I had finished asking."),
    ("S", "", "{B} HELD THE WOUND SHUT",
     "{B} held {A}'s belly shut with both hands from {site2} to the boats today. A blade had opened {A} across the "
     "stomach just under the navel, and when {B} rolled {A} over, part of the gut was showing through the cut. {B} "
     "pressed it back with a flat palm, tied {B_his} own sash round the middle to hold it, and kept both hands over "
     "the sash while two of us carried. I went down {dn} times out there and came back up every time, but this is "
     "the thing from today I will see when I close my eyes. {Medic} washed the gut with boiled salt water tonight "
     "and sewed the belly in two layers. If the gut was pierced, {A} will be burning with fever in two days, and "
     "there is nothing in our stores to fight it. I'm praying that it wasn't."),
    ("S", "", "A HAND OVER {A}'S MOUTH",
     "{B} dragged {A} up a slope into the rocks above {site} today and lay over {A_him} with a hand across {A_his} "
     "mouth while a group of Wolves went past below, because {A}'s leg was broken above the knee and {A} could not "
     "have run. Every time {B} shifted {B_his} weight, the broken leg moved, and {A} bit down on {B}'s hand to keep "
     "from crying out. {B}'s palm has four deep tooth marks in it tonight, and {medic} washed them out with salt "
     "water and bound them. Neither of them will boast about it, so I am writing it here. Tomorrow at evening prayer "
     "I will ask the Elders to give thanks for {B} by name."),
    ("S", "", "THE BLADE LEFT BEHIND",
     "{B} dropped {B_his} machete at {site} today to carry {A}, whose knee had been smashed by a Wolf's rifle butt, "
     "and we came home without it. That machete was blessed at {B}'s cutting, and the Elders do not like a blade "
     "left behind for the Wolves to take. {B} asked me tonight if {B_he} could go back for it at first light, alone. "
     "I said no, because a place is never safe the morning after a fight, and {B} sat with {A} instead, holding the "
     "knee steady while {medic} strapped it. If the Elders ask about the blade, I will tell them it was my order, "
     "and that is the truth."),
    ("S", "", "{B} TORE UP THE PRAYER LINEN",
     "{B} tore up {B_his} white prayer linen at {site} today to bind {A}'s leg. {A} had gone down with the shin "
     "broken clean through, and the bone had come out through the skin just above the ankle. We had nothing else "
     "clean enough to wrap round open bone, so {B} pulled the linen out of {B_his} pack, where it stays folded for "
     "evening prayers, and ripped it into strips without asking anybody. {Medic} pushed the bone back in tonight "
     "while {A} bit down on a leather strap, and the scream carried across half the village. {B} will have to pray "
     "in an old shirt until the weavers have cloth again. I'm giving {B} my own linen tomorrow, and I will tell the "
     "Elders why."),
    ("S", "", "A SPLINT OF BOW STAVE",
     "{B} broke {B_his} own bow over a knee at {site} today to splint {A}'s leg, because the shin had snapped clean "
     "through when {A} fell. {B} bound the two halves on with the bowstring and walked {A} out on a stick. That was "
     "the best bow in the village, so tomorrow I will ask the Elders for yew to make {B} a new one."),
    ("S", "", "{B} WOULD NOT LET GO OF THE WOUND",
     "{B} would not take {B_his} hands off {A}'s wound at {site2}, so we carried the two of them out together. {A} "
     "had been shot through the upper arm, and the blood came out in spurts with every heartbeat, so {B} knelt in "
     "the mud with both hands pressed on the hole and refused to move them for anything. Four of us lifted {A} by "
     "the shoulders and legs while {B} walked bent over beside us, still pressing, all the way to the boats. On the "
     "crossing {Medic} tied the arm off above the wound and finally told {B} to let go. {B}'s hands were stiff and "
     "red to the wrists, and {B_he} held them in the sea at the landing for an hour. {A} still has the arm, and "
     "{Medic} says that is {B}'s doing and nobody else's. I'll be at {A}'s side every morning until we know the arm "
     "will live."),
    ("S", "", "THE BOAT HOME",
     "{A} came home across the water with {A_his} head in {B}'s lap and {B}'s hand pressed over a hole in {A_his} "
     "side. Out there a bullet had gone in under {A}'s last rib, and {B} had dragged {A} to the boats by the back of "
     "the collar. I went down {dn} times out there and was pulled back up every time, so I was too weak to row and "
     "sat in the bow counting the strokes. {B} talked to {A} the whole crossing so {A} would not drift off: about "
     "goats, about the nets, about the boat {B} wants to build. {Medic} washed the wound by lamplight on the "
     "landing, and the smell of it made the young ones step back. The bullet went straight through, and {Medic} says "
     "that is the only reason {A} will keep the kidney. That wound was mine to hold shut, and I could barely lift my "
     "own arms."),
    ("S", "", "THE ELDER COUNTED TWICE",
     "The Elder counted us at the water's edge tonight, from the first boat to the last, and then counted again, "
     "because nobody had expected all of us to come home. I had gone down {dn} times and been pulled back up each "
     "time, and {A} could only stand because {B} was holding {A_him} up by the belt, with a Wolf bullet through "
     "{A}'s shoulder and the arm hanging useless. At the second count the Elder laid a hand on {B}'s head and said "
     "something too quiet for me to hear. We are not supposed to count the faithful twice, and the Elder knows that "
     "better than any of us. {Medic} took the bullet out of {A}'s shoulder after evening prayer, and {B} held the "
     "lamp without shaking once. I didn't ask the Elder what was said, and I won't ask tomorrow either."),
    ("S", "", "SALT ON {A}'S LIP",
     "{A} fainted twice on the landing tonight, and {B} brought {A} round both times with a wet finger of sea salt "
     "on the lip, the way the old women of the island do for a child. At {site} a blade had opened {A}'s forearm "
     "from the wrist almost to the elbow, and {B} had tied it off on the spot, but not before a lot of blood was "
     "gone. {A} spat the salt out the first time and laughed weakly the second, the first sound {A} had made since "
     "the raid. {Medic} closed the arm with nineteen stitches and wants {A} to drink salted broth every hour until "
     "morning. {B} is doing the pouring, and I'm sitting up with them, because {B} hasn't slept since yesterday "
     "either."),
    ("S", "", "A PRAYER FOR THE STITCHES",
     "{Medic} sewed {A}'s scalp back down tonight by candlelight, forty-four stitches with a bone needle. A blow in "
     "the raid had torn it loose from the forehead to the crown, and it hung over {A}'s ear when we brought {A} in. "
     "{B} sat across the mat and prayed without a sound, and {A} watched {B}'s lips the whole time instead of the "
     "needle. I held the candle, and my hand shook worse than {A} did."),
    ("S", "", "THE GATE OPENED FOR THEM",
     "{A} whistled the gate call tonight while {B} carried {A_him} up from the boats, because {B} had no breath left "
     "to do it. {A} had a bullet through the calf, and {B} had carried {A_him} the whole way from the landing. The "
     "gate opened before the note ended, and half the village came out to take {A} from {B}'s arms. I came up the "
     "path behind them, and I am ashamed that I never once offered to take a turn."),
    ("S", "", "A PRAYER ON THE PATH",
     "{B} stopped at the shrine above the landing tonight with {A} in {B_his} arms and would not go on until the "
     "prayer was said. {A} had been beaten badly at {site}: the nose broken flat, one eye swollen shut, and a cut "
     "across the scalp that had soaked {A_his} hair stiff with blood. {Medic} was waiting at the top of the path and "
     "called down to hurry. {B} said the prayer anyway, slowly, every word of it, while {A}'s blood dripped onto the "
     "stones. Then {B} climbed the rest of the way and laid {A} on the table, and {Medic} straightened the nose with "
     "both thumbs while {A} fainted. I was angry with {B} for those minutes on the path, and I am still angry, but I "
     "knelt and said the prayer too."),
    ("S", "", "WHISTLES FOR THE WOUNDED",
     "The Elder had a whistle blown for each of our wounded before the boats left the shore today, and {B} blew "
     "{A}'s, because {A} had no breath for it. A Wolf's boot had broken two of {A}'s ribs on the left side and "
     "pushed them inward, so every breath made a wet sound. It was a poor, cracked note. {A} lay in the bottom of "
     "the boat with {A_his} eyes shut and said it was the best whistle {A_he} had ever heard. {Medic} says one of "
     "the ribs may have touched the lung, and we will listen to {A}'s breathing all night. I am taking the first "
     "watch, because I am the one who sent {A} in."),
]

POOLS["raid.big"] = [
    # ---- any faction (27) ----
    ("*", "", "LINES ON THE BACK OF A HAND",
     "{B} kept count of every one of their people I put down today, drawing a line on the back of {B_his} own hand "
     "with a pen each time, and at the gate {B} held the hand up for everyone and called out {k}. {A} grabbed {B}'s "
     "wrist and pulled the arm down, because the children had come out to meet the trucks and were standing right "
     "there. {B} scrubbed the lines off at the trough afterwards with sand until the skin was raw, but by supper two "
     "of the children were drawing lines on their own hands and asking me which ones were real. I told them I didn't "
     "remember any of it, and I'm going to keep telling them that."),
    ("*", "", "BEHIND THE BACK WALL",
     "{A} was sick behind {site} as soon as the raid was over today, bent double with {A_his} hands on {A_his} "
     "knees, and {B} stood between {A} and the rest of us so nobody would see. {A} had put down more of theirs today "
     "than on any raid before, and {A_his} hands were still shaking at supper. On the way home {A} wiped {A_his} "
     "mouth on {A_his} sleeve and said, \"That is not a thing I want to get used to.\" I've got used to it. I put down "
     "more of them than {A} did, and I ate two bowls tonight, and that frightens me more than anything that happened "
     "out there."),
    ("*", "", "A DRAWING IN THEIR PACK",
     "{B} picked up a pack one of theirs dropped at {site} today and found a child's drawing folded inside, four "
     "people and a dog in front of a house. {A} told {B} to throw it away, and they argued about it all the way to "
     "the gate, because {A} had put down too many of theirs today to want to look at their children. It's in {B}'s "
     "bunk tonight, under the blanket, and I'm not going to make {B} get rid of it."),
    ("*", "", "{A} CUT IT ALL OFF",
     "{A} cut off most of {A_his} hair with a kitchen knife tonight, because the blood in it would not wash out, and "
     "it was not {A_his} blood. {A} had spent the end of the raid on the ground holding one of ours together until "
     "{medic} could get there, and when we got home {A_he} washed {A_his} head four times at the trough and could "
     "still smell it. {B} found {A} at the stove with the knife, took it away, sat {A} down and finished the job "
     "properly with scissors, so at least it's even. I put down {k} of theirs today and came home with clean hands, "
     "and {A} came home like that from holding someone. I don't like that it's that way round."),
    ("*", "win", "THEY CALLED IT A GOOD DAY",
     "We won today, and everybody at the gate called it a good day, and {A} walked straight past them to the "
     "washroom without stopping. {A} was the one who pulled {B} out from {site2} by the collar after {B} was knocked "
     "down, and {B}'s face is a mess: the nose broken flat and both eyes swollen shut. {Medic} pushed the nose back "
     "into shape with two thumbs while {B} swore at everyone in the room. Somebody put a bowl of soup in {A}'s hands "
     "at supper, and {A} held it until it went cold and then spooned it into {B}, who couldn't see the bowl. We won, "
     "and I'm the only one of the three of us who ate supper tonight."),
    ("*", "loss", "THE LONGEST WALK HOME",
     "{A} dragged a leg all the way home from {map} today, after a raid we lost even though I put down {k} of "
     "theirs. A blade went into the back of {A_his} knee and cut something that {medic} says may never heal "
     "straight. {B} walked at the front carrying an empty sack, because {B} refused to leave it behind, as if we "
     "might still fill it on the road. When {medic} cut {A}'s trouser leg off at home, the whole calf was black with "
     "blood under the skin. We have three days of food if we're careful, and tomorrow's raid is one we have to win. "
     "I need to stop counting what I put down and start counting what we carry home."),
    ("*", "", "THE GOOD BOOTS",
     "The storekeeper gave me the only new pair of boots in {camp} tonight, as a reward for how many of their people "
     "I put down at {site} today. I gave them straight to {B}, whose own boots split along the sole two days ago and "
     "who has been walking on cardboard and tape ever since, and {B}'s heels are rubbed raw from it. {A} said I had "
     "earned them and should keep them, and when I wouldn't, {A} went and told the storekeeper, who came over to our "
     "table and said rewards are not for passing on. {B} put the boots back on the counter and went back to the "
     "tape. I'm going to the storekeeper first thing in the morning, and this time I'm staying until {B} walks out "
     "of that room wearing them."),
    ("*", "", "THE LONG WALK FROM THE RAID",
     "We came back from {map} slowly today, because {A} could only shuffle after a blow to the stomach that left "
     "{A_him} passing blood. {B} held {A} up the whole way and would not let anyone else take the weight at the "
     "gate. {Medic} says {A} has to lie flat and take only water for two days. I spent the raid putting down every "
     "one of theirs I could reach, and walked home at the front without looking back once. I'm sleeping in the "
     "infirmary tonight."),
    ("*", "", "DOUBLE RATIONS FOR {A}",
     "{B} has a bullet hole through the meat of {B_his} upper arm tonight, and {A} spent the whole evening picking "
     "{B}'s dried blood out of {A_his} own cuffs with a fingernail, because {A} was the one who tied the arm off and "
     "held it shut on the way to the trucks. {Medic} says the bullet went clean through and missed the bone by the "
     "width of a thumb. The camp was very quiet after we came in. The children were kept inside, the dogs lay down "
     "in the yard, and the people who usually play cards went straight to bed. I put down more of their people today "
     "than anyone, and none of it was quick enough to stop the one who shot {B}. {A} gets double rations tomorrow, "
     "and nobody had better call that a prize."),
    ("*", "", "THE ONE {A} DIDN'T HIT",
     "{A} hesitated at {site} today because the one in front of {A_him} looked no older than fifteen, and that half "
     "second cost {A} a knife through the hand. The blade went in between the bones of the palm and out of the back, "
     "and {B} pulled it out on the spot because {A} was trying to run with it still in. {Medic} says {A} will keep "
     "the hand but may not grip properly with it again. {A} keeps saying {A_he} would hesitate again. {B} keeps "
     "saying that next time {B_he} will be the one standing where {A} was. Not one face of the ones I put down today "
     "stayed with me, and I'm not sure that's better."),
    ("*", "win", "THE BEST HAUL AND NOBODY CHEERED",
     "We won at {map} today and brought home the best haul in weeks: a cart of tinned fish, two sacks of flour and a "
     "spool of copper wire. The camp cheered at the gate, and {A} and {B} unloaded the cart one tin at a time "
     "without once looking at each other. {B} told me why after supper. {A} froze when it was {A_his} turn to run "
     "in, and {B} went in ahead of {A} without being asked, and came back with a knife cut across the forearm that "
     "{medic} closed with eleven stitches. {A} thinks the whole camp knows, and {A_he} {A_has} been scrubbing the "
     "same pot in the kitchen for an hour so {A_he} won't have to sit with anyone. Nobody knows except {B} and me, "
     "and I'm keeping it that way, but tomorrow I'm going to sit with {A}, pot or no pot."),
    ("*", "", "KEEPING {A} AWAKE",
     "I put down {k} of theirs today, and {A} took a blow to the head at {site} that knocked {A_him} out cold for a "
     "full minute. {B} carried {A} back over one shoulder, and {medic} said {A} had to be kept awake all night in "
     "case something was bleeding inside the skull. So {B} sat up with {A} by the stove, shaking {A_him} every time "
     "{A_his} eyes closed and asking the same three questions over and over: what's your name, where are we, who's "
     "on watch. At two in the morning {A} got the third one wrong, and {B} went white and ran to fetch {medic} out "
     "of bed. It was only tiredness. I took over at four so {B} could sleep, and now it's six and {A} keeps asking "
     "me what my count was today, and I don't want to say it out loud."),
    ("*", "", "FED WITH A SPOON",
     "I broke two knuckles on my right hand at {map} today, and {A} has been feeding me with a spoon since supper "
     "because I can't close my fingers. {Medic} strapped the hand to a board and said that's what I get for using my "
     "fist when I had a good blade. {B} laughed so hard that soup came out of {B_his} nose. I went out today feeling "
     "like the best fighter we have, I came home needing help to eat, and I deserve that laugh."),
    ("*", "loss", "TWO SHIRTS OF BLOOD",
     "{A} bled through two shirts on the way home from today's lost raid, and I put down {k} of theirs for nothing. "
     "The cut opened {A_his} side at {site} from the bottom rib to the hip, and {medic} had to hold the edges "
     "together with both hands while {B} threaded the needle, because there was nobody else. Twenty-six stitches, "
     "and {A} was awake for every one of them because there was nothing to give {A_him} for the pain. {B} has a "
     "broken finger {B_he} never mentioned until {B_he} tried to hold a spoon. The stores have enough for two days "
     "at half bowls. Tomorrow we go back out with {A} in the infirmary, and I'll be the one telling everyone to eat "
     "less."),
    ("*", "", "{B} SHARPENED THE BLADE",
     "{A} threw {A_his} blade away tonight because it was too notched from today's raid to cut bread, and {B} fished "
     "it out of the scrap bin and sat up with a whetstone. When {A} asked why, {B} said a blade that has done that "
     "much work should get a rest and a clean edge, not the bin. {A} took it back before bed. My own blade is worn "
     "out too, and I'm sharpening it myself, because I don't want anyone doing it for me."),
    ("*", "", "SICK BEHIND THE TRUCKS",
     "{B} threw up behind the trucks after {map} today, and the whole crew pretended not to hear it. {B_He} had been "
     "next to me at {site2} for most of the afternoon, and I put a lot of their people down there, more than I could "
     "count at the time. {A} walked over with a canteen and a rag and stood with {B} as though it was an ordinary "
     "job, and then the two of them came back and sat down with the rest of us. On the drive home {B} kept looking "
     "at my hands instead of my face. I don't know what {B} saw me do at {site2} that I didn't notice myself, and "
     "I'm afraid to ask."),
    ("*", "win", "WE ALL SLEPT TOO WELL",
     "We won at {map} today, and I put down more of their people than anyone else in the crew. When we got back "
     "nobody even went to supper: we dropped onto the first bunks we reached, boots on and unwashed, and {cook} kept "
     "the pot on the stove until midnight in case anyone woke up. {A} woke up first and came and found me in the "
     "dark, and said it frightened {A_him} that {A_he} could sleep like that after what we did today. {B} slept "
     "straight through with a bandaged ankle propped on a pack, and didn't even stir when {A} knocked over the water "
     "jug. I told {A} it was only how tired we were. I slept just as well as everyone else, and I'm not sure that "
     "was the true answer."),
    ("*", "", "FORTY-THREE SLIVERS",
     "{A} spent the whole fight covering my back today, and that is how {A_he} ended up on {A_his} hands in a sheet "
     "of broken glass when {enemy1} rushed us. Tonight {B} picked the glass out of {A}'s palms by lamplight with the "
     "tip of a sewing needle, one sliver at a time, and dropped each one into a saucer. It took over an hour. {A} "
     "counted the slivers out loud and got to forty-three before {B} told {A_him} to stop counting. I held the lamp, "
     "and my hand shook so badly that {B} had to tell me to brace my elbow on the table. After {A} fell asleep, {B} "
     "found three more slivers in the left palm and took them out without waking {A_him}. People keep congratulating "
     "me on how many I put down today, and nobody mentions who was kneeling in glass so I could do it."),
    ("*", "", "{A} RODE IN THE OTHER TRUCK",
     "{A} asked me at {site}, once it was over, how many of their people had gone down to me, and I told {A_him} the "
     "truth, which was more than anyone else in the crew. {A} nodded and climbed into the other truck for the ride "
     "home. {B} told me later that {A} was in a crew years ago that was run by somebody who liked the shooting too "
     "much, and that {A} left them in the middle of the night with nothing but a blanket. I don't think I'm like "
     "that. I sat with {A} at supper anyway and talked about nothing but the turnips, and {A} let me. I'll keep "
     "sitting there until {A} makes up {A_his} mind about me."),
    ("*", "", "SUPPER ON THE FLOOR",
     "We ate supper on the floor of the hall tonight, because the benches had been carried to the infirmary for the "
     "people who came back cut up. {B} had both hands bandaged to the wrists after grabbing a blade by the edge to "
     "keep it off {A}'s throat, so {A} fed {B_him} a spoonful at a time, and {B} let {A} do it, which told me how "
     "bad the hands were. {Medic} says the cuts went into the tendons of two fingers on the right hand and that they "
     "may never bend properly again. I put down {k} of their people today, and I was so hungry afterwards that I had "
     "two bowls while {B} was still being fed. I'm not proud of that, but I'm not going to lie about it either."),
    ("*", "loss", "MY BEST COUNT AND AN EMPTY CART",
     "My count today at {map} was {k} of theirs, and we still lost. They had people left to send in when we had "
     "none, and we came home with nothing but our own hurt. {B} has a hand that was stamped on until the bones "
     "across the back of it broke, and {medic} set them one at a time while {B} bit through a leather strap. {A} was "
     "dragged out by {B} with a knife wound in the belly that {medic} says missed the gut by a finger's width, and "
     "it's packed with the last clean dressing we have. Tomorrow there's half a bowl each. I keep thinking that if I "
     "had stayed back and covered our people instead of chasing my count, we might have had someone left at the end."),
    ("*", "", "EGGS, THREAD, CANDLES, A TOY",
     "{B} picked up a shopping list at {site} today that had fallen out of the coat of one of their people I put "
     "down, and brought it home folded in a pocket. It said eggs, thread, candles, and a toy for the little one. {A} "
     "read it over {B}'s shoulder at supper and reached to throw it in the stove, and {B} folded it smaller and put "
     "it away again. Neither of them finished eating. I put that person down myself, and I wish {B} had left the "
     "list where it fell."),
    ("*", "", "SIX ROUNDS BETWEEN THREE",
     "I put down {k} of their people at {site} today, and it cost us almost every round we took out. At the trucks "
     "{A} emptied all our pouches onto a coat and counted what was left, and it came to six rounds between the three "
     "of us, so {A} split them two and two and two. {B} had a long cut across the back of {B_his} hand from a broken "
     "window and held it in {B_his} lap the whole ride home, and when we stopped to eat, {B} broke the last heel of "
     "bread into three with the good hand. The storekeeper wrote the six rounds down tonight and then looked at me "
     "for a long time. {A} spent the evening at the bench going through the spent cases, hoping to find one that "
     "hadn't fired, and found none. Tomorrow somebody goes out with two rounds because I couldn't stop shooting."),
    ("*", "", "THE CART AT THE GATE",
     "{A} and {B} scrubbed the cart at the gate until well after dark tonight, because it had carried our wounded "
     "back from the raid and the boards were soaked through with their blood. {Cook} handed them a brush and a pail, "
     "and they knelt on either side of it and did the wheels, the boards and the tailgate, then started again from "
     "the front. {A} had held one of the wounded down on that cart while {medic} packed a hole in a thigh, and {B} "
     "was still wearing the shirt with the handprints on it, and only took it off at midnight to put it in the "
     "stove. I put down a lot of their people today, and everyone wants to talk to me about that. Nobody has asked "
     "{A} or {B} about the cart, so it goes in here."),
    ("*", "", "TWO BUCKETS FROM THE WELL",
     "{A} knocked {B} flat during the raid today, because {B} had frozen and was standing up in the open with "
     "{B_his} arms hanging while I tried to hold off their people on my own. {B} split {B_his} lip open on a stone "
     "when {B_he} hit the ground, and the two of them haven't spoken since. After supper {A} went out to the well, "
     "came back with two full buckets and set one down outside {B}'s door without knocking, then went to bed. A few "
     "minutes later {B} carried it in and washed the blood off {B_his} chin. I'll take that for tonight, but "
     "tomorrow they ride in the same truck whether they like it or not."),
    ("*", "win", "A BOWL OF DRIED APPLE",
     "We won at {map} today, and tonight {B} left a bowl of the good dried apple on {A}'s bunk with a note that said "
     "only: for today. {A} carried {B} the last hundred yards back after a kick bent {B_his} knee sideways, and "
     "{medic} says the knee will hold if {B} stays off it for a week. {A} ate the apple slowly and put the note in "
     "{A_his} jacket. I'm not supposed to know about any of this, so I'm writing it here instead of saying anything."),

    # ---- W (9) ----
    ("W", "", "SIGNING FOR THE BRASS",
     "The armourer counted out my spent brass on the table when we got back today, and it came to more rounds than I "
     "could believe, for {k} of theirs. Every round that leaves the armoury has to be signed back in or paid for, so "
     "{A} and {B} sat at the table with me and signed the book under my name, line by line, while the armourer "
     "counted. {A} counted along under {A_his} breath and stopped at two hundred. {B} kept a straight face until the "
     "end and then went outside and threw up behind the armoury. Isaac reads that book every morning. I want "
     "somebody to count my brass again tomorrow, because I'd like the number to be smaller."),
    ("W", "", "WHAT FELL OUT OF THEIR POCKETS",
     "I put down more Scars today than anyone else in the crew, and afterwards {A} and {B} went over what their "
     "people had dropped at {site} when they were hit. Their own crew had dragged their wounded back to their "
     "trucks, but pockets split open in the scramble, so there were whistles, three knives, a bone comb and a small "
     "carved wooden bird lying in the dirt. {A} laid it all out on a tarp and {B} wrote every piece into the "
     "quartermaster's book, because anything we bring home has to be signed for. By supper the knives were in "
     "stores, the comb had gone missing from the tarp and {B} had put the bird in {B_his} shirt pocket without "
     "asking anyone. I signed the page anyway. Some of those things fell out of pockets of people I shot today, and "
     "I signed for them as easily as I sign for beans."),
    ("W", "win", "THE STADIUM CHEERED",
     "We won today, and when the radio at the FOB called it, half the stadium cheered from the stands. I put down "
     "more Scars than anyone in the crew, and people kept slapping my back all the way to the mess hall. {A} sat on "
     "the concourse steps with {A_his} helmet between {A_his} boots, because {A_he} had been right next to {B} when "
     "a Scar arrow went through {B}'s cheek and broke two of {B_his} back teeth. {B} sat down beside {A_him}, "
     "spitting blood into a rag every few minutes, and neither of them joined in. Tonight {medic} pulled the "
     "arrowhead out through the inside of the mouth and put eleven stitches in the cheek. I cheered with everyone "
     "else, and I wish I hadn't."),
    ("W", "", "A POCKET FULL OF BRASS",
     "{B} came back from today's raid with every pocket full of spent brass, and the quartermaster paid for it in "
     "ration tins, one tin per hundred casings. The WLF reloads its own shells, so brass is worth something here, "
     "and {B} had been scooping it up wherever {B_he} could reach. Most of it was mine. I fired round after round "
     "today, and put down more of them than I want to count, and afterwards {B} handed me a share of the tins as if "
     "I had earned them. {A} told {B} to keep the tins and buy {A} a drink with them instead, and the two of them "
     "were still arguing about it at midnight. I gave my share to the kids' table, because I don't want to eat off "
     "that brass."),
    ("W", "loss", "NOTHING TO SHOW FOR IT",
     "We lost at {map} today, and I put down {k} Scars before we ran out of people to send in. My own count means "
     "nothing when we come home with empty trucks. {A} took an arrow through the cheek that broke two teeth on the "
     "way in, and {medic} had to cut the head out through the inside of {A_his} mouth while {B} held {A_his} jaw "
     "open with both thumbs. {B} has a gash across the scalp that bled so badly on the drive home we thought it was "
     "worse than it was, and the shirt {B_he} wore went into the fire. {A} can't eat solid food for a week, and "
     "there's no soup to give {A_him}, because there's nothing in the stores to make it with. Fuck my count. We go "
     "back out tomorrow, and this time we bring something home."),
    ("W", "", "THE VEST IN THE BUCKET",
     "{A} washed {A_his} vest in a bucket behind the FOB tonight, because it was soaked with blood from {B}'s scalp, "
     "which a Scar laid open with a machete from the crown to just above the ear, so deep that {medic} had to pick a "
     "chip of bone out of it before closing. The water went from red to pink to clear, and the cloth kept a dark "
     "patch that won't lift. {B} sat beside {A_him} with twenty-two stitches and a shaved strip down the side of "
     "{B_his} head, and carried the bucket to the drain each time it needed emptying. I asked the quartermaster for "
     "a new vest, and the quartermaster laughed, because there are no new vests, only this one. I put down more "
     "Scars than anyone today and I still can't get {A} a clean vest. Fuck."),
    ("W", "", "WATER FOR A SCAR",
     "{B} stopped to give water to a hurt Scar at {site} today, and the Scar said something to {B} in the old island "
     "tongue that none of us understand. {A} had told {B} to leave it and keep moving, because a Scar can still use "
     "a knife lying down, and {B} came away with a gash down the forearm from exactly that. {Medic} put fourteen "
     "stitches in it tonight. {B} says the Scar didn't mean to do it, that it was fear. {A} says {B} is an idiot and "
     "has said so at every meal since. I put more of them down today than I can count without the sergeant's book, "
     "and {B} gave one of them water. I'd like to be more like {B}, and I'm afraid it would get me killed."),
    ("W", "", "A DEBRIEF THAT RAN LATE",
     "The sergeant's debrief ran past midnight tonight because {A} stopped in the middle of the account of {site} "
     "and could not go on. {A} had been giving it in a flat voice, everything in order, my {k} included, until "
     "{A_he} got to the moment {B} went down with a knife wound in the side at {site}, and then {A} just stared at "
     "the table. Nobody moved. {B}, with a dressing still taped over {B_his} ribs, finished the sentence for {A}, "
     "almost word for word the way {A} would have said it, and the sergeant let it stand and wrote it down. "
     "Afterwards {A} sat on the bench outside with {A_his} head in {A_his} hands, and {B} sat beside {A_him} with "
     "the dressing leaking. I should have stopped that debrief an hour earlier, and the sergeant would have let me."),
    ("W", "", "THE STRING OF BEADS",
     "{A} brought home a string of carved Scar prayer beads from {map} today, picked up off the ground where one of "
     "the Scars I hit went down. {A} wanted to hang it over our bunks as a trophy of the day, because I put down "
     "more of them than anyone else and {A} was proud of it for me. {B} grew up close to Scar country and says those "
     "beads are cut one for each of their dead, and {B} took {B_his} blanket and slept in the corridor rather than "
     "share a room with them. I made {A} hand the beads in to the quartermaster tonight. {A} sulked through supper "
     "and kicked the table leg hard enough to spill the water jug, and I let it go. I don't want a trophy of today "
     "anywhere near where we sleep, and I'm not sorry."),

    # ---- S (9) ----
    ("S", "", "THE ELDERS WALKED OUT",
     "I brought down {k} of the Wolves at {map} today, and tonight {A}, {B} and I gave the account of it to the "
     "Elders in the long room. When the number was said, the eldest stood up, touched each of us on the brow with a "
     "dry thumb and walked out. The other Elders followed one by one, and we were left standing in front of empty "
     "benches. {B} went down to the landing afterwards and scrubbed {B_his} arms in the sea up to the elbows until "
     "they were red, and {A} sat on the long room steps and would not eat. I took bread down to {B} and stood there "
     "holding it, because I couldn't think of anything to say that would help. I would rather have been scolded. "
     "Tomorrow I will go to the eldest and ask plainly what that meant, because the whole village saw it."),
    ("S", "", "NOTHING THAT GLOWS OR SPEAKS",
     "Many Wolves fell to my hand at {site} today, and the things they dropped when their own people carried them "
     "off came home with us. There was a box with wires hanging out of the back, a card sealed in clear plastic with "
     "a stranger's face on it, a knife with a rubber handle and a tin of coffee. {B} laid them out on the grass by "
     "the landing and {A} said the cleansing prayer over each one, because the Elders teach that nothing of the old "
     "world comes into the village without it. The box, the card and the knife went into the sea one after another, "
     "and {A} watched each one sink before saying the next line. The coffee went to the Elders, who will decide. I "
     "held the card for a long time before I let {A} throw it, because the face on it was younger than {B}, and I "
     "will have to confess that at the prayer house."),
    ("S", "win", "A SONG FROM THE STEPS",
     "We brought home a full share today, and the village sang for {A} and {B} from the steps of the prayer house "
     "until long after dark, because the two of them carried most of it up from the boats. {A} stood at the front "
     "with a bowed head and one hand pressed to the side of {A_his} face, where a Wolf's fist had split {A_his} lip "
     "and loosened two teeth. {B} stood to one side holding a bandaged wrist. Neither of them sang the last verse, "
     "and later {B} told me why: they had both seen me when it was over, shaking so hard I could not stand, and they "
     "thought the song should have been for everyone who went in. I didn't know they had seen me. Tomorrow I'm going "
     "to thank them properly, before morning prayer."),
    ("S", "", "WASHING IN THE SEA",
     "I put down {k} Wolves today, and when we got home I went down to the shore with {A} and {B} to wash it off. "
     "{A} scrubbed {A_his} sleeves in the salt water until the cloth went thin, because the blood on them was not "
     "{A_his} own and {A_he} could not stand to have it near {A_his} skin. {B} washed the hammer, then the knife, "
     "then my knife, without asking me. The Elders teach that every person struck down in anger must be answered for "
     "in prayer, and on the walk up {B} asked me whether I would say {k} prayers tonight. I told {B} I would. I am "
     "on my knees in the prayer house writing this between them, and I have lost count twice."),
    ("S", "loss", "FALLING BACK TO THE BOATS",
     "The Wolves beat us at {map} today, and we came back to the boats with nothing but our hurt, though I put down "
     "{k} of them myself. {A} carried {B} the last stretch to the shore, because a Wolf's boot had snapped {B_his} "
     "shin and the broken end was pushing against the skin. In the boat {A} kept {B}'s leg straight across {A_his} "
     "lap the whole crossing while {B} bit on a rope to keep from screaming. {Medic} pulled the bone straight on the "
     "shingle by lamplight while four of us held {B} down, and {B} fainted halfway through. The Elders have cut the "
     "evening meal to one bowl of kelp broth until we bring home a share. I prayed for the Wolves I put down "
     "tonight, and then I prayed for something to bring home tomorrow, and I think only the second prayer was "
     "honest."),
    ("S", "", "AN APPLE FROM THE ELDER",
     "{A} has not spoken since the raid, and this evening an Elder came down to the drying sheds, put an apple in "
     "{A}'s hand and told {A_him} that the Light does not ask us to enjoy what we must do. {A} took a blow to the "
     "side of the head today and has had a ringing in one ear since, and I think the silence is half that and half "
     "the rest. {B} watched from the door, then came and sat by {A}, cut the apple into thin pieces and fed them to "
     "{A} one at a time. Nobody brought me an apple, and I'm glad, because after what my own hands did out there "
     "today I don't think I could have eaten it."),
    ("S", "", "CONFESSION IN THE PRAYER HOUSE",
     "I put down {k} Wolves today, and tonight the Elder made me confess each one of them out loud in the prayer "
     "house before I was allowed to eat. That is the teaching: whoever strikes another in anger kneels and names the "
     "act, so that the whole village carries it together. It took most of an hour. {A} knelt beside me, because {A} "
     "had put down fewer and finished quickly, and stayed on {A_his} knees until I was done. {B} brought bread and "
     "dried fish to the door of the prayer house and waited there with it, because {B} knew I would not be able to "
     "face the hall afterwards. My knees are raw and my voice is gone, and if I have to, I'll do the same tomorrow."),
    ("S", "", "THE ONE WHO COULD NOT PRAY",
     "{A} could not find the words of the evening prayer after the raid tonight, and stayed on {A_his} knees in the "
     "prayer house long after the rest of us stood up. {A} has a long gash across the palm from catching a Wolf's "
     "blade bare-handed, and the hand is bandaged so thick that {A_he} could not put {A_his} palms together the way "
     "the faithful do, and every time {A_he} tried, {A_he} lost the words and started crying. {B} knelt beside {A}, "
     "held up {B_his} own two hands palm to palm where {A} could see them, and said the prayer in a murmur, a few "
     "words at a time, so {A} could follow. By the third line {A} had it. I said my own prayer quickly tonight, "
     "after putting down more Wolves than I could name, and I should have been the one kneeling there."),
    ("S", "", "THE LETTER IN THE POUCH",
     "{A} burned a Wolf's letter tonight, one of the things their people dropped at {site} when I brought so many of "
     "them down. It was in a leather pouch with a ring and a knife, and {A} read it once by the fire and then put it "
     "in the flames. {B} grabbed for it and burned three fingers pulling it back out, but it was already black. {A} "
     "went to bed, and {B} sat up late with {B_his} hand in a bowl of seawater. The ring is in the offering bowl now "
     "and the knife is with {cook}. I didn't stop either of them, and I didn't read the letter, and part of me "
     "wishes I had."),

    ("*", "", "PINNED UNDER THE SHELVES",
     "{A} was pinned under a steel shelving rack at {site2} today, and {B} lifted it off {A} alone, which is why {B} "
     "can't stand up straight tonight. {A}'s ankle is broken in two places, and the bone came through the skin above "
     "it, so {medic} spent an hour picking grit out of that hole before setting it. {B} lay flat on the floor of the "
     "infirmary the whole time, because lying down was the only way {B_he} could stay in the room. I put down {k} of "
     "theirs at {map} today, and I was at the far end of the place when the rack fell and didn't even know until we "
     "were halfway home. {A} asked for me when it happened, and I didn't come, so tonight I'm the one sitting by "
     "{A_his} bed."),
]
