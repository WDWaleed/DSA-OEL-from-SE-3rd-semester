#include <iostream>
#include <string>
using namespace std;


struct Book {
    int bookId;
    string bookTitle;
    string bookAuthor;
    string bookISBN;
    bool isAvailable;
    Book* next;
};

struct User {
    int userId;
    string userName;
    string userContact;
    User* next;
};

struct Transaction {
    int transId;
    int bookId;
    int userId;
    string transType;
    string transTime;
    Transaction* next;
};

class Library {
public:
    Book* bookHead;
    User* userHead;
    Transaction* transHead;
    int bookCounter, userCounter, transCounter;

    Library() {
        bookHead = NULL;
        userHead = NULL;
        transHead = NULL;
        bookCounter = 1;
        userCounter = 1;
        transCounter = 1;
    }

    void addBook(string bookTitle, string bookAuthor, string bookISBN) {
        Book* newBook = new Book;
        newBook->bookId = bookCounter++;
        newBook->bookTitle = bookTitle;
        newBook->bookAuthor = bookAuthor;
        newBook->bookISBN = bookISBN;
        newBook->isAvailable = true;
        newBook->next = bookHead;

        bookHead = newBook;

        cout << "Book added.\n";
    }

    void addUser(string userName, string userContact) {
        User* newUser = new User;
        newUser->userId = userCounter++;
        newUser->userName = userName;
        newUser->userContact = userContact;
        newUser->next = userHead;

        userHead = newUser;

        cout << "User added.\n";
    }
    void showAllUsers() {
    if (userHead == nullptr) {
        cout << "No users available in the system.\n";
        return;
    }

    User* current = userHead;

    while (current != nullptr) {
        cout << "User ID   : " << current->userId << "\n";
        cout << "Name      : " << current->userName << "\n";
        cout << "Contact   : " << current->userContact << "\n\n";

        current = current->next;
    }
}

