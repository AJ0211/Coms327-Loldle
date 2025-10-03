#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <random>
#include <cmath>
#include <cstring>
#include <string>
#include <unistd.h>
#include <ncurses.h>
#include <algorithm>

#define CORRECT 1
#define WRONG 2
#define PARTIAL 3

using namespace std;

class champions{
    public:
        int id;
        string name;
        string gender;
        string position;
        string position2;
        string species;
        string resource;
        string rangeType;
        string region;
        int releaseYear;
        bool guessed;
};

class items{
    public:
        int id;
        string name;
        int cost;
        int combineCost;
        string primaryStat;
        string secondaryStat;
        string onHit;
        string crit;
        string builtFirst;
        bool guessed;
};

vector<champions> champData;
vector<items> itemData;

vector<champions> guessedChamps;
vector<items> guessedItems;


void printCorrect(string input, int count, int next, int randChampIndex, WINDOW *champ, bool guessed, bool correct){
    if(!guessed && !correct){
        mvwprintw(champ, 4, 5, "incorrect! try again:                 ");
        mvwprintw(champ, 5, 5, "the champ you guessed:");
        usleep(500000);
    }
    mvwprintw(champ, next, 5, "%s", guessedChamps[count].name.c_str());
    wrefresh(champ);
    refresh();
    //gender correct
    if(guessedChamps[count].gender == champData[randChampIndex].gender){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 19,"%s", guessedChamps[count].gender.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //gender incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 19,"%s", guessedChamps[count].gender.c_str());
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //position correct
    if(guessedChamps[count].position == champData[randChampIndex].position){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 31,"%s", guessedChamps[count].position.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //position incorrect
    else{
        if(guessedChamps[count].position == champData[randChampIndex].position || guessedChamps[count].position2 == champData[randChampIndex].position && guessedChamps[count].position2 != "na"){
            wattron(champ, COLOR_PAIR(PARTIAL));
            mvwprintw(champ, next, 31,"%s, %s", guessedChamps[count].position.c_str(), guessedChamps[count].position2.c_str());
            wattroff(champ, COLOR_PAIR(PARTIAL));
            wrefresh(champ);
            refresh();
            if(!guessed)
            usleep(500000);
        }
        else{
            wattron(champ, COLOR_PAIR(WRONG));
            mvwprintw(champ, next, 31,"%s", guessedChamps[count].position.c_str());
            wattroff(champ, COLOR_PAIR(WRONG));
            wrefresh(champ);
            refresh();
            if(!guessed)
                usleep(500000);
            }
    }

    //species correct
    if(guessedChamps[count].species == champData[randChampIndex].species){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 45,"%s", guessedChamps[count].species.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //species incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 45,"%s", guessedChamps[count].species.c_str());
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //resource correct
    if(guessedChamps[count].resource == champData[randChampIndex].resource){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 58,"%s", guessedChamps[count].resource.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //resource incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 58,"%s", guessedChamps[count].resource.c_str());
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //range type correct
    if(guessedChamps[count].rangeType == champData[randChampIndex].rangeType){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 72,"%s", guessedChamps[count].rangeType.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //range type incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 72,"%s", guessedChamps[count].rangeType.c_str());
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //region correct
    if(guessedChamps[count].region == champData[randChampIndex].region){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 88,"%s", guessedChamps[count].region.c_str());
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //region incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 88,"%s", guessedChamps[count].region.c_str());
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //release year correct
    if(guessedChamps[count].releaseYear == champData[randChampIndex].releaseYear){
        wattron(champ, COLOR_PAIR(CORRECT));
        mvwprintw(champ, next, 100,"%d", guessedChamps[count].releaseYear);
        wattroff(champ, COLOR_PAIR(CORRECT));
        wrefresh(champ);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //release year incorrect
    else{
        wattron(champ, COLOR_PAIR(WRONG));
        mvwprintw(champ, next, 100,"%d", guessedChamps[count].releaseYear);
        if(guessedChamps[count].releaseYear < champData[randChampIndex].releaseYear){
            mvwprintw(champ, next, 105,"^");
        }
        else{
            mvwprintw(champ, next, 105,"v");
        }
        wattroff(champ, COLOR_PAIR(WRONG));
        wrefresh(champ);
        refresh();
        if(!guessed)
            usleep(500000);
    }


    mvwprintw(champ, 4, 5, "                                              ");
    mvwprintw(champ, 5, 5, "                                              ");
    move(4,5);
    wrefresh(champ);
    refresh();
}

void printCorrectItem(string input, int count, int next, int randItemIndex, WINDOW *item, bool guessed, bool correct){
    if(!guessed && !correct){
        mvwprintw(item, 4, 5, "incorrect! try again:");
        mvwprintw(item, 5, 5, "the item you guessed:");
        usleep(500000);
    }
    if(guessedItems[count].name == "blade of the ruined king")
        mvwprintw(item, next, 5, "BORK");
    else if(guessedItems[count].name == "lord dominiks regards")
        mvwprintw(item, next, 5, "LDR");
    else if(guessedItems[count].name== "maw of malmortius")
        mvwprintw(item, next, 5, "MAW");
    else
        mvwprintw(item, next, 5, "%s", guessedItems[count].name.c_str());
    wrefresh(item);
    refresh();
    //cost correct
    if(guessedItems[count].cost == itemData[randItemIndex].cost){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 24,"%d", guessedItems[count].cost);
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //cost incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 24,"%d", guessedItems[count].cost);
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    // //combine cost correct
    if(guessedItems[count].combineCost == itemData[randItemIndex].combineCost){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 34,"%d", guessedItems[count].combineCost);
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //combine cost incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 34,"%d", guessedItems[count].combineCost);
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //primary stat correct
    if(guessedItems[count].primaryStat == itemData[randItemIndex].primaryStat.c_str()){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 52,"%s", guessedItems[count].primaryStat.c_str());
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //primary stat incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 52,"%s", guessedItems[count].primaryStat.c_str());
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //secondary stat correct
    if(guessedItems[count].secondaryStat == itemData[randItemIndex].secondaryStat){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 70,"%s", guessedItems[count].secondaryStat.c_str());
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //secondary stat incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 70,"%s", guessedItems[count].secondaryStat.c_str());
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //on hit correct
    if(guessedItems[count].onHit == itemData[randItemIndex].onHit){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 90,"%s", guessedItems[count].onHit.c_str());
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //on hit incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 90,"%s", guessedItems[count].onHit.c_str());
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //crit correct
    if(guessedItems[count].crit == itemData[randItemIndex].crit){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 102,"%s", guessedItems[count].crit.c_str());
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //crit incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 102,"%s", guessedItems[count].crit.c_str());
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }

    //built first correct
    if(guessedItems[count].builtFirst == itemData[randItemIndex].builtFirst){
        wattron(item, COLOR_PAIR(CORRECT));
        mvwprintw(item, next, 112,"%s", guessedItems[count].builtFirst.c_str());
        wattroff(item, COLOR_PAIR(CORRECT));
        wrefresh(item);
        refresh();
        if(!guessed || correct)
            usleep(500000);
    }
    //built first incorrect
    else{
        wattron(item, COLOR_PAIR(WRONG));
        mvwprintw(item, next, 112,"%s", guessedItems[count].builtFirst.c_str());
        wattroff(item, COLOR_PAIR(WRONG));
        wrefresh(item);
        refresh();
        if(!guessed)
            usleep(500000);
    }



    mvwprintw(item, 4, 5, "                                              ");
    mvwprintw(item, 5, 5, "                                              ");
    move(4,5);
    wrefresh(item);
    refresh();
}


int main(int argc, char *argv[]) {
    srand(time(NULL));
    ifstream cfile("champions.txt");
    if (!cfile) {
        cfile.close();
        const char* home = getenv("HOME");
        if (home == nullptr) {
            cerr << "HOME variable not found!" << endl;
            return 1;
        }
    }

    string firstLine;
    getline(cfile, firstLine);
    string scanner;
    while (!cfile.eof()) {
        champions champ;

        //id
        getline(cfile, scanner, ',');
        champ.id = stoi(scanner);

        //name
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.name = scanner;

        //gender
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.gender = scanner;

        //position
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.position = scanner;

        //position2
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.position2 = scanner;

        //species
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.species = scanner;

        //resource
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.resource = scanner;

        //rangeType
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.rangeType = scanner;

        //region
        getline(cfile, scanner, ' ');
        getline(cfile, scanner, ',');
        champ.region = scanner;

        //releaseYear
        getline(cfile, scanner, ' ');
        getline(cfile, scanner);
        champ.releaseYear = stoi(scanner);

        champData.push_back(champ);

        if (cfile.peek() == '\n') {
            break;
        }
        
    }
    cfile.close();

    ifstream ifile("items.txt");
    if (!ifile) {
        ifile.close();
        const char* home = getenv("HOME");
        if (home == nullptr) {
            cerr << "HOME variable not found!" << endl;
            return 1;
        }
    }

    firstLine.clear();
    getline(ifile, firstLine);
    scanner.clear();

    while (!ifile.eof()) {
        items item;

        //id
        getline(ifile, scanner, ',');
        item.id = stoi(scanner);

        //name
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.name = scanner;

        //cost
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.cost = stoi(scanner);

        //combineCost
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.combineCost = stoi(scanner);

        //primaryStat
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.primaryStat = scanner;

        //secondaryStat
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.secondaryStat = scanner;

        //onHit
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.onHit = scanner;

        //crit
        getline(ifile, scanner, ' ');
        getline(ifile, scanner, ',');
        item.crit = scanner;

        //builtFirst
        getline(ifile, scanner, ' ');
        getline(ifile, scanner);
        item.builtFirst = scanner;

        itemData.push_back(item);

        if (ifile.peek() == '\n') {
            break;
        }
    }
    ifile.close();

    //usleep(10000);
    initscr();
    cbreak();
    noecho();
    start_color();
    keypad(stdscr, TRUE);
    init_pair(CORRECT, COLOR_GREEN, COLOR_BLACK);
    init_pair(WRONG, COLOR_RED, COLOR_BLACK);
    init_pair(PARTIAL, COLOR_YELLOW, COLOR_BLACK);

    WINDOW *win = newwin(28, 140, 0, 0);
    wrefresh(win);
    refresh();

    char userInput;
    while(userInput != 'q'){
        mvwprintw(win, 9, 45, "1 - guess the champion (a-e) in under 10 guesses");
        mvwprintw(win, 11, 45, "2 - guess the adc item in under 10 guesses");
        mvwprintw(win, 13, 45, "q - quit");
        box(win, 0, 0);
        wrefresh(win);
        refresh();

        char userInput = getch();
        while(userInput != '1' && userInput != '2'){
            userInput = getch();
            if(userInput == 'q'){
                exit(0);
            }
        }
        int baseRow = 7;
        int index = 0;
        int count = 0;
        int startingRow = 0;
        int listSize = 0;
        bool valid;
        bool correct;
        char input[14];
        int inputIndex;
        int next;
        //champion guess
        if(userInput == '1'){
            valid = false;
            correct = false;
            int randChampIndex = rand()%champData.size();
            //int randChampIndex = 10;
            inputIndex;
            next = 7;
            
            echo();
            WINDOW *champ = newwin(28, 130, 0, 0);
            box(champ, 0, 0);
            mvwprintw(champ, 3, 5, "guess a champion");
            move(4,5);
            wrefresh(champ);
            refresh();

            mvwprintw(champ, 6, 5, "name:");
            mvwprintw(champ, 6, 19, "gender:");
            mvwprintw(champ, 6, 31, "position:");
            mvwprintw(champ, 6, 45, "species:");
            mvwprintw(champ, 6, 58, "resource:");
            mvwprintw(champ, 6, 72, "range type:");
            mvwprintw(champ, 6, 88, "region:");
            mvwprintw(champ, 6, 100, "release year:");
            wrefresh(champ);
            refresh();
            wrefresh(champ);
            refresh();

            while(!valid){
                getstr(input);
                if(strcmp(input, "q") == 0){
                    delwin(champ);
                    correct = true;
                    refresh();
                    break;
                }
                for(int i = 0; i < 14; i++){
                    input[i] = tolower(input[i]);
                }
                for(int i = 0; i < champData.size(); i++){
                    if(strcmp(input, champData[i].name.c_str()) == 0){
                        champions guessed;
                        inputIndex = champData[i].id;
                        guessed.id = champData[i].id;
                        guessed.name = champData[i].name;
                        guessed.gender = champData[i].gender;
                        guessed.position = champData[i].position;
                        guessed.position2 = champData[i].position2;
                        guessed.species = champData[i].species;
                        guessed.resource = champData[i].resource;
                        guessed.rangeType = champData[i].rangeType;
                        guessed.region = champData[i].region;
                        guessed.releaseYear = champData[i].releaseYear;
                        guessedChamps.push_back(guessed);
                        champData[i].guessed = true;
                        valid = true;
                        index++;
                        listSize++;
                        break;
                    }
                }
                if(!valid){
                    mvwprintw(champ, 4, 5, "invalid answer!");
                    wrefresh(champ);
                    refresh();
                    usleep(1000000);
                    mvwprintw(champ, 4, 5, "                              ");
                    move(4,5);
                    wrefresh(champ);
                    refresh();
                    strcpy(input, "");
                }
            }


            while(!correct){
                if(strcmp(input, champData[randChampIndex].name.c_str()) == 0){
                    printCorrect(input, count, next, randChampIndex, champ, false, true);
                    mvwprintw(champ, 5, 5, "correct!");
                    wrefresh(champ);
                    refresh();
                    usleep(500000);
                    delwin(champ);
                    refresh();
                    correct = true;
                    for(int i = 0; i < champData.size() - 1; i++){
                        champData[i].guessed = false;
                    }
                    guessedChamps.clear();
                    break;
                }
                //wrong guess
                else{
                    
                    printCorrect(input, count, next, randChampIndex, champ, false, false);
                    valid = false;
                    while(!valid){
                        getstr(input);
                        for(int i = 0; i < 14; i++){
                            input[i] = tolower(input[i]);
                        }
                        if(strcmp(input, "q") == 0){
                            delwin(champ);
                            correct = true;
                            refresh();
                            break;
                        }
                        for(int i = 0; i < champData.size(); i++){
                            if(strcmp(input, champData[i].name.c_str()) == 0){
                                if(champData[i].guessed != true){
                                    for (int i = guessedChamps.size() - 1; i >= 0; --i) {
                                        int reverseIndex = guessedChamps.size() - 1 - i;
                                        mvwprintw(champ, 7, 5, "                                                                                                               ");
                                        mvwprintw(champ, next + (reverseIndex * 2) + 1, 5, "                                                                                                               ");
                                        mvwprintw(champ, next + (reverseIndex * 2) + 2, 5, "                                                                                                               ");
                                        printCorrect(guessedChamps[i].name.c_str(), i, next + (reverseIndex * 2) + 2, randChampIndex, champ, true, false);
                                    }
                                    champions guessed;
                                    inputIndex = champData[i].id;
                                    guessed.id = champData[i].id;
                                    guessed.name = champData[i].name;
                                    guessed.gender = champData[i].gender;
                                    guessed.position = champData[i].position;
                                    guessed.position2 = champData[i].position2;
                                    guessed.species = champData[i].species;
                                    guessed.resource = champData[i].resource;
                                    guessed.rangeType = champData[i].rangeType;
                                    guessed.region = champData[i].region;
                                    guessed.releaseYear = champData[i].releaseYear;
                                    guessedChamps.push_back(guessed);
                                    champData[i].guessed = true;
                                    valid = true;
                                    //next+=2;
                                    count++;
                                    if(count >= 10){
                                        mvwprintw(champ, 4, 5, "you lost!");
                                        wrefresh(champ);
                                        refresh();
                                        usleep(500000);
                                        delwin(champ);
                                        refresh();
                                        correct = true;
                                        for(int i = 0; i < champData.size(); i++){
                                            champData[i].guessed = false;
                                        }
                                        guessedChamps.clear();
                                        break;
                                    }
                                    listSize++;
                                    // for(int i = 0; i < guessedChamps.size() - 1; i++){
                                    //     mvwprintw(champ, 7, 5, "                                                                                                               ");
                                    //     printCorrect(guessedChamps[i].name.c_str(), i, next + ((guessedChamps.size() - 1 - i) * 2) + 2, randChampIndex, champ, true, false);
                                    // }
                                    break;
                                }
                            }
                        }
                        if(!valid){
                            mvwprintw(champ, 4, 5, "invalid answer!");
                            wrefresh(champ);
                            refresh();
                            usleep(500000);
                            mvwprintw(champ, 4, 5, "                              ");
                            move(4,5);
                            wrefresh(champ);
                            refresh();
                            strcpy(input, "");
                        }
                    }
                }
            }
        }
        if(userInput == '2'){
            valid = false;
            correct = false;
            int randItemIndex = rand()%itemData.size();
            //int randItemIndex = 0;
            char input[25];
            inputIndex;
            next = 7;
            count = 0;
            
            echo();
            WINDOW *item = newwin(28, 140, 0, 0);
            box(item, 0, 0);
            mvwprintw(item, 3, 5, "guess a item");
            move(4,5);
            wrefresh(item);
            refresh();

            mvwprintw(item, 6, 5, "name:");
            mvwprintw(item, 6, 24, "cost:");
            mvwprintw(item, 6, 34, "combine cost:");
            mvwprintw(item, 6, 52, "primary stat:");
            mvwprintw(item, 6, 70, "secondary stat:");
            mvwprintw(item, 6, 90, "on hit:");
            mvwprintw(item, 6, 102, "crit:");
            mvwprintw(item, 6, 112, "built first:");
            wrefresh(item);
            refresh();
            wrefresh(item);
            refresh();

            while(!valid){
                getstr(input);
                if(strcmp(input, "q") == 0){
                    delwin(item);
                    correct = true;
                    refresh();
                    break;
                }
                for(int i = 0; i < 25; i++){
                    input[i] = tolower(input[i]);
                }
                for(int i = 0; i < itemData.size(); i++){
                    if(strcmp(input, itemData[i].name.c_str()) == 0){
                        items guessed;
                        inputIndex = itemData[i].id;

                        guessed.id = itemData[i].id;
                        guessed.name = itemData[i].name;
                        guessed.cost = itemData[i].cost;
                        guessed.combineCost = itemData[i].combineCost;
                        guessed.primaryStat = itemData[i].primaryStat;
                        guessed.secondaryStat = itemData[i].secondaryStat;
                        guessed.onHit = itemData[i].onHit;
                        guessed.crit = itemData[i].crit;
                        guessed.builtFirst = itemData[i].builtFirst;
                        guessedItems.push_back(guessed);
                        itemData[i].guessed = true;
                        valid = true;
                        index++;
                        listSize++;
                        break;
                    }
                }
                if(!valid){
                    mvwprintw(item, 4, 5, "invalid answer!");
                    wrefresh(item);
                    refresh();
                    usleep(1000000);
                    mvwprintw(item, 4, 5, "                              ");
                    move(4,5);
                    wrefresh(item);
                    refresh();
                    strcpy(input, "");
                }
            }
            while(!correct){
                if(strcmp(input, itemData[randItemIndex].name.c_str()) == 0){
                    printCorrectItem(input, count, next, randItemIndex, item, false, true);
                    mvwprintw(item, 5, 5, "correct!");
                    wrefresh(item);
                    refresh();
                    usleep(500000);
                    delwin(item);
                    refresh();
                    correct = true;
                    for(int i = 0; i < itemData.size() - 1; i++){
                        itemData[i].guessed = false;
                    }
                    guessedItems.clear();
                    break;
                }
                else{
                    printCorrectItem(input, count, next, randItemIndex, item, false, false);
                    valid = false;
                    while(!valid){
                        getstr(input);
                        for(int i = 0; i < 25; i++){
                            input[i] = tolower(input[i]);
                        }
                        if(strcmp(input, "q") == 0){
                            delwin(item);
                            correct = true;
                            refresh();
                            break;
                        }
                        for(int i = 0; i < itemData.size(); i++){
                            if(strcmp(input, itemData[i].name.c_str()) == 0){
                                if(itemData[i].guessed != true){
                                    for (int i = guessedItems.size() - 1; i >= 0; --i) {
                                        int reverseIndex = guessedItems.size() - 1 - i;
                                        mvwprintw(item, 7, 5, "                                                                                                               ");
                                        mvwprintw(item, next + (reverseIndex * 2) + 1, 5, "                                                                                                               ");
                                        mvwprintw(item, next + (reverseIndex * 2) + 2, 5, "                                                                                                               ");
                                        printCorrectItem(guessedItems[i].name.c_str(), i, next + (reverseIndex * 2) + 2, randItemIndex, item, true, false);
                                    }
                                    items guessed;
                                    guessed.id = itemData[i].id;
                                    guessed.name = itemData[i].name;
                                    guessed.cost = itemData[i].cost;
                                    guessed.combineCost = itemData[i].combineCost;
                                    guessed.primaryStat = itemData[i].primaryStat;
                                    guessed.secondaryStat = itemData[i].secondaryStat;
                                    guessed.onHit = itemData[i].onHit;
                                    guessed.crit = itemData[i].crit;
                                    guessed.builtFirst = itemData[i].builtFirst;
                                    guessedItems.push_back(guessed);
                                    itemData[i].guessed = true;
                                    valid = true;
                                    //next+=2;
                                    count++;
                                    if(count >= 10){
                                        mvwprintw(item, 4, 5, "you lost!");
                                        wrefresh(item);
                                        refresh();
                                        usleep(500000);
                                        delwin(item);
                                        refresh();
                                        correct = true;
                                        for(int i = 0; i < itemData.size(); i++){
                                            itemData[i].guessed = false;
                                        }
                                        guessedItems.clear();
                                        break;
                                    }
                                    listSize++;
                                    // for(int i = 0; i < guessedChamps.size() - 1; i++){
                                    //     mvwprintw(champ, 7, 5, "                                                                                                               ");
                                    //     printCorrect(guessedChamps[i].name.c_str(), i, next + ((guessedChamps.size() - 1 - i) * 2) + 2, randChampIndex, champ, true, false);
                                    // }
                                    break;
                                }
                            }
                        }
                        if(!valid){
                            mvwprintw(item, 4, 5, "invalid answer!");
                            wrefresh(item);
                            refresh();
                            usleep(500000);
                            mvwprintw(item, 4, 5, "                              ");
                            move(4,5);
                            wrefresh(item);
                            refresh();
                            strcpy(input, "");
                        }
                    }
                }
            }
        }
    }
    delwin(win);
    endwin();
    return 0;
}