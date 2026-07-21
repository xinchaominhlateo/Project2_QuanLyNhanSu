#ifndef FILEIO_H
#define FILEIO_H

#include "common.h"
#include <vector>
using namespace std;

vector<Account> docDanhSachAdmin();
vector<Account> docDanhSachEmployee();
bool ghiDanhSachEmployee(vector<Account> ds);
bool timUsernameTrongDanhSach(string username);
EmployeeInfo docThongTinUser(string username);
bool ghiThongTinUser(EmployeeInfo info);
bool xoaFileUser(string username);
string nhapPasswordAn();
int dangNhap(string username, string password);

#endif