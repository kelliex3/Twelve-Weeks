"""New pools for the clan journal (lore v3): Interrogation raids (raid.int.first.* the first one in a run, raid.int.* later ones)
and deaths from a raid wound left untreated on a day the raid came home short (fade.wound with a bound B, lone.wound with a
witness C). Rows are (scope, req, HEADLINE, body)."""

POOLS = {}

POOLS["raid.int.first.win"] = [
    ("W", "", "THE FIRST SAFE WE OPENED",
     "We opened a Scar safe at {map} today, on the first raid of this kind we have ever done. Every crew keeps a "
     "safe at the raid site, and the only way to find the other crew's is to catch some of their people and keep at "
     "them until one of them says where it is and how it opens, and then you hold the spot until the lock gives. We "
     "carried out a coil of good rope, two jars of salt, about forty arrows and a cloth bag of dried mushrooms that "
     "{medic} says the Scars use for pain. {A} and {B} did the questioning, because they are the two of us who don't "
     "flinch. On the drive home {A} asked us to stop the truck, got out and threw up at the side of the road, then "
     "climbed back in and asked {B} for water. {B} hasn't put the rifle down since we got back, not even in the mess "
     "line. I picked those two for it, so whatever it did to them is on me."),
    ("W", "", "FOUR DOG TAGS IN THEIR SAFE",
     "We broke open a Scar safe at {map} today, which is a kind of raid we had never done before. The sergeant had "
     "told us how it goes: both sides keep a safe somewhere at the site, and you catch the other side's people until "
     "somebody tells you where theirs is and how to get into it. Inside we found a pot of honey, a roll of clean "
     "linen, a bundle of arrows and four WLF dog tags on a string. {C} read the names out at the gate, and the "
     "sergeant knew two of them. Isaac came down and took the tags from us, and for a minute the whole yard was "
     "quiet. {A} was the one who made the prisoner talk, and tonight {A} sat on the end of {A_his} bunk digging the "
     "dried blood out from under {A_his} nails with a splinter. {B} brought {A_him} supper and an hour later carried "
     "the plate away full. Four of those tags were people like us, and the Scar we caught was a person too. I don't "
     "know what to do with that."),
    ("W", "", "{B} SAYS THANK YOU NOW",
     "We took a Scar safe at {map} today, the first one we have ever taken. The way it works is that you catch their "
     "people, make one of them tell you where the safe is and how it opens, and then you hold on until it does. "
     "Inside were three boxes of shells and a sack of flour. {B} did the questioning, and ever since, {B_he} {B_has} "
     "been strangely polite to everybody, saying please and thank you at the mess hatch to people {B_he} would "
     "normally walk straight past. When I asked if {B_he} {B_was} all right, {B} thanked me for asking and walked "
     "away. I'll ask again tomorrow, and the day after that."),
    ("W", "", "ANTIBIOTICS FOR {C}",
     "We opened the Scars' safe at {map} today and found antibiotics in it, a full strip of twelve, which is more "
     "than {medic} has seen in a month. It was our first raid of this kind. Both sides hide a safe at the site, and "
     "the side that catches enough of the other's people, and makes them say where it is and how it opens, gets to "
     "empty it. {C} has had a cut on {C_his} shin for days that went red and hot and started to smell, and {medic} "
     "had been talking about taking the leg off below the knee. At supper {C} swallowed the first two pills with the "
     "whole table watching. {A} did the questioning out there, and tonight {A_he} soaked both hands in a bucket of "
     "salt water until the water went pink, because {A_his} knuckles were split down to the white. I know what we "
     "did to get those pills. I'd do it again tomorrow for {C}, and I'm not proud of that."),
    ("W", "", "{B} GAVE THE PRISONER WATER",
     "We got into a Scar safe at {map} today, on our first raid of this kind, where you catch their people and get "
     "the place of the safe and the way to open it out of them. {B} was the one sitting with the prisoner, and "
     "instead of hurting anyone, {B_he} gave the Scar the water from {B_his} own canteen and talked quietly until we "
     "had what we needed. The safe held a hunting bow, a box of shotgun shells and enough dried venison for six "
     "days. When the sergeant heard about the canteen, {B} got shouted at in the yard for ten minutes and lost a "
     "night's rations. {A} slid half a bowl across the table to {B} at supper when the sergeant wasn't looking. Next "
     "time I'll take the sergeant's shouting myself, because {B} got that safe open for us without hurting anybody."),
    ("W", "", "{C} WANTS TO DO THE QUESTIONING",
     "We won our first Scar safe at {map} today, and now we know how this kind of raid works: catch their people, "
     "make one of them say where the safe is and how it opens, then stand over it until it does. We came home with "
     "nine tins of peaches and a jar of Scar ointment that smells of pine. Afterwards {A} asked to be left off the "
     "questioning next time, and {C} asked to be put on it. I'm more worried about {C}."),
    ("S", "", "THE WOLVES' SAFE",
     "We opened a Wolf safe at {map} today, the first time the Elders have sent us to take one. The Wolves keep a "
     "locked safe at the place we fight over, as we do, and the way to it is through their own people: we take them, "
     "and we keep them until one tells us where it stands and how it opens. Inside there were white pills in a brown "
     "bottle, rolls of clean bandage and tinned meat with the labels still on. {A} did most of the questioning. "
     "Tonight {A} washed in the sea off the landing for a long time, and when {B} brought a blanket down, {A} asked "
     "{B_him} to pray aloud because {A_he} could not remember the words. {B} prayed, and {C} and I stood with them "
     "on the stones. I asked the Elders for this raid, and I will answer for it at evening prayer tomorrow."),
    ("S", "", "SEED GRAIN FROM THE WOLVES",
     "Today at {map} we took the Wolves' safe, and it was the first raid of this kind for any of us. Each side "
     "guards a safe there, and you find the other one only by catching their people and making them say where it is "
     "and how to open it. The Wolves had filled theirs with seed grain, two sacks of it, and a tin of steel fishing "
     "hooks. {Cook} cried when the sacks came off the boat, because the grain in our sheds has gone soft and black. "
     "{B} took the answers out of the prisoners, and {B_his} right hand is swollen so badly that the ring finger "
     "will not bend. {A} has been carrying {B_his} bowl to the table for {B_him}. We will plant in two days, and I "
     "will not let myself think about what that grain cost."),
    ("S", "", "{C} IN THE PRAYER HOUSE",
     "We opened the Wolves' safe at {map} today, our first raid where the safe is found by catching their people and "
     "making them talk. It held bandages, a bone-handled knife and a sack of rice. {C} questioned the prisoner and "
     "has been on {C_his} knees in the prayer house since sundown. I will sit with {C_him} tonight whether {C_he} "
     "want{C_s} me there or not."),
    ("S", "", "{A} AND THE HIDDEN BLADE",
     "We took the Wolves' safe at {map} today, the first time we have fought this way. Both sides keep a safe there, "
     "and whoever learns where the other's is and how it opens, by catching the other side's people and making them "
     "talk, gets to empty it. One of the Wolves we were holding had a short blade tucked in a boot and opened {A}'s "
     "face with it from the ear to the corner of the mouth. {Medic} needed twenty-two stitches, and {A} will not be "
     "able to chew for a week, so {B} has been mashing fish with water for {A_him}. The safe held clean needles and "
     "thread, which was bitter to see after those stitches, and four tins of milk for the children. We should have "
     "searched that prisoner, and I was the one who said there was no time."),
    ("S", "", "{C} KNEW THE PRISONER",
     "We opened the Wolves' safe at {map} today, on the first raid where we had to take prisoners and get the safe "
     "out of them instead of fighting over a supply drop. One of the Wolves we caught had been born on our island "
     "and left it before the war, and {C} knew the face at once because they had pulled nets together as children. "
     "{C} sat down with the prisoner and talked about the old boats, and before long we knew where the safe was and "
     "how it opened, and nobody had laid a hand on the prisoner. The safe held lamp oil, two sacks of oats and a "
     "fishing net better than any of ours. The Elders asked {C} tonight what was said out there, and {C} told them "
     "everything except the prisoner's name. I am going to keep that name out of this book as well."),
    ("S", "", "AN ANSWER BOUGHT WITH FEAR",
     "We took a safe from the Wolves at {map} today, the first one, after catching their people and frightening one "
     "of them into telling us where it was and how it opened. It gave us a box of candles, a jar of salt and a bag "
     "of dried beans. {B} held the knife during the questioning and has not eaten since, though {A} keeps putting "
     "food in front of {B_him}. Tomorrow I am taking {B} out on the boats, where {B_he} can work with {B_his} hands "
     "until {B_he} {B_is} hungry again."),
]

