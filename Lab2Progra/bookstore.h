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
    std::list<std::string> audit;    // registros (más reciente primero)

    BookStore(); // constructor

    void insertBook(Book b);                          // inserta manteniendo orden por título
    int  searchBookByTitle(const std::string& title); // búsqueda binaria real por título
    int  searchBookByISBN(const std::string& isbn);   // búsqueda binaria real por ISBN

    std::vector<int> sortIndicesByIsbn(const std::vector<Book>&) const;
    static std::array<int,13> stringToIsbnArray(const std::string& input);
    static std::string getCurrentTimestamp();
};

#endif // BOOKSTORE_H
