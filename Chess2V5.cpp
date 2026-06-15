/*
    Author: Lucien Bar
    Date: 8th June 2026
    Purpose: Project 1
*/
// System Libraries
#include "Chess.h"
#include <iostream> // input output 
#include <iomanip> // formatting
#include <string> // string type
#include <cstring> // lets me use char arrays for cstrings
#include <fstream> // file manipulation

// main
int main() {
    // declare variables
    Game game;
    string inp;
    // initialize
    bool running = true;
    // Main loop
    while (running) {
        printBoard(game);
        cout << (game.getTurn() == w ? "White" : "Black") << "'s turn.\n";
        cout << "Enter the move that the player makes seperated by a space (e.g. c4 e5):\n";
        getline(cin, inp);
        Move move = translate(inp);
        Piece *p = game.getPiece(move.iRow, move.iCol);
        if (p == nullptr || p->Null()) {
            cout << "\nNo piece there!\n";
            
        } else {
            char color = p->getColor();
            bool legal = false;
            // check that the piece is allowed to be moved
            char curCol = (game.getTurn() == w) ? 'w' : 'b';
            if (p->Null() || p->getColor() != curCol) {
                cout << "\nYou aren't allowed to move that piece!\n";
            } else {
                switch(p->getType()) {
                    case 'P': {
                        Pawn temp(color); 
                        legal = temp.move(&game, &move);
                        break; 
                    } case 'K':  {
                        King temp(color);
                        legal = temp.move(&game, &move); 
                        break; 
                    } case 'R': { 
                        Rook temp(color); 
                        legal = temp.move(&game, &move); 
                        break; 
                    } case 'B': { 
                        Bishop temp(color); 
                        legal = temp.move(&game, &move); 
                        break; 
                    } case 'N': { 
                        Knight temp(color); 
                        legal = temp.move(&game, &move); 
                        break; 
                    } case 'Q': { 
                        Queen temp(color); 
                        legal = temp.move(&game, &move); 
                        break; 
                    }
                }
                // if the move is allowed
                if (legal) {
                    game.update(&move);
                    game.setTurn(game.getTurn() == w ? b : w);
                    // if the move is illegal
                } else {
                    cout << "\nThat is an invalid move!\n";
                }
                // exit loop if game is over
                if (game.getStatus()) {
                    running = false;
                }
            }
        }
    }
        
    // exit
    return 0;
}
