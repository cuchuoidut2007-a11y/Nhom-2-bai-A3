#pragma once
#include "GiaoDich.h"

class GiaoDichFactory {
public:

    static GiaoDich* taoGiaoDich(int loai, Vi *nguon, Vi *dich,
                                 long long so_tien, string bon_so_cuoi) {
        if (loai == 1) return new Nap(dich, so_tien);
        if (loai == 2) return new NapTuThe(dich, so_tien, bon_so_cuoi);
        if (loai == 3) return new Rut(nguon, so_tien);
        return new Chuyen(nguon, dich, so_tien);
    }
};
