#include <gtest/gtest.h>
#include "Library.h"

TEST(LibraryTest, AddBookAndExceptions) {
    Library lib;
    // Коректні та граничні дані
    lib.addBook("Кобзар", "Тарас Шевченко", "Основа", 1840, 114);
    lib.addBook("Літопис", "Невідомий", "Київ", 1000, 1);
    EXPECT_EQ(lib.getBookCount(), 2);
    EXPECT_EQ(lib.getYear(0), 1840);
    EXPECT_EQ(lib.getYear(1), 1000);

    // Винятки: некоректний рік, сторінки та індекс
    EXPECT_THROW(lib.addBook("А", "Б", "В", 999, 100), const char*);
    EXPECT_THROW(lib.addBook("А", "Б", "В", 2027, 100), const char*);
    EXPECT_THROW(lib.addBook("А", "Б", "В", 2000, 0), const char*);
    EXPECT_THROW(lib.getYear(5), const char*);
}

TEST(LibraryTest, OperatorsPlusMinus) {
    Library lib;
    lib.addBook("Кобзар", "Тарас Шевченко", "Основа", 1840, 114);

    lib = lib + 9;
    EXPECT_EQ(lib.getBookCount(), 10);
    lib = lib - 10;
    EXPECT_EQ(lib.getBookCount(), 0);

    // Вихід за межі (більше 100 або менше 0)
    EXPECT_THROW(lib = lib + 101, const char*);
    EXPECT_THROW(lib = lib - 1, const char*);
}

TEST(LibraryTest, GetBookInfo) {
    Library lib;

    EXPECT_THROW(lib.getBookInfo(0), const char*);

    lib.addBook("Кобзар", "Тарас Шевченко", "Основа", 1840, 114);
    lib.addBook("Тигролови", "Іван Багряний", "Прометей", 1944, 280);

    EXPECT_EQ(lib.getBookInfo(0), "Кобзар Тарас Шевченко Основа");
    EXPECT_EQ(lib.getBookInfo(1), "Тигролови Іван Багряний Прометей");


    EXPECT_THROW(lib.getBookInfo(-1), const char*);
    EXPECT_THROW(lib.getBookInfo(10), const char*);
}


TEST(LibraryTest, SearchOverloads) {
    Library lib;
    lib.addBook("Кобзар", "Тарас Шевченко", "Основа", 1840, 114);
    lib.addBook("Гайдамаки", "Тарас Шевченко", "Основа", 1840, 60);
    lib.addBook("Тигролови", "Іван Багряний", "Прометей", 1944, 280);

    int count = 0;

    // Пошук за текстом (автор)
    Library::Book* res1 = lib.search("Тарас Шевченко", count);
    ASSERT_NE(res1, nullptr);
    EXPECT_EQ(count, 2);
    delete[] res1;

    // Пошук за роком
    Library::Book* res2 = lib.search(1944, count);
    ASSERT_NE(res2, nullptr);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(res2[0].title, "Тигролови");
    delete[] res2;

    // Пошук за роком і мінімальною кількістю сторінок
    Library::Book* res3 = lib.search(1840, 100, count);
    ASSERT_NE(res3, nullptr);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(res3[0].title, "Кобзар");
    delete[] res3;

    // Нічого не знайдено
    EXPECT_EQ(lib.search("Немає", count), nullptr);
    EXPECT_EQ(count, 0);
}