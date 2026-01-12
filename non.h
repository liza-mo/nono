#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

struct Nonogram {
    int r, c;                       
    vector<vector<char>> board;    
    vector<vector<int>> rh;         
    vector<vector<int>> ch;         
    vector<vector<char>> sol;       
};


void display();
bool check();
void solveSimple();
void solveManual();
void solveNonogram();
void save();
void addFromImage();
void selectPuzzle();
void initPuzzles();
void showRules();
