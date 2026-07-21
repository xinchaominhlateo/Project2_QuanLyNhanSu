#include <iostream>
#include "fileIO.h"
using namespace std;

int main() {
    string user, pass;
    int soLanSai = 0;

    while (soLanSai < 3) {
        cout << "*********************\n";
        cout << "*   DANG NHAP HE THONG  *\n";
        cout << "*********************\n";
        cout << "User: ";
        cin >> user;
        cout << "Pass: ";
        pass = nhapPasswordAn();   // che password bang dau *

        int loai = dangNhap(user, pass);

        if (loai == 1) {
            cout << "Dang nhap thanh cong! Ban la ADMIN.\n";
            break;
        } else if (loai == 2) {
            cout << "Dang nhap thanh cong! Ban la EMPLOYEE.\n";

            // Kiem tra neu la lan dau dang nhap (pass con la mac dinh 111111)
            if (pass == "111111") {
                cout << "\nDay la lan dau ban dang nhap. Ban BAT BUOC phai doi mat khau!\n";

                string passMoi1, passMoi2;
                bool doiThanhCong = false;

                while (!doiThanhCong) {
                    cout << "Nhap mat khau moi: ";
                    passMoi1 = nhapPasswordAn();
                    cout << "Nhap lai mat khau moi de xac nhan: ";
                    passMoi2 = nhapPasswordAn();

                    if (passMoi1 != passMoi2) {
                        cout << "Hai mat khau khong khop! Vui long nhap lai.\n\n";
                        continue;
                    }
                    if (passMoi1 == "111111") {
                        cout << "Mat khau moi khong duoc trung mat khau mac dinh! Vui long nhap lai.\n\n";
                        continue;
                    }

                    // Cap nhat lai password trong danh sach Employee
                    vector<Account> ds = docDanhSachEmployee();
                    for (int i = 0; i < ds.size(); i++) {
                        if (ds[i].username == user) {
                            ds[i].password = passMoi1;
                            break;
                        }
                    }
                    ghiDanhSachEmployee(ds);
                    cout << "Doi mat khau thanh cong!\n";
                    doiThanhCong = true;
                }
            }
            break;
        } else {
            soLanSai++;
            cout << "Sai username hoac password! (" << soLanSai << "/3)\n\n";
        }
    }

    if (soLanSai == 3) {
        cout << "Da nhap sai 3 lan. Thoat chuong trinh.\n";
    }

    return 0;
}