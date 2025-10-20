#include "manual_battle.h"
#include "battle.h"
#include "pokemon.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <unordered_map>
#include <limits>
#include <cctype>

// === ANSI COLORS ===
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define GRAY    "\033[90m"
#define BOLD    "\033[1m"

ManualBattle::ManualBattle(std::mt19937& rng) : rng_(rng) {}

// dialog helper
void ManualBattle::printDialog(const std::string& msg, int delayMs) {
    std::cout << msg << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
}

// color for types
std::string ManualBattle::typeColor(PokeType type) {
    switch (type) {
        case PokeType::Normal:   return "\033[37m";   // White / gray
        case PokeType::Fire:     return "\033[31m";   // Red
        case PokeType::Water:    return "\033[34m";   // Blue
        case PokeType::Grass:    return "\033[32m";   // Green
        case PokeType::Electric: return "\033[33m";   // Yellow
        case PokeType::Rock:     return "\033[38;5;130m"; // Brownish
        case PokeType::Psychic:  return "\033[35m";   // Magenta
        case PokeType::Ghost:    return "\033[38;5;99m";  // Purple
        case PokeType::Dark:     return "\033[90m";   // Gray/Dark
        case PokeType::Flying:   return "\033[36m";   // Cyan
        case PokeType::Ground:   return "\033[38;5;94m";  // Tan
        case PokeType::Ice:      return "\033[38;5;117m"; // Light Blue
        case PokeType::Fighting: return "\033[38;5;166m"; // Orange
        case PokeType::Poison:   return "\033[38;5;129m"; // Purple-Pink
        case PokeType::Bug:      return "\033[38;5;64m";  // Olive green
        case PokeType::Steel:    return "\033[38;5;250m"; // Light gray-silver
        case PokeType::Fairy:    return "\033[38;5;213m"; // Pink
        case PokeType::Dragon:   return "\033[38;5;57m";  // Indigo / Dark blue
        default: return RESET;
    }
}

// HP bar display
void ManualBattle::displayHP(const Pokemon* a, const Pokemon* b, int playerShields, int enemyShields) {
    int barLen = 20;
    auto makeBar = [&](int cur, int max) {
        double ratio = (max > 0) ? (double)cur / max : 0.0;
        int filled = std::max(0, std::min(barLen, (int)std::round(ratio * barLen)));
        std::string bar = std::string(filled, '#') + std::string(barLen - filled, '-');
        const char* color = (ratio > 0.6 ? GREEN : ratio > 0.3 ? YELLOW : RED);
        return std::string(color) + bar + RESET;
    };

    std::cout << "\n" << BOLD << "You: " << RESET << BOLD << a->name << RESET
              << " " << typeColor(a->type) << typeToString(a->type) << RESET
              << "  [" << makeBar(a->curHP, a->maxHP) << "] "
              << a->curHP << "/" << a->maxHP
              << "  🛡️x" << playerShields << "\n";

    std::cout << BOLD << "CPU: " << RESET << BOLD << b->name << RESET
              << " " << typeColor(b->type) << typeToString(b->type) << RESET
              << "  [" << makeBar(b->curHP, b->maxHP) << "] "
              << b->curHP << "/" << b->maxHP
              << "  🛡️x" << enemyShields << "\n";
}

// robust y/n
bool ManualBattle::promptYesNo(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt << " (y/n): ";
        if (!(std::cin >> s)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (!s.empty()) {
            char c = std::tolower((unsigned char)s[0]);
            if (c == 'y') return true;
            if (c == 'n') return false;
        }
        std::cout << "Please enter 'y' or 'n'.\n";
    }
}

