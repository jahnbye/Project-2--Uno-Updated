#ifndef CARD_H
#define CARD_H

#include <string>
#include <iostream>

using namespace std;

enum UnoType 
{
    UNO_NUMBER,
    UNO_SKIP,
    UNO_REVERSE,
    UNO_DRAW_TWO,
    UNO_WILD,
    UNO_WILD_DRAW_FOUR,
    UNO_INVALID
};

class Card
{
private:
    string color; // Red, Blue, Green, Yellow, None
    UnoType type;
    int value; // 0-9 for number cards, -1 otherwise
    int ownerId;

public:
    Card(string c = "None", UnoType t = UNO_INVALID, int owner = -1, int val = -1);

    string getColor() const;
    UnoType getType() const;
    int getValue() const;
    int getOwner() const;

    bool matches(const Card& other) const;
    string toString() const;

    bool operator==(const Card& other) const;
    bool operator!=(const Card& other) const;

    friend ostream& operator<<(ostream& os, const Card& c);
};

#endif
