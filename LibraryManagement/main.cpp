#include "Database.h"
#include "BookManager.h"
#include "ReaderManager.h"
#include "TransactionManager.h"
#include <limits>
#include <iostream>

void displayMenu() {
    std::cout << "\n=== HE THONG QUAN LY MUON TRA SACH TOI UU ===\n";
    std::cout << "1. Them sach moi\n";
    std::cout << "2. Hien thi danh sach sach\n";
    std::cout << "3. Tim kiem sach\n";
    std::cout << "4. Them doc gia\n";
    std::cout << "5. Hien thi danh sach doc gia\n";
    std::cout << "6. Dang ky muon sach\n";
    std::cout << "7. Nhap tra sach\n";
    std::cout << "8. Liet ke phieu chua tra\n";
    std::cout << "0. Thoat chuong trinh\n";
    std::cout << "Chon chuc nang (0-8): ";
}

int main() {
    Database db;
    if (!db.connect()) {
        std::cout << "Khong the khoi dong ung dung do loi ket noi DB.\n";
        return 1;
    }

    BookManager bookMgr(db);
    ReaderManager readerMgr(db);
    TransactionManager txMgr(db);

    int choice;
    do {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cout << "[-] Lua chon khong hop le! Vui long nhap mot so (0-8).\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1: bookMgr.addBook(); break;
        case 2: bookMgr.showAllBooks(); break;
        case 3: bookMgr.searchBook(); break;
        case 4: readerMgr.addReader(); break;
        case 5: readerMgr.showAllReaders(); break;
        case 6: txMgr.borrowBook(); break;
        case 7: txMgr.returnBook(); break;
        case 8: txMgr.showActiveBorrows(); break;
        case 0: std::cout << "Tam biet!\n"; break;
        default: std::cout << "[-] Lua chon khong hop le! Vui long chon tu 0 den 8.\n";
        }

    } while (choice != 0);

    return 0;
}