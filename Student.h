// Student.h
#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Student class represents a student in the library system
class Student {
public:
    static void deleteStudent(int studentId);
private:
    int id;            // Student ID
    char name[100];    // Student name
public:
    void input();
    void display();
    void saveToFile();
    static void showAll();
};
