#include "sim_manager.h"
#include "battle.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <thread>
#include <numeric>
#include <algorithm>
#include <chrono>

SimManager::SimManager(size_t poolSize) : pool_(poolSize) {
    std::random_device rd;
    rng_.seed(rd());
}

size_t SimManager::loadPokedexFromCSV(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        std::cerr << "⚠️ Could not open " << path << ".\n";
        return 0;
    }

    std::string line;
    size_t count = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string name, type;
        int hp, atk, def, spd;
        char comma;

        if (!(std::getline(ss, name, ',') && std::getline(ss, type, ',') &&
              (ss >> hp >> comma >> atk >> comma >> def >> comma >> spd))) {
            std::istringstream ss2(line);
            if (!(ss2 >> name >> type >> hp >> atk >> def >> spd)) continue;
        }

        auto p = pool_.create(name, parseType(type), hp, atk, def, spd);
        pokedex_.push_back(p);
        ++count;
    }

    std::cout << "Loaded " << count << " Pokémon from file.\n";
    return count;
}

void SimManager::runWorker(size_t count,
                           std::unordered_map<std::string, size_t>& wins,
                           std::vector<int>& rounds,
                           std::vector<int>& damage) {
    std::mt19937 localRng(std::random_device{}());
    Battle battle(localRng);
    std::uniform_int_distribution<size_t> pick(0, pokedex_.size() - 1);

    for (size_t i = 0; i < count; ++i) {
        size_t a = pick(localRng);
        size_t b = pick(localRng);
        while (b == a) b = pick(localRng);

        auto* A = pokedex_[a];
        auto* B = pokedex_[b];
        BattleResult r = battle.simulate(A, B);

        wins[r.winnerName]++;
        rounds.push_back(r.rounds);
        damage.push_back(r.totalDamage);
    }
}

void SimManager::printSummary(const std::unordered_map<std::string, size_t>& wins,
                              const std::vector<int>& rounds,
                              const std::vector<int>& damage) {
    std::cout << "\n--- Simulation Summary ---\n";
    std::vector<std::pair<size_t, std::string>> sorted;
    for (auto& kv : wins) sorted.emplace_back(kv.second, kv.first);
    std::sort(sorted.rbegin(), sorted.rend());

    std::cout << "Top 5 Winners:\n";
    for (size_t i = 0; i < std::min<size_t>(5, sorted.size()); ++i)
        std::cout << "  " << sorted[i].second << " — " << sorted[i].first << " wins\n";

    double avgR = std::accumulate(rounds.begin(), rounds.end(), 0.0) / rounds.size();
    double avgD = std::accumulate(damage.begin(), damage.end(), 0.0) / damage.size();

    std::cout << "Average rounds per battle: " << avgR << "\n";
    std::cout << "Average total damage: " << avgD << "\n";
}

void SimManager::runSimulations(size_t nBattles, size_t threads) {
    if (pokedex_.size() < 2) {
        std::cerr << "Need at least 2 Pokémon.\n";
        return;
    }

    if (!threads) threads = std::thread::hardware_concurrency();
    size_t per = nBattles / threads;

    std::vector<std::thread> pool;
    std::vector<std::unordered_map<std::string, size_t>> winData(threads);
    std::vector<std::vector<int>> roundData(threads), dmgData(threads);

    auto start = std::chrono::steady_clock::now();
    for (size_t t = 0; t < threads; ++t) {
        pool.emplace_back([&, t]() {
            runWorker(per, winData[t], roundData[t], dmgData[t]);
        });
    }

    for (auto& th : pool) th.join();
    auto end = std::chrono::steady_clock::now();

    std::unordered_map<std::string, size_t> totalWins;
    std::vector<int> rounds, dmg;
    for (size_t t = 0; t < threads; ++t) {
        for (auto& kv : winData[t]) totalWins[kv.first] += kv.second;
        rounds.insert(rounds.end(), roundData[t].begin(), roundData[t].end());
        dmg.insert(dmg.end(), dmgData[t].begin(), dmgData[t].end());
    }

    std::cout << "\nSimulated " << nBattles << " battles in "
              << std::chrono::duration<double>(end - start).count() << "s.\n";

    printSummary(totalWins, rounds, dmg);
}
