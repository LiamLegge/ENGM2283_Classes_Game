#include "classes.h"
#include "ll.h"

// Misc:
void textColor(int color) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, color);
}

int entity::themeColor = 15;

// entity functions:
entity::entity(string n, bool p) {
	name = n;
	maxHP = 10;
	HP = 10;
	DEF = 5;
	ATK = 5;
	SPD = 10;
	LVL = 1;
	isPlayer = p;
}
void entity::hit(entity& victim) {
	if (this->HP < 1) return;
	cout << endl;
	if (victim.HP < 1) {
		cout << victim.name << " is already dead!" << endl;
		victim.HP = 0;
		return;
	}

	cout << name << " Attacks!" << endl;
	// damage calculation
	int dmg;
	dmg = ATK + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
	dmg -= victim.getDEF()/2; // Damage reduction
	if (dmg < 1) dmg = 1;
	victim.HP -= dmg;

	// output
	cout << dmg << " damage to " << victim.name << endl;

	//check if entitiy dead
	if (victim.HP < 1) {
		textColor(4);
		cout << victim.name << " was slain by " << name << endl;
		textColor(themeColor);
	}
}
void entity::spoils(int d) {
	int amount = d * 5 + rand() % 11 + 5;
	HP += amount;
	if (HP >= maxHP) {
		HP = maxHP;
		cout << name << " fully recovered their "; textColor(12); cout << "HEALTH\n"; textColor(themeColor);
	} else {
		cout << name << " recovered " << amount; 
		textColor(12); 
		cout << " HEALTH\n"; 
		textColor(themeColor);
	}
	// EXP
	amount = 50 * d + rand() % 101 - 50;
	EXP += amount;
	cout << name << " gained " << amount << " EXP\n";
	while (EXP > 30*LVL*LVL + 69*LVL - 69) levelUp(); 
}
void entity::levelUp() {
	LVL++; //Will increase the base stats, and replenish current stats
	int a = 5 + rand() % 6;
	maxHP += a;
	HP += a;
	SPD += 3 + rand() % 4;
	DEF += 3 + rand() % 4;
	ATK += 3 + rand() % 4;

	cout << name << " reached Level " << LVL << "!" << endl;
	//this->display();
	//cout << " DEF:" << DEF << " ATK:" << ATK;
}

int entity::getHP() const {
	return HP;
}
int entity::getmaxHP() const {
	return maxHP;
}
int entity::getSPD() const {
	return SPD;
}
int entity::getDEF() const {
	return DEF;
}
string entity::getName() const {
	return name;
}

void entity::setHP(int hp) {
	HP = hp;
}
void entity::setSPD(int spd) {
	SPD = spd;
}

void entity::display() const {
	cout << name << "(" << SPD << ")" << ": ";
	textColor(12);
	cout << HP << "/" << maxHP;
	textColor(themeColor);
	return;
}
char entity::choice(entity*& t, const linkedList<turn>& ord) {
	char c = '`';
	cout << "\nWhat will " << name << " do? Hit [H] or Nothing [N]: ";
	cin >> c;
	c = tolower(c);
	if (c == 'h') selTar(t, ord);
	if (c != 'h') return 0;
	return c;
}
void entity::selTar(entity*& t, const linkedList<turn>& ord) {
	char C;
	int i, tC;
	cout << "Select Target: ";
	for (i = 0; ord.posExists(i); i++) {
		cout << ord.getPos(i).ent->getName() << " [" << i + 1 << "]"; // Print all entities
		if (!ord.posExists(i + 1)) break;
		cout << ", ";
	}
	i++;
	cout << ": ";
	cin >> C;
	tC = static_cast<int>(C) - 48;
	if (tC < 1 || tC > i) t = this; // Pick wrong, hit yourself lol
	else t = ord.getPos(tC - 1).ent; // Set target pointer
}
char entity::AI() {
	return 'h';
}
void entity::check() {
	textColor(4); cout << "ATTACK: " << ATK << endl;
	textColor(9); cout << "DEFENSE: " << DEF << endl;
	textColor(8); cout << "SPEED: " << SPD << endl;
	textColor(themeColor);
}

//techniques functions
techniques::techniques(string n, int v, int c) {
	name = n;
	value = v;
	cost = c;
}
void techniques::check() {
	cout << name << " POWER: " << value << endl;
	cout << name << " COST: " << cost << endl;
}

