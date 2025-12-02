#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // For formatting output (setw)

using namespace std;

// Class to define the properties of a Student
class Student {
public:
    string name;
    int rollNo;
    string branch;
    float marks;

    // Constructor to initialize a student object
    Student(string n, int r, string b, float m) {
        name = n;
        rollNo = r;
        branch = b;
        marks = m;
    }
};

// Global vector to store student records
vector<Student> students;

// Function to check if a Roll No already exists
bool isRollNoUnique(int roll) {
    for (const auto& s : students) {
        if (s.rollNo == roll) {
            return false;
        }
    }
    return true;
}

// Function to Add a new Student
void addStudent() {
    string name, branch;
    int rollNo;
    float marks;

    cout << "\n--- Add New Student ---\n";
    
    cout << "Enter Roll Number: ";
    cin >> rollNo;

    // Validation to ensure Roll No is unique
    if (!isRollNoUnique(rollNo)) {
        cout << "Error: A student with Roll No " << rollNo << " already exists!\n";
        return;
    }

    // Clear input buffer to handle string input correctly after integer input
    cin.ignore(); 

    cout << "Enter Name: ";
    getline(cin, name); // getline allows names with spaces

    cout << "Enter Branch: ";
    getline(cin, branch);

    cout << "Enter Marks: ";
    cin >> marks;

    // Create a new student object and add it to the vector
    Student newStudent(name, rollNo, branch, marks);
    students.push_back(newStudent);

    cout << "Student added successfully!\n";
}

// Function to Display All Students
void displayAllStudents() {
    if (students.empty()) {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\n--- All Student Records ---\n";
    // Formatting the table header
    cout << left << setw(10) << "Roll No" 
         << left << setw(25) << "Name" 
         << left << setw(15) << "Branch" 
         << left << setw(10) << "Marks" << endl;
    cout << string(60, '-') << endl;

    // Loop through vector and print details
    for (const auto& s : students) {
        cout << left << setw(10) << s.rollNo 
             << left << setw(25) << s.name 
             << left << setw(15) << s.branch 
             << left << setw(10) << s.marks << endl;
    }
    cout << string(60, '-') << endl;
}

// Function to Search for a student by Roll No
void searchStudent() {
    int roll;
    cout << "\nEnter Roll No to search: ";
    cin >> roll;

    bool found = false;
    for (const auto& s : students) {
        if (s.rollNo == roll) {
            cout << "\n--- Student Found ---\n";
            cout << "Name:   " << s.name << endl;
            cout << "Roll:   " << s.rollNo << endl;
            cout << "Branch: " << s.branch << endl;
            cout << "Marks:  " << s.marks << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student with Roll No " << roll << " not found.\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n=== Student Record Management System ===\n";
        cout << "1. Add Student Details\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by Roll No\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}