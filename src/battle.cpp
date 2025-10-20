#include "battle.h"
#include <algorithm>
#include <unordered_map>
#include <cmath>

Battle::Battle(std::mt19937& r) : rng(r) {}

// --- TYPE EFFECTIVENESS TABLE ---
float Battle::typeEffectiveness(PokeType atk, PokeType def) {
    static const std::unordered_map<PokeType, std::unordered_map<PokeType, float>> chart = {
        {PokeType::Normal,   {{PokeType::Rock, 0.5f}, {PokeType::Steel, 0.5f}, {PokeType::Ghost, 0.0f}}},
        {PokeType::Fire,     {{PokeType::Grass, 2.0f}, {PokeType::Ice, 2.0f}, {PokeType::Bug, 2.0f}, {PokeType::Steel, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Water, 0.5f}, {PokeType::Rock, 0.5f}, {PokeType::Dragon, 0.5f}}},
        {PokeType::Water,    {{PokeType::Fire, 2.0f}, {PokeType::Ground, 2.0f}, {PokeType::Rock, 2.0f},
                              {PokeType::Water, 0.5f}, {PokeType::Grass, 0.5f}, {PokeType::Dragon, 0.5f}}},
        {PokeType::Grass,    {{PokeType::Water, 2.0f}, {PokeType::Ground, 2.0f}, {PokeType::Rock, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Grass, 0.5f}, {PokeType::Poison, 0.5f},
                              {PokeType::Flying, 0.5f}, {PokeType::Bug, 0.5f}, {PokeType::Dragon, 0.5f}, {PokeType::Steel, 0.5f}}},
        {PokeType::Electric, {{PokeType::Water, 2.0f}, {PokeType::Flying, 2.0f},
                              {PokeType::Grass, 0.5f}, {PokeType::Electric, 0.5f}, {PokeType::Dragon, 0.5f}, {PokeType::Ground, 0.0f}}},
        {PokeType::Ice,      {{PokeType::Grass, 2.0f}, {PokeType::Ground, 2.0f}, {PokeType::Flying, 2.0f}, {PokeType::Dragon, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Water, 0.5f}, {PokeType::Ice, 0.5f}, {PokeType::Steel, 0.5f}}},
        {PokeType::Fighting, {{PokeType::Normal, 2.0f}, {PokeType::Ice, 2.0f}, {PokeType::Rock, 2.0f}, {PokeType::Dark, 2.0f}, {PokeType::Steel, 2.0f},
                              {PokeType::Poison, 0.5f}, {PokeType::Flying, 0.5f}, {PokeType::Psychic, 0.5f}, {PokeType::Bug, 0.5f}, {PokeType::Fairy, 0.5f},
                              {PokeType::Ghost, 0.0f}}},
        {PokeType::Poison,   {{PokeType::Grass, 2.0f}, {PokeType::Fairy, 2.0f},
                              {PokeType::Poison, 0.5f}, {PokeType::Ground, 0.5f}, {PokeType::Rock, 0.5f}, {PokeType::Ghost, 0.5f}, {PokeType::Steel, 0.0f}}},
        {PokeType::Ground,   {{PokeType::Fire, 2.0f}, {PokeType::Electric, 2.0f}, {PokeType::Poison, 2.0f}, {PokeType::Rock, 2.0f}, {PokeType::Steel, 2.0f},
                              {PokeType::Grass, 0.5f}, {PokeType::Bug, 0.5f}, {PokeType::Flying, 0.0f}}},
        {PokeType::Flying,   {{PokeType::Grass, 2.0f}, {PokeType::Fighting, 2.0f}, {PokeType::Bug, 2.0f},
                              {PokeType::Electric, 0.5f}, {PokeType::Rock, 0.5f}, {PokeType::Steel, 0.5f}}},
        {PokeType::Psychic,  {{PokeType::Fighting, 2.0f}, {PokeType::Poison, 2.0f},
                              {PokeType::Psychic, 0.5f}, {PokeType::Steel, 0.5f}, {PokeType::Dark, 0.0f}}},
        {PokeType::Bug,      {{PokeType::Grass, 2.0f}, {PokeType::Psychic, 2.0f}, {PokeType::Dark, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Fighting, 0.5f}, {PokeType::Poison, 0.5f},
                              {PokeType::Flying, 0.5f}, {PokeType::Ghost, 0.5f}, {PokeType::Steel, 0.5f}, {PokeType::Fairy, 0.5f}}},
        {PokeType::Rock,     {{PokeType::Fire, 2.0f}, {PokeType::Ice, 2.0f}, {PokeType::Flying, 2.0f}, {PokeType::Bug, 2.0f},
                              {PokeType::Fighting, 0.5f}, {PokeType::Ground, 0.5f}, {PokeType::Steel, 0.5f}}},
        {PokeType::Ghost,    {{PokeType::Psychic, 2.0f}, {PokeType::Ghost, 2.0f},
                              {PokeType::Dark, 0.5f}, {PokeType::Normal, 0.0f}}},
        {PokeType::Dragon,   {{PokeType::Dragon, 2.0f}, {PokeType::Steel, 0.5f}, {PokeType::Fairy, 0.0f}}},
        {PokeType::Dark,     {{PokeType::Psychic, 2.0f}, {PokeType::Ghost, 2.0f},
                              {PokeType::Fighting, 0.5f}, {PokeType::Dark, 0.5f}, {PokeType::Fairy, 0.5f}}},
        {PokeType::Steel,    {{PokeType::Ice, 2.0f}, {PokeType::Rock, 2.0f}, {PokeType::Fairy, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Water, 0.5f}, {PokeType::Electric, 0.5f}, {PokeType::Steel, 0.5f}}},
        {PokeType::Fairy,    {{PokeType::Fighting, 2.0f}, {PokeType::Dragon, 2.0f}, {PokeType::Dark, 2.0f},
                              {PokeType::Fire, 0.5f}, {PokeType::Poison, 0.5f}, {PokeType::Steel, 0.5f}}}
    };

    if (chart.count(atk) && chart.at(atk).count(def))
        return chart.at(atk).at(def);
    return 1.0f;
}

