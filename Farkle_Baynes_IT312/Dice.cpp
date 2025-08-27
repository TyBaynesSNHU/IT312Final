#include "Dice.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;
//Constructor(initializes all dice and ensures the locks are disengaged. Also seeds the RNG
Dice::Dice()
{
	for (int i = 0; i < 6; i++) {
		dice[i] = 0;
		locked[i] = false;
		lockableDie[i] = false;
	}

	//Reset counts
	for (int i = 0; i < 6; i++) {
		counts[i] = 0;
	}

	//Reset scoring
	points = 0;
	turnScore = 0;
	faceRemainder = 0;

	Farkle = false;

	srand(static_cast<unsigned int>(time(0)));
}


//Counts how many times each face value(1, 2, 3, etc.) appears.
void Dice::countDieFaceValues()
{
	//Reset all counts
	for (int i = 0; i < 7; i++) {
		counts[i] = 0;
	}
	//Count the dice face values(only unlocked die)
	for (int i = 0; i < 7; i++) {
		if (!locked[i]) {
			int faceValue = dice[i];
			if (faceValue >= 1 && faceValue <= 6) {
				counts[faceValue]++;
			}
		}
	}
	//Debugging print line
	//for (int face = 1; face <= 6; face++) {
	//	cout << "Face " << face << ": " << counts[face] << endl;
	//}
}


//Checks for Farkle occurance
void Dice::FarkleCheck()
{
	//Assume Farkle and let the alogrithm change that status:
	Farkle = true;
	//Reset lockableDie bool array
	for (int i = 0; i < 6; i++) {
		lockableDie[i] = false;
	}
	//Check for scorable die and marks them as lockable
	for (int i = 0; i < 6; i++) {
		if (!locked[i]) { // Only consider unlocked dice
			int value = dice[i];

			// Three-of-a-kind check
			if (counts[value] >= 3) {
				lockableDie[i] = true;
				Farkle = false;
			}
			// Single 1 or 5 check
			else if (value == 1 || value == 5) {
				lockableDie[i] = true;
				Farkle = false;
			}
		}
	}
}

void Dice::Scoring()
{
	faceRemainder = 0;
	if (Farkle == true) {
		turnScore = 0;
		points = 0;
		return;
		//No need to continue scoring during Farkle.
	}
	else {
		//Scoring system
		for (int face = 1; face <= 6; face++) {
			if (counts[face] >= 3) {
				lockableDie[face] = true;
				//Scoring for 1's
				if (face == 1) {
					points += 1000;
					faceRemainder = counts[face] - 3;
					if (faceRemainder >= 1) {
						if (faceRemainder == 3) {
							points += 1000;
						}
						else {
							points += faceRemainder * 100;
						}
					}
				}
				else {
					points += face * 100;
					faceRemainder = counts[face] - 3;
					if (faceRemainder >= 1) {
						if (faceRemainder == 3) {
							points += (faceRemainder * face) * 10;
						}
						if (faceRemainder < 3 && faceRemainder > 0) {
							if (face == 5) {
								points += (faceRemainder * face) * 10;
							}
						}
					}
				}
			}
			//Scoring for 1's and 5's that aren't three of a kind.
			else {
				if (face == 1) {
					points += counts[1] * 100;
				}
				if (face == 5) {
					points += counts[5] * 50;
				}
			}
		}
	}
	cout << "This roll is worth " << points << " points.\n";
	cout << "Current turn points: " << turnScore << endl;
	turnScore += points;
	points = 0;
}

//Unlocks all dice
void Dice::unlockAll()
{
	for (int i = 0; i < 6; i++) {
		locked[i] = false;
	}
}

void Dice::unlockIfAllLocked()
{
	bool allLocked = true;

	for (int i = 0; i < 6; i++) {
		if (!locked[i]) { // Found an unlocked die
			allLocked = false;
			break;
		}
	}

	if (allLocked) {
		cout << "\nAll dice are locked. Unlocking all dice for a fresh roll.\n";
		for (int i = 0; i < 6; i++) {
			locked[i] = false;
		}
	}
}

