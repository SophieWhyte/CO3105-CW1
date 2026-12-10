#include "GameEntities.h"

// -------------------- Object class ----------------------

Object::Object(const string& name, int value) {
	// IMPLEMENT ME
	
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

// ------------------- Food class ----------------------

Food::Food(const string& name, int value) {
    
    name_ = name;
    value_ = value;
	// IMPLEMENT ME

}

Food::~Food() {
	// IMPLEMENT ME

}

string Food::print() const {
    
    
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Food, value: " + strVal;
    
    return output;
};

void Food::use(Player& player) {
    
}

// ------------------- Weapon class ----------------------

Weapon::Weapon(const string& name, int value) {
	// IMPLEMENT ME
	name_ = name;
    value_ = value;

}

Weapon::~Weapon() {
	// IMPLEMENT ME

}

string Weapon::print() const {
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Weapon, value: " + strVal;
    
    return output;
};


// ------------------- Armour class ----------------------

Armour::Armour(const string& name, int value) {
	// IMPLEMENT ME
	name_ = name;
    value_ = value;

}

Armour::~Armour() {
	// IMPLEMENT ME

}

string Armour::print() const {
    std::string strVal = std::to_string(value_);
    
    std::string output = name_ + ", type: Armour, value: " + strVal;
    
    return output;
};


// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) {
	// IMPLEMENT ME

}

Player::~Player() {
	// IMPLEMENT ME

}

string Player::getName() const {
	// IMPLEMENT ME

	return ""; // dummy
}

int Player::getHealth() const {
	// IMPLEMENT ME

	return -1; // dummy;
}

int Player::getMaxHealth() const {
	// IMPLEMENT ME

	return -1; // dummy;
}

string Player::getInventory() const {
	// IMPLEMENT ME

	return ""; // dummy
}

string Player::print() const {
	// IMPLEMENT ME

	return ""; // dummy
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
	// IMPLEMENT ME

	return os; // dummy
}

void Player::pickup(unique_ptr<Object> p) {
	// IMPLEMENT ME

}

bool Player::use(const string& name, Player& player) {
	// IMPLEMENT ME

	return false; // dummy
}

bool Player::use(const string& name) {
	// This one is done for you
	return use(name, *this); // call the 2-paramater version above
}

// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower) {
	// IMPLEMENT ME

}

Fighter::~Fighter() {
	// IMPLEMENT ME

}

int Fighter::getAttackingPower() const {
	// IMPLEMENT ME

	return -1; // dummy
}

void Fighter::attack(Player& other) {
	// IMPLEMENT ME

}

// ------------------- Healer class ----------------------

Healer::Healer(const string& name, int maxHealth, int healingPower) {
	// IMPLEMENT ME

}

Healer::~Healer() {
	// IMPLEMENT ME

}

int Healer::getHealingPower() const {
	// IMPLEMENT ME

	return -1; // dummy
}

void Healer::heal(Player& other) {
	// IMPLEMENT ME

}
