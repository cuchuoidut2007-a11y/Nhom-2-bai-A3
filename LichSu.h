#pragma once
#include "GiaoDich.h"

class LichSu {
private:
    GiaoDich *ngan_xep[1000];
    string nhat_ky[1000];
    int so_giao_dich, so_nhat_ky;
public:
    LichSu() { so_giao_dich = 0; so_nhat_ky = 0; }
    ~LichSu() { for (int i = 0; i < so_giao_dich; i++) delete ngan_xep[i]; }
    void ghiNhatKy(string dong) { nhat_ky[so_nhat_ky++] = dong; }
    void themGiaoDich(GiaoDich *gd) {
        ngan_xep[so_giao_dich++] = gd;
        ghiNhatKy(gd->layMaGiaoDich() + " | " + gd->moTa() + " | Thanh cong");
    }
    string hoanTacGanNhat() {
        if (so_giao_dich == 0) {
            cout << "=> Loi: Chua co giao dich nao de hoan tac!\n"; return "";
        }
        GiaoDich *gd = ngan_xep[so_giao_dich - 1];
        if (gd->hoanTac() == false) return "";
        string mo_ta = "Hoan tac " + gd->layMaGiaoDich() + ": " + gd->moTa();
        ghiNhatKy(mo_ta + " | Da hoan tac");
        delete gd; so_giao_dich--;
        return mo_ta;
    }
    void inLichSu() {
        if (so_nhat_ky == 0) { cout << "Chua co giao dich nao!\n"; return; }
        cout << "\n--- LICH SU GIAO DICH ---\n";
        for (int i = 0; i < so_nhat_ky; i++) cout << i + 1 << ". " << nhat_ky[i] << endl;
        cout << "So giao dich con hoan tac duoc: " << so_giao_dich << endl;
    }
};
