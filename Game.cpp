#include "Game.h"
#include <cstdlib>
#include <ctime>

Monster createRandomMonster() {
    static bool seeded = false;

    if (!seeded) {
        srand(time(0));
        seeded = true;
    }

    string monsterNames[] = {
        "Dark Wolf",
        "Goblin Fighter",
        "Wild Slime",
        "Skeleton Soldier",
        "Forest Spider"
    };

    int index = rand() % 5;

    int randomHp = 70 + rand() % 51;
    int randomAttack = 8 + rand() % 9;
    int randomRewardExp = 80 + rand() % 41;

    return Monster(monsterNames[index], randomHp, randomAttack, randomRewardExp);
}

Game::Game()
    : player("Hero"),
      monster(createRandomMonster()) {
    gameOver = false;
    playerWin = false;
    lastMessage = "A random monster appears in front of you!";
}

void Game::start() {
    int choice;

    showStoryIntro();
    
    while (!gameOver) {
        BattleUI::printBattleScreen(player, monster);

        if (lastMessage != "") {
            cout << lastMessage << endl;
            cout << "----------------------------------------" << endl;
        }

        BattleUI::printMenu();

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            showAllStatus();
            lastMessage = "You checked the current status.";
            break;

        case 2:
            playerAttack();
            break;

        case 3:
            usePotion();
            break;

        case 4:
            lastMessage = "Potion Count: " + to_string(player.getPotionCount());
            break;

        case 0:
            lastMessage = "You left the game.";
            cout << "You left the game." << endl;
            gameOver = true;
            break;

        default:
            lastMessage = "Invalid choice. Please try again.";
            break;
        }

        checkGameResult();

        BattleUI::printBattleScreen(player, monster);

        if (lastMessage != "") {
            cout << lastMessage << endl;
        }

        if (!gameOver) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }

    if (playerWin) {
        cout << "\nGame Result: You win!" << endl;
    } else if (!player.isAlive()) {
        cout << "\nGame Result: You lose!" << endl;
    }

    cout << "Game over." << endl;
}

void Game::showStoryIntro() {
    BattleUI::clearScreen();

    cout << "========================================" << endl;
    cout << "            STORY INTRODUCTION" << endl;
    cout << "========================================" << endl;
    cout << endl;

    cout << "After countless battles and endless hardship," << endl;
    cout << "the brave hero finally reached the entrance of the cursed forest." << endl;
    cout << endl;

    cout << "For many years, monsters from the darkness had attacked nearby villages," << endl;
    cout << "forcing people to live in fear." << endl;
    cout << endl;

    cout << "With only a sword, a few healing potions, and an unshaken will," << endl;
    cout << "the hero stepped forward to face the evil creature waiting ahead." << endl;
    cout << endl;

    cout << "A shadow moved in the darkness..." << endl;
    cout << "The final battle was about to begin." << endl;
    cout << endl;

    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}

void Game::showMenu() {
    BattleUI::printMenu();
}

void Game::showAllStatus() {
    player.showPlayerInfo();
    monster.showMonsterInfo();
}

void Game::playerAttack() {
    if (!player.isAlive()) {
        lastMessage = "You cannot attack because you are defeated.";
        return;
    }

    if (!monster.isAlive()) {
        lastMessage = "The monster is already defeated.";
        return;
    }

    int playerDamage = player.attack();
    monster.takeDamage(playerDamage);

    lastMessage = "Hero attacked " + monster.getName()
        + " and caused " + to_string(playerDamage) + " damage.";

    if (monster.isAlive()) {
        int monsterDamage = monster.attack();
        player.takeDamage(monsterDamage);

        lastMessage += "\n" + monster.getName()
            + " counterattacked and caused "
            + to_string(monsterDamage) + " damage.";
    } else {
        lastMessage += "\n" + monster.getName() + " was defeated.";
    }
}

void Game::usePotion() {
    if (!player.isAlive()) {
        lastMessage = "You cannot use a potion because you are defeated.";
        return;
    }

    int beforeHp = player.getHp();
    int beforePotion = player.getPotionCount();

    player.usePotion();

    int afterHp = player.getHp();
    int afterPotion = player.getPotionCount();

    if (afterPotion < beforePotion) {
        int healed = afterHp - beforeHp;

        lastMessage = "Hero used a potion and recovered "
            + to_string(healed) + " HP.";
    } else {
        lastMessage = "Hero tried to use a potion, but it was not used.";
    }

    if (monster.isAlive() && player.isAlive()) {
        int monsterDamage = monster.attack();
        player.takeDamage(monsterDamage);

        lastMessage += "\n" + monster.getName()
            + " attacked Hero and caused "
            + to_string(monsterDamage) + " damage.";
    }
}

void Game::monsterAttack() {
    if (!monster.isAlive()) {
        lastMessage = "The monster cannot attack because it is defeated.";
        return;
    }

    if (!player.isAlive()) {
        lastMessage = "The player is already defeated.";
        return;
    }

    int damage = monster.attack();
    player.takeDamage(damage);

    lastMessage = monster.getName()
        + " attacked Hero and caused "
        + to_string(damage) + " damage.";
}

void Game::checkGameResult() {
    if (!monster.isAlive()) {
        playerWin = true;
        gameOver = true;

        int reward = monster.getRewardExp();
        player.gainExp(reward);

        lastMessage += "\nHero gained "
            + to_string(reward)
            + " EXP.";
    }

    if (!player.isAlive()) {
        gameOver = true;
        lastMessage += "\nHero was defeated.";
    }
}