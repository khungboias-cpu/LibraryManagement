#include <iostream>
#include "Database.h"

Database::Database() {
    driver = nullptr;
    conn = nullptr;

    const char* env_host = std::getenv("DB_HOST");
    const char* env_user = std::getenv("DB_USER");
    const char* env_pass = std::getenv("DB_PASS");
    const char* env_name = std::getenv("DB_NAME");

    host = env_host ? env_host : "tcp://127.0.0.1:3306";
    user = env_user ? env_user : "root";
    pass = env_pass ? env_pass : "260826";
    db_name = env_name ? env_name : "LibraryManagement";
}

Database::~Database() {
    if (conn) {
        delete conn;
        conn = nullptr;
    }
}

bool Database::connect() {
    try {
        driver = get_driver_instance();
        conn = driver->connect(host, user, pass);
        conn->setSchema(db_name);
        return true;
    }
    catch (sql::SQLException& e) {
        std::cerr << "[-] Ket noi Database that bai: " << e.what() << std::endl;
        return false;
    }
}

sql::Connection* Database::getConnection() {
    return conn;
}

// Bổ sung phương thức fetchResult để phục vụ các hàm showAllBooks, showAllReaders...
sql::ResultSet* Database::fetchResult(const std::string& query) {
    if (!conn) {
        std::cerr << "[-] Chưa kết nối Database!\n";
        return nullptr;
    }
    try {
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        return stmt->executeQuery(query);
    }
    catch (sql::SQLException& e) {
        std::cerr << "[-] Loi truy van SQL: " << e.what() << std::endl;
        return nullptr;
    }
}