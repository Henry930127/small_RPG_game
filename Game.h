#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Monster.h"
#include "BattleUI.h"
#include <string>

using namespace std;

class Game {
private:
    Player player;
    Monster monster;
    bool gameOver;
    bool playerWin;
    string lastMessage;

public:
    Game();

    void start();
    void showStoryIntro();
    void showMenu();
    void showAllStatus();
    void playerAttack();
    void usePotion();
    void monsterAttack();
    void checkGameResult();
};

#endif