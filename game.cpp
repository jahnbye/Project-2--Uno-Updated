#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

using namespace std;

// =======================================
// Constructor
// =======================================
Game::Game(int nPlayers)
    : numPlayers(nPlayers), direction(1)
{
    allowedColors = { "Red", "Yellow", "Green", "Blue" };

    setupPlayers();
    dealStartingHands();
    initializeTurnOrder();

    // Draw first card for discard
    Card first = deck.drawCard();
    while (UnoRules::isWildType(first.getType()))
    {
        deck.discard(first); // discard wild, but not allowed as first card
        first = deck.drawCard();
    }

    deck.discard(first);
    cout << "\nInitial top card: " << deck.getTopDiscard() << "\n\n";
}

// =======================================
// Setup functions
// =======================================
void Game::setupPlayers()
{
    for (int i = 1; i <= numPlayers; i++)
        players.emplace_back(i);
}

void Game::dealStartingHands()
{
    for (Player& p : players)
    {
        for (int i = 0; i < 7; i++)
            p.drawCard(deck.drawCard());
        p.sortHand();
    }
}

void Game::initializeTurnOrder()
{
    for (int i = 1; i <= numPlayers; i++)
        turnOrder.push(i);
}

// =======================================
// Player lookup
// =======================================
Player& Game::getPlayerById(int id)
{
    for (Player& p : players)
        if (p.getId() == id)
            return p;
    throw runtime_error("Player ID not found.");
}

const Player& Game::getPlayerById(int id) const
{
    for (const Player& p : players)
        if (p.getId() == id)
            return p;
    throw runtime_error("Player ID not found.");
}

// =======================================
// Utility functions
// =======================================
bool Game::isWinner(const Player& p) const
{
    return p.handSize() == 0;
}

bool Game::isPlayable(const Card& c, const Card& topCard) const
{
    return c.matches(topCard);
}

void Game::rotateTurnQueue()
{
    int front = turnOrder.front();
    turnOrder.pop();
    turnOrder.push(front);
}

void Game::announceUNO(const Player& p) const
{
    if (p.handSize() == 1)
        cout << ">>> Player " << p.getId() << " says UNO!\n";
}

// =======================================
// Special Card Effects
// =======================================
void Game::applySkip()
{
    rotateTurnQueue(); // skip next player
}

void Game::applyReverse()
{
    direction *= -1;

    list<int> tmp;
    while (!turnOrder.empty())
    {
        tmp.push_back(turnOrder.front());
        turnOrder.pop();
    }

    tmp.reverse();

    for (int id : tmp)
        turnOrder.push(id);
}

void Game::applyDrawTwo(int targetPlayer)
{
    Player& target = getPlayerById(targetPlayer);
    target.drawCard(deck.drawCard());
    target.drawCard(deck.drawCard());
    target.sortHand();
}

// =======================================
// Wild card color choice
// =======================================
void Game::applyWild(int currentPlayer, bool isHuman)
{
    Player& p = getPlayerById(currentPlayer);
    string color;

    if (isHuman)
        color = humanChooseColor();
    else
    {
        color = aiChooseColor(p);
        cout << "AI (Player " << p.getId() << ") selects color: " << color << "\n";
    }

    Card newTop(color, UNO_WILD, p.getId());
    deck.discard(newTop);
}

// =======================================
// Wild Draw Four + Challenge System
// =======================================
void Game::applyWildDrawFour(int offender, int target, bool offenderHuman, bool targetHuman)
{
    Player& off = getPlayerById(offender);
    Player& tgt = getPlayerById(target);

    Card before = deck.getTopDiscard();
    string prevColor = before.getColor();

    string color;
    if (offenderHuman)
        color = humanChooseColor();
    else
    {
        color = aiChooseColor(off);
        cout << "AI Player " << offender << " chooses color: " << color << "\n";
    }

    cout << "Color is now: " << color << "\n";

    bool challenge = false;
    if (targetHuman)
        challenge = humanChallengePrompt();
    else
    {
        challenge = aiDecideChallenge(offender, prevColor);
        if (challenge)
            cout << "AI Player " << target << " challenges the +4!\n";
    }

    if (challenge)
    {
        bool illegal = challengeValid(offender, prevColor);

        if (illegal)
        {
            cout << "Challenge SUCCESSFUL! Player " << offender
                 << " illegally played +4 and draws 4 cards.\n";
            for (int i = 0; i < 4; i++)
                off.drawCard(deck.drawCard());
            off.sortHand();
        }
        else
        {
            cout << "Challenge FAILED! Player " << target
                 << " draws 6 cards.\n";
            for (int i = 0; i < 6; i++)
                tgt.drawCard(deck.drawCard());
            tgt.sortHand();
        }
    }
    else
    {
        cout << "No challenge. Player " << target << " draws 4.\n";
        for (int i = 0; i < 4; i++)
            tgt.drawCard(deck.drawCard());
        tgt.sortHand();
    }

    Card newTop(color, UNO_WILD_DRAW_FOUR, offender);
    deck.discard(newTop);
}

