#ifndef DECK_H
#define DECK_H

#include <stack>
#include <list>
#include "Card.h"

using namespace std;

class Deck 
{
private:
    stack<Card> drawPile;
    stack<Card> discardPile;

    void initializeDeck();
    void shuffle(stack<Card>& s);

public:
    Deck();
    Card drawCard();
    void discard(const Card& c);
    Card getTopDiscard() const;

    bool empty() const;
};

#endif
