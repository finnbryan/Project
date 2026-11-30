/*********************************************
Finn Bryan, Grace Salazar, Jackson Luff
Project
Date Completed: October 4, 2026
Description: Project.
Version: 1.0
*********************************************/


#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <thread>
#include <chrono>
#include <windows.h>
#include <sstream>

using namespace std;

class Move{ 

    public:
    string name;
    string descriptor;
    int damage;
    int hitNumber;

};

class Player{

    public:
    string name;
    int hp;
    int level;
    int room;
    string inventory[20];
    int luck;


};

class Enemy{

    public:
    string name;
    int hp;
    int type;
    string art;


    Enemy()
    {
        name = "";
        hp = 0;
        type = 0;
    }

    Enemy(string n, int h, int t, string a)
    {
        name = n;
        hp = h;
        type = t;
        art = a;

    }

};

class Room{

    public:
    int number;
    bool explored;
    string description;
    Enemy roomEnemy;
    int north;
    int east;
    int south;
    int west;

    Room()
    {
        number = 0;
        explored = false;
        description = "";

        north = -1;
        east = -1;
        south = -1;
        west = -1;
    }

    Room(int num,
         string desc,
         int n,
         int e,
         int s,
         int w,
         Enemy enemy)
    {
        number = num;
        explored = false;
        description = desc;

        north = n;
        east = e;
        south = s;
        west = w;

        roomEnemy = enemy;
    }

};



void fight(Player&, Enemy&);
void roomStuff(Player&, Room&);
void movePlayer(Player& , Room[]);
void mapConstructor(Room rooms[]);
bool char_validation();
string playerChoice();
void mapDisplay(Room rooms[], Player& player);
Enemy getEnemy(string name);
void typewrite(const string &text, int delayMs);
int items(Player& player, bool& drank);
void weapondamage(int &sword, int &axe, int &spear, Player& player, Enemy& enemy);
void choice(Enemy& enemy, Player& player, bool& flee);
void centerText(string text, int width);
int getConsoleWidth();
void centerSlowPrint(string text, int delay, int width);
void slowCenterParagraph(string text, int delay, int lineWidth);


int main(){

    
    string input;
    Room rooms[25];
    mapConstructor(rooms);
    
    Player player;
    player.hp = 100;
    player.level = 1;
    player.room = 0;


    centerSlowPrint("Please enter your characters name: ", 20, getConsoleWidth());
    getline(cin, player.name);
    centerSlowPrint("You awaken in a damp dungeon, you must escape. There is a door to the south", 20, getConsoleWidth());

    while(true){

        roomStuff(player, rooms[player.room]);

        input = playerChoice();

        if(input == "E")
            movePlayer(player, rooms);

        else if(input == "L")
            slowCenterParagraph(rooms[player.room].description, 20, getConsoleWidth());
        
        else if(input == "M")
            mapDisplay(rooms, player);






    }

}




void fight(Player& player, Enemy& enemy){

    bool flee = false;
    
    

    do
    {
        stringstream ss(enemy.art);
        string line;

        while(getline(ss, line))
        {
            centerText(line, getConsoleWidth());
        }
        
        choice(enemy, player, flee);
        
        if(flee)
        {
            cout << "your may be cowardly but you know what fights to pick " << endl;
            break;
            
        }

        if(enemy.hp <= 0)
        {
            cout << enemy.name << " was defeated!\n";
            cout << "you gained experience" << endl;
            player.level += 1;
            cout << "your current level " << player.level << endl;
            break;
        }

        cout << enemy.name << " attacks back!\n";
        player.hp -= 5;

        cout << player.name << " HP: "
             << player.hp << endl;

        cout << enemy.name << " HP: "
             << enemy.hp << endl;

    }while(player.hp > 0 && enemy.hp > 0 && !flee);

    if(player.hp <= 0)
    {
        cout << "Game Over!\n";
        exit(0);
    }




}

void roomStuff(Player &player, Room &room){

    


    if(!room.explored)
    {
        slowCenterParagraph(room.description, 20, getConsoleWidth());

        if(room.roomEnemy.hp > 0)
        {
            centerSlowPrint("A",20,getConsoleWidth());
            centerSlowPrint(room.roomEnemy.name,20,getConsoleWidth());
            centerSlowPrint("appears!",20,getConsoleWidth());

            fight(player, room.roomEnemy);

            if(player.hp <= 0)
            {
                centerSlowPrint("Game over",20,getConsoleWidth());
                exit(0);
            }
        }

        room.explored = true;
    }


}