POOLS["raid.int.first.loss"] = [
    ("W", "", "{A} TOLD THEM",
     "The Scars opened our safe at {map} today, on the first raid of this kind we have ever done, and they could do "
     "it because {A} told them how. This kind of raid works both ways: we keep a safe at the site and so do they, "
     "each side goes after the other's people for the answers, and whoever gets them first empties the other's safe. "
     "The Scars caught {A}, who is one of three of us who know how ours opens. {A_He} came back to the trucks with "
     "two fingernails torn off {A_his} left hand and said it before anyone could ask: \"I told them. I'm sorry, I "
     "told them.\" We lost eleven days of tinned food and every bandage we had. {B} wrapped {A_his} fingers in the "
     "truck and held {A_his} head against {B_his} shoulder the whole way home. I'm the one who decided who would "
     "know the lock, so this is my mistake, not {A}'s."),
    ("W", "", "QUESTIONED BY OUR OWN",
     "We lost our safe to the Scars at {map} today, the first time we have raided this way. The idea is simple "
     "enough: each side has a safe there, and you catch the other side's people until someone tells you where theirs "
     "is and how it opens. They caught {A}, {B} and {C}, and one of them must have talked, because the Scars got "
     "ours open and emptied it. Tonight the sergeant put the three of them in separate rooms and questioned them one "
     "at a time for two hours, the same way the Scars must have done. {B} came out with a bloody nose from the "
     "sergeant's ring and went straight to bed without washing the blood off. All three say they told the Scars "
     "nothing. I stood outside those doors and let the sergeant do it, and I'm ashamed of that."),
    ("W", "", "{A} KEPT QUIET",
     "The Scars got into our safe at {map} today, the first time we have fought over safes instead of supplies. They "
     "caught {A} and wanted to know how ours opened, and when {A} wouldn't tell them, they broke {A_his} kneecap "
     "with a hammer. Somebody else they caught must have talked. {Medic} says {A} won't put weight on that leg for "
     "weeks, and only if the bone sets straight. I'm going to make sure the whole camp knows {A} kept quiet."),
    ("W", "", "{B} TALKED TO SAVE {C}",
     "The Scars emptied our safe at {map} today, on our first raid of this kind, and {B} is the one who told them "
     "how to open it. On these raids each side guards a safe, and the people you catch are how you find the other "
     "one. The Scars had caught {B} and {C} together, and when {B} would not talk, they started on {C} instead and "
     "took the top of {C_his} left ear off with a knife. {B} gave them the lock after that. {Medic} closed the ear "
     "tonight with seven stitches, and {C} kept telling everyone in the infirmary that {B} did the right thing, loud "
     "enough for the whole corridor to hear. Some of the camp aren't so sure, because we lost a week of food and the "
     "last of the painkillers. We go out tomorrow for painkillers, and I'm taking {B} with me so nobody in the yard "
     "gets the chance to start on {B_him}."),
    ("W", "", "TWO STORIES, ONE SAFE",
     "We lost our safe to the Scars at {map} today, and it was the first raid where the fight was over safes. Both "
     "sides keep one at the site, both sides go after each other's people to learn where it is and how it opens, and "
     "today the Scars learned first. They had caught {A} and {B} for a while, and each of them now says the other "
     "one talked. At supper {A} threw a full tray at {B}, and {B} jumped across the table at {A}, and {C} had to put "
     "both of them on the floor before anybody pulled a knife. {A} has a split lip from it and {B} has a cut over "
     "the eye that needed four stitches. One of them is lying to me, and I can't tell which, and I hate this kind of "
     "raid already."),
    ("W", "", "NOT A MARK ON {A}",
     "The Scars opened our safe at {map} today, on our first raid where each side hunts the other's people to find a "
     "way into the other's safe. They caught {A}, and {A_he} told them how ours opens before they had laid a finger "
     "on {A_him}, so {A_he} came home without a mark. {B} keeps looking at {A_his} clean hands across the supper "
     "table. I can't blame {A} for being scared, and I still do. Fuck."),
    ("S", "", "{A}'S FINGERS",
     "The Wolves opened our safe at {map} today, on the first raid we have fought this way. Each side has a safe at "
     "the raid site, and each side hunts the other's people to make them tell where it is and how it opens. The "
     "Wolves caught {A} and broke three fingers on {A_his} right hand one at a time, and the bones of two came "
     "through the skin. {A} told them how to open it after the third. {Medic} pushed the bones back in and splinted "
     "them with reeds, while {B} held {A} down and sang the morning prayer into {A_his} ear so {A_he} would have "
     "something to hold on to. We lost the dried fish for nine days and the oil for the lamps. Afterwards {A} told "
     "me the whole truth and asked me to wait until morning, because {A_he} wanted to go to the Elders {A_himself} "
     "with the hand bound up. I will wait, and I will stand beside {A_him} when {A_he} go{A_es}."),
    ("S", "", "WHAT {B} GAVE AWAY",
     "We lost our safe to the Wolves at {map} today, the first time we have fought over safes. They catch our people "
     "to learn where ours is and how it opens, and we try to do the same to them, and today they were quicker. They "
     "held {B} until {B_he} told them, and {B} has not tried to hide it. {B_His} face is cut open along the jaw and "
     "{B_he} cannot close {B_his} mouth all the way. Tonight at supper {B} gave {B_his} whole bowl to the children's "
     "table and stood at the back of the hall while they ate. {A} took half of {A_his} own bowl to {B} afterwards, "
     "and {B} would not take it until {A} put the spoon in {B_his} hand. We lost the salt fish that was meant to "
     "carry us to the end of the week. Tomorrow I will bring that fish back from somewhere, and {B} will be in the "
     "boat with me."),
    ("S", "", "THE WOLVES WERE QUICKER",
     "The Wolves found and opened our safe at {map} today, on our first raid where each side catches the other's "
     "people to learn the way into a safe. They caught {C} and cut a deep line across {C_his} palm before {C} told "
     "them. {Medic} sewed the hand with fourteen stitches. We have three days of fish left, and I am the one who has "
     "to tell the Elders."),
    ("S", "", "{A} THREW {C}'S NET IN THE SEA",
     "The Wolves opened our safe at {map} today, on the first raid of this kind, where both sides keep a safe and "
     "fight over the people who know how to open them. They took {B} and {C}. {B} came home with {B_his} nose broken "
     "flat and both eyes swollen shut and swears {B_he} told them nothing, and I believe {B_him}. {C} came home with "
     "a split lip and went to the Elders straight away to say that {C_he} had told them. When {A} heard, {A_he} went "
     "down to the drying racks, pulled {C}'s fishing net off the poles and threw it off the landing into the sea. "
     "{C} waded in after it in {C_his} clothes and spent the evening on the shore picking the weed out of it. I did "
     "not stop {A}, and I should have."),
    ("S", "", "NOBODY KNOWS WHO TALKED",
     "We lost our safe to the Wolves at {map} today, on the first raid where we had to guard a safe of our own while "
     "they hunted our people for the way into it, and we hunted theirs. Several of ours were caught, {A} and {B} "
     "among them, and none of them will say they talked. {A} has a burn the width of a hand on the inside of {A_his} "
     "forearm, the skin gone and the flesh underneath wet and red, from something hot they held there. At evening "
     "prayer the Elders said that whoever talked has carried enough, and should be left to the Prophet's mercy. {B} "
     "went from bed to bed afterwards asking each of them again. I told {B} to stop, and then I lay awake asking the "
     "same questions in my head."),
    ("S", "", "TWO TEETH FOR OUR SAFE",
     "{A} told the Wolves how to open our safe at {map} today, on our first raid where each side hunts the other's "
     "people to get into the other's safe. They had pulled two of {A_his} back teeth before {A_he} spoke. {A} has "
     "been spitting blood into a bowl all evening and won't let anyone else hold it. I am angry tonight, and none of "
     "it is at {A}."),
]

