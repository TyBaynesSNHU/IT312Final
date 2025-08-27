//Tyler Baynes
//IT-312
//Farkle Final
//8/6/2025

//Farkle Dice Game
//minimum 2 players
//Goal: Be the highest scorer
// Scores are only counted if they are 1's, 5's or three-of-a-kind
// Rolls without a scoring die is called a farkle and no points are awarded that turn
// Once a player hits 10,000 points they trigger a final round where all OTHER players are given one last turn. After that, the game is over and winnder is determined.
// A player must obtain 1000 points in a single turn before they officially enter the match and accrue any points between turns.
//

#include "GamePlay.h"
#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;




int main() {
    GamePlay game;

    int choice;
    int numPlayers;//Variable for use in the play game code


    while (true) {
        cout << "Welcome to Farkle.\nPlease input a choice from the list below.\n";
        cout << "1: Play game\n2: View rules\n3: Quit\nChoice: ";

        //Input validation(error check)
        if (!(cin >> choice)) {
            cin.clear();//clears error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');//Discards bad input
            cout << "Invaild input. Please try again.\n\n";
            continue;
        }

        switch (choice) {
        case 1://Play game
            cout << "Enter number of players: ";

            if (!(cin >> numPlayers) || numPlayers < 2) {
                cin.clear();//Clears error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid number of players. Minimum is 2.\n";
                break;
            }

            game.playerSetUp(numPlayers);
            game.PlayGame();
            break;
        case 2://Show rules
        {
            //Open .txt rules file
            ifstream rulesFile("FarkleRules.txt");

            //Checks to ensure the file opened. If it failed it will 
            if (rulesFile.fail()) {
                cerr << "Error opening file" << endl;//cerr is the standard for error reporting
                exit(1);
            }

            string line;//Establishing a variable that will be written over repeatedly in the alogrithm below.
            //Grabs each line of text from the file, turns that value into a string and prints it out in the command prompt.
            while (getline(rulesFile, line)) {
                cout << line << "\n";
            }

            rulesFile.close();//Closes the rulesFile file.
            cout << "\n\n";
            system("pause");
            break;
        }

        case 3://Quit
            cout << "Exiting...";
            return 0;

        default:
            cout << "Not a valid option. Please try again.";
            break;
        }
    }


    return 0;
}