#pragma once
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
