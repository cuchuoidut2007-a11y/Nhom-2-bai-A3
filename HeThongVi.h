#pragma once
#include "LichSu.h"
#include "GiaoDichFactory.h"

class HeThongVi {
private:
    Vi *mang_vi[200];
    int so_luong, so_dong_sao_ke;
    LichSu lich_su;
    string mang_sao_ke[1000];
public:
    HeThongVi() { so_luong = 0; so_dong_sao_ke = 0; }
    ~HeThongVi() { for (int i = 0; i < so_luong; i++) delete mang_vi[i]; }
    void taoDuLieuMau() {
        mang_vi[so_luong++] = new ViCaNhan(NguoiDung("Nguyen Van A", "0900000001"), 5000000);
        mang_vi[so_luong++] = new ViDoanhNghiep(NguoiDung("Cong ty ABC", "0900000002"), 500000000);
        mang_vi[so_luong++] = new ViDoanhNghiepLon(NguoiDung("Tap doan XYZ", "0900000003"), 5000000000LL);
    }
    Vi* timVi(string ma_vi) {
        for (int i = 0; i < so_luong; i++)
            if (mang_vi[i]->layMaVi() == ma_vi) return mang_vi[i];
        return NULL;
    }
    void inDanhSach() {
        if (so_luong == 0) { cout << "He thong chua co vi nao!\n"; return; }
        cout << left << setw(8) << "MA VI" << "| " << setw(22) << "LOAI VI"
             << "| " << setw(30) << "CHU VI" << "| " << right << setw(17)
             << "SO DU" << " | " << setw(17) << "HAN MUC CON LAI"
             << " | " << left << "TRANG THAI" << endl;
        cout << string(122, '-') << endl;
        for (int i = 0; i < so_luong; i++) mang_vi[i]->inThongTin();
    }
    long long tongSoDu() {
        long long tong = 0;
        for (int i = 0; i < so_luong; i++) tong += mang_vi[i]->laySoDu();
        return tong;
    }
    void doiChieuTongSoDu() {
        cout << "\n--- DOI CHIEU TONG SO DU ---\n";
        for (int i = 0; i < so_luong; i++)
            cout << mang_vi[i]->layMaVi() << ": " << dinhDangTien(mang_vi[i]->laySoDu()) << endl;
        cout << "TONG CONG: " << dinhDangTien(tongSoDu()) << endl;
    }
    void thucHienGiaoDich(GiaoDich *gd) {
        if (gd->thucHien()) {
            cout << "=> " << gd->moTa() << " thanh cong!\n";
            mang_sao_ke[so_dong_sao_ke++] = gd->layMaGiaoDich() + " | " + gd->moTa();
            lich_su.themGiaoDich(gd);
        } else delete gd;
    }
    void taoVi() {
        if (so_luong >= 200) { cout << "He thong day roi!\n"; return; }
        int loai;
        do {
            cout << "1. Vi ca nhan\n2. Vi doanh nghiep\n3. Vi doanh nghiep lon\n";
            loai = nhapSo("Nhap loai vi (1-3): ", 1);
        } while (loai > 3);
        string ho_ten, so_dien_thoai;
        cout << "Nhap ten chu vi: "; getline(cin, ho_ten);
        cout << "Nhap so dien thoai gia lap: "; getline(cin, so_dien_thoai);
        long long so_du = nhapSo("Nhap so du ban dau (VND): ", 0);
        NguoiDung chu_vi(ho_ten, so_dien_thoai);
        if (loai == 1) mang_vi[so_luong] = new ViCaNhan(chu_vi, so_du);
        else if (loai == 2) mang_vi[so_luong] = new ViDoanhNghiep(chu_vi, so_du);
        else mang_vi[so_luong] = new ViDoanhNghiepLon(chu_vi, so_du);
        so_luong++;
        cout << "=> Da tao vi thanh cong!\n";
        mang_vi[so_luong - 1]->inThongTin();
        lich_su.ghiNhatKy("Tao " + mang_vi[so_luong - 1]->loaiVi() + " "
                        + mang_vi[so_luong - 1]->layMaVi() + " cho " + ho_ten);
    }
    void napTien() {
        inDanhSach();
        string ma_vi;
        cout << "Nhap ma vi can nap: "; getline(cin, ma_vi);
        Vi *vi = timVi(ma_vi);
        if (vi == NULL) { cout << "=> Loi: Khong tim thay vi " << ma_vi << "!\n"; return; }
        int cach_nap;
        do {
            cout << "1. Nap tien mat (mo phong)\n2. Nap tu the (4 so cuoi gia lap)\n";
            cach_nap = nhapSo("Chon cach nap (1-2): ", 1);
        } while (cach_nap > 2);
        long long so_tien = nhapSo("Nhap so tien nap (VND): ", 1);
        if (cach_nap == 2) {
            string bon_so_cuoi;
            cout << "Nhap 4 so cuoi cua the gia lap: "; getline(cin, bon_so_cuoi);
            thucHienGiaoDich(GiaoDichFactory::taoGiaoDich(2, NULL, vi, so_tien, bon_so_cuoi));
        } else thucHienGiaoDich(GiaoDichFactory::taoGiaoDich(1, NULL, vi, so_tien, ""));
    }
    void rutTien() {
        inDanhSach();
        string ma_vi;
        cout << "Nhap ma vi can rut: "; getline(cin, ma_vi);
        Vi *vi = timVi(ma_vi);
        if (vi == NULL) { cout << "=> Loi: Khong tim thay vi " << ma_vi << "!\n"; return; }
        long long so_tien = nhapSo("Nhap so tien rut (VND): ", 1);
        thucHienGiaoDich(GiaoDichFactory::taoGiaoDich(3, vi, NULL, so_tien, ""));
    }
    void chuyenTien() {
        inDanhSach();
        string ma_nguon, ma_dich;
        cout << "Nhap ma vi nguon: "; getline(cin, ma_nguon);
        cout << "Nhap ma vi dich: "; getline(cin, ma_dich);
        long long so_tien = nhapSo("Nhap so tien chuyen (VND): ", 1);
        thucHienGiaoDich(GiaoDichFactory::taoGiaoDich(4, timVi(ma_nguon), timVi(ma_dich), so_tien, ""));
    }
    void hoanTac() {
        string mo_ta = lich_su.hoanTacGanNhat();
        if (mo_ta != "") {
            cout << "=> " << mo_ta << " thanh cong!\n";
            mang_sao_ke[so_dong_sao_ke++] = mo_ta;
        }
    }
    void xemLichSu() { lich_su.inLichSu(); }
    void saoKe() {
        cout << "\n--- SAO KE ---\n";
        if (so_dong_sao_ke == 0) cout << "Chua co giao dich nao!\n";
        for (int i = 0; i < so_dong_sao_ke; i++)
            cout << i + 1 << ". " << mang_sao_ke[i] << endl;
        doiChieuTongSoDu();
    }
    void khoaMoVi() {
        inDanhSach();
        string ma_vi;
        cout << "Nhap ma vi: "; getline(cin, ma_vi);
        Vi *vi = timVi(ma_vi);
        if (vi == NULL) { cout << "=> Loi: Khong tim thay vi " << ma_vi << "!\n"; return; }
        int chon;
        do { chon = nhapSo("Nhap 1 de khoa, 2 de mo vi: ", 1); } while (chon > 2);
        if (chon == 1) { vi->khoaVi(); cout << "=> Da khoa vi " << ma_vi << "!\n"; }
        else { vi->moVi(); cout << "=> Da mo vi " << ma_vi << "!\n"; }
    }
};
