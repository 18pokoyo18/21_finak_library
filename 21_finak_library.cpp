#include <iostream>
#include "main.h"


int main()
{
    Item* library = nullptr;
    size_t size = 0;
    read(library, size);

    int choice;

    while (true)
    {
        cout << "\n========= Library Menu =========\n";
        cout << "1  - Fill library (add multiple items)\n";
        cout << "2  - Print all items\n";
        cout << "3  - Add single item\n";
        cout << "4  - Delete item by index\n";
        cout << "5  - Sort items by type and name\n";
        cout << "6  - Search for a book (author + name)\n";
        cout << "7  - Search for a magazine (name)\n";
        cout << "8  - Select books by author\n";
        cout << "9  - Select books by genre\n";
        cout << "10 - Select magazines by year\n";
        cout << "11 - Count books by genre\n";
        cout << "12 - Delete newspapers by year\n";
        cout << "0  - Exit program\n";
        cout << "Enter your choice --> ";
        cin >> choice;

        if (choice == 0)
        {
            cout << "Exiting program..." << endl;
            break;
        }

        switch (choice)
        {
        case 1:
        {
            int count;
            cout << "Enter number of items to add --> ";
            cin >> count;
            fill_library(library, size, count);
            save(library, size);
            break;
        }
        case 2:
        {
            for (size_t i = 0; i < size; i++)
            {
                print(library[i]);
            }
            break;
        }
        case 3:
        {
            Item tmp;
            edit_item(tmp);
            add_item(library, size, tmp);
            save(library, size);
            break;
        }
        case 4:
        {
            size_t index;
            cout << "Enter index of item to delete --> ";
            cin >> index;
            if (index < size)
            {
                delete_item(library, size, index);
                save(library, size);
                cout << "Item deleted!" << endl;
            }
            else
            {
                cout << "Invalid index!" << endl;
            }
            break;
        }
        case 5:
        {
            sort_by_type_and_name(library, size);
            save(library, size);
            cout << "Library sorted by type and name!" << endl;
            break;
        }
        case 6:
        {
            char author[SIZE];
            char name[SIZE];
            cin.ignore();
            cout << "Enter author --> ";
            cin.getline(author, SIZE);
            cout << "Enter book name --> ";
            cin.getline(name, SIZE);

            if (search_book(library, size, author, name))
            {
                cout << "Book found!" << endl;
            }
            else
            {
                cout << "Book not found!" << endl;
            }
            break;
        }
        case 7:
        {
            char name[SIZE];
            cin.ignore();
            cout << "Enter magazine name --> ";
            cin.getline(name, SIZE);

            if (search_magazine(library, size, name))
            {
                cout << "Magazine found!" << endl;
            }
            else
            {
                cout << "Magazine not found!" << endl;
            }
            break;
        }
        case 8:
        {
            char author[SIZE];
            cin.ignore();
            cout << "Enter author --> ";
            cin.getline(author, SIZE);
            select_books_by_author(library, size, author);
            break;
        }
        case 9:
        {
            char genre[SIZE];
            cin.ignore();
            cout << "Enter genre --> ";
            cin.getline(genre, SIZE);
            select_books_by_genre(library, size, genre);
            break;
        }
        case 10:
        {
            size_t year;
            cout << "Enter year --> ";
            cin >> year;
            select_magazines_by_year(library, size, year);
            break;
        }
        case 11:
        {
            char genre[SIZE];
            cin.ignore();
            cout << "Enter genre --> ";
            cin.getline(genre, SIZE);
            size_t count = count_books_by_genre(library, size, genre);
            cout << "Number of books in genre \"" << genre << "\" --> " << count << endl;
            break;
        }
        case 12:
        {
            size_t year;
            cout << "Enter year --> ";
            cin >> year;
            delete_newspapers_by_year(library, size, year);
            save(library, size);
            cout << "Deleted newspapers from year " << year << endl;
            break;
        }
        default:
        {
            cout << "Invalid choice! Try again." << endl;
            break;
        }
        }
    }
}
