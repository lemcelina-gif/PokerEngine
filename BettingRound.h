#pragma once
#include <vector>
#include "Player.h"

void bettingRound(std::vector<Player>& players,
                  int& pot,
                  int startPlayer,
                  int highestBet,
                  int numberofPlayers);