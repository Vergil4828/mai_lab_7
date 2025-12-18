#include "../include/game.h"
#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <cmath>

Game::Game()
{
    init_npcs();
}

void Game::init_npcs()
{
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> pos(0, width - 1);
    std::uniform_int_distribution<int> type(0, 2);
    std::uniform_int_distribution<int> id(0, 9999);

    for (int i = 0; i < 50; ++i)
    {
        int t = type(rng);
        std::string name = (t == 0 ? "Bear" : t == 1 ? "Elf"
                                                     : "Bandit") +
                           std::to_string(id(rng));
        int x = pos(rng);
        int y = pos(rng);

        if (t == 0)
        {
            npcs.emplace_back(NPCFactory::createBear(name, x, y));
        }
        else if (t == 1)
        {
            npcs.emplace_back(NPCFactory::createElf(name, x, y));
        }
        else
        {
            npcs.emplace_back(NPCFactory::createBandit(name, x, y));
        }
    }
}

void Game::start()
{
    std::thread move_thread(&Game::move_npcs, this);
    std::thread fight_thread(&Game::run_fights, this);
    std::thread print_thread(&Game::print_map, this);

    std::this_thread::sleep_for(std::chrono::seconds(30));

    {
        std::lock_guard<std::mutex> lock(game_mutex);
        game_over = true;
    }
    cv.notify_all();

    move_thread.join();
    fight_thread.join();
    print_thread.join();
}

void Game::move_npcs()
{
    while (!game_over)
    {
        for (auto &npc : npcs)
        {
            if (npc->isAlive())
            {
                npc->move(width);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::run_fights()
{
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dice(1, 6);

    while (!game_over)
    {
        {
            std::lock_guard<std::mutex> lock(game_mutex);

            for (auto &attacker : npcs)
            {
                if (!attacker->isAlive())
                    continue;

                for (auto &defender : npcs)
                {
                    if (attacker.get() == defender.get() || !defender->isAlive())
                        continue;

                    double dist = std::hypot(attacker->getX() - defender->getX(),
                                             attacker->getY() - defender->getY());

                    if (dist <= attacker->getKillDistance())
                    {
                        int attack = dice(rng);
                        int defense = dice(rng);

                        std::cout << attacker->getType() << " (" << attacker->getName() << ") атакует "
                                  << defender->getType() << " (" << defender->getName() << ") ["
                                  << attack << " vs " << defense << "]\n";

                        if (attack > defense)
                        {
                            defender->kill();
                            std::cout << attacker->getType() << " (" << attacker->getName() << ") убил "
                                      << defender->getType() << " (" << defender->getName() << ")!\n";
                        }
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Game::print_map()
{
    while (!game_over)
    {
        std::lock_guard<std::mutex> lock(game_mutex);
        std::cout << "Карта NPC: " << std::endl;
        for (const auto &npc : npcs)
        {
            if (npc->isAlive())
            {
                std::cout << npc->getType() << " " << npc->getName() << " находится на ("
                          << npc->getX() << ", " << npc->getY() << ")" << std::endl;
            }
        }
        std::cout << "------------------------" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}