// choose action
int ManualBattle::playerChooseAction() {
    int choice = 0;
    while (true) {
        std::cout << CYAN << "\nChoose your action:\n" << RESET;
        std::cout << "1. Quick Attack\n";
        std::cout << "2. Power Strike\n";
        std::cout << "3. Guard Break\n";
        std::cout << "4. Rest (recover HP)\n";
        std::cout << "5. Switch Pokémon\n";
        std::cout << "Choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 5) break;
        std::cout << "Invalid input. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return choice;
}

// paged list
Pokemon* ManualBattle::selectFromPagedList(const std::vector<Pokemon*>& list) {
    if (list.empty()) return nullptr;
    int perPage = 10;
    int page = 0;
    std::string input;
    while (true) {
        int totalPages = (list.size() + perPage - 1) / perPage;
        int start = page * perPage;
        int end = std::min((int)list.size(), start + perPage);

        std::cout << "\n--- Showing " << start + 1 << "-" << end
                  << " of " << list.size() << " (page " << page + 1 << "/" << totalPages << ") ---\n";

        for (int i = start; i < end; ++i) {
            std::cout << (i - start + 1) << ". " << list[i]->name
                      << "  (HP " << list[i]->maxHP << ", ATK " << list[i]->atk
                      << ", DEF " << list[i]->def << ", SPD " << list[i]->speed << ")\n";
        }

        std::cout << "[n] next | [b] back | [1-" << (end - start) << "] choose: ";
        std::cin >> input;
        if (input == "n") {
            if (page + 1 < totalPages) page++;
            else std::cout << "Already at last page.\n";
        } else if (input == "b") {
            if (page > 0) page--;
            else std::cout << "Already at first page.\n";
        } else {
            try {
                int num = std::stoi(input);
                int idx = start + num - 1;
                if (num >= 1 && num <= (end - start) && idx >= 0 && idx < (int)list.size())
                    return list[idx];
            } catch (...) {
                std::cout << "Invalid input.\n";
            }
        }
    }
}

// choose by type
Pokemon* ManualBattle::choosePokemonByType(std::vector<Pokemon*>& pokedex) {
    std::vector<PokeType> types = {
        PokeType::Normal, PokeType::Fire, PokeType::Water, PokeType::Grass,
        PokeType::Electric, PokeType::Rock, PokeType::Psychic, PokeType::Ghost,
        PokeType::Dark, PokeType::Flying, PokeType::Ground, PokeType::Ice,
        PokeType::Fighting, PokeType::Poison, PokeType::Bug, PokeType::Steel,
        PokeType::Fairy, PokeType::Dragon
    };

    std::cout << "\nChoose a Pokémon type:\n";
    for (size_t i = 0; i < types.size(); ++i)
        std::cout << (i + 1) << ". " << typeColor(types[i]) << typeToString(types[i]) << RESET << "\n";

    int tChoice = 0;
    while (!(std::cin >> tChoice) || tChoice < 1 || tChoice > (int)types.size()) {
        std::cout << "Invalid choice. Enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    PokeType chosenType = types[tChoice - 1];
    std::vector<Pokemon*> subset;
    for (auto* p : pokedex)
        if (p->type == chosenType)
            subset.push_back(p);

    if (subset.empty()) {
        std::cout << "No Pokémon of that type. Showing all instead.\n";
        subset = pokedex;
    }

    std::cout << "You and CPU will each have 3 shields at the start of the battle.\n";
    return selectFromPagedList(subset);
}

// team setup
std::vector<Pokemon*> ManualBattle::chooseTeam(std::vector<Pokemon*>& pokedex, int count) {
    std::vector<Pokemon*> team;
    std::cout << "\n=== Build Your Team (" << count << " Pokémon) ===\n";
    for (int i = 0; i < count; ++i) {
        std::cout << "\nChoose Pokémon #" << (i + 1) << ":\n";
        Pokemon* p = choosePokemonByType(pokedex);
        team.push_back(p);
        std::cout << p->name << " added to your team!\n";
    }
    return team;
}

// CPU random team
std::vector<Pokemon*> ManualBattle::generateEnemyTeam(std::vector<Pokemon*>& pokedex, int count) {
    std::uniform_int_distribution<size_t> pick(0, pokedex.size() - 1);
    std::vector<Pokemon*> team;
    while (team.size() < (size_t)count) {
        Pokemon* p = pokedex[pick(rng_)];
        if (std::find(team.begin(), team.end(), p) == team.end())
            team.push_back(p);
    }
    return team;
}

// CPU shield logic
bool ManualBattle::cpuShouldUseShield(Pokemon* cpu, int incomingDamage, int shieldsLeft) {
    if (shieldsLeft <= 0) return false;
    int projected = cpu->curHP - incomingDamage;
    double ratio = (double)cpu->curHP / cpu->maxHP;
    if (projected <= 0) return true;
    if (ratio < 0.25) return (std::uniform_int_distribution<int>(0,99)(rng_) < 85);
    if (ratio < 0.50) return (std::uniform_int_distribution<int>(0,99)(rng_) < 45);
    if (incomingDamage > cpu->maxHP / 3) return (std::uniform_int_distribution<int>(0,99)(rng_) < 35);
    return false;
}

// fight
void ManualBattle::fightTeams(std::vector<Pokemon*>& playerTeam, std::vector<Pokemon*>& enemyTeam) {
    int totalRounds = 0, dmgDealt = 0, dmgTaken = 0, pShieldsUsed = 0, cShieldsUsed = 0, pSwitches = 0;
    int pShields = 3, eShields = 3;

    Battle battle(rng_);
    printDialog("\n🔥 3v3 Battle Begins! 🔥", 700);

    size_t pIdx = 0, eIdx = 0;
    for (auto* p : playerTeam) p->reset();
    for (auto* e : enemyTeam) e->reset();

    while (pIdx < playerTeam.size() && eIdx < enemyTeam.size()) {
        Pokemon* player = playerTeam[pIdx];
        Pokemon* enemy  = enemyTeam[eIdx];

        printDialog("\n⚔️ " + player->name + " VS " + enemy->name, 600);

        while (!player->isFainted() && !enemy->isFainted()) {
            displayHP(player, enemy, pShields, eShields);
            totalRounds++;

            int act = playerChooseAction();
            if (act == 5) { // switch
                std::vector<Pokemon*> opts;
                for (size_t i = 0; i < playerTeam.size(); ++i)
                    if (i != pIdx && !playerTeam[i]->isFainted()) opts.push_back(playerTeam[i]);
                if (opts.empty()) {
                    printDialog("No Pokémon left to switch to!");
                } else {
                    std::cout << "\nChoose Pokémon to switch to:\n";
                    for (size_t i = 0; i < opts.size(); ++i)
                        std::cout << (i + 1) << ". " << opts[i]->name << " (HP " << opts[i]->curHP << ")\n";
                    int s;
                    while (!(std::cin >> s) || s < 1 || s > (int)opts.size()) {
                        std::cout << "Invalid. Choose number: ";
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    }
                    Pokemon* newP = opts[s - 1];
                    for (size_t i = 0; i < playerTeam.size(); ++i)
                        if (playerTeam[i] == newP) pIdx = i;
                    pSwitches++;
                    player = playerTeam[pIdx];
                    printDialog("You switched to " + player->name + "!");
                }
            } else {
                // --- Player Attack ---
                int base = std::max(1, player->atk - enemy->def / 2);
                int dmg = (act == 1 ? base + rand() % 4 :
                           act == 2 ? (int)((base + 5) * 1.5) :
                           act == 3 ? (int)((base + 3) * 1.3) : 0);
                double typeMult = battle.typeEffectiveness(player->type, enemy->type);
                dmg = (int)(dmg * typeMult);

                if (typeMult > 1.0) printDialog("It's super effective! ⚡", 400);
                else if (typeMult < 1.0 && typeMult > 0.0) printDialog("It's not very effective...", 400);
                else if (typeMult == 0.0) printDialog("It had no effect!", 400);

                bool enemyBlock = cpuShouldUseShield(enemy, dmg, eShields);
                if (enemyBlock) {
                    eShields--;
                    cShieldsUsed++;
                    dmg = 0; // FULL block
                    printDialog(enemy->name + " used a shield!");
                }
                
                enemy->curHP = std::max(0, enemy->curHP - dmg);
                dmgDealt += dmg;
                printDialog(player->name + " dealt " + std::to_string(dmg) + " damage!");

                if (enemy->isFainted()) {
                    printDialog(enemy->name + " fainted!");
                    eIdx++;
                    break;
                }
            }

            // --- Enemy Turn ---
            int eMove = std::uniform_int_distribution<int>(1,3)(rng_);
            int eBase = std::max(1, enemy->atk - player->def / 2);
            int eDmg = (eMove == 1 ? eBase + rand() % 4 :
                        eMove == 2 ? (int)((eBase + 5) * 1.4) :
                        (int)((eBase + 3) * 1.2));

            double eMult = battle.typeEffectiveness(enemy->type, player->type);
            eDmg = (int)(eDmg * eMult);

            if (eMult > 1.0) printDialog("It's super effective!", 400);
            else if (eMult < 1.0 && eMult > 0.0) printDialog("It's not very effective...", 400);
            else if (eMult == 0.0) printDialog("It had no effect!", 400);

            bool pBlock = false;
            if (pShields > 0) {
                std::cout << "\nIncoming attack: " << eDmg << " damage.\n";
                if (promptYesNo("Use a shield?")) {
                    pShields--;
                    pShieldsUsed++;
                    pBlock = true;
                    eDmg = 0; // FULL block
                    printDialog(player->name + " blocked with a shield!");
                }
            }

            player->curHP = std::max(0, player->curHP - eDmg);
            dmgTaken += eDmg;
            printDialog(enemy->name + " hit for " + std::to_string(eDmg) + " damage!");

            if (player->isFainted()) {
                printDialog(player->name + " fainted!");
                pIdx++;
                break;
            }
        }
    }

    bool allPlayerFainted = std::all_of(playerTeam.begin(), playerTeam.end(),
    [](Pokemon* p){ return p->isFainted(); });
    bool allEnemyFainted = std::all_of(enemyTeam.begin(), enemyTeam.end(),
    [](Pokemon* p){ return p->isFainted(); });

    bool win = !allPlayerFainted && allEnemyFainted;

    showPostBattleSummary(totalRounds, dmgDealt, dmgTaken, pShieldsUsed, cShieldsUsed, pSwitches, win);

}

// summary
void ManualBattle::showPostBattleSummary(int rounds, int dealt, int taken,
                                         int pShields, int cShields, int switches, bool win) {
    std::cout << "\n--------------------------------\n";
    std::cout << "           Battle Summary        \n";
    std::cout << "--------------------------------\n";
    std::cout << "Rounds fought: " << rounds << "\n";
    std::cout << "Damage dealt: " << dealt << "\n";
    std::cout << "Damage taken: " << taken << "\n";
    std::cout << "Your shields used: " << pShields << "\n";
    std::cout << "CPU shields used: " << cShields << "\n";
    std::cout << "Switches used: " << switches << "\n";
    std::cout << "Outcome: " << (win ? "🏆 Victory!" : "💀 Defeat...") << "\n";
    std::cout << "--------------------------------\n";
}

// main loop
void ManualBattle::runManualBattle(std::vector<Pokemon*>& pokedex) {
    std::cout << BOLD << CYAN <<
R"(
╔════════════════════════════════════╗
║      P O K É M O N   B A T T L E   ║
║           S I M U L A T O R        ║
╚════════════════════════════════════╝
)" << RESET << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(600));

    bool again = true;
    while (again) {
        auto playerTeam = chooseTeam(pokedex, 3);
        auto enemyTeam = generateEnemyTeam(pokedex, 3);
        fightTeams(playerTeam, enemyTeam);
        again = promptYesNo("\nPlay again?");
    }
    std::cout << "\nThanks for playing! ✨\n";
    std::cout << "Created by Jorge Fraile\n";
}
