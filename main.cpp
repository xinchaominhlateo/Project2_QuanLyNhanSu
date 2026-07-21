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
        cin >> pass;  // sau nay thay bang nhapPasswordAn() de che dau *

        int loai = dangNhap(user, pass);

        if (loai == 1) {
            cout << "Dang nhap thanh cong! Ban la ADMIN.\n";
            break;
        } else if (loai == 2) {
            cout << "Dang nhap thanh cong! Ban la EMPLOYEE.\n";
            break;
        } else {
            soLanSai++;
            cout << "Sai username hoac password! (" << soLanSai << "/3)\n";
        }
    }

    if (soLanSai == 3) {
        cout << "Da nhap sai 3 lan. Thoat chuong trinh.\n";
    }

    return 0;
}