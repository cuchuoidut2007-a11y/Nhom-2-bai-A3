#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

long long nhapSo(string thong_bao, long long nho_nhat) {
    long long so;
    while (true) {
        cout << thong_bao;
        cin >> so;
        if (cin.fail() || so < nho_nhat) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Nhap sai roi, nhap lai nhe!\n";
        } else {
            cin.ignore(1000, '\n');
            return so;
        }
    }
}

string dinhDangTien(long long so_tien) {
    string chuoi = to_string(so_tien), ket_qua = "";
    int dem = 0;
    for (int i = chuoi.length() - 1; i >= 0; i--) {
        ket_qua = chuoi[i] + ket_qua;
        if (++dem == 3 && i > 0) { ket_qua = "." + ket_qua; dem = 0; }
    }
    return ket_qua + " VND";
}

int main() {
    HeThongVi he_thong;
    he_thong.taoDuLieuMau();
    cout << "===============================================\n";
    cout << "    CHUONG TRINH VI DIEN TU (MO PHONG)!\n";
    cout << "===============================================\n";
    cout << "Da co san 3 vi mau: Vi001, Vi002, Vi003.\n";
    he_thong.inDanhSach();
    int lua_chon;
    do {
        cout << "\n=================== MENU ===================\n";
        cout << "1. Tao vi\n2. Nap tien\n3. Rut tien\n4. Chuyen tien\n";
        cout << "5. Hoan tac giao dich gan nhat\n6. Xem lich su giao dich\n";
        cout << "7. Sao ke va doi chieu tong so du\n8. Xem danh sach vi\n";
        cout << "9. Khoa / mo vi\n0. Thoat chuong trinh\n";
        cout << "============================================\n";
        lua_chon = nhapSo("Chon chuc nang (0-9)? ", 0);
        if (lua_chon == 1) he_thong.taoVi();
        else if (lua_chon == 2) he_thong.napTien();
        else if (lua_chon == 3) he_thong.rutTien();
        else if (lua_chon == 4) he_thong.chuyenTien();
        else if (lua_chon == 5) he_thong.hoanTac();
        else if (lua_chon == 6) he_thong.xemLichSu();
        else if (lua_chon == 7) he_thong.saoKe();
        else if (lua_chon == 8) { he_thong.inDanhSach(); he_thong.doiChieuTongSoDu(); }
        else if (lua_chon == 9) he_thong.khoaMoVi();
        else if (lua_chon == 0) cout << "Cam on ban da su dung chuong trinh. Tam biet!\n";
        else cout << "Lua chon sai, vui long nhap lai!\n";
    } while (lua_chon != 0);
    return 0;
}
