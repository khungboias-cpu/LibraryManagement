#pragma once
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>

#include <iostream>
#include <string>

class Database {
private:
    
    sql::Driver* driver;
    sql::Connection* conn;

    const std::string host = "tcp://127.0.0.1:3306"; 
    const std::string user = "root";
    const std::string pass = "260826";
    const std::string db_name = "LibraryManagement";

public:
    Database();
    ~Database();
    bool connect();

   
    sql::Connection* getConnection();

    bool executeQuery(const std::string& query);

    
    sql::ResultSet* fetchResult(const std::string& query);
};