// =======================================
// Challenge validation
// =======================================
bool Game::challengeValid(int offender, const string& prevColor) const
{
    const Player& off = getPlayerById(offender);
    return off.hasMatchingColor(prevColor);
}

// =======================================
// HUMAN TURN HELPERS
// =======================================
Card Game::humanChooseCard(Player& human, const Card& topCard)
{
    while (true)
    {
        cout << "\nYour hand:\n";
        human.printHandWithIndexes();
        cout << "Top card: " << topCard << "\n";
        cout << "Choose card index to play (-1 to draw): ";

        int idx;
        cin >> idx;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (idx == -1)
        {
            Card drawn = deck.drawCard();
            cout << "You draw: " << drawn << "\n";
            human.drawCard(drawn);
            human.sortHand();
            return Card("", UNO_INVALID, -1);
        }

        if (idx < 0 || idx >= human.handSize())
        {
            cout << "Index out of range. Try again.\n";
            continue;
        }

        auto it = human.getHand().begin();
        advance(it, idx);
        Card chosen = *it;

        if (!isPlayable(chosen, topCard))
        {
            cout << "Card not playable. Choose another.\n";
            continue;
        }

        human.removeCard(chosen);
        return chosen;
    }
}

string Game::humanChooseColor()
{
    while (true)
    {
        cout << "Choose a color (Red, Yellow, Green, Blue): ";
        string color;
        cin >> color;
        for (auto& c : color) c = toupper(c);

        if (color == "RED") return "Red";
        if (color == "YELLOW") return "Yellow";
        if (color == "GREEN") return "Green";
        if (color == "BLUE") return "Blue";

        cout << "Invalid color. Try again.\n";
    }
}

bool Game::humanChallengePrompt()
{
    while (true)
    {
        cout << "Do you want to challenge the Wild Draw Four? (y/n): ";
        char c;
        cin >> c;
        c = tolower(c);
        if (c == 'y') return true;
        if (c == 'n') return false;
        cout << "Invalid input. Please enter 'y' or 'n'.\n";
    }
}

// =======================================
// AI TURN HELPERS
// =======================================
Card Game::aiChooseCard(Player& ai, const Card& topCard)
{
    list<Card> playable = ai.getPlayableCards(topCard);
    if (playable.empty())
    {
        Card drawn = deck.drawCard();
        cout << "AI Player " << ai.getId() << " draws a card.\n";
        ai.drawCard(drawn);
        ai.sortHand();
        return Card("", UNO_INVALID, -1);
    }

    Card chosen = playable.front();
    ai.removeCard(chosen);
    return chosen;
}

string Game::aiChooseColor(const Player& ai)
{
    return ai.chooseBestColor();
}

bool Game::aiDecideChallenge(int offender, const string& prevColor)
{
    const Player& off = getPlayerById(offender);
    return off.hasMatchingColor(prevColor);
}

// =======================================
// PLAY ONE TURN
// =======================================
void Game::playTurn()
{
    int currentId = turnOrder.front();
    turnOrder.pop();
    turnOrder.push(currentId);

    Player& currentPlayer = getPlayerById(currentId);
    bool isHuman = (currentId == 1);

    Card topCard = deck.getTopDiscard();
    cout << "\n--- Player " << currentId << "'s turn ---\n";

    Card played = isHuman ? humanChooseCard(currentPlayer, topCard)
                          : aiChooseCard(currentPlayer, topCard);

    if (played.getType() == UNO_INVALID)
    {
        cout << "No playable card, turn ends.\n";
        return;
    }

    deck.discard(played);

    switch (played.getType())
    {
        case UNO_SKIP:
            applySkip();
            cout << "Next player is skipped!\n";
            break;
        case UNO_REVERSE:
            applyReverse();
            cout << "Play direction reversed!\n";
            break;
        case UNO_DRAW_TWO:
        {
            rotateTurnQueue();
            int target = turnOrder.front();
            applyDrawTwo(target);
            cout << "Player " << target << " draws 2 cards.\n";
            break;
        }
        case UNO_WILD:
            applyWild(currentId, isHuman);
            break;
        case UNO_WILD_DRAW_FOUR:
        {
            rotateTurnQueue();
            int target = turnOrder.front();
            applyWildDrawFour(currentId, target, isHuman, target == 1);
            break;
        }
        default:
            break;
    }

    announceUNO(currentPlayer);
}

// =======================================
// START THE GAME LOOP
// =======================================
void Game::start()
{
    bool gameOver = false;

    while (!gameOver)
    {
        playTurn();

        for (const Player& p : players)
        {
            if (isWinner(p))
            {
                cout << "\n*** Player " << p.getId() << " wins the game! ***\n";
                gameOver = true;
                break;
            }
        }
    }

    cout << "\nFinal Hands:\n";
    for (const Player& p : players)
    {
        cout << "Player " << p.getId() << ": ";
        for (const Card& c : p.getHand())
            cout << c << " ";
        cout << "\n";
    }
}
