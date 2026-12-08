"""Wave-4 clan lore text: the first short day and the 2nd/3rd short day in a row (hunger)."""
POOLS = {}

POOLS["short.first"] = [
    # ---- W (15) ----
    ("W", "", "THE QUARTERMASTER'S PENCIL",
     "The quartermaster crossed seconds off the board by the mess door tonight, because today's raid brought home "
     "less than half of what the FOB eats in a day. {A} read the board twice, then went to find {B}, who keeps the "
     "kids' ration list, and asked very quietly whether the kids would be cut too. {B} said not tonight, and maybe "
     "tomorrow. I'm going to make sure {B} doesn't have to write that cut down."),
    ("W", "", "A CARD PUNCHED IN THE SAME SLOT",
     "The mess line moved fast tonight, because our raid came home light and the ladle only went in once for each "
     "card. {A} watched {cook} punch {B}'s ration card and pour one flat spoonful of beans over a slice of bread. "
     "{B} has been on double shifts at the generator all week, and the spoonful is the same for everyone, so {B} ate "
     "it at the hatch in four bites and went straight back to work. One spoonful doesn't run a generator for twelve "
     "hours, so I've taken {B} off the second shift tomorrow and I'm standing it myself."),
    ("W", "", "A PADLOCK ON THE PEACHES",
     "Our raid came home short today, so the quartermaster moved the last case of tinned peaches into the store room "
     "and put a padlock on it. The QM says it is for a bad day. At supper {A} asked {B} how bad a day has to get "
     "before somebody opens that padlock, and {B} said {B_he} would rather not find out. Neither would I. Whether "
     "that case stays shut depends on what I bring home this week, not on the QM's key."),
    ("W", "", "KIBBLE BY THE COFFEE TIN",
     "The handlers started measuring the dog food with a coffee tin tonight and scraping the top flat with a knife, "
     "because our raid came home short and the kennel gets cut like everyone else. {A} saw {B} drop the heel of "
     "{B_his} own bread through the kennel wire and then bend down to tie a boot that was already tied. I saw it "
     "too, and I'm not going to tell the sergeant."),
    ("W", "", "TOMATOES THE COLOUR OF LIMES",
     "Tonight {B} walked the greenhouse rows behind the east stand with a lamp, pinching tomatoes that are still "
     "hard and green, because our raid came home short and the greenhouse is the only other food the FOB grows. "
     "\"Another week,\" {B} told the plants. {A} held the lamp and didn't point out that a week is a long time on half "
     "a bowl. Those tomatoes were meant to be a treat, not a plan, and my raids turned them into one."),
    ("W", "", "ISAAC ON THE RADIO",
     "Our raid came home short today, and by supper Isaac was on the FOB radio asking the kitchens for patience and "
     "the patrols to stay alert. {A} turned the volume down with one finger while he was still talking, and {B} kept "
     "stirring the pot as if that would thicken it. I'll say this for Isaac: he called it a thin day and didn't "
     "pretend it was anything else. The quartermaster has started calling it \"lean,\" which nobody likes. Isaac "
     "didn't name the crew that came home short, and he didn't have to, because everyone in that kitchen knew it was "
     "mine."),
    ("W", "", "SECONDS WAS A RUMOUR",
     "Someone chalked SECONDS on the mess slate months ago and nobody ever rubbed it off, and tonight, because our "
     "raid came back light, {cook} wiped it away with a wet sleeve. {A} and {B} ate at the far end of the long "
     "table, slowly and in time with each other, so that neither would finish first and have to watch the other eat. "
     "When they were done, {B} wrote SECONDS back on the slate in small letters in one corner. {Cook} left it there, "
     "and so did I, because I want it to be true again by the end of the week."),
    ("W", "", "THE BACK ROW WAS NOT THERE",
     "{A} noticed today that the quartermaster had pulled the front row of tins forward on the store shelves to hide "
     "the empty space behind them. {B} tried to straighten one of the tins to be helpful, and the whole row looked "
     "worse. I brought home six tins today when we needed twenty, so that old shop trick is the QM covering for me."),
    ("W", "", "PACKS THAT BOUNCED",
     "Our raid came home short today, and the whole yard could hear it as we came through the gate, because the "
     "packs bounced on our backs. {A} knew that sound from the far side of the yard and came running anyway. There "
     "was nothing in them but a coil of wire, a dented canteen and seven tins. {B} carried the packs into the "
     "kitchen and turned them out on the table one after another, as if shaking them might find more. Two of the "
     "crew apologised to me on the benches, which is bullshit, because I chose where we went. Tomorrow we go further "
     "out, somewhere nobody has picked over."),
    ("W", "", "BREAD IN QUARTERS",
     "{Cook} cut the loaves into quarters tonight instead of thirds, in front of the whole line with a long knife so "
     "nobody could argue about the size, because the raid brought home enough flour for thirty loaves when we needed "
     "forty. {A} took a quarter and ate it standing at the hatch. {B} took a quarter and put half of it in a jacket "
     "pocket, and an hour later I saw {B} give that half to one of the kids in the bunk room. That half was {B}'s "
     "whole supper, and I'm the reason it had to stretch that far."),
    ("W", "", "THE DOGS CUT BY A THIRD",
     "The dog handlers agreed at the kennel gate today to cut the dogs by the same third as the rest of the FOB, "
     "because our raid came home short. {B}, who handles the two youngest dogs, tried to give them {B_his} own bread "
     "to make up the difference, and the sergeant ordered {B} to eat it. The sergeant stood there until {B} had "
     "swallowed the last of it, and the youngest dog cried at the wire all evening. {A} found the last hardtack in "
     "{A_his} pocket, snapped it in half and held the bigger piece out to {B}, who had not eaten since morning. {B} "
     "ate it and then pushed the crumbs through the wire to the dogs. The dogs track for the patrols, and the "
     "patrols keep the wall, so this is one more thing that rides on tomorrow's raid."),
    ("W", "", "A BLUE SQUARE ON THE CARD",
     "The quartermaster stamped every ration card tonight with a square of blue ink that says SHORT, after our raid "
     "came back with about half of what the FOB eats. {A} turned {A_his} card over and over at supper as if the "
     "stamp might rub off. {B} laughed once and put {B_hers} away. That stamp is about my raid, and I'm going to see "
     "it on every card in the line until I bring home enough to stop it."),
    ("W", "", "THE BIG POT",
     "{Cook} put supper in the biggest pot in the kitchen tonight, so the line would see it steaming and not see how "
     "little was in it, because our raid came home with a third of what the FOB needs. It was mostly water, onion "
     "skins and an old ham bone. {A} thanked {cook} with a straight face because the trick was kind, and {B} went "
     "back through the line for the onion skins at the bottom. Everybody knew it was a trick, and everybody played "
     "along. I took the last bowl in the line tonight, and I'll keep taking the last bowl until we come home with a "
     "full share."),
    ("W", "", "CHALK SPOONS ON THE BUNK DOORS",
     "{B} drew a chalk spoon on the door of every bunk room tonight and ticked each one off when the whole room had "
     "eaten, because the bowls are so small after today's short raid that someone could easily be missed. {A} took "
     "the chalk and added two more, one on the kennel gate and one at the bottom of the stairs to the wall watch, "
     "because the sentries always eat last and get the bottom of the pot. By midnight every spoon had a tick except "
     "the wall watch. I carried the last two bowls up those stairs myself, and they were half full."),
    ("W", "C", "THE LADLE AND THE LAST BOWL",
     "Today was the first day our raid came home short, and {C} had the kitchen tonight with a pot half its usual "
     "size. {C} filled {A}'s bowl, then {B}'s, then stood looking at the ladle for a while before putting less than "
     "half of it in {C_his} own. \"Eat slowly,\" {C} told the table. \"It feels like more.\" When {C} sat down, {A} "
     "tipped a spoonful from {A_his} bowl into {C}'s, and {B} did the same without looking up. We came back with "
     "nine tins today when the FOB needed thirty, and I picked where we went."),
    # ---- S (15) ----
    ("S", "", "THE BOATS RODE HIGH",
     "The raid came home with half a share today, and the fishing boats rode high in the water when they came in, so "
     "the village had two empty holds on the same day. Every child on the shore knows what a high boat means. {A} "
     "watched the gulls turn away from the boats before they even reached the landing, and {B} went down anyway and "
     "carried the empty baskets up the hill so the fishermen would not have to walk through the village with them. "
     "One thin day is not hunger, and I said that to everyone at supper, more times than I needed to."),
    ("S", "", "A THINNER LOAF AT THE LONG TABLE",
     "The loaf on the long table was cut with the same prayer as always tonight, but the slices were so thin you "
     "could see light through them, because the raid came home with one sack of flour instead of three. Nobody asked "
     "for more. {A} watched {B} eat the crust last and press every crumb on the table into {B_his} palm to lick it "
     "clean. The baker cut those slices, but I decided how much flour came home."),
    ("S", "", "ACORNS IN THE OLD BUCKET",
     "Our raid came home short today for the first time, and before supper an Elder brought a bucket of acorns into "
     "the hall and showed the young ones how to crack and wash them. \"The Prophet ate worse than this,\" the Elder "
     "said, but did not sound sure of it. {A} and {B} sat at the grinding stone cracking shells until their thumbs "
     "were black, and the bitter smell filled the hall. The Elder had that bucket ready in the store, so the Elders "
     "expected this day before I did. Tomorrow we wash the meal twice in ash water to take out the bitterness, and "
     "tomorrow's raid has to bring home flour."),
    ("S", "", "KELP, WASHED FOUR TIMES",
     "Supper tonight was kelp broth, because the raid came home light and the Elders want the store to last. {B} "
     "washed the kelp in four buckets to get the sand out, and {A} chopped it fine and stirred it in with "
     "yesterday's fish bones. It tasted of the sea and very little else, and everyone ate it. I ate mine last, after "
     "the children, because I brought home the short share."),
    ("S", "", "THE BLESSING RAN LONG",
     "The Elder's blessing before supper ran longer than usual tonight, as if the words could fill the bowls, "
     "because the raid brought home half the food we needed. {A} opened one eye halfway through and found {B} "
     "already looking at the pot with both eyes open. The prayer ended, and the ladle went round once and not twice. "
     "I asked Her Light for a full share tomorrow, and then I went to look over the crew's boots and blades, because "
     "I don't think asking is enough."),
    ("S", "", "TWO WHISTLES FROM THE ROCKS",
     "The raid came home short today, and in the afternoon the lookout on the rocks whistled twice, which means the "
     "boats are in with no catch. The sound went through the village and people stopped what they were doing. {A} "
     "was already pulling on boots to go down and help drag the boats up, and {B} lit the second lamp for a long "
     "evening of mending nets. The store can carry us through one empty tide and one short raid, but not two of "
     "each. Tomorrow I'm taking our strongest people on the raid and leaving the nets to the old ones."),
    ("S", "", "CRAB, ONE EACH, NO CLAW",
     "Supper on our first short day was one small crab each, with the claws saved for tomorrow's broth. {B} cracked "
     "{A}'s shell for {A_him}, because the nets had cut up {A_his} hands all morning and the shell kept slipping out "
     "of them. The meat was the size of a thumbnail, and they chewed it for a long time. The raid that came home "
     "light today was mine."),
    ("S", "", "ONE LOAF AMONG TEN",
     "Today our raid came home short, and {B} had to cut the loaves for supper into twelve pieces instead of eight. "
     "At the table an Elder told the old story of the Prophet who divided one loaf among ten and found it enough, "
     "and the children loved it. {B} listened with {B_his} jaw tight, because {B} had just cut those loaves and knew "
     "exactly how thin the pieces were. {A} pushed {A_his} own piece across to {B} under the table, and {B} pushed "
     "it back. I brought that thin share home, and I could not look at {B} while {B_he} ate."),
    ("S", "", "EMPTY NETS, GOOD MENDING",
     "The nets came up empty today and the raid came home short, so {A} spent the whole evening mending nets that "
     "didn't need it. {A} sat on the landing with a bone needle and tarred cord, going over knots that were already "
     "sound, because sitting still meant thinking about supper. {B} sat down at the other end of the same net and "
     "mended toward {A} until their hands met in the middle. I told them to rest, and they said they would after "
     "this piece. I'd rather they mended all night than lay awake hungry, so I let them."),
    ("S", "", "A LINE IN THE CLAY",
     "There is a line scratched on the barley jar in the storehouse where the grain stood last week, and tonight, "
     "after the raid came home short, the grain was a full hand below it. {A} noticed first and put a finger in the "
     "gap. {B} said clay jars shrink when they dry out, and {A} laughed so hard {A_he} had to sit down on the step. "
     "I didn't laugh, because I scratched that line myself."),
    ("S", "", "GULL AND KELP",
     "{B} brought down a gull with a sling this afternoon and plucked it on the steps of the hall, because our raid "
     "came home short and there was nothing for the pot but kelp. {A} found a pot big enough, and the two of them "
     "boiled it with the kelp until dark. It tasted of fish and was so tough it made our jaws ache, and it was gone "
     "in minutes. I had a wing. Tomorrow I want to bring home enough that nobody has to throw stones at gulls."),
    ("S", "", "THE LATE OVEN",
     "The bread oven was lit late today and fed with half the wood, because our raid came home light and the baker "
     "had flour for only half the loaves. {A} put both hands flat on the warm clay anyway, and {B} did the same "
     "beside {A_him}, and they stood there until the baker sent them away. The warmth was most of what they got "
     "tonight. It is one day, and I will not let it become two."),
    ("S", "", "THE CHILDREN'S LINE IN THE SAND",
     "Our raid came home short today, and when the fishing boats were late on top of it, the children drew a line in "
     "the sand at the landing and stood behind it to wait. \"They'll be here by the third song,\" one of them said, so "
     "{A} and {B} sang the first two songs with them, loud, as if singing could bring the boats closer. The boats "
     "came in at dark with half a catch. I was on the landing too, because I needed to see something come home full "
     "today, and nothing did."),
    ("S", "", "THE SPLIT SACK",
     "Our raid came home short today, partly because one of the grain sacks split along the seam on the walk to the "
     "boats and we lost a share of flour on the path. Tonight {A} mended every sack we own, so it cannot happen on "
     "tomorrow's raid. {A} cannot see well up close any more, so {B} threaded the needle each time and held the "
     "cloth tight while the stitches went in, and they worked until the lamp was nearly out. I should have checked "
     "those sacks before we left this morning, and tomorrow I will check every one myself."),
    ("S", "", "THE ELDERS' BOWLS",
     "The Elders ate from the same plain bowls as everyone at the long table tonight, because our raid came home "
     "short and they wanted the village to see them take the same share. {A} looked down the table and checked each "
     "Elder's bowl, saw that none of them were fuller than {A_his} own, and was glad. Later {A} came and told me "
     "{A_he} {A_was} ashamed of checking. I told {A_him} I had checked too, which is the truth."),
    # ---- * (10) ----
    ("*", "", "THE LABEL SAID PEARS",
     "Tonight, after our first short raid, {A} took down the tin we had been keeping for a bad day, the one with the "
     "faded label of pears. {A} shook it next to {A_his} ear and passed it to {B}, and {B} shook it too, and it was "
     "far too light. The tin had rusted through at the seam years ago, and inside there was only a dry brown crust. "
     "That was our bad-day tin, and we needed it on the very first bad day."),
    ("*", "", "THE LAST OF THE SALT",
     "We came back light today, so the soup tonight was mostly water with a handful of barley in it. {A} and {B} "
     "stood at the pot stirring it, as if stirring would make it thicker, until {A} tasted it and tipped in the last "
     "of the salt. Salt was on my list for today's raid, and I came home without it."),
    ("*", "", "THE LONG WAY TO THE WELL",
     "We came home short from the raid today, and {A} carried the water buckets the long way round so {A_he} could "
     "walk past the bean rows. {B} followed with the second pair. The beans went in three weeks ago and have only "
     "just come through the soil as a row of small green hooks, and the two of them stood at the end of the field "
     "looking at them for a while. Nothing in that field will be ready to eat for at least another month. Until then "
     "everything we eat comes off the raids, and today I brought home less than half of it."),
    ("*", "", "THE STOVE WAS COLD AT NOON",
     "The stove was cold at noon today for the first time since we came here, because the raid brought home less "
     "than half of what we need and {cook} saved everything for supper. {A} put a hand on the iron out of habit and "
     "then found {B} sitting by the woodpile with a cup of hot water and nothing to put in it. {Cook} came out later "
     "and apologised to both of them, and neither of them knew what for. I told {cook} it was my raid that came home "
     "light, not {cook}'s kitchen, and {cook} cried anyway."),
    ("*", "", "ONION SKINS IN A JAR",
     "{B} has kept a jar of onion skins on the kitchen sill for weeks, saying they were for dyeing cloth, and "
     "tonight, after our first short raid, {A} took the lid off, smelled them and moved the jar next to the stove. "
     "{B} didn't argue. Tomorrow that jar goes in the soup, and I don't think anyone here ever believed the story "
     "about dyeing."),
    ("*", "", "NINE STITCHES AND NO SUPPER",
     "We came home short from the raid today, and {A} gave {A_his} whole supper to {B} without telling anyone. {B} "
     "came back from the raid with a gash across the scalp that {medic} closed with nine stitches, and {B} had lost "
     "a lot of blood on the walk home. {A} said a hurt body needs more food than a healthy one, put {A_his} bowl in "
     "front of {B} and went out to stand {A_his} watch on an empty stomach. {B} only worked it out because the bowl "
     "was still warm. {Medic} would not let {B} get up to take it out to {A} on the wall, so {B} ate it slowly in "
     "the cot with tears running down into the bowl. I took {A} my bread when {A_he} came off watch. Nine stitches "
     "and an empty stomach, and both of them came home from my raid."),
    ("*", "", "THE JOB OF WASHING THE POT",
     "Washing the big pot has always been a punishment job, and tonight, after the raid came home short, {A} and {B} "
     "argued over who got to do it. The scrapings at the bottom were the last food in the kitchen. {A} won, and gave "
     "{B} the spoon to lick anyway. I want that pot too full to scrape tomorrow."),
    ("*", "", "A SHEET OVER THE SHELVES",
     "Somebody hung a sheet over the store shelves tonight so people would stop staring at the gaps, because our "
     "raid came home short today. {A} lifted one corner, looked for a long time and let it fall. At supper {B} sat "
     "down next to {A} without being asked and pushed half of {B_his} bread across. I want that sheet down tomorrow. "
     "If the camp is going to go hungry because of my raids, it should see exactly what is left, and so should I."),
    ("*", "", "THE GOOD BOOTS",
     "Today our raid came back with too little, and by evening {A} had traded {A_his} good boots for two tins of "
     "fish from another crew in {camp}. {A} gave both tins to {B}, who had been on {B_his} feet in the kitchen since "
     "before light, and said the boots had been too small anyway. They were not too small. {B} found out at supper "
     "when {A} came in wearing an old pair with the soles tied on with string, and made {A} take one of the tins "
     "back. Boots are worth more than fish out here, and {A} knows it, so tomorrow I'm coming home with enough that "
     "{A} can stop trading."),
    ("*", "C", "ONE TIN, THREE WAYS",
     "{C} came home from today's short raid with a tin of peaches in {C_his} coat that nobody had counted, and "
     "tonight {C} opened it on the step behind the kitchen for {A} and {B}. The three of them had carried the "
     "heaviest packs home and then got the same thin bowl as everyone else. {A} looked once at the store room door "
     "and then held out a hand for a share. {C} cut each peach into three even pieces on the lid with a knife, and "
     "they ate them with their fingers and drank the syrup in turns. {B} kept the empty tin and rinsed it with water "
     "to drink the last of the syrup off the sides. I saw it from the kitchen door and walked away. One tin is not "
     "worth a fight tonight, and the reason they wanted it so badly is the raid I led."),
]

