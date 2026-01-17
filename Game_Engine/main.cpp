/*
TO DO:
- Balance changes?

IDEAS (Not for ENGM2283, JFF):
- Item system (global inventory)
- Status effects
- Learn new tech at certain levels
- Bossfight
*/

#include "classes.h"
#include <string>

// Game Functions
void playerTurn(int nParty);
void enemyTurn(int nP, int nE);
bool battle(); // handles battle logic. returns "true" if victory, "false" if defeat
void gameOver();
void generateParty();
void generateEnemy(); // generates the list of enemies
int scaleNum(int base); // Scales a number based on current difficulty
int scaleNumSpecial(int base); // scales HP specifically based on current difficulty
int scaleammo(void);
void handleAction();
void spoils();
string genName(char t);

//Menu Functions
void menu();
void diff(bool& inDiff);
void settings(bool& inSettings);
void graphics(bool& inGraphics);
void credits();
void tutorial();
void setTextColor(int color);

// Global Variables
int difficulty = 1; // Variable that will increase throughout game making enemies tougher
char color; //Colour of the text

linkedList<entity*> party; // List of party members
linkedList<entity*> ghouls; // List of enemy entities

linkedList<turn> order; // List for handling turn order

//Main Function
int main() {

	//Initialize Colour of text
	entity::themeColor = 15;

	srand(time(0)); // Set seed for RNG

	//Game Menu
	menu();

	// Initialize party
	generateParty();

	// Main logic loop
	while (1) {
		int i = 0;
		generateEnemy(); // generate enemies based on current difficulty
		if (ghouls.posExists(1))cout << endl << ghouls.getPos(0)->getName() << " and associates approach!" << endl;
		else if (!ghouls.Empty()) cout << endl << ghouls.getPos(0)->getName() << " approaches!" << endl;
		if (!battle()) gameOver(); // Game Over if defeated
		cout << "\nEnemies defeated!\n\n";
		// Reward party for victory
		spoils();
		cout << "Party Members Remaining: " << party.count() << endl << endl;
		cout << "Press enter to continue";
		getchar();
		difficulty++; // Increase difficulty
		
	}
}