//mage functions
mage::mage(string n, int mp, int hp, int def, int atk, int spd, techniques fb, techniques b, techniques h) : fireball(fb), bolt(b), heal(h) {
	name = n;
	HP = hp;
	maxHP = hp;
	DEF = def;
	ATK = atk;
	SPD = spd;
	MP = mp;
	maxMP = mp;
}
char mage::choice(entity*& t, const linkedList<turn>& ord) {
	char c = '`';
	cout << "\nWhat will " << name << " do? Hit [H], Bolt"; 
	textColor(11); cout << "(" << bolt.cost << ")"; textColor(themeColor);
	cout << " [B], Fireball"; 
	textColor(11); cout << "(" << fireball.cost << ")"; textColor(themeColor);
	cout << " [F] or Rejuvenate";
	textColor(11); cout << "(" << heal.cost << ")"; textColor(themeColor);
	cout << " [R]: ";
	cin >> c;
	c = tolower(c);
	if (c == 'h' || c == 'b' || c == 'r') selTar(t, ord);
	if (c != 'h' && c != 'b' && c != 'f' && c != 'r') return 0;
	return c;
}
char mage::AI() {
	short chance = rand() % 10;
	if (chance < 2) return 'h'; // 20% hit
	else if (chance < 6) return 'b'; // 40% bolt
	else if (chance < 7) return 'f'; // 10% fireball
	return 'r'; // 30% heal
}
void mage::useFireball(linkedList<entity*>& targets) {
	if (this->HP < 1) return;
	cout << endl;
	if (MP < fireball.cost) {
		cout << name << " does not have enough magic points!" << endl;
		return;
	}
	cout << name << " casts a Fireball!" << endl;
	MP -= fireball.cost;
	for (int i = 0; targets.posExists(i); i++) {
		entity*& t = targets.getPos(i);
		if (t->getHP() < 1) {
			cout << t->getName() << " is already dead!" << endl;
			continue;
		}
		// damage calculation
		int dmg;
		dmg = ATK + fireball.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
		dmg -= t->getDEF() / 2; // Damage reduction
		if (dmg < 1) dmg = 1;
		int tarHP = t->getHP();
		t->setHP(tarHP -= dmg);

		// output
		cout << dmg << " damage to " << t->getName() << endl;

		//check if entitiy dead
		if (t->getHP() < 1) {
			textColor(4);
			cout << t->getName() << " was burned to a crisp by " << name << endl;
			textColor(themeColor);
		}
	}
}
void mage::useBolt(entity& target) {
	if (this->HP < 1) return;
	cout << endl;
	if (MP < bolt.cost) {
		cout << name << " does not have enough magic points!" << endl;
		return;
	}
	if (target.getHP() < 1) {
		cout << target.getName() << " is already dead!" << endl;
		target.setHP(0);
		return;
	}
	MP -= bolt.cost;
	// damage calculation
	int dmg;
	dmg = ATK + bolt.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
	dmg -= target.getDEF() / 2; // Damage reduction
	if (dmg < 1) dmg = 1;
	int tarHP = target.getHP();
	target.setHP(tarHP -= dmg);

	// output
	cout << name << " casts a magical bolt!" << endl;
	cout << dmg << " damage to " << target.getName() << endl;

	//check if entitiy dead
	if (target.getHP() < 1) {
		textColor(4);
		cout << target.getName() << " was zapped to death by " << name << endl;
		textColor(themeColor);
	}
	return;
}
void mage::useHeal(entity& target) {
	if (this->HP < 1) return;
	cout << endl;
	if (MP < heal.cost) {
		cout << name << " does not have enough magic points!" << endl;
		return;
	}
	int tarMAX = target.getmaxHP();
	if (target.getHP() >= tarMAX) {
		cout << target.getName() << " is already full ";  textColor(12); cout << "HEALTH\n"; textColor(themeColor);
		return;
	}
	MP -= heal.cost;
	// heal calculation
	int pow;
	pow = ATK + heal.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
	int tarHP = target.getHP();

	target.setHP(tarHP += pow);
	// output
	cout << name << " heals!" << endl;

	//check if entity full
	if (target.getHP() >= tarMAX) {
		cout << target.getName() << " fully recovered their "; textColor(12); cout << "HEALTH\n"; textColor(themeColor);
		target.setHP(tarMAX);
	}
	else {
		cout << target.getName() << " recovered " << pow;
		textColor(12);
		cout << " HEALTH\n";
		textColor(themeColor);
	}
}
void mage::spoils(int d) {
	int amount = d * 4 + rand() % 11;
	MP += amount;
	if (MP >= maxMP) {
		MP = maxMP;
		cout << name << " fully recovered their "; textColor(11); cout << "MAGIC POINTS\n"; textColor(themeColor);
	} else {
		cout << name << " recovered " << amount;
		textColor(11); 
		cout << " MAGIC POINTS\n"; 
		textColor(themeColor);
	}
	entity::spoils(d);
}
void mage::levelUp() {
	entity::levelUp();
	int a = 3 + rand() % 4;
	maxMP += a;
	MP += a;
}
void mage::display() const {
	entity::display();
	textColor(11);
	cout << " " << MP << "/" << maxMP;
	textColor(themeColor);
}
void mage::check() {
	cout << "LEVEL: " << LVL << endl;
	textColor(12); cout << "HEALTH" << ": " << HP << "/" << maxHP << endl;
	textColor(11); cout << "MAGIC POINTS" << ": " << MP << "/" << maxMP << endl;
	entity::check();
	//fireball.check();
	//bolt.check();
	//heal.check();
}


