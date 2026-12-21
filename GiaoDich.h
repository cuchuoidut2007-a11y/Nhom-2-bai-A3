#pragma once
#include "Vi.h"

class GiaoDich {
private:
    string ma_giao_dich;
    long long so_tien;
    static int dem_so_giao_dich;
public:
    GiaoDich(long long so_tien_moi) {
        dem_so_giao_dich++;
        ma_giao_dich = (dem_so_giao_dich < 10 ? "GD00" : "GD0") + to_string(dem_so_giao_dich);
        so_tien = so_tien_moi;
    }
    virtual ~GiaoDich() {}
    virtual bool thucHien() = 0;
    virtual bool hoanTac() = 0;
    virtual string moTa() = 0;
    string layMaGiaoDich() { return ma_giao_dich; }
    long long laySoTien() { return so_tien; }
    friend ostream& operator<<(ostream &os, GiaoDich &gd) {
        return os << gd.ma_giao_dich << " | " << gd.moTa();
    }
};
int GiaoDich::dem_so_giao_dich = 0;

class Nap : public GiaoDich {
protected:
    Vi *vi_dich;
public:
    Nap(Vi *dich, long long so_tien) : GiaoDich(so_tien) { vi_dich = dich; }
    bool thucHien() override {
        if (vi_dich == NULL) { cout << "=> Loi: Khong tim thay vi dich!\n"; return false; }
        if (vi_dich->biKhoa()) {
            cout << "=> Loi: Vi " << vi_dich->layMaVi() << " dang bi khoa!\n"; return false;
        }
        vi_dich->congTien(laySoTien());
        return true;
    }
    bool hoanTac() override {
        if (vi_dich->truTien(laySoTien()) == false) {
            cout << "=> Loi: Vi khong con du tien de hoan tac!\n"; return false;
        }
        return true;
    }
    string moTa() override {
        return "Nap " + dinhDangTien(laySoTien()) + " vao " + vi_dich->layMaVi();
    }
};

class NapTuThe : public Nap {
private:
    string bon_so_cuoi_the;
public:
    NapTuThe(Vi *dich, long long so_tien, string bon_so)
        : Nap(dich, so_tien) { bon_so_cuoi_the = bon_so; }
    bool thucHien() override {

        bool hop_le = bon_so_cuoi_the.length() == 4;
        for (int i = 0; hop_le && i < 4; i++)
            if (bon_so_cuoi_the[i] < '0' || bon_so_cuoi_the[i] > '9') hop_le = false;
        if (hop_le == false) {
            cout << "=> Loi: Chi nhap dung 4 so cuoi cua the gia lap!\n"; return false;
        }
        if (laySoTien() > vi_dich->hanMucNapTuThe()) {
            cout << "=> Loi: Vuot han muc nap tu the, toi da "
                 << dinhDangTien(vi_dich->hanMucNapTuThe()) << " mot lan!\n"; return false;
        }
        return Nap::thucHien();
    }
    string moTa() override {
        return "Nap tu the ****" + bon_so_cuoi_the + " "
             + dinhDangTien(laySoTien()) + " vao " + vi_dich->layMaVi();
    }
};

class Rut : public GiaoDich {
private:
    Vi *vi_nguon;
public:
    Rut(Vi *nguon, long long so_tien) : GiaoDich(so_tien) { vi_nguon = nguon; }
    bool thucHien() override {
        if (vi_nguon == NULL) { cout << "=> Loi: Khong tim thay vi!\n"; return false; }
        if (vi_nguon->biKhoa()) {
            cout << "=> Loi: Vi " << vi_nguon->layMaVi() << " dang bi khoa!\n"; return false;
        }
        if (laySoTien() > vi_nguon->laySoDu()) {
            cout << "=> Loi: Vi khong du so du! So du hien tai: "
                 << dinhDangTien(vi_nguon->laySoDu()) << "\n"; return false;
        }
        if (laySoTien() > vi_nguon->hanMucConLai()) {
            cout << "=> Loi: Vuot han muc ngay! Han muc con lai: "
                 << dinhDangTien(vi_nguon->hanMucConLai()) << "\n"; return false;
        }
        vi_nguon->truTien(laySoTien());
        vi_nguon->ghiNhanHanMuc(laySoTien());
        return true;
    }
    bool hoanTac() override {
        vi_nguon->congTien(laySoTien());
        vi_nguon->hoanLaiHanMuc(laySoTien());
        return true;
    }
    string moTa() override {
        return "Rut " + dinhDangTien(laySoTien()) + " tu " + vi_nguon->layMaVi();
    }
};

class Chuyen : public GiaoDich {
private:
    Vi *vi_nguon, *vi_dich;
public:
    Chuyen(Vi *nguon, Vi *dich, long long so_tien) : GiaoDich(so_tien) {
        vi_nguon = nguon; vi_dich = dich;
    }
    bool thucHien() override {

        if (vi_nguon == NULL) { cout << "=> Loi: Khong tim thay vi nguon!\n"; return false; }
        if (vi_dich == NULL) { cout << "=> Loi: Khong tim thay vi dich!\n"; return false; }
        if (vi_nguon->layMaVi() == vi_dich->layMaVi()) {
            cout << "=> Loi: Khong the chuyen tien cho chinh vi do!\n"; return false;
        }
        if (vi_nguon->biKhoa()) { cout << "=> Loi: Vi nguon dang bi khoa!\n"; return false; }
        if (vi_dich->biKhoa()) {
            cout << "=> Loi: Vi dich dang bi khoa, vi nguon khong bi tru tien!\n"; return false;
        }
        if (laySoTien() > vi_nguon->laySoDu()) {
            cout << "=> Loi: Vi nguon khong du so du!\n"; return false;
        }
        if (laySoTien() > vi_nguon->hanMucConLai()) {
            cout << "=> Loi: Vuot han muc ngay! Han muc con lai: "
                 << dinhDangTien(vi_nguon->hanMucConLai()) << "\n"; return false;
        }
        vi_nguon->truTien(laySoTien());
        vi_dich->congTien(laySoTien());
        vi_nguon->ghiNhanHanMuc(laySoTien());
        return true;
    }
    bool hoanTac() override {
        if (vi_dich->truTien(laySoTien()) == false) {
            cout << "=> Loi: Vi dich khong con du tien de hoan tac!\n"; return false;
        }
        vi_nguon->congTien(laySoTien());
        vi_nguon->hoanLaiHanMuc(laySoTien());
        return true;
    }
    string moTa() override {
        return "Chuyen " + dinhDangTien(laySoTien()) + " tu "
             + vi_nguon->layMaVi() + " sang " + vi_dich->layMaVi();
    }
};