POOLS["raid.int.win"] = [
    ("W", "", "THE NAME OF THE PRISONER",
     "We opened the Scars' safe at {map} today and brought home salted fish, a handmade bow with a spare string and "
     "two boxes of rifle rounds. {A} did the questioning, and somewhere in it the prisoner told {A} a name, which "
     "Scars almost never give us. Since we got back {A_he} {A_has} said that name four or five times, at the trucks, "
     "in the mess line, once in the middle of a sentence about something else. {B} finally asked {A} to stop, and "
     "{A} looked at {B} as if {A_he} hadn't known {A_he} {A_was} doing it. The quartermaster logged the fish as "
     "eight days for the whole crew. I hope {A} sleeps tonight, and I hope I never learn that name myself."),
    ("W", "", "{B} BROKE A HAND",
     "We emptied the Scars' safe at {map} today, and {B} broke {B_his} right hand doing the questioning. {Medic} "
     "says it is the bone behind the little finger, the one people break when they punch something harder than their "
     "own hand, and has put it in a splint up to the elbow. The safe held two jars of honey and a sack of dried "
     "beans. {B} keeps asking me to write that it was worth it. I haven't decided yet."),
    ("W", "", "THREE TINS OF BEANS",
     "We opened the Scars' safe at {map} today and found three tins of beans in it, a carved wooden bird and a "
     "prayer written out by hand on a scrap of cloth, and that was everything. {C} had done the questioning out "
     "there, and when the lid came up and {C_he} saw what we had won, {C_he} kicked the empty safe so hard that "
     "{C_he} split the nail of {C_his} big toe. On the way home {C} held one of the tins in {C_his} lap and kept "
     "turning it over. {Cook} made the three tins into a soup for the whole crew tonight, and it came to four "
     "spoonfuls each. We have to go out again tomorrow, so somebody will have to do the questioning again, and I "
     "don't know who to ask."),
    ("W", "", "{A} WON'T STOP LAUGHING",
     "We got into the Scars' safe at {map} today and carried home a crate of shotgun shells, a sack of potatoes and "
     "three good knives. {A} did most of the questioning, and {A_he} {A_has} been laughing ever since, too loud and "
     "at things that are not funny, like the sergeant dropping a spoon. {B} took me aside behind the kennels and "
     "asked me to keep {A} off the next one. I've seen people laugh like that after a bad day and then not stop for "
     "a week. Tomorrow {A} stays in camp and helps the quartermaster count potatoes, whether {A_he} like{A_s} it or "
     "not."),
    ("W", "", "THE KIDS PLAYED PRISONERS",
     "We won the Scars' safe at {map} today, and by supper half the kids in camp had heard how. It held antiseptic, "
     "a bag of rice and a box of nails, and the quartermaster was happy with all of it. Then this evening I found "
     "four of the kids behind the east stand playing at the questioning, one tied to a pipe with a shoelace and the "
     "other three shouting \"Where is it? Where is it?\" into the tied kid's face. {C} was with me, and {C} is the one "
     "who did the real questioning today. {C_He} untied the shoelace, sent the kids to the mess hall and then stood "
     "there for a while winding the lace around {C_his} fingers. Somebody from that truck has been telling the story "
     "out loud where kids could hear, and tomorrow I'm going to find out who."),
    ("W", "", "NEW BOOTS FOR EVERYONE",
     "We emptied the Scars' safe at {map} today, and it was full of boots: eleven pairs, oiled and resoled, probably "
     "taken from people like us. The quartermaster laid them out in the yard and we tried them on by size. {C} has "
     "been walking around in socks with holes in both heels for two weeks, and {C_he} put the new pair on, walked up "
     "and down the yard twice and then sat down and laughed. {A} did the questioning today and wouldn't take a pair, "
     "so I put one under {A_his} bunk anyway. Tomorrow I'll check whether {A_he} {A_has} worn them."),
    ("W", "", "ISAAC SHOOK {A}'S HAND",
     "We opened the Scars' safe at {map} today, and it held the best haul we have had in a while: morphine in glass "
     "vials, a sack of flour and a jar of real coffee. Isaac heard about the morphine and came down to the east "
     "stand to shake hands with whoever had done the questioning. That was {A}, and {A} shook the hand, said thank "
     "you and went back to scrubbing {A_his} boots in the wash trough, because there was blood on the toes. Later "
     "{A} asked me, very quietly, if Isaac could send somebody else next time. {Medic} locked the morphine away and "
     "gave {B} the first vial tonight for {B_his} wrenched shoulder. I told {A} I'd ask, and I haven't, because I "
     "don't have anybody else who can do it."),
    ("W", "", "FOURTEEN DAYS OF FOOD",
     "We took the Scars' safe at {map} today, and the quartermaster counted it out as fourteen days of food for the "
     "whole crew. {A} did the questioning and slept in the back of the truck tonight instead of in the bunkroom. I "
     "went out to bring {A} in, but {A_he} {A_was} lying awake in the dark, so I sat in the cab with the door open "
     "until I heard {A_him} snoring. I'd give a few of those fourteen days to see {A} sleep in a bed."),
    ("W", "", "A BITE TO THE BONE",
     "We opened the Scars' safe at {map} today, but during the questioning one of the prisoners got {B}'s thumb "
     "between their teeth and bit down to the bone. {Medic} washed it out tonight, and the smell made {C} leave the "
     "infirmary. A human bite goes bad faster than almost anything, {medic} says, and if the redness climbs past the "
     "wrist by morning, the thumb comes off. {B} held {B_his} hand up in the air all evening because {medic} said it "
     "would slow the swelling, and kept it up even while eating with the other hand. The safe gave us a box of "
     "sealed bandages and three tins of condensed milk, so at least the bandages went straight onto {B}. I'll check "
     "that wrist myself at first light."),
    ("W", "", "THE PRISONER WAS A KID",
     "We got the Scars' safe open at {map} today, and the Scar who told us how was a kid, fifteen at the very most. "
     "{A} did the questioning, and on the drive home {A_he} kept telling us that the kid's voice hadn't finished "
     "breaking yet, as if we might not have noticed. The safe held smoked meat, a sling with a pouch of lead shot "
     "and a sack of oats. At supper {A} gave {A_his} meat to {C} without touching it. We needed what was in that "
     "safe, and I'd send {A} again tomorrow, and I wish I was somebody who wouldn't."),
    ("W", "", "READING GLASSES IN THEIR SAFE",
     "We opened the Scars' safe at {map} today and found, under the arrows and the dried fish, a pair of reading "
     "glasses in a tin case. The quartermaster has been squinting at the ration book for two weeks with {C} reading "
     "the numbers out, so we handed them over at the gate. They fit well enough, and the quartermaster read the "
     "whole ration book out loud in the yard to prove it. {B} did the questioning today and stood at the back "
     "through all of it, picking at the split skin across {B_his} knuckles. {B_He} smiled at the glasses, and "
     "stopped smiling when somebody in the yard asked how we got the Scar to talk. Tomorrow I'll tell the yard to "
     "stop asking {B} that."),
    ("W", "", "ONE GOOD NIGHT",
     "We opened the Scars' safe at {map} today, and it was the best thing to happen to this crew in a long time: a "
     "whole smoked deer cut into quarters, two jars of honey and a sack of cornmeal. {Cook} roasted one quarter "
     "tonight, and the smell brought people over from the west stand who don't even eat with us, and nobody turned "
     "them away. {B} ate three plates and fell asleep sitting up with the last one in {B_his} lap. {C} did the "
     "questioning today, and {C_he} ate too, slowly, getting up to wash {C_his} hands between plates. The rest will "
     "keep for six days if {cook} salts it properly. We needed one good fucking night, and we got one, and tomorrow "
     "we go back out."),
    ("S", "", "PILLS FOR AN ELDER'S GRANDCHILD",
     "We opened the Wolves' safe at {map} today, and it held a brown bottle of fever pills with twenty still inside. "
     "One of the Elders has a grandchild who has burned with fever for five nights and coughed until the child could "
     "not breathe, and {medic} ground the first pill into honey and got it down before evening prayer. By midnight "
     "the child was asleep and breathing quietly for the first time this week. {A} did the questioning out there, "
     "and when the Elder came to thank {A_him}, {A} would not let the Elder take {A_his} hands. {B} sat with {A} on "
     "the landing until late. We have nineteen pills left, and every one of them came out of a Wolf who did not want "
     "to give it up."),
    ("S", "", "THE GUNS WENT INTO THE SEA",
     "We emptied the Wolves' safe at {map} today, and half of what was in it was guns: two rifles, a pistol and a "
     "box of bullets. The Elders would not let them into the village, so after evening prayer {A} and I rowed them "
     "out past the south rocks and dropped them over the side one at a time. The other half was salt fish, lamp oil "
     "and a coil of rope, and that we kept. {B} had done the questioning, and {B_he} came down to the landing to "
     "watch us go, and when we came back {B} was still standing there with the lantern. {B_He} asked me if I thought "
     "the Prophet would have kept the rope. I told {B_him} I did not know, and I still do not."),
    ("S", "", "{B} PRAYED WITH SHAKING HANDS",
     "We took the Wolves' safe at {map} today and came home with rice, bandages and a jar of honey. {B} did the "
     "questioning, and at evening prayer {B_his} hands shook so much that {C} reached over and held them still until "
     "the last word. I will ask the Elders to let {B} work the nets tomorrow instead of coming out with us."),
    ("S", "", "{C} PULLED {A} OFF THE PRISONER",
     "We opened the Wolves' safe at {map} today, but {A} went much further with the prisoner than we needed, because "
     "the Wolf mocked the Prophet's name. {C} had to drag {A} away by the collar. When we got home {A} went straight "
     "to the prayer house and has been there all night on the bare floor, and the Elders have let {A_him} stay. The "
     "safe gave us three sacks of oats and a box of fishhooks. I should have been the one to pull {A} back, not {C}, "
     "and tomorrow I will tell {A} so."),
    ("S", "", "PEACHES FOR THE CHILDREN",
     "We won the Wolves' safe at {map} today and found six tins of peaches in it, among the dried meat and the "
     "bandages. Most of the children in the village had never tasted one, so the Elders had {cook} open two tins "
     "after prayer and give every child a slice. The smallest ones licked the syrup off their fingers and then off "
     "the table, and nobody stopped them. {A} did the questioning out there and stood by the door through all of it "
     "with {A_his} hands pulled up into {A_his} sleeves. Later {A} told me {A_he} had kept them hidden because the "
     "knuckles were still cut open, and {A_he} did not want the children asking. We have four tins left, and I want "
     "the children to have them before anyone else does."),
    ("S", "", "{B} LIED TO THE PRISONER",
     "We opened the Wolves' safe at {map} today, and we got the answer because {B} lied. {B} promised the Wolf we "
     "were holding that the prisoner could walk free in exchange for where the safe was and how it opened, and the "
     "Wolf believed it. We did not keep that promise, and I will not write here what happened instead. The safe held "
     "clean bandages, a jar of iodine and dried fish for six days. Tonight {B} asked an Elder whether a lie told to "
     "an enemy still counts against a soul, and the Elder took a long time to answer and then said it does. {B} has "
     "been at the prayer house since, and {C} brought {B} a blanket because the floor is stone. I asked {B} to tell "
     "that lie, so the Elder's answer is mine as well."),
    ("S", "", "ROPE AND NAILS FOR THE BOATS",
     "We opened the Wolves' safe at {map} today and found two coils of rope and a tin of copper nails, which is "
     "exactly what the boats need. {A} spent the whole evening on the landing nailing a new plank into the old skiff "
     "by lantern light. {C} did the questioning today and fell asleep by the fire before supper was served, and I "
     "let {C_him} sleep through it. I saved {C} a bowl, and I'll wake {C_him} for it at midnight."),
    ("S", "", "{A} WOULD NOT TAKE THE BLESSING",
     "We took the Wolves' safe at {map} today, and at evening prayer the Elders blessed what we brought home: sealed "
     "medicine, a sack of barley and two good knives. They called each of us up by name to be blessed with it, and "
     "when they called {A}, who had done the questioning, {A} stayed where {A_he} {A_was} on the bench. An Elder "
     "called the name a second time and then went on to the next one. After prayer {A} told me {A_he} could not "
     "stand in front of Her Light with the same hands, not tonight. {B} walked {A} home and sat outside the door "
     "until the lamp went out. I went up when they called me, and tonight I am not sure I should have."),
    ("S", "", "{A} CANNOT SPEAK",
     "We opened the Wolves' safe at {map} today, but during the questioning the prisoner got a foot free and kicked "
     "{A} in the throat. {A} could not breathe for a long moment, and since then {A_he} {A_has} not been able to "
     "make any sound above a whisper. {Medic} says {A_his} voice box is bruised and may take two weeks to come back, "
     "if it comes back properly at all. All evening {A} has been writing on a slate, mostly asking for water, and "
     "once to ask whether the safe was worth it. It held salted pork, a sack of flour and a crate of tallow candles. "
     "I wrote back that it was. I am not sure I told {A} the truth."),
    ("S", "", "{C} WALKS TALLER NOW",
     "We took the Wolves' safe at {map} today, and {C}, who has always been the quietest of us, did the questioning. "
     "The safe held dried figs, three rolls of bandage and a good fishing net. Since we got back {C} has been "
     "walking through the village with {C_his} head up, talking loudly at the drying racks and telling the younger "
     "fishermen how it was done. An Elder heard {C} at it and sent {C_him} to the prayer house to sit until supper. "
     "I liked {C} better quiet, and I think {C} did too."),
    ("S", "", "A CUP OF SUGAR",
     "We opened the Wolves' safe at {map} today, and among the bandages and the tinned fish there was a bag of white "
     "sugar. {B} carried a cup of it to the oldest Elder, who has not tasted sugar since before the Wolves came, and "
     "the Elder ate it slowly with a spoon and wept. {A} did the questioning and went to bed early. I want to bring "
     "the Elder more, and I hate what it costs."),
    ("S", "", "{B} WASHED {A}'S HANDS",
     "We opened the Wolves' safe at {map} today and brought home lamp oil, a sack of lentils and a tin of needles. "
     "{A} did the questioning, and when we got back {A_he} could not get the blood out from the creases of {A_his} "
     "knuckles however hard {A_he} scrubbed. {B} filled the basin from the well, sat {A} down and washed {A_his} "
     "hands slowly, one finger at a time, saying the evening prayer under {B_his} breath. Halfway through, {A} put "
     "{A_his} head down on {B}'s shoulder and cried, and {B} kept washing. The lentils will last us eight days. "
     "Tomorrow I am going to do the questioning myself, so that {A} can stay home."),
    ("*", "", "A TOOTH CAME OUT WITH ONE PULL",
     "We opened the {enemy}' safe at {map} today and found a small kit of tooth-pulling tools in it, pliers and a "
     "little mirror and a bottle of numbing drops. {C} has had a back tooth rotting for two weeks, with {C_his} "
     "cheek swollen up like a fist, and tonight {medic} used the drops and pulled it out with one pull at the "
     "kitchen table. {C} held on to the edge of the table so hard that a splinter went into {C_his} palm, and {C_he} "
     "told us afterwards that the splinter hurt more than the tooth. {A} did the questioning out there and sat in "
     "the doorway all evening with {A_his} hands pushed under {A_his} arms. The rest of the safe was beans and "
     "twine. I keep thinking it was worth it for the tooth alone, and that worries me."),
    ("*", "", "{A} WOKE UP SHOUTING",
     "We won the {enemy}' safe at {map} today, and it gave us four days of flour and a jar of lard. {A} did the "
     "questioning, and tonight {A} woke the whole room twice, shouting the same question {A_he} had asked out there. "
     "{B} dragged {B_his} blanket over next to {A}'s and stayed awake. I'll take the next questioning myself."),
    ("*", "", "SALT, TWINE AND A SACK OF BEANS",
     "We opened the {enemy}' safe at {map} today and brought home salt, a ball of strong twine, a sack of beans and "
     "a sewing kit with real steel needles. {Cook} spread everything out on the long table and counted it twice, "
     "then told us the beans and salt would last nine days if nobody went back for seconds. {B} did the questioning "
     "today, and all evening {B_he} sat under the lamp mending the torn knees of half the camp's trousers with the "
     "new needles, because {B_he} couldn't keep {B_his} hands still. {C} kept bringing {B} one torn pair after "
     "another just to keep {B_him} busy. I'm grateful to {C} for that, because I didn't know what else to do for "
     "{B}."),
    ("*", "", "{A}'S NOSE",
     "We took the {enemy}' safe at {map} today, but {A} broke {A_his} nose doing it, because the prisoner {A} was "
     "questioning jerked forward and butted {A} full in the face. {A}'s nose is bent flat to one side and both eyes "
     "have gone black, and tonight {medic} pushed it straight again with two thumbs while {B} held {A}'s head. The "
     "safe held dried meat for a week and a jar of salve, and {medic} used the salve on {A} first. {A} keeps "
     "touching the bridge of {A_his} nose to see if it is still crooked. Somebody should have been holding that "
     "prisoner still, and it was my job to make sure of it."),
    ("*", "", "SHOES FOR THE CHILDREN",
     "We opened the {enemy}' safe at {map} today and found five pairs of children's shoes in it, among the tins. "
     "Every child in {camp} came to try them on, and the two who got none cried until {C} promised them the next "
     "pair. {A} did the questioning out there, and {A} was the one who carried the shoes all the way home, tied "
     "together by the laces around {A_his} neck. I promised the same thing {C} did, so now I have to keep it."),
    ("*", "", "{B} DID NOT WANT THE PRAISE",
     "We opened the {enemy}' safe at {map} today, and it held enough medicine to fill the shelf in the sick room for "
     "the first time in weeks. When we got back, {leader} heard about it and asked who had done the questioning, and "
     "{B} had to step forward. In front of the whole camp {B} was praised, and stood there with {B_his} jaw tight, "
     "nodding in the right places. Afterwards {B_he} went behind the storehouse and threw up. I was the one who told "
     "{leader} that {B} deserved to be named, and I should have kept my mouth shut."),
]

