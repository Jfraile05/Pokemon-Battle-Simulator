#include "sim_manager.h"
#include "manual_battle.h"
#include <iostream>
#include <random>

int main() {
    std::mt19937 rng(std::random_device{}());
    SimManager manager(1000);
    manager.loadPokedexFromCSV("data/pokemon_data.csv");

    bool running = true;
    while (running) {
        std::cout << "\n==============================\n";
        std::cout << "  Pokémon Battle Simulator\n";
        std::cout << "==============================\n";
        std::cout << "1. Manual Battle (Player vs CPU)\n";
        std::cout << "2. Run Demo Simulation (10 battles)\n";
        std::cout << "3. Run Full Simulation (10,000 battles)\n";
        std::cout << "4. Exit\n";
        std::cout << "Choose option: ";

        int choice;
        std::cin >> choice;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 1) {
            ManualBattle manual(rng);
            manual.runManualBattle(manager.getPokedex());
        } else if (choice == 2) {
            manager.runSimulations(10, 2);
        } else if (choice == 3) {
            manager.runSimulations(10000, 4);
        } else if (choice == 4) {
            std::cout << "Thanks for playing! Created by Jorge Fraile.\n";
            running = false;
        } else {
            std::cout << "Invalid option. Try again.\n";
        }

        if (running && choice != 4) {
            std::cout << "\nReturn to main menu? (y/n): ";
            char again;
            std::cin >> again;
            if (again == 'n' || again == 'N') {
                std::cout << "Thanks for playing! Created by Jorge Fraile.\n";
                running = false;
            }
        }
    }

    return 0;
}
