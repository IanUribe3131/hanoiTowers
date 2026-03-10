#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

const int diskNum = 4;
const int towerNum = 3;

string drawDisk(int size){

    if(size==0)return "    |    ";
    
    string disk="";
    int spaces=diskNum-size;

    for(int i=0; i<spaces; i++)disk += " ";
    for(int i=0; i<size*2+1; i++)disk += "=";
    for(int i=0; i<spaces; i++)disk += " ";
    
    return disk;
}

void drawTowers(const vector <int> towers[]){
    cout<<"\n";
    for(int level = diskNum-1; level >=0; --level){
        for(int t=0 ; t < towerNum; t++){
            if(level< towers[t].size()){
                cout<<drawDisk(towers[t][level])<<" ";
            }
            else{
                cout<<drawDisk(0)<<" ";
            }
        }
        cout<<"\n";
    }
    cout << "---------------------------------\n";
    cout << "  Tower 1    Tower 2    Tower 3  \n\n";
}

int main(){
    int moves, from, to;
    bool gameWon = false;

    vector <int> towers[towerNum];
    for(int i=diskNum; i>=1; --i){
        towers[0].push_back(i);
    }

    while(!gameWon){
        drawTowers(towers);

        cout << "Enter source tower and destination tower (e.g., '1 3') or '0 0' to quit: ";

        if(!(cin>> from >> to)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter numbers.\n";
            continue;
        }
        if(from == 0 && to == 0){
            cout << "Quitting game. Thanks for playing!\n";
            break;
        }

        from--;
        to--;

        if (from < 0 || from >= towerNum || to < 0 || to >= towerNum) {
            cout << "Invalid tower choice! Please choose towers between 1 and 3.\n";
            continue;
        }

        if (towers[from].empty()) {
            cout << "Source tower is empty! Try again.\n";
            continue;
        }

        int diskToMove = towers[from].back();
        if (!towers[to].empty() && towers[to].back() < diskToMove) {
            cout << "Illegal move! You cannot place a larger disk (" << diskToMove 
                 << ") on top of a smaller disk (" << towers[to].back() << ").\n";
            continue;
        }

        towers[to].push_back(diskToMove);
        towers[from].pop_back();
        moves++;

        if (towers[2].size() == diskNum) {
            drawTowers(towers);
            cout << "Congratulations! You solved the puzzle in " << moves << " moves.\n";
            gameWon = true;
        }

    }
}