#ifndef UNORULES_H
#define UNORULES_H

#include "Card.h"
#include <list>
#include <map>
#include <algorithm>

class UnoRules {
public:
    static bool isWildType(UnoType t)
     {
        return t == UNO_WILD || t == UNO_WILD_DRAW_FOUR;
    }

    static bool isSpecial(UnoType t) 
    {
        return t == UNO_SKIP || t == UNO_REVERSE || t == UNO_DRAW_TWO;
    }

    static bool hasPlayableCard(const std::list<Card>& hand, const Card& topCard) 
    {
        if (hand.empty()) return false;
        if (hand.front().matches(topCard)) return true;

        std::list<Card> rest = hand;
        rest.pop_front();
        return hasPlayableCard(rest, topCard);
    }

    static int countSpecialCards(const std::list<Card>& hand) 
    {
        if (hand.empty()) return 0;
        int count = isSpecial(hand.front().getType()) ? 1 : 0;
        std::list<Card> rest = hand;
        rest.pop_front();
        return count + countSpecialCards(rest);
    }

    static int countWildCards(const std::list<Card>& hand) 
    {
        if (hand.empty()) return 0;
        int count = isWildType(hand.front().getType()) ? 1 : 0;
        std::list<Card> rest = hand;
        rest.pop_front();
        return count + countWildCards(rest);
    }

    static std::string bestColor(const std::list<Card>& hand)
     {
        std::map<std::string, int> freq;
        for (const Card& c : hand)
            if (c.getColor() != "None")
                freq[c.getColor()]++;
        if (freq.empty()) return "Red";
        auto best = std::max_element(freq.begin(), freq.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        return best->first;
    }
};

#endif
