#include "war.h"
#include <iostream>
#include <algorithm>

War::War(std::default_random_engine& _gen) : gen(_gen), deck(_gen) {
    auto* current = &handA;
    auto* other = &handB;
    
    while (true) {
        Card* card = deck.draw();
        if (card == nullptr) {
            break;
        }
        current->push(card);
        std::swap(current, other);
    }
    
    playState = PlayState::normal;
}

std::pair<Card*, Card*> War::placeCards() {
    Card* cardA = handA.front();
    Card* cardB = handB.front();
    handA.pop();
    handB.pop();
    middle.push_back(cardA);
    middle.push_back(cardB);
    return {cardA, cardB};
}

void War::collectRound(std::queue<Card*>& to) {
    std::shuffle(middle.begin(), middle.end(), gen);
    while (!middle.empty()) {
        Card* card = middle.back();
        to.push(card);
        middle.pop_back();
    }
}

WinState War::checkForWin() {
    bool aEmpty = handA.empty();
    bool bEmpty = handB.empty();
    
    if (aEmpty && bEmpty) {
        std::cout << "Both players are out of cards; tie game." << std::endl;
        return WinState::tie;
    } else if (aEmpty) {
        std::cout << "Player A is out of cards; player B wins." << std::endl;
        return WinState::winB;
    } else if (bEmpty) {
        std::cout << "Player B is out of cards; player A wins." << std::endl;
        return WinState::winA;
    }
    
    return WinState::ongoing;
}

void War::updateState(bool cardsMatch) {
    if (cardsMatch) {
        if (playState == PlayState::normal) {
            std::cout << "Cards have same value. War!" << std::endl;
            playState = PlayState::warDown;
        } else if (playState == PlayState::warUp) {
            std::cout << "Cards have same value. War continues." << std::endl;
            playState = PlayState::warDown;
        }
    } else {
        playState = PlayState::normal;
    }
}

WinState War::subRound() {
    // Check if players have cards before placing
    if (playState == PlayState::warDown) {
        if (handA.empty() || handB.empty()) {
            return checkForWin();
        }
        std::cout << "Players playing one card each, face down..." << std::endl;
        placeCards();
        playState = PlayState::warUp;
        return WinState::ongoing;
    }
    
    // Playing cards face up
    if (handA.empty() || handB.empty()) {
        return checkForWin();
    }
    
    auto [cardA, cardB] = placeCards();
    std::cout << "Player A plays " << cardA->toString() << std::endl;
    std::cout << "Player B plays " << cardB->toString() << std::endl;
    
    bool cardsMatch = (cardA->getValue() == cardB->getValue());
    
    if (!cardsMatch) {
        if (cardA->getValue() > cardB->getValue()) {
            std::cout << "Player A has the higher card and wins the ";
            if (playState == PlayState::warUp) {
                std::cout << "war." << std::endl;
            } else {
                std::cout << "round." << std::endl;
            }
            collectRound(handA);
        } else {
            std::cout << "Player B has the higher card and wins the ";
            if (playState == PlayState::warUp) {
                std::cout << "war." << std::endl;
            } else {
                std::cout << "round." << std::endl;
            }
            collectRound(handB);
        }
    }
    
    WinState result = checkForWin();
    
    if (result == WinState::ongoing) {
        updateState(cardsMatch);
    }
    
    return result;
}

WinState War::playRound() {
    WinState result;
    
    do {
        result = subRound();
    } while (result == WinState::ongoing && playState != PlayState::normal);
    
    std::cout << "(Player A has " << handA.size() << " cards; player B has " 
              << handB.size() << " cards.)" << std::endl;
    
    return result;
}