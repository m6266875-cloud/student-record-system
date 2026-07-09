/*
 * Student Record System
 * -----------------------
 * A simple console-based CRUD application demonstrating:
 *  - structs
 *  - file handling (reading/writing to a .txt file so data persists)
 *  - basic input validation
 *  - functions and menu-driven program flow
 *
 * Author: Manahil
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

const string FILE_NAME = "students.txt";

struct Student {
    int rollNumber;
    string name;
    string department;
    float gpa;
};

// ---------- Utility ----------
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ---------- File Handling ----------
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string token;
        Student s;

        getline(ss, token, '|'); s.rollNumber = stoi(token);
        getline(ss, token, '|'); s.name = token;
        getline(ss, token, '|'); s.department = token;
        getline(ss, token, '|'); s.gpa = stof(token);

        students.push_back(s);
    }
    file.close();
    return students;
}

void saveStudents(const vector<Student>& students) {
    ofstream file(FILE_NAME);
    for (const auto& s : students) {
        file << s.rollNumber << "|" << s.name << "|" << s.department << "|" << s.gpa << "\n";
    }
    file.close();
}

// ---------- Core Features ----------
void addStudent(vector<Student>& students) {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNumber;
    clearInputBuffer();

    for (const auto& existing : students) {
        if (existing.rollNumber == s.rollNumber) {
            cout << "A student with this roll number already exists.\n";
            return;
        }
    }

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter GPA (0.0 - 4.0): ";
    cin >> s.gpa;
    clearInputBuffer();

    students.push_back(s);
    saveStudents(students);
    cout << "Student added successfully.\n";
}

void displayAll(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n" << left
         << setw(12) << "Roll No"
         << setw(20) << "Name"
         << setw(20) << "Department"
         << setw(6)  << "GPA" << "\n";
    cout << string(58, '-') << "\n";

    for (const auto& s : students) {
        cout << left
             << setw(12) << s.rollNumber
             << setw(20) << s.name
             << setw(20) << s.department
             << setw(6)  << fixed << setprecision(2) << s.gpa << "\n";
    }
}

void searchStudent(const vector<Student>& students) {
    int roll;
    cout << "\nEnter Roll Number to search: ";
    cin >> roll;
    clearInputBuffer();

    for (const auto& s : students) {
        if (s.rollNumber == roll) {
            cout << "\nStudent Found:\n";
            cout << "Roll Number: " << s.rollNumber << "\n";
            cout << "Name:        " << s.name << "\n";
            cout << "Department:  " << s.department << "\n";
            cout << "GPA:         " << fixed << setprecision(2) << s.gpa << "\n";
            return;
        }
    }
    cout << "No student found with roll number " << roll << ".\n";
}

void updateStudent(vector<Student>& students) {
    int roll;
    cout << "\nEnter Roll Number to update: ";
    cin >> roll;
    clearInputBuffer();

    for (auto& s : students) {
        if (s.rollNumber == roll) {
            cout << "Enter new Name: ";
            getline(cin, s.name);

            cout << "Enter new Department: ";
            getline(cin, s.department);

            cout << "Enter new GPA: ";
            cin >> s.gpa;
            clearInputBuffer();

            saveStudents(students);
            cout << "Record updated successfully.\n";
            return;
        }
    }
    cout << "No student found with roll number " << roll << ".\n";
}

void deleteStudent(vector<Student>& students) {
    int roll;
    cout << "\nEnter Roll Number to delete: ";
    cin >> roll;
    clearInputBuffer();

    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].rollNumber == roll) {
            students.erase(students.begin() + i);
            saveStudents(students);
            cout << "Record deleted successfully.\n";
            return;
        }
    }
    cout << "No student found with roll number " << roll << ".\n";
}

// ---------- Menu ----------
void showMenu() {
    cout << "\n===== Student Record System =====\n";
    cout << "1. Add Student\n";
    cout << "2. View All Students\n";
    cout << "3. Search Student\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<Student> students = loadStudents();
    int choice;

    do {
        showMenu();
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayAll(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: cout << "\nGoodbye!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}