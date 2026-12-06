#include <iostream>
#include <string>

struct Fighter {
	std::string name{};
	int health{};
	int armor{};
};

int CalculateDamage(int damage, int armor);

int main()
{
	Fighter hero{};
	hero.name = "Hero";
	hero.health = 10;
	hero.armor = 5;
	Fighter zombie{};
	zombie.name = "Zombie";
	zombie.health = 3;
	zombie.armor = 0;

	const int handDamage{ 2 };
	int round{ 0 };

	std::cout << "Turn Based Battle.\n\n";
	std::cout << hero.name << "'s health: " << hero.health << '\n';
	std::cout << hero.name << "'s armor: " << hero.armor << '\n';
	std::cout << zombie.name << "'s health: " << zombie.health << '\n';
	std::cout << zombie.name << "'s armor: " << zombie.armor << "\n\n";

	while (zombie.health > 0 && hero.health > 0)	
	{
		round++;
		std::cout << "Round nr. " << round << '\n';
		std::cout << zombie.name << "'s health: " << zombie.health << '\n';
		std::cout << hero.name << " hits " << zombie.name << '\n';
		zombie.health -= CalculateDamage(handDamage, zombie.armor);
		std::cout << zombie.name << "'s health now: " << zombie.health << '\n';
		if (zombie.health > 0)
		{
			std::cout << zombie.name << " hits " << hero.name << '\n';
			hero.health -= CalculateDamage(handDamage, hero.armor);
			std::cout << hero.name << "'s health now: " << hero.health << '\n';
		}
	}

	if (zombie.health <= 0)
	{
		std::cout << hero.name << " wins!\n";
	}
	else if (hero.health <= 0)
	{
		std::cout << hero.name << " loses.\n";
	}

	
	return 0;
}

int CalculateDamage(int damage, int armor) {
	const int percent{ 100 };
	return damage * (percent - armor) / percent;
}