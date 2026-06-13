#include <iostream>
#include <fstream>
#include <iomanip> //setw and left
#include <filesystem> // check if the file exists
#include <random> // rng
#include <windows.h> // for sleep and design
#include <conio.h> // for getchar _getch() and _kbhit()
using namespace std;

struct Player{
    bool slot;
    string ign;
    string playerClass;
    string normalAtkName;
    string skillName;  
    int stage;
    int lvl;
    int energy;
    int currentExp;
    int maxExp;
    int atk;
    int maxHp;
    int currentHp;
    int def;
    double critDmg;
    double critRate;
    double lifeSteal;
    double heal;
    double debuffInflict;
    double buffInflict;
}player[3];

struct Monster {
    string name;
    string normalAtkName;
    int lvl;
    int atk;
    int maxHp;
    int currentHp;
    int def;
    int expGive;
    double critDmg;
    double critRate;
}monster;

struct BossMonster {
    string name;
    string normalAtkName;
    int lvl;
    int atk;
    int maxHp;
    int currentHp;
    int def;
    int expGive;
    double critDmg;
    double critRate;
}bossMonster;

// menus
void menu();
void selectChar();
void createChar(int slot);
void checkSlot();
void deleteChar(int slot);
void editDelete();
void selectEOrD(int choice1);
void editName(int slot);

//sleep
void disableKey(int time);

//rules
void rules();

// before fight
// randomizer
int randomEnemy();

// status
void addStats(int playerClassInt, int slot);

// create
void createMonster(int enemy, int slot);
void createBoss(int enemy, int slot);
void resetMonster();
void resetBoss();

// midfight
void game(int slot);
bool fight(int enemy, int slot, bool isBoss);

// crits
bool isPlayerCrit(int slot);
bool isMonsterCrit();
bool isBossCrit();

// atks
void normalAtk(int slot, int* buff, int* debuff, string* notif, bool isBoss);
void skillAtk(int slot, int* buff, int* debuff, string* notif, bool isBoss);
bool isBuffed(int* turn);
bool isDebuffed(int* turn);
void dmgInflict(int slot, int* buff, double* totalDmg, string* notif);
void inflictDmg(int slot, int* debuff, double* totalDmg, bool isBoss);
void enemyAtk(int slot, string* notif);
void BossAtk(int slot, string* notif);

// afterfight

// exps
void monsterGiveExp(int slot);
void bossGiveExp(int slot);

// lvlups
void lvlUpCheck(int slot);
void lvlUp(int slot);

// create save load
void createFiles();
void saveData(int slot);
void loadData(int slot);

// slides menu
void menuSlide();
void checkSlotSlide(string* message, int size);
void createCharSlide();
void getName(int slot);
void gameOver();
void editSlide();
void choose(string* message, int size);
void editDeletePlayer();
void tyfp();

// slides before fight
void statusCheck(int slot, int enemy, bool isBoss);

// slides midfight
void printPlayerStat(int slot);
void printMonsterHP();
void printBossHP();
void drawEffects(string* message, int anima);
void drawPlayer(int slot, int anima);
void drawEnemy();
void drawPanel(bool isBoss, string message, string notif, int slot, int anima);
void upperPanel(bool isBoss, int slot, int anima);
void lowerPanel(string message, string notif);

// slides afterfight
void win();
void lose();
void cont();
void lvlUpScene();

//scenes
void slide9(); 
void slide8();
void slide7();
void slide6();
void slide5();
void slide4();
void slide3();
void slide2();
void slide1();
void scene1();
void scene2();

//enemies
void dlv();
void wyrm();
void io();
void how();
void hobGoblin();
void kingSlime();
void gargoyle();
void undead();
void golem();
void orc();
void goblin();
void slime();

//designers
void color(int slot);
void red();
void green();
void yellow();
void blue();
void purple();
void cyan();
void white();
void brown();
void reset();
void line1();
void line2();
void line3();
void space();
void open();
void close();


//main
int main(){
    SetConsoleOutputCP(CP_UTF8); //Unicode characters
    menu();
    return 0;
}

// menus
void menu(){
    char choice;
    menuSlide();
    while (1){
        choice = _getch();
        switch (choice){
            case '1':
                selectChar();
                break;
            case '2':
                tyfp();
                exit(0);
                break;
            default:
                break;
        }
    }
}

void checkSlot(){
    string message[4];
    message[3] = "Edit a Character";

    ifstream inFile1("player1.txt");
    if (inFile1.is_open()){
        if (player[0].slot == false){
            message[0] = "Create a Character";
        }
        else{
            message[0] = "Continue for " + player[0].ign;
        }
    }

    ifstream inFile2("player2.txt");
    if (inFile2.is_open()){
        if (player[1].slot == false){
            message[1] = "Create a Character";
        }
        else{
            message[1] = "Continue for " + player[1].ign;
        }
    }

    ifstream inFile3("player3.txt");
    if (inFile3.is_open()){
        if (player[2].slot == false){
            message[2] = "Create a Character";
        }
        else{
            message[2] = "Continue for " + player[2].ign;
        }
    }

    inFile1.close();
    inFile2.close();
    inFile3.close();

    checkSlotSlide(message, 4);
}

void selectChar(){
    createFiles();
    char choice;
    int slot;

    for (int i = 0; i < 3; i++){
        loadData(i);
    }

    checkSlot();

    while(1){
        choice = _getch();
        switch(choice){
        case '1':
            slot = choice - '0';
            slot--;
            if (player[slot].slot == false){
                createChar(slot);
            }
            else{
                game(slot);
            }
            break;

        case '2':
            slot = choice - '0';
            slot--;
            if (player[slot].slot == false){
                createChar(slot);
            }
            else{
                game(slot);
            }
            break;

        case '3':
            slot = choice - '0';
            slot--;
            if (player[slot].slot == false){
                createChar(slot);
            }
            else{
                game(slot);
            }
            break;

        case '4':
            editDelete();
            break;
        
        case 27: // esc key
            menu();
            break;

        default:
            break;
    }

    }
    
}

void createChar(int slot){
    char play;
    char choice;
    int playerClassInt;

    while(1){
        system("cls");
        rules();
        play = _getch();
        switch(play){
            case '1':
                break;
            case '2':
                menu();
                break;
            default:
                continue;
        }
        break;
    }

    scene1();

    while(1){
        createCharSlide();
        choice = _getch(); //get a character from keyboard
        if (isdigit(choice)){
            playerClassInt = choice - '0'; // char to int
            if (playerClassInt > 0 && playerClassInt < 7){
                break;
            }
        }
        if (choice == 27){ // 27 is for esc button
            selectChar();
        }
    }
    
    addStats(playerClassInt, slot);

    while(1){
        string input;
        getName(slot);
        cout << "Input: ";
        getline(cin >> ws, input);

        if (input.length() > 2 && input.length() < 11){
            player[slot].ign = input;
            break;
        }
    }

    player[slot].slot = true;
    saveData(slot);

    // statusCheck(slot);
    scene2();
    selectChar();
}

void deleteChar(int slot){
    string fileName = "player" + to_string(slot + 1) + ".txt";
    remove(fileName.c_str());
}

void editDelete(){
    char choice;
    int choiceI;
    string message[3];

    for (int i = 0; i < 3; i++){
        if (player[i].slot){
            message[i] = player[i].ign;
        }
        else{
            message[i] = "Empty Slot";
        }
    }

    while(1){
        choose(message, 3);
        choice = _getch();
        if (isdigit(choice) || choice == 27){
            choiceI = choice - '0';
            switch(choice){
            case '1':
                if (player[0].slot){
                    selectEOrD(choiceI - 1);
                }
                break;
            case '2':
                if (player[1].slot){
                    selectEOrD(choiceI - 1);
                }
                break;
            case '3':
                if (player[2].slot){
                    selectEOrD(choiceI - 1);
                }
                break;
            case 27:
                selectChar();
                break;
            default:
                break;
        }
        }
        
    }
}

void selectEOrD(int choice1){
    char choice;
    while(1){
        editDeletePlayer();
        choice = _getch();
        switch(choice){
            case '1':
                editName(choice1);
                selectChar();
                break;
            case '2':
                deleteChar(choice1);
                player[choice1].slot = false;
                selectChar();
                break;
            case 27:
                editDelete();
        }
    }
}

void editName(int slot){
    while(1){
        string input;
        editSlide();
        cout << "Input: ";
        getline(cin >> ws, input);

        if (input.length() > 2 && input.length() < 11){
            player[slot].ign = input;
            break;
        }
    }
    saveData(slot);
}

//sleep
void disableKey(int time){
    Sleep(time);
    while (_kbhit()) {
        _getch();
    }
}

