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

    //better as a switch statement i think

    switch (wave){
        case 1:
            aliens.push_back(make_unique<Fighter>("Blip", 25, 6));
		    aliens.push_back(make_unique<Fighter>("Blop", 25, 6));
            break;

        case 2:
            aliens.push_back(make_unique<Fighter>("Zorp", 35, 8));
            aliens.push_back(make_unique<Fighter>("Zarp", 35, 8));
            aliens.push_back(make_unique<Healer>("Goo Medic", 25, 6));
            break;

        case 3:
            aliens.push_back(make_unique<Fighter>("Fang", 50, 11));
            aliens.push_back(make_unique<Fighter>("Claw", 50, 11));
            aliens.push_back(make_unique<Fighter>("Spike", 40, 13));
            break;
        case 4:
            aliens.push_back(make_unique<Fighter>("Brute", 80, 16));
            aliens.push_back(make_unique<Fighter>("Stalker", 60, 18));
            aliens.push_back(make_unique<Healer>("Slime Medic", 45, 10));
            break;

        case 5:
            aliens.push_back(make_unique<Fighter>("Alien Queen", 200, 24));
		    aliens.push_back(make_unique<Healer>("Royal Medic", 60, 12));
            break;

        default:
            cout << "Invalid wave number! Adding default Alien" << endl;
            aliens.push_back(make_unique<Fighter>("BeepBoop", 1, 1));

        break;

    }
    return aliens;
}

//creates all shop items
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


int main() {
	srand(time(0));

	GameLogic::showStory();
	GameLogic::showInstructions();

	vector<unique_ptr<Player>> team = makeTeam();
    vector<unique_ptr<Object>> allItems = makeAllItems();
	int gold = 0;

	for (int wave = 1; wave <= 5; wave++) {
		cout << CLS << "===== WAVE " << wave << " =====" << endl << endl;
		GameLogic::pause();

		vector<unique_ptr<Player>> aliens = makeWave(wave);
		if (!GameLogic::battle(team, aliens)) {
			cout << endl << "Your team has fallen... GAME OVER" << endl;                                            
			return 0;
		}

		int reward = wave * 20;
		gold += reward;
		cout << CLS << "Wave " << wave << " cleared! You earned " << reward
			<< " gold. Total: " << gold << endl;
		GameLogic::pause();
		
		if (wave < 5){
		    Shop shop(allItems);
		    Shop::openShop(shop, team, gold);
		}

	}

	cout << CLS << "The rescue ship has arrived. YOU WIN!" << endl;
	return 0;
}