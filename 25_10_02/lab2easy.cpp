#include <iostream>
using namespace std;

int main() {
    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int mat[10][10]; // for small sizes
    cout << "\nEnter the binary matrix (0s and 1s):" << endl;
    for (int i = 0; i < rows; i++) {
        cout << "Row " << i + 1 << ": ";
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
        }
    }

    cout << "\nYour matrix:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << mat[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;

    int maxones = 0;
    int maxrow = -1;
    for (int i = 0; i < rows; i++) {
        int count = 0;
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] == 1) count++;
        }
        if (count > maxones) {
            maxones = count;
            maxrow = i;
        }
    }

    if (maxrow == -1) {
        cout << "None of the rows has a one" << endl;
    }
    else {
        cout << "Row " << maxrow + 1 << " has the maximum number of ones" << endl;
        cout << "Number of ones: " << maxones << endl;
    }

    return 0;
}
