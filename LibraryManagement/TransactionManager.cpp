#include "TransactionManager.h"
#include <iomanip>

TransactionManager::TransactionManager(Database& database) : db(database) {}

void TransactionManager::borrowBook() {
    int reader_id, book_id;
    std::cout << "Nhap ID Doc gia: "; std::cin >> reader_id;
    std::cout << "Nhap ID Sach muon muon: "; std::cin >> book_id;

    std::string checkQuery = "SELECT available FROM Books WHERE book_id = " + std::to_string(book_id) + ";";
    sql::ResultSet* res = db.fetchResult(checkQuery);
    if (!res) return;

    try {
        if (!res->next() || res->getInt(1) <= 0) {
            std::cout << "[-] Sach nay da het hoac khong ton tai!\n";
            delete res;
            return;
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi kiem tra sach: " << e.what() << "\n";
        delete res;
        return;
    }
    delete res; 

    std::string insertRecord = "INSERT INTO BorrowRecords (reader_id, book_id, borrow_date) VALUES ("
        + std::to_string(reader_id) + ", " + std::to_string(book_id) + ", CURDATE());";
    std::string updateBook = "UPDATE Books SET available = available - 1 WHERE book_id = " + std::to_string(book_id) + ";";

    if (db.executeQuery(insertRecord) && db.executeQuery(updateBook)) {
        std::cout << "[+] Cho muon sach thanh cong!\n";
    }
}

void TransactionManager::returnBook() {
    int record_id;
    std::cout << "Nhap ID Phieu Muon can tra: "; std::cin >> record_id;

    std::string checkQuery = "SELECT book_id, status FROM BorrowRecords WHERE record_id = " + std::to_string(record_id) + ";";
    sql::ResultSet* res = db.fetchResult(checkQuery);
    if (!res) return;

    int book_id = 0;
    try {
        if (!res->next() || res->getString(2) == "Da tra") {
            std::cout << "[-] Phieu muon khong hop le hoac sach da duoc tra truoc do!\n";
            delete res;
            return;
        }
        book_id = res->getInt(1);
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi kiem tra phieu: " << e.what() << "\n";
        delete res;
        return;
    }
    delete res;

    std::string updateRecord = "UPDATE BorrowRecords SET return_date = CURDATE(), status = 'Da tra' WHERE record_id = " + std::to_string(record_id) + ";";
    std::string updateBook = "UPDATE Books SET available = available + 1 WHERE book_id = " + std::to_string(book_id) + ";";

    if (db.executeQuery(updateRecord) && db.executeQuery(updateBook)) {
        std::cout << "[+] Tra sach thanh cong!\n";
    }
}

void TransactionManager::showActiveBorrows() {
    std::string query = "SELECT br.record_id, r.name, b.title, br.borrow_date, br.status "
        "FROM BorrowRecords br "
        "JOIN Readers r ON br.reader_id = r.reader_id "
        "JOIN Books b ON br.book_id = b.book_id "
        "WHERE br.status = 'Chua tra';";

    sql::ResultSet* res = db.fetchResult(query);
    if (!res) return;

    std::cout << "\n================================ DANH SACH DANG MUON ================================\n";
    std::cout << std::left << std::setw(10) << "ID Phieu" << std::setw(25) << "Doc Gia" << std::setw(30) << "Ten Sach" << std::setw(15) << "Ngay Muon" << "Trang thai\n";
    std::cout << "-------------------------------------------------------------------------------------\n";

    try {
        while (res->next()) {
            std::cout << std::left
                << std::setw(10) << res->getString(1)   
                << std::setw(25) << res->getString(2)   
                << std::setw(30) << res->getString(3)   
                << std::setw(15) << res->getString(4)   
                << res->getString(5) << "\n";           
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi hien thi danh sach dang muon: " << e.what() << "\n";
    }

    delete res;
}