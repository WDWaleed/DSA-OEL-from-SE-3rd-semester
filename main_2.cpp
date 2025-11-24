#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
using namespace std;

struct Book
{
    int bookId;
    string bookTitle;
    string bookAuthor;
    string bookISBN;
    bool isAvailable;
    Book *next;
};

struct User
{
    int userId;
    string userName;
    string userContact;
    User *next;
};

struct Transaction
{
    int transId;
    int bookId;
    int userId;
    string transType;
    string transTime;
    Transaction *next;
};

class Library
{
public:
    Book *bookHead;
    User *userHead;
    Transaction *transHead;
    int bookCounter, userCounter, transCounter;

    Library()
    {
        bookHead = nullptr;
        userHead = nullptr;
        transHead = nullptr;
        bookCounter = 1;
        userCounter = 1;
        transCounter = 1;
        loadBooks();
        loadUsers();
        loadTransactions();
    }

    ~Library()
    {
        saveBooks();
        saveUsers();
        saveTransactions();
        freeMemory();
    }

    string currentDate()
    {
        time_t t = time(nullptr);
        tm *now = localtime(&t);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", now);
        return buf;
    }

    void appendBook(Book *b)
    {
        if (!bookHead)
            bookHead = b;
        else
        {
            Book *t = bookHead;
            while (t->next)
                t = t->next;
            t->next = b;
        }
    }

    void appendUser(User *u)
    {
        if (!userHead)
            userHead = u;
        else
        {
            User *t = userHead;
            while (t->next)
                t = t->next;
            t->next = u;
        }
    }

    void appendTrans(Transaction *T)
    {
        if (!transHead)
            transHead = T;
        else
        {
            Transaction *t = transHead;
            while (t->next)
                t = t->next;
            t->next = T;
        }
    }