//Game Functions
void playerTurn(int nParty) {
	for (int i = 0; i < nParty; i++) order.getPos(i).act = order.getPos(i).ent->choice(order.getPos(i).tar, order); // 1 line for loop bay-beeee!
}
void enemyTurn(int nP, int nE) {
	for (int i = nP; i < nP + nE; i++) {
		order.getPos(i).tar = party.getPos(rand() % nP); // set random targets
		order.getPos(i).act = order.getPos(i).ent->AI(); // Generate action
		if (order.getPos(i).act == 'r') order.getPos(i).tar = ghouls.getPos(rand() % nE); // If healing, change target to an enemy
	}
}
bool battle() {
	while (1) {
		int i = 0, j = 0; // These represent the number of entities on each team
		order.purge(); // clear order list
		for (int k = 0; party.posExists(k); k++) if (party.getPos(k)->getHP() < 1) { 
			party.deletePos(k);
			k = -1; // Recheck after removal
		} // remove dead entities
		for (int k = 0; ghouls.posExists(k); k++) if (ghouls.getPos(k)->getHP() < 1) {
			ghouls.deletePos(k);
			k = -1; // Recheck after removal
		}// remove dead entities
		for (i = 0; party.posExists(i); i++) order.insertEnd(turn(party.getPos(i))); // add party to turn
		for (j = 0; ghouls.posExists(j); j++) order.insertEnd(turn(ghouls.getPos(j))); // add enemies to turn
		if (party.Empty()) return false;
		if (ghouls.Empty()) return true;
		//if (i == 0) return false; // Check if all party member(s) is dead. If all, return false.
		//if (j == 0) return true; // Check if all enemy is dead. return true.
		cout << endl << "Party:" << endl;
		party.displayEntity<entity*>(cout);// Print everyone's status (HP MP etc.)
		cout << endl << endl << "Enemy:" << endl;
		ghouls.displayEntity<entity*>(cout);
		cout << endl;
		playerTurn(i);// Handle player choice
		enemyTurn(i, j);// Generate enemy actions
		order.sort(); //Sort order based on Speed
		cout << endl;
		handleAction();// Handle all actions
		cout << "\nPress enter to continue\n";
		getchar(); getchar();
		//cout << order.count();
		//order.getPos(4).ent->display();
		//cout << endl << ghouls.getPos(0) << endl << order.getPos(0).tar; // debug
	}
}
void gameOver() {
	//TO-DO continue to make a new game if a character is slain
	cout << "\n\nGAME OVER\n\nAll party members were defeated" << endl << endl;
	cout << "Thank you for playing!" << endl;
	party.purge();
	ghouls.purge();
	order.purge();
	exit(0);
}
void generateParty() {
	char type;
	string name;
	int size = 4;
	cout << endl;
	for (int j = 0; j < size; j++) {
		cout << "Enter character " << j + 1 << " name: ";
		cin.ignore();
		getline(cin, name);
		cout << "Class ( Fighter[F], Archer[A], Mage[M] ): ";
		cin >> type;

		if (type == 'M' || type == 'm') {
			party.insertEnd(new mage(name, rand() % 21 + 30, rand() % 31 + 70, rand() % 11 + 15, rand() % 11 + 15, rand() % 11 + 5)); //These numbers need to be adjusted
		}
		else if (type == 'A' || type == 'a') {
			party.insertEnd(new archer(name, rand() % 5 + 2, rand() % 26 + 90, rand() % 11 + 10, rand() % 11 + 15, rand() % 11 + 20)); //These numbers need to be adjusted
		}
		else {
			//Default character to fighters
			party.insertEnd(new fighter(name, rand() % 21 + 30, rand() % 31 + 100, rand() % 16 + 20, rand() % 16 + 20, rand() % 11 + 10)); //These numbers need to be adjusted
		}
		party.getPos(j)->isPlayer = true;
	}
}
void generateEnemy() {
	int num = difficulty / 3 + 1;
	if (num > 5) num = 5; // cap enemies at 5
	for (int i = 0; i < num; i++) {

		if (rand() % 3 == 0) { // Fighter
			ghouls.insertEnd(new fighter(genName('f'), scaleNum(40), scaleNumSpecial(115), scaleNum(28), scaleNum(28), scaleNum(15)));
		}
		else if (rand() % 3 == 1) { // Archer
			ghouls.insertEnd(new archer(genName('a'), scaleammo(), scaleNumSpecial(100), scaleNum(15), scaleNum(20), scaleNum(25)));
		}
		else { // Mage
			ghouls.insertEnd(new mage(genName('m'), scaleNum(40), scaleNumSpecial(85), scaleNum(20), scaleNum(20), scaleNum(10)));
		}
		ghouls.getPos(i)->isPlayer = false;
	}
}
int scaleNum(int base) {
	return base + (3 * (difficulty - 1)) + rand() % 6; //using this for ATK, DEF, and SPD for John Evil
}
int scaleNumSpecial(int base) {
	return base + (10 * difficulty) + rand() % 11; //using this for HP because it should scale differently than ATK DEF and Sped
}
int scaleammo(void) {
	return difficulty / 3 + rand() % 4 + 1;
}
void handleAction() {
	for (int i = 0; order.posExists(i); i++) {
		turn t = order.getPos(i);
		switch (t.act) {
		case 'h': // Hit
			t.ent->hit(*t.tar);
			break;
		case 'b': // Bolt
			dynamic_cast<mage*>(t.ent)->useBolt(*t.tar);
			break;
		case 'f': // Fireball
			if (t.ent->isPlayer) dynamic_cast<mage*>(t.ent)->useFireball(ghouls);
			else dynamic_cast<mage*>(t.ent)->useFireball(party);
			break;
		case 'r': // Rejuv
			dynamic_cast<mage*>(t.ent)->useHeal(*t.tar);
			break;
		case 'a': // Arrow 
			dynamic_cast<archer*>(t.ent)->useArrow(*t.tar);
			break;
		case 'p': // Poison
			dynamic_cast<archer*>(t.ent)->usePoison();
			break;
		case 'v':
			if (t.ent->isPlayer) dynamic_cast<archer*>(t.ent)->useVolley(ghouls);
			else dynamic_cast<archer*>(t.ent)->useVolley(party);
			break;
		case 'w': // Wallop
			dynamic_cast<fighter*>(t.ent)->useStrike(*t.tar);
			break;
		case 'd': // Defend
			dynamic_cast<fighter*>(t.ent)->useBlock();
			break;
		case 'c': // Check
			cout << endl << t.ent->getName() << " focuses on " << t.tar->getName() << endl;
			cout << t.tar->getName() << " has the following stats:" << endl;
			t.tar->check();
			break;
		default:
			if (t.ent->getHP() > 0) cout << endl << t.ent->getName() << " is procrastinating harder than the developers" << endl;
			break;
		}
	}
}
void spoils() {
	for (int i = 0; party.posExists(i); i++) {
		party.getPos(i)->spoils(difficulty);
		cout << endl;
	}
}
string genName(char t) {
	u_char c = rand()%11;
	string names[] = {
		"Ryu", // Fighter names vvv
		"Popeye",
		"Muhammad Ali",
		"THE ROCK",
		"The Undertaker",
		"Tommy Donnelly",
		"Evil Michael Doyle",
		"Rabid Dog",
		"Doomguy",
		"Saitama",
		"Hercules", // -----------------
		"Legolas", // Archer names vvv
		"XxBowMasterxX",
		"Apollo",
		"Artemis",
		"Cupid",
		"Evil Liam Legge",
		"Arjuna",
		"Robin Hood",
		"Hawkeye",
		"Shooty McBangBang",
		"Conner", // -----------------
		"Gandalf", // Mage names vvv
		"John Evil",
		"4-D Lifeform",
		"Angry Engineer",
		"Physics Ignorer",
		"Evil Andrew Franklin",
		"Pyromaniac",
		"Doktor",
		"Ness",
		"LowTierGod",
		"Slowpoke"  // -----------------
	};
	switch (t) {
	case 'f':
		return names[c];
	case 'a':
		return names[c + 11];
	case 'm':
		return names[c + 22];
	default:
		return "Lorne";
	}
}

