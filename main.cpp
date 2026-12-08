#include <iostream>
#include <string>

enum class DamageType {
	physic,
	magic
};

enum class EffectType {
	burn,
	stun,
	none
};

struct Fighter {
	std::string name{};
	int health{};
	int armor{};
	int magicResistance{};
	int maxAP{};
	int currentAP{};
	int initiative{};
	int burnLeft{};
	int burnPower{};
	int stunLeft{};
	int stunPower{};
};

struct Ability
{
	std::string name{};
	int damage{};
	int	power{};
	int turns{};
	int costInActions{};
	DamageType damageType{};
	EffectType effectType{};

};

Fighter g_Hero{};
Fighter g_Zombie{};

Ability g_HandStrike{};
Ability g_FireBall{};
Ability g_StunningBlow{};

void InitFighters();
void InitAbilities();
int CalculateDamage(int damage, DamageType damageType, const Fighter& target);
void PrintHealth(const Fighter& fighter);
void PrintResistances(const Fighter& fighter);
void Attack(Fighter& attacker, Fighter& target, const Ability& ability);
void Turn(Fighter& fighter, Fighter& target, const Ability& ability);

int main()
{
	InitFighters();
	InitAbilities();

	int round{ 0 };

	std::cout << "Turn Based Battle.\n\n";
	PrintHealth(g_Hero);
	PrintResistances(g_Hero);
	PrintHealth(g_Zombie);
	PrintResistances(g_Zombie);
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
	g_Zombie.health = 10;
	g_Zombie.armor = 0;
	g_Zombie.magicResistance = 40;
	g_Zombie.maxAP = 5;
	g_Zombie.initiative = 3;
}

void InitAbilities() {
	// Hand strike
	g_HandStrike.name = "Hand Strike";
	g_HandStrike.damage = 2;
	g_HandStrike.power = 0;
	g_HandStrike.turns = 0;
	g_HandStrike.costInActions = 2;
	g_HandStrike.damageType = DamageType::physic;
	g_HandStrike.effectType = EffectType::none;

	// Fire ball
	g_FireBall.name = "Fire Ball";
	g_FireBall.damage = 5;
	g_FireBall.turns = 2;
	g_FireBall.power = 2;
	g_FireBall.costInActions = 4;
	g_FireBall.damageType = DamageType::magic;
	g_FireBall.effectType = EffectType::burn;

	// Stunning blow
	g_StunningBlow.name = "Stunning Blow";
	g_StunningBlow.damage = 2;
	g_StunningBlow.turns = 2;
	g_StunningBlow.power = 2;
	g_StunningBlow.costInActions = 3;
	g_StunningBlow.damageType = DamageType::physic;
	g_StunningBlow.effectType = EffectType::stun;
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

void PrintResistances(const Fighter& fighter) {
	std::cout << fighter.name << "'s armor: " << fighter.armor << '\n';	
	std::cout << fighter.name << "'s magic resistance: " << fighter.magicResistance << '\n';	
}

void Attack(Fighter& attacker, Fighter& target, const Ability& ability) {
	std::cout << attacker.name << " hits " << target.name 
		<< " with " << ability.name << '\n';
	target.health -= CalculateDamage(ability.damage, ability.damageType, target);

	switch (ability.effectType)
	{
	case EffectType::burn:
		target.burnLeft = ability.turns;
		target.burnPower = ability.power;
		std::cout << target.name << " is burning for " << target.burnLeft << " turns.\n";
		break;
	case EffectType::stun:
		target.stunLeft = ability.turns;
		target.stunPower = ability.power;
		std::cout << target.name << " is stunned for " << target.stunLeft << " turns.\n";
		break;
	case EffectType::none:
		break;
	}
}

void Turn(Fighter& fighter, Fighter& target, const Ability& ability) {
	if (fighter.health > 0)
	{
		fighter.currentAP = fighter.maxAP;

		if (fighter.burnLeft > 0)
		{
			int damage{ CalculateDamage(fighter.burnPower, DamageType::magic, fighter) };
			fighter.health -= damage;
			fighter.burnLeft--;
			std::cout << fighter.name << " lost " << damage << " health due to burning.\n";
			std::cout << "Remaining number of burn turns: " << fighter.burnLeft << '\n';
		}
		if (fighter.stunLeft > 0)
		{
			fighter.currentAP -= fighter.stunPower;
			fighter.stunLeft--;
			std::cout << fighter.name << " lost " << fighter.stunPower
				<< " action points due to stun.\n";
			std::cout << "Remaining number of stun turns: " << fighter.stunLeft << '\n';
		}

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
}