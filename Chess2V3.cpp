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
#include <cmath>
using namespace std;

// declare before so I can use them in the classes
int Abs(int x);

// user libraries
enum Turn {
    w,
    b
};
struct Move { // gives initial and final squares
    int iRow, iCol;
    int fRow, fCol;
};
// pieces
class Piece {
    private:
        char Color;
        char Type;
        bool null;
    public:
        // Constructors
        Piece() {
            null = true;
        }
        Piece(char color, char type) {
            Color = color;
            Type = type;
            null = false;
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
        // if a piece is present
        bool Null() {
            return null;
        }
        // move
        virtual bool move() {
            return false;
        }

};
// game
class Game {
    private:
        Piece board[8][8];
        Turn plyrTrn; // tells me who's turn it is
        bool gmovr; // whether game is over or not
        
    public:
        // constructor
        Game() {
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                     board[i][j] = Piece();
                }
            }
            plyrTrn = w;
            gmovr = false;
            //hist.move = {}; // initialize nothing
        }
        // getter
        Piece (*getBoard())[8] { // have to declare the size of the array
            return board;
        }
        
        Turn getTurn() {
            return plyrTrn;
        }
        /*
        Hist getHist() {
            return hist;
        }
            */
        // setter
        void setBoard(Piece **newboard) {
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    board[i][j] = newboard[i][j]; // pass by address since newboard is a double pointer but board contains single pointers to pieces
                }
            }
        }    
        void setTurn(Turn turn) {
            plyrTrn = turn;
        }
};

// pawn
class Pawn : Piece {
    private:
       
    public:
        // Constructor
        Pawn(char color) : Piece(color, 'P') {};
        // Move function
        bool move(Game *game, Move *move) {
            Piece::setHist(*move); // update history

            bool valid = true;
            if (game->getTurn() == w) { // white's turn
                // if first move for this pawn
                if (move->fCol == move->iCol && move->fRow == move->iRow - 2 && move->iRow == 6) { // if moving 2
                    if (game->getBoard()[move->iCol][move->iRow - 1].Null() && game->getBoard()[move->iCol][move->iRow - 2].Null()) { // if squares are available
                        valid = true;
                    }
                }
                // if capturing
                if (game->getBoard()[move->fCol][move->fRow].getColor() == 'b') { // final square has a black piece on it
                    if (move->fCol == move->iCol + 1 || move->fCol == move->iCol - 1) { // check left and rights first
                        if (move->fRow == move->iRow + 1) { // check if the piece is moving up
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
                    if (game->getBoard()[move->iCol][move->iRow + 1].Null() && game->getBoard()[move->iCol][move->iRow + 2].Null() ) { // if squares are available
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
        King(char color) : Piece(color, 'K') {};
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
                    if (!game->getBoard()[move->iCol][n].Null()) { 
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
                    if (!game->getBoard()[n][move->iRow].Null()) {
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
                if (!game->getBoard()[cpos][rpos].Null()) {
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
void newBoard(Piece board[8][8]);
void printBoard(Piece board[8][8]);

// main
int main() {
    Piece board[8][8];
    newBoard(board);
    printBoard(board);
}

// functions
void newBoard(Piece board[8][8]) {
    // fill in blanks
    for (int i = 0; i < 8; i++) {
        for (int j = 2; j < 6; j++) {
            board[i][j] = Piece(); // null constructor
        }
    }
    // black special pieces
    Piece bRs[2] = {Piece('b','R'), Piece('b','R')}; // two black rooks
    Piece bBs[2] = {Piece('b','B'), Piece('b','B')}; // two black bishops
    Piece bNs[2] = {Piece('b','N'), Piece('b','N')}; // two black knights
    Piece bK = Piece('b','K');
    Piece bQ = Piece('b','Q');
    // white special pieces
    Piece wRs[2] = {Piece('w','R'), Piece('w','R')}; // two white rooks
    Piece wBs[2] = {Piece('w','B'), Piece('w','B')}; // two white bishops
    Piece wNs[2] = {Piece('w','N'), Piece('w','N')}; // two white knights
    Piece wK = Piece('w','K');
    Piece wQ = Piece('w','Q');
    // pawns
    Piece bPs[8];
    Piece wPs[8];   
    for (int i = 0; i <8; i++) {
        bPs[i] = {Piece('b','P')}; // 8 black pawns
    } 
    for (int i = 0; i <8; i++) {
        wPs[i] = {Piece('w','P')}; // 8 white pawns
    } 
    // fill new board
    for (int i = 0; i < 8; i++) {
        // fill pawns
        board[1][i] = bPs[i];
        board[6][i] = wPs[i];
    }
    // fill black back rank
    board[0][0] = bRs[0];
    board[0][7] = bRs[1];
    board[0][1] = bNs[0];
    board[0][6] = bNs[1];
    board[0][2] = bBs[0];
    board[0][5] = bBs[1];
    board[0][3] = bQ;
    board[0][4] = bK;
    // fill white back rank
    board[7][0] = wRs[0];
    board[7][7] = wRs[1];
    board[7][1] = wNs[0], 
    board[7][6] = wNs[1];
    board[7][2] = wBs[0];
    board[7][5] = wBs[1];
    board[7][3] = wQ;
    board[7][4] = wK;
    
}
void printBoard(Piece board[8][8]) {
    // put out the board with bounds so it's easier to read
    cout << "\n";
    cout << "  |‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾| \n";
    
    for (int i = 0; i < 8; i++) {
        cout << i + 1 << " | " << setw(2);
        for (int j = 0; j < 8; j++) {
            if (board[i][j].getColor() == 'w') { // if its white
                switch(board[i][j].getType()) {
                    case 'P': cout << "P ";break;
                    case 'B': cout << "B ";break;
                    case 'R': cout << "R ";break;
                    case 'N': cout << "N ";break;
                    case 'K': cout << "K ";break;
                    case 'Q': cout << "Q ";break;
                }
            } else if (board[i][j].getColor() == 'b') { // if its black
                switch(board[i][j].getType()) {
                    case 'P': cout << "p ";break;
                    case 'B': cout << "b ";break;
                    case 'R': cout << "r ";break;
                    case 'N': cout << "n ";break;
                    case 'K': cout << "k ";break;
                    case 'Q': cout << "q ";break;
                }
            } else if (board[i][j].Null()) { // if there is no piece present
                cout << "  ";
            }
        }
        cout<< "|\n";
    }
    cout << "  |_________________| \n";
    cout << "    A B C D E F G H \n"; // formatting
}
int Abs(int x) {
    // custom absolute value function because calling it throws errors
    return (x < 0) ? -x : x;
}
