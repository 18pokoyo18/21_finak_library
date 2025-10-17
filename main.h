#pragma once
#include <iostream>
#include <fstream>
using namespace std;

enum Type
{
	BOOK = 1, NEWSPAPER, MAGAZINE
}; 

const size_t SIZE = 50;
const string path = "library.day";
struct Item
{
	Type type;
	char name[SIZE]{};
	size_t year;
	char author[SIZE]{'\0'};
	char genre[SIZE]{ '\0' };
};

void add_item(Item* &library, size_t& size, const Item& item);
string get_type(Type type);
void fill_library(Item*& library, size_t& size, const size_t& count);
void edit_item(Item& item);
void delete_item(Item*& library, size_t& size, const size_t& index);
void print(Item item);

void read(Item*& library, size_t& size);
void save(Item*& library, size_t& size);
void swap_item(Item& a, Item& b);
void sort_by_type_and_name(Item* library, size_t size);
bool search_book(Item* library, size_t size, const char* author, const char* name);
bool search_magazine(Item* library, size_t size, const char* name);
void select_books_by_author(Item* library, size_t size, const char* author);
void select_books_by_genre(Item* library, size_t size, const char* genre);
void select_magazines_by_year(Item* library, size_t size, size_t year);
size_t count_books_by_genre(Item* library, size_t size, const char* genre);
void delete_newspapers_by_year(Item*& library, size_t& size, size_t year);
