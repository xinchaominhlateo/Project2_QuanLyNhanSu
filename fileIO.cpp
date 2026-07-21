#include "fileIO.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <conio.h>   // dung cho method nhapPasswordAn() (che pass bang dau *)

using namespace std;

// ================== DOC DANH SACH ADMIN ==================
vector<Account> FileManager::layDanhSachAdmin() {
    vector<Account> dsTaiKhoan;
    ifstream fin("Administrators.txt");
    if (!fin.is_open()) {
        cout << "Khong tim thay file Administrators.txt!\n";
        return dsTaiKhoan;
    }
    string strUsername, strPassword;
    while (fin >> strUsername >> strPassword) {
        Account objTaiKhoan;
        objTaiKhoan.username = strUsername;
        objTaiKhoan.password = strPassword;
        dsTaiKhoan.push_back(objTaiKhoan);
    }
    fin.close();
    return dsTaiKhoan;
}

// ================== DOC DANH SACH EMPLOYEE ==================
vector<Account> FileManager::layDanhSachEmployee() {
    vector<Account> dsTaiKhoan;
    ifstream fin("Employees.txt");
    if (!fin.is_open()) {
        return dsTaiKhoan;
    }
    string strUsername, strPassword;
    while (fin >> strUsername >> strPassword) {
        Account objTaiKhoan;
        objTaiKhoan.username = strUsername;
        objTaiKhoan.password = strPassword;
        dsTaiKhoan.push_back(objTaiKhoan);
    }
    fin.close();
    return dsTaiKhoan;
}

// ================== GHI DE LAI DANH SACH EMPLOYEE ==================
bool FileManager::ghiDanhSachEmployee(vector<Account> dsTaiKhoan) {
    ofstream fout("Employees.txt");
    if (!fout.is_open()) {
        cout << "Khong the ghi file Employees.txt!\n";
        return false;
    }
    int iSoLuong = dsTaiKhoan.size();
    for (int i = 0; i < iSoLuong; i++) {
        fout << dsTaiKhoan[i].username << " " << dsTaiKhoan[i].password << "\n";
    }
    fout.close();
    return true;
}

// ================== CHECK USERNAME DA TON TAI CHUA ==================
bool FileManager::kiemTraTonTaiUsername(string strUsername) {
    vector<Account> dsTaiKhoan = layDanhSachEmployee();
    int iSoLuong = dsTaiKhoan.size();
    for (int i = 0; i < iSoLuong; i++) {
        if (dsTaiKhoan[i].username == strUsername) {
            return true;
        }
    }
    return false;
}

// ================== DOC THONG TIN CA NHAN [username].txt ==================
EmployeeInfo FileManager::layThongTinUser(string strUsername) {
    EmployeeInfo objThongTin;
    objThongTin.username = strUsername;

    string strTenFile = strUsername + ".txt";
    ifstream fin(strTenFile.c_str());
    if (!fin.is_open()) {
        cout << "Khong tim thay file " << strTenFile << "!\n";
        return objThongTin;
    }

    getline(fin, objThongTin.hoTen);
    getline(fin, objThongTin.diaChi);
    getline(fin, objThongTin.soDienThoai);
    getline(fin, objThongTin.email);
    fin.close();
    return objThongTin;
}

// ================== GHI/TAO FILE THONG TIN CA NHAN ==================
bool FileManager::ghiThongTinUser(EmployeeInfo objThongTin) {
    string strTenFile = objThongTin.username + ".txt";
    ofstream fout(strTenFile.c_str());
    if (!fout.is_open()) {
        cout << "Khong the tao file " << strTenFile << "!\n";
        return false;
    }
    fout << objThongTin.hoTen << "\n";
    fout << objThongTin.diaChi << "\n";
    fout << objThongTin.soDienThoai << "\n";
    fout << objThongTin.email << "\n";
    fout.close();
    return true;
}

// ================== XOA FILE THONG TIN CA NHAN ==================
bool FileManager::xoaFileUser(string strUsername) {
    string strTenFile = strUsername + ".txt";
    if (remove(strTenFile.c_str()) == 0) {
        return true;
    }
    cout << "Khong the xoa file " << strTenFile << "!\n";
    return false;
}

// ================== NHAP PASSWORD CHE BANG DAU * ==================
string FileManager::nhapPasswordAn() {
    string strPassword = "";
    char cKyTu;
    while ((cKyTu = _getch()) != 13) {
        if (cKyTu == 8) {
            if (strPassword.length() > 0) {
                strPassword.erase(strPassword.length() - 1);
                cout << "\b \b";
            }
        } else {
            strPassword += cKyTu;
            cout << '*';
        }
    }
    cout << endl;
    return strPassword;
}

// ================== DANG NHAP TONG ==================
int FileManager::dangNhap(string strUsername, string strPassword) {
    vector<Account> dsAdmin = layDanhSachAdmin();
    int iSoLuongAdmin = dsAdmin.size();
    for (int i = 0; i < iSoLuongAdmin; i++) {
        if (dsAdmin[i].username == strUsername && dsAdmin[i].password == strPassword) {
            return 1;
        }
    }

    vector<Account> dsEmployee = layDanhSachEmployee();
    int iSoLuongEmployee = dsEmployee.size();
    for (int i = 0; i < iSoLuongEmployee; i++) {
        if (dsEmployee[i].username == strUsername && dsEmployee[i].password == strPassword) {
            return 2;
        }
    }

    return 0;
}