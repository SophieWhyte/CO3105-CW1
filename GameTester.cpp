#include <iostream>
#include <sstream>
#include <stdexcept>
#include "GameEntities.h"
#include "GameTester.h"

using namespace std;

GameTester::GameTester() : error_(false), funcname_("") {}

// Object ctor, getters
void GameTester::testa() {
	funcname_ = "GameTester::testa";
	{

	Food f("apple", 5);
	Weapon w("gun", 50);
	Armour a("helmet", 10);
	if (f.getName() != "apple")
		errorOut_("food wrong name: ", "apple", f.getName(), 1);
	if (w.getName() != "gun")
		errorOut_("weapon wrong name: ", "gun", w.getName(), 1);
	if (a.getName() != "helmet")
		errorOut_("armour wrong name: ", "helmet", a.getName(), 1);
	if (f.getValue() != 5)
		errorOut_("food wrong value: ", 5, f.getValue(), 1);
	if (w.getValue() != 50)
		errorOut_("weapon wrong value: ", 50, w.getValue(), 1);
	if (a.getValue() != 10)
		errorOut_("armour wrong value: ", 10, a.getValue(), 1);

	// polymorphic
	Object &o1 = f, &o2 = w, &o3 = a;
	if (o1.getName() != "apple")
		errorOut_("food wrong name: ", "apple", o1.getName(), 2);
	if (o2.getName() != "gun")
		errorOut_("weapon wrong name: ", "gun", o2.getName(), 2);
	if (o3.getName() != "helmet")
		errorOut_("armour wrong name: ", "helmet", o3.getName(), 2);
	if (o1.getValue() != 5)
		errorOut_("food wrong value: ", 5, o1.getValue(), 2);
	if (o2.getValue() != 50)
		errorOut_("weapon wrong value: ", 50, o2.getValue(), 2);
	if (o3.getValue() != 10)
		errorOut_("armour wrong value: ", 10, o3.getValue(), 2);

	}
	passOut_();
}

// obj print
void GameTester::testb() {
	funcname_ = "GameTester::testb";
	{

	string res, ans1, ans2, ans3;

	Food f("apple", 5);
	Weapon w("gun", 50);
	Armour a("helmet", 10);
	ans1 = "apple, type: Food, value: 5";
	ans2 = "gun, type: Weapon, value: 50";
	ans3 = "helmet, type: Armour, value: 10";

	res = f.print();
	if (res != ans1)
		errorOut_("food wrong print ", ans1, res, 1);
	res = w.print();
	if (res != ans2)
		errorOut_("weapon wrong print ", ans2, res, 1);
	res = a.print();
	if (res != ans3)
		errorOut_("armour wrong print ", ans3, res, 1);

	// polymorphic
	Object &o1 = f, &o2 = w, &o3 = a;

	res = o1.print();
	if (res != ans1)
		errorOut_("food wrong print: ", ans1, res, 2);
	res = o2.print();
	if (res != ans2)
		errorOut_("weapon wrong print: ", ans2, res, 2);
	res = o3.print();
	if (res != ans3)
		errorOut_("armour wrong print: ", ans3, res, 2);

	}
	passOut_();
}

// obj op<<
void GameTester::testc() {
	funcname_ = "GameTester::testc";
	{

	Food f("banana", 6);
	Weapon w("sword", 30);
	Armour a("shield", 20);

	string res, ans1, ans2, ans3;
	ans1 = "banana, type: Food, value: 6";
	ans2 = "sword, type: Weapon, value: 30";
	ans3 = "shield, type: Armour, value: 20";

	stringstream s1,s2,s3;
	s1 << f;
	s2 << w;
	s3 << a;
	res = s1.str();
	if (res != ans1)
		errorOut_("food wrong <<: ", ans1, res, 1);
	res = s2.str();
	if (res != ans2)
		errorOut_("weapon wrong <<: ", ans2, res, 1);
	res = s3.str();
	if (res != ans3)
		errorOut_("armour wrong <<: ", ans3, res, 1);

	// polymorphic
	Object &o1 = f, &o2 = w, &o3 = a;
	stringstream s4,s5,s6;
	s4 << o1;
	s5 << o2;
	s6 << o3;
	res = s4.str();
	if (res != ans1)
		errorOut_("food wrong <<: ", ans1, res, 2);
	res = s5.str();
	if (res != ans2)
		errorOut_("weapon wrong <<: ", ans2, res, 2);
	res = s6.str();
	if (res != ans3)
		errorOut_("armour wrong <<: ", ans3, res, 2);

	}
	passOut_();
}

