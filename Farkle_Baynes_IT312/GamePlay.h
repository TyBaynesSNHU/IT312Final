#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Player {
	string name;
	int totalScore = 0;
	bool inGame = false;//Players must score 1000 points in a round before they enter the game and accrue future points.
};


class GamePlay
{
private:
	//Variables
	bool inGame;
	vector<Player> players;
	int currentPlayerIndex = 0;
	int winningScore = 10000;
	bool finalRound = false;
	int finalRoundStarterIndex = -1;

	//Getters
	bool isInGame();
	bool checkForFinalRound();
	//Helpers
	void nextTurn();
	bool gameOver();
	void winner();//Declares the winner

public:
	
	void playerSetUp(int numPlayers);//Creates players array
	void PlayGame();//Game loop
};

