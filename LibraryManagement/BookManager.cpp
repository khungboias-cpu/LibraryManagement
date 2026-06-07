#include "BookManager.h"
#include <iomanip>

BookManager::BookManager(Database& database) : db(database) {}

void BookManager::addBook() {
    std::string title, author;
    int quantity;

    std::cin.ignore();
    std::cout << "Nhap ten sach: "; std::getline(std::cin, title);
    std::cout << "Nhap tac gia: "; std::getline(std::cin, author);
    std::cout << "Nhap so luong: "; std::cin >> quantity;

    std::string query = "INSERT INTO Books (title, author, quantity, available) VALUES ('"
        + title + "', '" + author + "', " + std::to_string(quantity) + ", " + std::to_string(quantity) + ");";

    if (db.executeQuery(query)) {
        std::cout << "[+] Them sach moi thanh cong!\n";
    }
}

void BookManager::showAllBooks() {
   
    sql::ResultSet* res = db.fetchResult("SELECT * FROM Books;");
    if (!res) return;

    std::cout << "\n================================ DANH SACH SACH ================================\n";
    std::cout << std::left << std::setw(10) << "ID" << std::setw(30) << "Ten Sach" << std::setw(25) << "Tac Gia" << std::setw(10) << "Tong" << "San co\n";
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

    
    delete res;
}

void BookManager::searchBook() {
    std::string keyword;
    std::cin.ignore();
    std::cout << "Nhap ten sach hoac tac gia can tim: "; std::getline(std::cin, keyword);

    std::string query = "SELECT * FROM Books WHERE title LIKE '%" + keyword + "%' OR author LIKE '%" + keyword + "%';";

    
    sql::ResultSet* res = db.fetchResult(query);
    if (!res) return;

    std::cout << "\n[+] Ket qua tim kiem:\n";
    try {
        
        while (res->next()) {
            std::cout << "ID: " << res->getString(1)
                << " | Sach: " << res->getString(2)
                << " | TG: " << res->getString(3)
                << " | Con lai: " << res->getInt(5) << "\n";
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi tim kiem: " << e.what() << "\n";
    }

    
    delete res;
}