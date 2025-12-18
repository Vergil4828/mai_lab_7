#pragma once

#include <string>
#include <memory>

class NPC
{
private:
    std::string name;
    std::string type;
    int x, y;
    bool alive{true};
    int move_distance;
    int kill_distance;

public:
    NPC(std::string name, std::string type, int x, int y, int move_dist, int kill_dist);

    const std::string &getName() const;
    const std::string &getType() const;
    int getX() const;
    int getY() const;
    bool isAlive() const;
    void kill();

    void move(int map_size);

    int getMoveDistance() const;
    int getKillDistance() const;

    int &xRef();
    int &yRef();
};

class NPCFactory
{
public:
    static std::unique_ptr<NPC> createBear(const std::string &name, int x, int y);
    static std::unique_ptr<NPC> createElf(const std::string &name, int x, int y);
    static std::unique_ptr<NPC> createBandit(const std::string &name, int x, int y);
};