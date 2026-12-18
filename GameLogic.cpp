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




void GameLogic::showStory() {
	cout << CLS;
	cout << "==============================" << endl;
	cout << "         SURVIVE SPACE!!" << endl;
	cout << "==============================" << endl << endl;
	cout << "Oh No!Your ship is stranded in space with a hole in the hull." << endl;
	cout << "And it seems like you're not alone..." << endl << endl;
	cout << "Alien ships are closing in, one after the other." << endl;
	cout << "A rescue ship is on its way, but it won't be here for a while." << endl << endl;
	cout << "Survive waves of alien attacks and you go home." << endl << endl;
	pause();
}

void GameLogic::showInstructions() {
	cout << CLS;
	cout << "--- HOW TO PLAY ---" << endl << endl;

	cout << "YOUR TEAM" << endl;
	cout << "  Nova    Fighter. Hits hard." << endl;
	cout << "  Rex     Fighter. Hits softer, but can take more damage." << endl;
	cout << "  Medbot  Healer. Can't attack, but patches up the team." << endl << endl;

	cout << "BATTLE" << endl;
	cout << "  Everyone on your team gets one turn, then the aliens get theirs." << endl;
	cout << "  Type a number to pick a target, then press enter." << endl;
	cout << "  Watch out for alien medics. They heal the others." << endl << endl;

	cout << "HOW TO WIN" << endl;
	cout << "  Defeat all the alien Fighters to clear a wave." << endl;
	cout << "  Beat the Alien Queen in wave 5 to be rescued." << endl;
	cout << "  If Nova and Rex both die, it's GAME OVER!" << endl << endl;
	pause();

// page 2: how the mechanics work
	cout << CLS;
	cout << "--- HOW TO PLAY (2/2) ---" << endl << endl;

	cout << "TURNS" << endl;
	cout << "  Nova, Rex and Medbot each get one turn, in that order." << endl;
	cout << "  Then every alien still alive gets one turn." << endl << endl;

	cout << "ATTACKING" << endl;
	cout << "  A hit takes the attacker's Damage off the target's HP." << endl;
	cout << "  At 0 HP they're dead, and they stay dead." << endl << endl;

	cout << "HEALING" << endl;
	cout << "  Medbot gives back HP, but never above the target's max." << endl;
	cout << "  HP carries over between waves, so heal before a wave ends." << endl << endl;

	cout << "ALIENS" << endl;
	cout << "  Alien Fighters attack someone on your team at random." << endl;
	cout << "  Alien medics heal whichever alien is hurt the most." << endl << endl;
	pause();
}


void GameLogic::pause() {
	cout << "Press enter to continue..." << endl;
	string s;
	getline(cin, s);
}




// Keeps asking until the user types a number from 1 to max (max 9)
// Returns 0 if they typed h for help
int GameLogic::readNumber(int max) {
	string s;
	while (true) {
		cout << " > ";
		if (!getline(cin, s)) exit(0); // input closed
		if (s == "h" || s == "H") return 0;
		if (s.size() == 1 && s[0] >= '1' && s[0] <= '0' + max) {
			return s[0] - '0';
		}
		cout << "Please type a number from 1 to " << max << "." << endl;
	}
}




// Prints one line per member
void GameLogic::displayGroup(const string& title, const vector<unique_ptr<Player>>& group) {
	cout << "--- " << title << " ---" << endl;
	for (const auto& member : group) {
		cout << left << setw(13) << member->getName();

		if (!member->isAlive()) {
			cout << "DEAD" << endl;
			continue;
		}

		string health = to_string(member->getHealth()) + "/" + to_string(member->getMaxHealth());
		cout << "HP " << setw(9) << health;
		
		member->printStats();
		
		
	}
	cout << endl;
}




// Runs one battle. A side loses when it has no Fighters left
// your turn > won? > aliens' turn > lost?
bool GameLogic::battle(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) {
	BattleLogic newBattle = BattleLogic(team, aliens);

    while (true) {
		newBattle.teamTurn();
		if (!newBattle.canFight(aliens)) return true;

		newBattle.alienTurn();
		if (!newBattle.canFight(team)) return false;

		pause();
	}

    
}