//rules
void rules(){
    system("cls");
    yellow();
    line1();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t" << left << setw(81) << "Rules" << "┃" << endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    cout << "┃1. Choose from 6 character classes: Paladin, Berserker, Hunter, SkyWarden, Wyrdcaller, and Spellwarden. Each has unique stats and abilities.                    ┃" <<  endl;
    cout << "┃2. Fight enemies in turn-based combat and advance through stages.                                                                                               ┃" <<  endl;
    cout << "┃3. Every 5th stage is a boss battle with stronger enemies and better rewards.                                                                                   ┃" <<  endl;
    cout << "┃4. Press 1 for Normal Attack, 2 for Skill Attack, 3 to Surrender.                                                                                               ┃" <<  endl;
    cout << "┃5. Skill effects vary by class — it's up to the player to experiment and discover.                                                                              ┃" <<  endl;
    cout << "┃6. Winning gives EXP. Leveling up boosts your stats and abilities.                                                                                              ┃" <<  endl;
    cout << "┃7. If your HP reaches 0, you lose and drop 4 stages.                                                                                                            ┃" <<  endl;
    cout << "┃8. Your progress is saved automatically after each battle.                                                                                                      ┃" <<  endl;
    cout << "┃9. If your stage drops below 1, it's game over and your character is deleted.                                                                                   ┃" <<  endl;
    cout << "┃10. Enjoy the Game!                                                                                                                                             ┃" <<  endl;
    cout << "┃                                                                                                                                                                ┃" <<  endl;
    cout << "┃                                                                                                                                                                ┃" <<  endl;
    cout << "┃                                                                                                                                                                ┃" <<  endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();
    cout << "┃\t\t\t\t\t\t\033[0;32m┏━━━━━━━━━━━┓\t\t\t\t\t\033[0;31m┏━━━━━━━━━━━┓\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;32m┃  1. Start ┃\t\t\t\t\t\033[0;31m┃  2. Menu  ┃\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;32m┗━━━━━━━━━━━┛\t\t\t\t\t\033[0;31m┗━━━━━━━━━━━┛\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
    reset();
}

// before fight
// randomizer
int randomEnemy(){
    random_device seedGen; //non-deterministic random number generator
    mt19937 gen(seedGen()); //Mersenne Twister pseudo-random number generator engine
    uniform_int_distribution<> dist(1, 6); //uniform distribution for integers from 1 to 6
    int enemyNumber = dist(gen); 
    return enemyNumber;
}

// status
void addStats(int playerClassInt, int slot){
    player[slot].stage = 1;
    player[slot].lvl = 1;
    player[slot].energy = 2;
    player[slot].currentExp = 0;
    player[slot].maxExp = 5;
    player[slot].atk = 10;
    player[slot].maxHp = 50;
    player[slot].currentHp = 50;
    player[slot].def = 5;
    player[slot].critDmg = 0.5;
    player[slot].critRate = 0.05;
    player[slot].lifeSteal = 0;
    player[slot].heal = 0;
    player[slot].debuffInflict = 0;
    player[slot].buffInflict = 0;


    switch(playerClassInt){
        case 1:
            player[slot].playerClass = "Paladin";
            player[slot].normalAtkName = "Righteous Strike";
            player[slot].skillName = "Aegis Judgment";
            player[slot].atk = 20;
            player[slot].maxHp = 50;
            player[slot].currentHp = 50;
            player[slot].def = 7;
            break;

        case 2:
            player[slot].playerClass = "Berserker";
            player[slot].normalAtkName = "Savage Chop";
            player[slot].skillName = "Blood Frenzy";
            player[slot].atk = 30;
            player[slot].maxHp = 50;
            player[slot].currentHp = 50;
            player[slot].lifeSteal = 0.1;
            break;

        case 3:
            player[slot].playerClass = "Hunter";
            player[slot].normalAtkName = "Piercing Shot";
            player[slot].skillName = "Venom Volley";
            player[slot].atk = 20;
            player[slot].critDmg = 0.5;
            player[slot].critRate = 0.1;
            player[slot].debuffInflict = 0.2;
            break;

        case 4:
            player[slot].playerClass = "SkyWarden";
            player[slot].normalAtkName = "Windlash";
            player[slot].skillName = "Zephyr Surge";
            player[slot].atk = 20;
            player[slot].heal = 0.10;
            player[slot].critDmg = 0.5;
            player[slot].critRate = 0.1;
            break;     

        case 5:
            player[slot].playerClass = "Wyrdcaller";
            player[slot].normalAtkName = "Hexbolt";
            player[slot].skillName = "Eldritch Howl";
            player[slot].atk = 30;
            player[slot].debuffInflict = 0.3;
            break;

        case 6:
            player[slot].playerClass = "Spellwarden";
            player[slot].normalAtkName = "Mystic Flare";
            player[slot].skillName = "Runeguard's Blessing";
            player[slot].atk = 30;
            player[slot].buffInflict = 0.3;
            break;
    }   
}

// create/reset
void resetMonster(){
    monster.name = "";
    monster.lvl = 1;
    monster.atk = 3;
    monster.maxHp = 50;
    monster.currentHp = 50;
    monster.def = 3;
    monster.critDmg = .5;
    monster.critRate = 0.05;
    monster.expGive = 5;
}

void resetBoss(){
    bossMonster.name = "";
    bossMonster.lvl = 1;
    bossMonster.atk = 20;
    bossMonster.maxHp = 100;
    bossMonster.currentHp = 100;
    bossMonster.def = 30;
    bossMonster.critDmg = .5;
    bossMonster.critRate = 0.05;
    bossMonster.expGive = 10;
}

void createMonster(int enemy, int slot){

    switch(enemy){
        case 1:
            monster.name = "Slime";
            monster.normalAtkName = "Gelatinous Bop";
            break;
        case 2:
            monster.name = "Goblin";
            monster.normalAtkName = "Rusty Shiv";
            break;
        case 3:
            monster.name = "Orc";
            monster.normalAtkName = "Brute Smash";
            break;
        case 4:
            monster.name = "Golem";
            monster.normalAtkName = "Stone Slam";
            break;
        case 5:
            monster.name = "Undead";
            monster.normalAtkName = "Wing Rend";
            break;
        case 6:
            monster.name = "Gargoyle";
            monster.normalAtkName = "Rotting Swipe";
            break;
    
    }

    for (int i = 0; i < player[slot].stage; i++){
        monster.lvl ++;
        monster.expGive *= 1.7; 
        switch(enemy){
            case 1:
                monster.atk += 4;
                monster.maxHp += 8;
                monster.currentHp = monster.maxHp;
                monster.def += 2;
                monster.critDmg += 0.02;
                monster.critRate += 0.005;
                break;
            case 2:
                monster.atk += 5;
                monster.maxHp += 10;
                monster.currentHp = monster.maxHp;
                monster.def += 2;
                monster.critDmg += 0.03;
                monster.critRate += 0.01;
                break;
            case 3:
                monster.atk += 7;
                monster.maxHp += 15;
                monster.currentHp = monster.maxHp;
                monster.def += 3;
                monster.critDmg += 0.04;
                monster.critRate += 0.01; 
                break;
            case 4:
                monster.atk += 5;
                monster.maxHp += 25;
                monster.currentHp = monster.maxHp;
                monster.def += 4;
                monster.critDmg += 0.02;
                monster.critRate += 0.005;
                break;
            case 5:
                monster.atk += 6;
                monster.maxHp += 18;
                monster.currentHp = monster.maxHp;
                monster.def += 3;
                monster.critDmg += 0.03;
                monster.critRate += 0.01;
                break;
            case 6:
                monster.atk += 6;
                monster.maxHp += 20;
                monster.currentHp = monster.maxHp;
                monster.def += 4;
                monster.critDmg += 0.03;
                monster.critRate += 0.01; 
                break;
        }
    }
}

void createBoss(int enemy, int slot){
    switch(enemy){
        case 1:
            bossMonster.name = "King Slime";
            bossMonster.normalAtkName = "Royal Plop";
            break;
        case 2:
            bossMonster.name = "Hobgoblin Chief";
            bossMonster.normalAtkName = "Brutal Whack";
            break;
        case 3:
            bossMonster.name = "High Orc Warlord"; 
            bossMonster.normalAtkName = "Warhammer Crush";
            break;
        case 4:
            bossMonster.name = "Iron Golem";
            bossMonster.normalAtkName = "Iron Fist";
            break;
        case 5:
            bossMonster.name = "Wyrm";
            bossMonster.normalAtkName = "Tail Lash";
            break;
        case 6:
            bossMonster.name = "Demon Lord Vessel";
            bossMonster.normalAtkName = "Infernal Claw";
            break;
    
    }

    for (int i = 0; i < player[slot].stage; i++){
        bossMonster.lvl ++;

        switch(enemy){
            case 1:
                bossMonster.atk += 6;
                bossMonster.maxHp += 40;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 3;
                bossMonster.critDmg += 0.03;
                bossMonster.critRate += 0.01;
                bossMonster.expGive += 15;
                break;
            case 2:
                bossMonster.atk += 8;
                bossMonster.maxHp += 45;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 4;
                bossMonster.critDmg += 0.05;
                bossMonster.critRate += 0.015;
                bossMonster.expGive += 18;
                break;
            case 3:
                bossMonster.atk += 10;
                bossMonster.maxHp += 55;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 6;
                bossMonster.critDmg += 0.06;
                bossMonster.critRate += 0.015;
                bossMonster.expGive += 20;
                break;
            case 4:
                bossMonster.atk += 8;
                bossMonster.maxHp += 70;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 8;
                bossMonster.critDmg += 0.03;
                bossMonster.critRate += 0.01;
                bossMonster.expGive += 25;
                break;
            case 5:
                bossMonster.atk += 12;
                bossMonster.maxHp += 60;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 5;
                bossMonster.critDmg += 0.08;
                bossMonster.critRate += 0.12;
                bossMonster.expGive += 30;
                break;
            case 6:
                bossMonster.atk += 15;
                bossMonster.maxHp += 80;
                bossMonster.currentHp = bossMonster.maxHp;
                bossMonster.def += 7;
                bossMonster.critDmg += 0.10;
                bossMonster.critRate += 0.03;
                bossMonster.expGive += 50;
                break;
        }
    }
}

