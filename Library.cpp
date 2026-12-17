#include "Library.h"
#include <iostream>

using namespace std;

Library::Library() {
    bookCount = 0;
}

void Library::addBook(string t, string a, string p, int y, int pg) {
    if (bookCount >= 100) {
        throw "Бібліотека переповнена! Неможливо додати більше книг.";
    }
    if (y < 1000 || y > 2026) {
        throw "Некоректний рік видання! Рік має бути від 1000 до 2026.";
    }
    if (pg <= 0) {
        throw "Некоректна кількість сторінок! Книга повинна мати хоча б 1 сторінку.";
    }

    books[bookCount].title = t;
    books[bookCount].author = a;
    books[bookCount].publisher = p;
    books[bookCount].year = y;
    books[bookCount].pages = pg;
    bookCount++;
}

int Library::getYear(int index) const {
    if (index < 0 || index >= bookCount) {
        throw "Помилка читання: Індекс книги виходить за межі наявних!";
    }
    return books[index].year;
}

int Library::getBookCount() const {
    return bookCount;
}

string Library::getBookInfo(int index) const {
    if (index < 0 || index >= bookCount) {
        throw "Помилка: індекс книги виходить за межі наявних";
    }
    return books[index].title + " " + books[index].author + " " + books[index].publisher;
}


Library& Library::operator+(int addAmount) {
    if (bookCount + addAmount > 100) {
        throw "Помилка (+): Перевищення ліміту полиць бібліотеки!";
    }
    bookCount += addAmount;
    return *this;
}

Library& Library::operator-(int removeAmount) {
    if (bookCount - removeAmount < 0) {
        throw "Помилка (-): Неможливо списати більше книг, ніж є у бібліотеці!";
    }
    bookCount -= removeAmount;
    return *this;
}

Library::Book* Library::search(string text, int& foundCount) const {
    foundCount = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].title == text || books[i].author == text || books[i].publisher == text) {
            foundCount++;
        }
    }

    if (foundCount == 0) return nullptr;

    Book* result = new Book[foundCount];
    int resultIndex = 0;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].title == text || books[i].author == text || books[i].publisher == text) {
            result[resultIndex] = books[i];
            resultIndex++;
        }
    }
    return result;
}

Library::Book* Library::search(int year, int& foundCount) const {
    foundCount = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].year == year) foundCount++;
    }

    if (foundCount == 0) return nullptr;

    Book* result = new Book[foundCount];
    int resultIndex = 0;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].year == year) {
            result[resultIndex] = books[i];
            resultIndex++;
        }
    }
    return result;
}

Library::Book* Library::search(int year, int minPages, int& foundCount) const {
    foundCount = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].year == year && books[i].pages > minPages) {
            foundCount++;
        }
    }

    if (foundCount == 0) return nullptr;

    Book* result = new Book[foundCount];
    int resultIndex = 0;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].year == year && books[i].pages > minPages) {
            result[resultIndex] = books[i];
            resultIndex++;
        }
    }
    return result;
}