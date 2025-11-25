#include "card.h"

Card::Card(Suit s, Rank r) : suit(s), rank(r) {}

int Card::getValue() const {
    return static_cast<int>(rank);
}

std::string Card::toString() const {
    std::string rankStr;
    switch (rank) {
        case Rank::Two:   rankStr = "Two"; break;
        case Rank::Three: rankStr = "Three"; break;
        case Rank::Four:  rankStr = "Four"; break;
        case Rank::Five:  rankStr = "Five"; break;
        case Rank::Six:   rankStr = "Six"; break;
        case Rank::Seven: rankStr = "Seven"; break;
        case Rank::Eight: rankStr = "Eight"; break;
        case Rank::Nine:  rankStr = "Nine"; break;
        case Rank::Ten:   rankStr = "Ten"; break;
        case Rank::Jack:  rankStr = "Jack"; break;
        case Rank::Queen: rankStr = "Queen"; break;
        case Rank::King:  rankStr = "King"; break;
        case Rank::Ace:   rankStr = "Ace"; break;
    }
    
    std::string suitStr;
    switch (suit) {
        case Suit::Clubs:    suitStr = "Clubs"; break;
        case Suit::Diamonds: suitStr = "Diamonds"; break;
        case Suit::Hearts:   suitStr = "Hearts"; break;
        case Suit::Spades:   suitStr = "Spades"; break;
    }
    
    return rankStr + " of " + suitStr;
}

Suit Card::getSuit() const {
    return suit;
}

Rank Card::getRank() const {
    return rank;
}