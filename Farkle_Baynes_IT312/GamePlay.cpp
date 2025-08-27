#include "GamePlay.h"
#include "Dice.h"
#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

//Constructors

//Getter for the inGame bool. This is what determines if a player made that initial 1000 points to "enter" the game
bool GamePlay::isInGame()
{
	return inGame;
}

//Checks for the final round bool after a player made it to the winning 10,000 points
bool GamePlay::checkForFinalRound()
{
    return players[currentPlayerIndex].totalScore >= winningScore;
}

//Initiates the next player's turn
void GamePlay::nextTurn()
{
    currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
}

//Game over function. After a winner is made.
bool GamePlay::gameOver()
{
    for (auto& p : players) {
        if (p.totalScore >= winningScore) {
            return true;
        }
    }
    return false;
}

//Function to determine the winner
void GamePlay::winner()
{
    Player* winner = &players[0];
    for (auto& p : players) {
        if (p.totalScore > winner->totalScore) {
            winner = &p;
        }
    }
    cout << "\nWinner is " << winner->name
        << " with " << winner->totalScore << " points!\n";
}

//Creates the player name array
void GamePlay::playerSetUp(int numPlayers)
{
    players.clear();
    for (int i = 0; i < numPlayers; i++) {
        Player p;
        cout << "Enter name for Player " << i + 1 << ": ";
        cin >> p.name;
        players.push_back(p);
    }
}

//Main gameplay loop
void GamePlay::PlayGame()
{
    while (true) {
        Player& currentPlayer = players[currentPlayerIndex];
        cout << "\n=== " << currentPlayer.name << "'s turn ===\n";

        Dice turn;
        turn.playTurn();

        int turnPoints = turn.getTurnScore();

        // Enter-the-game rule. Players can't keep their turn score if they do not enter the match with 1000 points in a single turn
        if (!currentPlayer.inGame) {
            if (turnPoints >= 1000) {
                currentPlayer.inGame = true;
                currentPlayer.totalScore += turnPoints;
                cout << "\n" << currentPlayer.name << " is now in the game with "
                    << turnPoints << " points!\n";
            }
            else {
                cout << currentPlayer.name
                    << " did not enter the game. Needs 1000 points in a single turn.\n";
            }
        }
        else {
            currentPlayer.totalScore += turnPoints;
        }

        cout << currentPlayer.name << "'s total score: "
            << currentPlayer.totalScore << "\n";

        // Check if we should trigger final round
        if (!finalRound && checkForFinalRound()) {
            finalRound = true;
            finalRoundStarterIndex = currentPlayerIndex;
            cout << "\n*** FINAL ROUND HAS STARTED! ***\n";
        }

        // Sets finalRoundStarterIndex to mark who initiated the final round, then when all other players have gone, and we get back to starter, it ends.
        if (finalRound) {
            if (currentPlayerIndex == (finalRoundStarterIndex + players.size() - 1) % players.size()) {
                break;
         }
        }

        nextTurn();
    }
    //Making it here means the game has ended and we can declare a winner
    winner();
}
