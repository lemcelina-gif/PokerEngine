#include "BettingRound.h"
#include <algorithm>
#include <iostream>

void bettingRound (std::vector<Player>& players, int& pot, int startPlayer, int highestBet, int numberofPlayers){

    bool bettingRoundFinished = false;
    int currentPlayer = startPlayer;

    while (!bettingRoundFinished) {
        Player& player = players[currentPlayer];
            if (!player.folded && !player.allIn) {
                int toCall = highestBet - player.currentBet;
            PlayerAction action;
            if (toCall == 0) {
                action = CHECK;
            }
            else {
                action = CALL;
            }
            switch (action) {
                case FOLD:
                    player.folded = true;
                    player.hasActed = true;
                    break;
                case CHECK:
                    if (toCall == 0) {
                        player.hasActed = true;
                    }
                    else{
                        std::cout << "Not allowed" << std::endl;
                        player.folded = true;
                        player.hasActed = true;
                    }
                    break;
                case CALL:
                    if (toCall > 0) {
                        int amount = std::min(toCall, player.chips);
                        player.chips -= amount;
                        player.currentBet += amount;
                        player.totalBet += amount;
                        pot += amount;
                        if (player.chips == 0) {
                            player.allIn = true;
                        }
                        player.hasActed = true;
                    }
                    break;
                case RAISE:
                    int raiseTO;
                    if (currentPlayer == startPlayer) {
                    raiseTO = 300;
                    }
                    else {
                    raiseTO = 600;
                    }
                    int raiseAmount = raiseTO - player.currentBet;
                    if (raiseAmount <= player.chips && raiseAmount > 0 && raiseTO > highestBet){
                    player.chips -= raiseAmount;
                    player.totalBet += raiseAmount;
                    pot += raiseAmount;
                    player.currentBet += raiseAmount;
                    highestBet = raiseTO;
                        if (player.chips == 0) {
                            player.allIn = true;
                        }
                        player.hasActed = true;
                            for (int k = 0; k < numberofPlayers; ++k) {
                                if (k != currentPlayer && !players[k].folded && !players[k].allIn) {
                                players[k].hasActed = false; 
                                }
                            }
                    }
                    else {
                        std::cout << "RAISE nicht erlaubt!" << std::endl;
                        player.folded = true;
                        player.hasActed = true;
                        }
                    break;   
                }
            }
            bool allPlayersDone = true;
            int activePlayers = 0;
            for (int k = 0; k < numberofPlayers; ++k) {
                if (!players[k].folded) {
                    activePlayers++;
                }
                if (players[k].folded || players[k].allIn) {
                    continue;
                }
                if (!players[k].hasActed ||
                    players[k].currentBet != highestBet) {
                    allPlayersDone = false;
                }
            }
            if (allPlayersDone || activePlayers <= 1) {
                bettingRoundFinished = true;
            }
        
            currentPlayer = (currentPlayer + 1) % numberofPlayers; 
    }
}