// Player ctor, initial getters
void GameTester::testd() {
	funcname_ = "GameTester::testd";
	{

	Fighter f("alice", 100, 10);
	Healer h("bob", 200, 42);

	if (f.getName() != "alice")
		errorOut_("fighter wrong name: ", "alice", f.getName(), 1);
	if (f.getHealth() != 100)
		errorOut_("fighter wrong initial health: ", 100, f.getHealth(), 1);
	if (f.getMaxHealth() != 100)
		errorOut_("fighter wrong max health: ", 100, f.getMaxHealth(), 1);
	if (f.getAttackingPower() != 10)
		errorOut_("fighter wrong attack power: ", 10, f.getAttackingPower(), 2);

	if (h.getName() != "bob")
		errorOut_("healer wrong name: ", "bob", h.getName(), 1);
	if (h.getHealth() != 200)
		errorOut_("healer wrong initial health: ", 200, h.getHealth(), 1);
	if (h.getMaxHealth() != 200)
		errorOut_("healer wrong max health: ", 200, h.getMaxHealth(), 1);
	if (h.getHealingPower() != 42)
		errorOut_("healer wrong healing power: ", 42, h.getHealingPower(), 2);

	// polymorphic
	Player &p1 = f, &p2 = h;
	if (p1.getName() != "alice")
		errorOut_("fighter wrong name: ", "alice", p1.getName(), 2);
	if (p1.getHealth() != 100)
		errorOut_("fighter wrong initial health: ", 100, p1.getHealth(), 2);
	if (p1.getMaxHealth() != 100)
		errorOut_("fighter wrong max health: ", 100, p1.getMaxHealth(), 2);
	if (p2.getName() != "bob")
		errorOut_("healer wrong name: ", "bob", p2.getName(), 2);
	if (p2.getHealth() != 200)
		errorOut_("healer wrong initial health: ", 200, p2.getHealth(), 2);
	if (p2.getMaxHealth() != 200)
		errorOut_("healer wrong max health: ", 200, p2.getMaxHealth(), 2);

	}
	passOut_();
}

// player initial print
void GameTester::teste() {
	funcname_ = "GameTester::teste";
	{

	Fighter f("alice", 50, 20);
	Healer h("bob", 60, 25);

	string res, ans_name, ans_type, ans_health, ans_weapon, ans_armour;

	// fighter
	res = f.print();
	ans_name = "alice";
	ans_type = "Fighter";
	ans_health = "Health: 50/50";
	ans_weapon = "Weapon in use: none";
	ans_armour = "Armour in use: none";
	if (res.find(ans_name) == std::string::npos)
		errorOut_("fighter name wrong/missing:\nexpected substring:\n" + ans_name + "\nyour print:\n" + res, 1);
	if (res.find(ans_type) == std::string::npos)
		errorOut_("fighter type wrong/missing:\nexpected substring:\n" + ans_type + "\nyour print:\n" + res, 1);
	if (res.find(ans_health) == std::string::npos)
		errorOut_("fighter health wrong/missing:\nexpected substring:\n" + ans_health + "\nyour print:\n" + res, 1);
	if (res.find(ans_weapon) == std::string::npos)
		errorOut_("fighter weapon in use wrong/missing:\nexpected substring:\n" + ans_weapon + "\nyour print:\n" + res, 1);
	if (res.find(ans_armour) == std::string::npos)
		errorOut_("fighter armour wrong/missing:\nexpected substring:\n" + ans_armour + "\nyour print:\n" + res, 1);

	// healer
	res = h.print();
	ans_name = "bob";
	ans_type = "Healer";
	ans_health = "Health: 60/60";
	ans_weapon = "Weapon in use";
	if (res.find(ans_name) == std::string::npos)
		errorOut_("healer name wrong/missing:\nexpected substring:\n" + ans_name + "\nyour print:\n" + res, 2);
	if (res.find(ans_type) == std::string::npos)
		errorOut_("healer type wrong/missing:\nexpected substring:\n" + ans_type + "\nyour print:\n" + res, 2);
	if (res.find(ans_health) == std::string::npos)
		errorOut_("healer health wrong/missing:\nexpected substring:\n" + ans_health + "\nyour print:\n" + res, 2);
	if (res.find(ans_weapon) != std::string::npos) // no weapon in use field
		errorOut_("healer weapon in use present\nyour print:\n" + res, 2);
	if (res.find(ans_armour) == std::string::npos)
		errorOut_("healer armour wrong/missing:\nexpected substring:\n" + ans_armour + "\nyour print:\n" + res, 2);

	}
	passOut_();
}

