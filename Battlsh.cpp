// Battleship (console) 
//
// Legend:
//   ' ' empty/unknown   '*' ship   'X' hit   '~' miss / known water   '#' buffer cell next to a ship
//
// Rules: 4 one-deck, 3 two-deck, 2 three-deck, 1 four-deck boat. Boats may not touch (even diagonally).

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
using namespace std;

char userField[10][10];       // your boats
char compField[10][10];       // computer's boats (hidden from the player)
char userShootField[10][10];  // what you know about the computer's field
char compShootField[10][10];  // what the computer knows about your field

int compSunk[5] = {};   // compSunk[len] = how many computer boats of that length are sunk

// ---------- helpers ----------

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "Press Enter to continue...";
    cin.get();
}

// Reads an integer in [lo, hi]; keeps asking until the input is valid.
int readInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        if (cin.eof()) {
            exit(0);  // input closed, avoid an infinite loop
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number from " << lo << " to " << hi << "." << endl;
    }
}

// ---------- drawing ----------

void initializeFields() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            userField[i][j] = ' ';
            compField[i][j] = ' ';
            userShootField[i][j] = ' ';
            compShootField[i][j] = ' ';
        }
    }
}

void showField(char field[10][10]) {
    cout << "   ";
    for (int j = 0; j < 10; j++) {
        cout << "  " << j << " ";
    }
    cout << endl;

    for (int i = 0; i < 10; i++) {
        if (i > 0) {
            cout << "  ";
            for (int j = 0; j < 10; j++) {
                cout << "----";
            }
            cout << "--" << endl;
        }
        cout << i;
        for (int j = 0; j < 10; j++) {
            cout << " | " << field[i][j];
        }
        cout << " | " << endl;
    }
}

// Prints how many boats of each size are still afloat.
void showShipsLeft(const string& owner, int sunk[5]) {
    cout << owner << " ships left: ";
    for (int len = 4; len >= 1; len--) {
        cout << len << "-deck x" << (5 - len) - sunk[len] << "  ";
    }
    cout << endl;
}

// Shows your own field and what you know about the enemy (NOT the enemy's real ships).
void showFields() {
    cout << "Your field" << endl;
    showField(userField);
    cout << endl << "Enemy field (your shots)" << endl;
    showField(userShootField);
    showShipsLeft("Enemy", compSunk);
    cout << endl;
}

// ---------- placement ----------

// direction1: true = vertical, false = horizontal
// direction2: true = down/right, false = up/left
bool borderCheck(int row, int col, int length, bool direction1, bool direction2) {
    if (row < 0 || row > 9 || col < 0 || col > 9) {
        return false;
    }
    if (direction1) {
        if (direction2) {  // vertical, down
            return row + length - 1 < 10;
        }
        else {             // vertical, up
            return row - length + 1 >= 0;
        }
    }
    else {
        if (direction2) {  // horizontal, right
            return col + length - 1 < 10;
        }
        else {             // horizontal, left
            return col - length + 1 >= 0;
        }
    }
}

bool isEmpty(int row, int col, int length, bool direction1, bool direction2, char field[10][10]) {
    for (int i = 0; i < length; i++) {
        int newRow = row + (direction1 ? (direction2 ? i : -i) : 0);
        int newCol = col + (direction1 ? 0 : (direction2 ? i : -i));

        if (newRow < 0 || newRow > 9 || newCol < 0 || newCol > 9 || field[newRow][newCol] != ' ') {
            return false;  // not empty / out of range
        }
    }
    return true;
}

// Assumes borderCheck and isEmpty were already checked by the caller.
void placeBoat(int row, int col, int length, bool direction1, bool direction2, char field[10][10]) {
    for (int i = 0; i < length; i++) {
        int newRow = row + (direction1 ? (direction2 ? i : -i) : 0);
        int newCol = col + (direction1 ? 0 : (direction2 ? i : -i));
        field[newRow][newCol] = '*';
    }

    // buffer around the boat so boats never touch
    for (int i = 0; i < length; i++) {
        int newRow = row + (direction1 ? (direction2 ? i : -i) : 0);
        int newCol = col + (direction1 ? 0 : (direction2 ? i : -i));

        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                int r = newRow + x;
                int c = newCol + y;
                if (r >= 0 && r <= 9 && c >= 0 && c <= 9 && field[r][c] == ' ') {
                    field[r][c] = '#';
                }
            }
        }
    }
}

