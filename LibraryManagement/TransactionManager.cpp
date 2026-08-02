#include "TransactionManager.h"
#include <iomanip>
#include <memory>

TransactionManager::TransactionManager(Database& database) : db(database) {}

void TransactionManager::borrowBook() {
    int reader_id, book_id;
    std::cout << "Nhap ID Doc gia: "; std::cin >> reader_id;
    std::cout << "Nhap ID Sach muon muon: "; std::cin >> book_id;

    sql::Connection* conn = db.getConnection();
    if (!conn) return;

    try {
        std::unique_ptr<sql::PreparedStatement> checkStmt(
            conn->prepareStatement("SELECT available FROM Books WHERE book_id = ?")
        );
        checkStmt->setInt(1, book_id);
        std::unique_ptr<sql::ResultSet> res(checkStmt->executeQuery());

        if (!res->next() || res->getInt(1) <= 0) {
            std::cout << "[-] Sach nay da het hoac khong ton tai!\n";
            return;
        }

        conn->setAutoCommit(false);

        std::unique_ptr<sql::PreparedStatement> insertRecord(
            conn->prepareStatement("INSERT INTO BorrowRecords (reader_id, book_id, borrow_date) VALUES (?, ?, CURDATE())")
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