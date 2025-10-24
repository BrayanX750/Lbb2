#include "BookStore.h"
#include <algorithm> // sort
#include <cctype>    // isdigit
#include <ctime>     // para timestamp básico
#include <iostream>  // solo si usas cout para pruebas

// Convierte string a array<int,13> (solo dígitos)
std::array<int,13> BookStore::stringToIsbnArray(const std::string& input) {
    std::array<int,13> isbn{};
    int k = 0;
    for (char c : input) {
        if (isdigit(c) && k < 13) {
            isbn[k++] = c - '0';
        }
    }
    return isbn;
}

// Devuelve timestamp simple (sin chrono)
std::string BookStore::getCurrentTimestamp() {
    time_t now = time(0);
    char* dt = ctime(&now);
    std::string s(dt);
    // elimina salto de línea final
    if (!s.empty() && s[s.size()-1] == '\n') s.pop_back();
    return s;
}

// Ordena índices por ISBN
std::vector<int> BookStore::sortIndicesByIsbn(const std::vector<Book>& v) const {
    std::vector<int> idx(v.size());
    for (int i = 0; i < (int)v.size(); ++i) idx[i] = i;
    std::sort(idx.begin(), idx.end(), [&](int a, int b){
        return v[a].isbn < v[b].isbn;
    });
    return idx;
}

// Constructor
BookStore::BookStore() {
    catalogue.clear();
    audit.clear();
}

// Inserta manteniendo orden por título
void BookStore::insertBook(Book b) {
    int low = 0, high = (int)catalogue.size() - 1, pos = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (catalogue[mid] < b) {
            low = mid + 1;
            pos = low;
        } else {
            high = mid - 1;
            pos = mid;
        }
    }
    catalogue.insert(catalogue.begin() + pos, b);
    audit.push_front(getCurrentTimestamp() + " | Inserted: " + b.title);
}

// Búsqueda binaria por título
int BookStore::searchBookByTitle(const std::string& title) {
    int low = 0, high = (int)catalogue.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (catalogue[mid].title == title) {
            audit.push_front(getCurrentTimestamp() + " | Found title: " + title);
            return mid;
        }
        if (catalogue[mid].title < title)
            low = mid + 1;
        else
            high = mid - 1;
    }
    audit.push_front(getCurrentTimestamp() + " | Title not found: " + title);
    return -1;
}

// Búsqueda binaria por ISBN
int BookStore::searchBookByISBN(const std::string& isbnStr) {
    if (catalogue.empty()) return -1;

    std::array<int,13> target = stringToIsbnArray(isbnStr);
    std::vector<int> idx = sortIndicesByIsbn(catalogue);

    int low = 0, high = (int)idx.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        const std::array<int,13>& midIsbn = catalogue[idx[mid]].isbn;

        if (midIsbn == target) {
            audit.push_front(getCurrentTimestamp() + " | Found ISBN: " + isbnStr);
            return idx[mid];
        }
        if (midIsbn < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    audit.push_front(getCurrentTimestamp() + " | ISBN not found: " + isbnStr);
    return -1;
}
