#ifndef ADMINMENU_H
#define ADMINMENU_H
#include "common.h"
#include "fileIO.h"
 
// Ham menu chinh cho Admin, goi ham nay sau khi Admin dang nhap thanh cong
void chucNangAdmin();
 
// a. Them Employee
void themEmployee();
// b. Xoa Employee
void xoaEmployee();
// c. Tim Employee theo username
void timEmployee();
// d. Cap nhat thong tin Employee
void capNhatEmployee();
// e. Hien thi toan bo danh sach Employee
void hienThiDanhSachEmployee();
 
#endif
 
