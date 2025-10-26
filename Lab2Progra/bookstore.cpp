#include "BookStore.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <stdexcept>


std::string BookStore::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    char* dt = std::ctime(&now);
    std::string s = dt ? std::string(dt) : std::string();
    if (!s.empty() && s.back() == '\n') s.pop_back();
    return s;
}

std::array<int,13> BookStore::stringToIsbnArray(const std::string& input) {
    std::array<int,13> out{};
    int k = 0;
    for (char c : input) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            if (k < 13) out[k++] = c - '0';
            else break;
        }
    }
    if (k != 13) throw std::invalid_argument("ISBN must contain exactly 13 digits");
    return out;
}


std::vector<int> BookStore::sortIndicesByIsbn(const std::vector<Book>& books) const {
    std::vector<int> idx(books.size());
    for (int i = 0; i < (int)books.size(); ++i) idx[i] = i;
    std::sort(idx.begin(), idx.end(), [&](int a, int b){
        return books[a].isbn < books[b].isbn;
    });
    return idx;
}



BookStore::BookStore() {
    catalogue.clear();
    audit.clear();
}


void BookStore::insertBook(Book b) {
    catalogue.push_back(b);
    std::sort(catalogue.begin(), catalogue.end());
    audit.push_front(std::string("Book added: ") + b.title);
}


int BookStore::searchBookByTitle(const std::string& title) {
    int low = 0, high = (int)catalogue.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        const std::string& t = catalogue[mid].title;

        if (t == title) {
            audit.push_front("Search by title: " + title + " FOUND. " + getCurrentTimestamp());
            return mid;
        }
        if (t < title) low = mid + 1;
        else           high = mid - 1;
    }
    audit.push_front("Search by title: " + title + " NOT FOUND. " + getCurrentTimestamp());
    return -1;
}


int BookStore::searchBookByISBN(const std::string& isbn) {
    if (catalogue.empty()) {
        audit.push_front("Search by ISBN: " + isbn + " NOT FOUND. " + getCurrentTimestamp());
        return -1;
    }

    std::array<int,13> key;
    try {
        key = stringToIsbnArray(isbn);
    } catch (const std::invalid_argument&) {
        audit.push_front("Search by ISBN: " + isbn + " NOT FOUND. " + getCurrentTimestamp());
        return -1;
    }


    std::vector<int> sortedIndices = sortIndicesByIsbn(catalogue);


    int low = 0, high = (int)sortedIndices.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        const auto& midIsbn = catalogue[sortedIndices[mid]].isbn;

        if (midIsbn == key) {
            int realIndex = sortedIndices[mid];
            audit.push_front("Search by ISBN: " + isbn + " FOUND. " + getCurrentTimestamp());
            return realIndex;
        }
        if (midIsbn < key) low = mid + 1;
        else               high = mid - 1;
    }

    audit.push_front("Search by ISBN: " + isbn + " NOT FOUND. " + getCurrentTimestamp());
    return -1;
}