POOLS["raid.int.loss"] = [
    ("W", "", "THEY CUT THEIR MARK INTO {A}",
     "The Scars opened our safe at {map} today, and {A} is the one who told them how. Before {A} talked, they cut "
     "two lines into {A_his} left cheek with a hooked blade, the same mark they cut into their own faces, running "
     "from the cheekbone down to the jaw. {Medic} stitched both lines tonight, nineteen stitches, and says they will "
     "heal raised and pale. We lost the antibiotics, the coffee and nine days of tinned meat. {A} asked for a "
     "mirror, looked once and gave it back, and then asked {B} to sit on {A_his} left at supper so people would see "
     "the other side of {A_his} face. The sergeant took {A} off watch for tomorrow. I'd have taken {A} off watch "
     "myself, but not for the reason the sergeant did."),
    ("W", "", "{B}'S HAND ON THE STEP",
     "We lost our safe to the Scars at {map} today, and {B} paid for it without giving them anything. They caught "
     "{B}, who knows how ours opens, and when {B} wouldn't tell them, they put {B_his} hand flat on a step and broke "
     "it with a rifle butt. Somebody else told them instead, and we don't know who. {Medic} thinks three bones are "
     "broken in the back of the hand. I don't know how to tell {B} that keeping quiet still counted for something."),
    ("W", "", "{A} USED TO MOCK TALKERS",
     "The Scars opened our safe at {map} today, and it was {A} who told them how. Not long ago {A} was the loudest "
     "voice in the mess hall about people who talk under questioning, and swore {A_he} would bite {A_his} own tongue "
     "off first. They held {A} down and cut the tendon behind {A_his} left knee, and {A_he} told them after that. "
     "Tonight {A} came to me on crutches and said it straight to my face, before I could hear it from anybody else. "
     "We lost six days of food and all our shells. I told {A} that coming to me took more than keeping quiet would "
     "have, and I don't know if I believe it."),
    ("W", "", "HALF BOWLS AND {A}",
     "We lost our safe to the Scars at {map} today, and by supper the whole camp knew that {A} was the one who "
     "talked. The quartermaster cut everyone to half bowls because the safe had held most of this week's tins. In "
     "the mess line people stepped out of the way when {A} came up, and one of the sergeant's patrol knocked {A_his} "
     "tray to the floor and called {A} a rat. {Cook} picked the tray up, wiped it, and gave {A} a full ladle in "
     "front of everybody, and the patrol left the hall. The skin on both of {A_his} forearms hangs in strips where "
     "the Scars held a pan from their fire against it, and the blisters broke open while {A_he} stood in the line. "
     "{B} sat next to {A} and ate with {A_him} so {A_he} wouldn't be alone at the table. I'm going to find the one "
     "who knocked that tray over, and make them pick up every crumb."),
    ("W", "", "{B} MAY LOSE THE EYE",
     "The Scars got our safe at {map} today. They caught {B} and drove a thumb into {B_his} left eye until {B} told "
     "them how it opens, and {medic} says the eye may never see again. {B} sat on the infirmary cot tonight with a "
     "wet cloth over it and asked me twice if {B_he} could still go out tomorrow. I said yes, just to get {B_him} to "
     "lie down, and that's a lie I'll have to take back in the morning."),
    ("W", "", "I GAVE {C} THE LOCK",
     "The Scars opened our safe at {map} today, and {C} told them how, using what I had shown {C_him} two days ago. "
     "I trusted {C} with the lock because {C_he} {C_is} quick, and I never thought the Scars would catch {C_him}. "
     "They did, and they pushed {C_his} hand into the hinge of a door and leaned on it until two fingers broke, and "
     "{C} gave them the lock before they could start on a third. At the trucks {C} told me straight away and kept "
     "repeating what {C_he} had said to them, as if I could take the words back. {B} splinted the fingers in the "
     "truck with two pencils and tape and kept asking if it was too tight. We lost eight days of food and the last "
     "of the morphine. I keep telling myself anybody would have talked, and it doesn't fucking help."),
    ("W", "", "{A} SAYS {A} TOLD THEM NOTHING",
     "The Scars got into our safe at {map} today, and nobody will admit to having talked. They caught {A}, and {A} "
     "swears to everyone that {A_he} told them nothing, and {B} believes {A_him} and has been saying so loudly in "
     "the yard. Tonight {C} found {A} in the showers with the water off, sitting on the tiles in {A_his} clothes, "
     "crying so hard {A_he} couldn't get up. {A_His} back is striped with welts from a belt buckle, and some of them "
     "are open. {C} came and got me instead of {B}, because {A} had been saying one thing over and over on that "
     "floor: that {A_he} {A_was} sorry. I'm not going to tell {B} tonight."),
    ("W", "", "THEY KEPT {A}'S FINGER",
     "The Scars opened our safe at {map} today, and we don't know who told them. They had {A} for a while, and when "
     "{A} wouldn't talk, they cut off the little finger of {A_his} right hand at the second joint and kept it. "
     "{Medic} trimmed the bone back tonight and folded the skin over the end, and {A} watched the whole thing "
     "because {A_he} wanted to see it done. We lost the batteries, the salt and six days of food. {C} has been "
     "sitting outside the infirmary ever since, sharpening the same knife. If {A} didn't talk, then somebody else in "
     "this crew did, and I'll find out who before we go out again, damn it."),
    ("W", "", "{C}'S ARM WITHOUT THE PILLS",
     "We lost our safe to the Scars at {map} today, and the antibiotics for {C}'s arm were in it. They caught {B} "
     "and burned the soles of {B_his} feet until {B} told them how to open it. {C}'s arm is red to the elbow tonight "
     "and {medic} has nothing to give. Tomorrow we go out for antibiotics, and I'm not coming back without them."),
    ("W", "", "{A} CAN'T REMEMBER",
     "The Scars opened our safe at {map} today, and {A} doesn't know whether {A_he} {A_was} the one who told them "
     "how. They hit {A} across the head with something heavy, and there is a split in {A_his} scalp four fingers "
     "long that {medic} shaved and closed with fourteen stitches. {A} remembers being caught and then remembers the "
     "truck, and nothing in between. {A_He} keep{A_s} asking {B} what {A_he} might have said, and {B} keeps "
     "answering that it doesn't matter, which only makes it worse. {Medic} wants {A} kept awake until midnight in "
     "case the skull is cracked, so {C} and I are taking turns talking to {A_him}. We lost every tin in that safe "
     "and the dog food too. I want to know, and I keep searching {A}'s face as if the answer is written there."),
    ("W", "", "{B} TOOK THE BLAME FOR {A}",
     "We lost our safe to the Scars at {map} today, and Isaac came down to the east stand tonight to find out who "
     "had talked. It was {A}, and {A} had told me so at the trucks, with the blood from {A_his} broken nose still "
     "running into {A_his} mouth. Before {A} could speak, {B} stepped forward and said it was {B_him}. Isaac looked "
     "at {B} for a long time, took {B}'s ration card for two days and left. Afterwards {A} wanted to go and tell "
     "Isaac the truth, and {B} took {A} by the arm and walked {A_him} away. We lost the coffee, the shells and a "
     "week of flour. I let {B} take it, and I'm not sure that was right, but I couldn't stand there and hand {A} "
     "over either."),
    ("W", "", "{B} SAT ON {A}'S BAG",
     "The Scars opened our safe at {map} today, and tonight {A}, who told them how, tried to leave camp. {A_His} "
     "wrists are rope-burned down to the raw flesh where they tied {A_him} to a pipe, and {A_he} had packed {A_his} "
     "bag anyway. {B} found the bag by the gate, sat down on it and refused to move until {A} came back for it and "
     "sat down next to {B_him}. They were still there at midnight when I went to bed. If {A} tries again tomorrow, "
     "I'll sit on that bag myself."),
    ("S", "", "{A} SAT AT THE SHRINE ALL NIGHT",
     "The Wolves opened our safe at {map} today, and {A} is the one who told them how. They tied {A}'s hands behind "
     "{A_his} back and held {A_his} head under a trough of water until {A_he} stopped kicking, three times, and "
     "after the third {A} talked. {A_His} chest still rattles, and {medic} sits {A} up whenever the coughing starts. "
     "At evening prayer {A} asked the Elders for penance in front of the whole hall. They sent {A} to sit before the "
     "shrine until dawn, and {B} took a blanket down at midnight and sat on the step outside so {A} would not be "
     "alone in the dark. We lost the lamp oil and the smoked fish meant for the end of the week. I will go down at "
     "first light and walk {A} home myself."),
    ("S", "", "THEY SHOT {B} THROUGH THE FOOT",
     "We lost our safe to the Wolves at {map} today, though not through {B}. {B} would not tell them how it opened, "
     "so they shot {B} through the top of the foot from close enough to burn the skin, and somebody else must have "
     "talked after that. {Medic} picked the bone splinters out by lamplight. {B} kept the secret and we lost the "
     "safe anyway, and I don't know how to say that to {B} in a way that helps."),
    ("S", "", "THE CHILDREN ASKED WHO TALKED",
     "We lost our safe to the Wolves at {map} today, and the children heard about it before we had even pulled the "
     "boats up. All evening they followed us around the village asking who had told, because they had heard the "
     "grown-ups asking it. {C} was caught out there and came home with {C_his} lip torn half away from the gum, and "
     "the children stared at {C} until an Elder sent them indoors. Nobody knows yet who told the Wolves. I made the "
     "children say the evening prayer with me so they would stop asking, but I am still asking it myself."),
    ("S", "", "WE FOUND {A} TIED TO A POST",
     "The Wolves opened our safe at {map} today, and when it was over we found {A} tied to a post where they had "
     "left {A_him}, with three fingers of {A_his} left hand broken backwards. {A} told us before we had even cut the "
     "ropes that {A_he} had given them the way into the safe. {B} cut {A} loose and carried {A_him} to the boats on "
     "{B_his} back because {A_his} legs would not hold. All the way across the water {A} kept saying the Prophet's "
     "name, and {B} kept answering with the next line of the prayer. We lost the salt, the barley and every bandage "
     "we had. I should have looked for {A} sooner, and I was busy counting what we had lost."),
    ("S", "", "NO OIL FOR THE LAMPS",
     "We lost our safe to the Wolves at {map} today, and the oil for the prayer house lamps was in it. {A} told them "
     "how to open it after they had cut {A_him} from the collarbone down to the ribs. Evening prayer was said in the "
     "dark tonight, and {A} knelt at the very back. I knelt next to {A_him} so {A_he} would not be alone back there."),
    ("S", "", "{A} LIED, THEN CONFESSED",
     "The Wolves emptied our safe at {map} today, and on the boat {A} told us {A_he} had told them nothing. {A_His} "
     "right ear is torn at the top where they twisted it until it ripped, and {medic} sewed it with six stitches. "
     "Then at evening prayer, halfway through the reading, {A} stood up and said in front of everyone that {A_he} "
     "had lied on the boat and had talked. {B} was sitting beside {A} and got up and left the hall, and came back "
     "ten minutes later and sat down again. We lost five days of food. I believed {A} on the boat, and I would "
     "believe {A} again, and I don't know what that makes me."),
    ("S", "", "THEY HUNG {B} BY THE WRISTS",
     "The Wolves opened our safe at {map} today, and {B} told them how after they had hung {B_him} by the wrists "
     "from a beam until both of {B_his} shoulders came out of their sockets. {Medic} put them back in tonight one at "
     "a time, with {C} and me leaning on {B}'s chest, and the sound of the second one going in made {C} turn away. "
     "{B} cannot lift either arm above the shoulder, so {C} has been feeding {B_him} with a spoon and wiping {B_his} "
     "chin. We lost the dried fish, the seed potatoes and a sack of rice. The Elders have not spoken to {B} yet. I "
     "am going to speak for {B} at prayer tomorrow, before they do."),
    ("S", "", "{C}'S JAW",
     "We lost our safe to the Wolves at {map} today, and it was {C} who told them how, after they broke {C_his} jaw "
     "with the stock of a gun. {Medic} tied it shut tonight with fishing line through the teeth. {C} can only drink "
     "broth through a gap at the side. I sat with {C} until {C_he} slept, and I am going back to sit with {C_him} "
     "again before dawn."),
    ("S", "", "THE ELDERS ASKED ME, NOT {A}",
     "The Wolves opened our safe at {map} today, and at evening prayer the Elders asked me, not {A}, why {A} had "
     "known how to open it at all. {A} had told the Wolves after they knocked out two of {A_his} front teeth, and "
     "{A_he} sat beside me in the hall with {A_his} mouth packed with cloth. I told the Elders the truth: I chose "
     "{A} because {A} never forgets anything, and I never thought the Wolves would take {A_him}. We lost eight days "
     "of fish and our only spare net. They told me to pray on it, and I have been praying on it since, and nothing "
     "has come."),
    ("S", "", "AN ELDER WASHED {A}'S FEET",
     "We lost our safe to the Wolves at {map} today, and {A} is the one who told them, after they had cut the soles "
     "of {A_his} feet open so {A_he} could not run. {B} and I carried {A} to the boats between us. Tonight the "
     "oldest Elder came to the sick house with a basin of warm water, knelt down and washed the cuts on {A}'s feet "
     "with a cloth, the way the Elders teach that the Prophet tended the sick. {A} cried through the whole thing and "
     "kept trying to pull {A_his} feet away, and the Elder kept holding them. We lost a week of food, and the "
     "children will feel it first. Tomorrow I am going to take the boats out myself, and I want {B} with me."),
    ("S", "", "THE CHILDREN COUGHED ALL NIGHT",
     "We lost our safe to the Wolves at {map} today, and the cough medicine for the children's house was in it. {B} "
     "told them how to open it after they had cut a long flap of skin off the back of {B_his} hand. All night we "
     "could hear the children coughing across the yard, and {B} kept getting up from {B_his} bed to go to them. {C} "
     "went over and sat with the children until they slept, so that {B} would lie still. I have asked the Elders for "
     "the fast boat tomorrow, and I will bring that medicine back."),
    ("S", "", "THE WOLF WHO SPLINTED {A}'S WRIST",
     "We lost our safe to the Wolves at {map} today. They caught {A}, and {A} told them how to open it after they "
     "broke {A_his} wrist, and then one of the Wolves splinted the wrist with two sticks and a strip of cloth before "
     "they let {A} go. {A} keeps asking me why they did it. {Medic} looked at the splint, said it was good work and "
     "left it on. The Elders teach that the Wolves are without Her Light, and tonight {A} asked me if that was true "
     "of the one who splinted {A_his} wrist. I did not have an answer for {A}, and I still do not have one."),
    ("*", "", "{A} OWNED UP",
     "We lost our safe to the {enemy} at {map} today, and tonight {A} went to {leader} before anyone could ask and "
     "admitted to telling them how it opens. {A_His} right hand is bandaged to the elbow, because they had nailed it "
     "to a plank through the palm before {A} gave in. As punishment {A} was put on the latrine pits for two days, "
     "and {B} picked up a second shovel and went with {A_him} without being asked. We lost six days of food and all "
     "our clean cloth. Tomorrow I'll dig with them too, because I chose who knew the lock."),
    ("*", "", "{B}'S BROKEN FINGERS",
     "We lost our safe to the {enemy} at {map} today. They caught {B} and bent {B_his} fingers back one by one until "
     "four of them snapped, and somebody talked, but it wasn't {B}. Tonight {B} can't hold a spoon, so {C} fed "
     "{B_him} supper. I'm proud of {B}, and it makes no difference to the food we lost."),
    ("*", "", "{C} CONFESSED AT MIDNIGHT",
     "We lost our safe to the {enemy} at {map} today, and all evening {C} was the loudest voice in {camp} saying "
     "that {A} must have talked. {A} hadn't even been caught, and spent the evening packing away what was left of "
     "the stores while people watched every move {A_he} made. At midnight {C} knocked on my door with {C_his} face "
     "wet and told me it had been {C_him}: they had held a blade to {C_his} eye and pressed until it bled into the "
     "lashes, and {C} had told them how ours opened. The cut runs from {C_his} eyebrow down onto the lid. I made {C} "
     "go and tell {A} tonight, and I stood in the doorway while {C} did it. {A} listened, then got up and put water "
     "on to boil for both of them. We lost five days of food, and I nearly let {A} take the blame for it, and that "
     "is the part that frightens me."),
    ("*", "", "NO MILK FOR THE LITTLE ONES",
     "We lost our safe to the {enemy} at {map} today, and the powdered milk for the children was in it, eight tins. "
     "{B} was the one who told them how to open it, after they stamped on {B_his} hand until two of the knuckles "
     "broke through the skin. {Medic} pushed the bones back and stitched the holes tonight, and {B} bit clean "
     "through the leather strap {medic} gave {B_him} to bite on. The little ones had water with a spoon of sugar in "
     "it at supper instead of milk, and the smallest one cried until {A} walked the child up and down the yard for "
     "an hour. {B} could hear it from the sick room. We have to find milk in the next two days, or the smallest ones "
     "will start losing weight we can't get back."),
    ("*", "", "{A} KEEPS CHECKING THE LOCKS",
     "We lost our safe to the {enemy} at {map} today, and {A}, who told them how to open it, has not slept since. "
     "Every hour {A} gets up and checks the lock on the storeroom door, though nobody outside {camp} could reach it. "
     "There are long cuts on {A_his} thighs from the questioning that open again each time {A_he} get{A_s} up. I'll "
     "take the storeroom key off {A} tonight."),
    ("*", "", "MENDING OUR SAFE",
     "We lost our safe to the {enemy} at {map} today, and they broke the hinge getting it open, so we carried it "
     "home with the lid hanging off. {A}, who told them how, sat up past midnight with {B}'s tools, bending the "
     "hinge back and fitting a new pin made from a nail. {A_His} left eye is swollen shut, and {A_he} had to work "
     "with {A_his} face nearly on the bench. {B} held the lamp for {A_him} and handed over each tool before {A} "
     "asked for it. {A} finished just before I went to bed, and the lid shuts properly again over an empty box. I "
     "want something in it by tomorrow night."),
]

