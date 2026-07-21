#include "adminMenu.h"
#include <iostream>
#include <limits>
using namespace std;
 
const string MAT_KHAU_MAC_DINH = "111111";
 
// Ham phu: nhap 1 chuoi co the chua khoang trang (ho ten, dia chi...)
static string nhapChuoi(string strThongBao) {
    string strKetQua;
    cout << strThongBao;
    getline(cin, strKetQua);
    return strKetQua;
}
 
// Ham phu: don dep buffer sau khi cin >> (tranh loi khi getline sau do)
static void donDepBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
 
void chucNangAdmin() {
    int luaChon;
    do {
        cout << "\n===== MENU ADMIN =====\n";
        cout << "1. Them Employee\n";
        cout << "2. Xoa Employee\n";
        cout << "3. Tim Employee theo username\n";
        cout << "4. Cap nhat thong tin Employee\n";
        cout << "5. Hien thi toan bo danh sach Employee\n";
        cout << "0. Dang xuat\n";
        luaChon = nhapGiaTri<int>("Chon chuc nang: ");
        donDepBuffer();
 
        switch (luaChon) {
            case 1: themEmployee(); break;
            case 2: xoaEmployee(); break;
            case 3: timEmployee(); break;
            case 4: capNhatEmployee(); break;
            case 5: hienThiDanhSachEmployee(); break;
            case 0: cout << "Da dang xuat Admin.\n"; break;
            default: cout << "Lua chon khong hop le!\n"; break;
        }
    } while (luaChon != 0);
}
 
// a. Them Employee
void themEmployee() {
    string strUsername = nhapChuoi("Nhap username Employee moi: ");
 
    if (FileManager::kiemTraTonTaiUsername(strUsername)) {
        cout << "Loi: Username \"" << strUsername << "\" da ton tai!\n";
        return;
    }
 
    // Tao tai khoan moi voi mat khau mac dinh
    Account taiKhoanMoi;
    taiKhoanMoi.username = strUsername;
    taiKhoanMoi.password = MAT_KHAU_MAC_DINH;
 
    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
    dsTaiKhoan.push_back(taiKhoanMoi);
 
    if (!FileManager::ghiDanhSachEmployee(dsTaiKhoan)) {
        cout << "Loi: Khong the cap nhat Employees.txt!\n";
        return;
    }
 
    // Nhap thong tin chi tiet va tao file [username].txt
    EmployeeInfo thongTinMoi;
    thongTinMoi.username = strUsername;
    thongTinMoi.hoTen = nhapChuoi("Nhap ho ten: ");
    thongTinMoi.diaChi = nhapChuoi("Nhap dia chi: ");
    thongTinMoi.soDienThoai = nhapChuoi("Nhap so dien thoai: ");
    thongTinMoi.email = nhapChuoi("Nhap email: ");
 
    if (FileManager::ghiThongTinUser(thongTinMoi)) {
        cout << "Them Employee \"" << strUsername << "\" thanh cong! "
             << "Mat khau mac dinh: " << MAT_KHAU_MAC_DINH << "\n";
    } else {
        cout << "Loi: Khong the tao file thong tin cho \"" << strUsername << "\"!\n";
    }
}
 
// b. Xoa Employee
void xoaEmployee() {
    string strUsername = nhapChuoi("Nhap username can xoa: ");
 
    if (!FileManager::kiemTraTonTaiUsername(strUsername)) {
        cout << "Loi: Username \"" << strUsername << "\" khong ton tai!\n";
        return;
    }
 
    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i].username == strUsername) {
            dsTaiKhoan.erase(dsTaiKhoan.begin() + i);
            break;
        }
    }
 
    if (!FileManager::ghiDanhSachEmployee(dsTaiKhoan)) {
        cout << "Loi: Khong the cap nhat Employees.txt!\n";
        return;
    }
 
    if (FileManager::xoaFileUser(strUsername)) {
        cout << "Xoa Employee \"" << strUsername << "\" thanh cong!\n";
    } else {
        cout << "Da xoa khoi Employees.txt nhung khong xoa duoc file thong tin!\n";
    }
}
 
// c. Tim Employee theo username
void timEmployee() {
    string strUsername = nhapChuoi("Nhap username can tim: ");
 
    if (!FileManager::kiemTraTonTaiUsername(strUsername)) {
        cout << "Khong tim thay Employee \"" << strUsername << "\"!\n";
        return;
    }
 
    EmployeeInfo thongTin = FileManager::layThongTinUser(strUsername);
    cout << "\n----- Thong tin Employee -----\n";
    cout << "Username     : " << thongTin.username << "\n";
    cout << "Ho ten       : " << thongTin.hoTen << "\n";
    cout << "Dia chi      : " << thongTin.diaChi << "\n";
    cout << "So dien thoai: " << thongTin.soDienThoai << "\n";
    cout << "Email        : " << thongTin.email << "\n";
}
 
// d. Cap nhat thong tin Employee
void capNhatEmployee() {
    string strUsername = nhapChuoi("Nhap username can cap nhat: ");
 
    if (!FileManager::kiemTraTonTaiUsername(strUsername)) {
        cout << "Loi: Username \"" << strUsername << "\" khong ton tai!\n";
        return;
    }
 
    EmployeeInfo thongTin = FileManager::layThongTinUser(strUsername);
    int luaChon;
    bool coSua = false;
 
    do {
        cout << "\nChon thuoc tinh muon sua cua \"" << strUsername << "\":\n";
        cout << "1. Ho ten (hien tai: " << thongTin.hoTen << ")\n";
        cout << "2. Dia chi (hien tai: " << thongTin.diaChi << ")\n";
        cout << "3. So dien thoai (hien tai: " << thongTin.soDienThoai << ")\n";
        cout << "4. Email (hien tai: " << thongTin.email << ")\n";
        cout << "0. Luu va thoat\n";
        luaChon = nhapGiaTri<int>("Chon: ");
        donDepBuffer();
 
        switch (luaChon) {
            case 1: thongTin.hoTen = nhapChuoi("Nhap ho ten moi: "); coSua = true; break;
            case 2: thongTin.diaChi = nhapChuoi("Nhap dia chi moi: "); coSua = true; break;
            case 3: thongTin.soDienThoai = nhapChuoi("Nhap so dien thoai moi: "); coSua = true; break;
            case 4: thongTin.email = nhapChuoi("Nhap email moi: "); coSua = true; break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n"; break;
        }
    } while (luaChon != 0);
 
    if (coSua) {
        if (FileManager::ghiThongTinUser(thongTin)) {
            cout << "Cap nhat thong tin \"" << strUsername << "\" thanh cong!\n";
        } else {
            cout << "Loi: Khong the ghi thong tin cap nhat!\n";
        }
    } else {
        cout << "Khong co thay doi nao.\n";
    }
}
 
// e. Hien thi toan bo danh sach Employee
void hienThiDanhSachEmployee() {
    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
 
    if (dsTaiKhoan.empty()) {
        cout << "Chua co Employee nao trong he thong.\n";
        return;
    }
 
    cout << "\n----- DANH SACH EMPLOYEE -----\n";
    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        EmployeeInfo thongTin = FileManager::layThongTinUser(dsTaiKhoan[i].username);
        cout << i + 1 << ". " << thongTin.username
             << " - " << thongTin.hoTen
             << " - " << thongTin.diaChi
             << " - " << thongTin.soDienThoai
             << " - " << thongTin.email << "\n";
    }
}