// player initial polymorphic print/op<<
void GameTester::testf() {
	funcname_ = "GameTester::testf";
	{

	Fighter f("alice", 50, 20);
	Healer h("bob", 60, 25);
	Player &p1 = f, &p2 = h;
	string res, ress, ans_name, ans_type, ans_health, ans_weapon, ans_armour;
	stringstream s1,s2;

	// fighter
	res = p1.print();
	s1 << p1;
	ress = s1.str();
	if (res != ress)
		errorOut_("fighter print/op<< different output", 1);
	ans_name = "alice";
	ans_type = "Fighter";
	ans_health = "Health: 50/50";
	ans_weapon = "Weapon in use: none";
	ans_armour = "Armour in use: none";
	if (res.find(ans_name) == std::string::npos)
		errorOut_("fighter name wrong/missing:\nexpected substring:\n" + ans_name + "\nyour print:\n" + res, 1);
	if (res.find(ans_type) == std::string::npos)
		errorOut_("fighter type wrong/missing:\nexpected substring:\n" + ans_type + "\nyour print:\n" + res, 1);
	if (res.find(ans_health) == std::string::npos)
		errorOut_("fighter health wrong/missing:\nexpected substring:\n" + ans_health + "\nyour print:\n" + res, 1);
	if (res.find(ans_weapon) == std::string::npos)
		errorOut_("fighter weapon in use wrong/missing:\nexpected substring:\n" + ans_weapon + "\nyour print:\n" + res, 1);
	if (res.find(ans_armour) == std::string::npos)
		errorOut_("fighter armour wrong/missing:\nexpected substring:\n" + ans_armour + "\nyour print:\n" + res, 1);

	// healer
	res = p2.print();
	s2 << p2;
	ress = s2.str();
	if (res != ress)
		errorOut_("healer print/op<< different output", 2);
	ans_name = "bob";
	ans_type = "Healer";
	ans_health = "Health: 60/60";
	ans_weapon = "Weapon in use";
	if (res.find(ans_name) == std::string::npos)
		errorOut_("healer name wrong/missing:\nexpected substring:\n" + ans_name + "\nyour print:\n" + res, 2);
	if (res.find(ans_type) == std::string::npos)
		errorOut_("healer type wrong/missing:\nexpected substring:\n" + ans_type + "\nyour print:\n" + res, 2);
	if (res.find(ans_health) == std::string::npos)
		errorOut_("healer health wrong/missing:\nexpected substring:\n" + ans_health + "\nyour print:\n" + res, 2);
	if (res.find(ans_weapon) != std::string::npos) // no weapon in use field
		errorOut_("healer weapon in use present\nyour print:\n" + res, 2);
	if (res.find(ans_armour) == std::string::npos)
		errorOut_("healer armour wrong/missing:\nexpected substring:\n" + ans_armour + "\nyour print:\n" + res, 2);

	}
	passOut_();
}

