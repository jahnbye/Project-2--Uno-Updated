#include "Deck.h"
#include <vector>
#include <ctime>
#include <algorithm>
#include <random>
#include <stdexcept> // For runtime_error

using namespace std;

Deck::Deck() 
{
    initializeDeck();
}

void Deck::initializeDeck()
{
    vector<Card> cards;
    string colors[] = { "Red", "Yellow", "Green", "Blue" };

    for (const string& color : colors)
    {
        // One 0 card per color
        cards.push_back(Card(color, UNO_NUMBER, -1, 0));

        // Two cards for numbers 1-9 per color
        for (int i = 1; i <= 9; i++) 
        {
            cards.push_back(Card(color, UNO_NUMBER, -1, i));
            cards.push_back(Card(color, UNO_NUMBER, -1, i));
        }

        // Two Skip, Reverse, Draw Two cards per color
        cards.push_back(Card(color, UNO_SKIP));
        cards.push_back(Card(color, UNO_SKIP));
        cards.push_back(Card(color, UNO_REVERSE));
        cards.push_back(Card(color, UNO_REVERSE));
        cards.push_back(Card(color, UNO_DRAW_TWO));
        cards.push_back(Card(color, UNO_DRAW_TWO));
    }

    // Add 4 Wild and 4 Wild Draw Four cards
    for (int i = 0; i < 4; i++)
    {
        cards.push_back(Card("None", UNO_WILD));
        cards.push_back(Card("None", UNO_WILD_DRAW_FOUR));
    }

    // Use std::shuffle explicitly to avoid ambiguity with Deck::shuffle()
    std::shuffle(cards.begin(), cards.end(), default_random_engine(static_cast<unsigned>(time(0))));

    // Push shuffled cards into drawPile stack
    while (!cards.empty())
    {
        drawPile.push(cards.back());
        cards.pop_back();
    }
}

Card Deck::drawCard() 
{
    if (drawPile.empty()) 
        throw runtime_error("Draw pile empty!");

    Card c = drawPile.top();
    drawPile.pop();
    return c;
}

void Deck::discard(const Card& c) 
{
    discardPile.push(c);
}

Card Deck::getTopDiscard() const
{
    if (discardPile.empty()) 
        throw runtime_error("Discard pile empty!");

    return discardPile.top();
}

bool Deck::empty() const
{
    return drawPile.empty();
}

void Deck::shuffle(stack<Card>& s)
{
    vector<Card> temp;

    // Move all cards from stack to vector
    while (!s.empty())
    {
        temp.push_back(s.top());
        s.pop();
    }

    // Shuffle vector using std::shuffle with explicit namespace
    std::shuffle(temp.begin(), temp.end(), default_random_engine(static_cast<unsigned>(time(0))));

    // Push back shuffled cards into stack
    for (Card& c : temp)
        s.push(c);
}
