 // Student.cpp
#include "Student.h"

void Student::deleteStudent(int studentId) {
    ifstream fin("students.txt");
    ofstream fout("students_temp.txt");
    int id;
    char name[100];
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(name, 100);
        if (id == studentId) {
            found = true;
            continue;
        }
        fout << id << '\t' << name << endl;
    }
    fin.close(); fout.close();
    remove("students.txt"); rename("students_temp.txt", "students.txt");
    if (found) cout << "Student deleted successfully!\n";
    else cout << "Student not found.\n";
}

void Student::input() {
    cout << "Enter Student ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Student Name: ";
    cin.getline(name, 100);
}

void Student::display() {
    cout << "ID: " << id << " | Name: " << name << endl;
}

void Student::saveToFile() {
    ofstream fout("students.txt", ios::app);
    fout << id << '\t' << name << endl;
    fout.close();
}

void Student::showAll() {
    ifstream fin("students.txt");
    int id;
    char name[100];
    cout << "\n--- Student List ---\n";
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(name, 100);
        cout << "ID: " << id << " | Name: " << name << endl;
        found = true;
    }
    if (!found) {
        cout << "No student data to show.\n";
    }
    fin.close();
}
