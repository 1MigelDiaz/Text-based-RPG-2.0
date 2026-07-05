#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <chrono>
#include <thread>
#include <fstream>
using namespace std;

string tempname;
string temppass;
bool found = false;
int selected;
bool refresh = false;
bool mobcheck = false;
bool loggedin = false;
bool intermediete = false;
bool ran;
int returnoption;

class mob;

class account 
{private: string username; string password; int hp = 100; int dmg = 15;
 int lvl = 1; int exp = 0; int explimit = 60; int gold = 0; 
 int extradmg = 0; int extrahp = 0; int hplimit = 100; 
 string armorname = "Leather cloth"; string swordname = "Short sword";
 
 public: 

 account()
 {username = tempname; password = temppass;}

 void search()
 {if (username == tempname && password == temppass)
  {found = true;}}

 void check()
 {if (hp <= 0 && gold >= 20){hp = hplimit; gold -= 20; mobcheck = false;}
  else if (hp <=0 && gold < 20) {hp = hplimit; mobcheck = false;}
  else if (lvl < 10) {intermediete = false;}
  else if (lvl >= 10) {intermediete = true;}}

 void level(int i)
 {if (lvl <20 && exp >= explimit)
 {exp = 0; hplimit += 10; dmg += 3; explimit *= 1.3; lvl += 1;}
  else {exp += i;}}

 void loot(int j)
 {gold += j;}
 
 void equipmentupd()
 {if (selected == 1 && gold >= 150) {extradmg = 15; gold -= 150; swordname = "Long sword";}
  else if (selected == 2 && gold >= 350){extradmg = 25; gold -= 350; swordname = "Great sword";}
  else if (selected == 3 && gold >= 125){extrahp = 80; gold -= 125; armorname = "Samurai armor";}
  else if (selected == 4 && gold >= 300){extrahp = 150; gold -= 300; armorname = "Iron armor";}}

 void hit(mob&target);

 void tryrun()
 {int runchance = rand() % 3 + 1;
  if (runchance == 3) {hp = hplimit; ran = true;
  cout << "\nYou got away!" << flush;}
  else {cout << "The monster chased you!" << flush;}}

 void regen()
 {if (mobcheck == false) {hp = hplimit;}}

 void gethit(int y)
 {if (extrahp >= 0) {extrahp -= y;}
  else if (extrahp <= 0 && hp > 0) {hp -= y;}}

 void display()
 {cout << " ❤︎HP: " << hp << "\n 🗡Dmg: " << dmg << "\n ◉Gold: " << gold;}

 void fulldisplay()
 {cout << "\nHP: " << hp << "\nDmg: " << dmg << "\nGold: "
  << gold << "\n\nLevel: " << lvl << "\nEXP: " << exp << "/" << explimit
  << "\n\nEquipment: \nArmor: " << armorname << " +" << extrahp << "HP"
  << "\nWeapon: " << swordname << " +" << extradmg << "Dmg";}

 void save()
 {ofstream savefile("data.txt", ios::app);
  savefile << "\nHP: " << hp << "\nDmg: " << dmg << "\nGold: "
  << gold << "\n\nLevel: " << lvl << "\nEXP: " << exp << "/" << explimit
  << "\n\nEquipment: \nArmor: " << armorname << " +" << extrahp << "HP"
  << "\nWeapon: " << swordname << " +" << extradmg << "Dmg";
  cout <<"\n\n";
  savefile.close();}
};
account player;
vector<account> players;


class mob
{private: string mobname; int mobhp = 0; int mobdmg; int drop = 0; int xp = 0;
 public:

 void takedmg(int x)
 {mobhp -= x;}

 void lookformob()
 {if (mobhp > 0) {mobcheck = true;}
  else {mobcheck = false;}}

 void dodmg(account &targetplayer)
 {targetplayer.gethit(mobdmg);}

 void reward(account &target)
 {if (mobcheck == false && xp > 0) {target.level(xp);}}

 void golddrop(account &target)
 {if (mobcheck == false && drop > 0) {target.loot(drop);}}
  
