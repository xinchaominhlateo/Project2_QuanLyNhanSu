#include "fileIO.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <conio.h>   // dùng cho hàm nhapPasswordAn() (che pass bằng dấu *)

using namespace std;

// ================== ĐỌC DANH SÁCH ADMIN ==================
vector<Account> docDanhSachAdmin() {
    vector<Account> ds;
    ifstream fin("Administrators.txt");
    if (!fin.is_open()) {
        cout << "Khong tim thay file Administrators.txt!\n";
        return ds;
    }
    string user, pass;
    while (fin >> user >> pass) {
        Account acc;
        acc.username = user;
        acc.password = pass;
        ds.push_back(acc);
    }
    fin.close();
    return ds;
}

// ================== ĐỌC DANH SÁCH EMPLOYEE ==================
vector<Account> docDanhSachEmployee() {
    vector<Account> ds;
    ifstream fin("Employees.txt");
    if (!fin.is_open()) {
        return ds; // chưa có file thì coi như danh sách rỗng
    }
    string user, pass;
    while (fin >> user >> pass) {
        Account acc;
        acc.username = user;
        acc.password = pass;
        ds.push_back(acc);
    }
    fin.close();
    return ds;
}

// ================== GHI ĐÈ LẠI DANH SÁCH EMPLOYEE ==================
bool ghiDanhSachEmployee(vector<Account> ds) {
    ofstream fout("Employees.txt");
    if (!fout.is_open()) {
        cout << "Khong the ghi file Employees.txt!\n";
        return false;
    }
    for (int i = 0; i < ds.size(); i++) {
        fout << ds[i].username << " " << ds[i].password << "\n";
    }
    fout.close();
    return true;
}

// ================== CHECK USERNAME ĐÃ TỒN TẠI CHƯA ==================
bool timUsernameTrongDanhSach(string username) {
    vector<Account> ds = docDanhSachEmployee();
    for (int i = 0; i < ds.size(); i++) {
        if (ds[i].username == username) {
            return true; // đã tồn tại
        }
    }
    return false; // chưa tồn tại
}

// ================== ĐỌC THÔNG TIN CÁ NHÂN [username].txt ==================
EmployeeInfo docThongTinUser(string username) {
    EmployeeInfo info;
    info.username = username;

    string tenFile = username + ".txt";
    ifstream fin(tenFile.c_str());
    if (!fin.is_open()) {
        cout << "Khong tim thay file " << tenFile << "!\n";
        return info; // trả về info rỗng
    }

    getline(fin, info.hoTen);
    getline(fin, info.diaChi);
    getline(fin, info.soDienThoai);
    getline(fin, info.email);
    fin.close();
    return info;
}

// ================== GHI/TẠO FILE THÔNG TIN CÁ NHÂN ==================
bool ghiThongTinUser(EmployeeInfo info) {
    string tenFile = info.username + ".txt";
    ofstream fout(tenFile.c_str());
    if (!fout.is_open()) {
        cout << "Khong the tao file " << tenFile << "!\n";
        return false;
    }
    fout << info.hoTen << "\n";
    fout << info.diaChi << "\n";
    fout << info.soDienThoai << "\n";
    fout << info.email << "\n";
    fout.close();
    return true;
}

// ================== XÓA FILE THÔNG TIN CÁ NHÂN ==================
bool xoaFileUser(string username) {
    string tenFile = username + ".txt";
    if (remove(tenFile.c_str()) == 0) {
        return true;
    }
    cout << "Khong the xoa file " << tenFile << "!\n";
    return false;
}

// ================== HÀM PHỤ: NHẬP PASSWORD CHE BẰNG DẤU * ==================
string nhapPasswordAn() {
    string pass = "";
    char ch;
    while ((ch = _getch()) != 13) { // 13 = phím Enter
        if (ch == 8) { // phím Backspace
            if (pass.length() > 0) {
                pass.erase(pass.length() - 1);
                cout << "\b \b";
            }
        } else {
            pass += ch;
            cout << '*';
        }
    }
    cout << endl;
    return pass;
}

// ================== HÀM ĐĂNG NHẬP TỔNG ==================
// Trả về: 0 = sai, 1 = admin, 2 = employee
int dangNhap(string username, string password) {
    vector<Account> dsAdmin = docDanhSachAdmin();
    for (int i = 0; i < dsAdmin.size(); i++) {
        if (dsAdmin[i].username == username && dsAdmin[i].password == password) {
            return 1; // là admin
        }
    }

    vector<Account> dsEmployee = docDanhSachEmployee();
    for (int i = 0; i < dsEmployee.size(); i++) {
        if (dsEmployee[i].username == username && dsEmployee[i].password == password) {
            return 2; // là employee
        }
    }

    return 0; // sai username hoặc password
}