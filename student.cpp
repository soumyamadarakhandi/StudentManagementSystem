
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
using namespace std;

const string FILE_NAME = "students.txt";

class Student {
public:
    int rollNo;
    string name;
    string branch;
    float marks;

    void input() {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Branch: ";
        getline(cin, branch);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() const {
        cout << left
             << setw(10) << rollNo
             << setw(25) << name
             << setw(15) << branch
             << setw(10) << marks << endl;
    }
};

// Check whether roll number already exists
bool rollExists(int roll) {
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        size_t pos = line.find('|');

        if (pos != string::npos) {
            int existingRoll = stoi(line.substr(0, pos));

            if (existingRoll == roll)
                return true;
        }
    }

    return false;
}

// Add student
void addStudent() {
    Student s;

    s.input();

    if (rollExists(s.rollNo)) {
        cout << "\nA student with this Roll Number already exists!\n";
        return;
    }

    ofstream file(FILE_NAME, ios::app);

    if (!file) {
        cout << "\nError opening file!\n";
        return;
    }

    file << s.rollNo << "|"
         << s.name << "|"
         << s.branch << "|"
         << s.marks << "\n";

    file.close();

    cout << "\nStudent added successfully!\n";
}

// Display students
void displayStudents() {
    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo student records found.\n";
        return;
    }

    Student s;
    string line;
    bool found = false;

    cout << "\n================ STUDENT RECORDS ================\n";

    cout << left
         << setw(10) << "Roll No"
         << setw(25) << "Name"
         << setw(15) << "Branch"
         << setw(10) << "Marks" << endl;

    cout << "--------------------------------------------------\n";

    while (getline(file, line)) {
        if (line.empty())
            continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos)
            continue;

        s.rollNo = stoi(line.substr(0, p1));
        s.name = line.substr(p1 + 1, p2 - p1 - 1);
        s.branch = line.substr(p2 + 1, p3 - p2 - 1);
        s.marks = stof(line.substr(p3 + 1));

        s.display();
        found = true;
    }

    file.close();

    if (!found)
        cout << "No records available.\n";
}

// Search student
void searchStudent() {
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to search: ";
    cin >> roll;

    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos)
            continue;

        int existingRoll = stoi(line.substr(0, p1));

        if (existingRoll == roll) {
            cout << "\n========== STUDENT FOUND ==========\n";
            cout << "Roll Number : " << existingRoll << endl;
            cout << "Name        : " << line.substr(p1 + 1, p2 - p1 - 1) << endl;
            cout << "Branch      : " << line.substr(p2 + 1, p3 - p2 - 1) << endl;
            cout << "Marks       : " << line.substr(p3 + 1) << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent not found.\n";
}

// Update student
void updateStudent() {
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to update: ";
    cin >> roll;

    ifstream file(FILE_NAME);
    ofstream temp("temp.txt");

    string line;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        size_t p1 = line.find('|');

        if (p1 == string::npos) {
            temp << line << "\n";
            continue;
        }

        int existingRoll = stoi(line.substr(0, p1));

        if (existingRoll == roll) {
            Student s;

            cout << "\nEnter new details:\n";
            s.rollNo = roll;

            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, s.name);

            cout << "Enter Branch: ";
            getline(cin, s.branch);

            cout << "Enter Marks: ";
            cin >> s.marks;

            temp << s.rollNo << "|"
                 << s.name << "|"
                 << s.branch << "|"
                 << s.marks << "\n";

            found = true;
        }
        else {
            temp << line << "\n";
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found)
        cout << "\nStudent updated successfully!\n";
    else
        cout << "\nStudent not found.\n";
}

// Delete student
void deleteStudent() {
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to delete: ";
    cin >> roll;

    ifstream file(FILE_NAME);
    ofstream temp("temp.txt");

    string line;

    while (getline(file, line)) {
        if (line.empty())
            continue;

        size_t p1 = line.find('|');

        if (p1 == string::npos) {
            temp << line << "\n";
            continue;
        }

        int existingRoll = stoi(line.substr(0, p1));

        if (existingRoll == roll) {
            found = true;
        }
        else {
            temp << line << "\n";
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found)
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nStudent not found.\n";
}

// Main function
int main() {
    int choice;

    do {
        cout << "\n\n============================================\n";
        cout << "        STUDENT MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "============================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank you for using Student Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
