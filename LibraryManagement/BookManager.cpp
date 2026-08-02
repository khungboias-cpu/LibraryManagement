#include "BookManager.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <limits>

BookManager::BookManager(Database& database) : db(database) {}

void BookManager::addBook() {
    std::string title, author;
    int quantity;

    std::cout << "Nhap ten sach: ";
    std::getline(std::cin, title);
    std::cout << "Nhap tac gia: ";
    std::getline(std::cin, author);

    std::cout << "Nhap so luong: ";
    while (!(std::cin >> quantity) || quantity <= 0) {
        std::cout << "[-] So luong khong hop le (phai la so nguyen duong). Nhap lai: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db.getConnection()->prepareStatement(
                "INSERT INTO Books (title, author, quantity, available) VALUES (?, ?, ?, ?)"
            )
        );

        pstmt->setString(1, title);
        pstmt->setString(2, author);
        pstmt->setInt(3, quantity);
        pstmt->setInt(4, quantity);

        pstmt->executeUpdate();
        std::cout << "[+] Them sach moi thanh cong!\n";
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi them sach: " << e.what() << "\n";
    }
}

void BookManager::showAllBooks() {
    std::unique_ptr<sql::ResultSet> res(db.fetchResult("SELECT * FROM Books;"));
    if (!res) return;

    std::cout << "\n================================ DANH SACH SACH ================================\n";
    std::cout << std::left
        << std::setw(10) << "ID"
        << std::setw(30) << "Ten Sach"
        << std::setw(25) << "Tac Gia"
        << std::setw(10) << "Tong"
        << "San co\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    try {
        while (res->next()) {
            std::cout << std::left
                << std::setw(10) << res->getString(1)
                << std::setw(30) << res->getString(2)
                << std::setw(25) << res->getString(3)
                << std::setw(10) << res->getInt(4)
                << res->getInt(5) << "\n";
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi doc du lieu: " << e.what() << "\n";
    }
}

void BookManager::searchBook() {
    std::string keyword;
    std::cout << "Nhap ten sach hoac tac gia can tim: ";
    std::getline(std::cin, keyword);

    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            db.getConnection()->prepareStatement(
                "SELECT * FROM Books WHERE title LIKE ? OR author LIKE ?"
            )
        );
        std::string searchPattern = "%" + keyword + "%";
        pstmt->setString(1, searchPattern);
        pstmt->setString(2, searchPattern);

        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        std::cout << "\n[+] Ket qua tim kiem:\n";
        bool found = false;
        while (res->next()) {
            found = true;
            std::cout << "ID: " << res->getString(1)
                << " | Sach: " << res->getString(2)
                << " | TG: " << res->getString(3)
                << " | Con lai: " << res->getInt(5) << "\n";
        }

        if (!found) {
            std::cout << "[-] Khong tim thay sach phu hop!\n";
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi tim kiem: " << e.what() << "\n";
    }
}