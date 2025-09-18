// main.cpp
#include "Book.h"
#include "Student.h"

int main() {
    int choice;
    while (true) {
        // Main menu
        cout << "\n--- Library Management System ---\n";
        cout << "1. Admin Panel\n";
        cout << "2. Student Panel\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        if (choice == 1) {
            int adminChoice;
            // Admin menu
            cout << "\n--- Admin Panel ---\n";
            cout << "1. Add Book\n";
            cout << "2. Add Student\n";
            cout << "3. View All Books\n";
            cout << "4. View All Students\n";
            cout << "5. Delete Book\n";
            cout << "6. Delete Student\n";
            cout << "7. Issue Book\n";
            cout << "8. Return Book\n";
            cout << "9. Show Books Issued to Student\n";
            cout << "10. Back\n";
            cout << "Enter your choice: ";
            cin >> adminChoice;
            cin.ignore();
            if (adminChoice == 1) {
                // Add a new book
                Book b;
                b.input();
                b.saveToFile();
                cout << "Book added successfully!\n";
            } else if (adminChoice == 2) {
                // Add a new student
                Student s;
                s.input();
                s.saveToFile();
                cout << "Student added successfully!\n";
            } else if (adminChoice == 3) {
                // View all books
                Book::showAll();
            } else if (adminChoice == 4) {
                // View all students
                Student::showAll();
            } else if (adminChoice == 5) {
                // Delete a book
                int bookId;
                cout << "Enter Book ID to delete: ";
                cin >> bookId;
                Book::deleteBook(bookId);
            } else if (adminChoice == 6) {
                // Delete a student
                int studentId;
                cout << "Enter Student ID to delete: ";
                cin >> studentId;
                Student::deleteStudent(studentId);
            } else if (adminChoice == 7) {
                // Issue a book to a student
                int bookId, studentId;
                cout << "Enter Book ID to issue: ";
                cin >> bookId;
                cout << "Enter Student ID to issue to: ";
                cin >> studentId;
                Book::issueBook(bookId, studentId);
            } else if (adminChoice == 8) {
                // Return a book
                int bookId;
                cout << "Enter Book ID to return: ";
                cin >> bookId;
                Book::returnBook(bookId);
            } else if (adminChoice == 9) {
                // Show books issued to a student
                int studentId;
                cout << "Enter Student ID: ";
                cin >> studentId;
                Book::showBooksIssuedToStudent(studentId);
            } else if (adminChoice == 10) {
                continue;
            } else {
                cout << "Invalid choice!\n";
            }
        } else if (choice == 2) {
            int studentChoice;
            // Student menu
            cout << "\n--- Student Panel ---\n";
            cout << "1. View All Books\n";
            cout << "2. Search Book by Title\n";
            cout << "3. Back\n";
            cout << "Enter your choice: ";
            cin >> studentChoice;
            cin.ignore();
            if (studentChoice == 1) {
                // View all books
                Book::showAll();
            } else if (studentChoice == 2) {
                // Search for a book by title
                char searchTitle[100];
                cout << "Enter Book Title to search: ";
                cin.getline(searchTitle, 100);
                Book::searchByTitle(searchTitle);
            } else if (studentChoice == 3) {
                continue;
            } else {
                cout << "Invalid choice!\n";
            }
        } else if (choice == 3) {
            cout << "Exiting...\n";
            break;
        } else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
