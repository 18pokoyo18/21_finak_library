#include "main.h"

void add_item(Item*& library, size_t& size,const Item& item)
{
	Item* tmp = new Item[size + 1];
	for (size_t i = 0; i < size; i++)
	{
		tmp[i] = library[i];
	}
	tmp[size] = item;
	size++;
	delete[] library;
	library = tmp;
}

string get_type(Type type)
{
	switch (type)
	{
	case BOOK:
		return "Book";
	case NEWSPAPER:
		return "Newspaper";
	case MAGAZINE:
		return "Magazine";
	}
}

void fill_library(Item*& library, size_t& size, const size_t& count)
{
	for (size_t i = 0; i < count; i++)
	{
		Item tmp;
		edit_item(tmp);
		add_item(library, size, tmp);
	}
}

void edit_item(Item& item)
{
	int type;
	while (true)
	{
		cout << R"( \t Select type  --> 
						1 - Book;
						2 - Newspaper;
						3 - Magazine;
						Enter --> )";
		cin >> type;
		if (type < 1 or type > 3)
		{
			cout << "Error";
		}
		else
		{
			break;
		}
	}
	cin.clear();
	cin.ignore();
	cout << R"(
			Enter name --> )";
	cin.getline(item.name, SIZE);
	
	cout << R"(
			Enter year --> )";
	cin >> item.year;
	cin.clear();
	cin.ignore();
	switch (type)
	{
	case Type::BOOK:
		item.type = Type::BOOK;
		cout << R"(
			Enter author  -->)";
		cin.getline(item.author, SIZE);
		cout << R"(
			Enter genre --> )";
		cin.getline(item.genre, SIZE);
		break;
	case Type::NEWSPAPER:
		item.type = Type::NEWSPAPER;
		break;
	case Type::MAGAZINE:
		item.type = Type::MAGAZINE;
		break;
	}

}

void delete_item(Item*& library, size_t& size, const size_t& index)
{
	Item* tmp = new Item[--size];
	for (size_t i = 0; i < size; i++)
	{
		if (i < index)
		{
			tmp[i] = library[i];
		}
		else if (i > index)
		{
			tmp[i - 1] = library[i];
		}
	}
	delete[] library;
	library = tmp;
}

void print(Item item)
{
	cout << "\t\t Title ::" << item.name << endl;
	if (item.type == Type::BOOK)
	{
		cout << "\t\t Author ::" << item.author << endl;
		cout << "\t\t Genre ::" << item.genre << endl;
	}
	cout << "\t\t Year ::" << item.year << endl;
	
}

void read(Item*& library, size_t& size)
{
	ifstream file(path);
	if (!file.is_open())
	{
		return;
	}
	file.seekg(0, ios_base::end);
	size = file.tellg() / sizeof(Item);
	file.seekg(0, ios_base::beg);

	library = new Item[size];
	for (size_t i = 0; i < size; i++)
	{
		file.read((char*)&library[i], sizeof(Item));
	}
	file.close();
}

void save(Item*& library, size_t& size)
{
	fstream file(path, ios_base::out | ios_base::binary);
	if (!file.is_open())
	{
		return;
	}
	for (size_t i = 0; i < size; i++)
	{
		file.write((char*)&library[i], sizeof(Item));
	}
	file.close();
}

void swap_item(Item& a, Item& b)
{
    Item tmp = a;
    a = b;
    b = tmp;
}

void sort_by_type_and_name(Item* library, size_t size)
{
    for (size_t i = 0; i < size - 1; i++)
    {
        for (size_t j = i + 1; j < size; j++)
        {
            bool need_swap = false;

            if (library[i].type > library[j].type)
            {
                need_swap = true;
            }
            else if (library[i].type == library[j].type)
            {
                size_t k = 0;
                while (library[i].name[k] != '\0' && library[j].name[k] != '\0')
                {
                    if (library[i].name[k] > library[j].name[k])
                    {
                        need_swap = true;
                        break;
                    }
                    else if (library[i].name[k] < library[j].name[k])
                    {
                        break;
                    }
                    k++;
                }
                if (library[i].name[k] != '\0' && library[j].name[k] == '\0')
                {
                    need_swap = true;
                }
            }

            if (need_swap)
            {
                swap_item(library[i], library[j]);
            }
        }
    }
}

bool search_book(Item* library, size_t size, const char* author, const char* name)
{
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == BOOK)
        {
            bool author_match = true;
            bool name_match = true;

            for (size_t j = 0; ; j++)
            {
                if (library[i].author[j] != author[j])
                {
                    author_match = false;
                    break;
                }
                if (library[i].author[j] == '\0' && author[j] == '\0')
                {
                    break;
                }
            }

            for (size_t j = 0; ; j++)
            {
                if (library[i].name[j] != name[j])
                {
                    name_match = false;
                    break;
                }
                if (library[i].name[j] == '\0' && name[j] == '\0')
                {
                    break;
                }
            }

            if (author_match && name_match)
            {
                return true;
            }
        }
    }
    return false;
}

bool search_magazine(Item* library, size_t size, const char* name)
{
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == MAGAZINE)
        {
            bool name_match = true;
            for (size_t j = 0; ; j++)
            {
                if (library[i].name[j] != name[j])
                {
                    name_match = false;
                    break;
                }
                if (library[i].name[j] == '\0' && name[j] == '\0')
                {
                    break;
                }
            }

            if (name_match)
            {
                return true;
            }
        }
    }
    return false;
}

void select_books_by_author(Item* library, size_t size, const char* author)
{
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == BOOK)
        {
            bool author_match = true;
            for (size_t j = 0; ; j++)
            {
                if (library[i].author[j] != author[j])
                {
                    author_match = false;
                    break;
                }
                if (library[i].author[j] == '\0' && author[j] == '\0')
                {
                    break;
                }
            }

            if (author_match)
            {
                print(library[i]);
            }
        }
    }
}

void select_books_by_genre(Item* library, size_t size, const char* genre)
{
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == BOOK)
        {
            bool genre_match = true;
            for (size_t j = 0; ; j++)
            {
                if (library[i].genre[j] != genre[j])
                {
                    genre_match = false;
                    break;
                }
                if (library[i].genre[j] == '\0' && genre[j] == '\0')
                {
                    break;
                }
            }

            if (genre_match)
            {
                print(library[i]);
            }
        }
    }
}

void select_magazines_by_year(Item* library, size_t size, size_t year)
{
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == MAGAZINE && library[i].year == year)
        {
            print(library[i]);
        }
    }
}

size_t count_books_by_genre(Item* library, size_t size, const char* genre)
{
    size_t count = 0;
    for (size_t i = 0; i < size; i++)
    {
        if (library[i].type == BOOK)
        {
            bool genre_match = true;
            for (size_t j = 0; ; j++)
            {
                if (library[i].genre[j] != genre[j])
                {
                    genre_match = false;
                    break;
                }
                if (library[i].genre[j] == '\0' && genre[j] == '\0')
                {
                    break;
                }
            }

            if (genre_match)
            {
                count++;
            }
        }
    }
    return count;
}

void delete_newspapers_by_year(Item*& library, size_t& size, size_t year)
{
    for (size_t i = 0; i < size;)
    {
        if (library[i].type == NEWSPAPER && library[i].year == year)
        {
            delete_item(library, size, i);
        }
        else
        {
            i++;
        }
    }
}
