"""Wave-2 clan lore text: raid.downs (many of ours down, B pulled A out) and raid.big (many enemies killed)."""
POOLS = {}

POOLS["raid.downs"] = [
    # ---- any faction (46) ----
    ("*", "", "THE COAT TORE AND KEPT COMING",
     "{A} lay face down at {site} with a Runner across {A_his} legs. {B} grabbed the coat collar in both fists and "
     "hauled, and the seam tore and the coat kept coming. {A} still wears it, stitched in darker thread."),
    ("*", "", "THE BELT AND THE SPOON",
     "{B} had no cord, so {B} used {B_his} own belt above {A}'s knee and turned the buckle tongue with a spoon "
     "handle until {A} stopped shouting. The spoon came out of {B}'s back pocket and went back in it afterwards, red "
     "to the neck. We went down {dn} times at {site}, and that was the only belt we had. Next time everyone carries "
     "a strap. I'll make a list."),
    ("*", "", "A DOOR FOR A STRETCHER",
     "No stretcher, so {B} and the cook's helper took a door off its hinges at {site} and laid {A} on it. Four of us "
     "carried. A door doesn't turn corners. {A} complained about the hinge plates the whole way, which was fair."),
    ("*", "", "{B}'S SHIRT",
     "{B} pulled {B_his} shirt off over {B_his} head at {site2}, tore it in strips and wound three of them around "
     "{A}'s forearm until the red stopped coming through. Then {B} walked the long way home in the cold. The shirt "
     "hangs on the nail by the cook's door now, brown where it used to be grey, and nobody offers to wash it. "
     "Nobody's going to either."),
    ("*", "", "SPLINT FROM A CHAIR",
     "{A}'s shin had bent in a place a shin doesn't bend. {B} knelt in the dust of {site}, pulled a leg out of a "
     "broken chair and lashed it on with twine, three turns above the break and three below. {A} bit a glove clean "
     "through. They were back on the road before the Runners had finished arguing over what was left of the chair."),
    ("*", "", "THE LAST STIM",
     "The last stim in the medic's tin went into {A}'s thigh at {site}, through the trouser, with {B} counting aloud "
     "to ten because someone once said that was the dose. At eight {A} started cursing, which is how we knew it had "
     "worked. {dn} of us went down that day and the tin went home empty. We need more. I'll put it on the trade "
     "list, ahead of the bullets."),
    ("*", "", "DIGGING IN THE BRICKS",
     "{B} knelt over {A} at {site} and kept {B_his} left hand pressed on the wound while {B_his} right hand threw "
     "bricks at anything that came down the corridor. The bricks ran out before the corridor did. When {A} opened "
     "{A_his} eyes {B} was throwing broken pieces. {A} is going to be fine. {B} wants to know who's paying for the "
     "bricks."),
    ("*", "", "{A}'S BACK ON THE GRAVEL",
     "The gravel yard at {site} took the skin off {A}'s back, and {B} didn't stop to say sorry. {B} had {A} by both "
     "ankles and went backwards for sixty paces with {A_his} head bumping along behind. The skin has grown back. {A} "
     "says what {A_he} remember{A_s} best is the sky going past. I told {A} that's the kind of thing you say when "
     "you've been dragged by your feet for sixty paces. I'd be lying if I said I wasn't angry with {B}. {A} could "
     "have had the back flayed down to the spine and I'd have been told it was necessary. It was necessary. I keep "
     "telling myself it was."),
    ("*", "", "A RUG FOR A SLED",
     "The floor at {site2} was polished tile, and {B} saw it before anybody else did. A rug, a knot tied in one "
     "corner, and {A} laid on it like a parcel. {B} towed {A} the full length of the hall at a run, laughing in a "
     "way that wasn't really laughing, with the rest of the squad running behind carrying the packs. I'd have paid "
     "good rations to see it. The ones who did say it was ridiculous, and also the smartest thing anyone did all "
     "day. The floors in that place were tile all the way back to the stairs. I'm told the rug went in the stores "
     "afterwards and that someone is going to try the trick again, on purpose, for sport. I'd say keep that for a "
     "quiet day. We don't have many."),
    ("*", "", "TWO HANDS ON THE WOUND",
     "{B} kept both hands flat on {A}'s side from {site} all the way to the gate, a mile and a half, with the squad "
     "carrying the two of them. By the time they got in the blood had dried and {B}'s fingers wouldn't come away. "
     "The cook soaked them in warm water until they did, one finger at a time. {A} is going to live. I wanted that "
     "written down first."),
    ("*", "", "NAME EVERY DOG",
     "\"Name every dog you ever had,\" {B} said, and {A} said {A_he} couldn't, and {B} said try. By the fifth dog {A} "
     "was mumbling. By the ninth {A} was awake. Out of {dn} down at {site}, {A} is the one kept alive by a list of "
     "dogs."),
    ("*", "", "THROUGH THE WINDOW",
     "The door at {site} was jammed full, so {B} put a shoulder through the window and passed {A} out like a sack of "
     "flour into the arms of whoever was standing below. Glass opened {B}'s forearm to the elbow and {B} didn't "
     "notice until we were on the road home. {A} stitched it up tonight, badly, and was grateful."),
    ("*", "", "A LADDER AND A HATCHET",
     "We've found out a ladder makes a good stretcher if you strip the rungs. {B} did it with a hatchet in the "
     "doorway at {site} while {A} lay on the floor and watched. The rungs went into the packs for kindling and the "
     "two rails carried {A} all the way out. Nobody hit a corner. Worth remembering for next time: look for a ladder "
     "first."),
    ("*", "", "SPORES IN THE ROOM",
     "The room at {site} was grey with spores and {A} dropped in the middle of a breath. {B} wet a rag from a "
     "canteen, tied it over {A}'s nose and mouth, and dragged {A} out backwards through the cloud holding {B_his} "
     "own breath. {B} was blue at the lips by the time they reached the corridor. {A} was breathing, and that's what "
     "counts. We need proper masks. I keep saying it."),
    ("*", "", "TIED WRIST TO WRIST",
     "After the second time {B} lost {A} in the smoke at {site}, {B} tied {B_his} wrist to {A}'s with a bootlace. "
     "They went through the rest of {map} like that, a hand's length apart. We were down {dn} times in all, and the "
     "lace stayed on until we were inside the gate. It's a stupid idea, and it worked. Which is the whole story of "
     "this raid, really."),
    ("*", "", "THE TIME ON {A}'S WRIST",
     "After the tourniquet went on, {B} scratched the time on {A}'s wrist in charcoal so the medic would know how "
     "long it had been. Crooked numbers. The medic swore and cut it loose with two minutes to spare."),
    ("*", "", "THE DEAD STRANGER'S COAT",
     "{A} was shaking so hard after {site} that {B} took the coat off the nearest dead stranger and put it on {A}. "
     "{A} wore it home and to supper. The cook told nobody whose it was."),
    ("*", "", "\"ON THREE\"",
     "\"On three,\" {B} said, and lifted on two. {A} went up with a yell and a curse and was across {B}'s shoulders "
     "before there was time for a third count. \"I lied,\" {B} said, on the stairs of {site}. \"I always lie about the "
     "three.\" {A} has insisted on a fair count ever since, and I think everyone else will too."),
    ("*", "", "THE GOOD SHOULDER",
     "{A}'s left arm hung wrong and wouldn't close on anything, so {B} got under the right one and walked {A} out of "
     "{site} like a drunk at a wedding. Every step jolted the bad side. At the last stair {A} said {B}'s name in a "
     "voice we hadn't heard before, and {B} kept walking. I won't try to describe the voice. I just know I don't "
     "want to hear it again."),
    ("*", "", "FOUR STITCHES AND A FIFTH",
     "{B}'s hands shook too hard to thread the needle tonight, so {A} talked {B} through it from the cot: in under "
     "the lip, round, out the other side. {A} had been the one down at {site}, and now {A} was the surgeon. Four "
     "stitches that way, then a fifth that {B} put in alone. Crooked, and perfect. The medic looked at it and said "
     "nothing, which from the medic is praise."),
    ("*", "", "A SLED FROM ROOF TIN",
     "A sheet of roof tin, two ropes, and {A} lying on top. That was the sled {B} built in the yard of {site2} while "
     "the others held the gate. It screamed over the cobbles and woke whatever was left in the street. {B} kept "
     "pulling, and by then the street was no use to anyone, quiet or not. It got us out. If somebody wants to tell "
     "{B} it was loud, I'd tell them to try pulling it themselves. For what it's worth, I'm told the tin was off a "
     "barn, and that {B} has already measured the next barn. We'll need more rope, and a longer strap for the front, "
     "and someone to tell {B} that the sled is not for sport."),
    ("*", "", "{A} WOULDN'T LET GO",
     "On the cart home {A} kept a fist wrapped in the front of {B}'s jacket and wouldn't let go. {B} didn't try to "
     "make {A}. The medic had to cut them both out of it, and neither minded."),
    ("*", "", "BREATH FOR BREATH",
     "The basement at {site} was flooded to the waist and {A} had gone under and not come up. {B} got {A} onto the "
     "stairs, leaned on {A}'s chest with the heel of {B_his} hand and counted until the water came out of {A}'s "
     "mouth. It took a long time. {A} says the counting was the worst of it. I think the worst was for {B}, "
     "honestly, but nobody's asking me."),
    ("*", "", "THE FLOOR GAVE WAY",
     "The floor at {site} gave way and {A} went through it. {B} hung from a joist by one arm with {A}'s wrist in the "
     "other hand until the rest of us got there with a rope. Neither of them will say how long it was. {B}'s palms "
     "were open for a week afterwards. I've asked the medic to look at them again. {B} keeps saying they're fine."),
    ("*", "", "A BAD SONG, WELL SUNG",
     "{B} sang the whole way back from {map}, flat and loud, because someone said a person who hears a song doesn't "
     "drift off. {A} drifted off twice and got sung back both times. {dn} of us were down, and every one of us was "
     "awake at the gate and complaining about the music. Best thing that happened all day, if you ask me."),
    ("*", "", "SHOULDER OUT, SHOULDER IN",
     "{A}'s shoulder came out of its socket on the stairs at {site}, and {B} put it back with a boot in the armpit "
     "and a pull that stopped the whole squad where it stood. The sound was a wet pop. {A} screamed once, and then "
     "said it didn't hurt, which was an enormous lie. We all agreed to believe it. Somebody has to carry the packs "
     "while {A} rests the arm."),
    ("*", "", "WASHING UP AT THE TROUGH",
     "Long after the others were asleep {B} stood at the trough behind the cook's hut washing {A}'s blood off "
     "{B_his} arms to the elbow. The water went pink, then clear, and {B} kept going. It was {A}, watching from the "
     "step, who said gently that {B} could stop."),
    ("*", "", "\"LEAVE ME\"",
     "\"Leave me,\" {A} said, on the landing at {site}. {B} said no, and then said it again in a different voice. The "
     "rest of the squad went ahead without a sound. It took {B} twenty minutes and two flights to get {A} out to the "
     "street, and neither of them has ever repeated what was said on those stairs. I've asked. I got two flat looks."),
    ("*", "", "THE SMALLEST OF US CARRIED {A}",
     "We watched from the door of {site2} as {B}, the smallest of us, carried {A} out of the shadow one step at a "
     "time. Halfway down {B} stopped, put {A} down, and stood with both hands on {B_his} knees. Then {B} picked {A} "
     "up again. The squad let out its breath. Nobody offered to take over, because {B} would have refused."),
    ("*", "", "THE FIRST LINK",
     "{dn} of us went down at {site}, and the story the squad tells is that {B} pulled every one. It isn't true. {B} "
     "pulled {A}, {A} pulled two others, and those two pulled others, a chain through the dark. {B} is the first "
     "link and gets the credit, and hates it. I'd like the whole chain on the board, with names, and I'm going to "
     "put it there myself."),
    ("*", "C", "{B} PULLED TWO OUT",
     "{B} had two to pull at {site}, {A} and {C}, and only one pair of hands. {B} took {A} by the collar and {C} by "
     "the belt and went backwards through a doorway built for one. Their boots left two lines in the dust. Then {B} "
     "sat down in the road and shook. I'd have shaken too. Both of them are in the infirmary and both are talking."),
    ("*", "C", "{B} COULD ONLY CARRY ONE",
     "{A} and {C} were both lying still on the tiles at {site}, and {B} could carry only one. {B} chose. {B} took "
     "{A} to the door, set {A} down, ran back for {C}, and nobody in the squad has asked which went first. Both came "
     "home. I don't think {B} will ever be able to put down having made the choice."),
    ("*", "", "A CURTAIN FOR A BANDAGE",
     "The curtain at {site2} was the only clean cloth in the house. {B} tore it down, rail and all, and wound it "
     "round {A}'s ribs four times. Little yellow boats on the print. {A} wore it a month."),
    ("*", "", "A CUT AND A LUCKY BOOT",
     "The knife went through {A}'s boot at {site} and stopped a finger short of the bone. {B} cut away the leather, "
     "packed the wound with a fistful of moss and wrapped the foot in {B_his} own scarf. We went down {dn} times "
     "that day. Out of all of them, {A}'s was the one that could have been much worse, and I'm counting that as "
     "luck."),
    ("*", "", "THE CHAIN OF HANDS",
     "At the lip of the collapse at {site} we made a chain of hands. {B} stood at the bottom with {A} on {B_his} "
     "shoulders and the rest of us made a line up the slope. {A} came up through eleven pairs of arms, passed from "
     "hand to hand like water at a fire, and not one of us let go. I was number seven. My shoulder will hurt for a "
     "week and I couldn't be happier about it."),
    ("*", "", "THREE HOURS UNDER A TABLE",
     "The lights failed at {site}. {B} sat with {A} under a table in the corner for three hours with a hand on {A}'s "
     "chest to feel it rise. The dead walked past twice. When we came with lamps {B} said, \"{A_He} {A_is} still "
     "here.\""),
    ("*", "", "{A}'S BOOT-HEEL BRUISE",
     "{A} woke at camp with a bruise on the breastbone the size of a boot heel and no memory of {site}. {B} told {A} "
     "where it came from and what it had done. {A} touched the bruise for a long time, then said it was a good "
     "bruise and should be left alone."),
    ("*", "", "NOBODY SPOKE ON THE ROAD",
     "The whole road back from {map} went by in silence. {dn} of us still wore the mud we'd been pulled from. {B} "
     "walked at the back with {A} on {B_his} arm. At the gate the cook held it open a bit longer than needed."),
    ("*", "", "DRAG MARKS ON THE ROAD",
     "The drag marks were still on the road outside the gate this morning: two long lines with a smear between, "
     "running from the bend all the way to the step. {B} walked beside them with a cup of tea, back to the bend, and "
     "{A} watched from the window and didn't call out. Rain's due tonight. I'm leaving them until it comes."),
    ("*", "", "A BELT FOR A SPLINT",
     "Two slats of roof slate bound with a belt that was {B}'s grandmother's, no hesitation. {A} lay at {site}, "
     "looked at the silver buckle and promised it would come back. It did. The buckle's dented now."),
    ("*", "", "THE YOUNGEST WENT FIRST",
     "Of the {dn} of us lying in the yard at {site}, {B} went to the youngest first, and then to {A}. {A} understood "
     "why. {A} counted the wait on {A_his} fingers, forty, forty-one, and decided it was the right order. {B} came "
     "back at fifty. Nobody has said a word about it, and I think that's the most honest thing that happened today."),
    ("*", "", "ONE MOUTHFUL OF WATER",
     "The canteen held a mouthful. {B} gave it to {A} at {site}, {A} gave half back, and neither would swallow. In "
     "the end the water went round the whole squad on a spoon. Not one of the {dn} who'd been down was thirsty after "
     "that."),
    ("*", "", "TALKING {A} HOME",
     "{B} spent the whole walk home from {map} talking {A} through each breath. In, hold, out. At the river crossing "
     "{A} complained that {B} was bossy, and {B} said that was the first complaint in six hours and the best news of "
     "the day. The medic was waiting at the gate with a basin. I'd give {B} a medal if we had medals."),
    ("*", "", "{B} SWEPT THE INFIRMARY",
     "When it was over {B} swept the blood off the infirmary floor with the cook's broom, then rinsed the broom, "
     "then swept again. Nobody stopped {B}. {A} lay on the cot with a bandage round the middle and watched the floor "
     "get cleaner a stroke at a time for the better part of an hour. I think it was the sweeping that finally made "
     "{A} cry."),
    ("*", "", "THE LAST STAIR",
     "{A} put a hand on {B}'s head on the last stair at {site}. {A} has never done that before. {B} didn't look up, "
     "just took {A}'s weight and went step by step to the door. The dead stayed where they were. Neither of them has "
     "mentioned it since."),
    ("*", "", "{A} HELD THE STRAP",
     "Two of the {dn} who went down at {site} couldn't stand, and one of them was {A}. {B} gave {A} the strap of the "
     "pack to hold and walked with it over {B_his} shoulder, so {A} could be towed. By the end of the day {A}'s hand "
     "had set around the strap like a root. The medic had to pry it open one finger at a time, and {A} swore the "
     "whole while."),

    # ---- W: Wolves (22) ----
    ("W", "", "ONE SHOT OVER A BODY",
     "{A} was down in the open at {site} and a Scar was running in with a machete. {B} didn't aim at the Scar. {B} "
     "fired once over {A}'s body, close enough to singe the coat, and the Scar broke left. {A} has the powder burn "
     "still, and shows it to every recruit. I wish {A} would stop showing it. {B} should get the credit for the "
     "shot."),
    ("W", "", "A SLING FOR A TOURNIQUET",
     "A rifle sling is eight inches too long for a leg, so {B} cut a new hole in it with a knife point at {site}. It "
     "went on above {A}'s knee. The rifle stayed in the road. That rifle was all we left behind, out of {dn} down."),
    ("W", "", "ONE DOWN ON CHANNEL TWO",
     "\"One down at {site},\" {B} said into the radio in the flat voice they teach you, and let go of the key. Then "
     "{B} dropped the set, took {A} under the arms and went looking for the stairs. A minute later the reply came "
     "out of the radio lying on the floor. It said: coming. I was on the net when it happened, and I can tell you "
     "the whole room stopped talking."),
    ("W", "", "THE DOG FOUND {A}",
     "{B} shouted for a hundred yards and was hoarse by the end. It was the dog that found {A}. It took hold of "
     "{A}'s sleeve and wouldn't let go, then pulled {A} out of the weeds a yard at a time by the coat, with {B} "
     "behind pushing. Now people are asking the handler what the dog gets paid. Extra rations, I'd say."),
    ("W", "", "THE LAST MAGAZINE",
     "{B} fired the whole last magazine from a crouch over {A} at {site}, a long ragged noise, brass bouncing down "
     "the stairs. When the click came there was nothing left to fire and nothing left in the corridor to shoot at. "
     "{B} took {A} by the vest and hauled. I've told the QM we need to count rounds differently. Every one of those "
     "mattered."),
    ("W", "", "A SERGEANT ON {B}'S SHOULDERS",
     "{A} wears a sergeant's stripe on the sleeve and {B} wears none, and it was {B} who put {A} across {B_his} "
     "shoulders at {site}. Nobody saluted. By the time we got to the gate the stripe was blood-brown, and {A} "
     "insisted on walking the last ten yards under {A_his} own power. I didn't help. Rank doesn't carry anyone, and "
     "{A} knows it now."),
    ("W", "", "THE LINE ON THE CONCOURSE",
     "We laid the wounded out in a row on the concourse, on groundsheets, under the old beer adverts. {A} was "
     "fourth. {B} went down the line with a canteen. {dn} of us were down. Not one lay alone."),
    ("W", "", "A STRETCHER OF RIFLES",
     "Two rifles and a jacket make a stretcher, and {B} showed the squad how at {site2}: arms through the sleeves, "
     "rifles through the arms, button the front. {A} rode out between four of us with a rifle at every corner. It "
     "worked well. The jacket was Isaac's gift to {B} and it didn't survive. {B} says it was worth it. Isaac hasn't "
     "said anything yet."),
    ("W", "", "TAPE FROM A RIFLE STOCK",
     "{B} peeled the tape off the stock of {B_his} own rifle and wound it three turns round {A}'s palm to hold the "
     "dressing. {A} looked at the bare grey plastic afterwards and asked what would stop it slipping now. \"Nothing,\" "
     "said {B}. \"I'll cope.\""),
    ("W", "", "SMOKE FOR COVER",
     "{B} threw the last smoke canister at {site} and went into the cloud with one hand out in front like a blind "
     "person. {A} was somewhere in it, down on the floor. It took four minutes. When the smoke thinned out {B} was "
     "carrying {A} out of it, both of them coughing like old engines."),
    ("W", "", "{B} DISOBEYED THE ORDER",
     "The order from the FOB was to hold the line at {site}. {B} heard it. {B} also had {A} on the ground, so {B} "
     "went. The sergeants had plenty to say about it at debrief and nobody wrote any of it down. {B} hasn't been put "
     "on a charge, and I doubt {B_he} will be. I'd have done the same. Don't quote me."),
    ("W", "", "{A}'S PLATE VEST",
     "{B} peeled {A}'s plate vest off at {site}, folded it in four and pressed it flat on the wound with both knees. "
     "Best bandage within a mile. {dn} of us went down, and the vest came home with a hole in it. {A} won't hear of "
     "a replacement."),
    ("W", "", "{B} KEPT THE RADIO OPEN",
     "{B} left the radio open the whole way home from {map} and told the FOB every step: left past the bus, dragging "
     "{A}, over the wall. It sounded like a bedtime story. The medic at the gate had the cot ready and a cup of "
     "something hot, and told {B} the commentary could stop now. I was on the net that night. The whole room "
     "listened. I'll never again complain about people talking on the radio. I'm told the radio net was jammed with "
     "people laughing by the end, and that Isaac himself picked it up once to say it was a waste of battery. Then he "
     "didn't put it down. Everyone knows he listened until the gate. I'd say that's the most Isaac thing I've ever "
     "heard."),
    ("W", "", "A SCAR'S BLADE",
     "A Scar's blade went into {A}'s side at {site}. {B} put a rifle butt into the Scar's face, and then did it "
     "again. {A} was on the floor, grey as ash. {B} didn't pull the blade out. Instead {B} cut the cord off the "
     "radio set, wound it twice round the wound, and started walking. The medic says the blade being left in is the "
     "reason {A} didn't bleed out. {B} says {B_he} {B_was} just in a hurry. The medic says the blade being left in "
     "saved {A}'s life, and I believe that, though I'd have pulled it out myself. That's why I'm not the medic, and "
     "I'm glad. We've put the Scar's body outside the north wall and I've not asked what's to be done with it."),
    ("W", "", "A BANDOLIER SPLINT",
     "An empty bandolier makes a decent splint, as it turns out: two straps and a flat pouch. {B} fitted it to {A}'s "
     "wrist at {site} and tightened the buckle with a stubby fingertip. The wrist set straight. {A} still wears it, "
     "with {B}'s initials on the leather in biro. QM says it's been struck off the books. Fine, I'm not going to "
     "fight about one bandolier."),
    ("W", "", "THE BOARD BY THE ARMOURY",
     "When the raid was done the sergeant chalked the names of the downed on the board by the armoury, {dn} of us, "
     "one under the other. {B} went up to the board and chalked an arrow from {A}'s name to {B_his} own. Nobody has "
     "rubbed it out. I think nobody will."),
    ("W", "", "THE GATE CHECK",
     "The guard at the FOB gate checked {A}'s arms and neck for bites, as the guard checks everybody, and {B} stood "
     "beside {A} the whole time with a hand on the dressing. The guard found only old scars. {B} had pulled {A} out "
     "of {site} and wasn't about to leave now. I vouched for both of them, for the record, and I'd do it again."),
    ("W", "", "ONE WORD INTO THE RADIO",
     "{A} couldn't talk, so {B} used the radio. \"Fourth floor, {site}, down, breathing.\" Then {B} said it again, "
     "because nobody had answered. {B} said it a third time as the stairwell door burst open and two medics came up "
     "three steps at a go, with the bag."),
    ("W", "", "THE DOGS FOUND THEM",
     "The handler's whistle brought the dogs out to {site2}, and the dogs brought the squad. {B} had dragged {A} "
     "into a ditch and they were lying there together when the dogs found them by smell. The first dog to arrive "
     "licked {A}'s face from chin to eyebrow. Best medicine we've got, honestly."),
    ("W", "", "THE LAMP AT THE WALL",
     "The medic opened {A} up on the table by the wall and it took forty minutes. {B} stood in the doorway for every "
     "one of them and held the lamp. {dn} of us had been down and the rest of the squad slept on the concourse that "
     "night. {B} stayed with the lamp. I brought {B} a cup of tea at two and it was cold when I came back."),
    ("W", "", "ISAAC CAME TO THE INFIRMARY",
     "Isaac came down to the infirmary in the middle of the night, which is rare for him. He stood at the foot of "
     "{A}'s cot for a while, then at the foot of {B}'s chair, and said the Wolves look after their own. He didn't "
     "smile when he said it. {B} nodded and went on holding {A}'s wrist. I was by the door with a bucket and I'd "
     "have given a week's ration to be somewhere else. It was the right thing for him to say, though. I think the "
     "whole room needed to hear it, and he knows that."),
    ("W", "", "THE TRUCK AT THE BRIDGE",
     "The truck sat at the bridge with the engine running, against standing orders. {B} slid {A} in the back and it "
     "left. {dn} of us were down at {site}. The driver never was asked."),

    # ---- S: Seraphites (22) ----
    ("S", "", "THE HAMMER AND THE WOLF",
     "The Wolf's blade was coming down on {A} at {site} and {B} stood over {A} with the hammer and took it on the "
     "haft. The haft split. {B} swung again with the head, a hand's width from {A}'s ear, and the Wolf went away. "
     "{A} says the sound it made was the Light. I'd say it was the hammer, but I wasn't there, and I'm not going to "
     "argue with someone who's just been spared."),
    ("S", "", "THREE WHISTLES CAME BACK",
     "{B} whistled the call for a carry from the broken wall at {site}, three notes rising, and whistles answered "
     "from three sides. {A} lay in the grass and listened to them closing in. By the time the bearers arrived {B} "
     "had no breath left and sat with {B_his} head between {B_his} knees. We have to teach the young ones that call. "
     "It saved {A}."),
    ("S", "", "UNDER THE ARROWS",
     "The archers on the roof shot over {B}'s head as {B} knelt at {site}, a hissing roof of arrows. {B} didn't look "
     "up. {B} cut the cord that tied {A}'s wrist and breathed into {A}'s mouth twice. The arrows lasted four "
     "minutes, which was the whole of the rescue. I'll say it plainly: I've never been so afraid for another person."),
    ("S", "", "THE PROPHET'S WORDS",
     "{B} said the Prophet's words over {A} on the floor of {site}, low, the way you'd say them to a child: that we "
     "do not leave the one who is hurt. It was not a prayer for the dead. {A} opened {A_his} eyes at the third line "
     "and said the fourth, and the two of them went on together. We are going to teach this to the children. It's "
     "the only part of the teaching I've seen work with my own eyes. It's the only part of the Prophet's teaching "
     "I've never been tempted to doubt. I've doubted the rest from time to time, in the winters, but not that one, "
     "and not after tonight. I'll ask the Elders if we might say it before every raid from now on."),
    ("S", "", "A PLANK FROM THE PULPIT",
     "We carried {A} out of {site} on a plank from the pulpit, with an Elder in front holding a lamp. {dn} of us "
     "were down. We called it a procession, and it was not for the dead."),
    ("S", "", "THE BOWSTRING",
     "{B} had no cord, so {B} used the string off {B_his} own bow, three turns round {A}'s thigh, tightened with an "
     "arrow shaft for a lever. A bowstring can bear the weight of a grown person. {A} didn't scream. At the hall the "
     "Elders had to cut the string off, and {B}'s bow was thrown away that night. I think {B} will want a new one "
     "before the season turns, and I mean to ask the carpenter. It's the third bowstring this month. We're short of "
     "gut, and the Elders know, and nobody wants to be the one who says we can't afford to be so generous. I'm going "
     "to say it. If the string saves a life, fine, but we'll need to make more."),
    ("S", "", "ISLAND HERBS FOR THE WOUND",
     "{B} keeps a twist of island herbs at the bottom of the satchel, dry and bitter. At {site} {B} chewed some to a "
     "paste and packed it into {A}'s wound with a thumb. They do nothing against the sickness, but for pain they "
     "work, and {A} wept with relief. I've asked {B} to show the younger ones how to prepare it. We're short of "
     "everything else, so we should at least have this."),
    ("S", "", "BETWEEN BREATHS",
     "{B} prayed all the way from {site} to the boats, in broken pieces, between breaths, with {A} across {B_his} "
     "back. \"Light, I am tired. Light, they are heavy. Light, they are mine.\" {A} has never asked what {B} meant by "
     "the second one. I've been wondering about it for two days, and I think I know."),
    ("S", "", "{A}'S OLD SCAR SPLIT",
     "The scar on {A}'s cheek split open again at {site}, along the old cut. {B} pressed a cloth to it and said "
     "quietly that the Prophet bled too. {A} didn't laugh, but {A} did lie still. The squad made a ring around the "
     "two of them while {B} stitched the cheek with fishing line. It's a neat job. {A} will have a good story, if "
     "{A_he} ever tell{A_s} it."),
    ("S", "", "WHISTLES IN THE DARK",
     "In the dark at {site2} {A} was too weak to call and let out a whistle no louder than a kettle. {B} heard it "
     "from the far end of the hall and answered, and the two of them whistled back and forth, a thin thread laid "
     "across the floor, and {B} followed it hand over hand. We were down {dn} times, and every one of us was found "
     "by a whistle. I've asked the Elders to let the children practise the calls, and they agreed. It's a small "
     "point, but I think the camp should keep the whistle calls in the proper order, not the way the youngest of us "
     "blow them. I'd like to hear them done right at the next gathering. The Elders said they'd see to it."),
    ("S", "", "THE WOLVES CAME THROUGH THE GAP",
     "The Wolves came through the gap at {site}, and {B} took {A} under the arms and went backwards up the slope, "
     "through brambles, into the rocks. The Wolves went by below, calling to one another in short words. {B} lay "
     "with a hand across {A}'s mouth until the voices were gone. I'd call that the best piece of work any of us did "
     "this week. Neither of them will brag, so I'm writing it here. We heard later that the Wolves camped in the "
     "ruins for two nights after. If we'd gone the other way we'd have walked straight into them. I've asked the "
     "Elders to say a prayer for the slope, and they said they'd say one for the brambles too, which I thought was "
     "nicely put."),
    ("S", "", "THE MACHETE",
     "{B} dropped the machete to carry {A} out of {site}, and the squad saw it lie there shining. The Elders don't "
     "allow a blade to be left behind. {B} went back for it in the grey of the morning, alone, and came home with a "
     "second one, a stranger's, which {B} won't explain. I've said nothing to the Elders. If they ask me I will "
     "answer, but they haven't."),
    ("S", "", "GREY LINEN FROM THE BOLT",
     "We'd brought the cloth for wrapping the dead, a bolt of grey linen the width of a door. At {site} {B} tore a "
     "length off it for {A}'s wound and tied it round three times. Nobody objected. The rest of the bolt went back "
     "into the bag. I thought that was the right use for it, and so did the Elders."),
    ("S", "", "A SPLINT OF BOW STAVE",
     "{B}'s broken bow made {A}'s splint at {site}, bound with its own string and tied in the knot of the faithful. "
     "{A} walked home on it with a stick. It was a good bow once."),
    ("S", "", "{B} WOULDN'T GET UP",
     "{B} knelt in the mud at {site2} and wouldn't get up. The squad went on without {B} at first, then turned "
     "around and came back. {A} was under {B}'s hands and the ground around them was a lake of red. They were lifted "
     "together, all four limbs at once, and carried as one. I saw it. I don't want to see it again, and I know I "
     "will."),
    ("S", "", "THE BOAT HOME",
     "We crossed by boat in the dark and the water was cold on the oars. {B} sat on the thwart with {A}'s head in "
     "{B_his} lap and a hand over the wound, and talked to {A} about nothing: a field, a goat, a bad cook. {dn} of "
     "us were down in that boat. The cook was on the shore with the lantern. I'll say it. I cried when I saw the "
     "lantern."),
    ("S", "", "THE ELDER COUNTED TWICE",
     "The Elder counted us at the water's edge, from the first boat to the last, with a finger tapping the air. {dn} "
     "of us were wounded and every one of us was alive. The Elder counted twice. At the second count {B} was seen to "
     "be holding {A} up by the belt, and a hand was laid on {B}'s head. I saw the Elder's lips move. I couldn't hear "
     "what was said and I think it was meant that way. The Elder said nothing to me afterwards, and I did not ask. "
     "We aren't to count the faithful twice, as a rule, and the Elder knows it better than I do. I took it as a sign "
     "that no one was sure, and no one wanted to be wrong."),
    ("S", "", "SALT ON {A}'S LIP",
     "{B} wet a finger in the sea at the landing and put salt on {A}'s lip, the way the old women of the island do "
     "for a child who's fainted. {A} spat. {B} did it again. That was the first time {A} laughed since {site}, and "
     "it was worth the second finger. We've all been told to remember it for the next one who faints."),
    ("S", "", "A PRAYER FOR THE STITCHES",
     "The island healer sewed {A} up by candle with a bone needle. {B} sat on the other side of the cot and said a "
     "prayer without a sound, just moving {B_his} lips. {A} watched those lips the whole time and never looked at "
     "the needle. I held the candle, so I saw all of it. Her Light was in that room."),
    ("S", "", "THE GATE OPENED FOR THEM",
     "At the gate {B} couldn't speak and {A} was the one being carried. It was {A} who whistled the call, thin as a "
     "thread. The gate opened before the note ended and every hand in the village was out."),
    ("S", "", "THE LAST INCH OF OIL",
     "There was a broken oil lamp at {site}, and in it a last inch of oil was still burning. {B} put {A} down beside "
     "it for the length of a prayer and cupped {B_his} hands round the flame, and for that moment there was nothing "
     "else in the room. Then {B} lifted {A} again, and the squad lifted with {B}. I don't have a better word for it "
     "than faith. I'd rather not try."),
    ("S", "", "WHISTLES FOR THE WOUNDED",
     "Before the boats left the shore the Elder had every whistle blown once, long, for each of the wounded. The "
     "notes ran out over the water. {B} blew {A}'s, because {A} had no breath for it. It was a poor sound, thin and "
     "cracked. {A} lay in the bottom of the boat with eyes shut and said it was the best {A_he} had ever heard. I "
     "believe that."),
]

