#pragma once

#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>

#include <iostream>
#include <string>
#include <cstdlib>

class Database {
private:
    sql::Driver* driver;
    sql::Connection* conn;

    std::string host;
    std::string user;
    std::string pass;
    std::string db_name;

public:
    Database();
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool connect();
    sql::Connection* getConnection();

    sql::ResultSet* fetchResult(const std::string& query);
};