void mapConstructor(Room rooms[]){
    

    rooms[0] = Room(
    0,
    "You stand in the grand foyer. Dust hangs in the air like fog, illuminated by pale moonlight filtering through stained glass windows. A massive chandelier hangs overhead, swaying ever so slightly despite the still air. Torn portraits line the walls, their subjects scratched beyond recognition. The front door behind you refuses to budge no matter how hard you pull.",
    -1, 1, 4, -1,
    Enemy()
);

rooms[1] = Room(
    1,
    "The coat room is filled with decaying garments covered in thick layers of dust. Many of the coats appear strangely oversized, while others seem far too small to fit any human. The smell of mildew and damp wood permeates the room. Something rustles between the hanging fabrics whenever your back is turned.",
    -1, 2, -1, 0,
    Enemy()
);

rooms[2] = Room(
    2,
    "A lavish dining hall stretches before you. The table remains set as though guests were expected moments ago. Silverware gleams despite the decades of neglect. Rotten food covers golden plates, and every chair except one has been neatly pushed under the table. The lone exception sits at the far end as if someone recently stood up.",
    -1, 3, 6, 1,
    Enemy()
);

rooms[3] = Room(
    3,
    "The kitchen is a nightmare of spoiled food and rotting wood. Broken dishes litter the floor beneath shattered cabinets. An old icebox sits partially open, emitting a horrific smell. Thousands of tiny scrape marks cover the floorboards around it.",
    -1, -1, -1, 2,
    Enemy()
);

rooms[4] = Room(
    4,
    "A narrow hallway extends deeper into the manor. The wallpaper peels away in long strips revealing blackened wood beneath. Every few moments you swear you hear footsteps pacing just beyond the walls. The air here feels unnaturally cold.",
    0, 5, 8, -1,
    Enemy()
);

rooms[5] = Room(
    5,
    "This study once belonged to someone of great importance. Massive bookshelves line the walls from floor to ceiling, filled with journals and occult texts. A large desk is covered in maps, letters, and yellowing newspaper clippings describing disappearances in the surrounding town.",
    -1, 6, -1, 4,
    Enemy()
);

rooms[6] = Room(
    6,
    "Rows of towering bookshelves dominate the manor's library. The room is eerily silent despite the constant creaking elsewhere in the house. Several books lie open on the floor, their pages filled with warnings written in shaky handwriting. A dark stain snakes between the shelves.",
    2, 7, 10, 5,
    Enemy()
);

rooms[7] = Room(
    7,
    "Broken glass crunches beneath your feet in the conservatory. Dead plants twist around shattered pots and cracked marble statues. Vines have overtaken much of the room, crawling across walls and ceilings. Thick webs stretch between the overgrowth.",
    -1, -1, -1, 6,
    Enemy()
);

rooms[8] = Room(
    8,
    "You arrive at the foot of a grand staircase leading upward. Family portraits cover the walls. Every face has been carefully painted over except for one pale woman whose eyes seem fixed directly upon you.",
    4, 9, 12, -1,
    Enemy()
);

rooms[9] = Room(
    9,
    "The nursery has remained untouched for decades. Dust-covered toys are scattered across the floor. A wooden rocking horse slowly rocks back and forth despite the complete absence of wind. Faint laughter echoes in the distance.",
    -1, 10, -1, 8,
    Enemy()
);

rooms[10] = Room(
    10,
    "The ballroom was once magnificent. Moonlight pours through enormous windows and reflects off shattered mirrors. Torn curtains dance gently in the darkness. You can almost hear the faint sound of music and distant laughter.",
    6, 11, 14, 9,
    Enemy()
);

rooms[11] = Room(
    11,
    "A long gallery filled with statues stretches into shadow. Many statues appear unfinished, while others are disturbingly lifelike. Some seem to have changed position since you entered.",
    -1, -1, -1, 10,
    Enemy()
);

rooms[12] = Room(
    12,
    "The basement stairs descend into oppressive darkness. The smell of damp earth replaces the scent of dust. Strange claw marks score the walls, growing deeper as you move downward.",
    8, 13, -1, -1,
    Enemy()
);

rooms[13] = Room(
    13,
    "This chamber appears to have been used for rituals. Candles melted into the floor form massive circles of wax. Symbols are carved into every available surface. Fresh blood stains several of the markings despite their apparent age.",
    -1, 14, -1, 12,
    Enemy()
);

rooms[14] = Room(
    14,
    "A hidden chapel lies beneath the mansion. Wooden pews sit in neat rows facing a cracked altar. The room should provide comfort, yet an overwhelming sense of dread hangs over it. Black stains spread from beneath the altar like roots.",
    10, 15, -1, 13,
    Enemy()
);

rooms[15] = Room(
    15,
    "The doors swing open to reveal an enormous cathedral-like chamber hidden within the heart of the manor. Crimson curtains hang from vaulted ceilings impossibly high above. Moonlight streams through towering stained-glass windows depicting scenes of death and conquest. At the far end of the hall stands an obsidian throne upon a raised platform. Countless candles illuminate gilded coffins arranged along the walls. The scent of ancient perfume mingles with fresh blood. As you approach the throne, a tall figure slowly rises from the shadows. His pale skin reflects the candlelight like marble, and his crimson eyes fix upon you with quiet amusement. A black cape trails behind him as he descends the steps. The master of Blackwood Manor has been expecting your arrival.",
    -1, -1, -1, 14,
    Enemy()
);

    rooms[0].roomEnemy = getEnemy("Big Spider");


}