//archer functions 
archer::archer(string n, int am, int hp, int def, int atk, int spd, techniques sht, techniques psn, techniques vol) : shoot(sht), poison(psn), volley(vol) {
	name = n;
	HP = hp;
	maxHP = hp;
	DEF = def;
	ATK = atk;
	SPD = spd;
	AMMO = am;
	maxAMMO = am;
}
char archer::choice(entity*& t, const linkedList<turn>& ord) {
	char c = '`';
	cout << "\nWhat will " << name << " do? Hit [H], Arrow";
	textColor(14); cout << "(" << shoot.cost << ")"; textColor(themeColor);
	cout << " [A], Practice";
	textColor(14); cout << "(" << poison.cost << ")"; textColor(themeColor);
	cout << " [P] or Volley";
	textColor(14); cout << "(" << volley.cost << ")"; textColor(themeColor);
	cout << " [V]: ";
	cin >> c;
	c = tolower(c);
	if (c == 'h' || c == 'a') selTar(t, ord);
	if (c != 'h' && c != 'a' && c != 'p' && c != 'v') return 0;
	return c;
}
char archer::AI() {
	short chance = rand() % 10;
	if (chance < 5 && AMMO>0) return 'a'; // 50% shoot when has ammo
	else if (chance < 7 && AMMO>0) return 'p'; // 20% buff when has ammo
	else if (chance < 8 && AMMO>0) return 'v'; // 10% volley
	return 'h'; // 20% hit when ammo (guaranteed when empty)
	
}
void archer::useArrow(entity& target) {
	if (this->HP < 1) return;
	cout << endl;
	if (AMMO < shoot.cost) {
		cout << name << " does not have any arrows left!" << endl;
		return;
	}
	if (target.getHP() < 1) {
		cout << target.getName() << " is already dead!" << endl;
		target.setHP(0);
		return;
	}
	AMMO--;
	// damage calculation
	int dmg;
	dmg = ATK + shoot.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
	dmg -= target.getDEF() / 2; // Damage reduction
	if (dmg < 1) dmg = 1;
	int tarHP = target.getHP();
	
	// output
	cout << name << " shoots!" << endl;
	if (rand()%10 < 9) { // 1 in 10 chance for a crit (3x damage)
		cout << dmg << " damage to " << target.getName() << endl;
		target.setHP(tarHP -= dmg);
	}
	else {
		cout << "Bullseye! " << 3*dmg << " damage to " << target.getName() << endl;
		target.setHP(tarHP -= 3*dmg);
	}

	//check if entitiy dead
	if (target.getHP() < 1) {
		textColor(4);
		cout << target.getName() << " was shot down by " << name << endl;
		textColor(themeColor);
	}
}
void archer::usePoison() {
	if (this->HP < 1) return;
	cout << endl;
	if (AMMO < poison.cost) {
		cout << name << " does not have any arrows left!\n";
		return;
	}	
	else {
		ATK = ATK += poison.value; //Increase base attack by X points, maybe work on changing it to a only time status
		cout << name << " hones their skills" << endl;
		cout << name << " increased attack by " << poison.value << "!" << endl;
	}
	AMMO--;
}
void archer::useVolley(linkedList<entity*>& targets) {
	if (this->HP < 1) return;
	cout << endl;
	if (AMMO < volley.cost) {
		cout << name << " does not have enough ammo!" << endl;
		return;
	}
	cout << name << " fires a Volley!" << endl;
	AMMO -= volley.cost;
	for (int i = 0; targets.posExists(i); i++) {
		entity*& t = targets.getPos(i);
		if (t->getHP() < 1) {
			cout << t->getName() << " is already dead!" << endl;
			return;
		}
		// damage calculation
		int dmg;
		dmg = ATK + volley.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
		dmg -= t->getDEF() / 2; // Damage reduction
		if (dmg < 1) dmg = 1;
		int tarHP = t->getHP();
		t->setHP(tarHP -= dmg);

		// output
		cout << dmg << " damage to " << t->getName() << endl;

		//check if entitiy dead
		if (t->getHP() < 1) {
			textColor(4);
			cout << t->getName() << " was shot down by " << name << endl;
			textColor(themeColor);
		}
	}
}
void archer::spoils(int d) {
	AMMO += d/3 + 1;
	if (AMMO >= maxAMMO) {
		AMMO = maxAMMO;
		cout << name << " fully recovered their "; textColor(14); cout << "AMMO\n"; textColor(themeColor);
	} else {
		cout << name << " recovered " << d/3 + 1; 
		textColor(14); 
		cout << " AMMO\n"; 
		textColor(themeColor);
	}
	entity::spoils(d);
}
void archer::levelUp() {
	entity::levelUp();
	// if (rand() % 3 < 2) return; // 1/3 chance to gain 1 ammo capacity
	maxAMMO++;
	AMMO++;
}
void archer::display() const {
	entity::display();
	textColor(14);
	cout << " " << AMMO << "/" << maxAMMO;
	textColor(themeColor);
}
void archer::check() {
	cout << "LEVEL: " << LVL << endl;
	textColor(12); cout << "HEALTH" << ": "  << HP << "/" << maxHP << endl;
	textColor(14); cout << "AMMO" << ": " << AMMO << "/" << maxAMMO << endl;
	entity::check();
	//shoot.check();
	//poison.check();
}


