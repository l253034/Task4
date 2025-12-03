#include <iostream>
using namespace std;

char a[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
char turn = 'X';
int row, col;
bool draw = false;

void display() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
    
    cout << "\n\n\n\n";
    cout << "\t \t you are playing tick cross" << endl;
    cout << "\t \tplayer 1[X]\n\t \tplayer 2[O]" << endl;
    cout << endl;
    cout << "\t\t\t         |        |         " << endl;
    cout << "\t\t\t    " << a[0][0] << "    |    " << a[0][1] << "   |     " << a[0][2] << "   " << endl;
    cout << "\t\t\t         |        |         " << endl;
    cout << "\t\t\t----------------------------" << endl;
    cout << "\t\t\t         |        |         " << endl;
    cout << "\t\t\t    " << a[1][0] << "    |    " << a[1][1] << "   |     " << a[1][2] << "   " << endl;
    cout << "\t\t\t         |        |         " << endl;
    cout << "\t\t\t----------------------------" << endl;
    cout << "\t\t\t         |        |         " << endl;
    cout << "\t\t\t    " << a[2][0] << "    |    " << a[2][1] << "   |     " << a[2][2] << "   " << endl;
    cout << "\t\t\t         |        |         " << endl;
}

void playerturn() {
    int choice;
    
    if (turn == 'X') {
        cout << "\t\t\tplayer 1's turn[X]: ";
    } else {
        cout << "\t\t\tplayer 2's turn[O]: ";
    }
    
    cin >> choice;
    
    switch (choice) {
        case 1:
            row = 0; col = 0;
            break;
        case 2:
            row = 0; col = 1;
            break;   
        case 3:
            row = 0; col = 2;
            break;
        case 4:
            row = 1; col = 0;
            break;
        case 5:
            row = 1; col = 1;
            break; 
        case 6:
            row = 1; col = 2;
            break; 
        case 7:
            row = 2; col = 0;
            break; 
        case 8:
            row = 2; col = 1;
            break; 
        case 9:
            row = 2; col = 2;
            break;     
        default:
            cout << "Invalid choice! Please choose a number between 1-9." << endl;
            playerturn();
            return;
    }

    if (turn == 'X' && a[row][col] != 'X' && a[row][col] != 'O') {
        a[row][col] = 'X';
        turn = 'O';
    } else if (turn == 'O' && a[row][col] != 'X' && a[row][col] != 'O') {
        a[row][col] = 'O';
        turn = 'X';
    } else {
        cout << "Box already filled! Please choose another box." << endl;
        playerturn();
        return;
    }
    display();
}

bool gameover() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        // Fixed bug: was a[0][1] now correctly a[0][i]
        if (a[i][0] == a[i][1] && a[i][0] == a[i][2] || a[0][i] == a[1][i] && a[0][i] == a[2][i]) {
            return false;
        }
    }

    // Check diagonals
    if (a[0][0] == a[1][1] && a[0][0] == a[2][2]) {
        return false;
    }
    if (a[0][2] == a[1][1] && a[0][2] == a[2][0]) {
        return false;
    }

    // Check if any empty cells remain
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (a[i][j] != 'X' && a[i][j] != 'O') {
                return true;
            }
        }
    }

    draw = true;
    return false;
}

int main() {
    while (gameover()) {
        display();
        playerturn();
        gameover();
    }
    
    if (turn == 'X' && draw == false) {
        cout << "Player 2 wins!" << endl;
    } else if (turn == 'O' && draw == false) {
        cout << "Player 1 wins!" << endl;
    } else {
        cout << "Game draw!" << endl;
    }
    
    return 0;
}
