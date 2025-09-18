// Book.cpp
#include "Book.h"

Book::Book() { available = true; issuedTo = -1; }
bool Book::isAvailable() const { return available; }
int Book::getId() const { return id; }
const char* Book::getTitle() const { return title; }
int Book::getIssuedTo() const { return issuedTo; }
void Book::setIssuedTo(int studentId) { issuedTo = studentId; available = (studentId == -1); }

void Book::input() {
    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore();
    cout << "Enter Book Title: ";
    cin.getline(title, 100);
    cout << "Enter Author Name: ";
    cin.getline(author, 100);
    available = true;
}

void Book::display() {
    cout << "ID: " << id << " | Title: " << title << " | Author: " << author << " | Available: " << (available ? "Yes" : "No") << endl;
}

void Book::saveToFile() {
    ofstream fout("books.txt", ios::app);
    fout << id << '\t' << title << '\t' << author << '\t' << available << '\t' << issuedTo << endl;
    fout.close();
}

void Book::showAll() {
    ifstream fin("books.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    cout << "\n--- Book List ---\n";
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        cout << "ID: " << id << " | Title: " << title << " | Author: " << author << " | Available: " << (availableInt ? "Yes" : "No") << " | Issued To: " << (issuedTo == -1 ? "None" : to_string(issuedTo)) << endl;
        found = true;
    }
    if (!found) {
        cout << "No book data to show.\n";
    }
    fin.close();
}

void Book::searchByTitle(const char* searchTitle) {
    ifstream fin("books.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        if (strcmp(title, searchTitle) == 0) {
            cout << "ID: " << id << " | Title: " << title << " | Author: " << author << " | Available: " << (availableInt ? "Yes" : "No") << endl;
            found = true;
        }
    }
    if (!found) cout << "No book found with that title.\n";
    fin.close();
}

void Book::issueBook(int bookId, int studentId) {
    ifstream fin("books.txt");
    ofstream fout("books_temp.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        if (id == bookId && availableInt) {
            fout << id << '\t' << title << '\t' << author << '\t' << 0 << '\t' << studentId << endl;
            found = true;
        } else {
            fout << id << '\t' << title << '\t' << author << '\t' << availableInt << '\t' << issuedTo << endl;
        }
    }
    fin.close(); fout.close();
    remove("books.txt"); rename("books_temp.txt", "books.txt");
    if (found) cout << "Book issued successfully!\n";
    else cout << "Book not available or not found.\n";
}

void Book::returnBook(int bookId) {
    ifstream fin("books.txt");
    ofstream fout("books_temp.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        if (id == bookId && !availableInt) {
            fout << id << '\t' << title << '\t' << author << '\t' << 1 << '\t' << -1 << endl;
            found = true;
        } else {
            fout << id << '\t' << title << '\t' << author << '\t' << availableInt << '\t' << issuedTo << endl;
        }
    }
    fin.close(); fout.close();
    remove("books.txt"); rename("books_temp.txt", "books.txt");
    if (found) cout << "Book returned successfully!\n";
    else cout << "Book not found or not issued.\n";
}

void Book::deleteBook(int bookId) {
    ifstream fin("books.txt");
    ofstream fout("books_temp.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    bool found = false;
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        if (id == bookId) {
            found = true;
            continue;
        }
        fout << id << '\t' << title << '\t' << author << '\t' << availableInt << '\t' << issuedTo << endl;
    }
    fin.close(); fout.close();
    remove("books.txt"); rename("books_temp.txt", "books.txt");
    if (found) cout << "Book deleted successfully!\n";
    else cout << "Book not found.\n";
}

void Book::showBooksIssuedToStudent(int studentId) {
    ifstream fin("books.txt");
    int id, availableInt, issuedTo;
    char title[100], author[100];
    bool found = false;
    cout << "\n--- Books Issued to Student ID " << studentId << " ---\n";
    while (fin >> id) {
        fin.get();
        fin.getline(title, 100, '\t');
        fin.getline(author, 100, '\t');
        fin >> availableInt;
        fin.get();
        fin >> issuedTo;
        fin.ignore(100, '\n');
        if (issuedTo == studentId) {
            cout << "ID: " << id << " | Title: " << title << " | Author: " << author << endl;
            found = true;
        }
    }
    if (!found) cout << "No books issued to this student.\n";
    fin.close();
}
