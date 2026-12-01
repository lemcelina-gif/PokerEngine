#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include "HandEvaluation.h"
#include "Player.h"
#include "BettingRound.h"


// h(hearts), d(diamonds), s(spades), c(clubs)
// T = 10, J = 11, Q = 12, K = 13, A = 14

std::vector<std::string> createDeck(){

    std::vector<std::string> suits = {"h", "d", "s", "c"};
    std::vector<int> ranks = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    std::vector<std::string> combined;
    for (int i = 0; i < suits.size(); ++i){
        for (int k = 0; k < ranks.size(); ++k){
            std::string card = suits[i] + std::to_string(ranks[k]);
            combined.push_back(card);
        }
    }
    return combined;
}

void shuffleDeck(std::vector<std::string>& deck){ //das & hier damit im main dann nicht die sequenz von createDeck rauskommt sondern das was in shuffleDeck geschreiben worden ist 
    
    std::random_device rd;
    std::mt19937 rng(rd());

    std::shuffle(deck.begin(), deck.end(), rng);
}

std::vector<std::string> dealTableCards(const std::vector<std::string>& deck){

    std::vector<std::string> Table; 
    for (int i = 0; i < 5; ++i) {
        Table.push_back(deck[i]);
    }
    return Table;
}

std::vector<std::vector<std::string>> dealPlayerCards(const std::vector<std::string>& deck, int numberofPlayers){

    std::vector<std::vector<std::string>> Player; 
    for (int k = 0; k < numberofPlayers; ++k){
        Player.push_back({});
            for (int i = 0; i < 2; ++i){
            Player[k].push_back(deck[i + (2 * k) + 5]);         
            }
    }
    return Player;  
}

std::string displayCard(const std::string& card) {

    char suit = card[0];
    int rank = std::stoi(card.substr(1));

    std::vector<std::string> change_card = {"T", "J", "Q", "K", "A"};
    for (int i = 0; i < 5; ++i){
        if (rank == i + 10){
            return std::string(1,suit) + change_card[i];
        }
    }
    return card;
}


