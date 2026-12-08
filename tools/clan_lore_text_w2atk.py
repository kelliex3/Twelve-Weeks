"""Wave-2 clan lore text: the camp attacked (atk.fall) and the spores in the lungs (turned.end)."""
POOLS = {}

POOLS["atk.fall"] = [
    # ---- "*" with {enemy} (15) ----
    ("*", "sib", "THE STOREHOUSE FIRE",
     "{A} died in the storehouse fire tonight, dragging sacks of food out of the flames after the {enemy} threw "
     "burning rags onto the roof. Eleven sacks of flour and beans were already out in the yard when {B} grabbed "
     "{A}'s arm and shouted that it was enough. {A} pulled free and went back in for the dried meat, because that "
     "meat was most of what we had for the next two weeks. The roof came down while {A} was inside. {B} worked in "
     "the bucket line until the fire was out and then went in through the ashes alone to find {A}. We saved eleven "
     "sacks out of thirty. The raids this month were supposed to fill that storehouse twice over, and they didn't, "
     "so every sack in it was worth more than it should ever have been."),
    ("*", "sib", "A LADDER FULL OF SANDBAGS",
     "{A} was killed at the weak stretch of the wall tonight, passing sandbags up a ladder while {B} held it steady "
     "from below. The {enemy} found that stretch first. {B} felt the ladder jerk once and {A}'s boot slide down over "
     "{B_his} shoulder, and then {A} was on the ground beside {B_him}. We knew that stretch was weak for weeks, and "
     "we were fixing it in the middle of an attack because we hadn't fixed it before."),
    ("*", "par", "THE LAST SACKS OF WHEAT",
     "{A} was killed in the yard tonight, lying across the grain cart to protect the last sacks of wheat while the "
     "{enemy} tried to drag the cart out through the gate. That cart held everything our last raids brought home, "
     "and {A} would not let go of it. {B} ran in with a shovel and found {A} still spread across the sacks, stabbed "
     "many times. Before letting anyone move {A}, {B} lifted the sacks out one at a time and carried them to the "
     "storehouse, because {B} said that was what {A} would have wanted. We have the grain. I don't think it was a "
     "fair trade."),
    ("*", "par", "THE GAP BY THE TOOL SHED",
     "{A} was killed tonight in the gap between the fence and the tool shed, the gap {A} had been asking us to close "
     "for three weeks. The {enemy} came straight to it, as if they had known all along that it was there. {A} stood "
     "in it with a pitchfork until the rest of us got there, and by then {A} had been cut four times. This morning "
     "{B} closed that gap with {A}'s own hammer and the boards {A} had cut for it weeks ago and stacked by the shed. "
     "Every time {A} asked, I said next week, because there was always a raid to plan first."),
    ("*", "par", "THE STEW POT",
     "{A} was killed at the cooking fire tonight, ladling out supper, when the {enemy} came over the wall behind the "
     "kitchen. As always, {A} was helping {cook} serve and giving the children their bowls first. {B} was in the "
     "line, saw the arrow hit, and saw the pot go over into the fire. Nobody ate tonight, because the stew was in "
     "the ashes and there was nothing else cooked, and {B} sat by the fire scrubbing the burnt pot until long after "
     "midnight. That stew used the last of the beans we brought home this week. There is nothing to cook tomorrow "
     "until we go out again."),
    ("*", "chi Anokid", "THE ROOF OF THE LONG SHED",
     "{A} died when the roof of the long shed came down tonight, while {A} was up on it knocking burning thatch off "
     "the ridge. The {enemy} had thrown fire onto it, and the shed holds every tool we own. {B} stood below with a "
     "bucket, shouting at {A} to come down. {A} looked down once and held up a hand, the way you do to say one more "
     "minute, and then the ridge gave way and took {A} down into the fire. We pulled {A} out, but too late. All day "
     "{B} has counted the steps from the bucket to the shed door, fifty-one of them, and asked me each time whether "
     "running would have changed anything. I tell {B_him} no, and I am not sure."),
    ("*", "chi Akid", "SIX THROUGH THE CELLAR HATCH",
     "{A} died on the cellar steps last night, after getting six smaller children out of the root cellar when the "
     "house above it caught fire. Through the whole attack {A} had kept them quiet down there, the way we teach. "
     "When the {enemy} set the house alight and the smoke came down the steps, {A} pushed the little ones out "
     "through the garden hatch, one at a time, and went last. {B} found {A} on the top step with the smoke still "
     "coming out of the hatch. All six are alive. {B} made each of them eat a full bowl at supper before sitting "
     "down, and then went behind the woodpile and was sick. I'm writing it down here so nobody in this camp forgets "
     "who got those six children out."),
    ("*", "chi", "{A} WENT INTO THE GATE",
     "{A} was killed in the main gate this afternoon, holding it open for the last people running in from the fields "
     "while the {enemy} came up the road behind them. {B} had told {A} again and again to stay away from the gate "
     "when the bell rings, because that is where the fighting always starts. {A} went anyway, because two of the "
     "people still out there were children {A} had grown up with. All six of them got in. {A} was dragging the gate "
     "shut behind them when one of the {enemy} drove a long blade through the gap, just under {A_his} collarbone. "
     "{B} carried {A} to the infirmary, and {medic} worked for an hour, but the blade had cut the big artery there. "
     "Afterwards {B} sat on the floor beside the table saying that {A} never listened, over and over, until it was "
     "only a whisper. I rang that bell late, because I wanted to be sure it was the {enemy} and not one of our own "
     "patrols."),
    ("*", "love", "THE HOE AT THE GARDEN FENCE",
     "{A} was killed in the far garden beds this afternoon, because {A} stayed behind so that {B} could reach the "
     "wall. The two of them were hoeing the bean rows when the {enemy} came out of the tree line. {A} shouted at {B} "
     "to run, threw the hoe at the nearest one, and then ran the other way along the fence, shouting, so they would "
     "follow {A_him} and not {B}. Most of them did. {B} reached the gate. We found {A} between two bean rows when we "
     "went out with the burial party, and before {B} would let anyone dig, {B_he} picked up the hoe and finished the "
     "row {A} had been working on. We put those beds out there because the soil is better, and I'm the one who chose "
     "the spot."),
    ("*", "love", "THE LANTERN ON THE LADDER",
     "{A} was killed on the watch ladder tonight, carrying the lantern and some supper up to {B} for the night "
     "shift. The {enemy} came over the wall right beside the ladder just as the watch was changing, and the lantern "
     "made {A} the only thing on that wall they could see. {B} was at the top and could not get down past {A} in "
     "time. Afterwards {B} found a piece of dried apple wrapped in a rag in {A}'s pocket, half of {A}'s own ration, "
     "kept back for {B}. {B_He} sat at the foot of the ladder and ate it slowly, because {A} had gone hungry to save "
     "it. I'm the one who told everybody to carry a light up the ladders at night, so nobody would break a leg in "
     "the dark."),
    ("*", "love", "SIX STEPS",
     "{A} was killed at the barricade tonight, six steps away from {B}, when the {enemy} forced their way between "
     "them. The two of them had held it side by side for an hour, until a rush pushed a wedge into the middle and "
     "drove {B} back toward the huts. {B} fought back across those six steps with a hatchet and got there too late: "
     "{A} was lying in the straw behind the barricade with a stab wound under the arm. The cut along {B_his} scalp "
     "from that fight took nine stitches, and {B} would not sit still for them until {A} had been carried in. I had "
     "put only the two of them on that barricade so everyone else could guard the stores, and tomorrow night there "
     "will be four."),
    ("*", "fri", "THE WASH-HOUSE DOOR",
     "{A} died with {A_his} back against the wash-house door this afternoon, holding it shut with {B} inside. The "
     "two of them were hanging sheets behind the wash-house when the {enemy} came through the back fence, and there "
     "was only time for one of them to get inside. {A} pushed {B} in, pulled the door shut and leaned against it. "
     "{B} felt the door shake against {B_his} hands, again and again, and then stop. When we got there, {A} was "
     "sitting against the door with more stab wounds than {medic} would count out loud. {B} is alive and has not let "
     "go of my sleeve all evening. I had moved the washing lines out behind the wash-house to keep them out of the "
     "way, which put them right against the weakest part of the fence."),
    ("*", "fri", "THREE SHEDS SAVED",
     "{A} was killed in the yard tonight while putting out the fires the {enemy} started along the storage sheds. "
     "The two of them worked as a pair, {B} with the ladle and {A} with the bucket, because the big water barrel was "
     "the only one the fire had not reached, and between them they saved three sheds. At the fourth shed {A} laughed "
     "and told {B} that {B} had missed a spot, and turned round straight into one of the {enemy} coming out of the "
     "smoke with a hatchet. It caught {A} in the side of the head, and {A} was dead before {B} could reach {A_him}. "
     "{B} was still holding the ladle when we found them, and {medic} had to open {B_his} fingers one by one to take "
     "it. We saved two weeks of food in those sheds, and the only reason we needed them so badly is that our raids "
     "have been coming home light."),
    ("*", "fri", "THE POND PATH",
     "{A} was killed on the bank of the pond last night, where {A} had gone fishing at dusk, because the {enemy} "
     "came in by the pond path that nobody watches. At first light {B} walked that path for the head count, because "
     "{A} had not come in. The line was still in the water with the cork bobbing, and {A} was lying on the bank "
     "beside the rod. Nobody watches the pond path because I decided we didn't have the people for it. Tonight two "
     "of us are out there, and I'm one of them."),
    # ---- "*" infected horde, no {enemy} (15) ----
    ("*", "sib", "RUNNERS OVER THE WALL",
     "{A} died on the bunkhouse steps last night, holding the doorway with a cleaver while a dozen Runners came over "
     "the wall. {B} stood behind {A} with a pipe. The Runners pulled {A} down the steps, and {B} beat them off and "
     "dragged {A} back through the door, but {A}'s head had hit the step and {A} never woke. Everyone inside that "
     "door is alive because the two of them held it. {B} needs to hear that more than once, so I'll say it again "
     "tomorrow."),
    ("*", "sib", "THE BELL WOKE ALL OF US",
     "{A} died in the bell tower tonight, after ringing the alarm bell long enough to wake the whole camp. A pack of "
     "Runners came out of the trees just after midnight, and {A} was the only one awake to see them. The bell woke "
     "every one of us, but it also brought the infected straight to the tower, and {B} watched from a hut doorway as "
     "they poured across the yard toward the noise. Then the ringing stopped. {B} tried to run to the tower and "
     "three of us held {B} down in the doorway until the infected moved off. At every fire tonight people are "
     "arguing about whether {A} should have run instead. The camp was asleep, and I was asleep, and I'm alive "
     "because {A} didn't run."),
    ("*", "sib", "THE PLANK BRIDGE",
     "{A} was killed on the plank bridge over the outer ditch tonight, trying to pull it up before the infected "
     "reached it. That ditch has kept them off the fence for months, but the shooting at the gate drew so many "
     "tonight that the first ones fell in and the ones behind walked across them. {A} was out on the planks with a "
     "crowbar, prying the bridge loose, while {B} held the rope at the near end. The Runners reached the far end "
     "first. {B} felt the rope go slack and pulled back only planks. We burned {A} at dawn with the others who were "
     "bitten. By noon {B} was down in the ditch with a shovel, digging it deeper, and has not stopped to eat. That "
     "ditch was my idea, so tomorrow I'm digging beside {B}."),
    ("*", "par", "THE LAMP IN THE HALL WINDOW",
     "{A} died in the meeting hall tonight, holding a lamp up in the window so the herders out in the dark could "
     "find their way back inside the wall. The horn sounded at nightfall with four herders still out past the "
     "fields. {A} lit the lamp and held it up where it could be seen from the far side of the fields, and the "
     "herders came in by it. So did the Runners, who saw the light first. {B} looked back from the barn door and saw "
     "{A} standing in the window with the lamp held up, steady, until the Runners reached the hall. When we bury "
     "{A}, I want those four herders standing at the front, and I'm going to tell everyone why they are there."),
    ("*", "par", "BENCHES ACROSS THE MESS DOOR",
     "{A} died in the mess hall doorway tonight, holding it with the benches so that {B} could get the children out "
     "through the kitchen. Our shooting at the north fence earlier in the evening, at shapes we took for the "
     "{enemy}, had drawn infected from the whole valley, and when they broke through, the children were in the mess "
     "hall eating. {A} dragged three benches across the doorway and stood behind them with a pipe. {B} was at the "
     "far end with the youngest ones, and {A} shouted at {B} to take them out the back and not look round. That is "
     "exactly what {B} did, and every child went out the kitchen door and across to the storehouse. Behind them the "
     "Runners came over the benches, and then a Clicker, and when we cleared the hall {A} was dead behind the "
     "benches, torn open at the neck. I counted the children in the storehouse twice. It was my order to open fire "
     "on the fence at dusk, and that noise is what brought them."),
    ("*", "par", "THE CLICKER IN THE STABLE",
     "{A} died in the stable tonight after killing a Clicker that had got in among the horses. The noise of the "
     "fighting at the gate had drawn infected down from the old houses on the hill, and one of them got past the "
     "fence while everyone was at the gate. {A} heard the horses screaming and went in with a hatchet, because we "
     "only have three horses and every supply run depends on them. The Clicker died under the hatchet, but not "
     "before it had torn the side of {A_his} neck open. {B} got there with a lamp and pressed both hands on the "
     "wound, and {A} kept pushing {B_his} hands away from the bite. It was over in a few minutes, there in the "
     "straw. Afterwards {B} would not leave the stable until the horses had been led out and calmed, because {A} "
     "would have wanted that done first. I should have put a guard on the stable as soon as the shooting started, "
     "and I didn't think of it."),
    ("*", "chi Anokid", "THE SLATES GAVE WAY",
     "{A} died at the foot of the storehouse tonight, after the roof slates gave way. The infected were already on "
     "the wall, and the bell on the storehouse roof is the only one the whole camp can hear, so {A} climbed up to "
     "ring it. A slate slid and took the whole row with it, and {A} fell two floors into the yard. {B} reached the "
     "storehouse a moment before the Runners did and fought them off with a shovel, but {A} was already dead. Those "
     "slates had been loose for a week, and tomorrow I'm going up to fix them myself, a week too late."),
    ("*", "chi", "A CART AGAINST THE SHED DOOR",
     "{A} died in the yard last night, drawing the Clickers away from the tool shed where {B} was hiding with a "
     "broken ankle. {B} broke the ankle jumping down from the wall when the horde came through the fence. {A} "
     "dragged {B} into the shed, pushed the water cart against the door, and then ran toward the old barn banging a "
     "pot, because Clickers follow sound and {A} wanted them following {A_him}. They did. {B} sat in the dark among "
     "the tools until dawn, listening to the banging get farther away and then stop. Tomorrow four of us will carry "
     "{B} to the grave on a door, because {B} cannot walk on that ankle and will not stay behind."),
    ("*", "chi", "BEANS AND A PITCHFORK",
     "{A} died in the garden this afternoon, when three Runners got through the garden gate before anyone could shut "
     "it. Instead of running, {A} shouted for the watch from the bean rows, and that shout brought the watch in time "
     "to stop them reaching the huts. {B} got there first with a pitchfork and killed all three, and then found "
     "{B_his} {A_rel} between the rows. That gate was on my list to fix today."),
    ("*", "chi", "THE SHAKING LADDER",
     "{A} was killed on the east wall tonight, pushing the {enemy}'s ladders away from it with a long pole. {B} "
     "stood at the foot of our own ladder, shouting at {A} to come down. {A} looked down at {B} once, and in that "
     "moment the {enemy} on the next ladder reached the top. {B} believes {A} looked down because of the shouting. I "
     "have no way to tell {B} that is not true."),
    ("*", "love", "UNDER THE CISTERN LID",
     "{A} was killed on the cistern lid tonight, after pushing {B} down into the half-empty cistern and dragging the "
     "lid shut. The infected came over the east wall, and the two of them fought the first Runners back to back on "
     "top of that lid. When the Clickers came in behind the Runners, {A} knew they could not hold. {B} heard "
     "everything through the lid until morning. I'm grateful {B} is alive, and I feel sick every time I think about "
     "how."),
    ("*", "love", "FIRE IN THE LONG HOUSE",
     "{A} died in the long house fire last night, going from bunk to bunk waking the sleepers while the roof burned. "
     "When the Runners came over the fence, {B} lit the alarm fire in the iron basket by the gate, the way all of us "
     "are taught. The Runners ran at the light, knocked the basket over against the long house wall, and the dry "
     "boards caught. {A} went inside and got eleven people out, one door at a time, and was still inside when the "
     "roof came down. {B} tried to go in after {A}, and it took three of us to hold {B_him} down in the yard. All "
     "day {B} has been saying it was {B_his} fire. It was not {B_his} fault, and I will keep saying that until {B} "
     "can hear it, but I'm the one who put that fire basket next to a wooden wall."),
    ("*", "love", "THE FOOT OF THE LOFT LADDER",
     "{A} died in the barn last night at the foot of the hayloft ladder, holding off the horde with a pitchfork so "
     "they would not climb to the five children hidden in the loft. The horde was gone before sunrise. {B} walked "
     "the yard turning bodies over, looking for {A}'s jacket, and found {A} at the bottom of that ladder, still "
     "holding the pitchfork. The children came down one by one past the two of them. I took {B} back to {B_his} hut, "
     "and when {B} asked me to leave, I sat outside the door all night instead."),
    ("*", "fri", "THE RACE ALONG THE ROOF",
     "{A} was killed on the barn roof tonight, racing {B} along the ridge to reach the alarm bell when the Runners "
     "came over the fence. The two of them have raced along that ridge for years, and {A} won, as always, and rang "
     "the bell, and the whole camp woke. A Runner came up the end ladder before {A} could turn round. {B} keeps "
     "saying {B_he} should have run faster, and I'm letting {B_him} say it, because arguing only makes {B} say it "
     "louder."),
    ("*", "fri", "THE POT LID AND THE LADLE",
     "{A} died in the far corner of the yard tonight, banging a pot lid with a ladle to pull the Clickers away from "
     "the children's hut. The infected came through the gap in the back fence that we have been meaning to close for "
     "a week. Clickers hunt by sound, so when {A} started banging, every one of them turned and went toward the "
     "noise. That gave {B} the time to get nine children out of the hut and up into the storehouse loft. {A} kept "
     "banging until they reached {A_him}, and {B} heard the noise stop from halfway up the loft ladder. We burned "
     "{A} at dawn, as we have to with bites, and {B} has been sitting with the dented lid on {B_his} knees since the "
     "fire went out. Two days ago I had the boards and the nails for that fence, and I decided the mess hall roof "
     "was more urgent."),
    ("*", "sib Akid", "{A} SANG TO THE OTHERS",
     "{A} died in the tool shed during the attack last night, hiding with three other children where we had told "
     "them to hide. The {enemy} were in the camp for less than an hour, and the shed door held the whole time. But "
     "on the run across the yard one of them had cut {A} on the arm, and {A} told nobody, because the other children "
     "were frightened and {A} wanted to be the brave one. {A_He} sat against the back wall with the arm under a "
     "blanket and bled quietly in the dark. {B} opened the door at sunrise and found {A} still sitting there, "
     "wrapped up, as if asleep. The other three children are unhurt, and one of them told us that {A} sang to them "
     "for most of the night. I picked that shed because it was the closest building, and I never thought to put a "
     "grown-up in there with them."),
    # ---- W: Washington Liberation Front (30) ----
    ("W", "sib", "DRAGGED OFF THE EAST WALL",
     "{A} was dragged off the east wall tonight by a Scar with a hook on a rope, and died at the foot of the wall "
     "before we could get the gate open. When the Scars put up their ladders, {A} was on the rampart with the dogs "
     "and leaned out to push the first one off. {B} wanted to go straight out the gate after {A}. The sergeant kept "
     "it shut until the Scars pulled back, which took eleven minutes, and {B} beat on the gate with both fists for "
     "all of them and broke two knuckles. The sergeant was right, and {B} knows it. With that hand {B} can't hold a "
     "rifle, so tomorrow I'm asking Isaac to let {B} stand down for a few days."),
    ("W", "sib", "THE LAST MAGAZINE",
     "{A} was killed on the concourse stairs tonight, holding them with a rifle while the Scars came up in twos and "
     "threes. {B} loaded for {A} from the ammunition crate until it was empty, then gave {A} the last magazine from "
     "{B_his} own belt. When that ran out, the Scars reached the top step. That crate should have held twelve "
     "magazines and it held five, because our raids keep coming home with nothing for the rifles. Fuck."),
    ("W", "sib", "THE SERVICE ROAD CHECKPOINT",
     "{A} was killed at the service road checkpoint tonight, where the post is two sandbags and a radio. The radio "
     "said \"Contact\" once, in {A}'s voice. {B} ran the whole kilometre in four minutes and got there to find the "
     "Scars gone and {A} behind the sandbags. Two sandbags and one person is not a checkpoint, and I've known that "
     "since the day we set it up."),
    ("W", "sib", "{A} ON THE LOCKER ROOM ROOF",
     "{A} was killed on the locker room roof tonight, where {A} was covering the west yard with a rifle. The Scars "
     "climbed the drainpipe at the back of the building, where {A} could not see them, and came over the edge behind "
     "{A} with machetes. A minute later {B} came up through the roof hatch with more ammunition and found {B_his} "
     "{A_rel} lying beside the parapet. {B_He} fired at the Scars on the drainpipe until the magazine was empty, "
     "then sat with {A} until the attack was over. I should have put two people on that roof. I had them, and I kept "
     "one back in case the gate needed help."),
    ("W", "sib", "{A} WENT OUT WITH THE DOGS",
     "{A} died at the main gate this morning, pulling a Scar dog off one of the kids. The Scars had a pack of "
     "half-starved dogs with them and let them loose at the gate, and {A} went out with our own kennel dogs to meet "
     "them. {B} was knocked flat in the first rush and saw {A} drag a dog off the throat of a twelve-year-old who "
     "had been running messages to the wall. Then a Scar came out of the dust with a machete and caught {A} across "
     "the back of the neck. The kid is in the infirmary with forty stitches across the shoulder and will live. We "
     "lost {A} and two of our dogs. {B} spent the afternoon by the kennels cleaning the bites on the dog {A} "
     "trained, because nobody else knows how to keep that dog still. I've been asking for the kids to be kept off "
     "the wall runs during attacks, and I should have made it an order instead of asking."),
    ("W", "par", "MIND THE LID",
     "{A} was killed on the roof stairs tonight, carrying a crate of ammunition up to the post with {B} on the other "
     "end. A Scar arrow came through the gap in the sandbags. For a second the two of them carried the crate "
     "together, {A} saying \"Mind the lid,\" and then {A} let go. {B} carried the crate the rest of the way, because "
     "the post needed it, and then went back down for {A}. That gap in the sandbags was on my list for today."),
    ("W", "par", "{A} DIED HOLDING THE HOSE",
     "{A} was killed at the FOB gate tonight, holding the fire hose on the burning truck the Scars rolled against "
     "it. The hose only reaches the middle of the gate yard, so {A} had to walk in close to the truck, in full view "
     "of the wall, to get the water on it. {B} was at the valve wheel behind the gatehouse and kept it open. An "
     "arrow took {A} in the side, and for a while the hose lay spraying on the ground with nobody holding it, until "
     "the sergeant ran out and picked it up. The fire on the truck is out, and the gate is scorched but still "
     "standing. We've needed a longer hose since we got here. I put one on the raid list every time and then crossed "
     "it off for food."),
    ("W", "par", "WE LOST THE EAST TOWER",
     "{A} was killed in the east tower tonight, and the Scars have the tower now. With two others {A} held it for "
     "most of the night. When both of them were wounded, {A} sent them back to the stadium along the wall and stayed "
     "to burn the ammunition crates, so the Scars would not get them. {B} met the two wounded at the gate and ran "
     "out toward the tower, and the sergeant had to knock {B} to the ground to stop {B_him}. We saw the crates go up "
     "from the wall. If Isaac wants that tower back, it will take far more than the three people we gave it, and I'm "
     "going to tell him that tomorrow before he asks me to send more."),
    ("W", "par", "THE GATE WARDEN'S LAST ORDER",
     "{A} was killed at the main gate tonight, after ordering everyone on it, {B} included, back to the second line. "
     "For years {A} had kept that gate and knew how to jam the bar so it holds against a ram, and that is a job for "
     "one person, not six. {B} obeyed because {A} gave the order in the same voice {A_he} used for drills. From the "
     "second line, {B} heard {A} shouting on the far side of the planks, and then heard the planks give. The second "
     "line held, because {A} had given it time to get ready. When the sergeant came at dawn, {B} was still standing "
     "at the broken gate. {A} was the only one of us who knew that gate well enough to hold it alone. I wish I had "
     "let {A} teach me when {A} offered."),
    ("W", "par", "THE WEST FENCE AT DAWN",
     "{A} was killed out on the field during the night attack, and {B} found {A} there at dawn. When the shooting "
     "stopped, the sergeant sent out stretcher teams with torches to look for our wounded, and {B} went with the "
     "first team because {A} had not come back from the west fence. {A}'s helmet was the first thing {B} saw, upside "
     "down in the mud with the strap cut through. Twenty steps further on lay {A}, curled on one side, with an arrow "
     "in the neck. {B} knelt and closed {A_his} eyes, then helped carry three of our wounded in before letting "
     "anyone carry {A}. Tomorrow {B} is off the duty roster, whatever the sergeant says, and I'll stand {B_his} "
     "watches myself."),
    ("W", "chi", "THE STRETCHER ACROSS THE YARD",
     "{A} was killed in the yard tonight, carrying a wounded guard to the infirmary on a stretcher with {B} on the "
     "other end. The guard had been hit at the gate, and the infirmary is on the far side of the yard, in full view "
     "of the stands where the Scars had climbed. Halfway across, a Scar arrow hit {A} in the chest and the front of "
     "the stretcher hit the ground. {B} dragged the guard the rest of the way alone by the handles, and then went "
     "back out across the yard for {A} while the arrows were still coming. The guard is going to keep the leg. I "
     "sent the two of them across that yard because they were standing closest to me."),
    ("W", "chi", "{A} WAS ON SENTRY",
     "{A} was killed on sentry in the bleachers tonight, on the first post the sergeant ever gave {A_him} alone. The "
     "Scars crept in under the old banner at the north end. {B} had been proud of {A} for months and had never said "
     "it. Tonight {B} said it, to the body, and then again much louder so the whole yard would hear. In the morning "
     "I'll tell {B} how often {A} talked about {B} on watch, because {B} needs to know that {A} knew."),
    ("W", "chi", "TOO FAST ON THE STAIRS",
     "{A} was killed on the stairs of the north stand tonight, on {A_his} fifth trip carrying ammunition up to the "
     "roof posts. Being the fastest runner in our crew, {A} volunteered, and for four trips that was enough. On the "
     "fifth, a Scar archer in the upper seats found the stairwell. {B} was waiting at the top with {B_his} hands out "
     "for the box, and the box came sliding back down the steps without {A}. I should have put a second runner on "
     "those stairs after the first trip, when I saw how open they were."),
    ("W", "chi Akid", "THE COAT ROOM",
     "{A} died in the old coat room off the spectator tunnel last night, hiding exactly where we taught the kids to "
     "hide when the alarm goes. Everything {A} did was right: down the tunnel, into the coat room, door shut, not a "
     "sound. The Scars never found that room. But they set the gate on fire, and the smoke went down the tunnel and "
     "filled the coat room, which has no vent. {B} found {A} there at first light and ran the whole way to {medic} "
     "with {A} in {B_his} arms, and it was too late. I chose that room for the kids because it has one door and no "
     "windows. Not once did I think about what no windows means in a fire."),
    ("W", "love", "{A} WAS SPOTTING",
     "{A} was killed on the east stand roof tonight, spotting for {B}, who was on the rifle. Lying at the edge, {A} "
     "called out where the Scars were, and {B} fired wherever {A} called. Then the binoculars clattered onto the "
     "roof beside {B}, and the calling stopped. {B} kept firing at the last place {A} had named until nothing moved "
     "there, and only then turned round. I need a new spotter for {B} by tomorrow night, and I don't know who to "
     "ask."),
    ("W", "love", "{A} RAN INTO THE FLOODLIGHTS",
     "{A} died on the field tonight, after stepping out into the floodlights on purpose to draw the Scars away from "
     "the rest of us. Our people were pinned down behind the trucks, and {A} ran out into the open, shooting and "
     "shouting, so that every Scar on the field turned. Most of our people got back inside the wall because of that. "
     "{B} was behind the trucks and saw all of it. In {B_his} pocket was a washer filed smooth into a ring, which "
     "{B} had been planning to give {A} at breakfast, and tonight it hangs on a bootlace round {B_his} neck. The "
     "dogs have followed {B} everywhere since, so I let them sleep in the barracks with {B}, which is against the "
     "rules, and I'll deal with the sergeant tomorrow."),
    ("W", "love", "{A} CLIMBED DOWN FROM THE ROOF",
     "{A} died in the open on the west concourse tonight, after climbing down from the sniper roof to drag a wounded "
     "patrol runner into cover. Snipers stay on the roof during an attack, whatever happens below, and {A} had told "
     "new snipers so a hundred times. But the runner was nineteen and screaming, and from up there {A} could see "
     "that nobody on the ground would reach the runner in time. {B} stayed on the roof with the rifle, as ordered, "
     "and shot two Scars off {A} before a third one got close with a machete. The runner is in the infirmary with a "
     "shattered hip and will live. {A} was dead before {B} got down the ladder. When I went up to relieve {B} at "
     "dawn, the rifle was still at {B_his} shoulder, and the stock had pressed a red mark into {B_his} cheek. I "
     "don't know if I would have climbed down, and I'm glad I wasn't the one up there."),
    ("W", "love", "THE BLUE BLANKET",
     "{A} was killed by the south gate tonight, on the way up to {B}'s post with the blue blanket from their locker. "
     "The Scars hit the gate before the watch changed. {B} found {A} on the steps with the blanket underneath, still "
     "folded. Tonight {B_he} slept under it. We're short of everyone, so {B} is back on that same post tomorrow "
     "night, and I couldn't find a single person to swap with {B_him}."),
    ("W", "love", "THE BEAM WENT UP INTO THE SKY",
     "{A} was killed on the searchlight platform tonight, swinging the big light across the drainage cut to blind "
     "the Scars coming through it. Every time the beam crossed the cut, our shooters on the wall could see them, so "
     "{A} kept it moving even after the Scars started shooting at the light. {B} was below on the generator, keeping "
     "it running. Then the beam stopped moving, swung slowly up into the sky and stayed there. The Scars in the cut "
     "were finished soon after. {B} climbed the platform and found {A} slumped over the handles with two arrows in "
     "the back, still holding on. Somebody has to swing that light back down tonight, and I'm going up myself, "
     "because I'm not going to ask {B}."),
    ("W", "fri", "TWO ON THE BELL ROPE",
     "The Scars killed {A} on the east rampart tonight while {A} was ringing the alarm bell. {A} and {B} joined the "
     "WLF the same week and have argued every day since, about rations, about boots, about which of them snores. "
     "Tonight they were side by side on the rampart, and when the rope went slack in {A}'s hands, {B} took it and "
     "finished ringing the bell, swearing at the top of {B_his} voice the whole time, loud enough for the whole "
     "stand to hear. The sergeant wants {B} on report for leaving {B_his} place on the line to do it. I'm going to "
     "talk the sergeant out of it tomorrow, and if that doesn't work, I'm going to Isaac."),
    ("W", "fri", "THE PACK UNDER THE STANDS",
     "The Scars killed {A} in the passage under the east stand tonight, a minute after they got in through the "
     "loading bay. Since our first week {A} had kept a pack of cigarettes hidden behind a loose board down there, "
     "saving it for the day things got really bad, and when the alarm went {A} ran down for it, because {B} was on "
     "the wall and {A} wanted to bring it up. The Scars came through the loading bay and met {A} in the passage. {B} "
     "found {A} there after the shooting stopped, face down, with the pack crushed in {A_his} jacket pocket. {B_He} "
     "{B_has} never smoked, but {B_he} sat against the wall next to the body and smoked one anyway, coughing until "
     "{B_his} eyes ran, and then put the rest of the pack in {A}'s hand. Checking that loading bay door was my job "
     "tonight. I checked it at nine and not at eleven."),
    ("W", "fri", "GET DOWN",
     "{A} was killed on the dugout roof tonight, after standing up to see where the Scar arrows were coming from. "
     "{B} was crouched behind the sandbags beside {A}, yelling at {A} to get down, when an arrow came through the "
     "gap between two bags and into {A}'s chest. For a long time after, {B} kept yelling, at {A}, at the Scars, and "
     "then at me when I came up the ladder. I let {B} yell at me, because {B} was right."),
    ("W", "fri", "THE DOGS KNEW FIRST",
     "{A} died at the south wall tonight with the lead dog's head in {A_his} lap. The dogs started whining an hour "
     "before the Scars came, and {A} went down to settle them, so {A} was first at the wall when the arrows started. "
     "{B} got there a minute later and found both of them hit, {A} already dead and the dog still breathing. "
     "Afterwards {B} carried the dog to the kennels and sat up with it all night. I told {A} to go down and quiet "
     "them. Shit."),
    ("W", "fri", "THE LAST CUP OF CHICORY",
     "{A} was killed on the west wall tonight, an hour after carrying a cup of chicory up there for {B}. It tasted "
     "like burnt wood, and {A} drank half of it anyway. The Scars came over the west corner at dark, and a hammer "
     "caught {A} on the side of the head. Afterwards {B} found the cup still standing on the parapet and drank the "
     "rest cold. Every week {A} asked me when we would bring real coffee home from a raid. I kept saying the next "
     "one."),
    ("W", "", "THE FOOT OF THE TUNNEL STAIRS",
     "{A} died at the foot of the south tunnel stairs tonight, holding them with a baseball bat while {medic} moved "
     "the wounded out of the infirmary. The Scars came over the south wall around midnight and went straight for the "
     "infirmary, maybe because they know that is where we keep the medicine. {B} was carrying the front of a "
     "stretcher down the tunnel and could hear the fight on the stairs: the bat, the Scars shouting, and {A} "
     "shouting at us to keep moving. We got nine wounded through to the east stand. When the patrol cleared the "
     "stairs at dawn, {A} was lying across the bottom step with two Scars under {A_him} and a machete wound that had "
     "opened {A_his} back from the shoulder to the hip. {B} hosed the stretcher down afterwards and then sat in the "
     "tunnel with {B_his} forehead against the wall for an hour. I had nine people to move and one person to hold "
     "those stairs, and I picked {A}."),
    ("W", "", "THE GATE CHAIN",
     "{A} was killed at the yard gate tonight, holding the chain shut with both hands after the Scars broke the "
     "padlock. Winding the chain round {A_his} arms, {A} leaned back on it with all {A_his} weight, and the gate "
     "stayed closed until the guards from the stand got there. By then a machete had opened {A}'s shoulder so deep "
     "you could see the joint, and {A} bled out against the gate. This morning {B} had to unwind the chain from "
     "{A}'s arms, and the links had left deep purple marks in the skin. The quartermaster needs that chain back on "
     "the gate tonight, and I'm the one who has to ask {B} for it."),
    ("W", "", "SEVENTH POST ANSWERED",
     "{A} was killed at the seventh post during the attack at dusk, and we learned it over the radio. {B} was "
     "running the radio check and called seventh post twice. The third time, a Scar answered on {A}'s radio, slowly "
     "saying the name of the post back to us. {B} switched the radio off, picked up a rifle and went to the east "
     "wall without being told. I kept saying one person could hold the seventh post. I was fucking wrong."),
    ("W", "", "HALF A TIN EACH",
     "{A} was killed at the top of the dugout steps tonight, after going up to see how close the Scars were. Every "
     "night this month {A} and {B} have split one ration tin, because that is all the rations allow since the raids "
     "started coming home short. The tin was open on the crate with {A}'s half still in it. {B} ate both halves "
     "afterwards, because nothing can be wasted, and threw up. {A} died hungry, and that is on our damn raids."),
    ("W", "par", "THE SEAT HIGH IN THE BLEACHERS",
     "{A} was killed in {A_his} old seat high in the bleachers tonight, the one {A} always took with a rifle because "
     "it looks straight down on the main gate. From there {A} kept the gate clear for half an hour while the Scars "
     "tried to burn it. A Scar archer worked round through the upper rows behind {A}. When the rifle up there went "
     "quiet, {B} climbed the bleachers with a torch and found {A} sitting upright with the rifle across {A_his} "
     "knees and an arrow in {A_his} back. Isaac is going to hear from me in the morning exactly who kept the main "
     "gate standing tonight."),
    ("W", "love", "DUCK TO BASE",
     "{A} was killed at the east post tonight, and the last thing we heard from {A} was the stupid call sign {A} and "
     "{B} made up together. It came over the radio once, quick, during the attack: \"Duck to base.\" {B} answered it. "
     "Nobody answered back. Tonight {B} has kept that radio by {B_his} bunk, switched on, and I'm letting {B_him} "
     "keep it one more night, even though the east post needs it."),
    # ---- S: Seraphites (30) ----
    ("S", "sib", "THE BEACON ON THE HEADLAND",
     "{A} was killed on the headland last night, beside the beacon {A} lit to warn the village that the Wolves' "
     "boats were coming round the point. Afterwards {A} stayed up there with a long pole, pushing the burning wood "
     "back into the stack so the fire stayed high, because the boats out at the kelp beds needed to see it too. They "
     "saw it and stayed out. The Wolves landed below the headland and climbed up to {A}. {B} ran up the cliff path "
     "with a spear while the beacon was still burning and found {A} at the foot of it. We will build the stack again "
     "tomorrow, and I am carrying the first load of wood up myself."),
    ("S", "sib", "THE HAMMER IN THE GAP",
     "{A} was killed in the gap in the palisade last night, holding it with a smith's hammer against the Wolves' "
     "dogs. The dogs came through first, and {A} stood in the gap shouting the Prophet's name at them and swinging. "
     "{B} fought beside {B_his} {A_rel} until the old handle of {A}'s hammer snapped, and then the dogs pulled {A} "
     "down and the Wolves behind them shot into the gap. With {B_his} own hammer {B} beat the dogs off {A}, but it "
     "was too late by then. When it was over, {B_he} spent the rest of the night at the forge fitting a new ash "
     "handle to {A}'s hammer head, burned both palms doing it, and would not stop to have them wrapped. The gap is "
     "stopped with planks tonight. Tomorrow I go to the quarry with the first cart, because planks will not hold it "
     "a second time."),
    ("S", "sib", "THE THIRD WHISTLE BROKE",
     "{A} died on the north watch tonight, whistling the warning until a Wolf bullet cut it off. From the village "
     "wall {B} was answering, and heard {A}'s third whistle break off in the middle. {B} put {B_his} own whistle to "
     "{B_his} lips to pass the warning on and could not blow, so somebody took it gently from {B_his} hand and blew "
     "it for {B_him}. That was {B_his} {A_rel} on the north path, and I will ask nothing more of {B} tomorrow."),
    ("S", "sib", "CUT FREE STRAND BY STRAND",
     "{A} was killed on the shingle tonight, dragging the drying nets down off their poles to tangle the Wolves as "
     "they came out of their boats. It worked on the first ones: they fell in the nets at the waterline, and our "
     "bows had time to reach the shore. {B} was running down the shingle with a boathook when the Wolves started "
     "shooting back, and {A} went down among the nets. Afterwards {B} found {A} wound up in a net and cut {A} free "
     "with a gutting knife, strand by strand, because {B} would not let anyone tear the net. It took most of an "
     "hour, and nobody tried to hurry {B}. We lost four nets tonight, and a boat cannot fish without them, so "
     "tomorrow the whole village sits down to mend nets."),
    ("S", "sib", "A HOUND IN THE REEDS",
     "{A} was killed in the reeds behind the drying sheds last night, hunting a Wolves' hound that was left behind "
     "when they pulled back. The hound howled for an hour after the fighting stopped, the children could not sleep "
     "for it, and {A} was afraid it would lead the Wolves straight back to us. So {A} went into the reeds with a "
     "bow. When {A} had not come back after a quarter of an hour, {B} followed with a shielded lamp. The hound was "
     "dead with {A}'s arrow in it. A few steps farther in lay {A}, throat cut by a wounded Wolf who had been hiding "
     "in the reeds and who had died there too. {B} carried {A} out on {B_his} back and would not let anyone take a "
     "turn. I told {A} the hound could wait until light. I should have gone in with {A_him} instead of saying that."),
    ("S", "par", "THE ONE WHO OPENED THE GATE",
     "{A} was killed at the east gate last night, fighting the Wolves in the opening after someone inside the "
     "village unbarred it for them. {B} came running up behind and saw {A} holding the gap in the stance the Elders "
     "teach, left foot forward, a machete in each hand. It was a good stance, and the Wolves broke it with numbers. "
     "{B} reached {A} at the end and shouted the prayer over {A_him} while the fishermen pushed the Wolves back out. "
     "The one who opened the gate ran off with the Wolves, and the Elders will decide tomorrow what is to be done "
     "about that name. I gave that person the night watch three times this month. I keep going over every one of "
     "those nights, looking for what I missed."),
    ("S", "par", "{A} FINISHED THE ROW",
     "{A} was killed in the weaving house last night, because {A} stopped to finish the row on the loom before "
     "running. A row left half done spoils the whole cloth, {A} always said. {B} got the shutter closed and shouted "
     "from the back door, and the Wolves were in the lane before {A} reached it. Tonight {B} asked me to cut the "
     "cloth off the loom with the finished row and bury it with {A}, and I will do that in the morning."),
    ("S", "par", "THIRTY ARROWS ON THE GRANARY WALL",
     "{A} was shot dead on the granary wall last night after holding it alone against the Wolves for most of an "
     "hour. The granary holds our seed grain and the last of the dried fish, and {A} had carried thirty arrows up "
     "the ladder because nobody else was near enough to help. The Wolves had guns and the light of the burning boat "
     "shed behind {A}, and still not one of them got over that wall. {B} found {A} at first light, sitting against "
     "the parapet with one arrow left on the string. {A_His} fingers had set hard around it, and {B} opened them one "
     "at a time and put the arrow in {B_his} own belt. The granary is untouched. The day before, I had moved two of "
     "the wall watchers down to the boats because the Elders were afraid for the boats, and {A} paid for that."),
    ("S", "par", "THREE CHILDREN TO THE LANDING",
     "{A} was killed on the path to the landing last night, going back up for a fourth child after carrying three "
     "down to the boats. The Elders ordered the children taken to the boats, and the path is too steep for the small "
     "ones to run in the dark, so {A} carried them down one at a time. {B} stood in the boat and counted them in. "
     "When {A} went up the fourth time, the Wolves reached the top of the path before {A} could come back down it. "
     "{B} waited with the oars up until an Elder put a hand on {B_his} shoulder and said the boat had nine children "
     "in it, and then {B} rowed. We found {A} near the top of the path this morning, lying over the fourth child, "
     "and the child under {A} was alive and not even scratched. {B} wants to know whether anyone thanked {A} before "
     "the boats went. Nobody did, and that includes me."),
    ("S", "par", "THE OLD PRAYER, WORD FOR WORD",
     "{A} was killed on the wall tonight, an hour after saying the old prayer that {A} said before every fight. {B} "
     "has heard it more times than anyone can count and never really listened, but tonight {B} stood beside {A} and "
     "listened to every word. When the Wolves were gone, {B} knelt beside {A} in the straw below the wall and said "
     "the whole prayer back, word for word, without missing one. I did not know {B} knew it."),
    ("S", "chi", "THE RUN UP THE RIDGE",
     "The Wolves killed {A} at the top of the ridge path last night, after {A} ran up it to warn the goat herders "
     "that the Wolves had landed. The herders sleep in the huts on the ridge with their families, too far away to "
     "hear the whistles. {A} reached them first and woke every hut, and the herders got their children down the back "
     "of the ridge to the prayer house. The Wolves caught {A} at the stile on the way down. {B} ran up with a hammer "
     "when {A} did not come back and found {A} lying across the stile. {B_He} carried {A} down to the prayer house "
     "and sat beside {A} all night, washing the mud off {A_his} feet with a cloth, as the Elders teach. Seven "
     "families came down off that ridge alive. This morning the herders came to thank {B}, and {B} could not stand "
     "up to meet them, so I took their thanks instead, and I am not sure I had the right."),
    ("S", "chi", "THE BOW {B} MADE",
     "{A} was killed on the village green last night, fighting the Wolves with the bow {B} made, the first good one "
     "{B} ever made. {B} found it on the grass this morning with the string snapped and a deep notch in the wood "
     "where it stopped a machete. It would take {B} an hour to mend that string, and {B} will not do it. I asked "
     "once whether I could do it, and I will not ask again."),
    ("S", "chi", "THE SEED POT",
     "{A} died in the yard outside the kitchens tonight, after carrying the seed pot out of the fire the Wolves had "
     "set. All the seed for the next planting was in that sealed pot, and {A} went in with a wet cloth over {A_his} "
     "face and came out with it in both arms. {B} caught {B_his} {A_rel} and the pot at the door, and that was when "
     "the Wolf by the well fired. The bullet went through {A} and cracked the pot. Afterwards {B} sat in the yard "
     "all night, picking the spilled seed out of the dirt one grain at a time, until every grain was back in a sack. "
     "I was standing ten steps from that well and never saw the Wolf."),
    ("S", "chi Akid", "{A} COUNTED THE LITTLE ONES",
     "{A} was killed in the lane between the cottages tonight, running back for a younger child who had been left "
     "behind when the Wolves came. We sent every child to the well house when the whistles went, because its stone "
     "walls are the thickest on the island. At the door {A} counted the little ones, the way the Elders teach the "
     "older children to do, found that the baker's youngest was missing, and ran back up the lane alone. The little "
     "one was hiding under a bed, and {A} was carrying the child back down the lane when a Wolf bullet from the "
     "shore hit {A} in the back. The little one does not have a scratch. {B} held {A} in the lane until the shooting "
     "stopped and would not let anyone carry {A} away until the Elders came. Tonight {B} keeps asking who taught {A} "
     "to count the children. It was me."),
    ("S", "love", "THE BLUE CORD",
     "{A} was killed at the wall tonight, three days after the Elders bound {A} and {B} together with the blue cord. "
     "When the Wolves came, {A} sent {B} down to the boats with the children, because {B} is the stronger rower, and "
     "stayed at the wall with a bow. {B} rowed the children out past the point and back again, and came up from the "
     "landing to find {A} lying under the wall with a bullet in the chest. The blue cord was still tied round {A}'s "
     "wrist. {B} cut it off with the knot still in it and has kept it in a closed fist all day. The Elders say the "
     "blessing still stands, and I do not think {B} cares at all what the Elders say today."),
    ("S", "love", "THE NET SHED DOOR",
     "{A} was killed at the net sheds last night, holding the door shut against the Wolves while {B} took four "
     "children out through the back and down to the water. The children had been sleeping in the net shed because "
     "their own house burned earlier in the attack. {A} put {A_his} back to the door, and {B} got all four into a "
     "boat and rowed them across to the small island. From the water {B} heard the door give. At first light {B_he} "
     "rowed back, before the Elders said it was safe, and found {A} just inside the door. This morning {B} asked me "
     "whether the boat could have waited one more minute. I told {B_him} no, because that is the truth, and {B} "
     "struck me across the face for it and then held on to me and cried."),
    ("S", "love", "{A} AT THE TIDE LINE",
     "{A} was killed on the rocks below the village at dusk, gathering mussels, when the Wolves' boats landed right "
     "beside {A_him}. {B} saw the basket go over from the cliff path, grabbed a hammer and ran down, but the Wolves "
     "had already shot {A} and gone up the beach toward the village. The tide was coming in over the rocks and over "
     "{A}. {B} got {A} out of the water and carried {A_him} up the steep path alone, without stopping once. The "
     "mussels were for the sick in the long house, because the last raids came home without enough food for them. I "
     "was the one who asked {A} to go down there."),
    ("S", "love", "THE ORCHARD BURNED",
     "{A} died in the orchard fire last night, carrying the young apple trees out of it after the Wolves set the "
     "orchard alight. Over two years {A} had grafted those saplings and knew every one of them. With a spade {A} dug "
     "them out of the nursery beds and carried them to the ash at the edge, two at a time. {B} stood at the edge "
     "screaming {A}'s name into the smoke, and two fishermen had to hold {B_him} back. On the third trip the smoke "
     "took {A}. When the fire died we found the saplings laid in a row on the ash and {A} at the end of it. Eleven "
     "of them are alive. {B} keeps walking back toward the burnt orchard alone, so I have asked the fishermen to "
     "watch over {B} tonight, and I am taking the first turn myself."),
    ("S", "love", "{A} SANG ON THE PALISADE",
     "{A} was killed on the palisade at dusk, singing the old hymn of the light so the village would know which side "
     "the Wolves were coming from. {B} answered every line from the yard while the rest of us ran to the palisade. "
     "Then there was a verse where only one voice was singing, and it was {B}'s. {B} sang the last line alone, all "
     "the way through, and then climbed up to {A}. The Elders want the whole hymn sung at dusk tomorrow, every "
     "verse, with {B} leading it. {B} says {B_he} cannot do it. I am going to stand right beside {B_him} and sing "
     "loud enough for both of us."),
    ("S", "fri", "TWO HAMMERS, THEN ONE",
     "{A} was killed in the breach in the east palisade last night, fighting beside {B} the way the two of them have "
     "trained together since they were children. The Wolves pulled down two rotten posts with a rope and came "
     "through the gap, and {A} and {B} stood in it with their hammers. {A} was always the faster one and took the "
     "first man through, then slipped in the mud, and the second one shot {A} where {A} lay. {B} stood over {A} and "
     "held that gap alone until the fishermen came up with spears. {B_His} forearm is cut open to the bone, and "
     "{B_he} would not let anyone stitch it until {A} had been washed and laid out in the prayer house. Those two "
     "posts have been rotten at the base since we came here. I asked the Elders for new ones once, and then I "
     "stopped asking."),
    ("S", "fri", "CHAINING THE SEA GATE",
     "{A} was shot at the sea gate at low tide this morning, while the two of them were chaining it shut against the "
     "Wolves. At low tide that gate stands open to the sand, so when the Wolf boats were seen, {A} ran down to chain "
     "it with {B} behind, carrying the iron. The first shot knocked {B}'s hat off. The second went into {A}'s "
     "stomach. {B} finished chaining the gate alone with {A}'s blood on the links, and only then knelt down. The "
     "gate held, and the Wolves went back to their boats. {A} lived until noon, begging for water that {medic} would "
     "not give because of the wound. Tomorrow I am asking the Elders for a bar on that gate that one person can "
     "lift."),
    ("S", "fri", "THE NINTH HIVE",
     "{A} died going back into the burning yard for the ninth beehive, after the Wolves set the hive sheds alight. "
     "The village bees were {A_his} work, and {A} and {B} carried eight hives down into the cellar between them "
     "while the Wolves were still on the wall. {A} said the ninth had the oldest queen and went back alone, and the "
     "roof of the shed fell in. {B} has not come up from the cellar since, so tonight I am taking food down and "
     "sitting with {B} as long as it takes."),
    ("S", "fri", "THE ROPE WENT SLACK",
     "{A} died at the foot of the cliff path tonight, after climbing down on a rope to cut the moorings of the "
     "Wolves' boats. If their boats drifted, the Wolves would have to turn back to save them, and it worked: two "
     "boats drifted off and the Wolves pulled back to the shore. {B} paid the rope out from the top, hand over hand. "
     "It ran easily, then it jerked, then it went slack, and {B} hauled up a coil with a frayed end. We found {A} on "
     "the rocks at low tide, shot once, with the knife still in {A_his} belt. {B} has rope burns across both palms "
     "from holding on after the jerk. I picked the night and the tide for that climb."),
    ("S", "fri", "THE FIRST WOLF ON THE PALISADE",
     "{A} was shot on the palisade tonight, just after killing the first Wolf to climb it and shouting it to the "
     "village. {B} was ten steps along the wall and heard {A}'s voice go from joy to pain in the same breath. The "
     "wall held until dawn, and {B} held {A_his} head off the planks the whole time. I had told the wall watchers to "
     "call out every Wolf they killed, to give the village heart, and that shout showed the Wolves where {A} was "
     "standing."),
    ("S", "", "THE VILLAGE WELL",
     "{A} died at the bottom of the village well last night, after going down to pull out the dead dog the Wolves "
     "had thrown in to spoil the water. That well is the only clean water on this side of the island, so {A} went "
     "down on the rope as soon as the Wolves were gone. {B} and two fishermen were lowering {A} when the old rope "
     "parted near the top. {A} fell the rest of the way and broke {A_his} neck in the shallow water. We pulled {A} "
     "up at dawn with hooks and a new line. The dead dog is still down there. Tomorrow I am going down myself on the "
     "new rope, because the village cannot go long without that water."),
    ("S", "", "ONE NAME WITHOUT AN ANSWER",
     "{A} was the only one missing when the village counted itself at sunrise, and {B} found {A} an hour later "
     "behind the net sheds, dead. The Wolves had come in from their boats in the dark and were gone before first "
     "light, and the Elders called the count as soon as the horn sounded. {B} was calling the names, row by row, "
     "because {B} has the loudest voice on the island. When nobody answered to {A}, {B} called it three more times "
     "and then dropped the list and ran. {A} had been shot through the chest beside the sheds, where {A} had gone to "
     "cut our boats loose so the Wolves could not take them. Four boats are safe on the water because of that. {B} "
     "went back afterwards and finished the count, and read {A}'s name last, because the Elders say every name must "
     "be read aloud. I should not have let {B} be the one to read it."),
    ("S", "", "A GRAVE IN THE SHINGLE",
     "{A} was killed at the sea wall in this morning's attack, and {B} spent the whole afternoon digging the grave "
     "alone in the shingle above the tideline. Years ago {A} asked to be buried where the sea can be heard, and when "
     "the Wolves were gone the Elders agreed. {B} had been beside {A} on the sea wall when the bullet came and had "
     "carried {A} home, so {B} would not let anyone else hold the spade. We took turns carrying water down instead, "
     "and {B} drank it without putting the spade down. It took until dark. {A} has what {A} asked for, and tonight I "
     "am going to make sure {B} sleeps."),
    ("S", "chi", "THE GREY SCARF",
     "{A} died on the beach path last night, at the narrow place where it turns between the rocks. When the Wolves "
     "landed, I sent {A} down that path to tell the fishermen to fall back to the village, because {A} was the "
     "quickest of us on the rocks. The fishermen got the message and came up. {A} was the last one on the path, and "
     "the Wolves reached the narrow place before {A} could get past it. {B} found {A} there at first light in the "
     "bracken, still wearing the grey scarf {B} wove for {A_him}, soaked through with sea water and blood. {B_He} "
     "washed the scarf in the stream, dried it by the fire all morning, and wrapped it round {A}'s neck before the "
     "burial. Tonight the Elders asked who sent {A} down that path. I told them it was me."),
    ("S", "love", "THE WHITE CLOTH ON THE FENCE",
     "{A} was killed in the village yard last night, the night before {A} and {B} were to be married. That afternoon "
     "{A} had hung the white cloth on the yard fence to mark the wedding feast. When the Wolves came, {A} was "
     "carrying the old ones from their houses into the prayer house, one at a time, and was shot crossing the yard "
     "with the last of them. The old one {A} was carrying lived. {B} will not take the white cloth down. The Elders "
     "asked me to tell the village at morning prayer that there would be no feast, and I did, and then I went and "
     "sat with {B} by the fence because I could not think of anywhere else I should be."),
    ("S", "par", "{A} HELD THE TILLER",
     "{A} was shot at the tiller of the ferry tonight, carrying the sick and the old across the sound while the "
     "Wolves held the pier. Nobody else in the village knows the tide well enough to cross at night, so {A} took the "
     "ferry out with the lantern dark and nineteen people aboard. {B} was aboard too, holding two of the children "
     "from the sick house. Halfway across, the Wolves started firing from the pier, and {A} was hit twice but kept "
     "the tiller steady until the ferry ran up onto the shingle on the far side. Every passenger walked off alive. "
     "{B} found {A} still sitting at the tiller with both hands on it. I asked {A} to make that crossing because I "
     "could not think of any other way to save the sick house, and I still can't."),
]