// midfight
void game(int slot){
    char choice;
    bool con = false;
    
    do{
        bool isWin;
        bool isBoss;
        resetMonster();
        resetBoss();
        player[slot].currentHp = player[slot].maxHp;
        player[slot].energy = 2;
        int enemy = randomEnemy();
        
        if (player[slot].stage % 5 == 0){
            isBoss = true;
            createBoss(enemy, slot);
        }
        else{
            isBoss = false;
            if (player[slot].stage == 1){
                enemy = 1;
            }
            createMonster(enemy, slot);
        }
        
        isWin = fight(enemy, slot, isBoss);
        
        if (isWin){
            if(isBoss){
                bossGiveExp(slot);
            }
            else{
                monsterGiveExp(slot);
            }
            lvlUpCheck(slot);
            player[slot].stage++;
        }
        else{
            player[slot].stage -= 4;
        }
        
        if (player[slot].stage < 1){
            system("cls");
            gameOver();
            disableKey(2000);
            deleteChar(slot);
            player[slot].slot = false;
            menu();
        }
        
        saveData(slot);

        while(1){
            system("cls");
            cont();
            choice = _getch();
            switch(choice){
                case '1':
                    con  = true;
                    break;
                case '2':
                    con = false;
                    menu();
                    break;
                default:
                    continue;
            }
            break;
        }
    }
    while(con);
}

bool fight(int enemy, int slot, bool isBoss){
    char play;

    int buff;
    int deBuff;
    // int* buff = new int;
    // int* deBuff = new int;
    string message = "";
    string notif = "";
    char choice;
    int playerAnimaNum = 0;
    // *buff = 0;
    // *deBuff = 0;

    if (isBoss){
        createBoss(enemy, slot);
    }
    else{
        createMonster(enemy, slot);
    }

    
    while(1){
        system("cls");
        statusCheck(slot, enemy, isBoss);
        play = _getch();
        switch(play){
            case '1':
                break;
            case '2':
                menu();
                break;
            default:
                continue;
        }
        break;
    }

    while(1){
        system("cls");
        bool turn = false;
        while(turn == false){
            system("cls");
            message = "What will the hero do?";
            drawPanel(isBoss, message, notif, slot, 0);
            choice = _getch();
            switch(choice){
                case '1':
                    normalAtk(slot, &buff, &deBuff, &notif, isBoss);
                    message = "The hero used " + player[slot].normalAtkName;
                    playerAnimaNum = 1;
                    turn = true;
                    break;
                case '2':
                    if (player[slot].energy >= 2){
                        skillAtk(slot, &buff, &deBuff, &notif, isBoss);
                        message = "The hero used " + player[slot].skillName;
                        playerAnimaNum = 2;
                        turn = true;
                    }
                    break;
                case '3':
                    // delete buff;   
                    // delete deBuff;
                    system("cls");
                    lose();
                    disableKey(2000);
                    return false;
                    break;
                default:
                    break;
            }

        }
        system("cls");
        drawPanel(isBoss, message, notif, slot, playerAnimaNum);
        message = "";
        notif = "";
        disableKey(2000);

        if (isBoss){
            if (bossMonster.currentHp == 0){
                // delete buff;
                // delete deBuff;
                system("cls");
                message = "The boss has died";
                drawPanel(isBoss, message, notif, slot, 0);
                disableKey(2000);
                system("cls");
                win();
                disableKey(2000);
                return true;
            }
        }
        else{
            if (monster.currentHp == 0){
                // delete buff;   
                // delete deBuff;
                system("cls");
                message = "The monster has died";
                drawPanel(isBoss, message, notif, slot, 0);
                disableKey(2000);
                system("cls");
                win();
                disableKey(2000);
                return true;
            }
        }

        if (isBoss){
            BossAtk(slot, &notif);
        }
        else{
            enemyAtk(slot, &notif);
        }
        if (isBoss){
            message = "The enemy uses " + bossMonster.normalAtkName;
        }
        else{
            message = "The enemy uses " + monster.normalAtkName;
        }

        system("cls");
        drawPanel(isBoss, message, notif, slot, 3);
        disableKey(2000);

        if (player[slot].currentHp == 0){
            // delete buff;    
            // delete deBuff;  
            system("cls");
            message = "You Died";
            drawPanel(isBoss, message, notif, slot, 0);
            disableKey(2000);
            system("cls");
            lose();
            disableKey(2000);
            return false;
        }
    }

}

// crits
bool isPlayerCrit(int slot){
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 1.0);
    double isCrit = dis(gen);

    if (isCrit <= player[slot].critRate){
        return true;
    }
    else{
        return false;
    }
}

bool isMonsterCrit(){
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 1.0);
    double isCrit = dis(gen);

    if (isCrit <= monster.critRate){
        return true;
    }
    else{
        return false;
    }
}

bool isBossCrit(){
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 1.0);
    double isCrit = dis(gen);

    if (isCrit <= bossMonster.critRate){
        return true;
    }
    else{
        return false;
    }
}

// atks
void normalAtk(int slot, int* buff, int* debuff, string* notif, bool isBoss){
    double totalDmg = 0;
    dmgInflict(slot, buff, &totalDmg, notif);
    inflictDmg(slot, debuff, &totalDmg, isBoss);
    if(player[slot].energy < 5){
        player[slot].energy++;
    }
}

void skillAtk(int slot, int* buff, int* debuff, string* notif, bool isBoss){
    double totalDmg = 0;

    if (player[slot].playerClass == "Paladin"){
        totalDmg = player[slot].def;
        dmgInflict(slot, buff, &totalDmg, notif);
        inflictDmg(slot, debuff, &totalDmg, isBoss);
    }

    if (player[slot].playerClass == "Berserker"){
        dmgInflict(slot, buff, &totalDmg, notif);
        inflictDmg(slot, debuff, &totalDmg, isBoss);
        player[slot].currentHp += player[slot].atk * player[slot].lifeSteal;
        if (player[slot].currentHp > player[slot].maxHp){
            player[slot].currentHp = player[slot].maxHp;
        }
    }

    if (player[slot].playerClass == "Hunter"){
        player[slot].debuffInflict = 2;
    }

    if (player[slot].playerClass == "SkyWarden"){
        player[slot].currentHp += player[slot].maxHp * player[slot].heal;
        if (player[slot].currentHp > player[slot].maxHp){
            player[slot].currentHp = player[slot].maxHp;
        }
    }

    if (player[slot].playerClass == "Wyrdcaller"){
        player[slot].debuffInflict = 2;
    }

    if (player[slot].playerClass == "Spellwarden"){
        player[slot].buffInflict = 2;
    }

    player[slot].energy -= 2;
}

bool isBuffed(int* buff){
    if (*buff > 0){
        return true;
    }
    else{
        return false;
    }
}

bool isDebuffed(int* debuff){
    if (*debuff > 0){
        return true;
    }
    else{
        return false;
    }
}

void dmgInflict(int slot, int* buff, double* totalDmg, string* notif){
    *totalDmg += player[slot].atk;

    if (isBuffed(buff)){
        *totalDmg = *totalDmg * (1 + player[slot].buffInflict);
        (*buff)--;
    }
    if (isPlayerCrit(slot)){
        *totalDmg = *totalDmg * (1 + player[slot].critDmg);
        *notif = "Critical Hit!!";
    }
}

void inflictDmg(int slot, int* debuff, double* totalDmg, bool isBoss){
    if (isDebuffed(debuff)){
        if (isBoss){
            bossMonster.def -= bossMonster.def * player[slot].debuffInflict;
        }
        else{
            monster.def -= monster.def * player[slot].debuffInflict;
        }
        
        (*debuff)--;
    }

    double finalDmg;

        if (isBoss){
            finalDmg = *totalDmg - bossMonster.def;
            if (finalDmg > 0){
            bossMonster.currentHp -= finalDmg;
                if (bossMonster.currentHp < 0) {
                    bossMonster.currentHp = 0;
                }
            }
        }
        else{
            finalDmg = *totalDmg - monster.def;
            if (finalDmg > 0){
            monster.currentHp -= finalDmg;
                if (monster.currentHp < 0) {
                    monster.currentHp = 0;
                }
            }
        }
        
}

void enemyAtk(int slot, string* notif){
    double totalDmg = monster.atk;
    if (isMonsterCrit()){
        totalDmg = totalDmg * (1 + monster.critDmg);
        *notif = "Critical Hit!!";
    }
    double finalDmg = totalDmg - player[slot].def;
    if (finalDmg > 0){
        player[slot].currentHp -= finalDmg;
        if (player[slot].currentHp < 0) {
            player[slot].currentHp = 0;
        }
    }
}