POOLS["short.mid"] = [
    # ---- W (20) ----
    ("W", "", "SHAKING OUT THE FLOUR SACKS",
     "{A} and {B} turned every empty flour sack in the storeroom inside out this afternoon and shook them over a "
     "sheet. The raids haven't brought home flour in nine days, and {cook} remembered that a sack always holds more "
     "in its seams than you think. It took them three hours and forty sacks. What came off them filled one mess tin, "
     "grey with dust and threads, and {B} sifted it twice through a strip of shirt. {Cook} made it into eight small "
     "flat cakes for the sick bay. I stood and watched them shake out the last sack, and I couldn't stop working out "
     "how many sacks one good raid would have brought."),
    ("W", "", "DRIED APPLES UNDER A MATTRESS",
     "Two of the QM's aides searched the bunk rooms today on a rumour of hoarding and found a tin of dried apples "
     "under {B}'s mattress. {B} said the apples were for the sick bay, and nobody believed it. {A} stood in the "
     "doorway with arms folded and wouldn't move until the aides gave up and left the tin where it was. Tonight I "
     "watched {B} carry the tin to the sick bay and hand out the apples one slice at a time to the three kids with "
     "fever. {B} had been saving them for eight days out of {B_his} own bowl. I'm ashamed that I doubted it too, and "
     "more ashamed that it takes {B}'s bowl to feed those kids."),
    ("W", "", "A LADLE ACROSS THE FACE",
     "Two soldiers fought over the last of the pot in the mess line tonight, and {A} got hurt trying to stop it. One "
     "of them swung the iron ladle like a club just as {A} stepped between them, and it caught {A} across the face "
     "and split {A_his} cheek open down to the bone under the eye. {B} was over the counter before anyone else had "
     "moved and pinned the one with the ladle against the wall. {Medic} put nine stitches in {A}'s cheek in the "
     "infirmary while {A} kept asking whether the pot had spilled. It hadn't, and that was the first thing everyone "
     "checked. Both fighters are on latrine duty for a week. I'm ashamed of all of us, and most of all of myself, "
     "because my raids are why there was a last ladle to fight over."),
    ("W", "", "THE OLD DOG UNDER THE STAIRS",
     "The working dogs got their full bowls tonight, but the old retired dog under the stairs got nothing. The "
     "patrols can't go out without the working dogs, and after so many days of short raids there isn't enough for a "
     "dog that only sleeps. {A} said it was the right call, and it is. {B} agreed, then went and sat under the "
     "stairs with the old dog, who thumped its tail on {B_his} boot. {B_He} had kept back the crust of {B_his} own "
     "bread and fed it to the dog a bite at a time, and went to bed with nothing. That dog is hungry because of the "
     "raids I lead, the same as the rest of us."),
    ("W", "", "THE PLATE AT THE HEAD OF THE TABLE",
     "Isaac didn't eat with us tonight, and the plate set for him at the head of the table went to the kids instead. "
     "Word came down at supper that Isaac would eat at the desk, so {cook} split the plate into two bowls for the "
     "two youngest kids on the east stand. {A} carried the bowls over, and {B} sat with the kids and made them eat "
     "slowly so they wouldn't be sick after so many days of half rations. The kids had never sat at the head of the "
     "table before, and the smaller one asked if it was somebody's birthday. Nobody could answer, because nobody "
     "could remember the last time we had enough food to celebrate one. I want to bring home enough that Isaac's "
     "plate isn't the extra one."),
    ("W", "", "THREE HOLES, NOT TWO",
     "The armourer set up a bench by the gate this afternoon and spent hours punching new holes in people's belts, "
     "because after so many days of short rations half the FOB is holding their trousers up by hand. {A} held out a "
     "belt and said, \"Two.\" The armourer measured it against {A_his} waist and said, \"Three.\" {A} laughed so hard "
     "that {A_he} had to sit down on an ammo crate, and that was the first laugh I have heard at the gate in a week. "
     "I didn't get in that line. I know how many holes I need, and I know whose raids made it that many."),
    ("W", "", "RATS IN THE POTATO BED",
     "Somebody has been digging up potatoes from the greenhouse bed at night and patting the soil flat again, and "
     "the QM spent the morning standing over the patch with a clipboard. {B} told the QM it was probably rats, and "
     "{A} agreed loudly. They both know it is two of the kids from the east stand, because {B} saw them at it two "
     "nights ago with a spoon, eating the potatoes raw in the dark. Those kids have been on half bowls for eleven "
     "days, since our raids started coming home light. Rats it is, then. I'll make the potatoes up to the QM out of "
     "my own ration, because those kids are hungry on my account."),
    ("W", "", "A SPOON OF PEACH SYRUP",
     "The QM shared out the syrup from the last two tins of peaches tonight, one spoonful each, with a witness at "
     "each end of the table so nobody could argue. The peaches themselves went to the sick bay. {A} let the syrup "
     "sit on {A_his} tongue until it was gone. {B} held {B_hers} in one cheek and was still holding it when the mess "
     "hall emptied, so it would last. It was the only sweet thing anyone has tasted in two weeks, and the next sweet "
     "thing will have to come home on a raid that I lead."),
    ("W", "", "RABBIT TRACKS BY THE FENCE",
     "A patrol reported rabbit tracks along the south fence over the radio this afternoon, and the whole mess hall "
     "stopped chewing to listen. It has been nine days since a raid brought home any meat. {B} had the snare kit out "
     "of the locker before the report was even finished, and {A} went along to carry the wire, still limping on the "
     "foot a crate landed on last week. They set eleven snares along the fence and came back after dark with nothing "
     "yet. I've told {cook} to keep a pot of water hot until morning, and I'll walk the snares with them at first "
     "light."),
    ("W", "", "SALT WATER FOR THE DAWN WATCH",
     "The dawn watch gets no breakfast at all now, because the kitchen opens after the shift changes and by then the "
     "morning ration is gone. {A} stood on the wall from four until eight this morning on nothing but last night's "
     "half bowl. {B} came up the ladder at six with a tin cup of hot water and a pinch of salt in it, and {A} drank "
     "it holding the cup in both hands. I've put in a request to Isaac to keep a bowl back for the watch. It will "
     "sit on the desk with the others until a raid of mine brings home enough to make it possible."),
    ("W", "", "WHAT STORES",
     "{B} wrote WHAT STORES under the sign on the pantry door this morning, in pencil. The old sign says STORES, "
     "AUTHORISED PERSONNEL ONLY, and after so many days of short raids the shelves behind it hold four tins and a "
     "sack of meal. {A} read it out loud in the mess line, then read it again for the people at the back, and the "
     "whole line laughed. The QM saw it and left it there. I didn't rub it out either, because it's true and it's my "
     "fault."),
    ("W", "", "STEPPING ON THE SCALE",
     "{Medic} had everyone in the FOB stand on the infirmary scale today and wrote the numbers in a book without "
     "reading them out. {A} looked down at the needle for a long time, then stepped off and went straight back to "
     "work. {B} jumped off before the needle stopped moving, which fooled nobody, least of all {medic}. Everyone in "
     "the line had lost weight since our raids started coming home short, and some had lost a lot. I'm not writing "
     "my own number here, because I read the whole page after {medic} left the room."),
    ("W", "", "BEETS UNDER THE KENNEL BOARDS",
     "{A} found a jar of pickled beets hidden under the kennel boards this morning, and every head in the yard "
     "turned to the handler. The handler said they were being saved to mix into the dog meal. Maybe so, but we are "
     "on day eleven of short rations and nobody believed it. {A} unscrewed the lid, smelled it, and handed the jar "
     "straight to the QM, and {B} stood close behind {A} so nobody could make an argument of it. The QM is splitting "
     "it among the kids at supper tomorrow, a spoonful each. The handler is on yard duty for a week, and I'm on the "
     "next raid, which had better bring home more than a jar."),
    ("W", "", "RATION CARDS FOR SOCKS",
     "Ration cards have started changing hands in the barracks, and {A} found out tonight. A day's food goes for a "
     "pair of good socks or a shift on the wall, and the ones selling their cards are the ones who need the food "
     "most. {A} was on the way to report it to the sergeant when {B} asked who was doing the buying. {A_He} looked "
     "around the bunks and saw it was the two biggest soldiers on the wall, the ones who carry the heaviest loads on "
     "the raids, and sat down again. If those two go short, the wall goes short. I'm not reporting it either, but "
     "tomorrow I'm going to count the cards myself and give back the ones that were sold."),
    ("W", "", "CHICORY INSTEAD OF COFFEE",
     "The last of the real coffee ran out this morning, two weeks after the raids stopped bringing any home. {Cook} "
     "roasted chicory root in a pan until it was nearly charcoal, ground it with a rifle butt and served it in the "
     "mess as coffee. {A} drank a whole mug black and told {cook} it was the best cup in years, which was a kind "
     "lie. {B} drank one too and kept both hands wrapped round the mug long after it was empty. It tasted like a "
     "burnt fence post. I drank two cups, and I'll be awake all night thinking about the next raid."),
    ("W", "", "A PAGE OF ROAST CHICKEN",
     "{A} read a recipe for roast chicken out loud in the mess hall tonight, slowly, from a water-stained cookbook "
     "somebody found in the old offices. The whole line listened while they drank their broth, because after so many "
     "days of short raids, hearing about food is the next best thing. {B} asked for the page on pie crust next, and "
     "{A} read that too, with people shouting out the ingredients they remembered. It was the quietest and happiest "
     "the mess hall has been all week. I've asked the QM to keep the book somewhere dry, and I'm going out tomorrow "
     "to find something closer to that chicken."),
    ("W", "", "EELS FROM THE FLOODED LOT",
     "{B} caught three eels on a hand line in the flooded parking lot behind the stadium today, and the whole yard "
     "came out to watch them landed. {B_He} had been sitting at the edge of the water since dawn, because the raids "
     "have brought home tins and dressings all week but no meat. {A} held the bucket and killed each eel against a "
     "rock with a knife the moment it came out, because they kept trying to slide back into the water. {Cook} stewed "
     "them with the last of the potatoes, and everyone in the mess got a piece the size of a thumb. It was the most "
     "anyone has smiled at supper in eight days. I can't let the squad's next meal depend on {B} sitting by the "
     "water all day."),
    ("W", "", "THE KEY ON A CORD",
     "The QM counted every tin in the storeroom twice tonight, the second time out loud, then locked the door and "
     "hung the key on a cord around the QM's own neck. After eleven short days the count fits on one page. {A} "
     "watched the key swing. {B} said a key is a heavy thing to wear, and the QM didn't argue. I counted with the "
     "QM, so I know exactly how short I came home."),
    ("W", "", "THE KIDS STOPPED ASKING",
     "The kids in the east stand have stopped asking for seconds, and {A} was the first to notice. In the first week "
     "of short rations they followed {cook} around the mess after every meal, and now they finish their bowls and go "
     "straight to their bunks to lie down, because lying down uses less. {A} went over tonight with the end of "
     "{A_his} bread and sat on the floor with them, and {B} brought a deck of cards so they would at least stay "
     "sitting up. The youngest fell asleep with the bread still in one hand. I should have noticed a week ago, "
     "because I eat at the table next to theirs, and they're hungry because my raids keep coming home light."),
    ("W", "", "HALF A LOAF UNDER THE LID",
     "{A} found the lid of the big stew pot in the laundry this morning, hidden under a heap of sheets with half a "
     "loaf of bread wrapped inside it. The kitchen had spent an hour turning over every shelf looking for that lid. "
     "{B} waited in the laundry after lunch and caught the person who came for the bread: one of the kitchen "
     "helpers, who had been saving bread from the evening ration for a friend in the infirmary who can't keep broth "
     "down. Then {B} put the lid back on the pot and let the loaf go to the infirmary, and nobody else will hear who "
     "it was. That bread was stolen because I came home with too little, so it's my name that belongs on the report, "
     "damn it."),
    # ---- S (20) ----
    ("S", "", "THE THIRD BOIL",
     "The fish bones went into the pot for a third boil tonight, with the Elder's nod, because the raid brought home "
     "rope and nails but no fish. The broth tastes of salt and nothing else. {A} thanked the sea for it in a low "
     "voice before drinking. {B} drank it in one go, then sat with the empty bowl in both hands and watched the "
     "others finish theirs. I gave {B} the last mouthful of mine, and it did not feel like enough."),
    ("S", "", "THE FASTING BELL",
     "The Elders rang the fasting bell at noon today, one long and one short, which means no midday meal for anyone. "
     "There was no midday meal to give, because our raid came home with less than half a share. {A} said fasting "
     "makes the mind clear. {B} said {A}'s mind was clear enough already and held {A_his} elbow until the dizziness "
     "passed. I fasted too, and it made nothing clear except how badly I have done."),
    ("S", "", "NO SONG FOR THE BOATS",
     "The boats went out before dawn without the usual song, because the fishers said singing wastes breath they no "
     "longer have. {A} and {B} stood on the stones until the last lantern was out of sight, then went back and built "
     "up the fire so the fishers would come home to something warm. The village is living on whatever those boats "
     "find, because my raids have brought home so little this week."),
    ("S", "", "LAMP OIL IN THE SOUP",
     "The Elders gave out the last of the lamp oil tonight, a spoonful in each cup, to eat instead of burn. Fish oil "
     "is food, and after ten short days our bodies need it more than our lamps do. {A} wrinkled {A_his} nose and "
     "swallowed it in one go. {B} lit a tallow stub so the children could find their bowls, and we ate the rest of "
     "supper by feel. The next raid has to bring home oil."),
    ("S", "", "MUSSELS ON THE STEP",
     "Somebody left a basket of mussels on {B}'s doorstep this morning, and {B} carried it straight to the common "
     "table and tipped it into the pot. {B_He} {B_has} been sick for four days, so the basket was meant for {B_him} "
     "alone, and everyone knew it. {A} found out before supper who had left it: one of the old Elders, who has been "
     "going down to the rocks at first light and coming back with wet sleeves, and who has been eating nothing at "
     "night so the children can have more. {A_He} told me and nobody else. Tomorrow I'm going to ask the Elder to "
     "eat, because bringing home the food is my job and not an old Elder's."),
    ("S", "", "HOW LONG THE LEAN YEARS LAST",
     "{A} asked the Elder in front of the whole hall tonight how long the Prophet's lean years lasted. The Elder had "
     "been talking about the Prophet's hungry years and the plenty that came after them, and said seven. {A} counted "
     "on {A_his} fingers and said we had done eleven days, so we could manage seven years easily. {B} laughed so "
     "loudly that the Elder had to stop and wait. I mean to make sure the count stops at twelve, and that is up to "
     "my raids, not the Prophet."),
    ("S", "", "BARNACLES FOR SUPPER",
     "The whole village went down to the rocks at low tide today to scrape barnacles, because our raid came home "
     "with almost nothing again. {A} cracked them off the stones with a hammer and {B} scraped the meat into a "
     "basket. It takes a basketful to make a mouthful. There was enough for one bowl each, and I gave thanks for it, "
     "but it should have come from my raid and not from the rocks."),
    ("S", "", "TEA FROM BARLEY HUSKS",
     "The barley is nearly gone, so {cook} toasted the husks black tonight and steeped them in hot water for tea. "
     "{A} called it the best tea in the village. {B} drank it all and said the same, and {cook} went red and had to "
     "turn back to the fire. It was bitter and thin, and after another raid that came home short it was all we had, "
     "and I'd like to bring the kitchen something real to cook."),
    ("S", "", "SEAWEED IN RIBBONS",
     "We ate seaweed again tonight, boiled with a little salt, because the raid brought home nets and rope but "
     "almost no food. {A} cut {A_hers} into thin ribbons so it would last longer on the plate. {B} told {A} it was "
     "the prettiest supper on the table, and {A} laughed for the first time in days. I ate mine fast and didn't "
     "mention the raid, which was a coward's way to eat."),
    ("S", "", "THE RATS TOOK THE SALT FISH",
     "A string of salt fish went missing from the smokehouse rafters, and the village argued about who took it until "
     "dark. Most of the shouting was aimed at a fisher who had been seen near the smokehouse at dawn, and {A} stood "
     "up in front of everyone to defend that fisher. {B} went into the smokehouse alone with a lamp, came back out "
     "with the chewed end of the string and a handful of rat droppings, and laid them on the table. The arguing "
     "stopped. Those fish were half of the food we had left after this week's raids, and we nearly blamed an honest "
     "fisher for what my raids failed to bring home."),
    ("S", "", "HALF A SPOON OF HONEY",
     "{Medic} went from bed to bed tonight with the last pot of honey, giving one spoon to everyone who is sick from "
     "the hunger. {A} took the spoon, kept half in {A_his} mouth and pushed the other half into {B}'s, because {B} "
     "was not sick enough to be given any and could barely stand. {Medic} saw it and didn't scold anyone, and came "
     "back with a second spoon for {B}. That pot was meant to last until the end of the week. It is empty now, and "
     "the next raid I lead has to bring medicine as well as food."),
    ("S", "", "THE CHILDREN HUMMED",
     "The children hummed all through supper tonight, one low note, and the grown-ups at the long table could hardly "
     "eat. One of the older children had told the little ones that a humming mouth doesn't ask for more, and after "
     "so many days of thin broth from our short raids, they had learned it well. {A} said it was the saddest sound "
     "in the village. {B} joined in, and then the whole table, until every bowl was scraped clean. I hummed with "
     "them, and the whole time I was thinking about how short the raid came home."),
    ("S", "", "A GOAT ON THE BEACH",
     "The whistle came down the cliff path this afternoon, one long and one short, the signal that food has been "
     "found, and everyone who could run ran. It was a goat, freshly drowned and washed up in the wreckage at the "
     "north end of the beach, and {A} and {B} carried it up the path on a pole between them. {Cook} says it will "
     "make broth for three days, which is three days more than today's raid gave us."),
    ("S", "", "SEAWATER FOR AN EMPTY BELLY",
     "Half the village drank seawater this morning, because one of the fishers said a mouthful at dawn quiets an "
     "empty belly. {Medic} ran down to the shore shouting and knocked the cups out of people's hands, because salt "
     "water only makes the thirst worse and brings on cramps. {A} had already drunk some and spat the rest out, "
     "gagging. {B} wiped {A}'s mouth with a sleeve and made {A} drink boiled water until the taste was gone. People "
     "are trying anything to quiet their stomachs, and that is because of what my raids keep bringing home."),
    ("S", "", "AN ACORN LOAF",
     "The baker made bread again tonight for the first time in nine days, out of acorn meal that {A} spent two days "
     "preparing. There has been no flour in the village since our raids started coming home short, and the baker has "
     "been standing by the cold oven every evening anyway, out of habit. {A} gathered the acorns in the woods above "
     "the huts, cracked them, and soaked them in the stream until most of the bitterness washed out. {B} kept the "
     "oven fire going all afternoon. The loaf came out flat and dark and burnt on the bottom, and the baker cut it "
     "into slices thin enough to see through, so that every child in the village got one. I will bring flour home, "
     "so the baker doesn't have to bake acorns again."),
    ("S", "", "ONE CRAB IN NINE POTS",
     "{A} and {B} rowed out to the crab pots at first light and came back with one crab out of nine pots. The lines "
     "on two of the pots had been cut, most likely by the Wolves' boats, and the rest were empty. They rowed for "
     "three hours on nothing but a cup of broth, and {B}'s palms came back blistered and bleeding from the oars. The "
     "crab went to the nursing mother in the third hut, because the baby has been crying through the night. That "
     "crab should have come home from one of my raids, not from two people rowing on empty stomachs."),
    ("S", "", "A NET AND A KNIFE FOR BEANS",
     "{A} and {B} traded a net and {B}'s good knife for a sack of dried beans today. A trader's skiff came over from "
     "the mainland at noon, and because our raids have come home short for days, we had to deal. The trader laughed "
     "at the net and called it rotten, so {B} laid the knife down beside it, the one {B} has carried since before "
     "joining us, and the trader stopped laughing. When we weighed the sack in the hall, it was lighter than we had "
     "been promised. I will not curse that trader, because the Prophet forbids it, but I will not trade with that "
     "skiff again this week."),
    ("S", "", "THE BELL RANG LATE",
     "The supper bell rang two hours late tonight, because the Elders held it back while the fishers went out again "
     "to try to find something for the pot. Our raid came home with almost nothing, and without the fishers there "
     "would have been only the broth from yesterday's bones. The whole village waited in the hall. {A} walked up and "
     "down by the door the whole time. {B} sat on the step mending a net that had no tear in it, so that {B_his} "
     "hands would have something to do. The boats came back with a basket of small fish, one each, and then the bell "
     "rang. I spent those two hours knowing that the village should have been waiting for my raid, not for the "
     "boats."),
    ("S", "", "TWO YOKES ON THE WATER PATH",
     "{A} and {B} carried the water up from the spring today in place of the oldest and the youngest on the rota, "
     "because neither of those two could manage a full bucket on a cup of broth a day. {B} took the child's yoke and "
     "{A} took the old fisher's, and they walked the cliff path twice. They were so weak themselves that they "
     "spilled half of every bucket on the way up, and the rest was enough for the cooking and nothing more. If our "
     "next raid comes home short too, there will be nobody left strong enough to carry the yoke at all."),
    ("S", "", "ROPE BUT NO FOOD",
     "We came home from {map} today with a coil of good rope, a bent hammer and no food at all. The village looked "
     "at our hands before it looked at our faces. {A} took the rope straight down to the boats, because rope can be "
     "traded on the mainland for beans or salt fish. {B} stood at the shore wall until dark, watching for the "
     "trader's sail that was due two days ago, because that trader promised flour for the nets we gave last week. "
     "The sail didn't come. I led that raid, and I brought home a hammer to a village that needs bread."),
    # ---- * (10) ----
    ("*", "", "THE SECOND SCRAPE",
     "{A} scraped the bottom of the soup pot after supper tonight and found nothing, and then {B} scraped it again "
     "and found a skin of fat the first pass had missed. They spread it on a crust, split it, and ate it slowly, "
     "standing at the stove. It was the best thing either of them had eaten in four days, and I'm the one who "
     "brought home so little that a scraping could be the best thing."),
    ("*", "", "NOT THE HEN",
     "{B} took the hatchet out to the coop this afternoon to kill our last laying hen, because the raid came home "
     "light again and there was nothing for supper. {A} got there first and stood in the doorway of the coop with "
     "both arms out. The hen lays an egg every other day, and that egg goes to whoever is sickest. {B} put the "
     "hatchet down. We had meal and water for supper, and the argument was my fault."),
    ("*", "", "HOT WATER FOR BREAKFAST",
     "Breakfast this morning was a cup of hot water each, because the bread ran out last night and the raid didn't "
     "bring home flour. {A} drank the water and then made a show of passing an invisible slice of bread to {B}, who "
     "passed it down the bench until it reached the end. I tried to make a joke about it at the door, and nobody "
     "laughed. I deserved that."),
    ("*", "", "TWO STOMACHS AT THE MEETING",
     "{B}'s stomach growled in the middle of the camp meeting tonight, loudly enough to stop the speech. {leader} "
     "had called everyone together to explain why the bread ration was being cut again after another raid that came "
     "home short. In the silence, {A}'s stomach answered. Half the hall started shaking with laughter, and by the "
     "end even the people at the front had given up trying to listen. Nobody remembers what was said about the "
     "bread, but everybody knows the ration is smaller, and I'm the one who brought home the reason."),
    ("*", "", "A RIND OF CHEESE",
     "{A} found an old rind of cheese in a coat pocket tonight, so hard that {A_he} had to break it with the back of "
     "a hammer. {B} said no to half, then sat quiet for a while, and then said yes. They sat on the bunk sucking on "
     "the pieces for an hour to make them last. It has been a week since our raids brought home anything better than "
     "meal and salt, and that coat pocket did more for those two than I have."),
    ("*", "", "THE CRUST UNDER THE MATTRESS",
     "{A} found a crust of bread hidden under {B}'s mattress today while changing the bedding. {B} has been keeping "
     "one crust back from every third supper, for the night when there is nothing at all, and after so many days of "
     "short raids, that night isn't far off. {A} looked at it, put it back exactly where it was, and folded the "
     "blanket over it again. {A_He} told me only because {A_he} wanted me to know {B} is scared, not to get {B} in "
     "trouble. I'm not going to say anything to {B}. I'm going to bring home enough that the crust can stay where it "
     "is."),
    ("*", "", "THE BOWL NOBODY CLAIMED",
     "One bowl was left over at supper tonight because one of the sick couldn't keep anything down, and it went from "
     "hand to hand down the table without anyone taking a spoonful. Nobody wanted to be the one who took it. It "
     "reached {A}, who had skipped lunch so the children could have a second crust, and {A} took one spoonful and "
     "passed the rest to {B}, who gave it to the youngest at the end of the bench. We are that hungry and still that "
     "careful, and I keep bringing home crates that only feed two thirds of us."),
    ("*", "", "ELEVEN EMPTY SNARES",
     "{A} and {B} walked the snare line at dusk, twelve snares, and eleven of them were empty. The twelfth held a "
     "thin brown rabbit, still warm. {B} knelt and thanked it out loud, in a voice I had never heard {B} use before. "
     "It went into the pot for everyone, and it fed us better than today's raid did."),
    ("*", "", "SHOUTING OVER A SPOON",
     "{A} shouted at {B} in front of everyone today over a spoon left in the wrong drawer. It was a ridiculous thing "
     "to shout about, and {A} knew it while {A_he} {A_was} still shouting. {B} turned and walked out. A minute later "
     "{A} followed with the spoon in one hand and half an apology, and they stood by the back door passing one stub "
     "of dried apple back and forth until it was gone. Day after day of short rations has done this to two people "
     "who normally never raise their voices. I shouted at somebody myself this morning and haven't apologised yet, "
     "so that's the first thing I'll do tomorrow."),
    ("*", "C", "WHO TOOK THE FLOUR",
     "{C} accused {A} and {B} of stealing flour at supper tonight, in front of the whole table. The flour sack was "
     "empty this morning, and {C} had seen the two of them in the kitchen late last night. {A} and {B} emptied their "
     "pockets onto the table and held up their hands, and {B} was shaking. Then {cook} came out of the kitchen and "
     "explained that nobody had stolen anything: the last of the flour went into yesterday's bread, and there has "
     "been none in the camp since. {C} went red, sat down, and apologised to both of them before the bowls were "
     "cleared. We are at the point where people would rather believe in a thief than accept that the sack is empty, "
     "and I'm the one who keeps coming home without a new one."),
]
