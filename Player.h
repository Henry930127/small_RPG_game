#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"

class Player : public Character {
private:
    int level;
    int potionCount;
    int exp;

public:
    Player(string name);

    void showPlayerInfo();
    void usePotion();
    void gainExp(int amount);
    void levelUp();

    int getPotionCount();
};

#endif