#pragma once
#include <string>

class Library {
public:
    struct Book {
        std::string title;
        std::string author;
        std::string publisher;
        int year;
        int pages;
    };

private:
    Book books[100];
    int bookCount;

public:
    Library();

    void addBook(std::string t, std::string a, std::string p, int y, int pg);
    int getYear(int index) const;
    int getBookCount() const;
    std::string getBookInfo(int index) const;


    Library& operator+(int addAmount);
    Library& operator-(int removeAmount);

    Book* search(std::string text, int& foundCount) const;
    Book* search(int year, int& foundCount) const;
    Book* search(int year, int minPages, int& foundCount) const;
};