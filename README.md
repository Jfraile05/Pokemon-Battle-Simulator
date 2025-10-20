# 🎮 Pokémon Battle Simulator

A fully interactive **C++ Pokémon Battle Simulator** built from scratch!  
Featuring **type effectiveness**, **shields**, **3v3 team battles**, and **real-time strategy decision-making** — all in your terminal.  

---

## 🧠 Overview
This project simulates classic Pokémon-style battles using **object-oriented C++**, **modular architecture**, and **data-driven logic**.  
Each Pokémon has unique stats (HP, ATK, DEF, SPD, TYPE), and battles are influenced by **type advantages**, **shield mechanics**, and **critical choices** during combat.

---

## ⚔️ Features
- 🧩 **Full Type Matchups:** 18 Pokémon types with accurate 2x / 0.5x / 0x effectiveness multipliers  
- 🛡️ **Shield Mechanics:** Blocks 100% of incoming damage (limited to 3 shields per side)  
- 🔁 **3v3 Team Battles:** Choose from hundreds of Pokémon to form your squad  
- ⚡ **Dynamic Combat:** Quick Attack, Power Strike, Guard Break, and Rest actions  
- 🔄 **Switch Pokémon:** Strategically swap to counter your opponent  
- 🧮 **Battle Summary:** End-of-battle stats include total damage, shields used, and win/loss outcome  
- 🎨 **Color-Coded Type Display:** Every Pokémon type has its own vibrant ANSI color  
- 🧠 **Smart AI:** CPU decides when to use shields based on HP and damage prediction  

---

## 🧱 Project Structure
Pokemon-Battle-Simulator/
├── include/
│ ├── battle.h
│ ├── manual_battle.h
│ ├── pokemon.h
│ └── sim_manager.h
├── src/
│ ├── battle.cpp
│ ├── manual_battle.cpp
│ ├── pokemon.cpp
│ ├── sim_manager.cpp
│ └── main.cpp
├── data/
│ └── pokedex.csv
├── Makefile
└── README.md

---

## 🧩 Technical Highlights
- **Language:** C++17  
- **Design Pattern:** Object-Oriented Programming (OOP)  
- **Core Modules:**
  - Pokemon — Data model for stats and typing  
  - Battle — Core combat logic and type damage calculation  
  - ManualBattle — Player interaction, shields, and turn loop  
  - SimManager — Game setup and flow control  
- **Threading:** Uses <thread> and <chrono> for natural pacing  
- **Terminal UI:** ANSI color formatting for immersive gameplay  

---

## 🚀 Getting Started

### 1️⃣ Clone the Repository
git clone https://github.com/Jfraile05/Pokemon-Battle-Simulator.git
cd Pokemon-Battle-Simulator

2️⃣ Build the Project
make

3️⃣ Run the Game
./battle_sim
🧩 Controls
Action	Description
1	Quick Attack — fast, low damage
2	Power Strike — slower, high damage
3	Guard Break — moderate damage with chance to reduce defense
4	Rest — recover health
5	Switch Pokémon — choose another from your team

🧠 Example Gameplay
🔥 3v3 Battle Begins! 🔥
⚔️ Charizard VS Blastoise

You: Charizard Fire  [####################] 78/78 🛡️x3
CPU: Blastoise Water [####################] 79/79 🛡️x3

Choose your action:
1. Quick Attack
2. Power Strike
3. Guard Break
4. Rest (recover HP)
5. Switch Pokémon
Choice: 1
It's not very effective...
Charizard dealt 20 damage!
Blastoise used a shield!
🧩 Future Improvements
🌍 Add weather effects (Rain, Sunlight, Sandstorm)

🧬 Add move-specific data from CSV

🎮 Add XP and leveling system

💾 Save/Load teams

👨‍💻 Author
Jorge Fraile
📍 Florida State University (FSU)
🚀 Passionate about C++, systems design, and interactive simulations
“Code like a trainer, debug like a champion.” 💫
