#include <iostream>
#include <string>
using namespace std;

const int group = 5;       
const int maxnum = 100; 

string ids[group][maxnum];
string names[group][maxnum];
string universities[group][maxnum];
int attends[group][maxnum];
int bonuses[group][maxnum];
int studentcount[group] = { 0 };

int choose_group() {
    int x;
    cout << "Please choose your group (1-5): ";
    cin >> x;

    while (x < 1 || x > group) {
        cout << "This group is not found. Try again: ";
        cin >> x;
    }

    cout << "This is the list of students IDs in this group:\n";
    for (int i = 0; i < studentcount[x - 1]; i++) {
        cout << ids[x - 1][i] << endl;
    }
    return x - 1; 
}

void add_student() {
    int g = choose_group();
    int index = studentcount[g];

    cout << "Enter student ID: ";
    cin >> ids[g][index];
    cin.ignore();
    cout << "Enter name: ";
    getline(cin, names[g][index]);
    cout << "Enter university: ";
    getline(cin, universities[g][index]);
    cout << "Enter the number of classes attended: ";
    cin >> attends[g][index];
    cout << "Enter bonus: ";
    cin >> bonuses[g][index];

    studentcount[g]++;

    cout << "New student added.\n";
}

void delete_student() {
    int g = choose_group();
    string id;
    cout << "Enter student ID you need to delete: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < studentcount[g]; i++) {
        if (ids[g][i] == id) {
            for (int j = i; j < studentcount[g] - 1; j++) {
                ids[g][j] = ids[g][j + 1];
                names[g][j] = names[g][j + 1];
                universities[g][j] = universities[g][j + 1];
                attends[g][j] = attends[g][j + 1];
                bonuses[g][j] = bonuses[g][j + 1];
            }
            studentcount[g]--;
            found = true;
            cout << "Done.\n";
            break;
        }
    }
    if (!found) cout << "Student not found.\n";
}

void edit_student() {
    int g = choose_group();
    string id;
    cout << "Enter student ID: ";
    cin >> id;

    int index = -1;
    for (int i = 0; i < studentcount[g]; i++) {
        if (ids[g][i] == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "This ID is not found.\n";
        return;
    }

    cout << "Student details:\n" << "Name: " << names[g][index] << ", Attend: " << attends[g][index] << ", Bonus: " << bonuses[g][index] << "\n";

    cout << "1 - Edit attend\n2 - Edit bonus\nChoose one of them: ";
    string choice;
    cin >> choice;

    if (choice == "1") {
        attends[g][index] += 1;
        cout << "Current attend: " << attends[g][index] << "\n";
    }
    else if (choice == "2") {
        int b;
        cout << "Enter bonus to add: ";
        cin >> b;
        bonuses[g][index] += b;
        cout << "Current bonus: " << bonuses[g][index] << "\n";
    }
    else {
        cout << "This choice is not available.\n";
    }
}

void display_student() {
    int g = choose_group();
    string id;
    cout << "Enter student ID: ";
    cin >> id;

    int index = -1;
    for (int i = 0; i < studentcount[g]; i++) {
        if (ids[g][i] == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "ID: " << ids[g][index]
        << "\nName: " << names[g][index]
        << "\nUniversity: " << universities[g][index]
        << "\nAttend: " << attends[g][index]
        << "\nBonus: " << bonuses[g][index] << "\n";
}

void check_pass() {
    int g = choose_group();
    string id;
    cout << "Enter student ID: ";
    cin >> id;

    int index = -1;
    for (int i = 0; i < studentcount[g]; i++) {
        if (ids[g][i] == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Attend = " << attends[g][index] << "\nBonus = " << bonuses[g][index] << "\n";
    if (attends[g][index] >= 10) {
        cout << "The student passed the course.\n";
    }
    else {
        cout << "The student did not pass the course.\n";
    }
}

void home_page() {
    cout << "\n\t\t####  WELCOME TO OUR WEBSITE  ####\n";
    cout << "1 - Add student\n2 - Delete student\n3 - Edit details\n4 - Display details\n5 - Check pass/fail\n";
    cout << "Please enter your choice: ";
}

int main() {
    while (true) {
        home_page();
        string choice;
        cin >> choice;

        if (choice == "1") add_student();
        else if (choice == "2") delete_student();
        else if (choice == "3") edit_student();
        else if (choice == "4") display_student();
        else if (choice == "5") check_pass();
        else {
            cout << "Invalid choice.\n";
        }

        cout << "To continue enter 'y'. To exit enter anything else: ";
        string x;
        cin >> x;
        if (x != "y") {
            cout << "Thank you for using our website.\n";
            break;
        }
    }
    return 0;
}
