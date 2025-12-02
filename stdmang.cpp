#include <iostream>
#include <string>
#include <iomanip> // For formatting output (setw)
#include <limits>  // For numeric_limits

using namespace std;

// Maximum number of students that can be stored
const int MAX_STUDENTS = 100;

// Class to define the properties of a Student
class Student {
public:
    string name;
    int rollNo;
    string branch;
    float marks;

    // Default constructor (needed for creating an array of objects)
    Student() {
        rollNo = 0;
        marks = 0.0;
    }

    // Constructor to initialize a student object
    Student(string n, int r, string b, float m) {
        name = n;
        rollNo = r;
        branch = b;
        marks = m;
    }
};

// Global array to store student records and a counter for current number of students
Student students[MAX_STUDENTS];
int studentCount = 0;

// Function to check if a Roll No already exists
bool isRollNoUnique(int roll) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNo == roll) {
            return false;
        }
    }
    return true;
}

// Function to Add a new Student
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Error: Memory full! Cannot add more students.\n";
        return;
    }

    string name, branch;
    int rollNo;
    float marks;

    cout << "\n--- Add New Student ---\n";
    
    cout << "Enter Roll Number: ";
    cin >> rollNo;

    // Check if input for Roll No was valid
    if (cin.fail()) {
        cout << "Error: Invalid input. Please enter a numeric Roll No.\n";
        cin.clear(); // Clear error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
        return;
    }

    // Validation to ensure Roll No is unique
    if (!isRollNoUnique(rollNo)) {
        cout << "Error: A student with Roll No " << rollNo << " already exists!\n";
        return;
    }

    // Clear input buffer to handle string input correctly after integer input
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

    cout << "Enter Name: ";
    getline(cin, name); 

    cout << "Enter Branch: ";
    getline(cin, branch);

    cout << "Enter Marks: ";
    cin >> marks;

    // Check if input for Marks was valid
    if (cin.fail()) {
        cout << "Error: Invalid input. Please enter numeric Marks.\n";
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    // Create a new student object and add it to the array
    Student newStudent(name, rollNo, branch, marks);
    students[studentCount] = newStudent;
    studentCount++; // Increment the counter

    cout << "Student added successfully!\n";
}

// Function to Display All Students
void displayAllStudents() {
    if (studentCount == 0) {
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

    // Basic for loop to iterate through the array
    for (int i = 0; i < studentCount; i++) {
        cout << left << setw(10) << students[i].rollNo 
             << left << setw(25) << students[i].name 
             << left << setw(15) << students[i].branch 
             << left << setw(10) << students[i].marks << endl;
    }
    cout << string(60, '-') << endl;
}

// Function to Search for a student by Roll No
void searchStudent() {
    int roll;
    cout << "\nEnter Roll No to search: ";
    cin >> roll;

    // Check for valid input
    if (cin.fail()) {
        cout << "Error: Invalid input. Please enter a numeric Roll No.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    bool found = false;
    // Basic for loop to search
    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNo == roll) {
            cout << "\n--- Student Found ---\n";
            cout << "Name:   " << students[i].name << endl;
            cout << "Roll:   " << students[i].rollNo << endl;
            cout << "Branch: " << students[i].branch << endl;
            cout << "Marks:  " << students[i].marks << endl;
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

        // CRITICAL FIX: Handle invalid input AND End-Of-File (EOF)
        if (cin.fail()) {
            // If the input stream is closed/broken (EOF), we must break to avoid infinite loop
            if (cin.eof()) {
                break;
            }
            
            cin.clear(); // Reset the failed state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore the invalid input in buffer
            cout << "Invalid input! Please enter a number.\n";
            choice = 0; // Set choice to 0 so the loop continues but hits default
            continue;
        }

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