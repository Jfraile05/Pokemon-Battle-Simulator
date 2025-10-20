#ifndef SIM_MANAGER_H
#define SIM_MANAGER_H

#include "pokemon.h"
#include "mempool.h"
#include "battle.h"
#include <vector>
#include <random>
#include <unordered_map>

class SimManager {
public:
    explicit SimManager(size_t poolSize = 2048);
    size_t loadPokedexFromCSV(const std::string& path);
    void runSimulations(size_t nBattles, size_t threads = 0);
    std::vector<Pokemon*>& getPokedex() { return pokedex_; }
    const std::vector<Pokemon*>& getPokedex() const { return pokedex_; }

private:
    MemPool<Pokemon> pool_;
    std::vector<Pokemon*> pokedex_;
    std::mt19937 rng_;

    void runWorker(size_t count,
                   std::unordered_map<std::string, size_t>& wins,
                   std::vector<int>& rounds,
                   std::vector<int>& damage);
    void printSummary(const std::unordered_map<std::string, size_t>& wins,
                      const std::vector<int>& rounds,
                      const std::vector<int>& damage);
};

#endif
