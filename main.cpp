// Student Records
// A small console program that stores students, searches them,
// and keeps the list in a text file.

#include <cctype>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "students.txt";

struct Student {
    int id;
    string name;
    int age;
    double gpa;
};

vector<Student> students;

// Reads a whole number inside [low, high]. Returns false at end of input.
bool readInt(const string &prompt, int low, int high, int &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            int parsed = stoi(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a whole number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a decimal number inside [low, high]. Returns false at end of input.
bool readDouble(const string &prompt, double low, double high, double &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            double parsed = stod(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a number from " << low
             << " to " << high << ".\n";
    }
}

// Reads a line that cannot be empty.
bool readText(const string &prompt, string &value) {
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) {
            return false;
        }
        if (!value.empty()) {
            return true;
        }
        cout << "  This field cannot be empty.\n";
    }
}

string toLower(string text) {
    for (char &c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

// Position of the student with this ID, or -1 when there is none.
int findById(int id) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void printHeader() {
    cout << left << setw(8) << "ID" << setw(28) << "Name"
         << right << setw(6) << "Age" << setw(8) << "GPA" << "\n";
    cout << string(50, '-') << "\n";
}

void printStudent(const Student &student) {
    cout << left << setw(8) << student.id << setw(28) << student.name
         << right << setw(6) << student.age
         << setw(8) << fixed << setprecision(2) << student.gpa << "\n";
}

void showAll() {
    if (students.empty()) {
        cout << "No students yet.\n";
        return;
    }
    printHeader();
    for (const Student &student : students) {
        printStudent(student);
    }
    cout << "\n" << students.size() << " student(s).\n";
}

void addStudent() {
    Student student;
    cout << "\nNew student\n";
    if (!readInt("  ID: ", 1, 999999, student.id)) {
        return;
    }
    if (findById(student.id) != -1) {
        cout << "  A student with this ID already exists.\n";
        return;
    }
    if (!readText("  Name: ", student.name)) {
        return;
    }
    if (student.name.find('|') != string::npos) {
        cout << "  The name cannot contain the '|' character.\n";
        return;
    }
    if (!readInt("  Age (15-80): ", 15, 80, student.age)) {
        return;
    }
    if (!readDouble("  GPA (0-4): ", 0.0, 4.0, student.gpa)) {
        return;
    }
    students.push_back(student);
    cout << "  Student added.\n";
}

void deleteStudent() {
    if (students.empty()) {
        cout << "No students to delete.\n";
        return;
    }
    int id = 0;
    if (!readInt("  ID of the student to delete: ", 1, 999999, id)) {
        return;
    }
    int index = findById(id);
    if (index == -1) {
        cout << "  No student with this ID.\n";
        return;
    }
    cout << "  Deleting: ";
    printStudent(students[index]);
    students.erase(students.begin() + index);
    cout << "  Student deleted.\n";
}

void searchStudents() {
    if (students.empty()) {
        cout << "No students to search.\n";
        return;
    }
    cout << "  Search by: 1) ID  2) name\n";
    int choice = 0;
    if (!readInt("  Choice: ", 1, 2, choice)) {
        return;
    }

    int found = 0;
    if (choice == 1) {
        int id = 0;
        if (!readInt("  ID: ", 1, 999999, id)) {
            return;
        }
        int index = findById(id);
        if (index != -1) {
            printHeader();
            printStudent(students[index]);
            found = 1;
        }
    } else {
        string text;
        if (!readText("  Name contains: ", text)) {
            return;
        }
        string needle = toLower(text);
        for (const Student &student : students) {
            if (toLower(student.name).find(needle) != string::npos) {
                if (found == 0) {
                    printHeader();
                }
                printStudent(student);
                ++found;
            }
        }
    }
    cout << "\n" << found << " match(es).\n";
}

void saveToFile() {
    ofstream out(DATA_FILE);
    if (!out) {
        cout << "Could not open " << DATA_FILE << " for writing.\n";
        return;
    }
    for (const Student &student : students) {
        out << student.id << '|' << student.name << '|' << student.age << '|'
            << fixed << setprecision(2) << student.gpa << "\n";
    }
    out.close();
    cout << "Saved " << students.size() << " student(s) to " << DATA_FILE << ".\n";
}

void loadFromFile() {
    ifstream in(DATA_FILE);
    if (!in) {
        cout << "No saved file yet (" << DATA_FILE << "), starting with an empty list.\n";
        return;
    }

    vector<Student> loaded;
    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        size_t first = line.find('|');
        size_t second = (first == string::npos) ? string::npos : line.find('|', first + 1);
        size_t third = (second == string::npos) ? string::npos : line.find('|', second + 1);
        if (first == string::npos || second == string::npos || third == string::npos) {
            continue; // skip a damaged line instead of crashing
        }
        try {
            Student student;
            student.id = stoi(line.substr(0, first));
            student.name = line.substr(first + 1, second - first - 1);
            student.age = stoi(line.substr(second + 1, third - second - 1));
            student.gpa = stod(line.substr(third + 1));
            loaded.push_back(student);
        } catch (const exception &) {
            continue; // skip a line with a bad number
        }
    }

    students = loaded;
    cout << "Loaded " << students.size() << " student(s) from " << DATA_FILE << ".\n";
}

int main() {
    cout << "Student Records\n";
    cout << "===============\n\n";
    loadFromFile();

    bool running = true;
    while (running) {
        cout << "\n1) Add student\n"
             << "2) Delete student\n"
             << "3) Search\n"
             << "4) Show all\n"
             << "5) Save to file\n"
             << "0) Exit\n";
        int choice = -1;
        if (!readInt("Choice: ", 0, 5, choice)) {
            break;
        }
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                deleteStudent();
                break;
            case 3:
                searchStudents();
                break;
            case 4:
                showAll();
                break;
            case 5:
                saveToFile();
                break;
            case 0:
                saveToFile();
                running = false;
                break;
            default:
                break;
        }
    }

    cout << "Bye.\n";
    return 0;
}
