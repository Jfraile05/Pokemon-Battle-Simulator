#ifndef MANUAL_BATTLE_H
#define MANUAL_BATTLE_H

#include "pokemon.h"
#include <random>
#include <vector>
#include <string>

class ManualBattle {
public:
    explicit ManualBattle(std::mt19937& rng);
    void runManualBattle(std::vector<Pokemon*>& pokedex);

private:
    std::mt19937& rng_;

    // UI helpers
    void printDialog(const std::string& msg, int delayMs = 600);
    void displayHP(const Pokemon* a, const Pokemon* b, int playerShields, int enemyShields);

    // Player inputs (robust)
    int playerChooseAction(); // 1=Quick,2=Power,3=GuardBreak,4=Rest,5=Switch
    bool promptYesNo(const std::string& prompt);

    // Selection
    Pokemon* choosePokemonByType(std::vector<Pokemon*>& pokedex);
    Pokemon* selectFromPagedList(const std::vector<Pokemon*>& list);
    std::vector<Pokemon*> chooseTeam(std::vector<Pokemon*>& pokedex, int count);
    std::vector<Pokemon*> generateEnemyTeam(std::vector<Pokemon*>& pokedex, int count);

    // Battle logic
    void fightTeams(std::vector<Pokemon*>& playerTeam, std::vector<Pokemon*>& enemyTeam);

    // Shield AI
    bool cpuShouldUseShield(Pokemon* cpu, int incomingDamage, int shieldsLeft);

    // Stats & summary
    void showPostBattleSummary(int rounds, int dmgDealt, int dmgTaken,
                               int playerShieldsUsed, int cpuShieldsUsed,
                               int switchesUsed, bool victory);

    // UI / color
    std::string typeColor(PokeType type);
};

#endif
