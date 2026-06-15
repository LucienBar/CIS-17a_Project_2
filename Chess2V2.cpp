
/*
    Author: Lucien Bar
    Date: 8th June 2026
    Purpose: Project 1
*/
// System Libraries
#include <iostream> // input output 
#include <iomanip> // formatting
#include <string> // string type
#include <cstring> // lets me use char arrays for cstrings
#include <fstream> // file manipulation

using namespace std;

// user libraries
enum Turn {  // enum, white or black
    w,
    b
};
struct Move { // gives initial and final squares
    int iRow, iCol;
    int fRow, fCol;
};
// History linked list
struct Hist : Move{
    Move move;
    Hist *next;
};
// game
class Game {
    private:
        Piece *board[8][8]; // lower case black, upper case white. columns first, then rows
        Turn plyrTrn; // tells me who's turn it is
        bool gmovr; // whether game is over or not
        Hist hist; // move history string
    public:
        // constructor
        Game() {
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                     board[i][j] = nullptr;
                }
            }
            plyrTrn = w;
            gmovr = false;
            hist.move = {}; // initialize nothing
        }
        // getter
        Piece *getBoard() {
            Piece *copy[8][8] = {nullptr};
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (board[i][j] != nullptr) {
                        copy[i][j] = board[i][j];
                    }
                }
            }
            return copy;
        }
        Turn getTurn() {
            return plyrTrn;
        }
        Hist getHist() {
            return hist;
        }
        // setter
        void setBoard(Piece **newboard) {
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    board[i][j] = &newboard[i][j]; // pass by address since newboard is a double pointer but board contains single pointers to pieces
                }
            }
        }    
        void setTurn(Turn turn) {
            plyrTrn = turn;
        }
        void setHist(Hist newhist) {
            hist = newhist;
        }
};
// abstract piece class
class Piece {
    private:
        char Color;
        char Type;
        Hist pcHist;
    public:
        // Constructors
        Piece() {
            Color = {};
            Type = {};
        }
        Piece(char color, char type) {
            Color = color;
            Type = type;
        }
        // getter
        char getColor() {
            return Color;
        }
        char getType() {
            return Type;
        }
        //setter
        void setColor(char color) {
            Color = color;
        }
        void setType(char type) {
            Type = type;
        }
        void setHist(Move move) {
            
        }
        // move
        virtual bool move();

};
// pawn
class Pawn : Piece {
    private:
       
    public:
        // Constructor
        Pawn(char color) {
            Piece(color, 'P');
        }
        // Move function
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history

            bool valid = true;
            if (game->getTurn() == w) { // white's turn
                // if first move for this pawn
                if (move->fCol == move->iCol && move->fRow == move->iRow - 2 && move->iRow == 6) { // if moving 2
                    if (game->getBoard()[move->iCol][move->iRow - 1] == nullptr && game->getBoard()[move->iCol][move->iRow - 2] == nullptr ) { // if squares are available
                        valid = true;
                    }
                }
                // if capturing
                if (game->getBoard()[move->fCol][move->fRow].getColor() == 'b') { // final square has a black piece on it
                    if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) { // check left and rights first
                        if (move->fRow == move->iRow - 1) { // check if the piece is moving up
                            // if it is moving left or right 1 and up 1, then its a valid move
                            valid = true;
                        }
                    }
                } else { // not capturing
                    if (move->fCol == move->iCol && move->fRow == move->iRow - 1) {
                        // just as long as it moves up one square
                        valid = true;
                    }
                }
            } else { // black's turn
                // same code copy pasted but replace the validation for capture and make sure the movements are negative so it's moving
                // down on the board instead of up.
                // if first move for this pawn
                if (move->fCol == move->iCol && move->fRow == move->iRow + 2 && move->iRow == 1) { // if moving 2
                    if (game->getBoard()[move->iCol][move->iRow + 1] == nullptr && game->getBoard()[move->iCol][move->iRow + 2] == nullptr ) { // if squares are available
                        valid = true;
                    }
                }
                // if capturing
                if (game->getBoard()[move->fCol][move->fRow].getColor() == 'w') { 
                    if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) { // check left and rights first
                        if (move->fRow == move->iRow - 1) { // check if the piece is moving down
                            valid = true;
                        }
                    }
                } else { // not capturing
                    if (move->fCol == move->iCol && move->fRow == move->iRow - 1) {
                        valid = true;
                    }
                }
            }
            return valid;
        }
};
// king
class King : Piece {
    private:

