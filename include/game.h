#pragma once

#include "npc.h"
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

class Game
{
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    const int width = 100;
    const int height = 100;

    std::mutex game_mutex;
    std::condition_variable cv;
    std::atomic<bool> game_over{false};

public:
    Game();
    void start();

private:
    void init_npcs();
    void move_npcs();
    void run_fights();
    void print_map();
};