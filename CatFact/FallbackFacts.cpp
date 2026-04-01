#include "FallbackFacts.h"

FallbackFacts::FallbackFacts()
{
	facts_ = {
		"When cats climb a tree, they can't go back down it head first. This is because their claws are facing the same way, instead, they have to go back down backward.",
		"Your cat not only rubs their head against you as a sign of affection, but they are also making you as their territory. They use the scent glands they have around their face, the base of their tails, and their paws to do so. ",
		"Cat's can't taste sweetness. Scientists believe it's due to a genetic mutation that affects key taste receptors.",
		"In Japan, cats are thought to have the power to turn into super spirits when they die. This may stem from the Buddist believe that cats are temporary resting places for powerful and very spiritual people.",
		"Europe introduced cats into the Americas as a form of pest control in the 1750s.",
		"Some Evidence suggests that domesticated cats have been around since 3600 B.C.E., over 2,000 years before the Ancient Egyptians.",
		"Cats only meow as a way to communicate with humans.",
		"While cats are seen as having a lower social IQ then dogs, they can slove much more difficult cognitive problems. When they feel like it of course. ",
		"Cat's, as well as other animals' noses,  have their own unique print, much like a humans fingerprint.",
		"Cats use their whiskers to determine if they can fit through a small space. The bigger the cat, the longer the whiskers will likely be.",
		"When cats bring you a dead bird or a mouse, it's not a sign of affection but instead to let you know you suck at hunting. Maybe it's a sign of affection, making sure you don't starve but still! ",
		"A Cat's jaw can't move sideways. ",
		"A Cat's spine is so flexible because it's made up of 53 loosely fitting vertebrae. Humans only have 34. ",
		"Cats can make more than 100 different sounds. ",
		"There are 473 taste buds on a cat's tongue!",
		"Cats have whiskers on the backs of their front legs, as well.",
		"Cats rough tongues can lick a bone clean of any shred of meat.",
		"Cats have the largest eyes relative to their head size of any mammal.",
		"Cats have nearly twice the amount of neurons in their cerebral cortex as dogs.",
		"Some cats are ambidextrous, but 40 percent are either left- or right-pawed.",
		"Though cats can notice the fast movements of their prey, it often seems to them that slow-moving objects are actually stagnant.",
		"Cats can spend up to a third of their waking hours grooming.",
		"Despite popular belief, many cats are actually lactose intolerant.",
		"Cats have a unique 'vocabulary' with their owner - each cat has a different set of vocalizations, purrs and behaviors.",
		"A group of kittens is called a 'kindle'.",
		"Cats can drink sea water in order to survive.",
		"Cats dream, just like people do.",
		"Cats have contributed to the extinction of 33 different species.",
		"A house cat could beat superstar runner Usain Bolt in the 200 meter dash.",
		"About half of the cats in the world respond to the scent of catnip.",
		"The first known cat video was recorded in 1894.",
		"A cats purr vibrates at a frequency of 25 to 150 hertz, which is the same frequency at which muscles and bones repair themselves.",
		"Some cats love the smell of chlorine."
		"Thieving behavior is not uncommon among cats.",
		"For some reason, cats really dislike citrus scents.",
		"Cats often attack your ankles when they're bored.",
		"Cats like to sleep on things that smell like their owners, such as their pillows and dirty laundry.",
		"Certain cats go crazy for foods you wouldn't expect, like olives, potato chips, and the hops in beer.",
	};
}

std::vector<std::string> FallbackFacts::GetFacts()
{
	return facts_;
}
