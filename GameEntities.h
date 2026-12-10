#ifndef GAMEENTITIES_H_
#define GAMEENTITIES_H_

#include <iostream>
#include <string>
#include <memory>
using std::string;
using std::unique_ptr;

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
	void use(Player& player);

	// Add any member functions if needed

	// Add any protected/private member variables if needed
protected:
	string name_;
	int value_;


// Overloaded output stream redirection operator, printing the object to
// the output stream
friend std::ostream& operator<<(std::ostream& os, const Object& o);

// You can also "friend" other classes

};

class Food : public Object {
public:
	// Constructor
	Food(const string& name, int value);

	// Destructor
	~Food();

	// Add any member functions if needed
	string print() const override;
	
	void use(Player& player);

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

	// Return the max health of the player
	int getMaxHealth() const;

	// Return a string giving details of a player
	virtual string print() const = 0;

	// Return a string listing all objects this player owns
	string getInventory() const;

	// Add the object pointed to by the unique pointer to the
	// inventory of objects this player carries.
	// As this is a unique pointer, it has to be "moved" into this
	// function using std::move().
	void pickup(unique_ptr<Object> obj);

	// Use the object with the given name
	bool use(const string& name, Player& player);
	bool use(const string& name);

	// Add any member functions if needed

	// Add any protected or private member variables

protected:
    string name_;
    int maxHealth_;
    int health_;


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