// Places all 10 boats randomly on the given field (works for both players).
void randomFill(char field[10][10]) {
    bool done = false;

    while (!done) {
        // start from a clean field
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                field[i][j] = ' ';
            }
        }

        int attempts = 0;
        bool failed = false;

        // biggest boats first so they always find room
        for (int length = 4; length >= 1 && !failed; length--) {
            int count = 5 - length;  // 4-deck: 1, 3-deck: 2, 2-deck: 3, 1-deck: 4
            int placedCount = 0;

            while (placedCount < count) {
                if (++attempts > 10000) {  // very unlikely, restart the whole layout
                    failed = true;
                    break;
                }

                int row = rand() % 10;
                int col = rand() % 10;
                bool direction1 = rand() % 2;
                bool direction2 = rand() % 2;

                if (borderCheck(row, col, length, direction1, direction2) &&
                    isEmpty(row, col, length, direction1, direction2, field)) {
                    placeBoat(row, col, length, direction1, direction2, field);
                    placedCount++;
                }
            }
        }

        done = !failed;
    }
}

void userFill() {
    cout << "1 - place boats manually\n2 - place boats randomly\n";
    if (readInt("Your choice: ", 1, 2) == 2) {
        int keep;
        do {
            randomFill(userField);
            clearScreen();
            showField(userField);
            keep = readInt("Keep this layout? (1 = yes, 0 = new layout): ", 0, 1);
        } while (keep == 0);
        return;
    }

    // index = boat length
    int remaining[5] = { 0, 4, 3, 2, 1 };
    const char* names[5] = { "", "One-deck", "Two-deck", "Three-deck", "Four-deck" };
    int placed = 0;

    while (placed < 10) {
        clearScreen();
        cout << "Your field" << endl;
        showField(userField);
        cout << endl << "Place your boats ('#' = too close to another boat)" << endl;
        for (int k = 1; k <= 4; k++) {
            int len = 5 - k;
            cout << k << ". " << names[len] << " boats (remaining: " << remaining[len] << ")" << endl;
        }

        int choice = readInt("Choose a boat type (1-4): ", 1, 4);
        int length = 5 - choice;

        if (remaining[length] == 0) {
            cout << "You already placed all your " << names[length] << " boats." << endl;
            pauseScreen();
            continue;
        }

        int row = readInt("Enter the starting row (0-9): ", 0, 9);
        int col = readInt("Enter the starting column (0-9): ", 0, 9);

        bool vertical = true;
        bool positive = true;
        if (length > 1) {
            vertical = readInt("Direction: 1 for vertical, 0 for horizontal: ", 0, 1) == 1;
            positive = readInt("Orientation: 1 to go down/right, 0 to go up/left: ", 0, 1) == 1;
        }

        if (!borderCheck(row, col, length, vertical, positive)) {
            cout << "Boat goes out of the borders. Try again." << endl;
            pauseScreen();
            continue;
        }

        if (!isEmpty(row, col, length, vertical, positive, userField)) {
            cout << "That space is occupied or too close to another boat. Try again." << endl;
            pauseScreen();
            continue;
        }

        placeBoat(row, col, length, vertical, positive, userField);
        remaining[length]--;
        placed++;
    }

    clearScreen();
    showField(userField);
    cout << "All boats are placed!" << endl;
    pauseScreen();
}

// ---------- shooting ----------

bool winCheck(char field[10][10]) {
    for (int row = 0; row < 10; row++) {
        for (int col = 0; col < 10; col++) {
            if (field[row][col] == '*') {
                return false;  // boats left
            }
        }
    }
    return true;  // no boats left
}

