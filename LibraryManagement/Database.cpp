#include "Database.h"

Database::Database() {
    driver = nullptr;
    conn = nullptr;
}

Database::~Database() {
    
    if (conn) {
        delete conn;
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

bool Database::executeQuery(const std::string& query) {
    sql::Statement* stmt = nullptr;
    try {
        stmt = conn->createStatement();
        stmt->execute(query);
        delete stmt; 
        return true;
    }
    catch (sql::SQLException& e) {
        std::cerr << "[-] Loi truy van: " << e.what() << std::endl;
        if (stmt) delete stmt;
        return false;
    }
}

sql::ResultSet* Database::fetchResult(const std::string& query) {
    sql::Statement* stmt = nullptr;
    try {
        stmt = conn->createStatement();
        
        sql::ResultSet* res = stmt->executeQuery(query);
        delete stmt; 
        return res;
    }
    catch (sql::SQLException& e) {
        std::cerr << "[-] Loi lay du lieu: " << e.what() << std::endl;
        if (stmt) delete stmt;
        return nullptr;
    }
}