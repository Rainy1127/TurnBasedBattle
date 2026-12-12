#pragma once

#include <string>

enum class DamageType {
	physic,
	magic
};

enum class EffectType {
	none,
	burn,
	stun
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
DamageType ReturnDamageType(const std::string& damageType);
EffectType ReturnEffectType(const std::string& effectType);