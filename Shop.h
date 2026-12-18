

#ifndef SHOP_H_
#define SHOP_H_

#include "GameEntities.h"


#include <iostream>
#include <string>
#include <memory>
#include <vector>


class Shop {
public:

    Shop();
    
    vector<unique_ptr<Object>>& getShopItems();
    
    void setShopItems(vector<unique_ptr<Object>>);
    
    void addItem(unique_ptr<Object>);
    
    void visitShop(Player& p);

private:

    vector<unique_ptr<Object>> shopItems_;
    

};

#endif

