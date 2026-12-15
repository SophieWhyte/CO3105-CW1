#include "GameEntities.h"
#include <algorithm>
#include <vector>
#include <stdexcept>
using namespace std;

// -------------------- Object class ----------------------

Object::Object(const string& name, int value) {
	// An object must have a positive value
	if (value <= 0) {
		throw std::invalid_argument("Object value must be positive.");
	}
	
	name_ = name;
	value_ = value;

}

Object::~Object() {
	// IMPLEMENT ME

}

string Object::getName() const {
	// IMPLEMENT ME
	return name_;

	//return ""; // dummy
}

int Object::getValue() const {
	// IMPLEMENT ME
	return value_;

	//return -1; // dummy
}

string Object::print() const {
	// IMPLEMENT ME

	return ""; // dummy
}

void Object::use(Player& player) {
	// IMPLEMENT ME

}

std::ostream& operator<<(std::ostream& os, const Object& o) {
	// IMPLEMENT ME
	
	  return os << o.print();

	//return os; // dummy
}

bool Object::consume() {return false;}

// ------------------- Food class ----------------------

Food::Food(const string& name, int value) : Object(name, value) {}

Food::~Food() {
	// IMPLEMENT ME

}

string Food::print() const {
    
    
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Food, value: " + strVal;
    
    return output;
};

void Food::use(Player& player) {
    
    int playerHealth = player.getHealth();
    int healing = playerHealth + getValue();
    if (healing > player.getMaxHealth()){
        player.setHealth(player.getMaxHealth());
    }
    else{
        player.setHealth(healing);
    }
    
    
    
    
}

bool Food::consume() {return true;}

// ------------------- Weapon class ----------------------

Weapon::Weapon(const string& name, int value) : Object(name, value){}

Weapon::~Weapon() {
	// IMPLEMENT ME

}

string Weapon::print() const {
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Weapon, value: " + strVal;
    
    return output;
};

void Weapon::use(Player& player) {
    
    player.setWeapon(this);

}



// ------------------- Armour class ----------------------

Armour::Armour(const string& name, int value) : Object(name, value) {}

Armour::~Armour() {
	// IMPLEMENT ME

}

string Armour::print() const {
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Armour, value: " + strVal;
    
    return output;
};

void Armour::use(Player& player) {
    player.setArmour(this);
}

const Armour* Player::getArmour() const {
	return armourInUse_;
}

const Weapon* Player::getWeapon() const {
	return weaponInUse_;
}

// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) {
	// IMPLEMENT ME
	name_ = name;
	maxHealth_ = maxHealth;
	health_ = maxHealth;

}

Player::~Player() {
	// IMPLEMENT ME

}

string Player::getName() const {
	// IMPLEMENT ME

	return name_; // dummy
}

int Player::getHealth() const {
	// IMPLEMENT ME

	return health_; // dummy;
}

void Player::setHealth(int health) {
    health_ = health;
}

int Player::getMaxHealth() const {
	// IMPLEMENT ME

	return maxHealth_; // dummy;
}

void Player::setMaxHealth(int health) {
    maxHealth_ = health;
}

string Player::getInventory() const {
	// IMPLEMENT ME
	string output;
	
	for (auto& obj : inventory_){
	    if (!output.empty()){
	        output += "\n";
	    }
	    output += obj->print();
	    
	    
	}

	return output; // dummy
}




string Player::print() const {
	// IMPLEMENT ME

	return ""; // dummy
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
	// IMPLEMENT ME
    
    return os << p.print();
    
	//return os; // dummy
}

bool Player::isAlive() const {
	return health_ > 0;
}

void Player::pickup(unique_ptr<Object> p) {
	// Prevents dead players from picking anything up
	if (!isAlive()) {
		throw std::logic_error(name_ + " is dead and cannot pick up items.");
	}

	inventory_.push_back(std::move(p));
	std::sort(inventory_.begin(), inventory_.end(), 
	[] (const unique_ptr<Object>& objA, const unique_ptr<Object>& objB) -> bool{
	    return (objA->name_ < objB->name_);
	});

}