void movePlayer(Player& player, Room rooms[])
{
    string choice;
    cout << "There are doors to the: ";
    if(rooms[player.room].north > -1)
        cout << "North\t";
    if(rooms[player.room].east > -1)
        cout << "East\t";
    if(rooms[player.room].south > -1)
        cout << "South\t";
    if(rooms[player.room].west > -1)
        cout << "West\t";
    cout << "\nDirection (N/E/S/W): ";
    getline(cin,choice);

    choice = toupper(choice[0]);

    switch(choice[0])
    {
        case 'N':
            if(rooms[player.room].north != -1)
                player.room = rooms[player.room].north;
            break;

        case 'E':
            if(rooms[player.room].east != -1)
                player.room = rooms[player.room].east;
            break;

        case 'S':
            if(rooms[player.room].south != -1)
                player.room = rooms[player.room].south;
            break;

        case 'W':
            if(rooms[player.room].west != -1)
                player.room = rooms[player.room].west;
            break;

        default:
            cout << "Invalid direction!\n";
    }
}

bool char_validation(string c)
{

    bool valid = true;

    if(!(isalpha(c[0])) || !(c.size() == 1)){
        valid = false;
    }
    if(!valid){
        cout << "invalid input" << endl;
        return false;
    }
    return true;

}

string playerChoice(){
    string choice;
    bool valid = false;

    while(!valid){
        cout << "Would you like to: " << endl;
        cout << "[L]ook around \t" << "[E]xplore further\t" << "check [M]ap" << endl;

        getline(cin, choice);
        choice = toupper(choice[0]);

        if(choice =="E" || choice == "L" || choice == "M")
            valid = true;
        
        if(!valid)
            cout << "Invalid Input" << endl;

    }

    return choice;

}

void mapDisplay(Room room[],Player& player){
    
    cout << "Key:\n";
    cout << "P = player\n";
    cout << "X = explored\n";

    cout << " ----------------- " << endl;

    for(int i = 0; i < 16; i++){
        cout << " | ";
        if(player.room == i)
            cout << "P";
        else if(room[i].explored == true)
            cout << "X";
        else
            cout << " ";
        if(((i + 1) % 4) == 0){
            cout << " | " << endl;
            cout << " ----------------- " << endl;
        }

        
    }

}

Enemy getEnemy(string name){
    if(name == "Big Spider"){
        return Enemy(
            "Big Spider",
            20,
            1,
            "___________\n"
            "____/           \\____\n"
            " /    |           |    \\ \n"
            " /  ___|___________|___  \\\n"
            " /    |         |    \\ \n"
            " /   __|_________|__   \\ \n"
            " /    |. . .|    \\ \n"
            " |_____| \n"


        );
    }

    else if(name == "Ghost"){
        return Enemy(
            "Ghost",
            30,
            5,
            "###############\n"
            "#####################\n"
            "#########################\n"
            "###########################\n"
            "#############################\n"
            "###############################\n"
            "#################################\n"
            "#########    #########    #########\n"
            "#########    #########    #########\n"
            "#########    #########    #########\n"
            "###################################\n"
            "###################################\n"
            "###############    ################\n"
            "##############      ###############\n"
            "##############      ###############\n"
            "###############    ################\n"
            "###################################\n"
            "###################################\n"
            "###################################\n"
            "###################################\n"
            "###################################\n"
            "###################################\n"
            "###################################\n"
            "########### ########### ###########\n"
            "#########   #########   #########\n"
            "#######     #######     #######\n"
            "#####       #####       #####\n"
            "###         ###         ###\n"


        );
    }
    return Enemy();
}

