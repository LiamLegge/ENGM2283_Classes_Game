#ifndef CLASSES_H
#define CLASSES_H

#include "ll.h"
#include <vector>
#include <cstdlib>
#include <windows.h>
#include <cctype>

using namespace std;

class entity;

struct turn {
public:
	entity* ent; // entity
	entity* tar; // target if needed
	char act; // char for what action this entity will take on it's turn
	turn(entity* e=0) : ent(e), tar(e) {
		act = 'a';
	}
};

class entity {
protected:
	string name; // name of entity
	int HP; // current health
	int maxHP; // max health
	int DEF; // damage reduction
	int ATK; // base value for attack damage
	int SPD; // determines turn order
	u_int LVL; // level of entity
	u_int EXP = 0; // experience points
public:
	bool isPlayer; //Check if enemy
	entity(string n = "Name", bool isPlayer = false);
	void hit(entity& victim); // deal damage to another entity

	void selTar(entity*& t, const linkedList<turn>& ord);

	//Getters
	int getHP() const;
	int getmaxHP() const;
	int getSPD() const;
	int getDEF() const;
	string getName() const;

	//Setters
	void setHP(int hp);
	void setSPD(int spd);

	// Friend definition
	friend class linkedList<entity*>; // hooray

	// Virtual methods
	virtual void display() const;
	virtual char choice(entity*& t, const linkedList<turn>& ord); // Handle player choice
	virtual char AI(); // Generate enemy action
	virtual void spoils(int d);
	virtual void levelUp(); //level up amount
	virtual void check();

	// Color variable
	static int themeColor; // white by default
};

class techniques {
public:
	techniques(string n = "Basic", int v = 1, int c = 1);
	void check();
	string name;
	int value, cost;

};

class mage : public entity {
private:
	int MP;
	int maxMP;
	techniques fireball;
	techniques bolt;
	techniques heal;
public:
	mage(string n = "Name", int mp = 40, int hp = 100, int def = 15, int atk = 40, int spd = 5, techniques f = techniques("Fireball", 10, 20), techniques b = techniques("Bolt", 25, 8), techniques h = techniques("Heal", 20, 10));
	char choice(entity*& t, const linkedList<turn>& ord);
	char AI();
	void check();

	//techniques
	void useFireball(linkedList<entity*>& targets);
	void useBolt(entity& target);
	void useHeal(entity& target);

	//level up
	void spoils(int d);
	void levelUp() override;

	//display method
	void display() const;

};

class archer : public entity {
private:
	int AMMO;
	int maxAMMO;
	techniques shoot;
	techniques poison;
	techniques volley;
public:
	archer(string n = "Name", int am = 4, int hp = 100, int def = 15, int atk = 40, int spd = 5, techniques sht = techniques("Shoot", 20, 1), techniques psn = techniques("Poison", 5, 1), techniques vol = techniques("Volley", 10, 3));
	char choice(entity*& t, const linkedList<turn>& ord);
	char AI();
	void check();

	//techniques
	void useArrow(entity& target);
	void usePoison();
	void useVolley(linkedList<entity*>& targets);

	//level up
	void spoils(int d);
	void levelUp() override;

	//display method
	void display() const;
};

class fighter : public entity {
private:
	int STA;
	int maxSTA;
	techniques block;
	techniques strike;
public:
	fighter(string n = "Name", int sta = 100, int hp = 100, int def = 15, int atk = 40, int spd = 5, techniques s = techniques("Strike", 30, 15), techniques b = techniques("Block", 5, 6));
	char choice(entity*& t, const linkedList<turn>& ord);
	char AI();
	void check();

	//techniques
	void useBlock();
	void useStrike(entity& target);

	//level up
	void spoils(int d);
	void levelUp() override;

	//display method
	void display() const;
};

#endif