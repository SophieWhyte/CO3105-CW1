#ifndef GAMEENTITIES_H_
#define GAMEENTITIES_H_

#include <iostream>
#include <string>
#include <memory>
#include <vector>
using std::string;
using std::unique_ptr;
using namespace std;

class Player; // forward declaration so that Object can refer to Player
class BattleLogic;

// -------------------- Rarity enum ----------------------
//added enum class for rarity of items
//It has four possible values: Common, Rare, Epic, and Legendary.
//These value affect how often an item appears in the shop.
enum class Rarity { Common, Rare, Epic, Legendary };

string rarityName(Rarity rarity);

// ------------------ Object and its subclasses -------------------

class Object {
public:

	// Constructor, specifying the name and the value of an object
	Object(const string& name, int value, Rarity rarity = Rarity::Common, int price = 0);

	// Destructor find
	virtual ~Object();

	// Return the name of the object
	string getName() const;

	// Return the value of the object
	int getValue() const;

	// Return how rare the object is
	Rarity getRarity() const;

	// Return how much gold the object costs in the shop
	int getPrice() const;

	// Return a string giving details of the object
	virtual string print() const = 0;

	// Use this object on the given player
	virtual void use(Player& player) = 0;
	
	// Add any member functions if needed
	
	virtual int getShopSection() = 0;
	
    virtual bool consume();
    
	// Add any protected/private member variables if needed
protected:
	string name_;
	int value_;
	Rarity rarity_;
	int price_;


// Overloaded output stream redirection operator, printing the object to
// the output stream
friend std::ostream& operator<<(std::ostream& os, const Object& o);

// You can also "friend" other classes
// friend class Player;

};

class Food : public Object {
public:
	// Constructor
	//Rarity and price are optional, so the tests' two-value version still works
	Food(const string& name, int value, Rarity rarity = Rarity::Common, int price = 0);

	// Destructor
	~Food();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;
	
	int getShopSection() override;
	
	bool consume() override;

	// Add any protected/private member variables if needed


};

class Weapon : public Object {
public:
	// Constructor
	//Rarity and price are optional, so the tests' two-value version still works
	Weapon(const string& name, int value, Rarity rarity = Rarity::Common, int price = 0);

	// Destructor
	~Weapon();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;
	
	int getShopSection() override;

	// Add any protected/private member variables if needed

};

class Armour : public Object {
public:
	// Constructor
	//Rarity and price are optional, so the tests' two-value version still works
	Armour(const string& name, int value, Rarity rarity = Rarity::Common, int price = 0);

	// Destructor
	~Armour();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;
	
	int getShopSection() override;


	// Add any protected/private member variables if needed

};

// ----------------- Player and its subclasses --------------------

class Player {
public:
	// Constructor, specifying the name and max health of the player
	Player(const string& name, int maxHealth);

	// Destructor
	virtual ~Player();

	// Return the name of the player
	string getName() const;

	// Return the current health of the player
	int getHealth() const;
	
	void setHealth(int health);

	// Return the max health of the player
	int getMaxHealth() const;
	
	void setMaxHealth(int maxHealth);

	// Return a string giving details of a player
	virtual string print() const = 0;

	// Return a string listing all objects this player owns
	string getInventory() const;

	// Return true if the player's health is above zero
	bool isAlive() const;

	// Add the object pointed to by the unique pointer to the
	// inventory of objects this player carries.
	// As this is a unique pointer, it has to be "moved" into this
	// function using std::move().
	void pickup(unique_ptr<Object> obj);


	bool use(const string& name, Player& player);
	bool use(const string& name);

	virtual void doAction(BattleLogic& battle) = 0;
	
	//im going to set this default to true, since it makes sense that most player types have 
	//some way to attack. it will be overridden by those that cant, such as healers
	virtual bool canAttack();
	
	virtual void npcAction(BattleLogic& battle) = 0;
	
	virtual void printStats() = 0;

	
	void setWeapon(Weapon *weapon);
	void setArmour(Armour *armour);
	
	vector<unique_ptr<Object>>& getInvItems();

	// Return the armour currently in use by this player, or nullptr if none
	const Armour* getArmour() const;
	const Weapon* getWeapon() const;
	

protected:
    string name_;
    int health_;
    int maxHealth_;

    Weapon *weaponInUse_ = nullptr;
    Armour *armourInUse_ = nullptr;
    
    vector<unique_ptr<Object>> inventory_;


// Overloaded stream redirection operator, printing the player to
// the given output stream
friend std::ostream& operator<<(std::ostream& os, const Player& p);

// You can "friend" other classes

};

class Fighter : public Player {
public:
	// Constructor
	Fighter(const string& name, int maxHealth, int attackingPower) ;

	// Destructor
	~Fighter();

	// Return the attacking power of the player
	int getAttackingPower() const;

	// Attack the specified player
	void attack(Player& other);

	// Add any other functions if needed
	string print() const override;

	int calculateDamage(Player& other);

	void doAction(BattleLogic& battle) override;
	
	void npcAction(BattleLogic& battle) override;
	
	void printStats() override;
	

	// Add any protected/private member variables if needed

private:
    int attackingPower_;
    

};

class Healer : public Player {
public:
	// Constructor
	Healer(const string& name, int maxHealth, int healingPower) ;

	// Destructor
	~Healer();

	// Return the healing power of the player
	int getHealingPower() const;

	// Heal the specified player
	void heal(Player& other);

	// Add any other functions if needed
	string print() const override;
	
	int calculateHealing(Player& other);

	void doAction(BattleLogic& battle) override;
	
	void npcAction(BattleLogic& battle) override;
	
	virtual bool canAttack();
	
	void printStats() override;

	// Add any protected/private member variables if needed
private:
    int healingPower_;

};

#endif /* GAMEENTITIES_H_ */
