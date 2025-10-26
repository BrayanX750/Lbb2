#ifndef BOOKSTORE_H
#define BOOKSTORE_H

#include <vector>
#include <list>
#include <string>
#include <array>
#include "Book.h"

class BookStore {
public:
    std::vector<Book> catalogue;
    std::list<std::string> audit;

    BookStore();


    void insertBook(Book b);


    int  searchBookByTitle(const std::string& title);


    std::vector<int> sortIndicesByIsbn(const std::vector<Book>& books) const;


    int  searchBookByISBN(const std::string& isbn);


    static std::array<int, 13> stringToIsbnArray(const std::string& input);
    static std::string          getCurrentTimestamp();
};

#endif // BOOKSTORE_H
