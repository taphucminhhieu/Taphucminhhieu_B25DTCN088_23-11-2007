#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

class Food {
private:
    string ma_mon;
    string ten_mon;
    string don_vi;
    double gia_tien;

public:
    Food() : ma_mon(""), ten_mon(""), don_vi(""), gia_tien(0.0) {}

    Food(string ma, string ten, string dv, double gia) : ma_mon(ma), ten_mon(ten), don_vi(dv), gia_tien(gia) {}

    string get_ma_mon() const { return ma_mon; }
    string get_ten_mon() const { return ten_mon; }
    string get_don_vi() const { return don_vi; }
    double get_gia_tien() const { return gia_tien; }

    void set_ten_mon(const string& ten) { ten_mon = ten; }
    void set_don_vi(const string& dv) { don_vi = dv; }
    void set_gia_tien(double gia) { gia_tien = gia; }

    void input() {
        cout << "    - Nhap ma mon an: ";
        getline(cin, ma_mon);
        cout << "    - Nhap ten mon an: ";
        getline(cin, ten_mon);
        cout << "    - Nhap don vi tinh (vd: dia, to, ly): ";
        getline(cin, don_vi);

        while (true) {
            cout << "    - Nhap gia tien (so duong): ";
            if (cin >> gia_tien) {
                if (gia_tien >= 0.0) {
                    break;
                } else {
                    cout << "Gia tien phai la so khong am. Vui long nhap lai.\n";
                }
            } else {
                cout << "Input khong hop le cho gia tien. Vui long nhap lai so thuc.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void output() const {
        cout << fixed << setprecision(2);
        cout << "| ";
        cout.width(7); cout << left << ma_mon;
        cout.width(25); cout << left << "| " + ten_mon;
        cout.width(10); cout << left << "| " + don_vi;
        cout.width(10); cout << right << gia_tien << " |\n";
    }
};

class FoodMenuManager {
private:
    Food menu[100];
    int size;

public:
    FoodMenuManager() : size(0) {}

    void hien_thi_menu() const {
        if (size == 0) {
            cout << "\nDanh sach menu hien tai rong.\n";
            return;
        }

        cout << "\n===========================================================\n";
        cout << "| Ma Mon | Ten Mon An             | Don Vi   | Gia Tien |\n";
        cout << "===========================================================\n";
        for (int i = 0; i < size; ++i) {
            menu[i].output();
        }
        cout << "===========================================================\n";
        cout << "Tong so mon an trong menu: " << size << endl;
    }

    void them_moi_mon() {
        if (size >= 100) {
            cout << "\nKhong the them mon an moi. Danh sach da day (toi da 100).\n";
            return;
        }

        cout << "\n--- Them mon an moi ---\n";
        Food new_food;
        new_food.input();

        for (int i = 0; i < size; ++i) {
            if (menu[i].get_ma_mon() == new_food.get_ma_mon()) {
                cout << "\nLoi: Ma mon an da ton tai. Khong the them.\n";
                return;
            }
        }

        menu[size] = new_food;
        size++;
        cout << "\nThem mon an thanh cong.\n";
    }

    void cap_nhat_thong_tin() {
        if (size == 0) {
            cout << "\nMenu rong, khong the cap nhat.\n";
            return;
        }

        string ma_can_tim;
        cout << "\n--- Cap nhat thong tin mon an ---\n";
        cout << "Nhap ma mon an can cap nhat: ";
        getline(cin, ma_can_tim);

        for (int i = 0; i < size; ++i) {
            if (menu[i].get_ma_mon() == ma_can_tim) {
                cout << "\nTim thay mon an: ";
                menu[i].output();

                cout << "Nhap ten mon moi (De trong de giu nguyen): ";
                string new_ten;
                getline(cin, new_ten);
                if (!new_ten.empty()) {
                    menu[i].set_ten_mon(new_ten);
                }

                cout << "Nhap don vi moi (De trong de giu nguyen): ";
                string new_don_vi;
                getline(cin, new_don_vi);
                if (!new_don_vi.empty()) {
                    menu[i].set_don_vi(new_don_vi);
                }

                while (true) {
                    cout << "Nhap gia tien moi (0 de giu nguyen): ";
                    double new_gia = 0.0;
                    if (cin >> new_gia) {
                        if (new_gia > 0.0) {
                            menu[i].set_gia_tien(new_gia);
                            break;
                        } else if (new_gia == 0.0) {
                            break;
                        } else {
                            cout << "Gia tien phai la so duong. Vui long nhap lai.\n";
                        }
                    } else {
                        cout << "Input khong hop le. Vui long nhap lai so thuc.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    }
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "\nCap nhat thong tin mon an thanh cong.\n";
                return;
            }
        }

        cout << "\nKhong tim thay mon an voi ma: " << ma_can_tim << endl;
    }

    void xoa_mon() {
        if (size == 0) {
            cout << "\nMenu rong, khong the xoa.\n";
            return;
        }

        string ma_can_xoa;
        cout << "\n--- Xoa mon an ---\n";
        cout << "Nhap ma mon an can xoa: ";
        getline(cin, ma_can_xoa);

        for (int i = 0; i < size; ++i) {
            if (menu[i].get_ma_mon() == ma_can_xoa) {
                for (int j = i; j < size - 1; ++j) {
                    menu[j] = menu[j+1];
                }
                size--;
                cout << "\nXoa mon an thanh cong.\n";
                return;
            }
        }

        cout << "\nKhong tim thay mon an voi ma: " << ma_can_xoa << endl;
    }
};

int main() {
    FoodMenuManager manager;

    int lua_chon;
    do {
        cout << "               MENU DO AN \n";
        cout << "======================================\n";
        cout << "1. Hien thi danh sach menu\n";
        cout << "2. Them moi mon an\n";
        cout << "3. Cap nhat thong tin mon an\n";
        cout << "4. Xoa mon an\n";
        cout << "0. Thoat\n";
        cout << "--------------------------------------\n";
        cout << "=> Nhap lua chon cua ban: ";

        if (!(cin >> lua_chon)) {
            cout << "\nLua chon khong hop le. Vui long nhap so.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (lua_chon) {
            case 1:
                manager.hien_thi_menu();
                break;
            case 2:
                manager.them_moi_mon();
                break;
            case 3:
                manager.cap_nhat_thong_tin();
                break;
            case 4:
                manager.xoa_mon();
                break;
            case 0:
                cout << "\nTam biet! Chuong trinh ket thuc.\n";
                break;
            default:
                cout << "\nLua chon khong hop le. Vui long chon lai.\n";
                break;
        }
    } while (lua_chon != 0);

    return 0;
}
