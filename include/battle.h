#ifndef BATTLE_H
#define BATTLE_H

#include "pokemon.h"
#include <random>
#include <string>

// Battle result structure
struct BattleResult {
    std::string winnerName;
    std::string loserName;
    int rounds = 0;
    int totalDamage = 0;
};

class Battle {
private:
    std::mt19937& rng;  // reference RNG for consistency

public:
    Battle(std::mt19937& r);

    // Public so ManualBattle can call it
    float typeEffectiveness(PokeType atk, PokeType def);
    int computeDamage(const Pokemon& atk, const Pokemon& def, float mod);
    BattleResult simulate(Pokemon* pA, Pokemon* pB);
};

#endif
