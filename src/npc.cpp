#include "../include/npc.h"
#include <random>
#include <algorithm>

NPC::NPC(std::string name, std::string type, int x, int y, int move_dist, int kill_dist)
    : name(std::move(name)), type(std::move(type)), x(x), y(y),
      move_distance(move_dist), kill_distance(kill_dist) {}

const std::string &NPC::getName() const { return name; }
const std::string &NPC::getType() const { return type; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }
bool NPC::isAlive() const { return alive; }
void NPC::kill() { alive = false; }

int NPC::getMoveDistance() const { return move_distance; }
int NPC::getKillDistance() const { return kill_distance; }

int &NPC::xRef() { return x; }
int &NPC::yRef() { return y; }

void NPC::move(int map_size)
{
    if (!alive)
        return;

    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dir(0, 3);

    int dx = 0, dy = 0;
    int d = dir(rng);
    if (d == 0)
        dx = move_distance;
    else if (d == 1)
        dx = -move_distance;
    else if (d == 2)
        dy = move_distance;
    else
        dy = -move_distance;

    x = std::clamp(x + dx, 0, map_size - 1);
    y = std::clamp(y + dy, 0, map_size - 1);
}

std::unique_ptr<NPC> NPCFactory::createBear(const std::string &name, int x, int y)
{

    return std::make_unique<NPC>(name, "Bear", x, y, 5, 30);
}

std::unique_ptr<NPC> NPCFactory::createElf(const std::string &name, int x, int y)
{

    return std::make_unique<NPC>(name, "Elf", x, y, 20, 30);
}

std::unique_ptr<NPC> NPCFactory::createBandit(const std::string &name, int x, int y)
{

    return std::make_unique<NPC>(name, "Bandit", x, y, 20, 10);
}