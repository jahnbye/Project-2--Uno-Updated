#ifndef GAME_H
#define GAME_H

#include <queue>
#include <set>
#include <list>
#include <string>
#include "Player.h"
#include "Deck.h"
#include "UnoRules.h"

using namespace std;

class Game 
{
private:
    int numPlayers;
    list<Player> players;
    Deck deck;

    queue<int> turnOrder;
    int direction;
    set<string> allowedColors;

    void setupPlayers();
    void dealStartingHands();
    void initializeTurnOrder();

    Player& getPlayerById(int id);
    const Player& getPlayerById(int id) const;

    bool isWinner(const Player& p) const;
    bool isPlayable(const Card& c, const Card& topCard) const;

    void rotateTurnQueue();
    void announceUNO(const Player& p) const;

    void applySkip();
    void applyReverse();
    void applyDrawTwo(int targetPlayer);
    void applyWild(int currentPlayer, bool isHuman);
    void applyWildDrawFour(int offender, int target, bool offenderHuman, bool targetHuman);

    bool challengeValid(int offender, const string& prevColor) const;

    // HUMAN turn helpers
    Card humanChooseCard(Player& human, const Card& topCard);
    string humanChooseColor();
    bool humanChallengePrompt();

    // AI behavior
    Card aiChooseCard(Player& ai, const Card& topCard);
    string aiChooseColor(const Player& ai);
    bool aiDecideChallenge(int offender, const string& prevColor);

    // Optional recursive evaluation
    int evaluatePlayableCards(Player& ai, const Card& c, int depth);

public:
    Game(int nPlayers);

    void playTurn();
    void start();
};

#endif
