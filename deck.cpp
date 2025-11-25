#include "deck.h"
#include <algorithm>

Deck::Deck(std::default_random_engine& _gen) : gen(_gen), currentIndex(0) {
    // Create all 52 cards
    Suit suits[] = {Suit::Clubs, Suit::Diamonds, Suit::Hearts, Suit::Spades};
    Rank ranks[] = {Rank::Two, Rank::Three, Rank::Four, Rank::Five, Rank::Six, 
                    Rank::Seven, Rank::Eight, Rank::Nine, Rank::Ten, Rank::Jack, 
                    Rank::Queen, Rank::King, Rank::Ace};
    
    for (Suit suit : suits) {
        for (Rank rank : ranks) {
            cards.push_back(new Card(suit, rank));
        }
    }
    
    // Shuffle the deck
    shuffle();
}

Deck::~Deck() {
    // Clean up dynamically allocated cards
    for (Card* card : cards) {
        delete card;
    }
}

void Deck::shuffle() {
    std::shuffle(cards.begin(), cards.end(), gen);
    currentIndex = 0;
}

Card* Deck::draw() {
    if (currentIndex >= cards.size()) {
        return nullptr;
    }
    return cards[currentIndex++];
}

bool Deck::isEmpty() const {
    return currentIndex >= cards.size();
}

size_t Deck::size() const {
    return cards.size() - currentIndex;
}