
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

struct Student {
    int rollNo;
    string name;
    int age;
    string department;
    float marks;
};

const string FILE_NAME = "students.txt";

// Check whether roll number already exists
bool rollExists(int roll) {
    ifstream file(FILE_NAME);
    Student s;

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);
        file >> s.marks;

        if (s.rollNo == roll)
            return true;
    }
    return false;
}

// Add student
void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    if (rollExists(s.rollNo)) {
        cout << "Roll Number already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file(FILE_NAME, ios::app);
    if (!file) {
        cout << "Unable to open file!\n";
        return;
    }

    file << s.rollNo << '\n'
         << s.name << '\n'
         << s.age << '\n'
         << s.department << '\n'
         << s.marks << '\n';

    cout << "\nStudent added successfully!\n";
}

// Display all students
void displayStudents() {
    ifstream file(FILE_NAME);
    Student s;
    bool found = false;

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left << setw(10) << "Roll No"
         << setw(20) << "Name"
         << setw(8) << "Age"
         << setw(20) << "Department"
         << "Marks\n";

    cout << string(70, '-') << '\n';

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);
        file >> s.marks;

        cout << left << setw(10) << s.rollNo
             << setw(20) << s.name
             << setw(8) << s.age
             << setw(20) << s.department
             << s.marks << '\n';

        found = true;
    }

    if (!found)
        cout << "No student records found.\n";
}

// Search student
void searchStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file(FILE_NAME);

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);
        file >> s.marks;

        if (s.rollNo == roll) {
            cout << "\nStudent Found!\n";
            cout << "Roll Number: " << s.rollNo << '\n';
            cout << "Name: " << s.name << '\n';
            cout << "Age: " << s.age << '\n';
            cout << "Department: " << s.department << '\n';
            cout << "Marks: " << s.marks << '\n';
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found!\n";
}

// Update student
void updateStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    ifstream file(FILE_NAME);
    ofstream temp("temp.txt");

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);
        file >> s.marks;

        if (s.rollNo == roll) {
            cout << "Enter New Name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Department: ";
            getline(cin, s.department);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            found = true;
        }

        temp << s.rollNo << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.department << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    if (found) {
        remove(FILE_NAME.c_str());
        rename("temp.txt", FILE_NAME.c_str());
        cout << "Student updated successfully!\n";
    } else {
        remove("temp.txt");
        cout << "Student not found!\n";
    }
}

// Delete student
void deleteStudent() {
    int roll;
    Student s;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file(FILE_NAME);
    ofstream temp("temp.txt");

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);
        file >> s.marks;

        if (s.rollNo == roll) {
            found = true;
            continue;
        }

        temp << s.rollNo << '\n'
             << s.name << '\n'
             << s.age << '\n'
             << s.department << '\n'
             << s.marks << '\n';
    }

    file.close();
    temp.close();

    if (found) {
        remove(FILE_NAME.c_str());
        rename("temp.txt", FILE_NAME.c_str());
        cout << "Student deleted successfully!\n";
    } else {
        remove("temp.txt");
        cout << "Student not found!\n";
    }
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Thank you for using the system!\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
