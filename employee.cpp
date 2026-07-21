#include "employee.h"
#include <iostream>
#include <windows.h> 

using namespace std;

void datMauChu(int iMau) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), iMau);
}

void inMenuEmployee() {
    datMauChu(14); 
    cout << "**********MENU EMPLOYEE **********\n";
    cout << "    1. Xem thong tin tai khoan\n";
    cout << "    2. Doi password\n";
    cout << "    3. Thoat\n";
    cout << "**********************************\n";
    datMauChu(7); 
}

void xemThongTinTaiKhoan(string strUsername) {
    system("cls");
    datMauChu(11); 
    cout << "=== THONG TIN TAI KHOAN (" << strUsername << ") ===\n";
    datMauChu(7);

    EmployeeInfo objThongTin = FileManager::layThongTinUser(strUsername);

    if (objThongTin.hoTen.empty() && objThongTin.diaChi.empty()) {
        datMauChu(12); 
        cout << "[Loi] Chua co d? lieu thong tin chi tiet hoac khong tim thay file " << strUsername << ".txt!\n";
        datMauChu(7);
        return;
    }

    cout << "Ho va ten    : " << objThongTin.hoTen << "\n";
    cout << "Dia chi      : " << objThongTin.diaChi << "\n";
    cout << "So dien thoai: " << objThongTin.soDienThoai << "\n";
    cout << "Email        : " << objThongTin.email << "\n";
}

void doiPasswordEmployee(string strUsername) {
    system("cls");
    datMauChu(11);
    cout << "=== DOI MAT KHAU TAI KHOAN ===\n";
    datMauChu(7);

    cout << "Nhap mat khau HIEN TAI: ";
    string strPassHienTai = FileManager::nhapPasswordAn();

    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
    int iSoLuong = dsTaiKhoan.size();
    int iViTriUser = -1;

    for (int i = 0; i < iSoLuong; i++) {
        if (dsTaiKhoan[i].username == strUsername) {
            iViTriUser = i;
            break;
        }
    }

    if (iViTriUser == -1 || dsTaiKhoan[iViTriUser].password != strPassHienTai) {
        datMauChu(12);
        cout << "[Loi] Mat khau hien tai khong dung! Huy thao tac doi mat khau.\n";
        datMauChu(7);
        return;
    }

    string strPassMoi1 = "";
    string strPassMoi2 = "";
    bool bDoiThanhCong = false;

    while (!bDoiThanhCong) {
        cout << "Nhap mat khau MOI: ";
        strPassMoi1 = FileManager::nhapPasswordAn();

        cout << "Nhap lai mat khau MOI de xac nhan: ";
        strPassMoi2 = FileManager::nhapPasswordAn();

        if (strPassMoi1.empty()) {
            datMauChu(12);
            cout << "[Loi] Mat khau khong duoc de rong! Vui long nhap lai.\n\n";
            datMauChu(7);
        } else if (strPassMoi1 != strPassMoi2) {
            datMauChu(12);
            cout << "[Loi] Xac nhan mat khau khong khop! Vui long nhap lai.\n\n";
            datMauChu(7);
        } else if (strPassMoi1 == strPassHienTai) {
            datMauChu(12);
            cout << "[Loi] Mat khau moi khong duoc trung mat khau cu! Vui long nhap lai.\n\n";
            datMauChu(7);
        } else {
            dsTaiKhoan[iViTriUser].password = strPassMoi1;
            FileManager::ghiDanhSachEmployee(dsTaiKhoan);

            datMauChu(10);
            cout << "-> Doi mat khau thanh cong va da cap nhat vao file Employees.txt!\n";
            datMauChu(7);
            bDoiThanhCong = true;
        }
    }
}

void chayMenuEmployee(string strUsername) {
    int iLuaChon = 0;
    do {
        system("cls");
        inMenuEmployee();
        iLuaChon = nhapGiaTri<int>("Nhap lua chon cua ban (1-3): ");

        switch (iLuaChon) {
            case 1:
                xemThongTinTaiKhoan(strUsername);
                break;
            case 2:
                doiPasswordEmployee(strUsername);
                break;
            case 3:
                datMauChu(10);
                cout << "\nDang dang xuat khoi he thong Employee...\n";
                datMauChu(7);
                break;
            default:
                datMauChu(12);
                cout << "\n[Loi] Lua chon khong hop le! Vui loi chon lai.\n";
                datMauChu(7);
                break;
        }

        if (iLuaChon != 3) {
            cout << "\nB?m phim bat ky de tiep tuc...";
            system("pause > nul");
        }
    } while (iLuaChon != 3);
}
