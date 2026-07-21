#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "common.h"
#include "fileIO.h"

// In menu giao di?n cho Employee
void inMenuEmployee();

// Ch?c nãng a: Xem thông tin tài kho?n (ð?c [username].txt)
void xemThongTinTaiKhoan(string strUsername);

// Ch?c nãng b: Ð?i password ch? ð?ng
void doiPasswordEmployee(string strUsername);

// Hàm qu?n l? lu?ng Menu sau khi Employee ðãng nh?p thành công
void chayMenuEmployee(string strUsername);

#endif
