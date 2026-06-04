#ifndef MONSTER_H
#define MONSTER_H

#include "Character.h"

class Monster : public Character {
private:
    int rewardExp;

public:
    Monster(string name, int maxHp, int attackPower, int rewardExp);

    void showMonsterInfo();
    int getRewardExp();
};

#endif