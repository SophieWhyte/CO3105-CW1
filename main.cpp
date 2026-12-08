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
		unique_ptr<Food> p1 = make_unique<Food>("apple", 10);
		unique_ptr<Food> p2 = make_unique<Food>("bread", 20);
		unique_ptr<Weapon> p3 = make_unique<Weapon>("sword", 30);
		unique_ptr<Weapon> p4 = make_unique<Weapon>("gun", 60);
		unique_ptr<Armour> p5 = make_unique<Armour>("shield", 40);
		unique_ptr<Armour> p6 = make_unique<Armour>("helmet", 20);

		shopItems_.push_back(std::move(p1));
		shopItems_.push_back(std::move(p2));
		shopItems_.push_back(std::move(p3));
		shopItems_.push_back(std::move(p4));
		shopItems_.push_back(std::move(p5));
		shopItems_.push_back(std::move(p6));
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

void visitDoctor(Player& p) {

	// only see doctor if player is not fully healthy
	if (p.getHealth() == p.getMaxHealth()) return;

	cout << "You encounter a doctor who tries to heal you." << endl;
	Healer d("doctor", 100, 20);
	d.heal(p);
	cout << "Your health is now " << p.getHealth() << endl;
	pause();
}

void oneTurn(Fighter& a, Fighter& b, Shop& shop) {

	cout << CLS;
	cout << "---------- " << a.getName() << "'s turn ----------" << endl;
	cout << "Player status:" << endl;
	displayStatus(a);
	displayStatus(b);
	pause();

	if (rand() % 5 == 0) visitDoctor(a);

	if (rand() % 2) shop.visitShop(a);

	askAndUseItem(a);

	a.attack(b);
	cout << a.getName() + " attacks " + b.getName() + ", result:" << endl;
	displayStatus(a);
	displayStatus(b);

}

int main() {

	srand(time(0));

	Fighter a("alice", 10*(rand()%5+5), rand()%10+10);
	Fighter b("bob", 10*(rand()%5+5), rand()%10+10);
	Shop shop;

	while(true) {

		oneTurn(a, b, shop);
		pause();
		if (b.getHealth() <= 0) break;

		oneTurn(b, a, shop);
		pause();
		if (a.getHealth() <= 0) break;

	}

	if (a.getHealth() == 0) cout << b.getName() << " won!" << endl;
	else cout << a.getName() << " won!" << endl;

}