POOLS["raid.big"] = [
    # ---- any faction (27) ----
    ("*", "", "THE SECOND COUNT",
     "At the gate {A} and {B} counted what was in the bags, then counted what had been left behind. The second count "
     "took longer. {k} in all. Nobody wanted to be the one to tell the cook the number, so it went up on the slate "
     "and was left on the table. I'm told the cook read it and just sat down. Gotta feed everybody tomorrow anyway."),
    ("*", "", "BEHIND THE BACK WALL",
     "{A} made it as far as the back wall of {site} before the sickness took {A_him}, and {B} stood with a back "
     "turned and a hand on a shoulder. By every measure we have it was a good raid. {A} wiped {A_his} mouth on a "
     "sleeve and said, \"That is not a thing to get used to.\" Nobody argued, and nobody laughed."),
    ("*", "", "GOING THROUGH THE POCKETS",
     "{B} went through the pockets of the dead at {site} afterwards, which is how it's done. A tin, a lighter, one "
     "shoe with a good sole. {A} held the sack and looked the other way. There was a folded piece of paper in one "
     "coat. {B} read it and put it back, and neither of them has said what it was. I didn't push. If it matters, "
     "it'll come out."),
    ("*", "", "{A} WASHED FOR AN HOUR",
     "{A} scrubbed {A_his} hands at the trough for an hour tonight. {B} brought hot water twice. {k} is not a number "
     "hands forget. {A} sat on the step and worked the cloth between every finger, and {B} sat next to {A_him} and "
     "held the lamp. I should have gone over and sat with them. I stayed in the doorway instead. The cook keeps "
     "saying to leave {A} be, and the medic says to take {A_him} to bed, and I don't know which of them is right. "
     "I've put an extra blanket on {A}'s bunk and said nothing. Tomorrow I'll find out if {A} used it."),
    ("*", "win", "THEY CALLED IT A GOOD DAY",
     "They called it a good day at the gate. {A} nodded, said nothing and went off to wash. {B} stayed to untie the "
     "packs. I wasn't at {site2}, but I heard it from the others: the floor was so thick with dead that you could "
     "walk across the room without touching ground. Somebody put a bowl of soup in {A}'s hands. {A} is still holding "
     "it. It's gone cold."),
    ("*", "loss", "WON AND LOST",
     "We killed {k} at {map} and still lost the day. {A} walked at the back, dragging a leg. {B} walked at the "
     "front, with an empty sack. Behind us the dead went on filling the street as if nothing had been taken. I hate "
     "that. I hate that the street doesn't even notice. We need to think about whether it was worth it, before we go "
     "again."),
    ("*", "", "THE GOOD BOOTS",
     "The bodies at {site} lay in a heap by the door, and the heap was wearing good boots. {A} stripped three pairs "
     "and tied them together by the laces. {B} would not touch the boots and said so. It's nothing against {A}. It's "
     "just a thing {B} can't do. We needed boots, and we got boots, and I don't want anybody calling anybody soft "
     "over this."),
    ("*", "", "WALKING BACK FROM THE MAP",
     "We came back from {map} slowly, because the legs would not do more. {A} carried a bag that was still warm. {B} "
     "carried nothing and walked on the outside of the road, watching the verge. At the gate neither would hand over "
     "the bags until they'd washed. I let them. It cost us ten minutes and it'll be forgotten by morning."),
    ("*", "", "THE SOUND OF A SINK EMPTYING",
     "There's a quiet after a day like that. {B} says it sounds like a sink emptying. {A} had killed more than "
     "anyone and sat apart, picking dried blood out of {A_his} cuffs. The children were kept inside. The dogs lay "
     "down in the yard and didn't bark until dawn. It's an odd thing to watch a camp stand down. Nobody cheers, "
     "nobody cries. We all go and sit with something. {A} can have double rations tomorrow, and nobody had better "
     "call that a prize."),
    ("*", "", "THE LAST ONE AT THE SITE",
     "The last of them at {site} was a Stalker no older than {A}, once, and {A} stood in front of it for a long "
     "minute before the blow. {B} waited. Afterwards {A} said it had looked at {A_him} the way a person does. {B} "
     "had no answer to that and did not try. I don't either. Next time, I want {A} on the far wall."),
    ("*", "win", "THE BEST HAUL OF THE SEASON",
     "The haul from {map} is the best of the season: a cart of tinned fish and two spools of copper wire. The camp "
     "cheered, and {A} and {B} did not. They stood by the cart and unloaded it one tin at a time without once "
     "meeting each other's eyes, then went off in different directions. I don't know what happened out there and "
     "they haven't said. I'll find out. I won't push tonight. But I've put the copper in the stores and I have put "
     "the fish in the kitchen, and I don't want anyone telling me it was a happy day."),
    ("*", "", "FOUR NIGHTS",
     "For four nights after {site}, {A} woke up shouting, and every time {B} was awake already. {k} is a long list "
     "to be read through in the dark. By the fifth night the list was shorter, and by the second week {A} was "
     "sleeping through. {B} kept the lamp trimmed all the same, every night, and has not said a word to anyone about "
     "it. I only know because I get up to check the stove. If anyone ever asks me what a friend is, I'll say: a "
     "lamp, trimmed, at four in the morning, and no speeches."),
    ("*", "", "A KNOT FOR EVERY ONE",
     "{B} ties a knot in a rope for every body. By the end of {map} it was too long to coil, so {A} and {B} carried "
     "it to the gate between them. We burned it behind the kitchen tonight."),
    ("*", "loss", "WE LOST THE PACKS",
     "We took the street at {site} and lost the packs getting out of it. Bad bargain however you count. {A} bled "
     "through two shirts. {B} held the corner with a chair leg. {k} of them are down, and the camp is still hungry."),
    ("*", "", "{B} SHARPENED THE BLADE",
     "The blade was so notched by the end of the day that {A} threw it away. {B} went and fetched it back and sat up "
     "all night sharpening it with a whetstone, not saying a word. Something that's done that much work should get a "
     "rest and a dry cloth, {B} said at last. I think {B} wasn't really talking about the blade."),
    ("*", "", "SICK BEHIND THE VAN",
     "Somebody was being sick behind the van at {site2}, and the whole squad pretended not to hear. It was {B}. It "
     "was {B}'s first day on the wall at {map}. {A} stood by with a canteen and a rag as though it was an ordinary "
     "job. Good for {A}. The rest of us looked at our boots. I'm told we all did the same on our first one."),
    ("*", "win", "WE ALL SLEPT TOO WELL",
     "Everybody slept like the dead after {map}. We dropped on the first bed we saw and woke at noon, and that's the "
     "part bothering me. {A} said it scared {A_him} how well {A_he} slept. {B} said it could have gone a lot worse, "
     "and I think {B_he} meant it, but it didn't cheer {B_him} up either. You'd think a day like that would cost us "
     "some sleep. It didn't."),
    ("*", "", "GLASS IN THE PALMS",
     "In the lamplight {B} picked the glass out of {A}'s palms with the tip of a needle, one sliver at a time, and "
     "set each one in a saucer. It took an hour. {A} counted the slivers out loud and got to forty before {B} told "
     "{A_him} to stop counting. I held the lamp. My hand shook the whole time, and neither of them said a word about "
     "it, which I appreciated. {B} found three more after {A} had gone to sleep, and put them in the saucer, and "
     "didn't tell anyone. I saw. So now you know."),
    ("*", "", "NO ONE LEFT TO ASK",
     "Nobody left at {site} to ask whether we should go on. {A} said it looked like a field after the scythe. {B} "
     "said that was a hell of a way to put it. {A} said {A_he} knew."),
    ("*", "", "SUPPER ON THE FLOOR",
     "We ate on the floor of the hall because the benches were being used for the wounded. The soup was thin. {A} "
     "fed {B} a spoonful at a time, because {B_his} hands wouldn't hold the spoon, and {B} let {A} do it, which is "
     "how I knew how bad it was. {k} of the dead were lying out on the road behind us. The soup was hot. I had two "
     "bowls. It's not something I'm proud of, but I was hungry, and I think that's allowed, and I'd say so to anyone "
     "who asks me tomorrow morning."),
    ("*", "loss", "WINNING AND LOSING",
     "We left {map} at a run, trading bodies for yards. {B} covered the retreat from the top of the stair and {A} "
     "carried the wounded down it. The dead we left on the stairs numbered {k}. The living we left in {map} were "
     "none. And still the day was a defeat, I think, because we had to leave. It's strange to say we killed all of "
     "them and lost. It is true."),
    ("*", "", "THE LIST IN THE COAT",
     "{B} went through the dead at {site} and found a shopping list in one coat pocket. Eggs, thread, matches, a "
     "toy. {A} read it over {B}'s shoulder. They put it back and buttoned the pocket, then went on working like "
     "nothing happened. They've both been quiet since. I keep thinking about the toy, and I wish I didn't."),
    ("*", "", "LAST BOTTLE, HEEL OF BREAD",
     "The squad finished the day on one bottle of clean water and a heel of bread. {A} cut it in nine. {B} ate "
     "{B_his} share standing at the window of {site}, looking out at a street the colour of rust that didn't move. "
     "{k} had come down it and none would again. Nine pieces, all the same size, and not one of us said thank you."),
    ("*", "", "TWO PEOPLE AND A CART",
     "The cook handed {A} a scrubbing brush and a pail without a word, and {A} knelt on the stones by the gate and "
     "started on the cart. {B} knelt on the other side. They did the wheels, the boards, the tailgate, and when they "
     "were done they started in on the pail. Nobody has told them to stop and nobody will. I'd like it noted that "
     "the cart has never been cleaner."),
    ("*", "", "{A} AND {B} AFTER THE RAID",
     "{A} went to the well alone this morning and stayed there a long while. {B} watched from the window and didn't "
     "go out, and I think that was the right call. An hour later {A} came back with a full bucket in each hand and "
     "put one down at {B}'s door without a word. That's the whole conversation they've had since the raid. I'll take "
     "it."),
    ("*", "win", "A BOWL OF DRIED APPLE",
     "Nobody gives medals. But {B} left a bowl of the good dried apple on {A}'s step with a note in square "
     "handwriting: for {map}. {A} ate it very slowly and kept the note in a jacket pocket. Don't tell {A} I saw."),

    # ---- W (9) ----
    ("W", "", "SIGNING OUT THE SPENT BRASS",
     "The armourer met the squad at the FOB door, took the rifles and counted the spent brass out onto the table. It "
     "came to more than {k} bodies' worth. {A} signed the book, {B} signed under {A_him}, and that was that. Isaac "
     "read the page this morning and turned it over without saying anything. That's how we handle it here: you sign, "
     "he reads, nobody makes a speech. For the record, I count thirteen rifles on the rack and eleven men and women "
     "on the roster, and the armourer swears that's right. I'd like somebody else to count it again tomorrow. Brass "
     "is brass, but it's also the one thing nobody here has ever lied about."),
    ("W", "", "THE SCARS' POCKETS",
     "For people who say they own nothing, the Scars carry a lot. Whistles, knives, a comb, a wooden bird. {A} laid "
     "it all out on a tarp at {site} and {B} wrote the inventory. Somebody took the comb. Somebody else took the "
     "bird. The rest went to stores, and I signed for it. It feels wrong either way and I don't like that I got used "
     "to it."),
    ("W", "win", "THE RADIO SAID WE WON",
     "The radio at the FOB announced the result in a crisp voice and the whole stadium cheered. {A} sat on the "
     "concourse steps with {A_his} helmet between {A_his} boots. {B} sat down next to {A_him}. Neither of them "
     "joined in and nobody asked them to. Good. I couldn't have cheered either, and I wasn't even out there."),
    ("W", "", "SPENT SHELLS",
     "For a week {B} has been finding spent shells in the pockets of {B_his} coat, and for a week turning them out "
     "on the shelf. They make a small bright heap. {A} counted them one night and the count was low, and the next "
     "morning {B} had put a few more on the shelf from somewhere. Nobody said a thing. I think that's the kind of "
     "thing the camp does when somebody can't stop counting. I haven't got round to asking where {B} gets the extra "
     "ones, and I don't think I will. The heap is getting bigger."),
    ("W", "loss", "BACK OUT UNDER FIRE",
     "We pulled out of {map} behind the dogs with Scars screaming from three rooftops. {k} of them were dead and the "
     "rest weren't noticeably fewer. {A} ran with a dog's lead round {A_his} wrist. {B} came last, firing from the "
     "hip, and then the lead went slack on the road. I'm not going into that. The dog's name was on the slate before "
     "we reached the gate."),
    ("W", "", "THE VEST IN THE BUCKET",
     "{A} washed the vest in a bucket in the yard behind the FOB, with a brush. The water went from red to pink to "
     "clear and the cloth stayed the same colour, a dark patch that won't lift. {B} carried the bucket out for {A} "
     "to empty at the drain, three times, and never once suggested a new vest. I did suggest it, later, to the QM. "
     "The QM laughed. There are no new vests, there's this vest, and it will be worn again on the next raid. {A} "
     "says that's fine."),
    ("W", "", "THE SCAR WHO TALKED",
     "One of the Scars at {site} was still breathing when {B} knelt, and said something short and soft in the old "
     "tongue of the island. {A} asked what it meant. {B} said {B_he} did not know. We left the Scar with a canteen, "
     "and when we passed back the canteen hadn't been touched. I keep wondering what the words were. {B} doesn't "
     "want to talk about it."),
    ("W", "", "A DEBRIEF THAT RAN LATE",
     "Debrief ran past midnight in the briefing hall. {A} gave the account of {site} in a flat voice, {k} in it, the "
     "numbers all straight, until {A} stopped in the middle of a sentence and stared at the table. Nobody moved. {B} "
     "finished the sentence, the same way, almost word for word, and the sergeant let it stand. I was at the back of "
     "the hall. I'd say that's what a squad is. You don't get to stop in the middle, because somebody else has the "
     "end of your sentence already, and I wrote it down so it would be in the book."),
    ("W", "", "{A}'S BELT OF BEADS",
     "{A} came home from {map} with a belt of carved beads taken off dead Scars. {B} said bad luck. {A} said proof. "
     "A month on, the belt's in a drawer and {A} never wears it."),

    # ---- S (9) ----
    ("S", "", "THE ELDERS HEARD IT IN SILENCE",
     "{A} and {B} gave their account of {map} to the Elders in the long room tonight. Nobody interrupted. {k} of the "
     "Wolves fell to us, and the eldest heard that number and just stood up, touched each of them on the brow with a "
     "dry thumb, and left. I'd have taken a scolding over that blessing. It was cold. I can't tell whether the "
     "Elders are grieved or only tired, and I'm not going to ask. I wanted to say something to {B} afterwards and "
     "couldn't find a word that wasn't useless, so I handed {B} bread instead. {A} has said nothing at all. If the "
     "Elders are done with the two of them I'd like to know, because the camp is watching how they take it."),
    ("S", "", "WOLF PROPERTY",
     "The Wolves carry odd things. A box with the back off and wires hanging out, a card sealed in clear plastic, a "
     "tin of coffee. At {site} {B} laid them out on the grass and {A} said the prayers over each. We kept nothing "
     "that sang, glowed or spoke. Those went into the sea, one after another, at dusk. The coffee was kept, and the "
     "Elders can bring it up if they wish."),
    ("S", "win", "A LOUD DAY OF PRAISE",
     "The village sang for {A} and {B} from the steps of the hall, and the song went on well into the dark. {A} "
     "stood at the front with a bowed head and a hand on the scar of {A_his} cheek. {B} stood to one side. Neither "
     "of them sang the last verse. I noticed. I think the Elders noticed too. Nobody has said anything yet."),
    ("S", "", "WASHING IN THE SEA",
     "At the shore next morning {A} washed {A_his} sleeves in the sea, and {B} washed the hammer. The tide came in "
     "round {A}'s knees and carried away a thin brown thread. Neither of them said anything about {k}, or about the "
     "Wolves, or what the Prophet would have said about any of it. I stood on the shingle and watched. It would have "
     "been easy to say something kind and stupid. I didn't. They'll find their words in their own time, and when "
     "they do, I hope I'm somebody they want to tell."),
    ("S", "loss", "FALLING BACK TO THE BOATS",
     "We retreated from {map} to the boats with the Wolves on our heels along the shore road. {k} of them lay dead "
     "in the ruins behind us. {B} kept the whistle going the entire way. {A} carried the one who couldn't walk, and "
     "at the waterline {A} turned round, counted heads, and wept. I'd like to say I didn't, but I did too. Her Light "
     "kept us, though I'll admit I doubted it halfway down the road. Four of ours are still unaccounted for and the "
     "boats can't go back out before light. I've told the Elders we need the lamps lit on the shore all night. They "
     "agreed, which surprised me, and I took the first watch."),
    ("S", "", "A LESSON, NOT A KINDNESS",
     "\"The Light does not ask us to enjoy it,\" the Elder told {A}, who hadn't spoken in a day, and put an apple in "
     "{A}'s open hand. {B} saw it from the door. A lesson, not a kindness."),
    ("S", "", "A LINE FOR EACH",
     "In the hall {B} cut a line in the beam for each of the dead, as the faithful do. At {k} the knife went blunt, "
     "and {A} took it from {B} and sharpened it on the step without being asked, and then the cutting went on in the "
     "lamplight, line after line, until the beam was a white ladder. Nobody sang. The Elders stood at the back. Her "
     "Light is on all of them, ours and theirs, and may it be gentle on {A} and {B} too, because they did the "
     "cutting and they will see that beam every day from now on."),
    ("S", "", "THE ONE WHO COULD NOT PRAY",
     "That night {A} knelt with the rest and could not find the words, and stayed on {A_his} knees long after the "
     "others got up. {B} knelt next to {A_him} and said the words in a murmur, a few at a time, like handing over "
     "water. By the third line {A} had them. If it comes to me one night, I hope someone is there to murmur."),
    ("S", "", "A LETTER IN A POUCH",
     "We stripped the Wolves of what they had at {site}: a knife, a ring, a letter in a pouch. {A} read the letter "
     "once by torchlight and then burned it. {B} watched it burn. \"That was somebody's,\" {B} said, quietly, and {A} "
     "said {A_he} knew. I'm no judge of who's right. I'd have burned it too, but I'd have read it twice first. It's "
     "a bad habit, wanting to know who the enemy was writing to. The ring is in the offering bowl, and the knife is "
     "with the cook. Nobody has said a word."),

    ("*", "", "DIGGING THE LONG TRENCH",
     "We dug until dark at {map}, a long trench behind {site2}. The dead of {k} can't be left lying there with the "
     "spores, so there was no arguing about it. {A} dug and {B} filled in. Nobody sang, nobody joked. We took the "
     "spades back to the shed with the clay still caked on them and I told them to leave it. Cleaning them can wait "
     "for the first frost."),
]