POOLS["fade.wound"] = [
    ("W", "", "THE ARM {B} HELD OUT",
     "{A} died tonight, a few hours after we carried {A_him} back from {map} with a Scar bullet in the top of "
     "{A_his} right thigh. The bullet cut the big artery there, and {B} had a belt pulled tight around {A_his} leg "
     "before {A} even hit the ground, which is the only reason {A} lived long enough to reach the trucks. At the "
     "infirmary {medic} found the torn artery and tied it off, but by then {A_his} lips were grey and {A_his} hands "
     "shook too hard to hold a cup. What {A} needed was blood, and {B} has the same type. {B} rolled up a sleeve and "
     "held {B_his} arm out across the table, but we have no tubing and no clean needles left, so there was no way to "
     "get the blood from one of them into the other. The sleeve stayed rolled up all night, and when {A} died around "
     "eleven, {B} was still holding that bare arm out over the cot. I picked {map} this morning because it was "
     "close, not because anybody had seen medical supplies there, and we came home with one crate of tins. That was "
     "my choice, and {A} is the one who paid for it."),
    ("W", "", "THE DRILL AND NO LIGHT",
     "{A} died tonight, about four hours after we brought {A_him} home from {map}, and for the first two of those "
     "hours {A_he} seemed fine. A Scar hit {A_him} on the side of {A_his} head with a club during the raid, hard "
     "enough to dent the bone above {A_his} left ear, but {A} walked to the trucks without help and complained about "
     "the headache the whole drive back. After supper {A_he} said {A_he} wanted to lie down. When {B} tried to wake "
     "{A_him} an hour later, one of {A_his} pupils was huge and the other was a pinpoint. {Medic} says blood was "
     "pressing on the brain, and the only fix is a hole drilled through the skull to let it out. We have the drill, "
     "but the generator ran dry two days ago, and fuel was the main thing we went to {map} for. {Medic} tried by "
     "lamplight and could not see where to cut. {B} held the lamp the whole time, and afterwards went out to the "
     "yard and kicked the empty fuel drums until the sergeant dragged {B_him} away. I told everyone this morning "
     "that {map} would have fuel, and I said it like I knew."),
    ("W", "", "BREATHING FOR {A}",
     "{A} died tonight, five hours after we carried {A_him} out of {map} with a Scar arrow through the right side of "
     "{A_his} chest. The head of the arrow came out between {A_his} shoulder blades, and every breath made a wet "
     "sucking noise around the shaft. {Medic} cut the shaft off short and pushed a hollow needle between {A_his} "
     "ribs to let the trapped air out, and for about an hour {A} breathed easier and even asked for water. Then the "
     "lung started filling with blood. The only way to stop it was to open {A_his} chest, and nobody survives that "
     "while awake, and we have had nothing to put a person under for days. {B} lay down on the next cot, facing {A}, "
     "and breathed slowly and loudly so {A} would have something to follow. It worked until about one in the "
     "morning. I took us to {map} because I wanted a win to show Isaac, and we didn't even get that. Fuck."),
    ("W", "", "THE ROTTEN FLOOR",
     "{A} died tonight, four hours after we got {A_him} home from {map} with a hole through {A_his} hip. {A_He} fell "
     "through a rotten floor during the raid onto a length of rebar, and {A_his} pelvis broke where it went in. It "
     "bled inside, where {medic} could only reach by opening {A_him} up, and we have no surgical kit and nothing to "
     "make {A_him} sleep. {B} tied a bedsheet tight around {A_his} hips and held the knot for five hours. Two people "
     "warned me the floors there were rotten, and I still sent {A} in."),
    ("W", "", "HALFWAY THROUGH THE BONE",
     "{A} died tonight on the infirmary table, three hours after we brought {A_him} back from {map}, while {medic} "
     "was taking off what was left of {A_his} left arm. A Scar shotgun went off almost against {A_his} hand during "
     "the raid. Nothing was left of the hand except the thumb, and the forearm was torn open to the elbow, with "
     "splinters of bone sticking out of the meat. The arm had to come off above the elbow before it poisoned "
     "{A_him}, and we had nothing to make {A_him} sleep through it, not one vial, because the raid came home with "
     "two boxes of nails and a roll of cloth. Four of us held {A_him} down. {B} held {A_his} head and kept talking "
     "into {A_his} ear, and {A} screamed until {A_his} voice gave out, and about halfway through the bone {A_his} "
     "heart stopped. {Medic} says it was the pain and the shock together. {B} went on talking for a while after "
     "that. I had heard there was a hospital store at {map}, and I didn't check that it was still there before I "
     "took us. I held {A_his} legs while it happened."),
    ("W", "", "{B} HELD {A} UPRIGHT",
     "{A} died a little after midnight, about seven hours after we carried {A_him} back from {map}. A bullet went in "
     "under {A_his} chin and came out through {A_his} cheek, and it broke {A_his} jaw into pieces. By evening "
     "{A_his} tongue and throat had swollen so much that {A} could only breathe sitting up and bent forward, with "
     "blood and spit running into a bucket between {A_his} knees. {Medic} needed to cut a hole in {A_his} windpipe "
     "and put a tube in it, and we have no tubes. The empty barrel of a pen was the best anyone could find, and the "
     "hole kept filling with blood faster than {medic} could clear it. {B} held {A} upright from behind all evening, "
     "both arms around {A_his} chest, and was still holding {A_him} like that when {medic} said it was over. The "
     "medical crate at {map} was the reason we went, and I put {A} in the first four because {A} was the fastest "
     "runner we had. I wanted that crate so badly that I didn't think about anything else."),
    ("W", "", "{B} TORE UP THE BEDSHEETS",
     "{A} died tonight, about nine hours after we brought {A_him} home from {map} with burns over most of {A_his} "
     "back and both arms. A Scar firebomb broke against the wall beside {A_him} during the raid, and {A_his} jacket "
     "caught. By the time {B} had rolled {A_him} in the dirt and put it out, the skin of {A_his} arms was coming "
     "away in sheets with the sleeves. {Medic} says burns like that kill slowly, because the body leaks water "
     "through the raw skin until there is not enough left to keep the heart going. {A} needed saline in a vein and "
     "clean dressings every few hours, and we have neither, because we came home with two sacks of flour and nothing "
     "else. {B} spent the evening boiling water in the mess kettles and tearing bedsheets into strips, and {cook} "
     "kept the fire going without being asked. Near the end {A} stopped shaking, and {B} thought it meant {A_he} "
     "{A_was} getting better. I picked the raid that would feed us over the one that might have brought back "
     "medicine, and if it were this morning again, I think I would pick it again. That is what I can't get past."),
    ("W", "", "{A} WAS JOKING AT THREE",
     "{A} died at nine tonight, a few hours after we got {A_him} home from {map}, and when we pulled {A_him} out "
     "from under the stairs this afternoon, {A_he} {A_was} joking about it. A concrete staircase came down on "
     "{A_his} legs during the raid and pinned {A_him} for most of an hour, until {B} and two others got a jack under "
     "it. {A_His} legs were purple and swollen to twice their size, but {A} could still move {A_his} toes, and we "
     "all thought {A_he} had been lucky. {Medic} knew better. When the weight comes off crushed muscle, the muscle "
     "pours poison into the blood all at once, and the only thing that saves a person is a lot of clean fluid in a "
     "vein, fast, and we didn't have a single bag. {A_His} heart stopped while {B} was telling {A_him} about the "
     "card game at the end of the week. This morning I told the whole yard that {map} would be an easy day, and {B} "
     "was standing right there when I said it."),
    ("W", "", "TWO DAYS EARLY",
     "{A} died tonight, five hours after we brought {A_him} back from {map}. A Scar knife went in under {A_his} "
     "right ribs, twice, and opened {A_his} liver. {Medic} packed the wounds with the last clean gauze we had and "
     "pressed on them for an hour, but the gauze soaked through, and after that there was nothing to pack them with "
     "except boiled rags, which weren't enough. {B} couldn't stand to watch, so {B_he} sat on the floor outside the "
     "infirmary with {B_his} back against the door and flinched every time {A} cried out. We were meant to raid "
     "{map} on Thursday together with the sergeant's crew, and I moved it two days earlier because I wanted the "
     "whole haul for us. We came home with half a crate of tins, and {A} is dead."),
    ("W", "", "FOUR HOURS WITH TWO FINGERS",
     "{A} died tonight, about four hours after we carried {A_him} back from {map}, and for all four of those hours "
     "{B} had two fingers inside the hole in {A_his} neck. A bullet tore the side of {A_his} throat during the raid "
     "and opened one of the big vessels there, and pressing from outside didn't stop it, so {B} pushed {B_his} "
     "fingers into the wound and pinched it shut. That held. {Medic} needed fine thread and a clamp to tie the "
     "vessel off, and all we have left is the thick thread for skin, which tore straight through every time {medic} "
     "tried. Around ten {B_his} hand began to cramp. {B} asked me to hold {B_his} wrist steady instead of taking "
     "over, because {B} didn't trust anyone else's fingers in there, and I held it until the fingers started shaking "
     "and slipped. It was over in less than a minute. We went to {map} for medical supplies and came home with a box "
     "of batteries. I picked {map} over two other sites this morning, and I can't even remember why. Fuck."),
    ("W", "", "THE OFFICERS' PLASMA",
     "{A} died tonight, six hours after we brought {A_him} home from {map} without {A_his} left foot. {A_He} stepped "
     "on a trip mine during the raid, and it took the foot off at the ankle and filled {A_his} other leg with metal "
     "from the knee down. {B} had a tourniquet on {A_him} in seconds, and {medic} trimmed the stump and closed it, "
     "but {A} had already lost too much blood, and blood is the one thing we can't make or scavenge. Around midnight "
     "{B} went to the quartermaster and begged for one of the plasma bags kept back for the officers, and the answer "
     "was no. {A} died while {B} was walking back across the yard. I put {A} in early at {map} because {A} never "
     "hesitated, and I knew exactly what we had in the infirmary when I did it. In the morning I'm going to the "
     "quartermaster myself to ask why the officers' blood is worth more than ours."),
    ("W", "", "A BLADE OF GLASS",
     "{A} died tonight, three hours after we got {A_him} home from {map}. {A_He} went through a window during the "
     "raid, and a long blade of glass opened {A_his} arm from the armpit to the elbow and cut the artery inside. "
     "There is nowhere to put a tourniquet that high, and we had no clamps to tie the artery off. {B} scrubbed the "
     "infirmary floor afterwards for over an hour. We came home without the clamps we went for, and I chose who "
     "went."),
    ("S", "", "{B} SAID BOTH PARTS",
     "{A} died tonight, a few hours after we carried {A_him} back across the water from {map}. A Wolf dog caught "
     "{A_him} during the raid and tore open the inside of {A_his} thigh, and it would not let go until {B} drove a "
     "knife into its neck. The bite went down to the great vessel in the leg, and {medic} spent the whole boat ride "
     "home pressing on it with both hands. In the village {medic} needed clean linen to pack the wound and gut "
     "thread to close it, and the last of both had already gone on other wounds. We packed it with boiled sailcloth "
     "instead, and it bled through four times. {B} sat at {A_his} head and said the evening prayer with {A_him} over "
     "and over, and when {A} could no longer say the words, {B} said both parts. I told the Elders this morning that "
     "we would bring linen home from {map}. I was wrong, and {A} died for it."),
    ("S", "", "THE POPPY WAS FIRST ON THE LIST",
     "{A} died tonight, some hours after we brought {A_him} home from {map} with a Wolf knife wound low in {A_his} "
     "back. The blade went in beside the spine and cut the kidney behind it, and the bleeding stayed inside, where "
     "none of us could see it or press on it. {A} walked off the boat on {A_his} own feet. By evening {A_his} water "
     "was red and {A_his} belly was hard and swollen, and {medic} said that only cutting {A_him} open would find the "
     "bleeding, but that the pain of the knife would kill {A_him} first, because we have no poppy left to make "
     "{A_him} sleep. {B} washed {A_his} feet in warm water as the Prophet taught us, slowly, one and then the other, "
     "and went on washing them long after they were clean. The poppy was first on the Elders' list for {map}, and we "
     "came home without any. I asked the Elders to let us go today instead of waiting for the second boat, and in "
     "the morning I will tell them that."),
    ("S", "", "COUNTING BREATHS",
     "{A} died tonight, a few hours after we brought {A_him} back from {map} with a broken back. A stairway gave way "
     "under {A_him} during the raid, and {A_he} landed across a beam. {A_He} could not feel {A_his} legs, something "
     "inside kept bleeding, and we had nothing to take the pain away. {B} held {A_his} hands and counted {A_his} "
     "breaths aloud until there were none left to count. I chose {map} for today, so I will be the one to tell the "
     "Elders why."),
    ("S", "", "WAITING FOR THE LIGHT",
     "{A} died in the night, about nine hours after we brought {A_him} home from {map} with a Wolf bullet in {A_his} "
     "belly. The bullet went in beside the navel and stayed there, and {medic} said it had to come out that night, "
     "along with whatever it had torn on the way in. It was already dark when the boats came in, and we have no lamp "
     "oil left, because the lamp oil was part of the share we lost today. Candles were not enough to cut by, so "
     "{medic} decided to wait for first light, and {B} sat in the doorway of the healing house all night watching "
     "the sky over the water for it. {A} lasted until an hour before the light came. I argued for {map} at morning "
     "prayer because I was sure we would win it, and the Elders listened to me."),
    ("S", "", "THE FISHING LINE DID NOT HOLD",
     "{A} died tonight, a few hours after we got {A_him} home from {map} with {A_his} left forearm laid open. A Wolf "
     "knife did it during the raid, cutting down to the bone from the wrist halfway to the elbow. {Medic} tied off "
     "what could be tied, but there was no gut thread left for the deep vessels, so {medic} tried fishing line "
     "instead. The line was too stiff and cut through the vessel walls every time a knot was pulled tight, and the "
     "arm kept filling with blood again. {B} sat by the bed and rolled the leftover line back onto its spool, very "
     "neatly, then unrolled it and started over, again and again. We went to {map} for needles and thread and came "
     "home with a basket of dried fish. I chose the crew this morning, and I put {A} in it because {A} asked me to."),
    ("S", "", "SEVEN BROKEN RIBS",
     "{A} died tonight, about five hours after we brought {A_him} back from {map}. A wall came down on {A_him} "
     "during the raid and broke seven ribs on {A_his} right side, and the broken part of {A_his} chest sucked inward "
     "every time {A_he} breathed in. Blood was collecting in {A_his} chest around the lung, and {medic} said it had "
     "to be let out through a tube between the ribs. We have no tube and no needle long enough, and nothing for the "
     "pain either, so {medic} bound {A_his} chest tight with strips of net cloth to help {A_him} breathe. {B} sat up "
     "behind {A} on the bed so {A} could lean back against {B_him}, and stayed like that for hours, until {B_his} "
     "legs had gone numb and {A} had stopped breathing. I wanted the stores at {map} because the Elders had praised "
     "the last crew that took them. That is a shameful reason, and it is the true one."),
    ("S", "", "THE WOUND UNDER THE COLLARBONE",
     "{A} died tonight, about six hours after we carried {A_him} off the boat from {map}. A Wolf bullet broke "
     "{A_his} left collarbone and cut the vessel underneath it, in the one place where nobody can tie a cord around "
     "the bleeding. {B} pressed both thumbs down into the hollow above the bone all the way from {map} to the "
     "village, and in the healing house {medic} packed the hole with every piece of clean linen left, which was not "
     "much. Then we used shirts, and then the altar cloth from the prayer house, which an Elder brought down without "
     "being asked. {A} could still talk at sunset and asked {B} to look after {A_his} share of the nets. The packing "
     "soaked through for the last time a little before midnight. The Elders sent us to {map} for linen and medicine, "
     "and I chose to go this morning instead of waiting a day for the second crew, because I wanted it done. That is "
     "all the reason I had."),
    ("S", "", "HONEY AND CLEAN LINEN",
     "{A} died tonight, a few hours after we brought {A_him} back from {map} with Wolf shotgun pellets in {A_his} "
     "belly and groin. {Medic} dug out eleven of them, and the smell of torn gut filled the healing house. With "
     "linen to pack the holes and honey to keep them clean, {A} might have lasted until the bleeding slowed, and we "
     "came home with neither. {B} sang to {A} until the end, very badly, which made {A} laugh once. The day was my "
     "choice, and it was a bad one."),
    ("S", "", "AN OAR FOR A SPLINT",
     "{A} died tonight, a few hours after we brought {A_him} home from {map} with {A_his} right thigh bone broken "
     "clean through. The bullet that broke it pushed the jagged end of the bone out through the skin, and every time "
     "we moved {A_him}, the bone shifted and cut deeper into the meat around it. {Medic} needed a proper splint with "
     "a strap at the foot to pull the leg straight and hold the ends still, because a thigh that keeps moving keeps "
     "bleeding inside. We had nothing like that, so {B} broke an oar in half, and we tied {A_his} leg between the "
     "pieces with net cord. It was not enough. By evening {A_his} thigh had swollen to the size of a grain sack, and "
     "{A_his} skin had gone white and wet. {B} kept trying to warm {A_his} feet with {B_his} own hands, and when "
     "that did not work, put them inside {B_his} shirt against {B_his} stomach. We went to {map} because I was sure "
     "we could win it, and I said so in front of the Elders."),
    ("S", "", "{A} COULD NOT SWALLOW",
     "{A} died tonight, about seven hours after we brought {A_him} back from {map} with {A_his} face and throat "
     "burned. A Wolf firebomb burst at {A_his} feet during the raid, and {A} breathed in the burning air before {B} "
     "could pull {A_him} clear. On the boat {A} could still talk. By evening {A_his} lips had split, {A_his} voice "
     "had gone to a whisper, and {A_his} throat was swelling shut from the inside. {Medic} needed a hollow tube to "
     "keep the airway open and poppy to calm {A_him} while it went in, and we had neither. {B} sat {A} up against "
     "the wall and wet {A_his} lips with a cloth dipped in clean water, because {A} could no longer swallow. Near "
     "midnight {A} pulled at {B_his} sleeve and pointed at the door, wanting the prayer house, so we carried {A_him} "
     "there, and {A} died on the floor in front of the altar. I asked for this raid because the Elders said our "
     "share was falling behind, and I wanted them to think well of us."),
    ("S", "", "BEHIND THE KNEE",
     "{A} died tonight, a few hours after we got {A_him} home from {map}. A Wolf knife cut across the back of "
     "{A_his} right knee during the raid and opened the vessel that runs behind it. {B} tied a cord above the knee "
     "right there and kept it tight all the way home, but by the time {medic} could look at it, the leg below the "
     "cord had gone too long without blood. Loosening the cord brought the bleeding straight back, and without gut "
     "thread there was no way to close the vessel. {Medic} took the cord off and put it back on four times before "
     "{A} died. {B} untied it at the end, gently, and coiled it, and then went out to the boats and did not come in "
     "for supper. We had no thread because I chose fish over medicine raid after raid this week and told everyone it "
     "was the right thing."),
    ("S", "", "NO WAY TO REACH THE BULLET",
     "{A} died tonight, a few hours after we brought {A_him} back from {map} with a Wolf bullet deep in {A_his} "
     "groin. It bled slowly, a dark and steady seep, and {medic} could feel the bullet with a finger but needed long "
     "tongs to pull it out and reach the torn vessel behind it, and we have none. {B} knelt by the bed and held "
     "{A_his} hand in both of {B_his} own for three hours, then rang the prayer bell. I was the one who pushed for "
     "{map}."),
    ("*", "", "THE STAIRWELL",
     "{A} died tonight, about six hours after we brought {A_him} home from {map}. {A_He} fell down a stairwell "
     "during the raid and landed with {A_his} left side on the edge of a step, and something inside burst. On the "
     "way home {A} said {A_he} only felt winded. By evening {A_his} belly had swollen and turned a dull blue on the "
     "left, and {A_his} pulse was fast and thin under {B_his} fingers. {Medic} says it was the spleen, and the only "
     "cure is to open the belly and take it out. That needs good light, clean tools, blood to give and something to "
     "keep {A_him} asleep, and the raid was supposed to bring most of that home. {B} washed {A_his} face and hands "
     "every half hour, because {A} always hated being dirty, and when {A} died {B} was halfway through washing them "
     "again. I picked {map} because I thought we were stronger than we are."),
    ("*", "", "TWENTY-THREE NAILS",
     "{A} died tonight, about five hours after we got {A_him} home from {map}. A homemade bomb went off near {A_him} "
     "during the raid and drove nails into {A_his} legs, {A_his} belly and the side of {A_his} face. {Medic} pulled "
     "out twenty-three of them, one at a time, and every hole bled on its own, and we had dressings for maybe six. "
     "We used everything else we could find: shirts, a pillowcase, the cloth off the kitchen table. Some of the "
     "nails had gone into {A_his} belly too deep to reach, and that was where the real bleeding was. {B} counted the "
     "nails as they came out and lined them up on a tray, and after {A} died {B} kept counting them over and over "
     "and could not stop. We came home with almost nothing, and we only went to {map} at all because I wanted to "
     "show {leader} that we didn't need anyone's help."),
    ("*", "", "A NEEDLE LONG ENOUGH",
     "{A} died tonight, three hours after we brought {A_him} back from {map} with a knife wound just left of {A_his} "
     "breastbone. The cut was barely wider than a thumb and hardly bled, and {A} talked the whole way home. But "
     "blood was filling the sac around {A_his} heart and squeezing it, and by evening the veins in {A_his} neck "
     "stood out like cords and {A_his} lips had gone blue. {Medic} knew what it was and knew the fix: a long needle "
     "pushed up under the breastbone to draw the blood off. Our longest needle is about as long as a finger, and it "
     "didn't reach. {B} begged {medic} to try again, and then again, and the third time {medic} refused, and {B} sat "
     "down on the floor and pulled at {B_his} own hair. I said yes to {map} without asking {medic} what we were "
     "short of, and it would have taken one question."),
    ("*", "", "{B} HELD IT IN",
     "{A} died tonight, about eight hours after we carried {A_him} back from {map}. A sheet of torn metal opened "
     "{A_his} belly from one hip almost to the other during the raid, and part of {A_his} gut came out through the "
     "cut. {B} held it in with both hands and a folded jacket the whole way home, sitting in the back with {A_his} "
     "head on {B_his} knee. {Medic} washed the gut with the only clean water we had, pushed it back in and stitched "
     "the belly shut, but there were holes in the bowel that couldn't all be found, and we had nothing to fight what "
     "was already leaking into {A_him}. By ten {A} was shaking with fever and talking to people who weren't in the "
     "room. {B} answered for them, so {A} wouldn't be frightened. I decided this morning that we didn't need {medic} "
     "with us today, and {medic} might have closed {A_him} up out there before the dirt got in."),
    ("*", "", "BOTH LEGS",
     "{A} died a little after ten tonight, about six hours after we got {A_him} home from {map}. {A_He} fell from a "
     "roof edge during the raid and broke both legs, the right one above the knee and the left one at the shin, with "
     "the bone through the skin. A broken thigh bleeds inside, and the only way to slow it is to pull the leg "
     "straight and hold it there, and we had no splints, only broom handles and rope. {B} hung on to {A_his} right "
     "ankle and pulled for as long as {B_his} arms would last, and then {cook} took over, and then {B} again. {A_He} "
     "begged us to stop pulling because of the pain, and we had nothing to give {A_him} for it, so in the end we "
     "stopped. I promised everyone this morning that {map} would bring us medicine. It brought us nothing, and I "
     "keep telling myself that isn't my fault."),
    ("*", "", "{A} ASKED US TO STOP",
     "{A} died tonight, a few hours after we brought {A_him} back from {map} with a bullet in {A_his} hip that had "
     "gone on into {A_his} belly. {Medic} needed to open {A_him} up to find the bleeding, and we had nothing to put "
     "{A_him} to sleep. After the first cut {A} asked {B} to make it stop, {B} asked {medic} to stop, and {medic} "
     "did. I chose {map}, and I keep counting what else we could have gone for."),
]

