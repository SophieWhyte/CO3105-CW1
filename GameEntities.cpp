#include "GameEntities.h"
#include "BattleLogic.h"
#include "GameLogic.h"
#include <algorithm>
#include <vector>
#include <stdexcept>
using namespace std;

// -------------------- Rarity enum ----------------------

string rarityName(Rarity rarity) {
	if (rarity == Rarity::Common) return "Common";
	if (rarity == Rarity::Rare) return "Rare";
	if (rarity == Rarity::Epic) return "Epic";
	return "Legendary";
}

// -------------------- Object class ----------------------

Object::Object(const string& name, int value, Rarity rarity, int price) {
	// An object must have a positive value
	if (value <= 0) {
		throw std::invalid_argument("Object value must be positive.");
	}
	name_ = name;
	value_ = value;
	rarity_ = rarity;
	price_ = price;
}

Object::~Object() {
	// unique_ptr handles the inventory
}

string Object::getName() const {
	return name_;
}

int Object::getValue() const {
	return value_;
}

Rarity Object::getRarity() const {
	return rarity_;
}

int Object::getPrice() const {
	return price_;
}

std::ostream& operator<<(std::ostream& os, const Object& o) {
	  return os << o.print();
}

bool Object::consume() {return false;}

// ------------------- Food class ----------------------
Food::Food(const string& name, int value, Rarity rarity, int price) : Object(name, value, rarity, price) {}

Food::~Food() {
	// unique_ptr handles the inventory
}

string Food::print() const {
    std::string strVal = std::to_string(value_);
    std::string output = name_ + ", type: Food, value: " + strVal;
    
    return output;
};

void Food::use(Player& player) {
    player.setHealth(player.getHealth() + getValue());
}

int Food::getShopSection() {
    return 0;
}

bool Food::consume() {return true;}

// ------------------- Weapon class ----------------------
Weapon::Weapon(const string& name, int value, Rarity rarity, int price) : Object(name, value, rarity, price) {}
Weapon::~Weapon() {
	// unique_ptr handles the inventory
}

string Weapon::print() const {
    std::string strVal = std::to_string(value_);
    std::string output = name_ + ", type: Weapon, value: " + strVal;
    
    return output;
};

void Weapon::use(Player& player) {
    player.setWeapon(this);

}

int Weapon::getShopSection() {
    return 1;
}



// ------------------- Armour class ----------------------
Armour::Armour(const string& name, int value, Rarity rarity, int price) : Object(name, value, rarity, price) {}

Armour::~Armour() {
	// unique_ptr handles the inventory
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

int Armour::getShopSection() {
    return 2;
}

// ------------------- Player class ----------------------

Player::Player(const string& name, int maxHealth) {
	if (maxHealth <= 0) {
		throw std::invalid_argument("Max health must be positive");
	}
	
	name_ = name;
	maxHealth_ = maxHealth;
	health_ = maxHealth;

}

Player::~Player() {
	// unique_ptr handles the inventory

}

string Player::getName() const {
	return name_;
}

int Player::getHealth() const {
	return health_;
}

void Player::setHealth(int health) {
    if (health < 0) {
	health = 0;
	}
	if (health > maxHealth_) {
		health = maxHealth_;
	}
	health_ = health;
}

int Player::getMaxHealth() const {
	return maxHealth_;
}

void Player::setMaxHealth(int maxHealth) {
	if (maxHealth <= 0) {
		throw std::invalid_argument("Max health must be positive");
	}
    maxHealth_ = maxHealth;
	if (health_ > maxHealth_) {
		health_ = maxHealth_;
	}
}

string Player::getInventory() const {
	string output;
	
	for (auto& obj : inventory_){
	    if (!output.empty()){
	        output += "\n";
	    }
	    output += obj->print();    
	}
	return output;
}

vector<unique_ptr<Object>>& Player::getInvItems(){
    return inventory_;
}





std::ostream& operator<<(std::ostream& os, const Player& p) {
    return os << p.print();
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
	    return (objA->getName() < objB->getName());
	});

}

bool Player::use(const string& name, Player& player) {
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
	      inventory_.erase(it);  
	    }
	    return true;
	}
	return false;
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

bool Player::canAttack(){return true;}


// ------------------- Fighter class ----------------------

Fighter::Fighter(const string& name, int maxHealth, int attackingPower): Player(name, maxHealth) {
	if (attackingPower <= 0){
	    throw std::invalid_argument("Attacking power must be positive");
	}

    attackingPower_ = attackingPower;
}

Fighter::~Fighter() {
	// unique_ptr handles the inventory
}

int Fighter::getAttackingPower() const {
	return attackingPower_;
}

void Fighter::attack(Player& other) {
		
	if (!other.isAlive()) {
		throw std::logic_error("Stop! Stop! " + other.getName() + " is already dead.");
	}
	if (!isAlive()) {
	    throw std::logic_error("Your player, "+ name_ +" is dead");
	}

	int damage = calculateDamage(other);


	// setHealth stops this going below 0
    other.setHealth(other.getHealth() - damage);

}

