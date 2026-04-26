#include <iostream>
#include <fstream>
using namespace std;

class Student {
public:
    int id;
    string name;
    float marks;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nMarks: " << marks << endl;
    }
};

// Add Student
void addStudent() {
    Student s;
    ofstream file("student.txt", ios::app);

    s.input();
    file << s.id << " " << s.name << " " << s.marks << endl;

    file.close();
    cout << "\nRecord Added Successfully!\n";
}

// Display Students
void displayStudents() {
    Student s;
    ifstream file("student.txt");

    while (file >> s.id >> s.name >> s.marks) {
        s.display();
        cout << "-------------------";
    }

    file.close();
}

// Search Student
void searchStudent() {
    int id, found = 0;
    Student s;

    cout << "Enter ID to search: ";
    cin >> id;

    ifstream file("student.txt");

    while (file >> s.id >> s.name >> s.marks) {
        if (s.id == id) {
            s.display();
            found = 1;
        }
    }

    file.close();

    if (!found)
        cout << "Record Not Found!\n";
}

// Delete Student
void deleteStudent() {
    int id;
    Student s;

    cout << "Enter ID to delete: ";
    cin >> id;

    ifstream file("student.txt");
    ofstream temp("temp.txt");

    while (file >> s.id >> s.name >> s.marks) {
        if (s.id != id) {
            temp << s.id << " " << s.name << " " << s.marks << endl;
        }
    }

    file.close();
    temp.close();

    remove("student.txt");
    rename("temp.txt", "student.txt");

    cout << "Record Deleted!\n";
}

// Main Menu
int main() {
    int choice;

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchStudent(); break;
        case 4: deleteStudent(); break;
        case 5: cout << "Exiting...\n"; break;
        default: cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
