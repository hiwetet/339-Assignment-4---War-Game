#ifndef WAR_H
#define WAR_H

#include "deck.h"
#include <random>
#include <queue>
#include <vector>

enum class WinState { winA, winB, tie, ongoing };

class War {
private:
    enum class PlayState { normal, warDown, warUp };
    
    std::default_random_engine& gen;
    Deck deck;
    std::queue<Card*> handA;
    std::queue<Card*> handB;
    std::vector<Card*> middle;
    PlayState playState;
    
    std::pair<Card*, Card*> placeCards();
    void collectRound(std::queue<Card*>& to);
    WinState checkForWin();
    void updateState(bool cardsMatch);
    WinState subRound();
    
public:
    War(std::default_random_engine& _gen);
    WinState playRound();
};

#endif