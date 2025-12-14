#ifndef PLAYER_H
#define PLAYER_H

#include <list>
#include <map>
#include <string>
#include "Card.h"
#include "UnoRules.h"

using namespace std;

class Player 
{
private:
    int id;
    list<Card> hand;

public:
    Player(int pid);
    int getId() const;

    void drawCard(const Card& c);
    void removeCard(const Card& c);

    int handSize() const;
    list<Card>& getHand();
    const list<Card>& getHand() const;

    list<Card> getPlayableCards(const Card& topCard) const;

    bool hasMatchingColor(const string& color) const;

    string chooseBestColor() const;
    int countSpecialCards() const;
    int countWildCards() const;

    void printHandWithIndexes() const;
    void sortHand();
};

#endif
