#ifndef CARD_H
#define CARD_H

#include <string>

enum class Suit { Clubs, Diamonds, Hearts, Spades };
enum class Rank { Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King, Ace };

class Card {
private:
    Suit suit;
    Rank rank;
    
public:
    Card(Suit s, Rank r);
    
    int getValue() const;
    std::string toString() const;
    Suit getSuit() const;
    Rank getRank() const;
};

#endif