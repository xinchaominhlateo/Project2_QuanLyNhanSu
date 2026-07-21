#ifndef FILEIO_H
#define FILEIO_H

#include "common.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;

struct FileManager {
    static vector<Account> layDanhSachAdmin();
    static vector<Account> layDanhSachEmployee();
    static bool ghiDanhSachEmployee(vector<Account> dsTaiKhoan);
    static bool kiemTraTonTaiUsername(string strUsername);
    static EmployeeInfo layThongTinUser(string strUsername);
    static bool ghiThongTinUser(EmployeeInfo objThongTin);
    static bool xoaFileUser(string strUsername);
    static string nhapPasswordAn();
    static int dangNhap(string strUsername, string strPassword);
};

template <typename T>
T nhapGiaTri(string strThongBao) {
    T tGiaTri;
    cout << strThongBao;
    cin >> tGiaTri;
    return tGiaTri;
}

#endif