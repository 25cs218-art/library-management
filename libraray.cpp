#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Book
{
private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:
    // Add book details
    void addBook()
    {
        cout << "\nEnter Book ID: ";
        cin >> bookID;

        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        issued = false;
    }

    // Display book details
    void displayBook() const
    {
        cout << "\nBook ID      : " << bookID;
        cout << "\nTitle        : " << title;
        cout << "\nAuthor       : " << author;
        cout << "\nStatus       : "
             << (issued ? "Issued" : "Available") << endl;
    }

    // Search functions
    bool searchTitle(const char search[])
    {
        return strcmp(title, search) == 0;
    }

    bool searchAuthor(const char search[])
    {
        return strcmp(author, search) == 0;
    }

    // Issue book
    void issueBook()
    {
        if (issued)
        {
            cout << "\nBook already issued!\n";
        }
        else
        {
            issued = true;
            cout << "\nBook issued successfully!\n";
        }
    }

    // Return book
    void returnBook()
    {
        if (!issued)
        {
            cout << "\nBook was not issued!\n";
        }
        else
        {
            issued = false;
            cout << "\nBook returned successfully!\n";
        }
    }

    int getBookID() const
    {
        return bookID;
    }
};

// Add new book
void addNewBook()
{
    Book b;

    ofstream file("library.dat", ios::binary | ios::app);

    b.addBook();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nBook added successfully!\n";
}

// Display all books
void displayBooks()
{
    Book b;

    ifstream file("library.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo books found!\n";
        return;
    }

    cout << "\n===== Library Books =====\n";

    while (file.read((char*)&b, sizeof(b)))
    {
        b.displayBook();
        cout << "------------------------\n";
    }

    file.close();
}

// Search book
void searchBook()
{
    Book b;
    char keyword[50];
    int choice;
    bool found = false;

    ifstream file("library.dat", ios::binary);

    cout << "\nSearch By:";
    cout << "\n1. Title";
    cout << "\n2. Author";
    cout << "\nEnter choice: ";
    cin >> choice;

    cin.ignore();

    cout << "Enter search keyword: ";
    cin.getline(keyword, 50);

    while (file.read((char*)&b, sizeof(b)))
    {
        if ((choice == 1 && b.searchTitle(keyword)) ||
            (choice == 2 && b.searchAuthor(keyword)))
        {
            b.displayBook();
            found = true;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nBook not found!\n";
    }
}

// Issue book
void issueBook()
{
    Book b;
    int id;
    bool found = false;

    fstream file("library.dat",
                 ios::binary | ios::in | ios::out);

    cout << "\nEnter Book ID to Issue: ";
    cin >> id;

    while (file.read((char*)&b, sizeof(b)))
    {
        if (b.getBookID() == id)
        {
            b.issueBook();

            int pos = (-1) * sizeof(b);

            file.seekp(pos, ios::cur);
            file.write((char*)&b, sizeof(b));

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nBook not found!\n";
    }
}

// Return book
void returnBook()
{
    Book b;
    int id;
    bool found = false;

    fstream file("library.dat",
                 ios::binary | ios::in | ios::out);

    cout << "\nEnter Book ID to Return: ";
    cin >> id;

    while (file.read((char*)&b, sizeof(b)))
    {
        if (b.getBookID() == id)
        {
            b.returnBook();

            int pos = (-1) * sizeof(b);

            file.seekp(pos, ios::cur);
            file.write((char*)&b, sizeof(b));

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nBook not found!\n";
    }
}

// Main Menu
int main()
{
    int choice;

    do
    {
        cout << "\n====== Library Management System ======\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addNewBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            cout << "\nExiting Library System...\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}