    Book *parseBook(string line)
    {
        stringstream ss(line);
        string id, title, author, isbn, av;
        if (!getline(ss, id, '|'))
            return nullptr;
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, isbn, '|');
        getline(ss, av);
        Book *b = new Book;
        b->bookId = stoi(id);
        b->bookTitle = title;
        b->bookAuthor = author;
        b->bookISBN = isbn;
        b->isAvailable = (av == "1");
        b->next = nullptr;
        return b;
    }

    User *parseUser(string line)
    {
        stringstream ss(line);
        string id, name, contact;
        if (!getline(ss, id, '|'))
            return nullptr;
        getline(ss, name, '|');
        getline(ss, contact);
        User *u = new User;
        u->userId = stoi(id);
        u->userName = name;
        u->userContact = contact;
        u->next = nullptr;
        return u;
    }

    Transaction *parseTrans(string line)
    {
        stringstream ss(line);
        string id, bId, uId, type, time;
        if (!getline(ss, id, '|'))
            return nullptr;
        getline(ss, bId, '|');
        getline(ss, uId, '|');
        getline(ss, type, '|');
        getline(ss, time);
        Transaction *T = new Transaction;
        T->transId = stoi(id);
        T->bookId = stoi(bId);
        T->userId = stoi(uId);
        T->transType = type;
        T->transTime = time;
        T->next = nullptr;
        return T;
    }

    void loadBooks()
    {
        ifstream file("books.txt");
        if (!file)
            return;
        string line;
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            Book *b = parseBook(line);
            appendBook(b);
            if (b->bookId >= bookCounter)
                bookCounter = b->bookId + 1;
        }
    }

    void loadUsers()
    {
        ifstream file("users.txt");
        if (!file)
            return;
        string line;
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            User *u = parseUser(line);
            appendUser(u);
            if (u->userId >= userCounter)
                userCounter = u->userId + 1;
        }
    }

    void loadTransactions()
    {
        ifstream file("transactions.txt");
        if (!file)
            return;
        string line;
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            Transaction *T = parseTrans(line);
            appendTrans(T);
            if (T->transId >= transCounter)
                transCounter = T->transId + 1;
        }
    }

    void saveBooks()
    {
        ofstream file("books.txt");
        Book *t = bookHead;
        while (t)
        {
            file << t->bookId << "|" << t->bookTitle << "|" << t->bookAuthor << "|" << t->bookISBN << "|" << (t->isAvailable ? 1 : 0) << "\n";
            t = t->next;
        }
    }

    void saveUsers()
    {
        ofstream file("users.txt");
        User *t = userHead;
        while (t)
        {
            file << t->userId << "|" << t->userName << "|" << t->userContact << "\n";
            t = t->next;
        }
    }

    void saveTransactions()
    {
        ofstream file("transactions.txt");
        Transaction *t = transHead;
        while (t)
        {
            file << t->transId << "|" << t->bookId << "|" << t->userId << "|" << t->transType << "|" << t->transTime << "\n";
            t = t->next;
        }
    }

    void freeMemory()
    {
        while (bookHead)
        {
            Book *t = bookHead;
            bookHead = bookHead->next;
            delete t;
        }
        while (userHead)
        {
            User *t = userHead;
            userHead = userHead->next;
            delete t;
        }
        while (transHead)
        {
            Transaction *t = transHead;
            transHead = transHead->next;
            delete t;
        }
    }

    void addBook(string bookTitle, string bookAuthor, string bookISBN)
    {
        Book *newBook = new Book;
        newBook->bookId = bookCounter++;
        newBook->bookTitle = bookTitle;
        newBook->bookAuthor = bookAuthor;
        newBook->bookISBN = bookISBN;
        newBook->isAvailable = true;
        newBook->next = nullptr;
        appendBook(newBook);
        cout << "Book added.\n";
    }

    void addUser(string userName, string userContact)
    {
        User *newUser = new User;
        newUser->userId = userCounter++;
        newUser->userName = userName;
        newUser->userContact = userContact;
        newUser->next = nullptr;
        appendUser(newUser);
        cout << "User added.\n";
    }

    Book *findBook(int id)
    {
        Book *temp = bookHead;
        while (temp)
        {
            if (temp->bookId == id)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    User *findUser(int id)
    {
        User *temp = userHead;
        while (temp)
        {
            if (temp->userId == id)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void addTransaction(int bookId, int userId, string transType)
    {
        Transaction *t = new Transaction;
        t->transId = transCounter++;
        t->bookId = bookId;
        t->userId = userId;
        t->transType = transType;
        t->transTime = currentDate();
        t->next = nullptr;
        appendTrans(t);
    }

    void borrowBook(int userId, int bookId)
    {
        Book *book = findBook(bookId);
        User *user = findUser(userId);
        if (!book)
        {
            cout << "Book not found.\n";
            return;
        }
        if (!user)
        {
            cout << "User not found.\n";
            return;
        }
        if (!book->isAvailable)
        {
            cout << "Book already borrowed.\n";
            return;
        }
        book->isAvailable = false;
        addTransaction(bookId, userId, "borrow");
        cout << "Borrowed successfully.\n";
    }

    void returnBook(int userId, int bookId)
    {
        Book *book = findBook(bookId);
        User *user = findUser(userId);
        if (!book)
        {
            cout << "Book not found.\n";
            return;
        }
        if (!user)
        {
            cout << "User not found.\n";
            return;
        }
        if (book->isAvailable)
        {
            cout << "Book isn't borrowed.\n";
            return;
        }
        book->isAvailable = true;
        addTransaction(bookId, userId, "return");
        cout << "Book returned.\n";
    }

    void searchBook(string searchKey)
    {
        Book *temp = bookHead;
        bool found = false;
        while (temp)
        {
            if (temp->bookTitle == searchKey || temp->bookAuthor == searchKey || temp->bookISBN == searchKey)
            {
                cout << "\nBook ID: " << temp->bookId;
                cout << "\nTitle: " << temp->bookTitle;
                cout << "\nAuthor: " << temp->bookAuthor;
                cout << "\nISBN: " << temp->bookISBN;
                cout << "\nAvailable: " << (temp->isAvailable ? "Yes" : "No") << "\n";
                found = true;
            }
            temp = temp->next;
        }
        if (!found)
            cout << "No book found.\n";
    }

    void sortBooksByTitle()
    {
        if (!bookHead)
            return;
        Book *i = bookHead;
        while (i)
        {
            Book *j = i->next;
            while (j)
            {
                if (i->bookTitle > j->bookTitle)
                    swapBooks(i, j);
                j = j->next;
            }
            i = i->next;
        }
        cout << "Books sorted.\n";
    }

    void sortBooksByAuthor()
    {
        if (!bookHead)
            return;
        Book *i = bookHead;
        while (i)
        {
            Book *j = i->next;
            while (j)
            {
                if (i->bookAuthor > j->bookAuthor)
                    swapBooks(i, j);
                j = j->next;
            }
            i = i->next;
        }
        cout << "Books sorted by author.\n";
    }

    void swapBooks(Book *a, Book *b)
    {
        swap(a->bookId, b->bookId);
        swap(a->bookTitle, b->bookTitle);
        swap(a->bookAuthor, b->bookAuthor);
        swap(a->bookISBN, b->bookISBN);
        swap(a->isAvailable, b->isAvailable);
    }

    void showBooks()
    {
        Book *temp = bookHead;
        if (!temp)
        {
            cout << "No books available.\n";
            return;
        }
        while (temp)
        {
            cout << "\nID: " << temp->bookId << "\nTitle: " << temp->bookTitle
                 << "\nAuthor: " << temp->bookAuthor << "\nISBN: " << temp->bookISBN
                 << "\nAvailable: " << (temp->isAvailable ? "Yes" : "No") << "\n";
            temp = temp->next;
        }
    }

    void showAllUsers()
    {
        User *temp = userHead;
        if (!temp)
        {
            cout << "No users available.\n";
            return;
        }
        while (temp)
        {
            cout << "User ID: " << temp->userId << "\nName: " << temp->userName
                 << "\nContact: " << temp->userContact << "\n\n";
            temp = temp->next;
        }
    }

    void showTransactions()
    {
        Transaction *temp = transHead;
        if (!temp)
        {
            cout << "No transactions recorded.\n";
            return;
        }
        while (temp)
        {
            cout << "Transaction ID: " << temp->transId << "\nBook ID: " << temp->bookId
                 << "\nUser ID: " << temp->userId << "\nType: " << temp->transType
                 << "\nDate: " << temp->transTime << "\n\n";
            temp = temp->next;
        }
    }
};

int main()
{
    Library lib;
    int choice;
    while (true)
    {
        cout << "\n=== Library Menu ===\n";
        cout << "1. Add Book\n2. Add User\n3. Borrow Book\n4. Return Book\n5. Search Book\n";
        cout << "6. Sort Books by Title\n7. Sort Books by Author\n8. Show All Books\n9. Show All Users\n";
        cout << "10. Show All Transactions\n0. Exit\nYour choice: ";
        cin >> choice;
        if (choice == 0)
            break;
        string title, author, isbn, userName, userContact, searchKey;
        int userId, bookId;
        switch (choice)
        {
        case 1:
            cin.ignore();
            cout << "Enter title: ";
            getline(cin, title);
            cout << "Enter author: ";
            getline(cin, author);
            cout << "Enter ISBN: ";
            getline(cin, isbn);
            lib.addBook(title, author, isbn);
            break;
        case 2:
            cin.ignore();
            cout << "Enter user name: ";
            getline(cin, userName);
            cout << "Enter contact: ";
            getline(cin, userContact);
            lib.addUser(userName, userContact);
            break;
        case 3:
            cout << "User ID: ";
            cin >> userId;
            cout << "Book ID: ";
            cin >> bookId;
            lib.borrowBook(userId, bookId);
            break;
        case 4:
            cout << "User ID: ";
            cin >> userId;
            cout << "Book ID: ";
            cin >> bookId;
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
            lib.showAllUsers();
            break;
        case 10:
            lib.showTransactions();
            break;
        default:
            cout << "Invalid option.\n";
        }
    }
}