// --- DAMAGE CALCULATION ---
int Battle::computeDamage(const Pokemon& atk, const Pokemon& def, float mod) {
    int base = std::max(1, atk.atk - def.def / 2);
    std::uniform_int_distribution<int> var(0, 5);
    return static_cast<int>((base + var(rng)) * mod);
}

// --- MAIN BATTLE SIMULATION ---
BattleResult Battle::simulate(Pokemon* pA, Pokemon* pB) {
    pA->reset(); pB->reset();
    int totalDamage = 0, rounds = 0;
    std::uniform_int_distribution<int> crit(0, 99);

    while (!pA->isFainted() && !pB->isFainted() && rounds < 1000) {
        ++rounds;
        bool aFirst = pA->speed >= pB->speed;
        Pokemon *atk = aFirst ? pA : pB, *def = aFirst ? pB : pA;

        float mod = typeEffectiveness(atk->type, def->type);
        int dmg = computeDamage(*atk, *def, mod);
        if (crit(rng) < 3) dmg *= 2;  // 3% crit chance
        def->curHP -= dmg;
        totalDamage += dmg;

        if (def->isFainted()) break;

        mod = typeEffectiveness(def->type, atk->type);
        int dmg2 = computeDamage(*def, *atk, mod);
        if (crit(rng) < 3) dmg2 *= 2;
        atk->curHP -= dmg2;
        totalDamage += dmg2;
    }

    BattleResult res;
    res.winnerName = pA->isFainted() ? pB->name : pA->name;
    res.loserName  = pA->isFainted() ? pA->name : pB->name;
    res.rounds = rounds;
    res.totalDamage = totalDamage;
    return res;
}
