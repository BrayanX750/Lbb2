#include "Book.h"


Book::Book() {
    title = "";
    author = "";
    isbn.fill(0);
}


Book::Book(std::string t, std::string a, std::array<int, 13> i) {
    title = t;
    author = a;
    isbn = i;
}


bool Book::operator<(const Book& other) const {
    if (title < other.title) return true;
    if (title > other.title) return false;

    if (author < other.author) return true;
    if (author > other.author) return false;

    return isbn < other.isbn;
}