//Menu Functions
void menu() {
	while (1) {
		//Main menu
		cout << endl << "========================================" << endl;
		cout << "                MAIN MENU               " << endl;
		cout << "========================================" << endl;
		cout << "1. Start Game" << endl;
		cout << "2. Settings" << endl;
		cout << "3. Tutorial" << endl;
		cout << "4. Credits" << endl;
		cout << "5. Exit" << endl;
		cout << "========================================" << endl;
		cout << "Enter your choice: ";

		char choice;

		cin >> choice;

		switch (choice) {
		case '1': {
			return;
		}
		case '2': {
			//Setting, Two choices
			bool inSettings = true;
			while (inSettings) {
				settings(inSettings);
			}
			break;
		}
		case '3':
			tutorial();
			break;
		case '4': {
			credits();
			break;
		}
		case '5': {
			cout << endl << "Thank you for playing" << endl;
			exit(0);
		}
		default: {
			cout << "Invalid Option" << endl;
			break;
		}
		}
	}
}
void settings(bool& inSettings) {

	cout << endl << "Settings: " << endl;
	cout << "1. Difficulty" << endl;
	cout << "2. Graphics" << endl;
	cout << "3. Return" << endl;
	cout << "=============" << endl;
	cout << "enter your choice: ";

	char choice2;

	cin >> choice2;

	switch (choice2) {
	case '1': {
		bool inDiff = true;
		while (inDiff) {
			diff(inDiff);
		}
		break;
	}
	case '2': {
		//Choices
		bool inGraphics = true;
		while (inGraphics) {
			graphics(inGraphics);
		}
		break;
	}
	case '3': {
		inSettings = false;
		break;
	}
	default: {
		cout << "Invalid Option" << endl;
	}
	}
}
void graphics(bool& inGraphics) {
	cout << endl << "1. Colours" << endl << "2. Brightness" << endl << "3. Return" << endl;
	cout << "=============" << endl;
	cout << "enter your choice: ";

	char choice4;

	cin >> choice4;
	if (choice4 == '1') {
		while (1) {
			//Colours choices
			char choice5;

			cout << endl << "1. White" << endl << "2. Green" << endl << "3. Blue" << endl << "4. Yellow" << endl;
			cout << "=============" << endl;
			cout << "enter your choice: ";

			cin >> choice5;

			if (choice5 == '1') {
				//White
				entity::themeColor = 15;
				setTextColor(15);
				break;
			}
			else if (choice5 == '2') {
				//Green
				entity::themeColor = 2;
				setTextColor(2);
				break;
			}
			else if (choice5 == '3') {
				//Blue
				entity::themeColor = 1;
				setTextColor(1);
				break;
			}
			else if (choice5 == '4') {
				// Yellow
				entity::themeColor = 6;
				setTextColor(6);
				break;
			}
			else {
				cout << "Invalid Option" << endl;
			}
		}
	}
	else if (choice4 == '2') {
		//Brightness choices
		while (1) {
			char choice6;

			cout << endl << "1. Bright" << endl << "2. Dim" << endl;
			cout << "=============" << endl;
			cout << "enter your choice: ";

			cin >> choice6;

			if (choice6 == '1') {
				if (entity::themeColor == 8) {
					//Bright White
					entity::themeColor = 15;
					setTextColor(15);
				}
				else if (entity::themeColor == 2) {
					//Bright Green 
					entity::themeColor = 10;
					setTextColor(10);
				}
				else if (entity::themeColor == 1) {
					//Bright Blue 
					entity::themeColor = 11;
					setTextColor(11);
				}
				else if (entity::themeColor == 6) {
					//Bright Yellow
					entity::themeColor = 14;
					setTextColor(14);
				}
				break;
			}
			else if (choice6 == '2') {
				if (entity::themeColor == 15) {
					//Grey
					entity::themeColor = 8;
					setTextColor(8);
				}
				else if (entity::themeColor == 10) {
					//Green
					entity::themeColor = 2;
					setTextColor(2);
				}
				else if (entity::themeColor == 11) {
					//Aqua
					entity::themeColor = 1;
					setTextColor(1);
				}
				else if (entity::themeColor == 14) {
					//Yellow
					entity::themeColor = 6;
					setTextColor(6);
				}
				break;
			}
			else {
				cout << "Invalid Option" << endl;
			}
		}
	}
	else if (choice4 == '3') {
		inGraphics = false;
		return;
		//return option
	}
	else {
		cout << "Invalid Option" << endl;
	}
}
void diff(bool& inDiff) {
	//Difficulty choice

	cout << endl << "Difficulty Setting: " << endl;
	cout << "1. Easy" << endl;
	cout << "2. Medium" << endl;
	cout << "3. Hard" << endl;
	cout << "===============================================" << endl;
	cout << "enter your choice: ";

	char choice3;

	cin >> choice3;
	if (choice3 == '1') {
		difficulty = 1;
		inDiff = false;
		return;
	}
	else if (choice3 == '2') {
		difficulty = 2;
		inDiff = false;
		return;
	}
	else if (choice3 == '3') {
		difficulty = 3;
		inDiff = false;
		return;
	}
	else {
		cout << "Invalid" << endl;
		//Repeat if no proper choice
	}
}
void credits() {
	cout << endl << "     Thank you for playing our game!      " << endl << endl;
	cout << "     Lead Programmer: Michael Doyle       " << endl;
	cout << "     Game Balancing : Andrew Franklin     " << endl;
	cout << "     Lead Designer  : Liam Legge          " << endl << endl;
	cout << "     This game is not copyright protected " << endl;
	cout << "     but be nice and don't copy it        " << endl << endl;

	cout << "\n\nPress enter to continue";
	getchar(); getchar();
}
void tutorial() {
	cout << "\nWelcome to the game!\n\nThis is an RPG roguelike - You will find yourself and your party battling procedurally generated enemies" << endl;
	cout << "until all party members are out of "; setTextColor(12); cout << "HEALTH"; setTextColor(entity::themeColor); cout << endl << endl;
	cout << "Input is all handled through on-screen prompts and keystrokes." << endl;
	cout << "There are 3 classes that party members and enemies can take on - ";
	setTextColor(10); cout << "Fighter";
	setTextColor(entity::themeColor); cout << ", ";
	setTextColor(14); cout << "Archer";
	setTextColor(entity::themeColor); cout << ", and ";
	setTextColor(11); cout << "Mage";
	setTextColor(entity::themeColor); cout << ".\nThese classes each have their own capabilities." << endl;
	setTextColor(10); cout << "Fighters";
	setTextColor(entity::themeColor); cout << " have ";
	setTextColor(10); cout << "STAMINA";
	setTextColor(entity::themeColor); cout << ", and can use it for powerful physical attacks." << endl;
	setTextColor(14); cout << "Archers";
	setTextColor(entity::themeColor); cout << " have ";
	setTextColor(14); cout << "AMMO";
	setTextColor(entity::themeColor); cout << ", and can use it for lethal ranged attacks." << endl;
	setTextColor(11); cout << "Mages";
	setTextColor(entity::themeColor); cout << " have ";
	setTextColor(11); cout << "MAGIC POINTS";
	setTextColor(entity::themeColor); cout << ", and can expend them for tactical spells." << endl;
	cout << "All classes have a (SPEED) stat. This determines the order each character will attack in during a round." << endl;
	cout << "If you successfully eliminate all enemies, all party members are awarded EXP, which can induce a LEVEL-UP." << endl;
	cout << "Party members will also recover some resources that may have been expended in battle." << endl;
	cout << "Good Luck!\n\nPress enter to continue";
	getchar(); getchar();
}
void setTextColor(int color) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, color);
}