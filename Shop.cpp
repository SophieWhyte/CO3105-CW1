

#include "Shop.h"


#include <algorithm>
#include <vector>
#include <stdexcept>
using namespace std;

#define CLS "\033[2J\033[3J\033[H"




Shop::Shop(vector<unique_ptr<Object>>& allItems){
    
    shopItems_ = makeStock(allItems);
}

Shop::~Shop(){

}

vector<unique_ptr<Object>>& Shop::getStock() {
    return shopItems_;
}
    
int Shop::itemSection(const Object& item) {
	if (dynamic_cast<const Food*>(&item) != nullptr) return 0;
	if (dynamic_cast<const Weapon*>(&item) != nullptr) return 1;
	return 2;
}

// Says what an item does, e.g. "Heals 20 HP"
string Shop::describeItem(const Object& item) {
	string value = to_string(item.getValue());
	int section = itemSection(item);

	if (section == 0) return "Heals " + value + " HP";
	if (section == 1) return "+" + value + " damage";
	return "Blocks " + value + " damage";
}

// Picks a rarity at random. Common is most likely, Legendary least
Rarity Shop::rollRarity() {
	int roll = rand() % 100; // 0 to 99
	if (roll < 50) return Rarity::Common; // 50%
	if (roll < 80) return Rarity::Rare;   // 30%
	if (roll < 95) return Rarity::Epic;   // 15%
	return Rarity::Legendary;             // 5%
}

// Rolls a rarity, then takes a random item of that rarity out of the list
unique_ptr<Object> Shop::takeItem(vector<unique_ptr<Object>>& items, bool foodOnly) {
	while (true) {
		Rarity rarity = rollRarity();

		// positions of the items we could pick
		vector<int> matches;
		for (size_t i = 0; i < items.size(); i++) {
			bool isFood = dynamic_cast<Food*>(items[i].get()) != nullptr;
			if (items[i]->getRarity() == rarity && (isFood || !foodOnly)) {
				matches.push_back(i);
			}
		}

		// if nothing matched, go round again with a new rarity
		if (!matches.empty()) {
			int pick = matches[rand() % matches.size()];
			unique_ptr<Object> item = std::move(items[pick]);
			items.erase(items.begin() + pick); // remove the empty slot
			return item;
		}
	}
}

// Picks 4 different items for one shop visit. The first is always food
vector<unique_ptr<Object>> Shop::makeStock(vector<unique_ptr<Object>>& allItems) {
	vector<unique_ptr<Object>> stock;

	stock.push_back(takeItem(allItems, true));
	while (stock.size() < 4) {
		stock.push_back(takeItem(allItems, false));
	}

	// group the items: food (0), then weapons (1), then armour (2)
	vector<unique_ptr<Object>> grouped;
	for (int section = 0; section <= 2; section++) {
		for (auto& item : stock) {
			// items already moved across are nullptr, so skip them
			if (item != nullptr && itemSection(*item) == section) {
				grouped.push_back(std::move(item));
			}
		}
	}
	return grouped;
}

// Asks who should get an item. Only Fighters can have weapons
// Returns nullptr if the user cancels
Player* Shop::chooseOwner(const vector<unique_ptr<Player>>& team, const Object& item) {
	bool isWeapon = itemSection(item) == 1;
	vector<Player*> options;

	cout << endl << "Who gets the " << item.getName() << "?" << endl;
	for (const auto& member : team) {
		bool isFighter = dynamic_cast<Fighter*>(member.get()) != nullptr;
		if (member->isAlive() && (isFighter || !isWeapon)) {
			options.push_back(member.get());
			cout << options.size() << ". " << member->getName() << endl;
		}
	}
	int cancel = options.size() + 1; // the option after the last person
	cout << cancel << ". Cancel" << endl;
	cout << "h. How to play" << endl << endl;

	int choice = GameLogic::readNumber(cancel);
	if (choice == 0) GameLogic::showInstructions();
	if (choice == 0 || choice == cancel) return nullptr;
	return options[choice - 1];
}

void Shop::openShop(Shop& shop,const vector<unique_ptr<Player>>& team, int& gold) {
	vector<unique_ptr<Object>>& stock = shop.getStock();
	vector<string> headings = {"FOOD", "WEAPONS", "ARMOUR"};

	while (true) {
		cout << CLS;
		cout << "--- WANDERING SPACE TRADER ---" << endl << endl;
		cout << "\"Need any supplies?\"" << endl << endl;
		GameLogic::displayGroup("Your Team", team);
		cout << "Gold: " << gold << endl;

		int lastSection = -1; // no heading printed yet
		for (size_t i = 0; i < stock.size(); i++) {
			// print a heading when a new section starts
			int section = shop.itemSection(*stock[i]);
			if (section != lastSection) {
				cout << endl << headings[section] << endl;
				lastSection = section;
			}

			cout << i + 1 << ". " << left << setw(16) << stock[i]->getName()
				<< setw(12) << rarityName(stock[i]->getRarity())
				<< setw(18) << shop.describeItem(*stock[i])
				<< stock[i]->getPrice() << " gold" << endl;
		}
		int leave = stock.size() + 1; // the option after the last item
		cout << endl << leave << ". Leave" << endl;
		cout << "h. How to play" << endl << endl;

		int choice = GameLogic::readNumber(leave);
		if (choice == leave) return;
		if (choice == 0) {
			GameLogic::showInstructions();
			continue; // back to the top to redraw the shop
		}

		int pick = choice - 1; // the list starts at 0, the menu starts at 1
		int price = stock[pick]->getPrice();

		if (price > gold) {
			cout << "You can't afford that!" << endl;
			GameLogic::pause();
			continue;
		}

		Player* owner = shop.chooseOwner(team, *stock[pick]);
		if (owner == nullptr) continue; // cancelled, so nothing is spent

		string name = stock[pick]->getName();
		bool isFood = shop.itemSection(*stock[pick]) == 0;
		int before = owner->getHealth();

        /*
		// don't waste food on someone at full health
		if (isFood && before == owner->getMaxHealth()) {
			cout << owner->getName() << " is already at full health!" << endl;
			pause();
			continue;
		}
		*/

		gold -= price;
		owner->pickup(std::move(stock[pick]));
		
		if (isFood && before == owner->getMaxHealth()) {
			
			cout << owner->getName() << " is already at full health! Item added to inventory." << endl;
		    GameLogic::pause();
			
		}
		else{
		    
		    // eats food, or equips a weapon or armour
		    owner->use(name);
		    
		    if (isFood) {
			cout << owner->getName() << " ate the " << name << " and got back "
				<< owner->getHealth() - before << " HP." << endl;
    		}
    		else {
    			cout << owner->getName() << " equipped: " << name << endl;
    		}
    		GameLogic::pause();
			
		}
		
		 
		
		
		stock.erase(stock.begin() + pick); // sold, so remove the empty slot
		
		
	}
}