 void generatemob()
 {if (intermediete == true)
   {int chance = rand() % 100 + 1;
   if (chance <= 5) {mobhp = 400; mobdmg = 80; mobname = "Demon";
   drop = 70; xp = 100;}
   else if (chance <= 25) {mobhp = 275; mobdmg = 35; mobname = "Orc";
   drop = 35; xp = 65;}
   else if (chance <= 45) {mobhp = 200; mobdmg = 50; mobname = "Goblin";
   drop = 45; xp = 50;}
   else {mobhp = 100; mobdmg = 10; mobname = "Slime"; drop = 10; xp = 20;}}
  else if (intermediete == false)
   {int chance = rand() % 100 + 1;
    if (chance <= 2) {mobhp = 400; mobdmg = 80; mobname = "Demon";
   drop = 70; xp = 100;}
   else if (chance <= 9) {mobhp = 275; mobdmg = 35; mobname = "Orc";
   drop = 35; xp = 65;}
   else if (chance <= 11) {mobhp = 200; mobdmg = 50; mobname = "Goblin";
   drop = 45; xp = 50;}
   else {mobhp = 100; mobdmg = 10; mobname = "Slime"; drop = 10; xp = 20;}}}

 void displaymob()
 {cout << "\n\n                          " << mobname <<
  "\n                         HP: " << mobhp 
  << "\n                         Dmg: " << mobdmg;}
  };
mob entity;


void account::hit(mob&target)
{target.takedmg(dmg + extradmg);}

void line()
{for (int i=0; i<58; i++)
{cout << "―" << flush;}}

void fullrefresh()
{system("clear"); refresh = false;}

void returntomainmenu()
{cout << "\nWould you like to return to main menu?\n1. Return\n2. Exit\nOption: ";
 cin >> returnoption; 
 if (returnoption == 1) {system("clear"); refresh = false;}
 else {system("clear");}}


int main(){
srand(time(0));
int option;
int mainoption;
bool logmenu = false;
string namecheck;
string passcheck;

while (logmenu == false)
{logmenu = true; line(); cout << "\n                ";
cout << "Text-based RPG game v1.0\n";
line(); cout << "\n\n1. Log in\n2. Sign up\nOption: "; cin >> mainoption;
if (mainoption == 1){cout << "\n\n Username: "; getline(cin >> ws,tempname);
cout << " Password: "; cin >> temppass;

ifstream readfile ("usernpass.txt");
while (getline(readfile, namecheck))
{getline(readfile, passcheck);
 if (namecheck == tempname && passcheck == temppass) {found = true; break;}}
 readfile.close();
 if (found == true) {loggedin = true;}
 else {cout << " Error please try again.\n"; system("clear"); logmenu = false;}}

else if (mainoption == 2)
{ofstream writefile ("usernpass.txt", ios::app);
 cout << "\n\n Username: "; getline(cin >> ws,tempname);
 cout << " Password: "; cin >> temppass; account();
 writefile << tempname << "\n" << temppass << "\n";
 system("clear"); loggedin = true; writefile.close();}found = false;}


while (refresh == false && loggedin == true){
refresh = true; entity.lookformob();
if (mobcheck == false) {entity.generatemob();}
line(); cout << "\n                ";
cout << "Text-based RPG game v1.0\n";
line(); cout << "\n\n"; player.display();
entity.displaymob(); cout << 
"\n﹏﹏﹏﹏﹏﹏﹏        ﹏﹏﹏﹏﹏          ﹏﹏﹏﹏﹏﹏﹏﹏﹏\n              ﹏﹏﹏﹏       ﹏﹏﹏﹏﹏﹏﹏﹏﹏﹏﹏﹏           ﹏﹏﹏﹏﹏﹏﹏﹏﹏     ﹏﹏﹏﹏﹏      ﹏﹏﹏﹏﹏﹏﹏﹏﹏﹏\n";
cout << "\n1. Attack\n2. Run\n3. Stats\n4. Shop\n5. Exit\nOption: "; cin >> option;
player.save();

// Attack
if (option == 1)
{player.hit(entity); entity.dodmg(player);
 entity.reward(player); entity.golddrop(player);
 player.check(); player.regen(); fullrefresh();}

// Run
else if (option == 2)
{player.tryrun(); this_thread::sleep_for(chrono::milliseconds(1500));
 if (ran == true) {entity.generatemob(); ran = false;} fullrefresh(); player.save();}

// Stats
else if (option == 3)
{line(); player.fulldisplay(); cout << "\n"; returntomainmenu();}

// Shop
else if (option == 4)
{line(); cout << "\nWeapons:\n1. Long sword     | +15 dmg   | 150 gold\n" <<
 "2. Great sword    | +25 dmg   | 350 gold\n\nArmors:\n" << 
 "3. Samurai Armor  | +80 hp    | 125 gold\n"
 << "4. Iron Armor     | +150 hp   | 300 gold\n5. Exit\n\nOption: "; cin >> selected;
 if (selected < 4 && selected > 0) {player.equipmentupd();} returntomainmenu(); player.save();}


// exit and invalid
else if (option >= 5 || option < 1)
{cout << "\n"; loggedin = false; refresh = false; logmenu = false;}
}}