void BossAtk(int slot, string* notif){
    double totalDmg = bossMonster.atk;
    if (isBossCrit()){
        totalDmg = totalDmg * (1 + bossMonster.critDmg);
        *notif = "Critical Hit!!";
    }
    double finalDmg = totalDmg - player[slot].def;
    if (finalDmg > 0){
        player[slot].currentHp -= finalDmg;
        if (player[slot].currentHp < 0) {
            player[slot].currentHp = 0;
        }
    }
}

// afterfight
// exps
void monsterGiveExp(int slot){
    player[slot].currentExp += monster.expGive;
}

void bossGiveExp(int slot){
    player[slot].currentExp += bossMonster.expGive;
}

// lvlups
void lvlUpCheck(int slot){
    while (player[slot].currentExp > player[slot].maxExp){
        player[slot].currentExp -= player[slot].maxExp;
        lvlUp(slot);
    }
}

void lvlUp(int slot){
    system("cls");
    lvlUpScene();
    disableKey(2000);

    player[slot].lvl ++;
    player[slot].maxExp *= 2;
    player[slot].atk += 5;
    player[slot].maxHp += 10;
    player[slot].def += 5;
    player[slot].critDmg += 0.05;
    player[slot].critRate += 0.01;

    if (player[slot].playerClass == "Paladin"){
        player[slot].atk += 5;
        player[slot].maxHp += 10;
        player[slot].def += 5;
    }

    if (player[slot].playerClass == "Berserker"){
        player[slot].atk += 5;
        player[slot].maxHp += 10;
        player[slot].lifeSteal += 0.01;
    }

    if (player[slot].playerClass == "Hunter"){
        player[slot].atk += 7;
        player[slot].critDmg += 0.1;
        player[slot].critRate += 0.02;
        player[slot].debuffInflict += 0.02;
    }

    if (player[slot].playerClass == "SkyWarden"){
        player[slot].atk += 7;
        player[slot].heal += 0.02;
        player[slot].critDmg += 0.1;
        player[slot].critRate += 0.02;
    }

    if (player[slot].playerClass == "Wyrdcaller"){
        player[slot].atk += 15;
        player[slot].debuffInflict += 0.03;
    }

    if (player[slot].playerClass == "Spellwarden"){
        player[slot].atk += 15;
        player[slot].buffInflict += 0.03;
    }
}

// create save load
void createFiles(){
    for (int i = 0; i < 3; i++){
        if(!filesystem::exists("player" + to_string(i + 1) + ".txt")){
            ofstream outFile("player" + to_string(i + 1) + ".txt");
            outFile.close();
        }
    }
}

void saveData(int slot){

    ofstream outFile("player" + to_string(slot + 1) + ".txt");

    outFile << player[slot].slot << endl;
    outFile << player[slot].ign << endl;
    outFile << player[slot].playerClass << endl;
    outFile << player[slot].normalAtkName << endl;
    outFile << player[slot].skillName << endl;
    outFile << player[slot].stage << endl;
    outFile << player[slot].lvl << endl;
    outFile << player[slot].energy << endl;
    outFile << player[slot].currentExp << endl;
    outFile << player[slot].maxExp << endl;
    outFile << player[slot].atk << endl;
    outFile << player[slot].maxHp << endl;
    outFile << player[slot].currentHp << endl;
    outFile << player[slot].def << endl;
    outFile << player[slot].critDmg << endl;
    outFile << player[slot].critRate << endl;
    outFile << player[slot].lifeSteal << endl;
    outFile << player[slot].heal << endl;
    outFile << player[slot].debuffInflict << endl;
    outFile << player[slot].buffInflict << endl;

    outFile.close();
}

void loadData(int slot){

    ifstream inFile("player" + to_string(slot + 1) + ".txt");
    inFile >> player[slot].slot;
    inFile.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(inFile,player[slot].ign);
    inFile >> player[slot].playerClass;
    inFile.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(inFile, player[slot].normalAtkName);
    getline(inFile, player[slot].skillName);
    inFile >> player[slot].stage;
    inFile >> player[slot].lvl;
    inFile >> player[slot].energy;
    inFile >> player[slot].currentExp;
    inFile >> player[slot].maxExp;
    inFile >> player[slot].atk;
    inFile >> player[slot].maxHp;
    inFile >> player[slot].currentHp;
    inFile >> player[slot].def;
    inFile >> player[slot].critDmg;
    inFile >> player[slot].critRate;
    inFile >> player[slot].lifeSteal;
    inFile >> player[slot].heal;
    inFile >> player[slot].debuffInflict;
    inFile >> player[slot].buffInflict;

    inFile.close();
}

// slides menu
void menuSlide(){
    system("cls");
    line1();
    space();
    space();
    space();
    space();
    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*****    *    *  *    *   ****   ******   ****   *    *\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*    *   *    *  **   *  *    *  *       *    *  **   *\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*     *  *    *  * *  *  *       ******  *    *  * *  *\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*     *  *    *  *  * *  *  ***  ******  *    *  *  * *\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*    *   *    *  *   **  *  * *  *       *    *  *   **\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t*****    ****    *    *   ****   ******   ****   *    *\t\t\t\t\t\t\t ";
    close();
    
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t\t  *****    ****   ******  *****        *    *   ****    ****   ******\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t  *    *  *    *    **    *    *   **  **  **  *    *  *    *    **  \t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t  *   *   *    *    **    *     *      * ** *  *    *  *    *    **  \t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t  ****    ******    **    *     *      *    *  ******  *  * *    **  \t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t  *   *   *    *    **    *    *   **  *    *  *    *  *   **    **  \t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t  *    *  *    *  ******  *****        *    *  *    *   *****  ******\t\t\t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();

    open();
    green();
    cout << "\t\t\t\t  **     ******  ******   ****   *****   ******\t\t\t";
    red();
    cout << "******   ******  *    *  ******  ******\t\t\t\t ";
    close();

    open();
    green();
    cout << "\t\t\t\t ***     *         **    *    *  *    *    **  \t\t\t";
    red();
    cout << "     *   *        *  *     **      **  \t\t\t\t ";
    close();
    
    open();
    green();
    cout << "\t\t\t\t****     ******    **    *    *  *   *     **  \t\t\t";
    red();
    cout << "     *   ******    **      **      **  \t\t\t\t ";
    close();

    open();
    green();
    cout << "\t\t\t\t  **          *    **    ******  ****      **  \t\t\t";
    red();
    cout << "******   ******    **      **      **  \t\t\t\t ";
    close();

    open();
    green();
    cout << "\t\t\t\t  **          *    **    *    *  *   *     **  \t\t\t";
    red();
    cout << "*        *        *  *     **      **  \t\t\t\t ";
    close();

    open();
    green();
    cout << "\t\t\t\t******   ******    **    *    *  *    *    **  \t\t\t";
    red();
    cout << "******   ******  *    *  ******    **  \t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void checkSlotSlide(string* message, int size){
    system("cls");
    line1();
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ ***  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t" << message[0] << "\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();


    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   *  ┃\t┃\t\t" << message[1] << "\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  *   ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t " ;
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();

    
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   *  ┃\t┃\t\t" << message[2] << "\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();
    
    
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   ** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  * * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t" << message[3] << "\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃    * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();
    
    open();
    blue();
    cout << "\t\t\t\t\t┃    * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();


    space();
    space();
    line2();
}