// pickup + inv (single object, all player-obj type combo)
void GameTester::testg() {
	funcname_ = "GameTester::testg";
	{

	Fighter pf1("alice",100,10), pf2("bob",200,20), pf3("carol",300,30);
	Healer ph1("dave",100,10), ph2("eve",200,20), ph3("fred",300,30);
	unique_ptr<Food> f1 = make_unique<Food>("apple",5);
	unique_ptr<Food> f2 = make_unique<Food>("banana",6);
	unique_ptr<Weapon> w1 = make_unique<Weapon>("sword",30);
	unique_ptr<Weapon> w2 = make_unique<Weapon>("gun",100);
	unique_ptr<Armour> a1 = make_unique<Armour>("helmet",20);
	unique_ptr<Armour> a2 = make_unique<Armour>("vest",30);
	string res, ans;

	// empty
	res = pf1.getInventory();
	if (res != ans)
		errorOut_("fighter wrong empty inv:", ans, res, 1);

	res = ph1.getInventory();
	if (res != ans)
		errorOut_("healer wrong empty inv:", ans, res, 1);

	// pickups
	pf1.pickup(std::move(f1));
	res = pf1.getInventory();
	ans = "apple, type: Food, value: 5";
	if (res != ans)
		errorOut_("fighter wrong food inv:", ans, res, 1);

	pf2.pickup(std::move(w1));
	res = pf2.getInventory();
	ans = "sword, type: Weapon, value: 30";
	if (res != ans)
		errorOut_("fighter wrong weapon inv:", ans, res, 1);

	pf3.pickup(std::move(a1));
	res = pf3.getInventory();
	ans = "helmet, type: Armour, value: 20";
	if (res != ans)
		errorOut_("fighter wrong armour inv:", ans, res, 2);

	ph1.pickup(std::move(f2));
	res = ph1.getInventory();
	ans = "banana, type: Food, value: 6";
	if (res != ans)
		errorOut_("healer wrong food inv:", ans, res, 2);

	ph2.pickup(std::move(w2));
	res = ph2.getInventory();
	ans = "gun, type: Weapon, value: 100";
	if (res != ans)
		errorOut_("healer wrong weapon inv:", ans, res, 2);

	ph3.pickup(std::move(a2));
	res = ph3.getInventory();
	ans = "vest, type: Armour, value: 30";
	if (res != ans)
		errorOut_("healer wrong armour inv:", ans, res, 2);

	}
	passOut_();
}

// polymorphic pickup + inv
void GameTester::testh() {
	funcname_ = "GameTester::testh";
	{

	Fighter pf1("alice",100,10), pf2("bob",200,20), pf3("carol",300,30);
	Healer ph1("dave",100,10), ph2("eve",200,20), ph3("fred",300,30);
	Player &p1 = pf1, &p2 = pf2, &p3 = pf3;
	Player &p4 = ph1, &p5 = ph2, &p6 = ph3;

	unique_ptr<Object> f1 = make_unique<Food>("apple",5);
	unique_ptr<Object> f2 = make_unique<Food>("banana",6);
	unique_ptr<Object> w1 = make_unique<Weapon>("sword",30);
	unique_ptr<Object> w2 = make_unique<Weapon>("gun",100);
	unique_ptr<Object> a1 = make_unique<Armour>("helmet",20);
	unique_ptr<Object> a2 = make_unique<Armour>("vest",30);
	string res, ans;

	// empty inv
	res = p1.getInventory();
	ans = "";
	if (res != ans)
		errorOut_("fighter wrong empty inv: ", ans, res, 1);
	res = p4.getInventory();
	if (res != ans)
		errorOut_("healer wrong empty inv: ", ans, res, 1);

	// pickups
	p1.pickup(std::move(f1));
	res = p1.getInventory();
	ans = "apple, type: Food, value: 5";
	if (res != ans)
		errorOut_("fighter wrong food inv:", ans, res, 1);

	p2.pickup(std::move(w1));
	res = p2.getInventory();
	ans = "sword, type: Weapon, value: 30";
	if (res != ans)
		errorOut_("fighter wrong weapon inv:", ans, res, 1);

	p3.pickup(std::move(a1));
	res = p3.getInventory();
	ans = "helmet, type: Armour, value: 20";
	if (res != ans)
		errorOut_("fighter wrong armour inv:", ans, res, 2);

	p4.pickup(std::move(f2));
	res = p4.getInventory();
	ans = "banana, type: Food, value: 6";
	if (res != ans)
		errorOut_("healer wrong food inv:", ans, res, 2);

	p5.pickup(std::move(w2));
	res = p5.getInventory();
	ans = "gun, type: Weapon, value: 100";
	if (res != ans)
		errorOut_("healer wrong weapon inv:", ans, res, 2);

	p6.pickup(std::move(a2));
	res = p6.getInventory();
	ans = "vest, type: Armour, value: 30";
	if (res != ans)
		errorOut_("healer wrong armour inv:", ans, res, 2);

	}
	passOut_();
}