void Dice::displayDice()
{
	cout << "\nDice:\n";
	for (int i = 0; i < 6; i++) {
		cout << "Die " << i + 1 << ": " << dice[i];
		if (locked[i]) cout << " Locked";
		cout << "\n";
	}
	cout << "\n";
}

//Rolls the dice, then plays out several related functions
void Dice::diceRoll()
{
	unlockIfAllLocked();
	for (int i = 0; i < 6; i++) {
		if (!locked[i]) {
			dice[i] = (rand() % 6) + 1;
		}
	}
	countDieFaceValues();
	displayDice();
	FarkleCheck();
	Scoring();
}

//Allows the player to lock die but also ensures they lock at least one per round
void Dice::lockDice()
{
	bool lockedSomething = false; // tracks if player locked at least one die this turn

	cout << "Choose dice to lock (0 to stop): ";

	while (true) {
		int choice;

		// Attempt to read input
		if (!(cin >> choice)) {
			// Input failed (e.g., letter typed instead of number)
			cin.clear(); // clear error flag
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
			cout << "Invalid input. Please enter a number between 0 and 6.\n";
			continue;
		}

		// Out of range check
		if (choice < 0 || choice > 6) {
			cout << "Invalid choice. Please enter 0–6.\n";
			continue;
		}

		// 0 = stop
		if (choice == 0) {
			if (!lockedSomething) {
				cout << "You must lock at least one scorable die before stopping.\n";
				continue; // force them to pick something
			}
			break; // exit loop
		}

		// Convert to index
		int idx = choice - 1;

		// Only lock if scorable and not already locked
		if (lockableDie[idx] && !locked[idx]) {
			locked[idx] = true;
			lockedSomething = true;
			cout << "Locked die " << choice << "\n";
		}
		else if (locked[idx]) {
			cout << "Die " << choice << " is already locked.\n";
		}
		else {
			cout << "That die is not scorable this roll, cannot lock.\n";
		}
	}

}

void Dice::playTurn()
{
	turnScore = 0; // reset for this turn
	unlockAll();//Unlock all the dice for the turn
	//Initial roll
	diceRoll();

	//Farkle check
	if (Farkle) {
		cout << "Farkle! No points this turn.\n";
		turnScore = 0;
		return; //Immediate end of turn if Farkle on first roll
	}
	//Sets bool to true and resets it in the loop below
	bool continueRolling = true;

	//Forces player through the first lock die segment, then gives the option to end their turn and breaks the loop, setting continueRolling to false.
	while (continueRolling) {

		lockDice();
		cout << "Current turn score: " << turnScore << "\n";
		//Ask to continue rolling
		char again;
		while (true) {
			cout << "Roll again? (y/n): ";

			//Invalid input catch
			if (!(cin >> again)) {
				cin.clear(); //Clears error flag
				cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Discard bad input
				cout << "Invalid input. Please enter either 'y' or 'n'.\n";
				continue;
			}
			again = tolower(again);//Force to lower case
			if (again == 'y' || again == 'n') break;//Valid input detected, move on
			cout << "Invalid input. Please use 'y' or 'n'.";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');//Discard invalid input.
		}
		if (again == 'n') {
				break; //Valid. Player voluntarily quits.
			}
		//'y' is never "caught" but if it has made it this far it should keep looping until either Farkle or 'n' is done.
		//Roll again
		diceRoll();

		//Farkle check
		if (Farkle) {
			cout << "Farkle! No points this turn.\n";
			turnScore = 0;
			continueRolling = false;
			break; //End on Farkle
		}

	}
}
//Getter for turnScore variable
int Dice::getTurnScore()
{
	return turnScore;
}

//Getter for isFarkle bool
bool Dice::isFarkle()
{
	return Farkle;
}




