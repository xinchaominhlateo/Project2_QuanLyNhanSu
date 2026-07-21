#include <iostream>
#include "fileIO.h"
using namespace std;

int main() {
    string strUsername, strPassword;
    int iSoLanSai = 0;

    while (iSoLanSai < 3) {
        cout << "*********************\n";
        cout << "*  DANG NHAP HE THONG  *\n";
        cout << "*********************\n";

        strUsername = nhapGiaTri<string>("User: ");
        cout << "Pass: ";
        strPassword = FileManager::nhapPasswordAn();

        int iLoaiTaiKhoan = FileManager::dangNhap(strUsername, strPassword);

        if (iLoaiTaiKhoan == 1) {
            cout << "Dang nhap thanh cong! Ban la ADMIN.\n";
            break;
        } else if (iLoaiTaiKhoan == 2) {
            cout << "Dang nhap thanh cong! Ban la EMPLOYEE.\n";

            if (strPassword == "111111") {
                cout << "\nDay la lan dau ban dang nhap. Ban BAT BUOC phai doi mat khau!\n";

                string strPasswordMoi1, strPasswordMoi2;
                bool bDoiThanhCong = false;

                while (!bDoiThanhCong) {
                    cout << "Nhap mat khau moi: ";
                    strPasswordMoi1 = FileManager::nhapPasswordAn();
                    cout << "Nhap lai mat khau moi de xac nhan: ";
                    strPasswordMoi2 = FileManager::nhapPasswordAn();

                    if (strPasswordMoi1 != strPasswordMoi2) {
                        cout << "Hai mat khau khong khop! Vui long nhap lai.\n\n";
                        continue;
                    }
                    if (strPasswordMoi1 == "111111") {
                        cout << "Mat khau moi khong duoc trung mat khau mac dinh! Vui long nhap lai.\n\n";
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
                    cout << "Doi mat khau thanh cong!\n";
                    bDoiThanhCong = true;
                }
            }
            break;
        } else {
            iSoLanSai++;
            cout << "Sai username hoac password! (" << iSoLanSai << "/3)\n\n";
        }
    }

    if (iSoLanSai == 3) {
        cout << "Da nhap sai 3 lan. Thoat chuong trinh.\n";
    }

    return 0;
}