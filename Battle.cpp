#include <iostream>
#include "Battle.h"
#include <fstream>
#include <nlohmann/json.hpp>

void FillAbility(Ability& ability, const nlohmann::json& item) {
	ability.name = item["name"].get<std::string>();
	ability.damage = item["damage"].get<int>();
	ability.power = item["power"].get<int>();
	ability.turns = item["turns"].get<int>();
	ability.costInActions = item["cost"].get<int>();
	ability.effectType = ReturnEffectType(item["effect"].get<std::string>());
	ability.damageType = ReturnDamageType(item["type"].get<std::string>());
}

void InitAbilities(Ability& handStrike, Ability& fireBall, Ability& stunningBlow) {
	std::ifstream file{ "data/abilities.json" };

	if (!file)
	{
		std::cout << "Could not open data/abilities.json\n";
		return;
	}

	nlohmann::json data = nlohmann::json::parse(file);

	for (const auto& item : data)
	{
		std::string name{ item["name"].get<std::string>() };
		if (name == "Hand Strike")
		{
			FillAbility(handStrike, item);
		}
		if (name == "Fire Ball")
		{
			FillAbility(fireBall, item);
		}
		if (name == "Stunning Blow")
		{
			FillAbility(stunningBlow, item);
		}
		
	}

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
	bool firstHasAP{ fighter.currentAP >= firstAbility.costInActions };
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

DamageType ReturnDamageType(const std::string& damageType) {
	if (damageType == "physical")
	{
		return DamageType::physic;
	}
	else {
		return DamageType::magic;
	}
}

EffectType ReturnEffectType(const std::string& effectType) {
	if (effectType == "burn")
	{
		return EffectType::burn;
	}
	else if (effectType == "stun")
	{
		return EffectType::stun;
	}
	else {
		return EffectType::none;
	}
}