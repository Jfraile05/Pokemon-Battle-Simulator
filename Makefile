CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
LDFLAGS = -pthread
SRCS = src/main.cpp src/pokemon.cpp src/battle.cpp src/sim_manager.cpp src/manual_battle.cpp
TARGET = battle_sim

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
