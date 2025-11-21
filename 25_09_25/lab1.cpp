#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int id;
    string name;
    string email;
};

int main() {
    int opt = 1;
    int num;

    while (opt != 2) {

        cout << "Enter number of students: ";
        cin >> num;
        cin.ignore(); // clear leftover newline

        vector<Student> students(num);

        for (int i = 0; i < num; i++) {
            cout << "\nStudent " << i + 1 << " Details:\n";

            cout << "Enter name: ";
            getline(cin, students[i].name);

            cout << "Enter id: ";
            cin >> students[i].id;
            cin.ignore();

            cout << "Enter email: ";
            getline(cin, students[i].email);
        }

        cout << "\n---- STUDENT LIST ----\n";
        for (int i = 0; i < num; i++) {
            cout << "\nStudent " << i + 1 << " Details:\n";
            cout << "Name : " << students[i].name << "\n";
            cout << "ID   : " << students[i].id << "\n";
            cout << "Email: " << students[i].email << "\n";
        }

        cout << "\nContinue? (1 YES, 2 NO): ";
        cin >> opt;
    }

    return 0;
}
