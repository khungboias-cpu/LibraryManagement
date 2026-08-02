#include "TransactionManager.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <limits>

TransactionManager::TransactionManager(Database& database) : db(database) {}

void TransactionManager::borrowBook() {
    int reader_id, book_id;
    std::cout << "Nhap ID Doc gia: ";
    if (!(std::cin >> reader_id)) {
        std::cout << "[-] ID Doc gia khong hop le!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    std::cout << "Nhap ID Sach muon muon: ";
    if (!(std::cin >> book_id)) {
        std::cout << "[-] ID Sach khong hop le!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    sql::Connection* conn = db.getConnection();
    if (!conn) return;

    try {
        std::unique_ptr<sql::PreparedStatement> checkReader(
            conn->prepareStatement("SELECT reader_id FROM Readers WHERE reader_id = ?")
        );
        checkReader->setInt(1, reader_id);
        std::unique_ptr<sql::ResultSet> resReader(checkReader->executeQuery());
        if (!resReader->next()) {
            std::cout << "[-] Khong tim thay Doc gia có ID nay!\n";
            return;
        }

        std::unique_ptr<sql::PreparedStatement> checkStmt(
            conn->prepareStatement("SELECT available FROM Books WHERE book_id = ? FOR UPDATE")
        );
        checkStmt->setInt(1, book_id);
        std::unique_ptr<sql::ResultSet> res(checkStmt->executeQuery());

        if (!res->next() || res->getInt(1) <= 0) {
            std::cout << "[-] Sach nay da het hoac khong ton tai!\n";
            return;
        }

        conn->setAutoCommit(false);

        std::unique_ptr<sql::PreparedStatement> insertRecord(
            conn->prepareStatement("INSERT INTO BorrowRecords (reader_id, book_id, borrow_date, status) VALUES (?, ?, CURDATE(), 'Chua tra')")
        );
        insertRecord->setInt(1, reader_id);
        insertRecord->setInt(2, book_id);
        insertRecord->executeUpdate();

        std::unique_ptr<sql::PreparedStatement> updateBook(
            conn->prepareStatement("UPDATE Books SET available = available - 1 WHERE book_id = ? AND available > 0")
        );
        updateBook->setInt(1, book_id);
        updateBook->executeUpdate();

        conn->commit();
        conn->setAutoCommit(true);

        std::cout << "[+] Cho muon sach thanh cong!\n";
    }
    catch (sql::SQLException& e) {
        conn->rollback();
        conn->setAutoCommit(true);
        std::cout << "[-] Loi cho muon sach: " << e.what() << "\n";
    }
}

void TransactionManager::returnBook() {
    int record_id;
    std::cout << "Nhap ID Phieu Muon can tra: ";
    if (!(std::cin >> record_id)) {
        std::cout << "[-] ID Phieu Muon khong hop le!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    sql::Connection* conn = db.getConnection();
    if (!conn) return;

    try {
        std::unique_ptr<sql::PreparedStatement> checkStmt(
            conn->prepareStatement("SELECT book_id FROM BorrowRecords WHERE record_id = ? AND status = 'Chua tra'")
        );
        checkStmt->setInt(1, record_id);
        std::unique_ptr<sql::ResultSet> res(checkStmt->executeQuery());

        if (!res->next()) {
            std::cout << "[-] Khong tim thay phieu muon hop le hoac sach da duoc tra tu truoc!\n";
            return;
        }

        int book_id = res->getInt("book_id");

        conn->setAutoCommit(false);

        std::unique_ptr<sql::PreparedStatement> updateRecord(
            conn->prepareStatement("UPDATE BorrowRecords SET return_date = CURDATE(), status = 'Da tra' WHERE record_id = ?")
        );
        updateRecord->setInt(1, record_id);
        updateRecord->executeUpdate();

        std::unique_ptr<sql::PreparedStatement> updateBook(
            conn->prepareStatement("UPDATE Books SET available = available + 1 WHERE book_id = ?")
        );
        updateBook->setInt(1, book_id);
        updateBook->executeUpdate();

        conn->commit();
        conn->setAutoCommit(true);

        std::cout << "[+] Nhap tra sach thanh cong!\n";
    }
    catch (sql::SQLException& e) {
        conn->rollback();
        conn->setAutoCommit(true);
        std::cout << "[-] Loi tra sach: " << e.what() << "\n";
    }
}

void TransactionManager::showActiveBorrows() {
    std::string query =
        "SELECT br.record_id, r.name AS reader_name, b.title AS book_title, br.borrow_date "
        "FROM BorrowRecords br "
        "JOIN Readers r ON br.reader_id = r.reader_id "
        "JOIN Books b ON br.book_id = b.book_id "
        "WHERE br.status = 'Chua tra';";

    std::unique_ptr<sql::ResultSet> res(db.fetchResult(query));
    if (!res) return;

    std::cout << "\n=========================== DANH SACH PHIEU CHUA TRA ===========================\n";
    std::cout << std::left
        << std::setw(10) << "ID Phieu"
        << std::setw(25) << "Doc Gia"
        << std::setw(30) << "Ten Sach"
        << "Ngay Muon\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    try {
        bool hasData = false;
        while (res->next()) {
            hasData = true;
            std::cout << std::left
                << std::setw(10) << res->getInt("record_id")
                << std::setw(25) << res->getString("reader_name")
                << std::setw(30) << res->getString("book_title")
                << res->getString("borrow_date") << "\n";
        }
        if (!hasData) {
            std::cout << "[i] Hien tai khong co phieu muon nao chua tra.\n";
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "[-] Loi hien thi danh sach phieu: " << e.what() << "\n";
    }
}