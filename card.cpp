#include "Card.h"

using namespace std;

Card::Card(string c, UnoType t, int owner, int val)
    : color(c), type(t), ownerId(owner), value(val) {}

string Card::getColor() const { return color; }
UnoType Card::getType() const { return type; }
int Card::getValue() const { return value; }
int Card::getOwner() const { return ownerId; }

bool Card::matches(const Card& other) const
{
    return color == other.color || type == other.type || type == UNO_WILD || type == UNO_WILD_DRAW_FOUR;
}

string Card::toString() const
{
    switch (type)
    {
        case UNO_NUMBER: return color + " " + to_string(value);
        case UNO_SKIP: return color + " Skip";
        case UNO_REVERSE: return color + " Reverse";
        case UNO_DRAW_TWO: return color + " Draw Two";
        case UNO_WILD: return "Wild";
        case UNO_WILD_DRAW_FOUR: return "Wild +4";
        default: return "Invalid";
    }
}

bool Card::operator==(const Card& other) const
{
    return color == other.color && type == other.type && value == other.value;
}

bool Card::operator!=(const Card& other) const
{
    return !(*this == other);
}

ostream& operator<<(ostream& os, const Card& c)
{
    os << c.toString();
    return os;
}