// pickup multi items, inv correct order
void GameTester::testi() {
	funcname_ = "GameTester::testi";
	{

	Fighter f("alice",100,10);
	unique_ptr<Food> f1 = make_unique<Food>("apple",5);
	unique_ptr<Food> f2 = make_unique<Food>("banana",6);
	unique_ptr<Weapon> w1 = make_unique<Weapon>("sword",30);
	unique_ptr<Weapon> w2 = make_unique<Weapon>("gun",100);
	unique_ptr<Armour> a1 = make_unique<Armour>("helmet",20);
	unique_ptr<Armour> a2 = make_unique<Armour>("shield",30);
	string ans_f1 = "apple, type: Food, value: 5";
	string ans_f2 = "banana, type: Food, value: 6";
	string ans_w1 = "sword, type: Weapon, value: 30";
	string ans_w2 = "gun, type: Weapon, value: 100";
	string ans_a1 = "helmet, type: Armour, value: 20";
	string ans_a2 = "shield, type: Armour, value: 30";
	string res, ans;

	f.pickup(std::move(w1));
	res = f.getInventory();
	ans = ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after w1:", ans, res, 1);

	f.pickup(std::move(f2));
	res = f.getInventory();
	ans = ans_f2 + "\n" + ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after f2:", ans, res, 1);

	f.pickup(std::move(a2));
	res = f.getInventory();
	ans = ans_f2 + "\n" + ans_a2 + "\n" + ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after a2:", ans, res, 1);

	f.pickup(std::move(a1));
	res = f.getInventory();
	ans = ans_f2 + "\n" + ans_a1 + "\n" + ans_a2 + "\n" + ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after a1:", ans, res, 2);

	f.pickup(std::move(f1));
	res = f.getInventory();
	ans = ans_f1 + "\n" + ans_f2 + "\n" + ans_a1 + "\n" + ans_a2 + "\n" + ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after f1:", ans, res, 2);

	f.pickup(std::move(w2));
	res = f.getInventory();
	ans = ans_f1 + "\n" + ans_f2 + "\n" + ans_w2 + "\n" + ans_a1 + "\n" + ans_a2 + "\n" + ans_w1;
	if (res != ans)
		errorOut_("fighter wrong inv after w2:", ans, res, 2);

	}
	passOut_();
}

// basic attack
void GameTester::testj() {
	funcname_ = "GameTester::testj";
	{

	Fighter f1("alice", 100, 42);
	Fighter f2("bob", 85, 10);

	f1.attack(f2);
	if (f2.getHealth() != 43)
		errorOut_("f2 wrong health after 1st attack: ", 43, f2.getHealth(), 1);
	f1.attack(f2);
	if (f2.getHealth() != 1)
		errorOut_("f2 wrong health after 2nd attack: ", 1, f2.getHealth(), 1);
	f1.attack(f2);
	if (f2.getHealth() != 0) // not below zero
		errorOut_("f2 wrong health after 3rd attack: ", 0, f2.getHealth(), 2);

	if (f2.getMaxHealth() != 85)
		errorOut_("f2 wrong maxhealth after attacks: ", 85, f2.getMaxHealth(), 2);
	if (f1.getHealth() != 100)
		errorOut_("f1 wrong health after attacks: ", 100, f1.getHealth(), 2);
	if (f1.getMaxHealth() != 100)
		errorOut_("f1 wrong maxhealth after attacks: ", 100, f1.getMaxHealth(), 2);

	}
	passOut_();
}