POOLS["lone.wound"] = [
    ("W", "", "NOBODY ELSE TO SIT WITH {A}",
     "{A} died tonight, about five hours after we carried {A_him} back from {map} with a Scar bullet through both "
     "thighs. The one bullet went through the right leg and into the left, and both holes bled no matter how tight "
     "we bound them. {A} had no family here and had only been with us a few weeks, so it was {C} who sat with "
     "{A_him}, mostly because {C} had been the one to drag {A_him} back to the trucks. {Medic} said {A} needed "
     "blood, two or three bags of it, and the infirmary had none. {C} held a cup of water to {A_his} mouth every few "
     "minutes, even after {A} stopped drinking. When it was over {C} asked me for {A_his} family name, so it could "
     "go on the board, and I didn't know it. I sent {A} in at {map} without knowing that, and I still don't know it."),
    ("W", "", "THE ETHER WE TRADED",
     "{A} died tonight, a few hours after we got {A_him} home from {map} with {A_his} right arm hanging by muscle "
     "and skin. A Scar machete went into {A_his} shoulder during the raid and split the joint, and the big vessel "
     "that runs into the arm was cut too. {C} held the arm against {A_his} body all the way back to stop it "
     "swinging. {Medic} needed to put {A_him} under, take the arm off at the shoulder and tie the vessel, and there "
     "was nothing to put {A_him} under with and no strong thread. Last week the quartermaster traded our last bottle "
     "of ether for shells, on my say-so. {C} scrubbed {A_his} blood out of the truck bed afterwards, alone, by "
     "torchlight. I made that trade, and I knew what ether was for when I made it."),
    ("W", "", "THREE SQUEEZES",
     "{A} died tonight, about seven hours after we brought {A_him} back from {map}. A Scar shotgun blast caught {A} "
     "in the face during the raid, took most of {A_his} lower jaw and both eyes, and left {A} able to hear us but "
     "not see or speak. {Medic} cleaned what could be cleaned and packed the rest, but the bleeding from the back of "
     "{A_his} mouth ran down {A_his} throat, and we had to keep {A} on {A_his} side so {A_he} wouldn't choke on it. "
     "We had no morphine, so {A} felt all of it. {C}, who barely knew {A} and was only there because nobody else "
     "was, held {A_his} hand all evening and agreed on two squeezes for yes and one for no, because that was the "
     "only way they could talk. Near the end {A} squeezed three times, and {C} still doesn't know what that meant. "
     "We came back from {map} with nothing, and I sent {A} in at the start because {A} never complained about "
     "anything, and that is a fucking stupid reason to choose anybody."),
    ("W", "", "THE RAILING",
     "{A} died tonight, a few hours after we brought {A_him} back from {map} with an iron spike through {A_his} "
     "belly. {A_He} fell onto a railing during the raid, and {C} and the sergeant lifted {A_him} off it. We had no "
     "blood, no ether and no light to work by, so {medic} could only keep {A_him} warm. I sent {A} to {map} three "
     "days after {A_he} joined us."),
    ("S", "", "THREADS FROM A SHIRT",
     "{A} died tonight, a few hours after we brought {A_him} back from {map}. A Wolf knife went in under {A_his} "
     "left arm during the raid, between the ribs, and cut a vessel deep in the armpit. {A} came to the village only "
     "last month and had no one of {A_his} own here, so {C}, who had fought beside {A_him}, held the lamp while "
     "{medic} worked. Without gut thread, {medic} had to tie the vessel with threads pulled from a shirt, and each "
     "one broke. Afterwards {C} asked the Elders whether {A} could be buried among the families, and they agreed. I "
     "asked for {map} because it was the shorter crossing, and that is the only reason I had."),
    ("S", "", "THE FIRST ONE TO KNEEL",
     "{A} died tonight, about four hours after we brought {A_him} back from {map} with a Wolf bullet through {A_his} "
     "hip. The bone was shattered and bleeding inside, and without poppy {A} screamed every time we moved {A_him}, "
     "so {medic} never got the chance to look for the bleeding. {C} was the first to kneel and pray when it ended. I "
     "told the Elders this morning that we were ready, and we were not."),
    ("S", "", "THREE STRIPS OF LINEN",
     "{A} died tonight, just before midnight, five hours after we got {A_him} home from {map}. A Wolf dog knocked "
     "{A_him} down during the raid and tore at {A_his} face and neck before {C} could beat it off with a length of "
     "pipe. {A_His} cheek was torn open to the teeth, and the bite on the side of {A_his} neck kept seeping no "
     "matter how we pressed it. {Medic} said a clean packing of linen, changed often, might have held it until the "
     "vessel closed by itself, but we had three strips of linen and no more. {C} sat with {A} because {A} had nobody "
     "else, and kept changing the same three strips, washing each one in the basin and wringing it out while the "
     "next one soaked. The water in the basin was red by midnight. {A} came to us from the mainland only weeks ago, "
     "and I put {A_him} on the raid because we were short of hands. That was my reason, and it was not a good enough "
     "one."),
    ("S", "", "THE FLOODED BASEMENT",
     "{A} died tonight, about eight hours after we brought {A_him} home from {map}. During the raid {A} fell through "
     "a floor into a flooded basement and was held under by a fallen beam until {C} could get down there and lift "
     "it. {C} pushed the water out of {A_his} chest on the basement steps, and {A} coughed and breathed and even "
     "walked to the boat. By evening {A_his} breathing had turned wet and fast, and {A} was coughing up pink froth. "
     "{Medic} says the basement water was foul and went deep into {A_his} lungs, and that the medicine we went to "
     "{map} for might have held it back. {C} sat {A} up all night and kept beating on {A_his} back to help {A_him} "
     "cough. {A} had only been with us since the new moon. I let someone that new go in because I wanted the share, "
     "and I was not thinking about anyone in particular."),
    ("*", "", "THE TOURNIQUET",
     "{A} died tonight with {C} still holding the tourniquet, about five hours after we got {A_him} home from {map}. "
     "A blade opened the inside of {A_his} elbow during the raid and cut the artery there. {C} had tied it on above "
     "the elbow right there, but without clamps and fine thread {medic} could not close the artery, and each time "
     "the tourniquet came loose the bleeding started again. It was my call to go to {map}, whatever {C} keeps "
     "telling me about nobody being at fault."),
    ("*", "", "{C} STAYED WITH {A}",
     "{A} died tonight, about nine hours after we brought {A_him} back from {map}. {A_He} fell through a skylight "
     "during the raid and landed on the broken glass below, and one long piece went deep into the front of {A_his} "
     "thigh while another opened {A_his} belly just above the hip. {C} reached {A} first and left the glass where it "
     "was, and wrapped jackets around both wounds for the trip home. At {camp} {medic} had to take the glass out to "
     "close the wounds, and as soon as the big piece came out of the thigh, the bleeding came with it, faster than "
     "anyone could press. We had no clean dressings, so {C} tore up {C_his} own blanket. {A} had joined us not long "
     "ago and had nobody here, and {C} stayed by {A_him} until the end, then washed {A} and wrapped {A_him} in what "
     "was left of the blanket. I sent {A} in at {map} knowing it was {A_his} first raid, because I thought {A_he} "
     "would learn fast. That decision was mine and nobody else's."),
]
