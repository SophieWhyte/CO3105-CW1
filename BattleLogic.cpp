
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



vector<unique_ptr<Player>>& BattleLogic::getPlayers() {return players_ ;}

vector<unique_ptr<Player>>& BattleLogic::getAliens() {return aliens_ ;}




BattleLogic::BattleLogic(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) : players_(team), aliens_(aliens) {}

BattleLogic::~BattleLogic(){};




// True if the group still has a living Fighter. Healers can't win alone
bool BattleLogic::canFight(const vector<unique_ptr<Player>>& group) {
	for (const auto& member : group) {
		if (member->isAlive() && member->canAttack()) return true;
	}
	return false;
}

// Lists the living members of a group and lets the user pick one
Player* BattleLogic::chooseTarget(const vector<unique_ptr<Player>>& group) {
	vector<Player*> options;
	for (const auto& member : group) {
		if (member->isAlive()) {
			options.push_back(member.get());
			cout << options.size() << ". " << member->getName() << "  "
				<< member->getHealth() << "/" << member->getMaxHealth() << endl;
		}
	}
	cout << "h. How to play" << endl << endl;

	int choice = GameLogic::readNumber(options.size());
	if (choice == 0) {
		GameLogic::showInstructions();
		return nullptr;
	}
	return options[choice - 1];
}



// The living member who has lost the most health, or nullptr if nobody is hurt
Player* BattleLogic::findMostHurt(const vector<unique_ptr<Player>>& group) {
	Player* mostHurt = nullptr;
	int mostLost = 0;
	for (const auto& member : group) {
		int lost = member->getMaxHealth() - member->getHealth();
		if (member->isAlive() && lost > mostLost) {
			mostLost = lost;
			mostHurt = member.get();
		}
	}
	return mostHurt;
}

// Each living team member gets one action, chosen by the user
void BattleLogic::teamTurn() {

    vector<unique_ptr<Player>>& team = getPlayers();
    vector<unique_ptr<Player>>& aliens = getAliens();

	for (const auto& member : team) {
		if (!member->isAlive()) continue;
		if (!canFight(aliens)) return; // already won

        //call the doAction function on the member in the team

        member->doAction(*this);

		GameLogic::pause();
        
	}
}

// A random living member of the group
Player* BattleLogic::pickRandom(const vector<unique_ptr<Player>>& group) {
	vector<Player*> living;
	for (const auto& member : group) {
		if (member->isAlive()) living.push_back(member.get());
	}
	return living[rand() % living.size()];
}


// Each living alien gets one action, chosen by the computer
void BattleLogic::alienTurn() {
    
    vector<unique_ptr<Player>>& aliens = getAliens();
    vector<unique_ptr<Player>>& team = getPlayers();
    
    
	cout << CLS << "The aliens strike back!" << endl << endl;

	for (const auto& alien : aliens) {
		if (!alien->isAlive()) continue;
		if (!canFight(team)) return; // already lost
		
		
        alien->npcAction(*this);
        
	}
}