// basic heal
void GameTester::testk() {
	funcname_ = "GameTester::testk";
	{

	Fighter f1("alice",100,25), f2("bob",99,1);
	Healer h("doctor",80,24);

	f1.attack(f2);
	f1.attack(f2);

	h.heal(f2);
	if (f2.getHealth() != 73)
		errorOut_("f2 wrong health after 1st heal: ", 73, f2.getHealth(), 1);
	h.heal(f2);
	if (f2.getHealth() != 97)
		errorOut_("f2 wrong health after 2nd heal: ", 97, f2.getHealth(), 1);
	h.heal(f2);
	if (f2.getHealth() != 99) // not above max health
		errorOut_("f2 wrong health after 3rd heal: ", 99, f2.getHealth(), 2);

	if (f2.getMaxHealth() != 99)
		errorOut_("f2 wrong maxHealth after heals: ", 90, f2.getMaxHealth(), 2);
	if (h.getHealth() != 80)
		errorOut_("h wrong health after heals: ", 80, h.getHealth(), 2);
	if (h.getMaxHealth() != 80)
		errorOut_("h wrong maxHealth after heals: ", 80, h.getMaxHealth(), 2);

	}
	passOut_();
}

// use food (health, print, inv)
void GameTester::testl() {
	funcname_ = "GameTester::testl";
	{

	Fighter f1("alice",100,10), f2("bob",100,10);
	f2.attack(f1);
	unique_ptr<Food> a = make_unique<Food>("apple",5);
	unique_ptr<Food> b = make_unique<Food>("banana",6);
	unique_ptr<Food> c = make_unique<Food>("chocolate",7);
	f1.pickup(std::move(b));
	f1.pickup(std::move(c));
	f1.pickup(std::move(a));

	string inv1 = "apple, type: Food, value: 5";
	string inv2 = "banana, type: Food, value: 6";
	string inv3 = "chocolate, type: Food, value: 7";
	string res, ans;

	f1.use("apple");

	if (f1.getHealth() != 95)
		errorOut_("wrong health after using apple", 95, f1.getHealth(), 1);

	res = f1.print();
	ans = "Health: 95/100";
	if (res.find(ans) == std::string::npos)
		errorOut_("wrong print after using apple:\nexpected substring:\n" + ans + "\nyour print:\n" + res, 2);

	res = f1.getInventory();
	ans = inv2 + "\n" + inv3;
	if (res != ans)
		errorOut_("wrong inv after using apple", ans, res, 2);

	f1.use("chocolate");

	if (f1.getHealth() != 100)
		errorOut_("wrong health after using chocolate", 100, f1.getHealth(), 1);

	res = f1.print();
	ans = "Health: 100/100";
	if (res.find(ans) == std::string::npos)
		errorOut_("wrong print after using chocolate:\nexpected substring:\n" + ans + "\nyour print:\n" + res, 2);

	res = f1.getInventory();
	ans = inv2;
	if (res != ans)
		errorOut_("wrong inv after using chocolate", ans, res, 2);

	f1.use("banana");

	if (f1.getHealth() != 100)
		errorOut_("wrong health after using banana: ", 100, f1.getHealth(), 1);

	res = f1.print();
	ans = "Health: 100/100";
	if (res.find(ans) == std::string::npos)
		errorOut_("wrong print after using banana:\nexpected substring:\n" + ans + "\nyour print:\n" + res, 2);

	res = f1.getInventory();
	ans = "";
	if (res != ans)
		errorOut_("wrong inv after using banana", ans, res, 2);

	}
	passOut_();
}

// use weapon (print, inv)
void GameTester::testm() {
	funcname_ = "GameTester::testm";
	{

	Fighter f("alice",100,10);
	unique_ptr<Weapon> w1 = make_unique<Weapon>("gun", 50);
	f.pickup(std::move(w1));
	f.use("gun");
	string res = f.print();
	string ans = "Weapon in use: gun";
	if (res.find(ans) == std::string::npos)
		errorOut_("weapon in use wrong", ans, res, 1);

	res = f.getInventory();
	ans = "gun, type: Weapon, value: 50";
	if (res != ans)
		errorOut_("weapon not in inventory after use", ans, res, 2);

	}
	passOut_();
}

