#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>
#include <cstdlib>
#include <time.h>
#include "GameEntities.h"
using namespace std;

#define CLS "\033[2J\033[3J\033[H"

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
		aliens.push_back(make_unique<Fighter>("Alien Queen", 200, 24));
		aliens.push_back(make_unique<Healer>("Royal Medic", 60, 12));
	}

	return aliens;
}

// Prints one line per member
void displayGroup(const string& title, const vector<unique_ptr<Player>>& group) {
	cout << "--- " << title << " ---" << endl;
	for (const auto& member : group) {
		cout << left << setw(13) << member->getName();

		if (!member->isAlive()) {
			cout << "DEAD" << endl;
			continue;
		}

		string health = to_string(member->getHealth()) + "/" + to_string(member->getMaxHealth());
		cout << "HP " << setw(9) << health;

		Fighter* fighter = dynamic_cast<Fighter*>(member.get());
		Healer* healer = dynamic_cast<Healer*>(member.get());

		if (fighter != nullptr) {
			int damage = fighter->getAttackingPower();
			const Weapon* weapon = fighter->getWeapon();
			if (weapon != nullptr) damage += weapon->getValue();

			cout << "Damage " << damage;
			if (weapon != nullptr) {
				cout << " (" << weapon->getName() << " +" << weapon->getValue() << ", " << rarityName(weapon->getRarity()) << ")";
			}
		}
		else if (healer != nullptr) {
			cout << "Heals " << healer->getHealingPower();
		}

		const Armour* armour = member->getArmour();
		if (armour != nullptr) {
			cout << "  Blocks " << armour->getValue() << " (" << armour->getName() << ", " << rarityName(armour->getRarity()) << ")";
		}
		cout << endl;
	}
	cout << endl;
}

// ------------------ intro screens ------------------------

