#include <iostream>
using namespace std;

int main() {
    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int mat[10][10];
    cout << "\nEnter the matrix elements:" << endl;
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

    int rotated[10][10];
    // Rotate 90° counterclockwise
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            rotated[cols - j - 1][i] = mat[i][j];
        }
    }

    cout << "\nRotated 90° Counterclockwise:" << endl;
    // Rotated matrix has size: cols x rows
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            cout << rotated[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
