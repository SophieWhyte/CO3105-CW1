#ifndef BATTLELOGIC_H_
#define BATTLELOGIC_H_

#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>
#include <cstdlib>
#include <time.h>
#include "BattleLogic.h"

#include "GameEntities.h"
#include "Shop.h"
#include "GameLogic.h"


using namespace std;

#define CLS "\033[2J\033[3J\033[H"


class BattleLogic {
public:

    BattleLogic(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens);

    ~BattleLogic();




// True if the group still has a living Fighter. Healers can't win alone
static bool canFight(const vector<unique_ptr<Player>>& group);

vector<unique_ptr<Player>>& getPlayers();
vector<unique_ptr<Player>>& getAliens();





// Lists the living members of a group and lets the user pick one
Player* chooseTarget(const vector<unique_ptr<Player>>& group);

// Does one attack and shows how the damage was worked out
//void doAttack(Fighter& attacker, Player& target);

//void doHeal(Healer& healer, Player& target);

// The living member who has lost the most health, or nullptr if nobody is hurt
Player* findMostHurt(const vector<unique_ptr<Player>>& group);

// Each living team member gets one action, chosen by the user
void teamTurn();

// A random living member of the group
Player* pickRandom(const vector<unique_ptr<Player>>& group);


// Each living alien gets one action, chosen by the computer
void alienTurn();





private:

vector<unique_ptr<Player>>& players_;
vector<unique_ptr<Player>>& aliens_;






};
#endif