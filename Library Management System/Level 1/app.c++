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

class Library
{
private:
    unordered_map<int, Book> books;
    int count = 1;

public:
    void addBook(string title, string author, int totalCopies, int issueCopies)
    {
        books.emplace(count, Book(count, title, author, totalCopies, issueCopies));
        count++;
        cout << "Book added successfully" << endl;
    }

    void issueBook(int id)
    {
        if (!books.count(id))
        {
            cout << "Book not found" << endl;
            return;
        }

        Book &b = books[id];
        if (b.issueCopies >= b.totalCopies)
        {
            cout << "All the copies are issue and not Available" << endl;
            return;
        }

        b.issueCopies++;
        cout << "Book has been successfully issued" << endl;
    }

    void returnBook(int id)
    {
        if (!books.count(id))
        {
            cout << "Book does not belong here" << endl;
            return;
        }

        Book &b = books[id];
        if (b.issueCopies <= 0)
        {
            cout << "All books are here" << endl;
            return;
        }

        b.issueCopies--;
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
        cout << "Select any option from below\n1. Add a Book\n2. Issue a Book\n3. Return a Book\n4. Check Availability Status of a Book\n5. View Library\n6. Exit the System" << endl;
        cin >> option;

        if (option == 1)
        {
            string title;
            string author;
            int totalCopies;
            int issueCopies;
            cout << "Enter the Name of the Book" << endl;
            cin.ignore();
            getline(cin, title);
            cout << "Enter the name of the Author" << endl;
            cin.ignore();
            getline(cin, author);
            cout << "Enter the total number of copies" << endl;
            cin >> totalCopies;
            cout << "Enter the number of issue copies" << endl;
            cin >> issueCopies;
            if (issueCopies > totalCopies)
            {
                cout << "Issue copies should be less than or equal to total copies" << endl;
                continue;
            }
            lib.addBook(title, author, totalCopies, issueCopies);
        }
        else if (option == 2)
        {
            cout << "Enter the id of the Book to be Issued" << endl;
            int id;
            cin >> id;

            lib.issueBook(id);
        }
        else if (option == 3)
        {
            cout << "Enter the id of the Book to be Returned" << endl;
            int id;
            cin >> id;

            lib.returnBook(id);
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