void showStory() {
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

void showInstructions() {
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



// ------------------ battle wave ------------------------

// True if the group still has a living Fighter. Healers can't win alone
bool canFight(const vector<unique_ptr<Player>>& group) {
	for (const auto& member : group) {
		if (member->isAlive() && dynamic_cast<Fighter*>(member.get()) != nullptr) return true;
	}
	return false;
}

// Keeps asking until the user types a number from 1 to max (max 9)
// Returns 0 if they typed h for help
int readNumber(int max) {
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

// Lists the living members of a group and lets the user pick one
Player* chooseTarget(const vector<unique_ptr<Player>>& group) {
	vector<Player*> options;
	for (const auto& member : group) {
		if (member->isAlive()) {
			options.push_back(member.get());
			cout << options.size() << ". " << member->getName() << "  "
				<< member->getHealth() << "/" << member->getMaxHealth() << endl;
		}
	}
	cout << "h. How to play" << endl << endl;

	int choice = readNumber(options.size());
	if (choice == 0) {
		showInstructions();
		return nullptr;
	}
	return options[choice - 1];
}

// Does one attack and shows how the damage was worked out
void doAttack(Fighter& attacker, Player& target) {
	int before = target.getHealth();
	attacker.attack(target);

	// same sum as Fighter::attack: power + weapon - armour
	int damage = attacker.getAttackingPower();
	string workings = to_string(damage);

	const Weapon* weapon = attacker.getWeapon();
	if (weapon != nullptr) {
		damage += weapon->getValue();
		workings += " + " + to_string(weapon->getValue()) + " " + weapon->getName();
	}

	const Armour* armour = target.getArmour();
	if (armour != nullptr) {
		damage -= armour->getValue();
		workings += " - " + to_string(armour->getValue()) + " blocked by " + armour->getName();
	}
	if (damage < 0) damage = 0;

	cout << attacker.getName() << " hits " << target.getName() << " for " << damage << " damage!";
	// only show the workings if a weapon or armour changed the damage
	if (weapon != nullptr || armour != nullptr) cout << " (" << workings << ")";
	cout << endl;

	cout << "   " << target.getName() << ": " << before << " HP -> " << target.getHealth() << " HP" << endl;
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

// Each living team member gets one action, chosen by the user
void teamTurn(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) {
	for (const auto& member : team) {
		if (!member->isAlive()) continue;
		if (!canFight(aliens)) return; // already won

		Fighter* fighter = dynamic_cast<Fighter*>(member.get());
		Healer* healer = dynamic_cast<Healer*>(member.get());
		
		// nobody to heal, so skip the healer's turn
		if (healer != nullptr && findMostHurt(team) == nullptr) {
			cout << CLS;
			displayGroup("Your Team", team);
			displayGroup("Aliens", aliens);
			cout << "Nobody's hurt, so " << healer->getName() << " takes a break." << endl;
			pause();
			continue;
		}

		// redraws the screen until they pick someone
		Player* target = nullptr;
		while (target == nullptr) {
			cout << CLS;
			displayGroup("Your Team", team);
			displayGroup("Aliens", aliens);

			if (fighter != nullptr) {
				cout << fighter->getName() << ": who do you want to attack?" << endl;
				target = chooseTarget(aliens);
			}
			else {
				cout << healer->getName() << ": who do you want to heal?" << endl;
				target = chooseTarget(team);

				// don't waste the turn on someone at full health
				if (target != nullptr && target->getHealth() == target->getMaxHealth()) {
					cout << target->getName() << " is already at full health!" << endl;
					pause();
					target = nullptr;
				}
			}
		}

		if (fighter != nullptr) doAttack(*fighter, *target);
		else doHeal(*healer, *target);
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


// Runs one battle. A side loses when it has no Fighters left
// your turn > won? > aliens' turn > lost?
bool battle(vector<unique_ptr<Player>>& team, vector<unique_ptr<Player>>& aliens) {
	while (true) {
		teamTurn(team, aliens);
		if (!canFight(aliens)) return true;

		alienTurn(aliens, team);
		if (!canFight(team)) return false;

		pause();
	}
}

// ------------------ shop intervals ------------------------
// Every item in the game: name, value, rarity, price
vector<unique_ptr<Object>> makeAllItems() {
	vector<unique_ptr<Object>> items;

	// Food (value = health restored)
	items.push_back(make_unique<Food>("Space noodles", 15, Rarity::Common, 8));
	items.push_back(make_unique<Food>("Ration pack", 20, Rarity::Common, 10));
	items.push_back(make_unique<Food>("Protein bar", 25, Rarity::Common, 12));
	items.push_back(make_unique<Food>("Moon cheese", 30, Rarity::Rare, 17));
	items.push_back(make_unique<Food>("Nutrient gel", 35, Rarity::Rare, 20));
	items.push_back(make_unique<Food>("Hot meal pod", 40, Rarity::Rare, 23));
	items.push_back(make_unique<Food>("Alien Star fruit", 50, Rarity::Epic, 34));
	items.push_back(make_unique<Food>("Stim shot", 60, Rarity::Epic, 40));
	items.push_back(make_unique<Food>("Star stew", 70, Rarity::Epic, 46));
	items.push_back(make_unique<Food>("Cosmic cake", 90, Rarity::Legendary, 54));
	items.push_back(make_unique<Food>("Nano serum", 100, Rarity::Legendary, 60));
	items.push_back(make_unique<Food>("Elixir of life", 120, Rarity::Legendary, 72));

	// Weapons (value = extra damage)
	items.push_back(make_unique<Weapon>("Wrench", 4, Rarity::Common, 12));
	items.push_back(make_unique<Weapon>("Laser pistol", 5, Rarity::Common, 15));
	items.push_back(make_unique<Weapon>("Stun baton", 6, Rarity::Common, 18));
	items.push_back(make_unique<Weapon>("Shock blaster", 10, Rarity::Rare, 30));
	items.push_back(make_unique<Weapon>("Plasma rifle", 12, Rarity::Rare, 35));
	items.push_back(make_unique<Weapon>("Laser sword", 14, Rarity::Rare, 40));
	items.push_back(make_unique<Weapon>("Rocket launcher", 18, Rarity::Epic, 54));
	items.push_back(make_unique<Weapon>("Ion cannon", 20, Rarity::Epic, 60));
	items.push_back(make_unique<Weapon>("Gravity hammer", 22, Rarity::Epic, 66));
	items.push_back(make_unique<Weapon>("Supernova rifle", 28, Rarity::Legendary, 84));
	items.push_back(make_unique<Weapon>("Black hole gun", 30, Rarity::Legendary, 90));
	items.push_back(make_unique<Weapon>("Antimatter ray", 34, Rarity::Legendary, 100));

	// Armour (value = damage blocked)
	items.push_back(make_unique<Armour>("Padded jacket", 2, Rarity::Common, 10));
	items.push_back(make_unique<Armour>("Space suit", 3, Rarity::Common, 15));
	items.push_back(make_unique<Armour>("Riot helmet", 4, Rarity::Common, 20));
	items.push_back(make_unique<Armour>("Titanium vest", 5, Rarity::Rare, 30));
	items.push_back(make_unique<Armour>("Energy shield", 6, Rarity::Rare, 35));
	items.push_back(make_unique<Armour>("Hazard suit", 7, Rarity::Rare, 40));
	items.push_back(make_unique<Armour>("Plasma shield", 9, Rarity::Epic, 54));
	items.push_back(make_unique<Armour>("Exo-suit", 10, Rarity::Epic, 60));
	items.push_back(make_unique<Armour>("Mech armour", 11, Rarity::Epic, 66));
	items.push_back(make_unique<Armour>("Neutron plate", 14, Rarity::Legendary, 84));
	items.push_back(make_unique<Armour>("Void armour", 15, Rarity::Legendary, 90));
	items.push_back(make_unique<Armour>("Quantum shield", 16, Rarity::Legendary, 96));

	return items;
}


// Which shop section an item goes in: 0 = food, 1 = weapons, 2 = armour
int itemSection(const Object& item) {
	if (dynamic_cast<const Food*>(&item) != nullptr) return 0;
	if (dynamic_cast<const Weapon*>(&item) != nullptr) return 1;
	return 2;
}

// Says what an item does, e.g. "Heals 20 HP"
string describeItem(const Object& item) {
	string value = to_string(item.getValue());
	int section = itemSection(item);

	if (section == 0) return "Heals " + value + " HP";
	if (section == 1) return "+" + value + " damage";
	return "Blocks " + value + " damage";
}

// Picks a rarity at random. Common is most likely, Legendary least
Rarity rollRarity() {
	int roll = rand() % 100; // 0 to 99
	if (roll < 50) return Rarity::Common; // 50%
	if (roll < 80) return Rarity::Rare;   // 30%
	if (roll < 95) return Rarity::Epic;   // 15%
	return Rarity::Legendary;             // 5%
}

// Rolls a rarity, then takes a random item of that rarity out of the list
unique_ptr<Object> takeItem(vector<unique_ptr<Object>>& items, bool foodOnly) {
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
vector<unique_ptr<Object>> makeStock() {
	vector<unique_ptr<Object>> allItems = makeAllItems();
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
Player* chooseOwner(const vector<unique_ptr<Player>>& team, const Object& item) {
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

	int choice = readNumber(cancel);
	if (choice == 0) showInstructions();
	if (choice == 0 || choice == cancel) return nullptr;
	return options[choice - 1];
}

// Lets the user buy items until they choose to leave
// gold is a reference, so spending it here changes the total in main
void openShop(const vector<unique_ptr<Player>>& team, int& gold) {
	vector<unique_ptr<Object>> stock = makeStock();
	vector<string> headings = {"FOOD", "WEAPONS", "ARMOUR"};

	while (true) {
		cout << CLS;
		cout << "--- WANDERING SPACE TRADER ---" << endl << endl;
		cout << "\"Need any supplies?\"" << endl << endl;
		displayGroup("Your Team", team);
		cout << "Gold: " << gold << endl;

		int lastSection = -1; // no heading printed yet
		for (size_t i = 0; i < stock.size(); i++) {
			// print a heading when a new section starts
			int section = itemSection(*stock[i]);
			if (section != lastSection) {
				cout << endl << headings[section] << endl;
				lastSection = section;
			}

			cout << i + 1 << ". " << left << setw(16) << stock[i]->getName()
				<< setw(12) << rarityName(stock[i]->getRarity())
				<< setw(18) << describeItem(*stock[i])
				<< stock[i]->getPrice() << " gold" << endl;
		}
		int leave = stock.size() + 1; // the option after the last item
		cout << endl << leave << ". Leave" << endl;
		cout << "h. How to play" << endl << endl;

		int choice = readNumber(leave);
		if (choice == leave) return;
		if (choice == 0) {
			showInstructions();
			continue; // back to the top to redraw the shop
		}

		int pick = choice - 1; // the list starts at 0, the menu starts at 1
		int price = stock[pick]->getPrice();

		if (price > gold) {
			cout << "You can't afford that!" << endl;
			pause();
			continue;
		}

		Player* owner = chooseOwner(team, *stock[pick]);
		if (owner == nullptr) continue; // cancelled, so nothing is spent

				string name = stock[pick]->getName();
		bool isFood = itemSection(*stock[pick]) == 0;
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
		    pause();
			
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
    		pause();
			
		}
		
		 
		
		
		stock.erase(stock.begin() + pick); // sold, so remove the empty slot
		
		
	}
}


void openInv(Player& player){
    while (true){
        
        cout << CLS;
        cout << "--- " << player.getName() << "'s inventory ---" << endl << endl;
        
        
        
        vector<unique_ptr<Object>>& playerInv = player.getInvItems();
        
        if (playerInv.empty()){
            cout << player.getName() << "'s inventory is empty";
            pause();
            return;
        }
        
        cout << "Choose an item to use" << endl << endl;
        
        int counter = 1;
        
        for (auto& obj : playerInv){
	    
    	    cout << to_string(counter) << " ";
    	    cout << obj->print() << endl;
    	    counter ++;
	    }
	    
	    int itemChoice;
	    int leave = playerInv.size() + 1;
        cout << endl << leave << ". Leave" << endl;
        cout << endl;
	    
	    
	    itemChoice = readNumber(leave);
	    
	    if (itemChoice == leave){
	        return;
	    }
	    
	    int itemPick = itemChoice -1;
	    
	    
	    if (player.use(playerInv[itemPick]->getName())){
	        cout << "Item used";
	        pause();
	        return;
	    }
	    else{
	        cout << "Item couldn't be used";
	        pause();
	        continue;
	    }


    }
}



int main() {
	srand(time(0));

	showStory();
	showInstructions();

	vector<unique_ptr<Player>> team = makeTeam();
	int gold = 0;

	for (int wave = 1; wave <= 5; wave++) {
		cout << CLS << "===== WAVE " << wave << " =====" << endl << endl;
		pause();

		vector<unique_ptr<Player>> aliens = makeWave(wave);
		if (!battle(team, aliens)) {
			cout << endl << "Your team has fallen... GAME OVER" << endl;
			return 0;
		}

		int reward = wave * 20;
		gold += reward;
		cout << CLS << "Wave " << wave << " cleared! You earned " << reward
			<< " gold. Total: " << gold << endl;
		pause();

		if (wave < 5) openShop(team,gold);
	}

	cout << CLS << "The rescue ship has arrived. YOU WIN!" << endl;
	return 0;
}
