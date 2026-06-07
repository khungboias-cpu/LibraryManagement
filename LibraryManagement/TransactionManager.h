#pragma once
#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "Database.h"

class TransactionManager {
private:
    Database& db;
public:
    TransactionManager(Database& database);
    void borrowBook();
    void returnBook();
    void showActiveBorrows();
};

#endif