#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <array>

class Book {
public:
    std::string title;
    std::string author;
    std::array<int, 13> isbn{}; // 13 dígitos: 0–9

    Book();
    Book(std::string title, std::string author, std::array<int, 13> isbn);

    // Orden natural: (title, author, isbn)
    bool operator<(const Book& other) const;
};

#endif
