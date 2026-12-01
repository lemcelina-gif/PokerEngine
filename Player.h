#pragma once

#include <vector>
#include <string>

struct Player {
    int id;
    int chips;
    std::vector<std::string> cards;
    int currentBet;
    int totalBet;
    bool folded;
    bool allIn;
    bool hasActed;
};

enum PlayerAction {
    FOLD,
    CHECK,
    CALL,
    RAISE,
};