void typewrite(const string &text, int delayMs)
{
    for (char c : text)
    {
        cout << c;
        this_thread :: sleep_for(chrono::milliseconds(delayMs));
    }
};

void weapondamage(int &sword, int &axe, int &spear, Player& player, Enemy& enemy)
{
    int criticalhit;
    bool critical = false;
    for(int i = 0; i < 1 + player.luck; i++)
    {
        criticalhit = rand() % 30;

        if(criticalhit == 0)
        {
            critical = true;
            cout << "Your feeling lethal today(your gonna hit a critical attack) " << endl;
            break;
            
        }
    }
        
    if(critical == true)
    {
        sword = 30 + player.level;
        axe = 40 + player.level;
        spear = 25 + player.level;
            
            
    }
    else
    {
        sword = 10 + player.level;
        axe = 15 + player.level;
        spear = 5 + player.level;

    }
}

int items(Player& player, bool& drank)
{
    
    if(drank == true)
    {
        player.luck += 15;
        
    }
    return player.luck;
}

void choice(Enemy& enemy, Player& player, bool& flee)
    {
        int sword, spear, axe, chance;
        char input;
        
        bool valid = false;
        bool escape = false;
        
        do
        {
            cout << "Will you [A]ttack/[D]odge/[F]lee/[I]tem/[R]isky Final attack/[G]ameplay logic: " << endl;
            cin >> input;
            if(input == 'A')
            {
                weapondamage(sword,axe,spear, player, enemy);
                cout << "Choose one of your current weapon " << endl;;
                cout << "[E]xcalibur" << endl;
                cout << "[A]xe" << endl;
                cout << "[S]pear" << endl;

                cin >> input;

                if(input == 'A')
                {
                    cout << player.name <<  " You swung A mean ATTACK at " << enemy.name << endl;
                    enemy.hp -= axe;
                    valid = true;
                
                }
                else if(input == 'E')
                {
                    cout << player.name << " The legendary sword made a slash at " << enemy.name  << endl;
                    enemy.hp -= sword;
                    valid = true;
                
                
                }
                else if (input == 'S')
                {
                    cout << player.name << " Careful you might poke " << enemy.name << " eye out " << endl;
                    enemy.hp -= spear;
                    valid = true;
                
                }
                else
                {
                    cout << " Invalid weapon choice " << endl;
                
                }
            

            }
            if(input == 'D')
            {
                escape = false;
                for(int i = 0; i < 1 + player.luck; i++)
                {
                    chance = rand() % 5;
                    if(chance == 0)
                    {
                        escape = true;
                        break;
                    }
                    
                }
                if(escape == true)
                {
                    cout << "you dodged and healed up" << endl;
                    player.hp += 10;
                    cout << player.name << "HP: " << endl;
                    valid = false;
                }
                else
                {
                    cout << "you failed to dodge but landed a small counter attack" << endl;
                    enemy.hp -= 5;
                    valid = true;
                }
                
            }

            if (input == 'F')
            {

                flee = true;
                valid = true;
                
                
                

            }

            if (input == 'I')
            {
                do
                {
                    cout << "would you like to [B]uy some potions or [U]se your own potion or [E]xit" << endl;
                    cin >> input;
                    
                    if(input == 'B')
                    {
                        cout << "[L]uck potion (1 level) or [E]xit" << endl;
                        cin >> input;
                            if (player.level >= 1)
                            {
                                if(input == 'L')
                                {
                                    bool drank = true;
                                    items(player, drank);

                                    cout << "youll be feeling extra lucky -merchant " << endl;
                                    player.level -= 1;
                                    cout << "-1 level " << "Your current level " << player.level << endl;
                                    cout << "you drank the potion " << endl;

                            
                                }
                                else
                                {
                                    
                                    input = 'E';
                                }
                            }
                            else
                            {
                                cout << "Your out of levels go out and kill a few beast" << endl;
                                cout << "your current level " << player.level << endl;
                                input = 'E';
                            }

                            
                        
                            if(input == 'U') //for inventory when someone makes it
                            {
                            
                            }
                        }
                        
                    }while(input != 'E');
                     
                cout << "you exited " << endl;
                continue;

            }

            if (input == 'G')
            {
                cout << "This is an overview of logic if you want to understand the game " << endl;
                cout << endl;

                cout << "Attack" << endl;
                cout << endl;
                cout << "Attack has base damage and can be amplified with your level" << endl;
                cout << "You can roll a critical hit on each weapon " << endl;
                cout << endl;

                cout << "Dodge" << endl;
                cout << endl;
                cout << "Dodge allows you to heal up and avoid taking damage " << endl;
                cout << "if your dodge fails you get a small counter attack " << endl;
                cout << endl;

                cout << "Flee" << endl;
                cout << endl;
                cout << "you value your life over anything" << endl;
                cout << "you can continue exploring without having battled " << endl;
                cout << endl;

                cout << "Items" << endl;
                cout << endl;
                cout << "your allowed to buy items with your levels or use items you have found" << endl;
                cout << endl;



                cout << "Risky Final Attack" << endl;
                cout << endl;
                cout << "This feature is a gamble you can do 200 damage if your lucky.  if you are unlucky you will get hit by an additional attack from the enemy" << endl;
                cout << "You can get lucky if your gamble fails.  For example you can fail the risky attack and then manage to dodge the additional attack " << endl;
                cout << endl;

                cout << "Luck Potion" << endl;
                cout << endl;
                cout << "if you use a luck potion it increase the amount of rolls you get for things involving dodges/critical hits/risky attacks" << endl;
                cout << endl;

                cout << endl;
                cout << "Thanks for checking this out" << endl;
                player.luck += 1; //secret mechanic 
                valid = false;
            }

            if (input == 'R')
            {
                
                escape = false;
                
                for(int i = 0; i < 1 + player.luck; i++)
                {
                    

                    chance = rand() % 50;
                    if(chance == 0)
                    {
                        escape = true;
                        break;
                    }
                    
                }

                if(escape == true)
                {
                    cout << "You Used up ALL your energy and vanquished the enemy" << endl;
                    enemy.hp -= 200;
                    valid = true;
                }
                else
                {
                    cout << "You made a risky mistake but I respect the guts " << endl;
                    cout << "due to your risk you left yourself wide open " << endl;
                    for(int i = 0; i < 1 + player.luck; i++)
                    {
                    chance = rand() % 10;
                            
                    if (chance == 4)
                    {
                        escape = true;
                        break;
                    }
                            
                }

                if (escape == true)
                {
                    cout << "consider yourself lucky you managed to narrowly escape that mean additional goblins attack " << endl;
                    cout << player.hp << endl;
                    valid = true;
                        
                            
                }
                else
                {
                    cout << enemy.name << " made an additional attack" << endl;
                    player.hp -= 20;
                    cout << player.name << " HP: " << player.hp << endl;
                    valid = true;
                }
            }
        }
            
    }while (!valid);
    cin.ignore();
        
        
        
}