// use armour (print, inv) (healer)
void GameTester::testn() {
	funcname_ = "GameTester::testn";
	{

	Healer h("bob",100,20);
	unique_ptr<Armour> a1 = make_unique<Armour>("helmet", 40);
	h.pickup(std::move(a1));
	h.use("helmet");
	string res = h.print();
	string ans = "Armour in use: helmet";
	if (res.find(ans) == std::string::npos)
		errorOut_("armour in use wrong", ans, res, 1);

	res = h.getInventory();
	ans = "helmet, type: Armour, value: 40";
	if (res != ans)
		errorOut_("armour not in inventory after use", ans, res, 2);

	}
	passOut_();
}

// use non-existent obj, check ret bool
void GameTester::testo() {
	funcname_ = "GameTester::testo";
	{

	Fighter f("alice",100,10);
	Healer h("bob",100,10);
	unique_ptr<Weapon> w = make_unique<Weapon>("gun",100);
	unique_ptr<Armour> a = make_unique<Armour>("helmet",10);
	bool b;

	f.pickup(std::move(w));
	b = f.use("gun");
	if (!b) errorOut_("returned false after using object", 1);

	h.pickup(std::move(a));
	b = h.use("shield");
	if (b) errorOut_("returned true after using non-existent object", 1);
	string res = h.print();
	string ans = "Armour in use: none";
	if (res.find(ans) == std::string::npos)
		errorOut_("Armour in use wrong", ans, res, 2);

	}
	passOut_();
}

