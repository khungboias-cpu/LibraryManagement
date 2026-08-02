#include "ReaderManager.h"
#include <iostream>
#include <iomanip>
#include <memory>

ReaderManager::ReaderManager(Database& database) : db(database) {}

void ReaderManager::addReader() {
    std::string name, phone, email;
    std::cout << "Nhap ho ten doc gia: ";
    std::getline(std::cin, name);
    std::cout << "Nhap so dien thoai: ";
    std::getline(std::cin, phone);
    std::cout << "Nhap email: ";
    std::getline(std::cin, email);

    if (name.empty()) {
        std::cout << "[-] Ten doc gia khong duoc de trong!\n";
        return;
    }

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db.getConnection()->prepareStatement(
                "INSERT INTO Readers (name, phone, email) VALUES (?, ?, ?)"
            )
        );
        pstmt->setString(1, name);
        pstmt->setString(2, phone);
        pstmt->setString(3, email);

        pstmt->executeUpdate();
        std::cout << "[+] Them doc gia thanh cong!\n";
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi them doc gia: " << e.what() << "\n";
    }
}

void ReaderManager::showAllReaders() {
    std::unique_ptr<sql::ResultSet> res(db.fetchResult("SELECT * FROM Readers;"));
    if (!res) return;

    std::cout << "\n=========================== DANH SACH DOC GIA ===========================\n";
    std::cout << std::left << std::setw(10) << "ID" << std::setw(25) << "Ho Ten" << std::setw(15) << "SDT" << "Email\n";
    std::cout << "-------------------------------------------------------------------------\n";

    try {
        while (res->next()) {
            std::cout << std::left
                << std::setw(10) << res->getInt(1)
                << std::setw(25) << res->getString(2)
                << std::setw(15) << res->getString(3)
                << res->getString(4) << "\n";
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi hien thi doc gia: " << e.what() << "\n";
    }
}