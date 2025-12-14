#include "Player.h"
#include <algorithm>
#include <iostream>

using namespace std;

Player::Player(int pid) : id(pid) {}

int Player::getId() const { return id; }

void Player::drawCard(const Card& c) { hand.push_back(c); }

void Player::removeCard(const Card& c) 
{
    auto it = find(hand.begin(), hand.end(), c);
    if (it != hand.end()) hand.erase(it);
}

int Player::handSize() const { return hand.size(); }

list<Card>& Player::getHand() { return hand; }
const list<Card>& Player::getHand() const { return hand; }

list<Card> Player::getPlayableCards(const Card& topCard) const
 {
    list<Card> result;
    copy_if(hand.begin(), hand.end(), back_inserter(result),
        [&](const Card& c) { return c.matches(topCard); });
    return result;
}

bool Player::hasMatchingColor(const string& color) const
 {
    return any_of(hand.begin(), hand.end(),
        [&](const Card& c) { return c.getColor() == color; });
}

string Player::chooseBestColor() const
 {
    return UnoRules::bestColor(hand);
}

int Player::countSpecialCards() const
 {
    return UnoRules::countSpecialCards(hand);
}

int Player::countWildCards() const
 {
    return UnoRules::countWildCards(hand);
}

void Player::printHandWithIndexes() const 
{
    int index = 0;
    for (const Card& c : hand) 
    {
        cout << "[" << index << "] " << c << "\n";
        index++;
    }
}

void Player::sortHand() 
{
    hand.sort([](const Card& a, const Card& b) { return a.toString() < b.toString(); });
}