int main(){
    //Legende!
    int numberofPlayers = 6;
    int sBlind = 50;
    int BBlind = 100;
    int pot = 0;
    int dealer = 0;    

    //BlindPosition 
    int sBlindPosition = (dealer + 1) % numberofPlayers;
    int bBlindPosition = (dealer + 2) % numberofPlayers;

    int preflopStart = (bBlindPosition + 1) % numberofPlayers;
    int highestBet = BBlind;

    //Pot 
    std::vector<int> potHistory;

    std::vector<Player> players;
    for (int k = 0; k < numberofPlayers; ++k) {
        Player p;
        p.id = k + 1;
        p.chips = 10000;
        p.currentBet = 0;
        p.folded = false;
        p.allIn = false; 
        p.hasActed = false;
        p.totalBet = 0;
        players.push_back(p); 
    }
    players[sBlindPosition].chips -= sBlind;
    players[sBlindPosition].currentBet += sBlind;
    players[sBlindPosition].totalBet += sBlind;
    players[bBlindPosition].chips -= BBlind;
    players[bBlindPosition].currentBet += BBlind;
    players[bBlindPosition].totalBet += BBlind; 
    pot += sBlind + BBlind;
    potHistory.push_back(pot);

    //Starting Chips
    std::vector<std::vector<int>> chipHistory;
    for (int k = 0; k < numberofPlayers; ++k) {
        chipHistory.push_back({players[k].chips}); 
    }

    //Preflop
    bettingRound(players, pot, preflopStart, highestBet, numberofPlayers);
    for (int k = 0; k < numberofPlayers; ++k) {
        chipHistory[k].push_back(players[k].chips);
    }
    potHistory.push_back(pot);

    // Flop
    for (int k = 0; k < numberofPlayers; ++k) {
        players[k].currentBet = 0;
        players[k].hasActed = false;
    }
    int flopStart = (dealer + 1) % numberofPlayers;
    bettingRound(players, pot, flopStart, 0, numberofPlayers);
    for (int k = 0; k < numberofPlayers; ++k) {
        chipHistory[k].push_back(players[k].chips);
    }
    potHistory.push_back(pot);

    //Turn
    for (int k = 0; k < numberofPlayers; ++k) {
        players[k].currentBet = 0;
        players[k].hasActed = false;
    }
    int turnStart = (dealer + 1) % numberofPlayers;
    bettingRound(players, pot, turnStart, 0, numberofPlayers);
    for (int k = 0; k < numberofPlayers; ++k) {
        chipHistory[k].push_back(players[k].chips);
    }
    potHistory.push_back(pot);


    //River
    for (int k = 0; k < numberofPlayers; ++k) {
        players[k].currentBet = 0;
        players[k].hasActed = false;
    }
    int riverStart = (dealer + 1) % numberofPlayers;
    bettingRound(players, pot, riverStart, 0, numberofPlayers);
    for (int k = 0; k < numberofPlayers; ++k) {
        chipHistory[k].push_back(players[k].chips);
    }
    potHistory.push_back(pot);

    //Ausgabe Deck
    std::vector<std::string> deck = createDeck();     //deck[0][0] ist h /deck[0] ist h2
    shuffleDeck(deck);

    std::vector<std::string> Table = dealTableCards(deck);
    std::cout << " Table: ";
    for (int i = 0; i < 5; ++i){
    std::cout<< displayCard(Table[i]);
    if (i == 2){
        std::cout << "|";}
    if (i == 3){
        std::cout << "|";}
    } std::cout<< " " << std::endl;

    std::vector<std::vector<std::string>> Playerscard = dealPlayerCards(deck, numberofPlayers);

    std::vector<HandResult> results;

    for (int k = 0; k < numberofPlayers; ++k) {
        std::vector<std::string> sevenCards;
        sevenCards.push_back(Playerscard[k][0]);
        sevenCards.push_back(Playerscard[k][1]);

        std::cout<< " P" << k+1 << ":" << displayCard(Playerscard[k][0]) << "|" << displayCard(Playerscard[k][1]) << " " << " | ";

        for (int i = 0; i < 5; ++i){
            sevenCards.push_back(Table[i]);
        }
        HandResult ergebnis = evaluateResult(sevenCards);
        results.push_back(ergebnis);
         switch (ergebnis.combination) {
        case ROYAL_FLUSH:
            std::cout << "Royal Flush" << std::endl;
            break;
        case STRAIGHT_FLUSH:
            std::cout << "Straight Flush" <<std::endl;
            break;
        case FOUR_OF_A_KIND:
            std::cout << "Four of a Kind" <<std::endl;
            break;
        case FULL_HOUSE:
            std::cout << "Full House" <<std::endl;
            break;
        case FLUSH:
            std::cout << "Flush" <<std::endl;
            break;
        case STRAIGHT:
            std::cout << "Straight" <<std::endl;
            break;
        case THREE_OF_A_KIND:
            std::cout << "Set" <<std::endl;
            break;
        case TWO_PAIR:
            std::cout << "Two Pair" <<std::endl;
            break;
        case ONE_PAIR:
            std::cout << "One Pair" <<std::endl;
            break;
        case HIGH_CARD:
            std::cout << "High Card" <<std::endl;
            break;
        }
    } 
    std::vector<int> winners;

    for (int k = 0; k < numberofPlayers; ++k) {
        if (players[k].folded) {
            continue;
        }

        if (winners.empty()) {
            winners.push_back(k);
        }
    
        else {
            int comparison = compareHands(results[k], results[winners[0]]);
            if (comparison == 1){
                winners.clear();
                winners.push_back(k);
            }
            else if (comparison == 0){
                winners.push_back(k);
            }
        }
    }
      
    if (!winners.empty()) {
        int numberOfWinners = winners.size();
        int share = pot/ numberOfWinners;
        int remainder = pot % numberOfWinners;

        for (int k=0; k < numberOfWinners; ++k) {
            int winnerIndex = winners[k];
            players[winnerIndex].chips += share;

            if (k < remainder){
                players[winnerIndex].chips += 1;
            }
        }

        pot = 0;

    }

    for (int k = 0; k < winners.size(); ++k) {
        std::cout << "Winner: Player " << winners[k] + 1 << std::endl;
    }

    //Print Chip Tabular
    std::cout << "Players\tStart\tPreflop\tFlop\tTurn\tRiver\tTotal\n";
    for (int k = 0; k < numberofPlayers; ++k) {
        std::cout << "P" <<players[k].id << "\t";
        std::cout << chipHistory[k][0]<< "\t";
        std::cout << chipHistory[k][1]<< "\t";
        std::cout << chipHistory[k][2]<< "\t";
        std::cout << chipHistory[k][3]<< "\t";
        std::cout << chipHistory[k][4]<< "\t";
        std::cout << players[k].chips << "\n";
        
    }
    std::cout << "Pot\t"
          << potHistory[0] << "\t"
          << potHistory[1] << "\t"
          << potHistory[2] << "\t"
          << potHistory[3] << "\t"
          << potHistory[4] << "\t"
          << pot << "\n";
    std::cout << "my bot!" <<std::endl;

    return 0;
}