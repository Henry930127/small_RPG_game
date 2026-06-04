#include "Monster.h"

Monster::Monster(string name, int maxHp, int attackPower, int rewardExp)
    : Character(name, maxHp, attackPower) {
    this->rewardExp = rewardExp;
}

void Monster::showMonsterInfo() {
    cout << "\n===== Monster Status =====" << endl;
    showStatus();
    cout << "Reward EXP: " << rewardExp << endl;
}

int Monster::getRewardExp() {
    return rewardExp;
}