    public:
        // constructor
        King(char color) {
            Piece(color,'K');
        }
        // move validation
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history
            bool valid = true;
            // step variables
            int delR = move->fRow - move->iRow;
            int delC = move->fCol - move->iCol;
            // this is making sure it doesnt go more than one square away at a time
            if (delR >= -1 && delR <= 1 && delC >= -1 && delC <= 1 && !(delR == 0 && delC == 0)) {
                if (game->getTurn() == w) { // white's turn
                    // if capturing or going to blank square
                    if (!(game->getBoard()[move->fCol][move->fRow].getColor() != w)) { // if the new square is not white
                        // if not occupied by white
                        valid = true;
                    } else { // if the piece is occupied by white
                        cout << "\nInvalid move! Cannot capture same color!\n";
                        valid = false;
                    }
                } else { // black's turn
                    // if capturing or going to blank square
                    if (!(game->getBoard()[move->fCol][move->fRow].getColor() != b)) { // if the new square is not black
                        // if not occupied by black
                        valid = true;
                    } else { // if the piece is occupied by black
                        cout << "\nInvalid move! Cannot capture same color!\n";
                        valid = false;
                    }
                }
            } else {
                cout << "King can only move one square at a time!";
            }
            return valid;
        }
};
// Rook
class Rook : Piece {
    private:

    public:
        // constructor
        Rook() {
            setType('R');
        }
        // move validation
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history
            bool valid = true;
            if (move->fCol == move->iCol) { // if final pos on the same col as the rook
                // make a step variable
                int i = (move->fRow > move->iRow) ? 1 : -1;
                // loop through if its in a straight line
                for (int n = move->iRow + i; n != move->fRow; n += i) {
                    // make sure nothing is in it's way
                    if (game->getBoard()[move->iCol][n] != nullptr) { 
                        // if it is in a straight line
                        cout << "\nInvalid move! Rook cannot jump over other pieces.\n";
                        valid = false;
                    }
                }
            } else if (move->fRow == move->iRow) { // if final pos on the same row as the rook
                // make a step variable
                int j = (move->fCol > move->iCol) ? 1 : -1;
                // loop through if it is a straight line
                for (int n = move->iCol + j; n != move->fCol; n += j) {
                    // make sure nothing is in it's way
                    if (game->getBoard()[n][move->iRow] != nullptr) {
                        cout << "\nInvalid move! Rook cannot jump over other pieces.\n";
                        valid = false;
                    }
                }
            } else {
                // not valid, assume the player screwed something up
                valid = false;
                cout << "\nInvalid move! Rook cannot move diagonally!\n";
            } 
            // return whether or not the move is allowed
            return valid;
        }
};
// Bishop
class Bishop : Piece {
    private:

    public:
        // constructor
        Bishop() {
            setType('B');
        }
        // move validation
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history
            bool valid = true;
            //if final pos on same diagonal as initial
            int delR = move->fRow - move->iRow;
            int delC = move-> fCol - move->iCol;
            // bishops are only allowed to live on squares where the absolute value of the step is equal
            if (Abs(delR) != Abs(delC)) {
                cout << "\nInvalid move! Bishops may only move on diagonals.\n";
                valid =  false;
            }
            // step variables
            int iR = (move->fRow > move->iRow) ? 1 : -1;
            int iC = (move->fCol > move->iCol) ? 1 : -1;
            // loop through diagonal
            for (int rpos = move->iRow + iR, cpos = move->iCol + iC; rpos != move->fRow && cpos != move->fCol; rpos+= iR, cpos += iC) {
                // make sure path iis clear
                if (game->getBoard()[cpos][rpos] != nullptr) {
                    cout << "\nInvalid move! Bishop cannot jump over other pieces.\n";
                    valid = false;
                }
            }
            return valid;
        }
};
// knight
class Knight : Piece {
    private:

    public:
        // constructor
        Knight() {
            setType('N');
        }
        // move validation
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history
            bool valid = true;
            // if statements:
            if (move->fRow == move->iRow+1 || move->fRow == move->iRow-1 ) { // moves up or down 1
                if (move->fCol == move->iCol + 2 || move->fCol == move->iCol - 2) {
                    valid = true;
                }
            } else if (move->fRow == move->iRow+2 || move->fRow == move->iRow-2) { // moves up or down 2
                if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) {
                    valid = true;
                }
            }
            return valid;
        }
};
class Queen : Piece {
    private:

    public:
        // constructor
        Queen() {
            setType('Q');
        }
        // move validation
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history
            bool valid = true;
            Rook rk;
            Bishop bsp;
            if (rk.move(game, move) || bsp.move(game, move)) { // literally just combine rook and bishop
                valid = true;
            } else {
                // in case either flags as wrong
                cout << "\nInvalid queen move!\n";
                valid = false;
            }
            return valid;
        }
};

// function prototypes
int Abs(int x);


// main


// functions
int Abs(int x) {
    // custom absolute value function because calling it throws errors
    return (x < 0) ? -x : x;
}