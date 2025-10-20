#include "pokemon.h"
#include <algorithm>
#include <unordered_map>
#include <string>
#include <cctype>
#include <ostream>

// Constructor
Pokemon::Pokemon(std::string n, PokeType t, int hp, int a, int d, int s)
    : name(std::move(n)), type(t), maxHP(hp), curHP(hp), atk(a), def(d), speed(s) {}

// Reset HP before a battle
void Pokemon::reset() { curHP = maxHP; }

// Whether the Pokémon is fainted
bool Pokemon::isFainted() const { return curHP <= 0; }

// Parse a type string (case-insensitive) into the PokeType enum
PokeType parseType(const std::string& s) {
    static const std::unordered_map<std::string, PokeType> map = {
        {"normal",   PokeType::Normal},
        {"fire",     PokeType::Fire},
        {"water",    PokeType::Water},
        {"grass",    PokeType::Grass},
        {"electric", PokeType::Electric},
        {"ice",      PokeType::Ice},
        {"fighting", PokeType::Fighting},
        {"poison",   PokeType::Poison},
        {"ground",   PokeType::Ground},
        {"flying",   PokeType::Flying},
        {"psychic",  PokeType::Psychic},
        {"bug",      PokeType::Bug},
        {"rock",     PokeType::Rock},
        {"ghost",    PokeType::Ghost},
        {"dragon",   PokeType::Dragon},
        {"dark",     PokeType::Dark},
        {"steel",    PokeType::Steel},
        {"fairy",    PokeType::Fairy},
        {"unknown",  PokeType::Unknown}
    };

    std::string lower;
    lower.reserve(s.size());
    for (unsigned char c : s)
        lower.push_back(std::tolower(c));

    auto it = map.find(lower);
    return (it == map.end()) ? PokeType::Unknown : it->second;
}

// Convert PokeType -> human friendly string
std::string typeToString(PokeType t) {
    switch (t) {
        case PokeType::Normal:   return "Normal";
        case PokeType::Fire:     return "Fire";
        case PokeType::Water:    return "Water";
        case PokeType::Grass:    return "Grass";
        case PokeType::Electric: return "Electric";
        case PokeType::Ice:      return "Ice";
        case PokeType::Fighting: return "Fighting";
        case PokeType::Poison:   return "Poison";
        case PokeType::Ground:   return "Ground";
        case PokeType::Flying:   return "Flying";
        case PokeType::Psychic:  return "Psychic";
        case PokeType::Bug:      return "Bug";
        case PokeType::Rock:     return "Rock";
        case PokeType::Ghost:    return "Ghost";
        case PokeType::Dragon:   return "Dragon";
        case PokeType::Dark:     return "Dark";
        case PokeType::Steel:    return "Steel";
        case PokeType::Fairy:    return "Fairy";
        default:                 return "Unknown";
    }
}

// Provide to_string(PokeType) as an alias if any code used that name
std::string to_string(PokeType t) {
    return typeToString(t);
}

// Pretty-print Pokémon (used by menus/debug)
std::ostream& operator<<(std::ostream& os, const Pokemon& p) {
    os << p.name << " [" << typeToString(p.type) << "] "
       << "HP: " << p.curHP << "/" << p.maxHP
       << " ATK: " << p.atk
       << " DEF: " << p.def
       << " SPD: " << p.speed;
    return os;
}
