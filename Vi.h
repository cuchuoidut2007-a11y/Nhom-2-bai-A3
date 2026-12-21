#pragma once
#include "NguoiDung.h"

class Vi {
private:
    string ma_vi;
    NguoiDung chu_vi;
    long long so_du, da_dung_han_muc;
    bool dang_khoa;
    static int dem_so_vi;
public:
    Vi(NguoiDung chu, long long so_du_ban_dau = 0) {
        dem_so_vi++;
        ma_vi = (dem_so_vi < 10 ? "Vi00" : "Vi0") + to_string(dem_so_vi);
        chu_vi = chu; so_du = so_du_ban_dau; da_dung_han_muc = 0; dang_khoa = false;
    }
    virtual ~Vi() {}
    virtual long long hanMucNgay() = 0;
    virtual long long hanMucNapTuThe() = 0;
    virtual string loaiVi() = 0;
    long long hanMucConLai() { return hanMucNgay() - da_dung_han_muc; }
    void congTien(long long so_tien) { so_du += so_tien; }
    bool truTien(long long so_tien) {
        if (so_tien > so_du) return false;
        so_du -= so_tien; return true;
    }
    void ghiNhanHanMuc(long long so_tien) { da_dung_han_muc += so_tien; }
    void hoanLaiHanMuc(long long so_tien) {
        da_dung_han_muc -= so_tien;
        if (da_dung_han_muc < 0) da_dung_han_muc = 0;
    }
    void khoaVi() { dang_khoa = true; }
    void moVi() { dang_khoa = false; }
    void inThongTin() {
        string chu = chu_vi.layHoTen() + " (" + chu_vi.laySoDienThoai() + ")";
        cout << left << setw(8) << ma_vi << "| " << setw(22) << loaiVi()
             << "| " << setw(30) << chu << "| " << right << setw(17)
             << dinhDangTien(so_du) << " | " << setw(17)
             << dinhDangTien(hanMucConLai()) << " | "
             << left << (dang_khoa ? "DANG KHOA" : "Dang hoat dong") << endl;
    }
    Vi& operator+=(long long so_tien) { congTien(so_tien); return *this; }
    Vi& operator-=(long long so_tien) { truTien(so_tien); return *this; }
    bool operator==(const Vi &khac) { return ma_vi == khac.ma_vi; }
    friend ostream& operator<<(ostream &os, Vi &vi) {
        return os << vi.ma_vi << " | " << vi.loaiVi() << " | " << vi.chu_vi
                  << " | So du: " << dinhDangTien(vi.so_du);
    }
    string layMaVi() { return ma_vi; }
    NguoiDung layChuVi() { return chu_vi; }
    long long laySoDu() const { return so_du; }
    bool biKhoa() { return dang_khoa; }
};
int Vi::dem_so_vi = 0;

class ViCaNhan : public Vi {
public:
    ViCaNhan(NguoiDung chu, long long so_du = 0) : Vi(chu, so_du) {}
    long long hanMucNgay() override { return 20000000; }
    long long hanMucNapTuThe() override { return 10000000; }
    string loaiVi() override { return "Vi ca nhan"; }
};

class ViDoanhNghiep : public ViCaNhan {
private:
    string ma_so_thue;
public:
    ViDoanhNghiep(NguoiDung chu, long long so_du = 0) : ViCaNhan(chu, so_du) {
        ma_so_thue = "MST-GIA-LAP";
    }
    long long hanMucNgay() override { return 200000000; }
    long long hanMucNapTuThe() override { return 100000000; }
    string loaiVi() override { return "Vi doanh nghiep"; }
    string layMaSoThue() { return ma_so_thue; }
};

class ViDoanhNghiepLon : public ViDoanhNghiep {
public:
    ViDoanhNghiepLon(NguoiDung chu, long long so_du = 0) : ViDoanhNghiep(chu, so_du) {}
    long long hanMucNgay() override { return 1000000000; }
    long long hanMucNapTuThe() override { return 500000000; }
    string loaiVi() override { return "Vi doanh nghiep lon"; }
};
