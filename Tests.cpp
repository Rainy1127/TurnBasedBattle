#include <catch2/catch_test_macros.hpp>
#include "Battle.h"

TEST_CASE("Physical Damage without armor") {
	Fighter hero{};
	hero.armor = 0;
	REQUIRE(CalculateDamage(5, DamageType::physic, hero) == 5);
}

TEST_CASE("5 magic damage with 40% resistance results in 3") {
	Fighter hero{};
	hero.magicResistance = 40;
	REQUIRE(CalculateDamage(5, DamageType::magic, hero) == 3);
}

TEST_CASE("Rounding down: 2 damage with 10% armor results in 1") {
	Fighter hero{};
	hero.armor = 10;
	REQUIRE(CalculateDamage(2, DamageType::physic, hero) == 1);
}

TEST_CASE("100% protection yields 0") {
	Fighter hero{};
	hero.armor = 100;
	REQUIRE(CalculateDamage(10, DamageType::physic, hero) == 0);
}

TEST_CASE("A damage value of 1 results in 0 against any non-zero defense") {
	Fighter hero{};
	hero.armor = 1;
	REQUIRE(CalculateDamage(1, DamageType::physic, hero) == 0);
}

TEST_CASE("Only one affordable: picks it even if weaker") {
	Ability first{};
	Ability second{};
	Fighter hero{};
	Fighter target{};

	first.name = "Cheap";
	second.name = "Strong";
	hero.currentAP = 3;
	first.costInActions = 2;
	first.damage = 1;
	second.costInActions = 4;
	second.damage = 2;
	hero.firstAbility = first;
	hero.secondAbility = second;

	Ability chosen{ ChooseAbility(hero, target) };
	REQUIRE(chosen.name == "Cheap");
}

TEST_CASE("Enough for both: picks stronger after calculating damage") {
	Ability first{};
	Ability second{};
	Fighter hero{};
	Fighter target{};

	first.name = "Weak";
	second.name = "Strong";
	hero.currentAP = 3;
	first.costInActions = 2;
	first.damage = 5;
	first.damageType = DamageType::magic;
	second.costInActions = 2;
	second.damage = 2;
	second.damageType = DamageType::physic;
	hero.firstAbility = first;
	hero.secondAbility = second;
	target.magicResistance = 100;
	target.armor = 0;
	Ability chosen{ ChooseAbility(hero, target) };
	REQUIRE(chosen.name == "Strong");
}

TEST_CASE("No difference: picks the first one") {
	Ability first{};
	Ability second{};
	Fighter hero{};
	Fighter target{};

	first.name = "First";
	second.name = "Second";
	hero.currentAP = 5;
	first.effectType = EffectType::burn;
	second.effectType = EffectType::burn;
	first.damage = 5;
	second.damage = 5;
	first.costInActions = 2;
	second.costInActions = 2;
	hero.firstAbility = first;
	hero.secondAbility = second;
	Ability chosen{ ChooseAbility(hero, target) };
	REQUIRE(chosen.name == "First");
}

TEST_CASE("Equal damage: picks the one with an effect") {
	Ability first{};
	Ability second{};
	Fighter hero{};
	Fighter target{};

	first.name = "Plain";
	second.name = "Burning";
	hero.currentAP = 5;
	first.damage = 2;
	second.damage = 2;
	first.costInActions = 2;
	second.costInActions = 2;
	first.effectType = EffectType::none;
	second.effectType = EffectType::burn;
	hero.firstAbility = first;
	hero.secondAbility = second;

	Ability chosen{ ChooseAbility(hero, target) };
	REQUIRE(chosen.name == "Burning");
}

TEST_CASE("Equal damage and effect: picks the cheaper one") {
	Ability first{};
	Ability second{};
	Fighter hero{};
	Fighter target{};

	first.name = "Expensive";
	second.name = "Cheap";
	hero.currentAP = 5;
	first.damage = 2;
	second.damage = 2;
	first.costInActions = 4;
	second.costInActions = 2;
	first.effectType = EffectType::none;
	second.effectType = EffectType::none;
	hero.firstAbility = first;
	hero.secondAbility = second;

	Ability chosen{ ChooseAbility(hero, target) };
	REQUIRE(chosen.name == "Cheap");
}

TEST_CASE("Fire Ball deals damage and sets the target on fire") {
	Ability fireBall{};
	Fighter target{};
	Fighter attacker{};

	target.health = 10;
	target.magicResistance = 40;
	fireBall.damage = 5;
	fireBall.damageType = DamageType::magic;
	fireBall.power = 2;
	fireBall.turns = 2;
	fireBall.effectType = EffectType::burn;
	Attack(attacker, target, fireBall);
	REQUIRE(target.health == 7);
	REQUIRE(target.burnLeft == 2);
	REQUIRE(target.burnPower == 2);
}

TEST_CASE("Re-applying replaces the effect") {
	Ability fireBall{};
	Fighter target{};
	Fighter attacker{};

	target.health = 10;
	target.magicResistance = 40;
	fireBall.damage = 5;
	fireBall.damageType = DamageType::magic;
	fireBall.power = 2;
	fireBall.turns = 2;
	fireBall.effectType = EffectType::burn;
	Attack(attacker, target, fireBall);
	target.burnLeft = 1;
	Attack(attacker, target, fireBall);
	REQUIRE(target.burnLeft == fireBall.turns);
}

TEST_CASE("An ability with no effect applies nothing") {
	Ability plainStrike{};
	Fighter target{};
	Fighter attacker{};

	target.health = 10;
	target.magicResistance = 40;
	plainStrike.damage = 5;
	plainStrike.damageType = DamageType::magic;
	plainStrike.power = 2;
	plainStrike.turns = 2;
	plainStrike.effectType = EffectType::none;
	Attack(attacker, target, plainStrike);
	REQUIRE(target.burnLeft == 0);
	REQUIRE(target.stunLeft == 0);
}