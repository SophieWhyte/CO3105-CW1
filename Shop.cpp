

#include "Shop.h"


#include <algorithm>
#include <vector>
#include <stdexcept>
using namespace std;




    Shop::Shop(){
        
    };
    
    vector<unique_ptr<Object>>& Shop::getShopItems() {
        return shopItems_;
    };
    
    void Shop::setShopItems(vector<unique_ptr<Object>>){};
    
    void Shop::addItem(unique_ptr<Object>){};
    
    void Shop::visitShop(Player& p) {
        
        vector<unique_ptr<Object>>& shopItems = getShopItems();

		int i = rand() % shopItems.size();
		if (shopItems[i] != nullptr) { // else item gone
			cout << "You picked up a " << shopItems[i]->getName() << endl;
			p.pickup(std::move(shopItems[i]));
		}
	}