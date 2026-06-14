/*
    Author: Lucien Bar
    Date: 6th June 2026
    Purpose: Project 1
*/
// System Libraries
#include <iostream> // input output 
#include <iomanip> // formatting
#include <string> // string type
#include <cstring> // lets me use char arrays for cstrings
#include <fstream> // file manipulation

using namespace std;
// turn enum
enum Turn { 
    w,
    b
};
class Pos {
    public:
        int iRow, iCol;
        int fRow, fCol;
        // Constructor
        Pos(int rank, int file) { // this constructor can be used if i dont want a move, just the position of the piece
            iRow = rank;
            iCol = file;
        }
        // constructor that includes final pos
        Pos(int irank, int ifile, int frank, int ffile) {
            iRow = irank;
            iCol = ifile;
            fRow = frank;
            fCol = ffile;
        }
        // getter
        getPos() {
            int pos[8][8] = {0};
            pos[iRow][iCol] = 1;
            return pos;
        }
};
class MoveHist { // linked list with the move history
    private:
        int SIZE;
        int *Hist = new int[SIZE]; // array of squares, each odd position is the file, each even is the rank

    public:
        // Constructor
        MoveHist() {
            SIZE = 0;
            Hist = {0};
        }
        
        // Destructor
        ~MoveHist() {
            delete[] Hist;
        }

        // Getters
        string *getHist() {
            
        }
        // Setters
        void setHist(Pos pos) {
            SIZE+=2; // increase the size by 2 so i can use this for a temporary copy array
            int *temp = new int[SIZE]; // initialize copy array
            // fill the end of the new array
            temp[SIZE - 1] = pos.fCol; // set the second to last index as the file
            temp[SIZE] = pos.fRow;  // set the last index to the rank of the new position
            // loop
            for (int i = 0; i < SIZE - 1; i++) { // this fills up to SIZE-2
                temp[i] = Hist[i];
            }
            // set Hist and then clean up
            Hist = temp;
            delete[] temp;
        }

};
// structure for each piece, there position, history, and move function
class Piece : public Pos, public MoveHist { 
    /* 
    inherit from movehistory and position such that every piece object
    also has a move history and position, and I don't have to redeclare
    variables of type Pos and MoveHist for each new piece
    */
    private:
        char info; // upper or lower case for color, letter for type
        char file[8] = {'a','b','c','d','e','f','g','h'};

    public:
        // Constructors
        Piece() { // default constructor
            MoveHist();
            Pos(0, 0);
        }
        Piece(int rank, int file) { // takes the position and determines what the piece should be
            Pos(rank, file);
            MoveHist::setHist(getPos())
        }
        // Getters
        int **getPos() {
            int curPos[8][8] = {0};
            curPos[pos.iCol][pos.iRow] == 1;
                    
            // files needs naming a through h, ranks are just i + 1
            cout << "Piece is located at: " << file[pos.iCol] << pos.iRow + 1 << "\n";
            
            return curPos;
        }
        MoveHist getHist() {
            for (int i = 0; i < ???????; i++) {
                cout << pcHist->getHist() << "\n";
            }
            return pcHist;
        }
        // Setters
        void setPos() {

        }
        void setHist() {

        }

        // move template for each individual piece
        virtual void move(int **ipos, int **fpos); 
      
};

// global game stuff
class Game { 
    private:
        char board[8][8]; // lower case black, upper case white. columns first, then rows
        Turn plyrTrn; // tells me who's turn it is
        bool gmovr; // whether game is over or not
        MoveHist glblHst; // global history list

    public:
        // Constructor

        // Getters

        // Setters


};

// function prototypes


 // main
int main() {


    return 0;
}
// functions
