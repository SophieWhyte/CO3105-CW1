

#ifndef SHOP_H_
#define SHOP_H_

#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>
#include <cstdlib>
#include <time.h>

#include "GameEntities.h"
#include "GameLogic.h"
#include "BattleLogic.h"

using namespace std;
#define CLS "\033[2J\033[3J\033[H"


class Shop {
public:

    Shop(vector<unique_ptr<Object>>& allItems);
    ~Shop();
    //when making a shop, it should roll items on initialise

    /*
    
    vector<unique_ptr<Object>>& getShopItems();
    
    void setShopItems(vector<unique_ptr<Object>>);
    
    void addItem(unique_ptr<Object>);
    
    void visitShop(Player& p);
    */

    vector<unique_ptr<Object>>& getStock();

    //grrrrr, dont like this
    int itemSection(const Object& item);
	


    // Says what an item does, e.g. "Heals 20 HP"
    string describeItem(const Object& item);

    // Picks a rarity at random. Common is most likely, Legendary least
    Rarity rollRarity();

    // Rolls a rarity, then takes a random item of that rarity out of the list
    unique_ptr<Object> takeItem(vector<unique_ptr<Object>>& items, bool foodOnly);

    // Picks 4 different items for one shop visit. The first is always food
    vector<unique_ptr<Object>> makeStock(vector<unique_ptr<Object>>& allItems);

    // Asks who should get an item. Only Fighters can have weapons
    // Returns nullptr if the user cancels
    Player* chooseOwner(const vector<unique_ptr<Player>>& team, const Object& item);

    static void openShop(Shop& shop,const vector<unique_ptr<Player>>& team, int& gold);






private:

    vector<unique_ptr<Object>> shopItems_;
    

};

#endif

