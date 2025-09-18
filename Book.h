// Book.h
#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Book class represents a book in the library
class Book {
private:
    int id;                // Book ID
    char title[100];       // Book title
    char author[100];      // Author name
    bool available;        // Availability status
    int issuedTo;          // Student ID if issued, else -1
public:
    Book();
    bool isAvailable() const;
    int getId() const;
    const char* getTitle() const;
    int getIssuedTo() const;
    void setIssuedTo(int studentId);
    void input();
    void display();
    void saveToFile();
    static void showAll();
    static void searchByTitle(const char* searchTitle);
    static void issueBook(int bookId, int studentId);
    static void returnBook(int bookId);
    static void deleteBook(int bookId);
    static void showBooksIssuedToStudent(int studentId);
};
