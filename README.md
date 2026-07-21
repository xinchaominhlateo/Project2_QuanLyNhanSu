# QUY TẮC CHUNG CHO CẢ NHÓM — Project 2: Quản lý nhân sự
## 1. Phân công

| Thành viên |        File phụ trách     |                    Nội dung            |
|------------|-----------------          |---------------------------------------|
|  Vinh      | `fileIO.h`, `fileIO.cpp`  | Core: đọc/ghi file, đăng nhập (done) |
|  Thanh     | `admin.cpp`               | Chức năng Admin: thêm/xóa/tìm/sửa/hiển thị Employee |
|  Tuấn      | `employee.cpp`, `main.cpp`| Chức năng Employee: xem info, đổi pass + tích hợp toàn bộ |

Không sửa `fileIO.h` / `fileIO.cpp` 
## 2. Cấu trúc dữ liệu dùng chung (đã có sẵn trong `common.h`)

```cpp
struct Account {
    string username;
    string password;
};

struct EmployeeInfo {
    string username;
    string hoTen;
    string diaChi;
    string soDienThoai;
    string email;
};
```

Cứ include `"common.h"` và `"fileIO.h"` là dùng được, không cần định nghĩa lại.

---

## 3. Các hàm có sẵn trong `FileManager` — GỌI THẲNG, KHÔNG viết lại

Cách gọi: `FileManager::tenHam(tham_so)`

```cpp
FileManager::layDanhSachAdmin()                      // tra ve vector<Account>
FileManager::layDanhSachEmployee()                    // tra ve vector<Account>
FileManager::ghiDanhSachEmployee(dsTaiKhoan)          // ghi de Employees.txt
FileManager::kiemTraTonTaiUsername(strUsername)       // true/false
FileManager::layThongTinUser(strUsername)             // tra ve EmployeeInfo
FileManager::ghiThongTinUser(objThongTin)             // ghi file [username].txt
FileManager::xoaFileUser(strUsername)                 // xoa file [username].txt
FileManager::nhapPasswordAn()                         // nhap pass che dau *
FileManager::dangNhap(strUsername, strPassword)       // 0=sai,1=admin,2=employee
```

Ví dụ Tuấn code chức năng "Thêm Employee":
```cpp
#include "fileIO.h"

void themEmployee() {
    string strUsername = nhapGiaTri<string>("Nhap username: ");

    if (FileManager::kiemTraTonTaiUsername(strUsername)) {
        cout << "Username da ton tai!\n";
        return;
    }

    Account objTaiKhoan;
    objTaiKhoan.username = strUsername;
    objTaiKhoan.password = "111111"; // pass mac dinh

    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
    dsTaiKhoan.push_back(objTaiKhoan);
    FileManager::ghiDanhSachEmployee(dsTaiKhoan);

    EmployeeInfo objThongTin;
    objThongTin.username = strUsername;
    objThongTin.hoTen = nhapGiaTri<string>("Nhap ho ten: ");
    objThongTin.diaChi = nhapGiaTri<string>("Nhap dia chi: ");
    objThongTin.soDienThoai = nhapGiaTri<string>("Nhap so dien thoai: ");
    objThongTin.email = nhapGiaTri<string>("Nhap email: ");
    FileManager::ghiThongTinUser(objThongTin);

    cout << "Them thanh cong!\n";
}
```

---

## 4. Hàm template dùng chung để nhập dữ liệu

```cpp
template <typename T>
T nhapGiaTri(string strThongBao);
```

Dùng để nhập bất kỳ kiểu dữ liệu nào kèm thông báo, ví dụ:
```cpp
string strTen = nhapGiaTri<string>("Nhap ho ten: ");
int iTuoi = nhapGiaTri<int>("Nhap tuoi: ");
```

---

## 5. QUY TẮC ĐẶT TÊN (Hungarian Notation) — BẮT BUỘC

### 5.1. Tên biến: tiền tố theo kiểu dữ liệu + viết hoa chữ đầu mỗi từ

| Kiểu dữ liệu | Tiền tố |        Ví dụ   |
|--------------|---------|-----------------|
|    `bool`    |    `b`  | `bool bKetQua;` |
| `int`        |    `i`  | `int iSoLuong;` |
| `long`       |    `l`  | `long lKichThuoc;` |
| `float`      |    `f`  | `float fTyLe;` |
| `char`       |    `c`  | `char cKyTu;` |
| `char[]`     |    `sz` | `char szDiaChi[64];` |
| `string`     |    `str`| `string strUsername;` |
| `enum`       |     `e` | `State eTrangThai;` |
| con trỏ      |     `p` | `int* pSoLuong;` |
| `struct`/object| `obj`| `EmployeeInfo objThongTin;` |
| `vector` (danh sách) | `ds` | `vector<Account> dsTaiKhoan;` |

- Biến global: thêm `g_` phía trước → `int g_iSoLuong;`
- Biến member trong struct/class: thêm `_` phía trước → `int _iTuoi;`
- Biến local trong hàm: theo đúng bảng trên, không cần thêm gì khác.

### 5.2. Tên hàm/method: camelCase (chữ đầu thường, các từ sau viết hoa chữ đầu)

```cpp
void themEmployee();
bool kiemTraTonTaiUsername(string strUsername);
vector<Account> layDanhSachEmployee();
```

- Tên hàm phải thể hiện **hành động** hàm đó làm (thêm, xóa, tìm, kiểm tra, lấy...).
- Không viết tắt tùy tiện (trừ khi cả nhóm thống nhất, VD: `ds` = danh sách, `obj` = object).

### 5.3. Tên struct: PascalCase (viết hoa chữ đầu mỗi từ)

```cpp
struct EmployeeInfo { ... };
struct FileManager { ... };
```

---

## 6. Một vài quy tắc khác 

- Mỗi lệnh `if` không cần thiết thì bỏ, tránh lồng nhau quá nhiều tầng.
- Không dùng biến global tùy tiện.
- Khai báo biến phải khởi tạo giá trị ngay (VD: `int iSoLuong = 0;` chứ không để trống).
- Mở file (`ifstream`/`ofstream`) phải có `.close()` sau khi dùng xong.
- Không hard-code số "ma thuật" (magic number) — nếu có hằng số cố định, đặt tên rõ ràng.
- Comment giải thích rõ mục đích từng hàm, đặc biệt hàm phức tạp.

---

## 7. Quy trình làm việc với Git

```bash
git pull                          # luôn pull trước khi code
# ... code phần của mình ...
git add .
git commit -m "Mo ta ngan gon minh vua lam gi"
git push
```