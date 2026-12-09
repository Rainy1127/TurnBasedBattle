#include "Battle.cpp"
#include <iostream>

int main()
{
	Fighter hero{};
	Fighter zombie{};
	Ability handStrike{};
	Ability fireBall{};
	Ability stunningBlow{};

	InitAbilities(handStrike, fireBall, stunningBlow);
	InitFighters(hero, zombie, handStrike, fireBall, stunningBlow);
	
	int round{ 0 };

	std::cout << "Turn Based Battle.\n\n";
	PrintHealth(hero);
	PrintResistances(hero);
	PrintHealth(zombie);
	PrintResistances(zombie);
	bool isHerosTurnFirst{ hero.initiative >= zombie.initiative };

	while (zombie.health > 0 && hero.health > 0)
	{
		round++;
		std::cout << "Round nr. " << round << '\n';
		PrintHealth(zombie);
		if (isHerosTurnFirst)
		{
			Turn(hero, zombie);
			Turn(zombie, hero);
		}
		else 
		{
			Turn(zombie, hero);
			Turn(hero, zombie);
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