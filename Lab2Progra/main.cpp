
#include <iostream>
#include <string>
#include "BookStore.h"

static void printBook(const Book& b) {
    std::cout << "Title : " << b.title  << "\n";
    std::cout << "Author: " << b.author << "\n";
    std::cout << "ISBN  : ";
    for (int i = 0; i < 13; ++i) std::cout << b.isbn[i];
    std::cout << "\n";
}

static bool parseInt(const std::string& s, int& out) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (...) { return false; }
}

int main() {
    BookStore store;
    int option = 0;
    std::string line;

    do {
        std::cout << "\n MENU \n"
                  << "1) Insert book\n"
                  << "2) Search by title \n"
                  << "3) Search by ISBN   \n"
                  << "4) Show audit log\n"
                  << "5) Exit\n"
                  << "Select option: ";
        std::cout.flush();

        if (!std::getline(std::cin, line)) {

            std::cout << "\nInput stream closed. Exiting.\n";
            break;
        }
        if (!parseInt(line, option)) {
            std::cout << "Invalid option. Enter a number 1-5.\n";
            continue;
        }

        if (option == 1) {
            std::string title, author, isbnStr;

            std::cout << "Enter book title : ";
            std::getline(std::cin, title);

            std::cout << "Enter author name: ";
            std::getline(std::cin, author);

            std::cout << "Enter ISBN (13 digits; dashes/spaces allowed): ";
            std::getline(std::cin, isbnStr);

            try {
                auto arr = BookStore::stringToIsbnArray(isbnStr);
                Book b(title, author, arr);
                store.insertBook(b);
                std::cout << "Book inserted successfully.\n";
            } catch (const std::invalid_argument& e) {
                std::cout << "Error: " << e.what() << " — book not inserted.\n";
            }
        }
        else if (option == 2) {
            std::string title;
            std::cout << "Title to search: ";
            std::getline(std::cin, title);

            int idx = store.searchBookByTitle(title);
            if (idx == -1) std::cout << "Title NOT FOUND.\n";
            else { std::cout << "Found at index " << idx << ":\n"; printBook(store.catalogue[idx]); }
        }
        else if (option == 3) {
            std::string isbnStr;
            std::cout << "ISBN to search (13 digits): ";
            std::getline(std::cin, isbnStr);

            int idx = store.searchBookByISBN(isbnStr);
            if (idx == -1) std::cout << "ISBN NOT FOUND or invalid.\n";
            else { std::cout << "Found at index " << idx << ":\n"; printBook(store.catalogue[idx]); }
        }
        else if (option == 4) {
            std::cout << "\n--- AUDIT LOG (most recent first) ---\n";
            if (store.audit.empty()) std::cout << "(empty)\n";
            else for (const auto& lineLog : store.audit) std::cout << lineLog << "\n";
        }
        else if (option == 5) {
            std::cout << "Bye!\n";
        }
        else {
            std::cout << "Unknown option. Enter a number 1-5.\n";
        }

    } while (option != 5);

    return 0;
}
