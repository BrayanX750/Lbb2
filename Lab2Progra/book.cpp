#include "Book.h"

// Constructor por defecto
Book::Book() {
    title = "";
    author = "";
    isbn.fill(0);
}

// Constructor con parámetros
Book::Book(std::string t, std::string a, std::array<int, 13> i) {
    title = t;
    author = a;
    isbn = i;
}

// Operador < (para ordenar por título, luego autor y por último ISBN)
bool Book::operator<(const Book& other) const {
    if (title < other.title) return true;
    if (title > other.title) return false;

    if (author < other.author) return true;
    if (author > other.author) return false;

    return isbn < other.isbn;
}