bool Player::use(const string& name, Player& player) {
	// IMPLEMENT ME
	
	//call the object.use() function on the object in the players inventory.
	
	//get the players inventory
	//search the inv for the food. possibly matching the address of unique_ptr?
	//call object.use(player)

	if (!isAlive()) {
		throw std::logic_error(name_ + " is dead and cannot use items.");
	}
	
	auto it = find_if(inventory_.begin(),inventory_.end(), 
		[&name] (const unique_ptr<Object>& objToUse) {
	    	return objToUse->getName() == name;
		} 
	);
	
	if (it != inventory_.end()){
	    (*it)->use(player);
	    if ((*it)->consume()){
	      player.inventory_.erase(it);  
	    }
	    return true;
	}
	return false; // dummy
}

bool Player::use(const string& name) {
	// This one is done for you
	return use(name, *this); // call the 2-paramater version above
}


void Player::setWeapon(Weapon *weapon){
    
    weaponInUse_ = weapon;
    
}

void Player::setArmour(Armour *armour){
    
    armourInUse_ = armour;
    
}

// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower) {
	name_ = name;
	if (maxHealth <= 0){
	    throw std::invalid_argument("Max health must be positive");
	}
	if (attackingPower <= 0){
	    throw std::invalid_argument("Attacking power must be positive");
	}
	maxHealth_ = maxHealth;
	health_ = maxHealth;
    attackingPower_ = attackingPower;
}

Fighter::~Fighter() {
	// IMPLEMENT ME

}

int Fighter::getAttackingPower() const {
	// IMPLEMENT ME

	return attackingPower_; // dummy
}

void Fighter::attack(Player& other) {
		
	if (!other.isAlive()) {
		throw std::logic_error("Stop! Stop! " + other.getName() + " is already dead.");
	}
	if (!isAlive()) {
	    throw std::logic_error("Your player, "+ name_ +" is dead");
	}
	
	int damage = attackingPower_;
	if (weaponInUse_ != nullptr) {
		damage += weaponInUse_->getValue();
	}

	if (damage < 0){
	    damage = 0;
	}
	
	int newHealth = other.getHealth() - damage;
	if (newHealth < 0) {
		other.setHealth(0);
	}
	else {
		other.setHealth(newHealth);
	}

}
string Fighter::print() const {
	// IMPLEMENT ME
	string output = "Name: " + name_ + "\nType: Fighter \nHealth: ";
	output += std::to_string(health_) +"/" + std::to_string(maxHealth_);
	if(weaponInUse_ == nullptr){
	    output +=  "\nWeapon in use: none";
	} else{
	    output +=  "\nWeapon in use: " + weaponInUse_->getName();
	}
	if(armourInUse_ == nullptr){
	    output +=  "\nArmour in use: none";
	} else{
	    output +=  "\nArmour in use: " + armourInUse_->getName();
	}

	return output; // dummy
}

// ------------------- Healer class ----------------------

Healer::Healer(const string& name, int maxHealth, int healingPower) {
	name_ = name;

	if (maxHealth <= 0){
	    throw std::invalid_argument("Max health must be positive");
	}
	if (healingPower <= 0){
	    throw std::invalid_argument("Healing power must be positive");
	}
	maxHealth_ = maxHealth;
	health_ = maxHealth;
	healingPower_ = healingPower;

}

Healer::~Healer() {
	// IMPLEMENT ME

}

int Healer::getHealingPower() const {
	// IMPLEMENT ME

	return healingPower_; // dummy
}

void Healer::heal(Player& other) {
	// healer must be alive
	if (!isAlive()) {
		throw std::logic_error(name_ + " is dead and cannot heal.");
	}
	// cannot ressurect dead players
	if (!other.isAlive()) {
		throw std::logic_error(other.getName() + " is already dead and cannot be healed.");
	}
	int otherHealth = other.getHealth();
	int healing = otherHealth + healingPower_;
	if (healing > other.getMaxHealth()){
	    other.setHealth(other.getMaxHealth());
	}
	else{
	    other.setHealth(healing);
	}

}
string Healer::print() const {
	// IMPLEMENT ME
	
	string output = "Name: " + name_ + "\nType: Healer \nHealth: ";
	output += std::to_string(health_) +"/" + std::to_string(maxHealth_);
	if(armourInUse_ == nullptr){
	    output +=  "\nArmour in use: none";
	} else{
	    output +=  "\nArmour in use: " + armourInUse_->getName();
	}

	return output; // dummy
}