// obj/player ctor exception
void GameTester::testp() {
	funcname_ = "GameTester::testp";
	{

	try {
		Food f("apple", -1);
		errorOut_("food no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {}

	try {
		Weapon w("gun", -2);
		errorOut_("weapon no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {}

	try {
		Armour a("helmet", 0);
		errorOut_("armour no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {}

	try {
		Fighter f("alice", -1, 10);
		errorOut_("maxHealth no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {}

	try {
		Fighter f("bob", 100, 0);
		errorOut_("attacking power no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {}

	try {
		Healer h("carol", 1, -2);
		errorOut_("healing power no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {}


	}
	passOut_();
}

// attack/heal dead player exception
void GameTester::testq() {
	funcname_ = "GameTester::testq";
	{

	Fighter f1("alice",100,100);
	Fighter f2("bob",1,1);
	Healer h("doctor",100,20);

	f1.attack(f2); // f2 dead
	try {
		f1.attack(f2);
		errorOut_("attack someone already dead no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("attack someone already dead wrong exception", 1);
	}
	catch(const std::logic_error& e) {
		string res = e.what();
		string ans = "Stop! Stop! bob is already dead.";
		if (res != ans)
			errorOut_("exception message incorrect: ", ans, res, 1);
	}

	try {
		h.heal(f2);
		errorOut_("heal someone already dead no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("heal someone already dead wrong exception", 2);
	}
	catch(const std::logic_error& e) {}
	if (f2.getHealth() > 0)
		errorOut_("dead player resurrected??", 2);

	}
	passOut_();
}

// dead player pickup/use/attack/heal exception
void GameTester::testr() {
	funcname_ = "GameTester::testr";
	{

	Fighter f1("alice",100,100), f2("bob",99,99);
	Healer h("doctor",1,1);
	unique_ptr<Food> f = make_unique<Food>("bread", 10);
	unique_ptr<Armour> a = make_unique<Armour>("helmet", 20);

	h.pickup(std::move(f));
	f1.attack(f2); // f2 dead
	f1.attack(h); // h dead

	try {
		f2.pickup(std::move(a));
		errorOut_("dead player pickup no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("dead player pickup wrong exception", 1);
	}
	catch(const std::logic_error& e) {}

	try {
		h.use("bread");
		errorOut_("dead player use no/wrong exception", 1);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("dead player use wrong exception", 1);
	}
	catch(const std::logic_error& e) {}

	try {
		f2.attack(f1);
		errorOut_("dead player attack no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("dead player attack wrong exception", 2);
	}
	catch(const std::logic_error& e) {}

	try {
		h.heal(f1);
		errorOut_("dead player heal no/wrong exception", 2);
	}
	catch(const std::invalid_argument& e) {
		errorOut_("dead player heal wrong exception", 2);
	}
	catch(const std::logic_error& e) {}

	}
	passOut_();
}

// hidden / unused

void GameTester::tests() {
	funcname_ = "GameTester::tests";
	{

	}
	passOut_();
}

void GameTester::testt() {
	funcname_ = "GameTester::testt";
	{

	}
	passOut_();
}

void GameTester::testu() {
	funcname_ = "GameTester::testu";
	{

	}
	passOut_();
}

void GameTester::testv() {
	funcname_ = "GameTester::testv";
	{

	}
	passOut_();
}

void GameTester::testw() {
	funcname_ = "GameTester::testw";
	{

	}

	passOut_();
}

void GameTester::testx() {
	funcname_ = "GameTester::testx";
	{

	}
	passOut_();
}

void GameTester::testy() {
	funcname_ = "GameTester::testy";
	{

	}
	passOut_();
}

void GameTester::testz() {
	funcname_ = "GameTester::testz";
	{

	}
	passOut_();

}

void GameTester::errorOut_(const string& errMsg, unsigned int errBit) {

	if (USE_COLOR) {
		cerr << FG_RED << funcname_ << ":" << " fail" << errBit << ": " << FG_RESET;
	}
	else {
		cerr << funcname_ << ":" << " fail" << errBit << ": ";
	}
	cerr << errMsg << endl;
	error_ |= (1<<errBit);
	cerr << std::flush;
}

/*
template<class T, class U>
void GameTester::errorOut_(const string& errMsg, T expRes, U errRes, unsigned int errBit) {

	cerr << funcname_ << ":" << " fail" << errBit << ": ";
	cerr << errMsg << endl;
	cerr << "Expected output:\n" << expRes << endl;
	cerr << "Your output:\n" << errRes << endl;
	error_ |= (1<<errBit);
	cerr << std::flush;
}
*/

void GameTester::errorOut_(const string& errMsg, string_view expRes, string_view errRes, unsigned int errBit) {

	if (USE_COLOR) {
		cerr << FG_RED << funcname_ << ":" << " fail" << errBit << ": " << FG_RESET;
		cerr << errMsg << endl;
		cerr << FG_YELLOW << "Expected output:\n" << FG_RESET << expRes << endl;
		cerr << FG_YELLOW << "Your output:\n" << FG_RESET << errRes << endl;
	}
	else {
		cerr << funcname_ << ":" << " fail" << errBit << ": ";
		cerr << errMsg << endl;
		cerr << "Expected output:\n" << expRes << endl;
		cerr << "Your output:\n" << errRes << endl;
	}
	error_ |= (1<<errBit);
	cerr << std::flush;
}

void GameTester::errorOut_(const string& errMsg, int expRes, int errRes, unsigned int errBit) {

	if (USE_COLOR) {
		cerr << FG_RED << funcname_ << ":" << " fail" << errBit << ": " << FG_RESET;
		cerr << errMsg << endl;
		cerr << FG_YELLOW << "Expected output:\n" << FG_RESET << expRes << endl;
		cerr << FG_YELLOW << "Your output:\n" << FG_RESET << errRes << endl;
	}
	else {
		cerr << funcname_ << ":" << " fail" << errBit << ": ";
		cerr << errMsg << endl;
		cerr << "Expected output:\n" << expRes << endl;
		cerr << "Your output:\n" << errRes << endl;
	}
	error_ |= (1<<errBit);
	cerr << std::flush;
}

void GameTester::passOut_() {

	if (!error_) {
		if (USE_COLOR)
			cerr << FG_GREEN << funcname_ << ":" << " pass" << FG_RESET << endl;
		else
			cerr << funcname_ << ":" << " pass" << endl;
	}
	cerr << std::flush;
}
