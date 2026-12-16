#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <time.h>
#include "GameEntities.h"
using namespace std;

#define CLS "\033[2J\033[H"

void pause() {
	cout << "Press enter to continue..." << endl;
	string s;
	getline(cin, s);
}

class Shop {

	vector<unique_ptr<Object>> shopItems_;

public:

	Shop() {
		// Food (value = health restored)
		shopItems_.push_back(make_unique<Food>("Ration pack", 20));
		shopItems_.push_back(make_unique<Food>("Nutrient gel", 35));
		shopItems_.push_back(make_unique<Food>("Stim shot", 60));

		// Weapons (value = extra damage)
		shopItems_.push_back(make_unique<Weapon>("Laser pistol", 5));
		shopItems_.push_back(make_unique<Weapon>("Plasma rifle", 12));
		shopItems_.push_back(make_unique<Weapon>("Ion cannon", 20));

		// Armour (value = damage blocked)
		shopItems_.push_back(make_unique<Armour>("Space suit", 3));
		shopItems_.push_back(make_unique<Armour>("Energy shield", 6));
		shopItems_.push_back(make_unique<Armour>("Exo-suit", 10));
	}

	void visitShop(Player& p) {

		int i = rand() % shopItems_.size();
		if (shopItems_[i] != nullptr) { // else item gone
			cout << "You picked up a " << shopItems_[i]->getName() << endl;
			p.pickup(std::move(shopItems_[i]));
		}
	}

};

void displayStatus(Player& p) {

	cout << p << endl;
	cout << "Inventory:" << endl;
	string s = p.getInventory();
	if (s == "") cout << "none" << endl;
	else cout << s << endl;

}

void askAndUseItem(Player& p) {

	string inv = p.getInventory();

	// only ask if inventory not empty
	if (inv == "") return;

	cout << "You have the following items:" << endl;
	cout << inv << endl;

	cout << "Do you want to use an item? [y/n]" << endl;
	string s;
	getline(cin, s);
	if (s == "y") {
		cout << "Which item?" << endl;
		getline(cin, s);

		if (p.use(s)) {
			cout << "Item used, updated player status:" << endl;
			displayStatus(p);
		}
		else cout << "You don't have such an item." << endl;
		pause();
	}
}

// the user's playable team
vector<unique_ptr<Player>> makeTeam() {
	vector<unique_ptr<Player>> team;
	team.push_back(make_unique<Fighter>("Nova", 100, 15));
	team.push_back(make_unique<Fighter>("Rex", 120, 12));
	team.push_back(make_unique<Healer>("Medbot", 80, 20));
	return team;
}

// Creates the aliens for one wave (1 to 5)
// Increase in strength and health with each wave
vector<unique_ptr<Player>> makeWave(int wave) {
	vector<unique_ptr<Player>> aliens;

	if (wave == 1) {
		aliens.push_back(make_unique<Fighter>("Blip", 25, 6));
		aliens.push_back(make_unique<Fighter>("Blop", 25, 6));
	}
	else if (wave == 2) {
		aliens.push_back(make_unique<Fighter>("Zorp", 35, 8));
		aliens.push_back(make_unique<Fighter>("Zarp", 35, 8));
		aliens.push_back(make_unique<Healer>("Goo Medic", 25, 6));
	}
	else if (wave == 3) {
		aliens.push_back(make_unique<Fighter>("Fang", 50, 11));
		aliens.push_back(make_unique<Fighter>("Claw", 50, 11));
		aliens.push_back(make_unique<Fighter>("Spike", 40, 13));
	}
	else if (wave == 4) {
		aliens.push_back(make_unique<Fighter>("Brute", 80, 16));
		aliens.push_back(make_unique<Fighter>("Stalker", 60, 18));
		aliens.push_back(make_unique<Healer>("Slime Medic", 45, 10));
	}
	else {
		aliens.push_back(make_unique<Fighter>("Hive Queen", 200, 24));
		aliens.push_back(make_unique<Healer>("Royal Medic", 60, 12));
	}

	return aliens;
}

// Prints one line per member
void displayGroup(const string& title, const vector<unique_ptr<Player>>& group) {
	cout << "--- " << title << " ---" << endl;
	for (const auto& member : group) {
		cout << member->getName() << "  " << member->getHealth() << "/" << member->getMaxHealth();
		if (!member->isAlive()) cout << "  (dead)";
		cout << endl;
	}
	cout << endl;
}

