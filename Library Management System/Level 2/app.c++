#include <bits/stdc++.h>

using namespace std;

class Book
{
public:
    int id;
    string title;
    string author;
    int totalCopies;
    int issueCopies;
    Book() {}
    Book(int id, string title, string author, int totalCopies, int issueCopies)
    {
        this->id = id;
        this->title = title;
        this->author = author;
        this->totalCopies = totalCopies;
        this->issueCopies = issueCopies;
    }
};

class User
{
public:
    int id;
    string name;
    User() {}

    User(int id, string name)
    {
        this->id = id;
        this->name = name;
    }
};

class Library
{
private:
    unordered_map<int, Book> books;
    unordered_map<int, User> users;
    unordered_set<long long> issued;
    int countBook = 1;
    int countUser = 1;

    long long makeKey(int bookId, int userId)
    {
        return (long long)userId * 1000000000LL + bookId;
    }

public:
    void addBook(string title, string author, int totalCopies)
    {
        books.emplace(countBook, Book(countBook, title, author, totalCopies, 0));
        countBook++;
        cout << "Book added successfully" << endl;
    }

    void addUser(string name)
    {
        users.emplace(countUser, User(countUser, name));
        countUser++;
        cout << "User added Successfully" << endl;
    }

    void issueBook(int id, int userId)
    {
        if (!books.count(id))
        {
            cout << "Book not found" << endl;
            return;
        }

        if (!users.count(userId))
        {
            cout << "User not found" << endl;
            return;
        }

        Book &b = books[id];
        if (b.issueCopies >= b.totalCopies)
        {
            cout << "All the copies are issue and not Available" << endl;
            return;
        }

        long long key = makeKey(id, userId);
        if (issued.count(key))
        {
            cout << "User has already issued the book" << endl;
            return;
        }

        b.issueCopies++;
        issued.insert(key);
        cout << "Book has been successfully issued" << endl;
    }

    void returnBook(int id, int userId)
    {
        if (!books.count(id))
        {
            cout << "Book does not belong here" << endl;
            return;
        }

        if (!users.count(userId))
        {
            cout << "User is not available" << endl;
            return;
        }

        long long key = makeKey(id, userId);
        if (!issued.count(key))
        {
            cout << "User has not borrowed the book" << endl;
            return;
        }

        Book &b = books[id];
        if (b.issueCopies <= 0)
        {
            cout << "All books are here" << endl;
            return;
        }

        b.issueCopies--;
        issued.erase(key);
        cout << "Book has been successfully returned" << endl;
    }

    void checkAvailability(int id)
    {
        if (!books.count(id))
        {
            cout << "Book is not in the library" << endl;
            return;
        }

        Book &b = books[id];

        cout << "Available Books: " << b.totalCopies - b.issueCopies << endl;
    }

    void viewAllBooks()
    {
        if (books.empty())
        {
            cout << "No books in library.\n";
            return;
        }
        for (auto &p : books)
        {
            Book b = p.second;
            cout << b.id << " | " << b.title << " | " << b.author
                 << " | Total: " << b.totalCopies
                 << " | Issued: " << b.issueCopies << endl;
        }
    }
};

int main()
{
    cout << "Welcome to Library Management System" << endl;
    Library lib;
    int option;
    while (true)
    {
        cout << "Select any option from below\n1. Add a Book\n2. Issue a Book\n3. Return a Book\n4. Check Availability Status of a Book\n5. View Library\n6. Add a User\n7. Exit the System" << endl;
        cin >> option;

        if (option == 1)
        {
            string title;
            string author;
            int totalCopies;
            cout << "Enter the Name of the Book" << endl;
            cin.ignore();
            getline(cin, title);
            cout << "Enter the name of the Author" << endl;
            cin.ignore();
            getline(cin, author);
            cout << "Enter the total number of copies" << endl;
            cin >> totalCopies;
            lib.addBook(title, author, totalCopies);
        }
        else if (option == 2)
        {
            cout << "Enter the id of the Book to be Issued" << endl;
            int id;
            cin >> id;
            cout << "Enter the id of the User" << endl;
            int userId;
            cin >> userId;

            lib.issueBook(id, userId);
        }
        else if (option == 3)
        {
            cout << "Enter the id of the Book to be Returned" << endl;
            int id;
            cin >> id;
            cout << "Enter the id of the User" << endl;
            int userId;
            cin >> userId;

            lib.returnBook(id, userId);
        }
        else if (option == 4)
        {
            cout << "Enter the id of the Book to check availability" << endl;
            int id;
            cin >> id;

            lib.checkAvailability(id);
        }
        else if (option == 5)
        {
            lib.viewAllBooks();
        }
        else if (option == 6)
        {
            string name;
            cout << "Enter the name of the user" << endl;
            cin.ignore();
            getline(cin, name);
            lib.addUser(name);
        }
        else if (option == 7)
        {
            cout << "Thank you for using Library Management System" << endl;
            break;
        }
        else
        {
            cout << "Wrong Option. Try Again" << endl;
        }
    }

    return 0;
}