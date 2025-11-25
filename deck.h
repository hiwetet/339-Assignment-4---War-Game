#ifndef DECK_H
#define DECK_H

#include "card.h"
#include <vector>
#include <random>

class Deck {
private:
    std::vector<Card*> cards;
    std::default_random_engine& gen;
    size_t currentIndex;
    
public:
    Deck(std::default_random_engine& _gen);
    ~Deck();
    
    void shuffle();
    Card* draw();
    bool isEmpty() const;
    size_t size() const;
};

#endif