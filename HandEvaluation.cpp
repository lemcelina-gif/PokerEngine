#include "HandEvaluation.h"

HandResult evaluateResult(const std::vector<std::string>& card){

    // [0](hearts), [1](diamonds), [2](spades), [3](clubs)
    std::vector<std::vector<int>> count(4, std::vector<int> (15,0)); 

    for (int i = 0; i < card.size(); ++i){
        int rank = std::stoi(card[i].substr(1)); //changes string into integer 
        char suit = card[i][0];
            if (suit == 'h') {
            ++count[0][rank];
            }
            if (suit == 'd') {
            ++count[1][rank];
            }
            if (suit == 's') {
            ++count[2][rank];
            }
            if (suit == 'c') {
            ++count[3][rank];
            }   
    }

    int numberofPairs = 0;
    int numberofThree = 0;
    int numberofFour = 0;
    bool hasThree = false;
    bool hasFour = false;

    //has Pairs
    int highestPair = 0;
    int secondPair = 0;
    int highestThree = 0;
    int secondThree = 0;
    int highestFour = 0;
    int threehighestKicker = 0;
    int fourhighestKicker = 0;
    int threesecondKicker = 0;
    int twohighestKicker = 0;
    int twosecondKicker = 0;
    int twothridKicker = 0;
    int twopairhighestKicker = 0;

    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;
        //Pair Evaluation 
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }

        if (sum == 2){
        ++numberofPairs;
        if (rank > highestPair)
        highestPair = rank;
        if (numberofPairs == 2)
        secondPair = rank;
        }

        hasThree = hasThree || (sum == 3);
        hasFour = hasFour || (sum == 4);

        if (sum == 3){
        ++numberofThree;
        if (rank > highestThree)
        highestThree = rank;
        if (numberofThree == 2)
        secondThree = rank;
        }

        if (sum == 4){
        ++numberofFour;
        if (rank > highestFour)
        highestFour = rank;
        }
    }

    //KickerforOnePair
    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;            
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }
        if (sum > 0 && rank != highestPair && twohighestKicker == 0)
        twohighestKicker= rank;
        else if (sum > 0 && rank != highestPair && twohighestKicker != 0 && twosecondKicker == 0 && rank < twohighestKicker)
        twosecondKicker = rank;
        else if (sum > 0 && rank != highestPair && twothridKicker == 0 && rank < twosecondKicker)
        twothridKicker = rank;
    }

    //KickerforTwoPair
    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;            
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }
        if (sum > 0 && rank != highestPair && rank != secondPair && twopairhighestKicker == 0)
        twopairhighestKicker = rank; 
    }

    //KickerforThree
    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;            
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }

        if (sum > 0 && rank != highestThree && threehighestKicker == 0)
        threehighestKicker = rank;
        else if (sum > 0 && rank != highestThree && threehighestKicker != 0 && threesecondKicker == 0 && rank < threehighestKicker)
        threesecondKicker = rank;
    }

    //KickerforFour
    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;            
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }
        if (sum > 0 && rank != highestFour && fourhighestKicker == 0)
        fourhighestKicker = rank; 
    }

    //highCard
    std::vector<int> highCards;
    for (int rank = 14; rank >= 2; --rank){
        int sum = 0;
        for (int suit = 0; suit < 4; ++suit) {
        sum += count[suit][rank];
        }

        if (sum > 0 && highCards.size() < 5)
        highCards.push_back(rank);
    }


    // changing Ace for Wheel to 1 
    for (int i = 0; i <= 3; ++i){
        if (count[i][14] > 0){
            count[i][1] = count[i][14];
        } 
    }

    //has Royal & Straight Flush
    for (int start = 10; start >= 1; --start){
        for (int suit = 0; suit <= 3; ++suit){
        int foundStraightFlush = 0;
            for (int k = start; k <= (4 + start); ++k){
               if (count[suit][k] > 0){
                ++ foundStraightFlush;
               }  
            }
            if (start == 10 && foundStraightFlush == 5){
                return {ROYAL_FLUSH, {}};
            }
            else if (foundStraightFlush == 5){
                return {STRAIGHT_FLUSH, {start + 4}};
            }
        }
    }

    if (hasFour) {
        return {FOUR_OF_A_KIND, {hasFour, fourhighestKicker}};
    }
    else if (hasThree && numberofPairs >= 1) {
        return {FULL_HOUSE, {highestThree, highestPair}};
    }
    else if (numberofThree == 2) {
        return {FULL_HOUSE, {highestThree, secondThree}};
    }

    //has Flush
    for (int start = 0; start <= 3; ++start){
        int foundFlush = 0;
            std::vector<int> flushRanks;
            for (int rank = 14; rank >= 2; --rank){
               if (count[start][rank] > 0){
                ++ foundFlush;
                flushRanks.push_back(rank); 
               }
                if (foundFlush >= 5){
                return {FLUSH, flushRanks};
                }
            }
    } 

    //has Straight 
    for (int start = 10; start >= 1; --start){
        int foundStraight = 0;
        for (int k = start; k <= (4 + start); ++k){
            for (int suit = 0; suit <= 3; ++suit){
               if (count[suit][k] > 0){
                ++ foundStraight;
                break;
               }  
            }
        }
        if (foundStraight == 5){
            return {STRAIGHT, {start + 4}};
        }
    }

    if (hasThree){
        return {THREE_OF_A_KIND, {highestThree, threehighestKicker, threesecondKicker}};
    }
    else if (numberofPairs >= 2) {
        return {TWO_PAIR, {highestPair, secondPair, twopairhighestKicker}};
    }
    else if (numberofPairs == 1) {
        return {ONE_PAIR, {highestPair, twohighestKicker, twosecondKicker, twothridKicker}};
    }
    return {HIGH_CARD, {highCards}};
    
}

int compareHands(const HandResult& hand1, const HandResult& hand2) {
    if (hand1.combination > hand2.combination)
    return 1;
    else if (hand1.combination == hand2.combination){
        for (int i = 0; i < hand1.ranks.size(); ++i){
            if (hand1.ranks[i] > hand2.ranks[i])
                return 1;
            else if (hand1.ranks[i] < hand2.ranks[i])
                return -1;
        }
        return 0;
    }
    else
    return -1;
}