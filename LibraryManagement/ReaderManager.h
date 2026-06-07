#pragma once
#ifndef READERMANAGER_H
#define READERMANAGER_H

#include "Database.h"

class ReaderManager {
private:
    Database& db;
public:
    ReaderManager(Database& database);
    void addReader();
    void showAllReaders();
};

#endif