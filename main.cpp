#include <iostream>
#include <windows.h>
#include "fileIO.h"
#include "employee.h"
#include "Adminmenu.h"

using namespace std;

static void datMauConsole(int iMau) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), iMau);
}

void inKhungDangNhap() {
    system("cls");
    datMauConsole(14); 
    cout << "**********************************\n";
    cout << "*     ";
    datMauConsole(10); 
    cout << "DANG NHAP HE THONG";
    datMauConsole(14);
    cout << "        *\n";
    cout << "**********************************\n\n";
    datMauConsole(7);
}

void chayMenuAdmin(string strUsername) {
    system("cls");
    datMauConsole(11);
    cout << "=== CHAO MUNG ADMIN: " << strUsername << " ===\n";
    cout << "(Phan Menu Admin se duoc tich hop vao day)\n";
    datMauConsole(7);
    system("pause");
}

int main() {
    string strUsername = "";
    string strPassword = "";
    int iSoLanSai = 0;

    while (iSoLanSai < 3) {
        inKhungDangNhap();

        strUsername = nhapGiaTri<string>("User: ");
        cout << "Pass: ";
        strPassword = FileManager::nhapPasswordAn();

        int iLoaiTaiKhoan = FileManager::dangNhap(strUsername, strPassword);

        if (iLoaiTaiKhoan == 1) {
            datMauConsole(10);
            cout << "\nDang nhap thanh cong! Ban la ADMIN.\n";
            datMauConsole(7);
            system("pause");

            chayMenuAdmin(strUsername);
            break;

        } else if (iLoaiTaiKhoan == 2) {
            datMauConsole(10);
            cout << "\nDang nhap thanh cong! Ban la EMPLOYEE.\n";
            datMauConsole(7);

            if (strPassword == "111111") {
                cout << "\n----------------------------------------------------------\n";
                datMauConsole(12);
                cout << "[CANH BAO] Day la lan dau ban dang nhap!\n";
                cout << "Ban BAT BUOC phai doi mat khau mac dinh (111111) de tiep tuc.\n";
                datMauConsole(7);
                cout << "----------------------------------------------------------\n\n";

                string strPasswordMoi1 = "";
                string strPasswordMoi2 = "";
                bool bDoiThanhCong = false;

                while (!bDoiThanhCong) {
                    cout << "Nhap mat khau moi: ";
                    strPasswordMoi1 = FileManager::nhapPasswordAn();
                    cout << "Nhap lai mat khau moi de xac nhan: ";
                    strPasswordMoi2 = FileManager::nhapPasswordAn();

                    if (strPasswordMoi1 != strPasswordMoi2) {
                        datMauConsole(12);
                        cout << "Hai mat khau khong khop! Vui long nhap lai.\n\n";
                        datMauConsole(7);
                        continue;
                    }
                    if (strPasswordMoi1 == "111111") {
                        datMauConsole(12);
                        cout << "Mat khau moi khong duoc trung mat khau mac dinh! Vui long nhap lai.\n\n";
                        datMauConsole(7);
                        continue;
                    }

                    vector<Account> dsTaiKhoan = FileManager::layDanhSachEmployee();
                    int iSoLuong = dsTaiKhoan.size();
                    for (int i = 0; i < iSoLuong; i++) {
                        if (dsTaiKhoan[i].username == strUsername) {
                            dsTaiKhoan[i].password = strPasswordMoi1;
                            break;
                        }
                    }
                    FileManager::ghiDanhSachEmployee(dsTaiKhoan);

                    datMauConsole(10);
                    cout << "Doi mat khau lan dau thanh cong!\n";
                    datMauConsole(7);
                    bDoiThanhCong = true;
                }
                system("pause");
            }

            chayMenuEmployee(strUsername);
            break;

        } else {
            iSoLanSai++;
            datMauConsole(12);
            cout << "\nSai username hoac password! (" << iSoLanSai << "/3)\n";
            datMauConsole(7);
            system("pause");
        }
    }

    if (iSoLanSai == 3) {
        datMauConsole(12);
        cout << "\nDa nhap sai 3 lan. Thoat chuong trinh!\n";
        datMauConsole(7);
    }

    return 0;
}
