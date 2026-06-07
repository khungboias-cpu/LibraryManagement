#include "ReaderManager.h"
#include <iomanip>

ReaderManager::ReaderManager(Database& database) : db(database) {}

void ReaderManager::addReader() {
    std::string name, phone, email;
    std::cin.ignore();
    std::cout << "Nhap ho ten doc gia: "; std::getline(std::cin, name);
    std::cout << "Nhap so dien thoai: "; std::getline(std::cin, phone);
    std::cout << "Nhap email: "; std::getline(std::cin, email);

    std::string query = "INSERT INTO Readers (name, phone, email) VALUES ('" + name + "', '" + phone + "', '" + email + "');";
    if (db.executeQuery(query)) {
        std::cout << "[+] Them doc gia thanh cong!\n";
    }
}

void ReaderManager::showAllReaders() {
    
    sql::ResultSet* res = db.fetchResult("SELECT * FROM Readers;");
    if (!res) return;

    std::cout << "\n=========================== DANH SACH DOC GIA ===========================\n";
    std::cout << std::left << std::setw(10) << "ID" << std::setw(25) << "Ho Ten" << std::setw(15) << "SDT" << "Email\n";
    std::cout << "-------------------------------------------------------------------------\n";

    try {
        
        while (res->next()) {
            std::cout << std::left
                << std::setw(10) << res->getString(1)   
                << std::setw(25) << res->getString(2)   
                << std::setw(15) << res->getString(3)   
                << res->getString(4) << "\n";           
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi hien thi doc gia: " << e.what() << "\n";
    }

    
    delete res;
}