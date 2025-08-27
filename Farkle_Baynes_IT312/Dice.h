#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

class Dice
{
private:
	//Variables
	bool locked[6];//Array tracking which die are locked
	bool lockableDie[6];//This actively monitors which dice can be locked in a turn.
	int dice[6];//Dice
	int counts[7];//This counts the dice. Array of 7 gave best results since it indexes at 0 and we need it to go to 6
	bool Farkle;//Bool for the Farkle calls
	int points, turnScore, faceRemainder;

	//Helpers
	void countDieFaceValues();//Counts the individual number of times each face appears(used to catch 3 or six of a kind
	void FarkleCheck();//Checks for Farkle and removes points if so
	void Scoring();//Does all the score tracking and adding
	void unlockAll();//Unlocks the dice between turns or after all dice are locked.
	void unlockIfAllLocked();//Forces a reroll if all dice are locked
	void displayDice();//Shows the player what they rolled.

public:
	//Constructor
	Dice();
	//Functions
	void diceRoll();//Rolls the dice
	void lockDice();//Function to choose what dice to lock
	void playTurn();//Turn loop
	int getTurnScore();//Getter for turn score

	//Getter
	bool isFarkle();//Getter for Farkle bool

};