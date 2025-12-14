#include <iostream>
#include "Game.h"

using namespace std;

int main()
{
    cout << "===============================\n";
    cout << "     UNO Interactive Game      \n";
    cout << "===============================\n";

    int numPlayers = 0;
    while (true) 
    {
        cout << "Enter number of players (2-6): ";
        cin >> numPlayers;

        if (cin.fail() || numPlayers < 2 || numPlayers > 6) 
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid number. Try again.\n";
            continue;
        }
        break;
    }

    Game game(numPlayers);
    game.start();

    cout << "\nThank you for playing UNO!\n";
    return 0;
}
