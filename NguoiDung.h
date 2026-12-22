#pragma once
#include "TienIch.h"

class NguoiDung {
private:
    string ho_ten, so_dien_thoai;
public:
    NguoiDung() { ho_ten = ""; so_dien_thoai = ""; }
    NguoiDung(string ten, string sdt) { ho_ten = ten; so_dien_thoai = sdt; }
    NguoiDung(const NguoiDung &khac) { ho_ten = khac.ho_ten; so_dien_thoai = khac.so_dien_thoai; }
    NguoiDung& operator=(const NguoiDung &khac) {
        ho_ten = khac.ho_ten; so_dien_thoai = khac.so_dien_thoai; return *this;
    }
    string layHoTen() { return ho_ten; }
    string laySoDienThoai() { return so_dien_thoai; }
    friend ostream& operator<<(ostream &os, const NguoiDung &nd) {
        return os << nd.ho_ten << " (" << nd.so_dien_thoai << ")";
    }
};
