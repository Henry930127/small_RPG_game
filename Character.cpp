#include "Character.h"

Character::Character(string name, int maxHp, int attackPower) {
    this->name = name;
    this->maxHp = maxHp;
    this->hp = maxHp;
    this->attackPower = attackPower;
}

void Character::showStatus() {
    cout << "Name: " << name << endl;
    cout << "HP: " << hp << " / " << maxHp << endl;
    cout << "Attack Power: " << attackPower << endl;
}

void Character::takeDamage(int damage) {
    if (damage < 0) {
        damage = 0;
    }

    hp -= damage;

    if (hp < 0) {
        hp = 0;
    }

    cout << name << " takes " << damage << " damage." << endl;
}

bool Character::isAlive() {
    return hp > 0;
}

int Character::attack() {
    if (!isAlive()) {
        cout << name << " cannot attack because HP is 0." << endl;
        return 0;
    }

    cout << name << " attacks!" << endl;
    return attackPower;
}

string Character::getName() {
    return name;
}

int Character::getHp() {
    return hp;
}

int Character::getMaxHp() {
    return maxHp;
}