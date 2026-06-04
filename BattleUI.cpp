#include "BattleUI.h"

void BattleUI::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void BattleUI::printTitle() {
    cout << "========================================" << endl;
    cout << "        RPG ADVENTURE BATTLE" << endl;
    cout << "========================================" << endl;
}

void BattleUI::printMonsterArt(string monsterName) {
    cout << endl;

    if (monsterName == "Dark Wolf") {
        cout << "        /\\_/\\ " << endl;
        cout << "       ( o.o )" << endl;
        cout << "        > ^ < " << endl;
    } else if (monsterName == "Goblin Fighter") {
        cout << "        ,      ," << endl;
        cout << "       /(.-\"\"-.)\\" << endl;
        cout << "   |\\  \\/      \\/  /|" << endl;
        cout << "   | \\ / =.  .= \\ / |" << endl;
        cout << "    \\( \\   o\\/o   / )/" << endl;
    } else if (monsterName == "Wild Slime") {
        cout << "          _______" << endl;
        cout << "        /       \\" << endl;
        cout << "       /  o   o  \\" << endl;
        cout << "       \\    ^    /" << endl;
        cout << "        \\_______/" << endl;
    } else if (monsterName == "Skeleton Soldier") {
        cout << "          .-." << endl;
        cout << "         (o.o)" << endl;
        cout << "          |=|" << endl;
        cout << "         __|__" << endl;
        cout << "       //.=|=.\\\\" << endl;
    } else {
        cout << "          /\\ /\\ " << endl;
        cout << "         ((@v@))" << endl;
        cout << "         ():::()" << endl;
        cout << "          VV-VV" << endl;
    }

    cout << "      " << monsterName << endl;
    cout << endl;
}

void BattleUI::printHpBar(string label, int currentHp, int maxHp) {
    int totalBars = 20;
    int filledBars = 0;

    if (maxHp > 0) {
        filledBars = currentHp * totalBars / maxHp;
    }

    cout << label << " HP [";

    for (int i = 0; i < totalBars; i++) {
        if (i < filledBars) {
            cout << "#";
        } else {
            cout << "-";
        }
    }

    cout << "] " << currentHp << "/" << maxHp << endl;
}

void BattleUI::printBattleScreen(Player& player, Monster& monster) {
    clearScreen();
    printTitle();
    printMonsterArt(monster.getName());

    printHpBar("Hero   ", player.getHp(), player.getMaxHp());
    printHpBar("Monster", monster.getHp(), monster.getMaxHp());

    cout << "----------------------------------------" << endl;
}

void BattleUI::printMenu() {
    cout << "1. Show Status" << endl;
    cout << "2. Attack Monster" << endl;
    cout << "3. Use Potion" << endl;
    cout << "4. Show Backpack" << endl;
    cout << "0. Exit Game" << endl;
    cout << "----------------------------------------" << endl;
}