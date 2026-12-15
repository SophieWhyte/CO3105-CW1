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

// ------------------ Object and its subclasses -------------------

class Object {
public:

	// Default constructor, just to make this release version compilable.
	// If your implementation is correct this should be removed
	Object(){};

	// Constructor, specifying the name and the value of an object
	Object(const string& name, int value);

	// Destructor
	~Object();

	// Return the name of the object
	string getName() const;

	// Return the value of the object
	int getValue() const;

	// Return a string giving details of the object
	virtual string print() const = 0;

	// Use this object on the given player
	virtual void use(Player& player);
	
	virtual bool consume();
	

	// Add any member functions if needed

	// Add any protected/private member variables if needed
protected:
	string name_;
	int value_;
	


// Overloaded output stream redirection operator, printing the object to
// the output stream
friend std::ostream& operator<<(std::ostream& os, const Object& o);

// You can also "friend" other classes

friend class Player;

};

class Food : public Object {
public:
	// Constructor
	Food(const string& name, int value);

	// Destructor
	~Food();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;
	
	bool consume() override;

	// Add any protected/private member variables if needed


};

class Weapon : public Object {
public:
	// Constructor
	Weapon(const string& name, int value);

	// Destructor
	~Weapon();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;
	

	// Add any protected/private member variables if needed

};

class Armour : public Object {
public:
	// Constructor
	Armour(const string& name, int value);

	// Destructor
	~Armour();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player) override;


	// Add any protected/private member variables if needed

};

// ----------------- Player and its subclasses --------------------

class Player {
public:

	// Default constructor, just to make this release version compilable.
	// If your implementation is correct this should be removed
	Player(){};

	// Constructor, specifying the name and max health of the player
	Player(const string& name, int maxHealth);

	// Destructor
	~Player();

	// Return the name of the player
	string getName() const;

	// Return the current health of the player
	int getHealth() const;
	
	void setHealth(int health);

	// Return the max health of the player
	int getMaxHealth() const;
	
	void setMaxHealth(int health);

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

	
	void setWeapon(Weapon *weapon);
	void setArmour(Armour *armour);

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

	// Add any protected/private member variables if needed
private:
    int healingPower_;

};

#endif /* GAMEENTITIES_H_ */