int Fighter::calculateDamage(Player& other){

	int damage = getAttackingPower();

    const Weapon* weaponInUse = getWeapon();
    if (weaponInUse != nullptr) {
        damage += weaponInUse->getValue();
    }

    const Armour* armour = other.getArmour();
    if (armour != nullptr) {
        damage -= armour->getValue();
    }

    if (damage < 0) {
		damage = 0;
	}

	if (damage > other.getHealth()) {
        damage = other.getHealth();
    }
	
	return damage;

}

string Fighter::print() const {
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

	return output;
}

void Fighter::doAction(BattleLogic& battle) {

	vector<unique_ptr<Player>>& playerTeam = battle.getPlayers();
	vector<unique_ptr<Player>>& alienTeam = battle.getAliens();

	Player* target = nullptr;
	while (target == nullptr) {
		cout << CLS;
		GameLogic::displayGroup("Your Team", playerTeam);
		GameLogic::displayGroup("Aliens", alienTeam);

		
		cout << name_ << ": who do you want to attack?" << endl;
		target = battle.chooseTarget(alienTeam);
	}


	int damage = calculateDamage(*target);

	attack(*target);

	cout << getName() << " attacks " << target->getName()
		<< " for " << damage << " damage!" << endl;


}


void Fighter::npcAction(BattleLogic& battle){
    
    vector<unique_ptr<Player>>& playerTeam = battle.getPlayers();
    
    Player* target = battle.pickRandom(playerTeam);
    
    int damage = calculateDamage(*target);
    attack(*target);

    cout << getName() << " attacks " << target->getName()
    << " for " << damage << " damage!" << endl;
    
    
    
    
}

void Fighter::printStats() {
    int damage = getAttackingPower();
	const Weapon* weapon = getWeapon();
	if (weapon != nullptr) {
	    damage += weapon->getValue();
	    
	}

	cout << "Damage " << damage;
	if (weapon != nullptr) {
		cout << " (" << weapon->getName() << " +" 
		<< weapon->getValue() << ", " << rarityName(weapon->getRarity()) << ")";
	}
	
	const Armour* armour = getArmour();
	if (armour != nullptr) {
		cout << "  Blocks " << armour->getValue() << " (" << armour->getName() << ", " << rarityName(armour->getRarity()) << ")";
	}
	cout << endl;
    
}

// ------------------- Healer class ----------------------

Healer::Healer(const string& name, int maxHealth, int healingPower): Player(name, maxHealth) {
	if (healingPower <= 0) {
		throw std::invalid_argument("Healing power must be positive");
	}
	healingPower_ = healingPower;
}

Healer::~Healer() {
	//unique_ptr handles the inventory

}

int Healer::getHealingPower() const {
	return healingPower_;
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
	// setHealth caps this at max health

	int healing = calculateHealing(other);

	other.setHealth(other.getHealth() + healing);


	

}

int Healer::calculateHealing(Player& other){


	int healing = getHealingPower();

	if (other.getHealth() + healing > other.getMaxHealth()){
		healing = other.getMaxHealth() - other.getHealth();
	}

	return healing;

}

string Healer::print() const {
	string output = "Name: " + name_ + "\nType: Healer \nHealth: ";
	output += std::to_string(health_) +"/" + std::to_string(maxHealth_);
	if(armourInUse_ == nullptr){
	    output +=  "\nArmour in use: none";
	} else{
	    output +=  "\nArmour in use: " + armourInUse_->getName();
	}

	return output;
}


void Healer::doAction(BattleLogic& battle) {

	vector<unique_ptr<Player>>& playerTeam = battle.getPlayers();
	vector<unique_ptr<Player>>& alienTeam = battle.getAliens();
	
	
	if (battle.findMostHurt(playerTeam) == nullptr) {
			cout << CLS;
			GameLogic::displayGroup("Your Team", playerTeam);
			GameLogic::displayGroup("Aliens", alienTeam);
			cout << "Nobody's hurt, so " << getName() << " takes a break." << endl;
			return;
	}

	Player* target = nullptr;
	while (target == nullptr) {
		cout << CLS;
		GameLogic::displayGroup("Your Team", playerTeam);
		GameLogic::displayGroup("Aliens", alienTeam);

		
		cout << getName() << ": who do you want to heal?" << endl;
		target = battle.chooseTarget(playerTeam);

		// don't waste the turn on someone at full health
		if (target != nullptr && target->getHealth() == target->getMaxHealth()) {
			cout << target->getName() << " is already at full health!" << endl;
			GameLogic::pause();
			target = nullptr;
		}
		
	}


	int healing = calculateHealing(*target);

	heal(*target);

	cout << getName() << " heals " << target->getName() << " for "
		<< healing << " health." << endl;
	
}

void Healer::npcAction(BattleLogic& battle){
    
    vector<unique_ptr<Player>>& alienTeam = battle.getAliens();
    
    Player* target = battle.findMostHurt(alienTeam);
    
    int healing = calculateHealing(*target);

	heal(*target);

	cout << getName() << " heals " << target->getName() << " for "
		<< healing << " health." << endl;
    
}

bool Healer::canAttack(){return false;}

void Healer::printStats() {
    
    cout << "Heals " << getHealingPower();
	
	const Armour* armour = getArmour();
	if (armour != nullptr) {
		cout << "  Blocks " << armour->getValue() << " (" << armour->getName() << ", " << rarityName(armour->getRarity()) << ")";
	}
	cout << endl;
    
}



