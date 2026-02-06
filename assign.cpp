#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Book {
private:
    int id;
    string title;
    string author;
    bool isBorrowed;

public:
    Book(int bookId, string bookTitle, string bookAuthor) {
        id = bookId;
        title = bookTitle;
        author = bookAuthor;
        isBorrowed = false;
    }

    int getId() { return id; }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    bool borrowedStatus() { return isBorrowed; }

    void borrowBook() { isBorrowed = true; }
    void returnBook() { isBorrowed = false; }
};


class User {
private:
    int id;
    string name;
    vector<int> borrowedBooks; 

public:
    User(int userId, string userName) {
        id = userId;
        name = userName;
    }

    int getId() { return id; }
    string getName() { return name; }

    void borrowBook(int bookId) {
        borrowedBooks.push_back(bookId);
    }

    void returnBook(int bookId) {
        for (int i = 0; i < borrowedBooks.size(); i++) {
            if (borrowedBooks[i] == bookId) {
                borrowedBooks.erase(borrowedBooks.begin() + i);
                break;
            }
        }
    }
};

class Library {
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook(Book book) {
        books.push_back(book);
    }

    void removeBook(int bookId) {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].getId() == bookId) {
                books.erase(books.begin() + i);
                cout << "Book removed successfully\n";
                return;
            }
        }
        cout << "Book not found\n";
    }

    void addUser(User user) {
        users.push_back(user);
    }

    void displayBooks() {
        for (Book &book : books) {
            cout << book.getId() << " - "
                 << book.getTitle() << " by "
                 << book.getAuthor();

            if (book.borrowedStatus())
                cout << " [Borrowed]";
            else
                cout << " [Available]";

            cout << endl;
        }
    }

    void searchBook(string title) {
        bool found = false;

        for (Book &book : books) {
            if (book.getTitle() == title) {
                cout << "Found: " << book.getTitle()
                     << " by " << book.getAuthor() << endl;
                found = true;
            }
        }

        if (!found)
            cout << "Book not found\n";
    }

    void borrowBook(int userId, int bookId) {
        for (Book &book : books) {
            if (book.getId() == bookId && !book.borrowedStatus()) {

                for (User &user : users) {
                    if (user.getId() == userId) {
                        book.borrowBook();
                        user.borrowBook(bookId);
                        cout << "Book borrowed successfully\n";
                        return;
                    }
                }
            }
        }

        cout << "Borrowing failed\n";
    }

    void returnBook(int userId, int bookId) {
        for (Book &book : books) {
            if (book.getId() == bookId && book.borrowedStatus()) {

                for (User &user : users) {
                    if (user.getId() == userId) {
                        book.returnBook();
                        user.returnBook(bookId);
                        cout << "Book returned successfully\n";
                        return;
                    }
                }
            }
        }

        cout << "Return failed\n";
    }
};


int main() {
    Library library;

    // sample data
    library.addBook(Book(1, "Clean Code", "Robert Martin"));
    library.addBook(Book(2, "C++ Basics", "Bjarne Stroustrup"));
    library.addUser(User(1, "Alice"));

    int choice;

    do {
        cout << "\n===== LIBRARY SYSTEM MENU =====\n";
        cout << "1. Display Books\n";
        cout << "2. Search Book\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Remove Book\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            library.displayBooks();
        }

        else if (choice == 2) {
            string title;
            cout << "Enter book title: ";
            cin.ignore();
            getline(cin, title);
            library.searchBook(title);
        }

        else if (choice == 3) {
            int userId, bookId;
            cout << "Enter user ID: ";
            cin >> userId;
            cout << "Enter book ID: ";
            cin >> bookId;
            library.borrowBook(userId, bookId);
        }

        else if (choice == 4) {
            int userId, bookId;
            cout << "Enter user ID: ";
            cin >> userId;
            cout << "Enter book ID: ";
            cin >> bookId;
            library.returnBook(userId, bookId);
        }

        else if (choice == 5) {
            int bookId;
            cout << "Enter book ID to remove: ";
            cin >> bookId;
            library.removeBook(bookId);
        }

    } while (choice != 6);

    cout << "Exiting system...\n";
    return 0;
}