void centerText(string text, int width)
{
    int spaces = (width - text.length()) / 2;

    for(int i = 0; i < spaces; i++)
    {
        cout << " ";
    }

    cout << text << endl;
}


int getConsoleWidth()
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(
        GetStdHandle(STD_OUTPUT_HANDLE),
        &csbi
    );

    return csbi.srWindow.Right - csbi.srWindow.Left + 1;
}

void centerSlowPrint(string text, int delay = 20, int width = 80)
{
    int spaces = (width - text.length()) / 2;

    for(int i = 0; i < spaces; i++)
    {
        cout << " ";
    }

    for(char c : text)
    {
        cout << c << flush;
        this_thread::sleep_for(
            chrono::milliseconds(delay)
        );
    }

    cout << endl;
}

void slowCenterParagraph(string text, int delay = 20, int lineWidth = 60)
{
    stringstream ss(text);
    string word;
    string line;

    int consoleWidth = getConsoleWidth();

    while(ss >> word)
    {
        if(line.length() + word.length() + 1 > lineWidth)
        {
            int padding =
                (consoleWidth - line.length()) / 2;

            cout << string(max(0, padding), ' ');

            for(char c : line)
            {
                cout << c << flush;
                this_thread::sleep_for(
                    chrono::milliseconds(delay)
                );
            }

            cout << endl;

            line = word;
        }
        else
        {
            if(!line.empty())
                line += " ";

            line += word;
        }
    }

    if(!line.empty())
    {
        int padding =
            (consoleWidth - line.length()) / 2;

        cout << string(max(0, padding), ' ');

        for(char c : line)
        {
            cout << c << flush;
            this_thread::sleep_for(
                chrono::milliseconds(delay)
            );
        }

        cout << endl;
    }
}