    Book* findBook(int id) {
        Book* temp = bookHead;
        while (temp != NULL) {
            if (temp->bookId == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    User* findUser(int id) {
        User* temp = userHead;
        while (temp != NULL) {
            if (temp->userId == id) return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void addTransaction(int bookId, int userId, string transType) {
        Transaction* t = new Transaction;
        t->transId = transCounter++;
        t->bookId = bookId;
        t->userId = userId;
        t->transType = transType;
        t->transTime = "2025-11-16";
        t->next = transHead;
        transHead = t;
    }

    void borrowBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (!book) { cout << "Book not found.\n"; return; }
        if (!user) { cout << "User not found.\n"; return; }
        if (!book->isAvailable) { cout << "Book already borrowed.\n"; return; }

        book->isAvailable = false;
        addTransaction(bookId, userId, "borrow");

        cout << "Borrowed successfully.\n";
    }

    void returnBook(int userId, int bookId) {
        Book* book = findBook(bookId);
        User* user = findUser(userId);

        if (!book) { cout << "Book not found.\n"; return; }
        if (!user) { cout << "User not found.\n"; return; }
        if (book->isAvailable) { cout << "Book isn't borrowed.\n"; return; }

        book->isAvailable = true;
        addTransaction(bookId, userId, "return");

        cout << "Book returned.\n";
    }

    void searchBook(string searchKey) {
        Book* temp = bookHead;
        bool found = false;

        while (temp != NULL) {
            if (temp->bookTitle == searchKey ||
                temp->bookAuthor == searchKey ||
                temp->bookISBN == searchKey) {

                cout << "\nBook ID: " << temp->bookId;
                cout << "\nTitle: " << temp->bookTitle;
                cout << "\nAuthor: " << temp->bookAuthor;
                cout << "\nISBN: " << temp->bookISBN;
                cout << "\nAvailable: " << (temp->isAvailable ? "Yes" : "No") << "\n";

                found = true;
            }
            temp = temp->next;
        }

        if (!found) cout << "No book found.\n";
    }

    void sortBooksByTitle() {
        if (bookHead == NULL) return;

        Book* current = bookHead;
        while (current != NULL) {
            Book* nextBook = current->next;
            while (nextBook != NULL) {
                if (current->bookTitle > nextBook->bookTitle) {

                    swap(current->bookId, nextBook->bookId);
                    swap(current->bookTitle, nextBook->bookTitle);
                    swap(current->bookAuthor, nextBook->bookAuthor);
                    swap(current->bookISBN, nextBook->bookISBN);
                    swap(current->isAvailable, nextBook->isAvailable);
                }
                nextBook = nextBook->next;
            }
            current = current->next;
        }

        cout << "Books sorted.\n";
    }

void sortBooksByAuthor() {
    if (bookHead == NULL) return;

    Book* current = bookHead;
    while (current != NULL) {
        Book* nextBook = current->next;
        while (nextBook != NULL) {
            if (current->bookAuthor > nextBook->bookAuthor) {

                swap(current->bookId, nextBook->bookId);
                swap(current->bookTitle, nextBook->bookTitle);
                swap(current->bookAuthor, nextBook->bookAuthor);
                swap(current->bookISBN, nextBook->bookISBN);
                swap(current->isAvailable, nextBook->isAvailable);
            }
            nextBook = nextBook->next;
        }
        current = current->next;
    }

    cout << "Books sorted by author.\n";
}

    void showBooks() {
        Book* temp = bookHead;
        if (!temp) {
            cout << "No books available.\n";
            return;
        }

        while (temp != NULL) {
            cout << "\nID: " << temp->bookId
                 << "\nTitle: " << temp->bookTitle
                 << "\nAuthor: " << temp->bookAuthor
                 << "\nISBN: " << temp->bookISBN
                 << "\nAvailable: " << (temp->isAvailable ? "Yes" : "No") << "\n";
            temp = temp->next;
        }
    }
    void showTransactions() {
    if (!transHead) {
        cout << "No transactions recorded.\n";
        return;
    }

    Transaction* temp = transHead;
    while (temp != nullptr) {
        cout << "Transaction ID: " << temp->transId
             << "\nBook ID: " << temp->bookId
             << "\nUser ID: " << temp->userId
             << "\nType: " << temp->transType
             << "\nDate: " << temp->transTime << "\n\n";
        temp = temp->next;
    }
}
};


// ---------------- MAIN PROGRAM ----------------

int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "\n=== Library Menu ===\n";
        cout << "1. Add Book\n";
        cout << "2. Add User\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. Sort Books by Title\n";
        cout << "7. Sort Books by Author\n";
        cout << "8. Show All Books\n";
        cout << "9. Show All Users\n";
        cout << "10. Show All Transactions\n";
        cout << "0. Exit\n";
        cout << "Your choice: ";

        cin >> choice;

        if (choice == 0) break;

        string title, author, isbn;
        string userName, userContact;
        string searchKey;
        int userId, bookId;

        switch (choice) {
            case 1:
                cin.ignore();
                cout << "Enter title: "; getline(cin, title);
                cout << "Enter author: "; getline(cin, author);
                cout << "Enter ISBN: "; getline(cin, isbn);
                lib.addBook(title, author, isbn);
                break;

            case 2:
                cin.ignore();
                cout << "Enter user name: "; getline(cin, userName);
                cout << "Enter contact: "; getline(cin, userContact);
                lib.addUser(userName, userContact);
                break;

            case 3:
                cout << "User ID: "; cin >> userId;
                cout << "Book ID: "; cin >> bookId;
                lib.borrowBook(userId, bookId);
                break;


            case 4:
                cout << "User ID: "; cin >> userId;
                cout << "Book ID: "; cin >> bookId;
                lib.returnBook(userId, bookId);
                break;

            case 5:
                cin.ignore();
                cout << "Enter search key: ";
                getline(cin, searchKey);
                lib.searchBook(searchKey);
                break;

            case 6:
                lib.sortBooksByTitle();
                break;
            case 7:
                lib.sortBooksByAuthor();
                break;

            case 8:
                lib.showBooks();
                break;
            case 9:
                cout << "\n--- All Registered Users ---\n";
                lib.showAllUsers();
                break;
            case 10:
                lib.showTransactions();
                break;


            default:
                cout << "Invalid option.\n";
        }
    }

    return 0;
}
