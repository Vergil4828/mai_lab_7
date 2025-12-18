#include "include/game.h"
#include <iostream>

int main()
{
    Game game;
    game.start();
    std::cout << "Игра завершена!" << std::endl;
    return 0;
}