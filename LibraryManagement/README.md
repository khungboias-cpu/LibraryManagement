# 📚 Hệ Thống Quản Lý Thư Viện

Dự án môn học áp dụng phương pháp phát triển Agile/Scrum (gồm 3 Sprints) nhằm xây dựng hệ thống quản lý mượn trả sách tối ưu cho thư viện. Hệ thống được viết bằng ngôn ngữ C++ kết hợp với cơ sở dữ liệu MySQL, sử dụng thư viện kết nối MySQL Connector/C++ (JDBC API).

---

## 🚀 Tính Năng Chính

Hệ thống cung cấp giao diện Console quản lý toàn diện các thực thể trong thư viện:

1. **Quản lý Sách (Book Management):**
   * Thêm sách mới vào kho.
   * Tìm kiếm sách nhanh theo tên sách hoặc tác giả.
   * Hiển thị danh sách sách trực quan kèm số lượng tồn kho thực tế.
2. **Quản lý Độc giả (Reader Management):**
   * Đăng ký thẻ độc giả mới (Tên, Số điện thoại, Email).
   * Hiển thị danh mục toàn bộ độc giả hiện có.
3. **Quản lý Mượn/Trả (Transaction Management):**
   * Đăng ký mượn sách (Tự động kiểm tra số lượng sách khả dụng trong kho).
   * Nhập trả sách bằng ID phiếu mượn (Tự động hoàn lại số lượng sách vào kho).
   * Liệt kê danh sách các phiếu mượn chưa trả.

---

## 🛠️ Công Nghệ Sử Dụng

* **Ngôn ngữ:** C++ (chuẩn C++11 trở lên)
* **Cơ sở dữ liệu:** MySQL Server
* **Thư viện kết nối:** MySQL Connector/C++ v1.1 (JDBC API Wrapper)
* **Môi trường phát triển:** Microsoft Visual Studio (Cấu hình build khuyến nghị: `Debug/Release` - `x64`)

---

## 🗄️ Cấu Trúc Cơ Sở Dữ Liệu (SQL)

Trước khi chạy ứng dụng, hãy tạo database tên `LibraryManagement` và thực thi các câu lệnh SQL dưới đây để khởi tạo bảng và chỉ mục tối ưu:

```sql
CREATE DATABASE IF NOT EXISTS LibraryManagement;
USE LibraryManagement;

-- 1. Bảng Sách
CREATE TABLE IF NOT EXISTS Books (
    book_id INT AUTO_INCREMENT PRIMARY KEY,
    title VARCHAR(255) NOT NULL,
    author VARCHAR(100),
    quantity INT NOT NULL,
    available INT NOT NULL
);

-- 2. Bảng Độc Giả
CREATE TABLE IF NOT EXISTS Readers (
    reader_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    phone VARCHAR(15),
    email VARCHAR(100)
);

-- 3. Bảng Phiếu Mượn Trả
CREATE TABLE IF NOT EXISTS BorrowRecords (
    record_id INT AUTO_INCREMENT PRIMARY KEY,
    reader_id INT,
    book_id INT,
    borrow_date DATE NOT NULL,
    return_date DATE,
    status VARCHAR(20) DEFAULT 'Chua tra',
    FOREIGN KEY (reader_id) REFERENCES Readers(reader_id) ON DELETE CASCADE,
    FOREIGN KEY (book_id) REFERENCES Books(book_id) ON DELETE CASCADE
);

-- Index giúp truy vấn tìm kiếm và lọc phiếu nhanh hơn
CREATE INDEX idx_books_search ON Books(title, author);
CREATE INDEX idx_borrow_status ON BorrowRecords(status);