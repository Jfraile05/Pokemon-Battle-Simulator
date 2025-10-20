#ifndef POKEMON_H
#define POKEMON_H

#include <string>
#include <iostream>

enum class PokeType {
    Normal,
    Fire,
    Water,
    Grass,
    Electric,
    Ice,
    Fighting,
    Poison,
    Ground,
    Flying,
    Psychic,
    Bug,
    Rock,
    Ghost,
    Dragon,
    Dark,
    Steel,
    Fairy,
    Unknown
};

class Pokemon {
public:
    std::string name;
    PokeType type;
    int maxHP;
    int curHP;
    int atk;
    int def;
    int speed;

    Pokemon(std::string n, PokeType t, int hp, int a, int d, int s);
    void reset();
    bool isFainted() const;
};

// === Utility Functions ===

// Convert string like "Fire" to PokeType
PokeType parseType(const std::string& s);

// Convert PokeType enum to printable string
std::string typeToString(PokeType t);

// Provide to_string alias for compatibility
std::string to_string(PokeType t);

// Print Pokémon in readable format
std::ostream& operator<<(std::ostream& os, const Pokemon& p);

#endif // POKEMON_H