POOLS["turned.end"] = [
    ("*", "sib Anokid Bnokid", "A LAUGH THAT WENT ON TOO LONG",
     "{A} turned in the small hours, and {B} sat with {B_his} {A_rel} until the end and then ended it. It started at "
     "supper one evening, when {A} laughed at something and the laugh went on a beat too long, and {B} looked up "
     "from {B_his} bowl. The cough came the next day and the fever the day after, and by then {B} knew what {A} had "
     "breathed in the dark storeroom by {site0}, where {A} went back after the raid to look for a lost ration bag. "
     "Last night {B} sat on the end of the bunk with the lamp turned low and kept saying, \"It's me. It's only me,\" "
     "until {A} stopped knowing who that was. I let {A} go back to {site0} alone, because the raid had come home "
     "short and that bag held a day's food."),
    ("*", "sib Anokid Bnokid", "SALT ON THE WINDOWSILL",
     "{B} put {A} down with a poker at three this morning, after the wheezing in {A}'s chest stopped and something "
     "else started. Two nights ago {B} had spread salt across the windowsill and the doorway, an old trick their "
     "grandmother used to keep the dead from walking, and {A} laughed about it until the laugh turned into a wheeze. "
     "The wheeze was the spores. Last night {B} lay awake listening to it, and when it stopped, {B_he} knew what it "
     "meant without lighting the lamp. {B} crossed the room with the poker, salt still on {B_his} fingers. It's a "
     "silly old habit, and I'd have spread the salt too, because it was the only thing any of us could do in that "
     "room."),
    ("*", "par Anokid Bnokid", "THE PILLOW",
     "{B} smothered {A} with a pillow last night, before the turning could finish, because {A} had asked {B} to do "
     "it that way. A week ago, when {A}'s breathing first went bad, {B_his} {A_rel} sat {B} down and explained it "
     "calmly: don't wait for a fever, don't look for a bite, because there won't be one, and do it before the change "
     "and not after. Last night the breathing went to a rattle, and {B} put one pillow behind {A}'s head and the "
     "other over {A}'s face. {B} told me {B_he} {B_was} ashamed for about an hour afterwards, and then {B_he} "
     "{B_was}n't, because it was the gentler way and it was {A}'s own choice. I've been sitting with {B} since, and "
     "I haven't been able to make {B_him} eat anything."),
    ("*", "par Anokid Bnokid", "A CANDLE ON THE SILL",
     "{A} turned quietly last night, and {B} ended it by candlelight. {A_He} didn't scream, but sat up in the dark, "
     "very straight, with {A_his} head tilted to one side and a low sound in {A_his} throat, and {B} knew that sound "
     "from the years on the road. {B} lit a candle and set it on the sill so that {B_his} {A_rel} would not be in "
     "the dark at the end, and then picked up the hatchet. This morning {B} told me about the candle before anything "
     "else. I think it was kind, I don't think {B} did anything wrong, and I'll say so to anyone in this camp who "
     "thinks different."),
    ("*", "chi Anokid Bnokid", "CARRIED OUT ONE LAST TIME",
     "{B} carried {A} out of the bunkroom at dawn and ended it under the old tree behind the kitchen, before {A} "
     "could turn all the way. {A} had been coughing for two days, ever since {A_he} searched a flooded basement for "
     "the medicine our raid hadn't brought home, and we all told ourselves it was the damp. This morning {B} woke "
     "with {A}'s hand around {B_his} wrist, burning hot, and saw a fine gold dust on the pillow under {A}'s face. "
     "{B} didn't wake anyone. {B_He} lifted {A} the way {B_he} had lifted {B_his} {A_rel} a thousand times when {A} "
     "was small, carried {A_him} outside, and did what had to be done with the hatchet. We buried {A} before noon "
     "with the whole camp there. I led the raid that came home without that medicine, and {A} paid for it."),
    ("*", "chi Anokid Bnokid", "THE LULLABY",
     "{A} turned during the second verse of the lullaby {B} used to sing when {A} was small, and {B} finished the "
     "song before ending it. {A_He} had asked for it last night, hoarse and burning with fever, three days after "
     "breathing spores in a sealed storeroom we went back to search for food. {A} hummed along to the first verse. "
     "By the second verse the humming had become one high, thin note, and the room smelled of mushrooms. {B} sang to "
     "the end anyway and then did the other thing, with the knife. I was in the passage the whole time and heard all "
     "of it, and I still can't tell which part was worse. I'm sleeping on the floor of {B}'s room tonight, whether "
     "{B} wants me there or not."),
    ("*", "love Anokid Bnokid", "THE FARM THEY TALKED ABOUT",
     "{A} turned a little after midnight, and {B} ended it before {A} could hurt anyone. In the afternoon {B} had "
     "noticed that {A}'s sheets smelled of mushrooms, damp and earthy, and thought it was the laundry. {A} knew "
     "straight away. {A_He} took {A_his} own pulse with two fingers, looked at {B} and asked for the door to be "
     "shut. They talked for hours about nothing important, mostly about the farm {A} always wanted, with goats and a "
     "well and a fence {A_he} would build {A_himself}. When {A}'s voice started to go, {B} was the one who stayed in "
     "the room, because {A_he} had asked for that. I sat with {B} this morning and couldn't think of one useful "
     "thing to say, and {B} thanked me anyway. I keep wondering which of the places I sent {A} those spores came "
     "from."),
    ("*", "love Anokid Bnokid", "THE LETTER AFTER",
     "{B} ended it for {A} at dawn, and afterwards found the letter {A} had written while {A_he} could still hold a "
     "pencil. {A} started coughing after searching a sealed basement for the bandages our last raid didn't bring "
     "home, and the fever came on yesterday afternoon. {A_He} spent the evening at the table writing slowly, with an "
     "arm curled around the paper so {B} couldn't read it. Near dawn {A}'s breathing went to a click in the bunk, "
     "and {B} did it with the hatchet. The letter was under {B}'s pillow. {B} read it to me this morning: two lines "
     "that thanked {B} for doing it and said {A} wasn't scared. I sent {A} into that basement myself, and I have no "
     "right to the thanks in that letter."),
    ("*", "fri Anokid Bnokid", "ONE LAST HAND OF CARDS",
     "{A} turned in the middle of a hand of cards last night, and {B} put the cards down and ended it. {A_He} had "
     "known since the morning that the spores from Tuesday's search under the old garage had got in, and asked "
     "{B_his} {A_rel} for one more game before dark, with the grubby deck that is missing the nine of clubs. {B} "
     "lost on purpose. {A} noticed, said so, and laughed, and the laugh turned into a clicking in {A_his} throat. "
     "{B} laid the cards face up on the blanket in a neat pile and picked up the knife {B_he} had kept under the "
     "stool all evening. The deck stays with {B}, because nobody else will touch it. I'm the one who sent {A} under "
     "that garage."),
    ("*", "fri Anokid Bnokid", "THE REST OF US WERE SENT AWAY",
     "{B} stayed with {A} through the night and ended it near dawn, while the rest of us slept in the far barn. At "
     "dusk {B} asked me to move everyone to the barn for the night and wouldn't say why, and I did it, because {B} "
     "has never asked me for anything. {B_He} knew what {A}'s cough had become and would not let anyone else be the "
     "one. {A}'s chest rattled for hours like dry reeds. Near dawn the rattle turned to a click, and {B} got up off "
     "the stool by the door, hands shaking, and did it. I did what {B} asked without a single question, and I still "
     "don't know if that was the right thing or only the easy one."),
    ("*", "Anokid Bnokid", "A MASK, FOLDED",
     "{A} turned in the tool shed last night, and {B} ended it this morning. {A_He} had worn a cloth mask on every "
     "search, but it wasn't enough, and when the cough started {A_he} moved into the shed and barred the door from "
     "inside. This morning {B} found the mask folded and pushed out under the door, with a note pinned to it that "
     "said only {B}'s name. Inside, the floor was scraped raw and {A} was throwing {A_himself} at the door. {B} "
     "pried the door open with a bar and ended it with the same bar. Then {B_he} went to dig, and I took a spade and "
     "went too, and {B} let me. I was the one who said a cloth mask was good enough."),
    ("*", "sib Anokid Bnokid", "THE DOG KNEW FIRST",
     "{A} turned last night, and {B} went into the room and ended it while the dog waited outside. For a week the "
     "dog had refused to go near {A}, and slept with its nose pressed to the crack under the door instead of on "
     "{A}'s bed as it always had. {B} understood what that meant before the rest of us did, because {B_his} {A_rel} "
     "had stopped eating and had been coughing every morning since the search of the old pump house. Last night the "
     "dog stood at the door and gave a long, thin whine, and {B} opened the door, went in and shut it behind "
     "{B_him}. I saw the dog keep away from {A} all week and thought nothing of it, and I should have."),
    ("*", "par Anokid Bnokid", "THE COAT BUTTONED TO THE NECK",
     "{B} found {B_his} {A_rel} in the field behind the camp at first light, already turned, and ended it there. For "
     "two days {A} had worn {A_his} old coat buttoned to the neck, even indoors, to hide the dark veins spreading up "
     "{A_his} throat, and none of us made {A} take it off. In the night {A} walked out of the bunkroom, maybe to "
     "spare us, maybe because it was already too late to choose. {B} followed the trampled grass from the door to "
     "the far fence and found {A} on {A_his} knees there, rocking and clicking. {B_He} said {A}'s name once and then "
     "did it with the hatchet. Nobody told me any of this until it was over, and I'm the one who should have made "
     "{A} open that coat."),
    ("*", "chi Anokid Bnokid", "NO ROPES, NO WATCHERS",
     "{B} ended it for {A} in the hay loft at first light, after {A} turned in {A_his} sleep. {A} knew the spores "
     "had got in during the search of the old cellar, and refused to be tied up or watched, because {A_he} wanted to "
     "stay {A_himself} for as long as there was anything of {A_himself} left. So {A} climbed up into the loft alone, "
     "and {B} sat at the bottom of the ladder all night listening to {B_his} {A_rel} breathe. Near dawn the "
     "breathing went loose and stopped, and then a clicking started. {B} climbed up with a sheet and a hammer, "
     "covered {A}'s face first, and then did the rest. I let {A} choose the loft, and I'd let {A} choose it again, "
     "but I should have been the one at the ladder."),
    ("*", "love Anokid Bnokid", "THE RING ON A STRING",
     "{B} ended it for {A} just before dawn, wearing the ring {A} had taken off {A_his} own finger the night before. "
     "When the cough turned wet last night, {A} pulled off the ring, put it in {B}'s hand, and told {B} plainly what "
     "the cough was and what {A_he} would be by morning. {B} hung the ring on a string around {B_his} neck and sat "
     "up with {A} all night. Just before dawn the sound from the bunk stopped being {A}'s voice, and {B} did what "
     "{A} had asked. {B} hasn't taken the string off since, and I've told the others not to ask about it. {A} "
     "breathed those spores on a search I sent {B_his} {A_rel} on, so I don't get to ask either."),
]
