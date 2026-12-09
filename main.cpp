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
	Ability firstAbility{};
	Ability secondAbility{};
};

void InitAbilities(Ability& handStrike, Ability& fireBall, Ability& stunningBlow);
void InitFighters(Fighter& hero, Fighter& zombie,
	const Ability& handStrike, const Ability& fireBall, const Ability& stunningBlow);
int CalculateDamage(int damage, DamageType damageType, const Fighter& target);
void PrintHealth(const Fighter& fighter);
void PrintResistances(const Fighter& fighter);
void Attack(Fighter& attacker, Fighter& target, const Ability& ability);
void Turn(Fighter& fighter, Fighter& target);
Ability ChooseAbility(const Fighter& fighter, const Fighter& target);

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

void InitAbilities(Ability& handStrike, Ability& fireBall, Ability& stunningBlow) {
	// Hand strike
	handStrike.name = "Hand Strike";
	handStrike.damage = 2;
	handStrike.power = 0;
	handStrike.turns = 0;
	handStrike.costInActions = 2;
	handStrike.damageType = DamageType::physic;
	handStrike.effectType = EffectType::none;

	// Fire ball
	fireBall.name = "Fire Ball";
	fireBall.damage = 5;
	fireBall.turns = 2;
	fireBall.power = 2;
	fireBall.costInActions = 4;
	fireBall.damageType = DamageType::magic;
	fireBall.effectType = EffectType::burn;

	// Stunning blow
	stunningBlow.name = "Stunning Blow";
	stunningBlow.damage = 2;
	stunningBlow.turns = 2;
	stunningBlow.power = 2;
	stunningBlow.costInActions = 3;
	stunningBlow.damageType = DamageType::physic;
	stunningBlow.effectType = EffectType::stun;
}

void InitFighters(Fighter& hero, Fighter& zombie,
	const Ability& handStrike, const Ability& fireBall, const Ability& stunningBlow) {
	// Hero
	hero.name = "Hero";
	hero.health = 10;
	hero.armor = 5;
	hero.magicResistance = 0;
	hero.maxAP = 5;
	hero.initiative = 5;
	hero.firstAbility = fireBall;
	hero.secondAbility = handStrike;

	// Zombie
	zombie.name = "Zombie";
	zombie.health = 10;
	zombie.armor = 0;
	zombie.magicResistance = 40;
	zombie.maxAP = 5;
	zombie.initiative = 3;
	zombie.firstAbility = handStrike;
	zombie.secondAbility = stunningBlow;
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

void Turn(Fighter& fighter, Fighter& target) {
	Ability firstAbility{ fighter.firstAbility };
	Ability secondAbility{ fighter.secondAbility };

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

		while ((fighter.currentAP >= firstAbility.costInActions 
			|| fighter.currentAP >= secondAbility.costInActions) && target.health > 0 
			&& fighter.health > 0)
		{
			Ability ability{ ChooseAbility(fighter, target) };
			Attack(fighter, target, ability);
			fighter.currentAP -= ability.costInActions;
		}
		if (fighter.health > 0)
		{
			std::cout << target.name << "'s health now: " << target.health << '\n';
		}
	}
}

Ability ChooseAbility(const Fighter& fighter, const Fighter& target) {
	Ability firstAbility{ fighter.firstAbility };
	Ability secondAbility{ fighter.secondAbility };
	bool firstHasAP{fighter.currentAP >= firstAbility.costInActions };
	bool firstHasEffect{ firstAbility.effectType != EffectType::none };
	bool secondHasAP{ fighter.currentAP >= secondAbility.costInActions };
	bool secondHasEffect{ secondAbility.effectType != EffectType::none };
	int firstAbilityDamageToTarget{ CalculateDamage(firstAbility.damage, firstAbility.damageType, target) };
	int secondAbilityDamageToTarget{ CalculateDamage(secondAbility.damage, secondAbility.damageType, target) };

	if (firstHasAP && !secondHasAP)
	{
		return firstAbility;
	}
	if (secondHasAP && !firstHasAP)
	{
		return secondAbility;
	}
	if (firstAbilityDamageToTarget > secondAbilityDamageToTarget)
	{
		return firstAbility;
	}
	if (secondAbilityDamageToTarget > firstAbilityDamageToTarget)
	{
		return secondAbility;
	}
	if (firstHasEffect && !secondHasEffect)
	{
		return firstAbility;
	}
	if (secondHasEffect && !firstHasEffect)
	{
		return secondAbility;
	}
	if (secondAbility.costInActions < firstAbility.costInActions)
	{
		return secondAbility;
	}
	
	return firstAbility;
}