// ------------------ battle wave ------------------------

// True if at least one member of the group is alive
bool anyAlive(const vector<unique_ptr<Player>>& group) {
	for (const auto& member : group) {
		if (member->isAlive()) return true;
	}
	return false;
}

// Keeps asking until the user types a number from 1 to max (max 9)
int readNumber(int max) {
	string s;
	while (true) {
		cout << "> ";
		if (!getline(cin, s)) exit(0); // input closed
		if (s.size() == 1 && s[0] >= '1' && s[0] <= '0' + max) {
			return s[0] - '0';
		}
		cout << "Please type a number from 1 to " << max << "." << endl;
	}
}

// Lists the living members of a group and lets the user pick one
Player& chooseTarget(const vector<unique_ptr<Player>>& group) {
	vector<Player*> options;
	for (const auto& member : group) {
		if (member->isAlive()) {
			options.push_back(member.get());
			cout << options.size() << ". " << member->getName() << "  "
				<< member->getHealth() << "/" << member->getMaxHealth() << endl;
		}
	}
	int choice = readNumber(options.size());
	return *options[choice - 1];
}

void doAttack(Fighter& attacker, Player& target) {
	int before = target.getHealth();
	attacker.attack(target);
	cout << attacker.getName() << " hits " << target.getName() << " for "
		<< before - target.getHealth() << " damage!" << endl;
	if (!target.isAlive()) {
		cout << target.getName() << " has died!" << endl;
	}
}

void doHeal(Healer& healer, Player& target) {
	int before = target.getHealth();
	healer.heal(target);
	cout << healer.getName() << " heals " << target.getName() << " for "
		<< target.getHealth() - before << " health." << endl;
}

// Each living team member gets one action, chosen by the user
void teamTurn(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) {
	for (const auto& member : team) {
		if (!member->isAlive()) continue;
		if (!canFight(aliens)) return; // already won

		cout << CLS;
		displayGroup("Your Team", team);
		displayGroup("Aliens", aliens);

		Fighter* fighter = dynamic_cast<Fighter*>(member.get());
		Healer* healer = dynamic_cast<Healer*>(member.get());

		if (fighter != nullptr) {
			cout << fighter->getName() << ": who do you want to attack?" << endl;
			doAttack(*fighter, chooseTarget(aliens));
		}
		else if (healer != nullptr) {
			cout << healer->getName() << ": who do you want to heal?" << endl;
			doHeal(*healer, chooseTarget(team));
		}
		pause();
	}
}

// A random living member of the group
Player* pickRandom(const vector<unique_ptr<Player>>& group) {
	vector<Player*> living;
	for (const auto& member : group) {
		if (member->isAlive()) living.push_back(member.get());
	}
	return living[rand() % living.size()];
}

// The living member who has lost the most health, or nullptr if nobody is hurt
Player* findMostHurt(const vector<unique_ptr<Player>>& group) {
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

// Each living alien gets one action, chosen by the computer
void alienTurn(vector<unique_ptr<Player>>& aliens, vector<unique_ptr<Player>>& team) {
	cout << CLS << "The aliens strike back!" << endl << endl;

	for (const auto& alien : aliens) {
		if (!alien->isAlive()) continue;
		if (!canFight(team)) return; // already lost

		Fighter* fighter = dynamic_cast<Fighter*>(alien.get());
		Healer* healer = dynamic_cast<Healer*>(alien.get());

		if (fighter != nullptr) {
			doAttack(*fighter, *pickRandom(team));
		}
		else if (healer != nullptr) {
			Player* target = findMostHurt(aliens);
			if (target != nullptr) doHeal(*healer, *target);
		}
	}
}

// Runs one battle. Returns true if the team wins, false if they all die
// show everyone > your turn > won? > aliens' turn > lost?
bool battle(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) {
	while (true) {
		cout << CLS;
		displayGroup("Your Team", team);
		displayGroup("Aliens", aliens);

		teamTurn(team, aliens);
		if (!anyAlive(aliens)) return true;

		alienTurn(aliens, team);
		if (!anyAlive(team)) return false;

		pause();
	}
}

int main() {
	srand(time(0));

	vector<unique_ptr<Player>> team = makeTeam();

	vector<unique_ptr<Player>> aliens = makeWave(1);

	if (battle(team, aliens)) {
		cout << endl << "Wave cleared!" << endl;
	}
	else {
		cout << endl << "Your team has fallen..." << endl;
	}
	return 0;
}
