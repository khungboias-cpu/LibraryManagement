#pragma once
#ifndef BOOKMANAGER_H
#define BOOKMANAGER_H

#include "Database.h"

class BookManager {
private:
    Database& db;
public:
    BookManager(Database& database);
    void addBook();
    void showAllBooks();
    void searchBook();
};

#endif