void createCharSlide(){
    system("cls");
    line1();
    space();

    open();
    blue();
    cout << "\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t┃\t\t\t\t\tSelect a Class\t\t\t\t\t\t  ┃\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t ";
    close();


    
    space();
    space();
    space();
    
    open();
    reset();
    cout << "\t\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃                 ┃\t\t\t┃";
    red();
    cout << "       * *";
    reset();
    cout << "       ┃\t\t\t┃             ";
    green();
    cout << "+ + ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃";
    blue();
    cout << " * * * * * * * * ";
    reset();
    cout << "┃\t\t\t┃       ";
    red();
    cout << "* *";
    reset();
    cout << "       ┃\t\t\t┃";
    brown();
    cout << " * * * * * * *";
    green();
    cout << " + ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃ ";
    blue();
    cout << "* * * ";
    reset();
    cout << "+ + ";
    blue();
    cout << "* * * ";
    reset();
    cout << "┃\t\t\t┃     ";
    red();
    cout << "* * * *     ";
    reset();
    cout <<"┃\t\t\t┃   \\      ";
    green();
    cout << " * ";
    brown();
    cout <<"*";
    reset();
    cout <<"   ┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃";
    blue();
    cout << " * * ";
    reset();
    cout << "+ + + + ";
    blue();
    cout << "* * ";
    reset();
    cout << "┃\t\t\t┃   ";
    red();
    cout << "* * * * * *   ";
    reset();
    cout << "┃\t\t\t┃     \\   ";
    green();
    cout << "*   ";
    brown();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃ ";
    blue();
    cout << "* * ";
    reset();
    cout << "+ + + + ";
    blue();
    cout << "* * ";
    reset();
    cout << "┃\t\t\t┃ ";
    red();
    cout << "* * * * * * * * ";
    reset();
    cout << "┃\t\t\t┃       \\     ";
    brown();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃   ";
    blue();
    cout << "* * ";
    reset();
    cout << "+ + ";
    blue();
    cout << "* *   ";
    reset();
    cout << "┃\t\t\t┃   ";
    red();
    cout << "* * * * * *   ";
    reset();
    cout << "┃\t\t\t┃    ";
    green();
    cout << " *   ";
    reset();
    cout << "\\   ";
    brown();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃     ";
    blue();
    cout << "* * * *     ";
    reset();
    cout << "┃\t\t\t┃     ";
    red();
    cout << "* * * *     ";
    reset();
    cout << "┃\t\t\t┃ ";
    green();
    cout << "+ +       ";
    reset();
    cout << "\\ ";
    brown();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┃       ";
    blue();
    cout << "* *       ";
    reset();
    cout << "┃\t\t\t┃       ";
    red();
    cout << "* *       ";
    reset();
    cout << "┃\t\t\t┃   ";
    green();
    cout << "+         ";
    brown();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┃   1. Paladin    ┃\t\t\t┃   2. Berserker  ┃\t\t\t┃    3. Hunter    ┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t\t ";
    close();



    space();
    space();
    space();
    space();
    
    open();
    reset();
    cout << "\t\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t┏━━━━━━━━━━━━━━━━━┓\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃           ";
    blue();
    cout << "+ + + ";
    reset();
    cout << "┃\t\t\t┃     * * * *     ┃\t\t\t┃     ";
    green();
    cout << "* *     * * ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃           ";
    blue();
    cout << "+ + + ";
    reset();
    cout << "┃\t\t\t┃   *         *   ┃\t\t\t┃     ";
    green();
    cout << "* * * * * * ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃         ";
    brown();
    cout << "* ";
    blue();
    cout << "+ + + ";
    reset();
    cout << "┃\t\t\t┃ *   ";
    red();
    cout << "+     +   ";
    reset();
    cout << "* ┃\t\t\t┃       ";
    green();
    cout << "* ";
    blue();
    cout << "+ + ";
    green();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃       ";
    brown();
    cout << "* * *    ";
    reset();
    cout << " ┃\t\t\t┃ * ";
    red();
    cout << "+ +     + +";
    reset();
    cout << " * ┃\t\t\t┃       ";
    green();
    cout << "* ";
    blue();
    cout << "+ + ";
    green();
    cout << "*   ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃     ";
    brown();
    cout << "* * *      ";
    reset();
    cout << " ┃\t\t\t┃ *             * ┃\t\t\t┃     ";
    green();
    cout << "* * * * * * ";
    reset();
    cout << "┃\t\t\t\t ";
    close();
    
    open();
    reset();
    cout << "\t\t\t\t┃   ";
    brown();
    cout << "* * *         ";
    reset();
    cout << "┃\t\t\t┃ * * * * * * * * ┃\t\t\t┃   ";
    green();
    cout << "* * *     * * ";
    reset();
    cout << "┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┃ ";
    brown();
    cout << "* * *           ";
    reset();
    cout << "┃\t\t\t┃ *   *   *   *   ┃\t\t\t┃ ";
    green();
    cout << "* * *           ";
    reset();
    cout << "┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┃ ";
    brown();
    cout << "* *            ";
    reset();
    cout << " ┃\t\t\t┃   *   *   *  *  ┃\t\t\t┃ ";
    green();
    cout << "* *             ";
    reset();
    cout << "┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t┣━━━━━━━━━━━━━━━━━┫\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┃   4. SkyWarden  ┃\t\t\t┃  5. Wyrdcaller  ┃\t\t\t┃ 6. Spellwarden  ┃\t\t\t\t ";
    close();

    open();
    reset();
    cout << "\t\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t┗━━━━━━━━━━━━━━━━━┛\t\t\t\t ";
    close();


    space();
    space();
    space();
    line2();
}

void getName(int slot){
    system("cls");
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┃\t     Hello, " << player[slot].playerClass << "\t\t┃\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┃\t   What is your name?\t\t┃\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    
    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃\t  Note: \t  ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃     Player must enter   ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃  3-10 characters only!  ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();
    line2();
}

