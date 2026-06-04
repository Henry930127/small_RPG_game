#include "Player.h"

Player::Player(string name) : Character(name, 100, 20) {
    level = 1;
    potionCount = 3;
    exp = 0;
}

void Player::showPlayerInfo() {
    cout << "\n===== Player Status =====" << endl;
    showStatus();
    cout << "Level: " << level << endl;
    cout << "EXP: " << exp << endl;
    cout << "Potion Count: " << potionCount << endl;
}

void Player::usePotion() {
    if (!isAlive()) {
        cout << "You cannot use a potion because you are defeated." << endl;
        return;
    }

    if (potionCount <= 0) {
        cout << "You have no potions left." << endl;
        return;
    }

    if (hp == maxHp) {
        cout << "Your HP is already full." << endl;
        return;
    }

    int healAmount = 30;
    hp += healAmount;

    if (hp > maxHp) {
        hp = maxHp;
    }

    potionCount--;

    cout << "You used a potion and recovered " << healAmount << " HP." << endl;
    cout << "Current HP: " << hp << " / " << maxHp << endl;
    cout << "Potions left: " << potionCount << endl;
}

void Player::gainExp(int amount) {
    exp += amount;

    cout << "You gained " << amount << " EXP." << endl;

    if (exp >= 100) {
        levelUp();
    }
}

void Player::levelUp() {
    level++;
    exp -= 100;

    maxHp += 20;
    attackPower += 5;
    hp = maxHp;

    cout << "Level up!" << endl;
    cout << "Your level is now " << level << "." << endl;
    cout << "Max HP increased to " << maxHp << "." << endl;
    cout << "Attack Power increased to " << attackPower << "." << endl;
}

int Player::getPotionCount() {
    return potionCount;
}