#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <limits>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string course;
};

vector<Student> students;

void loadData() {
    students.clear();
    ifstream file("students.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string id, name, age, course;

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, course, '|');

        if (!id.empty() && !age.empty()) {
            students.push_back({
                stoi(id), name, stoi(age), course
            });
        }
    }
    file.close();
}

void saveData() {
    ofstream file("students.txt");

    for (const auto &s : students) {
        file << s.id << "|" << s.name << "|"
             << s.age << "|" << s.course << "\n";
    }

    file.close();
}

void addStudent() {
    Student s;

    cout << "Enter Student ID: ";
    cin >> s.id;

    for (const auto &x : students) {
        if (x.id == s.id) {
            cout << "ID already exists!\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Course: ";
    getline(cin, s.course);

    students.push_back(s);
    saveData();

    cout << "Student added successfully!\n";
}

void displayStudents() {
    loadData();

    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    for (const auto &s : students) {
        cout << "\nID: " << s.id;
        cout << "\nName: " << s.name;
        cout << "\nAge: " << s.age;
        cout << "\nCourse: " << s.course << "\n";
    }
}

void updateStudent() {
    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    for (auto &s : students) {
        if (s.id == id) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Course: ";
            getline(cin, s.course);

            saveData();
            cout << "Student updated successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

void deleteStudent() {
    int id;
    cout << "Enter Student ID to delete: ";
    cin >> id;

    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == id) {
            students.erase(it);
            saveData();
            cout << "Student deleted successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

int main() {
    int choice;
    loadData();

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}