// Collects all cells of the ship that contains (r, c).
// Boats never touch, so orthogonally connected '*' / 'X' cells belong to exactly one boat.
void collectShip(int r, int c, char field[10][10], bool seen[10][10],
    int cells[][2], int& n, bool& alive) {
    if (r < 0 || r > 9 || c < 0 || c > 9 || seen[r][c]) {
        return;
    }
    if (field[r][c] != '*' && field[r][c] != 'X') {
        return;
    }

    seen[r][c] = true;
    if (field[r][c] == '*') {
        alive = true;
    }
    cells[n][0] = r;
    cells[n][1] = c;
    n++;

    collectShip(r + 1, c, field, seen, cells, n, alive);
    collectShip(r - 1, c, field, seen, cells, n, alive);
    collectShip(r, c + 1, field, seen, cells, n, alive);
    collectShip(r, c - 1, field, seen, cells, n, alive);
}

// If the ship hit at (r, c) on 'field' is completely destroyed, returns its length (otherwise 0).
// When it is destroyed, the water around it is marked with '~' on markField (the shooter's view).
int sinkCheck(int r, int c, char field[10][10], char markField[10][10]) {
    bool seen[10][10] = {};
    int cells[16][2];
    int n = 0;
    bool alive = false;

    collectShip(r, c, field, seen, cells, n, alive);
    if (alive) {
        return 0;
    }

    for (int k = 0; k < n; k++) {
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                int nr = cells[k][0] + dr;
                int nc = cells[k][1] + dc;
                if (nr >= 0 && nr < 10 && nc >= 0 && nc < 10 && markField[nr][nc] == ' ') {
                    markField[nr][nc] = '~';
                }
            }
        }
    }
    return n;  // length of the sunk ship
}

// The player shoots until they miss or win.
void userShoot() {
    while (true) {
        int row = readInt("Enter the row to attack (0-9): ", 0, 9);
        int col = readInt("Enter the column to attack (0-9): ", 0, 9);

        if (userShootField[row][col] != ' ') {
            cout << "You already shot here, or it's known water. Choose another spot." << endl;
            continue;
        }

        string msg;
        bool hit = (compField[row][col] == '*');

        if (hit) {
            compField[row][col] = 'X';
            userShootField[row][col] = 'X';
            msg = "Hit!";
            int sunk = sinkCheck(row, col, compField, userShootField);
            if (sunk) {
                compSunk[sunk]++;
                msg += " You sank a " + to_string(sunk) + "-deck ship!";
            }
        }
        else {
            userShootField[row][col] = '~';
            msg = "Miss!";
        }

        clearScreen();
        cout << "Your shots" << endl;
        showField(userShootField);
        showShipsLeft("Enemy", compSunk);
        cout << msg << endl;

        if (!hit) {
            pauseScreen();
            return;
        }
        if (winCheck(compField)) {
            return;  // main announces the winner
        }
    }
}

// The computer shoots until it misses or wins. What happened is appended to 'log'.
void compShoot(string& log) {
    while (true) {
        int row = rand() % 10;
        int col = rand() % 10;

        if (compShootField[row][col] != ' ') {
            continue;  // already shot here or known water
        }

        string where = "(" + to_string(row) + ", " + to_string(col) + ")";

        if (userField[row][col] == '*') {
            userField[row][col] = 'X';
            compShootField[row][col] = 'X';
            log += "Computer hits your ship at " + where + "\n";

            if (sinkCheck(row, col, userField, compShootField)) {
                log += "Computer sank one of your ships!\n";
            }
            if (winCheck(userField)) {
                return;  // main announces the winner
            }
        }
        else {
            compShootField[row][col] = '~';
            userField[row][col] = '~';  // so you can see where it missed
            log += "Computer missed at " + where + "\n";
            return;
        }
    }
}

// ---------- main ----------

int main() {
#ifdef _WIN32
    system("color 1F");
#endif
    srand(static_cast<unsigned>(time(0)));

    initializeFields();
    userFill();
    randomFill(compField);

    while (true) {
        clearScreen();
        showFields();

        userShoot();
        if (winCheck(compField)) {
            cout << "You win!" << endl;
            break;
        }

        string log;
        compShoot(log);

        clearScreen();
        cout << log << endl;
        cout << "Your field" << endl;
        showField(userField);

        if (winCheck(userField)) {
            cout << "Computer wins!" << endl;
            break;
        }

        pauseScreen();
    }

    pauseScreen();
    return 0;
}

