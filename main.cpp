#include <iostream>
#include <string>

enum class DamageType {
	physic,
	magic
};

struct Fighter {
	std::string name{};
	int health{};
	int armor{};
	int magicResistance{};
	int maxAP{};
	int currentAP{};
	int initiative{};
};

struct Ability
{
	std::string name{};
	int damage{};
	DamageType damageType{};
	int costInActions{};
};

Fighter g_Hero{};
Fighter g_Zombie{};
Ability g_HandStrike{};
Ability g_FireBall{};

void InitFighters();
void InitAbilities();
int CalculateDamage(int damage, DamageType damageType, const Fighter& target);
void PrintHealth(const Fighter& fighter);
void PrintArmor(const Fighter& fighter);
void Attack(Fighter& attacker, Fighter& target, const Ability& ability);
void Turn(Fighter& fighter, Fighter& target, const Ability& ability);

int main()
{
	InitFighters();
	InitAbilities();

	int round{ 0 };

	std::cout << "Turn Based Battle.\n\n";
	PrintHealth(g_Hero);
	PrintArmor(g_Hero);
	PrintHealth(g_Zombie);
	PrintArmor(g_Zombie);
	bool isHerosTurnFirst{ g_Hero.initiative >= g_Zombie.initiative };

	while (g_Zombie.health > 0 && g_Hero.health > 0)	
	{
		round++;
		std::cout << "Round nr. " << round << '\n';
		PrintHealth(g_Zombie);
		if (isHerosTurnFirst)
		{
			Turn(g_Hero, g_Zombie, g_FireBall);
			Turn(g_Zombie, g_Hero, g_HandStrike);
		}
		else 
		{
			Turn(g_Zombie, g_Hero, g_HandStrike);
			Turn(g_Hero, g_Zombie, g_FireBall);
		}
	}

	if (g_Zombie.health <= 0)
	{
		std::cout << g_Hero.name << " wins!\n";
	}
	else if (g_Hero.health <= 0)
	{
		std::cout << g_Hero.name << " loses.\n";
	}

	
	return 0;
}

void InitFighters() {
	// Hero
	g_Hero.name = "Hero";
	g_Hero.health = 10;
	g_Hero.armor = 5;
	g_Hero.magicResistance = 0;
	g_Hero.maxAP = 5;
	g_Hero.initiative = 5;

	// Zombie
	g_Zombie.name = "Zombie";
	g_Zombie.health = 3;
	g_Zombie.armor = 0;
	g_Zombie.magicResistance = 40;
	g_Zombie.maxAP = 5;
	g_Zombie.initiative = 3;
}

void InitAbilities() {
	// Hand strike
	g_HandStrike.name = "Hand Strike";
	g_HandStrike.damage = 2;
	g_HandStrike.damageType = DamageType::physic;
	g_HandStrike.costInActions = 2;

	// Fire ball
	g_FireBall.name = "Fire Ball";
	g_FireBall.damage = 5;
	g_FireBall.damageType = DamageType::magic;
	g_FireBall.costInActions = 4;
}

int CalculateDamage(int damage, DamageType damageType, const Fighter& target) {
	const int percent{ 100 };

	switch (damageType)
	{
	case DamageType::physic:
		return damage * (percent - target.armor) / percent;
	case DamageType::magic:
		return damage * (percent - target.magicResistance) / percent;
	}
	return 0;
}

void PrintHealth(const Fighter& fighter) {
	std::cout << fighter.name << "'s health: " << fighter.health << '\n';
}

void PrintArmor(const Fighter& fighter) {
	std::cout << fighter.name << "'s armor: " << fighter.armor << '\n';
}

void Attack(Fighter& attacker, Fighter& target, const Ability& ability) {
	std::cout << attacker.name << " hits " << target.name 
		<< " with " << ability.name << '\n';
	target.health -= CalculateDamage(ability.damage, ability.damageType, target);
}

void Turn(Fighter& fighter, Fighter& target, const Ability& ability) {
	fighter.currentAP = fighter.maxAP;
	while (fighter.currentAP >= ability.costInActions && target.health > 0 && fighter.health > 0)
	{
		Attack(fighter, target, ability);
		fighter.currentAP -= ability.costInActions;
	}
	if (fighter.health > 0)
	{
		std::cout << target.name << "'s health now: " << target.health << '\n';
	}
}