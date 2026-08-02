#pragma once

#include "Database.h"

class BookManager {
private:
    Database& db;

public:
    explicit BookManager(Database& database);

    void addBook();
    void showAllBooks();
    void searchBook();
};