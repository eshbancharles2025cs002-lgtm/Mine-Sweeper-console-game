#include <iostream>
#include <iomanip>
#include <vetor>
#inlcude <queue>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX_SIZE = 16;
struct Cell{
int row;
int col;
};
class Minsweeper {
private:
int rows;
int cols;
int mines;
int internalBoard[MAX_SIZE][MAX_SIZE];
vector <vector<char>> renderBoard;
bool gameOver;
bool won;
int safeCellsLeft;
public:
Minesweeper(int difficulty) {
if(difficulty == 1) {
rows = 9;
cols = 9;
mines = 10;
}
else if(difficulty == 2) {
rows = 12;
cols = 12;
mines = 25;
}
else {
rows = 16;
cols = 16;
mines = 40;
}
gameOver = false;
won = false;
safeCellLeft = rows * cols - mines;
for (int r=0 ; r < MAX_SIZE ; r++){
for (int c=0 ; c < MAX_SIZE ; c++){
internalBoard[r][c] = 0;
}
}
renderBoard = vactor <vector<char>>(rows,vector<char>(cols, '#'));
placeMines();
calculateNumber();
}
void placeMines() {
  int placed = 0;
while (placed < mines) {
int r = rand() % rows;
int c = rand () % cols;
if (internalBoard[r][c] !=-1) {
internalBoard[r][c] = -1;
placed++;
}
}
}
bool isVaild(int r, int c) {
  return r >= 0 && r < rows && c >= 0 && c < cols;
}
int countNeighborMines(int r, int c) {
  int count = 0;
for (int dr = -1; dr <= 1; dr++) {
for (int dc = -1; dc <= 1; dc++) {
int nr = r + dr;
int nc = c + dc;
if (isValid(nr,nc) && internalBoard[nr][nc] == -1){
count++;
}
}
}
return count;
}
void calculateNumber() {
for (int r = 0; r < rows; r++) {
for (int c = 0; c < cols; c+++){
if (internalBoard[r][c] != -1) {
internalBoard[r][c] = countNeighborMines(r,c);
}
}
}
}
void printBoard() {
  cout << "\n  ";
for (int c = 0; c < cols; c++) {
cout << setw(3) << c+1;
}
cout << "\n ";
for ( int r = 0; r < rows; r++) {
cout << setw(3) << r+1 << " ";
for ( int c = 0; c < cols; c++) {
cout << setw(3) << renderBoard[r][c];
}
cout << "\n ";
}
cout << "\n ";
}
void reavelCell( int r, int c) {
  if (internalBoard[r][c] == 0) {
renderBoard[r][c] = '.';
  }
else {
renderBoard[r][c] = '0' + internalBoard[r][c];
}
selfCellsLeft--;
}
void openEmptyCells(int startRow , int startCol) {
  queue<cell> q;
revealCell(startRow,startCol);
if (internalBoard[startRow][startCol] != 0) {
return;
}
q.push({startRow,startCol});
while (!q.empty()) {
cell current = q.front();
q.pop();
for (int dr = -1; dr <= 1; dr++) {
for (int dc = -1; dc <= 1; dc++) {
int nr = current.row + dr;
int nc = current.col + dc;
if(isValid(nr,nc) && renderBoard[nr][nc] == '#') {
reavelCell(nr,nc);
if(internalBoard[nr][nc] == 0) {
q.push({nr,nc});
}
}
}
}
}
}
  