//fighter functions
fighter::fighter(string n, int sta, int hp, int def, int atk, int spd, techniques s, techniques b) : block(b), strike(s) {
	name = n;
	HP = hp;
	maxHP = hp;
	DEF = def;
	ATK = atk;
	SPD = spd;
	STA = sta;
	maxSTA = sta;
}
char fighter::choice(entity*& t, const linkedList<turn>& ord) {
	string temp;
	char c = '`';
	cout << "\nWhat will " << name << " do? Hit [H], Wallop";
	textColor(10); cout << "(" << strike.cost << ")"; textColor(themeColor);
	cout << " [W], Defend";
	textColor(10); cout << "(" << block.cost << ")"; textColor(themeColor);
	cout << " [D] or Check [C]: ";
	cin >> c;
	c = tolower(c);
	if (c == 'h' || c == 'w' || c == 'c') selTar(t, ord);
	if (c != 'h' && c != 'w' && c != 'd' && c != 'c') return 0;
	return c;
}
char fighter::AI() {
	short chance = rand() % 10;
	if (chance < 5) return 'h'; // 50% hit
	else if (chance < 8) return 'w'; // 30% wallop
	return 'd'; // 20% defend
}
void fighter::useBlock() {
	if (this->HP < 1) return;
	cout << endl;
	if (STA < block.cost) {
		cout << name << " does not have enough stamina!\n";
		return;
	}
	STA -= block.cost;
	DEF = DEF += block.value; //Increase base defence by 5 points, maybe work on changing it to a only time status
	cout << name << " takes a defensive stance" << endl;
	cout << name << " increased defense by " << block.value << "!" << endl;
}
void fighter::useStrike(entity& target) {
	if (this->HP < 1) return;
	cout << endl;
	if (STA < strike.cost) {
		cout << name << " does not have enough stamina!\n";
		return;
	}
	if (target.getHP() < 1) {
		cout << target.getName() << " is already dead!" << endl;
		return;
	}
	STA -= strike.cost;
	// damage calculation
	int dmg;
	dmg = ATK + ATK/2 + strike.value + rand() % (ATK / 2) - ATK / 4; // damage is roughly equal to base attack +- 25%
	dmg -= target.getDEF() / 2; // Damage reduction
	if (dmg < 1) dmg = 1;
	int tarHP = target.getHP();
	target.setHP(tarHP -= dmg);

	// output
	cout << name << " wallops!" << endl;
	cout << dmg << " damage to " << target.getName() << endl;

	//check if entitiy dead
	if (target.getHP() < 1) {
		textColor(4);
		cout << target.getName() << " was maimed by " << name << endl;
		textColor(themeColor);
	}
	return;
}
void fighter::spoils(int d) {
	int amount = d*4 + rand()%11;
	STA += amount;
	if (STA >= maxSTA) {
		STA = maxSTA;
		cout << name << " fully recovered their "; 
		textColor(10); 
		cout << "STAMINA\n"; 
		textColor(themeColor);
	} else {
		cout << name << " recovered " << amount;
		textColor(10);
		cout << " STAMINA\n";
		textColor(themeColor);
	}
	entity::spoils(d);
}
void fighter::levelUp() {
	entity::levelUp();
	int a = 3 + rand() % 4;
	maxSTA += a;
	STA += a;
}
void fighter::display() const {
	entity::display();
	textColor(10);
	cout << " " << STA << "/" << maxSTA;
	textColor(themeColor);
}
void fighter::check() {
	cout << "LEVEL: " << LVL << endl;
	textColor(12); cout << "HEALTH" << ": " << HP << "/" << maxHP << endl;
	textColor(10); cout << "STAMINA" << ": "<< STA << "/" << maxSTA << endl;
	entity::check();
	//block.check();
	//strike.check();
}
