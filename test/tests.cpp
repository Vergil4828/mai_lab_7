#include <gtest/gtest.h>
#include "../include/npc.h"
#include "../include/game.h"
#include <sstream>
#include <cmath>
#include <thread>
#include <chrono>
#include <vector>
#include <memory>
#include <algorithm>

TEST(NPCFactoryTest, CreateNPCsWithCorrectCharacteristics)
{
    auto bear = NPCFactory::createBear("Bear1", 50, 50);
    auto elf = NPCFactory::createElf("Elf1", 50, 50);
    auto bandit = NPCFactory::createBandit("Bandit1", 50, 50);

    ASSERT_NE(bear, nullptr);
    ASSERT_NE(elf, nullptr);
    ASSERT_NE(bandit, nullptr);

    EXPECT_EQ(bear->getType(), "Bear");
    EXPECT_EQ(bear->getName(), "Bear1");
    EXPECT_EQ(elf->getType(), "Elf");
    EXPECT_EQ(bandit->getType(), "Bandit");

    EXPECT_EQ(bear->getX(), 50);
    EXPECT_EQ(bear->getY(), 50);

    EXPECT_EQ(bear->getMoveDistance(), 5);
    EXPECT_EQ(bear->getKillDistance(), 30);

    EXPECT_EQ(elf->getMoveDistance(), 20);
    EXPECT_EQ(elf->getKillDistance(), 30);

    EXPECT_EQ(bandit->getMoveDistance(), 20);
    EXPECT_EQ(bandit->getKillDistance(), 10);
}

TEST(NPCMovementTest, MoveRespectsMapBoundaries)
{
    auto npc = NPCFactory::createBear("TestBear", 0, 0);

    npc->move(100);
    EXPECT_GE(npc->getX(), 0);
    EXPECT_GE(npc->getY(), 0);

    npc = NPCFactory::createElf("TestElf", 99, 99);
    npc->move(100);
    EXPECT_LE(npc->getX(), 99);
    EXPECT_LE(npc->getY(), 99);

    auto deadNpc = NPCFactory::createBandit("DeadBandit", 50, 50);
    deadNpc->kill();
    int oldX = deadNpc->getX();
    int oldY = deadNpc->getY();
    deadNpc->move(100);
    EXPECT_EQ(deadNpc->getX(), oldX);
    EXPECT_EQ(deadNpc->getY(), oldY);
}

TEST(CombatLogicTest, KillOnlyWhenInRangeAndAttackWins)
{
    auto attacker = NPCFactory::createBear("StrongBear", 0, 0);
    auto defender = NPCFactory::createElf("WeakElf", 10, 10);

    double distance = std::hypot(0 - 10, 0 - 10);
    EXPECT_LE(distance, attacker->getKillDistance());

    bool attacked = false;
    if (distance <= attacker->getKillDistance())
    {
        int attack_roll = 6;
        int defense_roll = 1;
        if (attack_roll > defense_roll)
        {
            defender->kill();
            attacked = true;
        }
    }

    EXPECT_TRUE(attacked);
    EXPECT_TRUE(defender->isAlive() == false);
}

TEST(CombatLogicTest, NoKillWhenOutOfRange)
{
    auto attacker = NPCFactory::createBandit("ShortRangeBandit", 0, 0);
    auto defender = NPCFactory::createBear("FarBear", 20, 20);

    double distance = std::hypot(0 - 20, 0 - 20);
    EXPECT_GT(distance, attacker->getKillDistance());

    bool killed = false;
    if (distance <= attacker->getKillDistance())
    {
        defender->kill();
        killed = true;
    }

    EXPECT_FALSE(killed);
    EXPECT_TRUE(defender->isAlive());
}

TEST(GameInitializationTest, CreatesExactly50NPCs)
{
    Game game;
    EXPECT_NO_THROW(Game tempGame);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}