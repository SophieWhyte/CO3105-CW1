#ifndef GAMELOGIC_H_
#define GAMELOGIC_H_

#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>
#include <cstdlib>
#include <time.h>

#include "GameEntities.h"
#include "Shop.h"
#include "GameLogic.h"
#include "BattleLogic.h"

using namespace std;

#define CLS "\033[2J\033[3J\033[H"


class GameLogic {
public:

    // Constructor
    GameLogic();

    // Destructor
    ~GameLogic();

    // Public methods
    static void showStory();
    static void showInstructions();
    static void pause();
    static int readNumber(int max);
    static void displayGroup(const string& title, const vector<unique_ptr<Player>>& group);
    static bool battle(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens);


};

#endif