void tyfp(){
    system("cls");
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();

    yellow();
    cout << "┃\t\t\t\t\t\t\033[0;35m******  *    *   ****   *    *  **   *      *    *   ****   *    *\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m  **    *    *  *    *  **   *  ** **        *  *   *    *  *    *\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m  **    ******  *    *  * *  *  ***           **    *    *  *    *\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m  **    ******  ******  *  * *  ***           **    *    *  *    *\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m  **    *    *  *    *  *   **  ** **         **    *    *  *    *\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m  **    *    *  *    *  *    *  **   *        **     ****    **** \033[0;33m\t\t\t\t\t\t ┃" << endl;

    space();
    space();

    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m******   ****   ***** \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m**      *    *  *    *\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m**      *    *  *   * \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m*****   *    *  ****  \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m**      *    *  *   * \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;35m**       ****   *    *\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;

    space();
    space();

    yellow();
    cout << "┃\t\t\t\t\t\t\033[0;35m*****   *        ****   *    *  ******  *    *   ****   ***  ***\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m**   *  *       *    *   *  *     **    **   *  *    *  ***  ***\033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m*****   *       *    *    **      **    * *  *  *        *    * \033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m**      *       ******    **      **    *  * *  *  ***          \033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m**      *       *    *    **      **    *   **  *  * *   *    * \033[0;33m\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;35m**      ******  *    *    **    ******  *    *   ****   ***  ***\033[0;33m\t\t\t\t\t\t ┃" << endl;

    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void gameOver(){
     line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();

    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m ****    ****   *    *  ******\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*    *  *    *  **  **  *     \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*       *    *  * ** *  ******\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*  ***  ******  *    *  ******\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*  * *  *    *  *    *  *     \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m ****   *    *  *    *  ******\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;

    space();
    space();

    yellow();

    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m ****   *      * ******  ***** \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*    *  *      * *       *    *\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*    *  *      * ******  *   * \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*    *   *    *  ******  ****  \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m*    *    *  *   *       *   * \033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;31m ****      **    ******  *    *\033[0;33m\t\t\t\t\t\t\t\t\t ┃" << endl;


    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void editSlide(){
    system("cls");
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┃Hello, You wish to change your name.\t┃\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┃\tWhat is your new name?\t\t┃\t\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    
    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┏━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃\t  Note: \t  ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃     Player must enter   ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┃  3-10 characters only!  ┃\t\t\t\t\t\t\t\t\t ";
    close();

    open();
    red();
    cout << "\t\t\t\t\t\t\t\t┗━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t\t\t ";
    close();


    space();
    space();
    space();
    space();
    space();
    line2();
}

void choose(string* message, int size){
    system("cls");
    line1();
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ ***  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t" << left << setw(24) << message[0] << "┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();


    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   *  ┃\t┃\t\t\t" << left << setw(24) << message[1] << "┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  *   ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t " ;
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();

    
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   *  ┃\t┃\t\t\t" << left << setw(24) << message[2] << "┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();
    
    
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void editDeletePlayer(){
    system("cls");
    line1();
    space();
    space();
    
    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ ***  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t     Edit Name\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();


    space();
    space();

    open();
    blue();
    cout << "\t\t\t\t\t┏━━━━━━┓\t┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  **  ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ *  * ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃   *  ┃\t┃\t\tDelete Character\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃  *   ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t ";
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┃ **** ┃\t┃\t\t\t\t\t\t┃\t\t\t\t\t\t\t " ;
    close();

    open();
    blue();
    cout << "\t\t\t\t\t┗━━━━━━┛\t┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\t\t\t\t\t\t\t ";
    close();

    
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}
// slides before fight
void statusCheck(int slot, int enemy, bool isBoss){
    system("cls");
    yellow();
    line1();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t Stage: " << left << setw(81) << player[slot].stage << "┃" << endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    cout << "┃Level: " << left << setw(70) << player[slot].lvl << "┃" << left << setw(82) << "" << "┃" <<  endl;
    cout << "┃Class (Player) : " << left << setw(60) << player[slot].playerClass << "┃Enemy: " << left << setw(75) << (isBoss ? bossMonster.name : monster.name) << "┃" <<  endl;
    cout << "┃Attack: " << left << setw(69) << player[slot].atk << "┃Attack: " << left << setw(74) << (isBoss ? bossMonster.atk : monster.atk) << "┃" <<  endl;
    cout << "┃HP: " << left << setw(73) << player[slot].maxHp << "┃HP: " << left << setw(78) << (isBoss ? bossMonster.maxHp : monster.maxHp) << "┃" <<  endl;
    cout << "┃Defense: " << left << setw(68) << player[slot].def << "┃Defense: " << left << setw(73) << (isBoss ? bossMonster.def : monster.def) << "┃" <<  endl;
    cout << "┃Crit Damage: " << left << setw(64) << player[slot].critDmg << "┃Crit Damage: " << left << setw(69) << (isBoss ? bossMonster.critDmg : monster.critDmg) << "┃" <<  endl;
    cout << "┃Crit Rate: " << left << setw(66) << player[slot].critRate<< "┃Crit Rate: " << left << setw(71) << (isBoss ? bossMonster.critRate : monster.critRate) << "┃" <<  endl;
    cout << "┃Life Steal: " << left << setw(65) << player[slot].lifeSteal << "┃" << left << setw(82) << "" << "┃" <<  endl;
    cout << "┃Heal: " << left << setw(71) << player[slot].heal << "┃" << left << setw(82) << "" << "┃" <<  endl;
    cout << "┃Buff Application: " << left << setw(59) << player[slot].buffInflict<< "┃" << left << setw(82) << "" << "┃" <<  endl;
    cout << "┃Debuff Application: " << left << setw(57) << player[slot].debuffInflict<< "┃" << left << setw(82) << "" << "┃" <<  endl;
    cout << "┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫" << endl;
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();
    cout << "┃\t\t\t\t\t\t\033[0;32m┏━━━━━━━━━━━┓\t\t\t\t\t\033[0;31m┏━━━━━━━━━━━┓\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;32m┃  1. Start ┃\t\t\t\t\t\033[0;31m┃  2. Menu  ┃\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\033[0;32m┗━━━━━━━━━━━┛\t\t\t\t\t\033[0;31m┗━━━━━━━━━━━┛\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
    reset();
}

// slides midfight
void printPlayerStat(int slot){
    yellow();
    cout << "┃ \033[0;32mHP: " << player[slot].currentHp << "/" << player[slot].maxHp << "\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃ \033[0;34mEnergy: " << player[slot].energy << "/" << left << setw(149) << "5" << "\033[0;33m┃" << endl;
}

void printMonsterHP(){
    cout << "┃\033[0;32m\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tHP: " << monster.currentHp << "/" << monster.maxHp << "\t\t \033[0;33m┃" << endl;
}

void printBossHP(){
    cout << "┃\033[0;32m\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tHP: " << bossMonster.currentHp << "/" << bossMonster.maxHp << "\t\t \033[0;33m┃" << endl;
}

void drawEffects(string* message, int anima){
    if (anima == 0){
        message[0] = "            ";
        message[1] = "            ";
        message[2] = "            ";
        message[3] = "            ";
        message[4] = "            ";
        message[5] = "            ";
        message[6] = "            ";
    }
    if (anima == 1){
        message[0] = "\033[31m┏━━━━━━━━━━┓\033[33m";
        message[1] = "\033[31m┃        ██┃\033[33m";
        message[2] = "\033[31m┃      ██  ┃\033[33m";
        message[3] = "\033[31m┃██  ██    ┃\033[33m";
        message[4] = "\033[31m┃  ██      ┃\033[33m";
        message[5] = "\033[31m┃██  ██    ┃\033[33m";
        message[6] = "\033[31m┗━━━━━━━━━━┛\033[33m";
    }
    if (anima == 2){
        message[0] = "\033[34m┏━━━━━━━━━━┓\033[33m";
        message[1] = "\033[34m┃██████████┃\033[33m";
        message[2] = "\033[34m┃██        ┃\033[33m";
        message[3] = "\033[34m┃██████████┃\033[33m";
        message[4] = "\033[34m┃        ██┃\033[33m";
        message[5] = "\033[34m┃██████████┃\033[33m";
        message[6] = "\033[34m┗━━━━━━━━━━┛\033[33m";
    }
    if (anima == 3){
        message[0] = "\033[34m┏━━━━━━━━━━┓\033[33m";
        message[1] = "\033[34m┃██████████┃\033[33m";
        message[2] = "\033[34m┃██      ██┃\033[33m";
        message[3] = "\033[34m┃██      ██┃\033[33m";
        message[4] = "\033[34m┃  ██  ██  ┃\033[33m";
        message[5] = "\033[34m┃    ██    ┃\033[33m";
        message[6] = "\033[34m┗━━━━━━━━━━┛\033[33m";
    }
}

void drawPlayer(int slot, int anima){
    string playerAnima[7];
    drawEffects(playerAnima, anima);
    yellow();
    cout << "┃        ************************             \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃      *                          *           \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃    *                              *         \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃  *                                  *       \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃*                   ";
    color(slot);
    cout << "/*\\                ";
    yellow();
    cout << "*    \t\t\t" << playerAnima[0] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                   ";
    color(slot);
    cout << "/   \\                 ";
    yellow();
    cout << "*  \t\t\t" << playerAnima[1] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                  ";
    color(slot);
    cout << "/_____\\                  ";
    yellow();
    cout << "*\t\t\t" << playerAnima[2] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                 ";
    color(slot);
    cout << "( O - O )                 ";
    yellow();
    cout << "* \t\t\t" << playerAnima[3] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                 ";
    color(slot);
    cout << "/ | | | \\                 ";
    yellow();
    cout << "*\t\t\t" << playerAnima[4] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                ";
    color(slot);
    cout << "/_ |___| _\\                ";
    yellow();
    cout << "*\t\t\t" << playerAnima[5] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                 ";
    color(slot);
    cout << "|_| | |_|                 ";
    yellow();
    cout << "* \t\t\t" << playerAnima[6] << "\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                ";
    color(slot);
    cout << "/__|___|__\\                ";
    yellow();
    cout << "*\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃               ";
    color(slot);
    cout << "(_______)___)               ";
    yellow();
    cout << "* \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;

    cout << "┃                                           * \t\t\t\t\t\t\t\t\t\t\t\t\t\t\t ┃" << endl;
    line3();
    reset();
}

void drawEnemy(){
    if (monster.name == "Slime"){
        slime();
    }
    if (monster.name == "Goblin"){
        goblin();
    }
    if (monster.name == "Orc"){
        orc();
    }
    if (monster.name == "Golem"){
        golem();
    }
    if (monster.name == "Undead"){
        undead();
    }
    if (monster.name == "Gargoyle"){
        gargoyle();
    }

    if (bossMonster.name == "King Slime"){
        kingSlime();
    }
    if (bossMonster.name == "Hobgoblin Chief"){
        hobGoblin();
    }
    if (bossMonster.name == "High Orc Warlord"){
        how();
    }
    if (bossMonster.name == "Iron Golem"){
        io();
    }
    if (bossMonster.name == "Wyrm"){
        wyrm();
    }
    if (bossMonster.name == "Demon Lord Vessel"){
        dlv();
    }


}

void drawPanel(bool isBoss, string message, string notif, int slot, int anima){
    upperPanel(isBoss, slot, anima);
    lowerPanel(message, notif);
}

void upperPanel(bool isBoss, int slot, int anima){
    line1();
    yellow();
    if (isBoss){
        cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\033[0;31mEnemy: " << left << setw(26) << bossMonster.name << "\033[0;33m┃" << endl;
        printBossHP();
    }
    else{
        cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\033[0;31mEnemy: " << left << setw(26) << monster.name << "\033[0;33m┃" << endl;
        printMonsterHP();
    }
    drawEnemy();
    drawPlayer(slot, anima);
    printPlayerStat(slot);
    cout << "┣";
    for (int i = 0; i < 129; i++){
        cout << "━";
    }
    cout << "┳";
    for(int i = 0; i < 30; i++){
        cout << "━";
    }
    cout << "┫" << endl;
}

void lowerPanel(string message, string notif){
    yellow();
    cout << "┃" << left << setw(129) << message  << "┃" << left << setw(30) << "" << "┃" << endl;
    cout << "┃" << left << setw(115) << "1. Normal Atk \t\t\t3. Run" << "┃" << left << setw(30) << "Notification:" << "┃" << endl;
    cout << "┃" << left << setw(129) << "2. Use Skill (2 Energies)" << "┃" << left << setw(30) << notif << "┃" << endl;
    cout << "┗";
    for (int i = 0; i < 129; i++){
        cout << "━";
    }
    cout << "┻";
    for(int i = 0; i < 30; i++){
        cout << "━";
    }
    cout << "┛" << endl;
}

// slides afterfight
void win(){
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();

    cout << "┃\t\t\t\t\t\t\t\033[0;32m*    *   ****   *    *  *    *  ******  *    *\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m *  *   *    *  *    *  *    *    **    **   *\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m  **    *    *  *    *  * ** *    **    * *  *\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m  **    *    *  *    *  * ** *    **    *  * *\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m  **    *    *  *    *  * ** *    **    *   **\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m  **     ****    ****    *  *   ******  *    *\033[0;33m\t\t\t\t\t\t\t\t ┃" << endl;

    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void lose(){
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();

    cout << "┃\t\t\t\t\t\t\t\033[0;31m*    *   ****   *    *  *        ****   ******  ******\033[0;33m\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;31m *  *   *    *  *    *  *       *    *  *       *     \033[0;33m\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;31m  **    *    *  *    *  *       *    *  ******  ******\033[0;33m\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;31m  **    *    *  *    *  *       *    *       *  ******\033[0;33m\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;31m  **    *    *  *    *  *       *    *       *  *     \033[0;33m\t\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;31m  **     ****    ****   ******   ****   ******  ******\033[0;33m\t\t\t\t\t\t\t ┃" << endl;

    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

void cont(){
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();

    cout << "┃\t\t\t\t\t\t ****    ****   *    *  ******  ******  *    *  *    *  ******    *** \t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t*    *  *    *  **   *    **      **    **   *  *    *  *        *   *\t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t*       *    *  * *  *    **      **    * *  *  *    *  ******      * \t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t*       *    *  *  * *    **      **    *  * *  *    *  ******     *  \t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t*    *  *    *  *   **    **      **    *   **  *    *  *             \t\t\t\t\t\t ┃" << endl;
    cout << "┃\t\t\t\t\t\t ****    ****   *    *    **    ******  *    *   ****   ******     *  \t\t\t\t\t\t ┃" << endl;

    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\033[0;32m┏━━━━━━┓\t\t\t\t\t\033[0;31m┏━━━━━┓\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m┃1. Yes┃\t\t\t\t\t\033[0;31m┃2. No┃\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\033[0;32m┗━━━━━━┛\t\t\t\t\t\033[0;31m┗━━━━━┛\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    space();
    space();
    space();
    line2();
}

void lvlUpScene(){
    line1();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();

    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m*       ******  *      *  ******  *     \t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m*       *       *      *  *       *     \t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m*       ******  *      *  ******  *     \t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m*       ******   *    *   ******  *     \t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m*       *         *  *    *       *     \t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\033[0;34m******  ******     **     ******  ******\t\t\t\t\t\t\t \033[0;33m┃" << endl;

    space();
    space();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m*    *  *****   ***  ***\t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m*    *  **   *  ***  ***\t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m*    *  *****    *    * \t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m*    *  **              \t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m*    *  **       *    * \t\t\t\t\t\t\t\t \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\033[0;34m ****   **      ***  ***\t\t\t\t\t\t\t\t \033[0;33m┃" << endl;


    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    space();
    line2();
}

//scenes
void slide9(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               \033[90m████████████████████████                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                             \033[90m█████████████████████████████                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                           \033[90m█████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                         \033[90m█████████████████████████████████████                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                       \033[90m█████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████       █████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m███████████████████           ███████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "The hero has now entered the dungeon.                                                                                                                           " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide8(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                          \033[31m█                                                     " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                      \033[31m█████████                                                 " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                  \033[31m██████████████████                                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                              \033[31m██████████████████████████                                        " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                          \033[31m██████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                      \033[31m██████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                  \033[34m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                          \033[38;2;165;42;42m          /*\\                                           \033[34m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                          \033[38;2;165;42;42m         /   \\                                          \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                          \033[38;2;165;42;42m        /_____\\                                         \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                          \033[38;2;165;42;42m       (  O - O)                                        \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                           \033[38;2;165;42;42m      / | | | \\                                        \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                           \033[38;2;165;42;42m     /_ |___| _\\                                       \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                           \033[38;2;165;42;42m      |_| | |_|                                        \033[0;33m██████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                           \033[38;2;165;42;42m     /__|___|__\\                                       \033[0;33m██████████████████\033[38;2;165;42;42m███████████\033[0;33m█████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                           \033[38;2;165;42;42m    (_______)___)                                      \033[0;33m██████████████████\033[38;2;165;42;42m███████████\033[0;33m█████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                  \033[0;33m██████████████████\033[38;2;165;42;42m███████████\033[0;33m█████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "When the Hero was 16, he applied for adventurers liscence.                                                                                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide7(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                *        *        *                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                  *      *      *                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                    *    *    *                                                 " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                       * * *                                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                     *       *                                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               * * * *       * * * *                                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                     *       *                                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                    *  * * *  *                                                 " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                  *      *      *                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                *        *        *                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                         *                                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "One day, a hero was born.                                                                                                                                       " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "The hero then wants to become an adventurer.                                                                                                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "And that hero is you!                                                                                                                                           " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide6(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               \033[90m████████████████████████                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                             \033[90m█████████████████████████████                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                           \033[90m█████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                         \033[90m█████████████████████████████████████                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                       \033[90m█████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                 \033[34m /*\\                \033[32m/*\\           \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                 \033[34m/   \\              \033[32m/   \\          \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                \033[34m/_____\\            \033[32m/_____\\         \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                               \033[34m(  O - O)          \033[32m(  O - O)        \033[90m█████████████████████       █████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                               \033[34m/ | | | \\          \033[32m/ | | | \\        \033[90m███████████████████           ███████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                              \033[34m/_ |___| _\\        \033[32m/_ |___| _\\       \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                               \033[34m|_| | |_|          \033[32m|_| | |_|        \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                              \033[34m/__|___|__\\        \033[32m/__|___|__\\       \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                             \033[34m(_______)___)      \033[32m(_______)___)      \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "People then trained and became adventurers                                                                                                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "to defeat monsters in the dungeon.                                                                                                                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide5(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               \033[90m████████████████████████                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                             \033[90m█████████████████████████████                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                           \033[90m█████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                         \033[90m█████████████████████████████████████                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                       \033[90m█████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m         /*\\                /*\\                                                  \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m        /   \\              /   \\                                                 \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m       /_____\\            /_____\\                                                \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m      (  O - O)          (  O - O)                                               \033[90m█████████████████████       █████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m      / | | | \\          / | | | \\                                               \033[90m███████████████████           ███████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m     /_ |___| _\\        /_ |___| _\\                                              \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m      |_| | |_|          |_| | |_|                                               \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m     /__|___|__\\        /__|___|__\\                                              \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "  \033[38;2;165;42;42m    (_______)___)      (_______)___)                                             \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "People in the village saw this and went inside trying to find him,                                                                                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "but then monsters started spawning right from the cave.                                                                                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "Because of that, they named the cave the DUNGEON.                                                                                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide4(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               \033[90m████████████████████████                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                             \033[90m█████████████████████████████                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                           \033[90m█████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                         \033[90m█████████████████████████████████████                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                       \033[90m█████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                            \033[36m                            /*\\        \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                            /   \\       \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                           /_____\\      \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                          (  O - O)     \033[90m█████████████████████       █████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                          / | | | \\     \033[90m███████████████████           ███████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                         /_ |___| _\\    \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                          |_| | |_|     \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[36m                         /__|___|__\\    \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                            \033[36m                       (_______)___)   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "He entered the cave                                                                                                                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "and never returned.                                                                                                                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide3(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                               \033[90m████████████████████████                                         " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                             \033[90m█████████████████████████████                                      " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                           \033[90m█████████████████████████████████                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                         \033[90m█████████████████████████████████████                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m     /*\\                                                          \033[90m█████████████████████████████████████████                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m    /   \\                                                       \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m   /_____\\                                                      \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m  (  O - O)                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m  / | | | \\                                                     \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m /_ |___| _\\                                                    \033[90m█████████████████████████████████████████████                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                       \033[36m|_| | |_|                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                      \033[36m/__|___|__\\                                                  \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[36m(_______)___)                                                 \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████████████████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████████       █████████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m███████████████████           ███████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                   \033[90m█████████████████               █████████████████                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "Then he found a cave                                                                                                                                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide2(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                        \033[34m    *       *                                                                                                                           " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                      \033[34m*                    *                                                                                                                    " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[34m                         *                                                                                                                 " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                    \033[34m*              *                                                                                                                            " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                              \033[34m*        *        *                                                                                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                    \033[34m*                     *                                                                                                                     " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                            \033[34m*                    *                                                                                                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                   \033[34m *             *  *      *                                                                                                                   " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                            \033[34m*     *              *                                                                                                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                     \033[34m*          *   *  *     *                                                                                                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                             \033[34m*    *    *          *                                                                                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                       \033[34m*       *  *  *       *                                                                                                                  " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                           \033[34m*     *                                                                                                              " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                         \033[34m*     *   *   *                                                                                                                        " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                \033[34m*                                                                                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                             \033[34m*                *                                                                                                                 " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                 \033[34m*    *   *                                                                                                                     " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "-that spawned out of nowhere.                                                                                                                                   " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void slide1(){
    cout << "\033[0;33m┏" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┓" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                  \033[34m*                                                                                                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                \033[34m*   *                                                                                                                           " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                  \033[34m*                                                                                                                             " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┣" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┫" << endl;
    cout << "\033[0;33m┃" << "There was a mage-                                                                                                                                               " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┃" << "                                                                                                                                                                " << "\033[0;33m┃" << endl;
    cout << "\033[0;33m┗" << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << "\033[0;33m┛" << endl;
}

void scene1(){
    system("cls");
    slide1();
    disableKey(3000);
    system("cls");
    slide2();
    disableKey(3000);
    system("cls");
    slide3();
    disableKey(3000);
    system("cls");
    slide4();
    disableKey(5000);
    system("cls");
    slide5();
    disableKey(10000);
    system("cls");
    slide6();
    disableKey(7000);
    system("cls");
    slide7();
    disableKey(10000);
    system("cls");
    slide8();
    disableKey(5000);
    system("cls");
}

void scene2(){
    system("cls");
    slide9();
    disableKey(3000);
    system("cls");
}


//enemies
void dlv(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                   \033[0;31m/*\\ \033[0;33m                    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                  \033[0;31m/   \\ \033[0;33m                   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                 \033[0;31m/_____\\ \033[0;33m                  ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                \033[0;31m( O - O ) \033[0;33m                 ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                \033[0;31m/ | | | \\ \033[0;33m                 ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *             \033[0;31m/_ |___| _\\ \033[0;33m                ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *            \033[0;31m|_| | |_|   \033[0;33m             * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *         \033[0;31m/__|___|__\\ \033[0;33m            *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *      \033[0;31m(___(_______) \033[0;33m         *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    
}

void wyrm(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m              *                \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m*     *     * * *              \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m  * *     * *   * *            \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m  * \033[0;37m* \033[0;31m* * *       * *           \033[0;33m     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m* * * * *     *     * *         \033[0;33m     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m    *       * *       * *      \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m  *       * *           * *    \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m            * *           * *  \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *     \033[0;31m             * *       * *    \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *   \033[0;31m               * *   * *     \033[0;33m     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *  \033[0;31m                * * *      \033[0;33m    *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             * \033[0;31m                 *       \033[0;33m   *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    
}

void io(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                 \033[0;37m* * * *    \033[0;33m               ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                  \033[0;37m * *       \033[0;33m              ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *       \033[0;37m* * * * * * * * * * * * * *    \033[0;33m     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;37m* * *                     * * *  \033[0;33m     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;37m* *   *                     *   * * \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;37m* *   *                     *   * *  \033[0;33m   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *        \033[0;37m *                     *     \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *      \033[0;37m *                     *    \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *    \033[0;37m *       * * * *       *    \033[0;33m     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *     \033[0;37m*   *         *   *     \033[0;33m    *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *   \033[0;37m*   *         *   *    \033[0;33m   *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               * \033[0;37m* * *         * * *   \033[0;33m  *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    
}

void how(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[38;5;94m               * * *                   \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[38;5;94m              * * *                  \033[0;33m  ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[38;5;94m               * * *                  \033[0;33m  ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;31m * * * * \033[38;5;94m  * * * * * * *   \033[0;31m* * * *   \033[0;33m   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;31m * * *  \033[38;5;94m * * *       * * *   \033[0;31m* * *   \033[0;33m   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;31m * * * \033[38;5;94m*   *           *   * \033[0;31m* * *   \033[0;33m   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;31m*   \033[38;5;94m*   *               *   *   \033[0;31m*  \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *    \033[38;5;94m        *           *            \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *      \033[38;5;94m      *       *            \033[0;33m    * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *    \033[38;5;94m        * * *              \033[0;33m  *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *   \033[38;5;94m     * *   * *          \033[0;33m  *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *  \033[38;5;94m  * * *   * * *      \033[0;33m  *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    
}

void hobGoblin(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     * \033[0;32m  * *           *       *         \033[0;33m        ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     * \033[0;32m* * * *           * * *            \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     * \033[0;32m* * *             * * *            \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;32m*   *             *              \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;32m     *       * * * * *          \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;32m      *   *   * * *   *        \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *       \033[0;32m      *     * * *     *      \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *        \033[0;32m       *     *              \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *       \033[0;32m          *   *            \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *     \033[0;32m        * *   * *          \033[0;33m     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *    \033[0;32m     * * *   * * *        \033[0;33m   *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    
}

void kingSlime(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                  *   *   *                ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                *   *   *   *              ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *           \033[0;34m     * * * * * * *          \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *           \033[0;34m   * * * * * * * * *        \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *           \033[0;34m * * * * * * * * * * *      \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *         \033[0;34m * * * * * * * * * * * * *    \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *         \033[0;34m * * * * * * * * * * * * *  \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *        \033[0;34m* * * * * * * * * * * * *  \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *      \033[0;34m* * * * * * * * * * * * *  \033[0;33m    * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *    \033[0;34m* * * * * * * * * * * * *  \033[0;33m  *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;

}

void gargoyle(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;31m        *     * * *     *     \033[0;33m         ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;31m      * * *   * * *   * * *    \033[0;33m        ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;31m   * * * * *   *   * * * * *  \033[0;33m        ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;31m   * * * * * * * * * * * * *  \033[0;33m        ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m    *   *   * * *   *   *    \033[0;33m        ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m            * * *       \033[0;33m             ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *       \033[0;31m           *   *     \033[0;33m               ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *      \033[0;31m          *   *    \033[0;33m                ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *                                     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *                                 *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
}

void undead(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m              * * *                  \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;31m  *             * * *             *    \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;31m   *             *             *      \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;31m    *       * * * * *       *        \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *       \033[0;31m     *   *   * * *   *   *          \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *        \033[0;31m      *     * * *     *            \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *         \033[0;31m       *     *     *              \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *        \033[0;31m          *   *                  \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *       \033[0;31m       * *   * *             \033[0;33m * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *     \033[0;31m     * * *   * * *          \033[0;33m*   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
}

void golem(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[38;5;94m           * * * *                  \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *       \033[38;5;94m            * *                    \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[38;5;94m * * * * * * * * * * * * * *        \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[38;5;94m * * *                     * * *      \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[38;5;94m* *   *                     *   * *    \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *  \033[38;5;94m * *   *                     *   * *    \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[38;5;94m   *                     *          \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *      \033[38;5;94m *                     *          \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *    \033[38;5;94m *       * * * *       *        \033[0;33m * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *    \033[38;5;94m *   *         *   *        \033[0;33m *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *   \033[38;5;94m*   *         *   *      \033[0;33m *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               * \033[38;5;94m* * *         * * *    \033[0;33m *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
}

void orc(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *         \033[0;35m         * * *             \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *          \033[0;35m        * * *              \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *          \033[0;35m        * * *              \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;35m * * * *   * * * * * * *          \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;35m * * *   * * *       * * *        \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;35m * * * *   *           *   *      \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *   \033[0;35m *   *   *               *   *    \033[0;33m      ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *         \033[0;35m   *           *         \033[0;33m       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *        \033[0;35m    *       *           \033[0;33m     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *      \033[0;35m      * * *            \033[0;33m    *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *      \033[0;35m  * *   * *         \033[0;33m   *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *   \033[0;35m * * *   * * *      \033[0;33m  *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
}

void goblin(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;32m              * * *                  \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *    \033[0;32m *             * * *                   \033[0;33m┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;32m  *             *                    \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *     \033[0;32m    *       * * * * *                \033[0;33m ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *      \033[0;32m     *   *   * * *   *             \033[0;33m  ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *        \033[0;32m     *     * * *     *          \033[0;33m   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *         \033[0;32m      *     *                 \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *         \033[0;32m        *   *               \033[0;33m    ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *       \033[0;32m      * *   * *           \033[0;33m    * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *      \033[0;32m   * * *   * * *       \033[0;33m    *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
}

void slime(){
    line3();
    yellow();
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *                                           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *           \033[0;34m      * * * * *   \033[0;33m              ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *            \033[0;34m   * * * * * * *   \033[0;33m            ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *            \033[0;34m * * * * * * * * *   \033[0;33m          ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *            \033[0;34m * * * * * * * * *  \033[0;33m           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *             \033[0;34m* * * * * * * * *  \033[0;33m           ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t     *            \033[0;34m * * * * * * * * * \033[0;33m            ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t       *                                         ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t         *                                     * ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t           *                                 *   ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t             *                             *     ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t               *                         *       ┃" << endl;
    cout << "┃\t\t\t\t\t\t\t\t\t\t\t\t\t\t                 ***********************         ┃" << endl;
    reset();
}

//designers
void color(int slot){
    if(player[slot].playerClass == "Paladin"){
        blue();
    }
    if(player[slot].playerClass == "Berserker"){
        red();
    }
    if(player[slot].playerClass == "Hunter"){
        green();
    }
    if(player[slot].playerClass == "SkyWarden"){
        blue();
    }
    if(player[slot].playerClass == "Wyrncaller"){
        red();
    }
    if(player[slot].playerClass == "Spellwarden"){
        green();
    }
}

void red() {
    cout << "\033[0;31m";
}

void green() {
    cout << "\033[0;32m";
}

void yellow() {
    cout << "\033[0;33m";
}

void blue() {
    cout << "\033[0;34m";
}

void purple() {
    cout << "\033[0;35m";
}

void cyan() {
    cout << "\033[0;36m";
}

void white() {
    cout << "\033[0;37m";
}

void brown() {
    cout << "\033[38;5;130m";
}

void reset() {
    cout << "\033[0m";
}

void line1(){
    yellow();
    cout << "┏";
    for (int i = 0; i < 20; i++){
        cout << "━━━━━━━━";
    }
    cout << "┓";
    cout << endl;
    reset();
}

void line2(){
    yellow();
    cout << "┗";
    for (int i = 0; i < 20; i++){
        cout << "━━━━━━━━";
    }
    cout << "┛";
    cout << endl;
    reset();
}

void line3(){
    yellow();
    cout << "┣";
    for (int i = 0; i < 20; i++){
        cout << "━━━━━━━━";
    }
    cout << "┫";
    cout << endl;
    reset();
}

void space(){
    yellow();
    cout << "┃";
    for (int i = 0; i < 20; i++){
        cout << "\t";
    }
    cout << " ┃";
    cout << endl;
    reset();
}

void open(){
    yellow();
    cout << "┃";
    reset();
}

void close(){
    yellow();
    cout << "┃" << endl;
    reset();
}