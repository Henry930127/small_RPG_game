#ifndef BATTLEUI_H
#define BATTLEUI_H

#include <iostream>
#include <string>
#include "Player.h"
#include "Monster.h"

using namespace std;

class BattleUI {
public:
    static void clearScreen();
    static void printTitle();
    static void printMonsterArt(string monsterName);
    static void printHpBar(string label, int currentHp, int maxHp);
    static void printBattleScreen(Player& player, Monster& monster);
    static void printMenu();
};

#endif