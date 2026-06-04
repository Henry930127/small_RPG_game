#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <string>
using namespace std;

class Character {
protected:
    string name;
    int hp;
    int maxHp;
    int attackPower;

public:
    Character(string name, int maxHp, int attackPower);

    void showStatus();
    void takeDamage(int damage);
    bool isAlive();
    int attack();

    string getName();
    int getHp();
    int getMaxHp();
};

#endif