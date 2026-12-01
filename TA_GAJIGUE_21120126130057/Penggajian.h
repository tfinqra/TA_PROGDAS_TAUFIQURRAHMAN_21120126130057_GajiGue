#pragma once
#pragma once
#include "Karyawan.h"
using namespace std;

class Penggajian {
private:
    Karyawan* daftar[100];
    int jumlah;
public:
    Penggajian() : jumlah(0) {
        for (int i = 0; i < 100; i++) daftar[i] = nullptr;
    }
    ~Penggajian() {
        for (int i = 0; i < jumlah; i++) delete daftar[i];
    }

    int getJumlah() const { return jumlah; }
    Karyawan* get(int i) const { return daftar[i]; }

    int cariIndex(const string& id) const {
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i]->getId() == id) return i;
        }
        return -1;
    }

    bool tambah(Karyawan* k) {
        if (jumlah >= 100) return false;
        daftar[jumlah] = k;
        jumlah++;
        return true;
    }

    bool hapus(int idx) {
        if (idx < 0 || idx >= jumlah) return false;
        delete daftar[idx];
        for (int i = idx; i < jumlah - 1; i++) {
            daftar[i] = daftar[i + 1];
        }
        daftar[jumlah - 1] = nullptr;
        jumlah--;
        return true;
    }

    double hitungTotal() const {
        double total = 0;
        for (int i = 0; i < jumlah; i++) {
            total += daftar[i]->hitungGajiBersih();
        }
        return total;
    }

    double hitungRataRata() const {
        if (jumlah == 0) return 0;
        return hitungTotal() / jumlah;
    }

    int cariTertinggi() const {
        if (jumlah == 0) return -1;
        int idx = 0;
        for (int i = 1; i < jumlah; i++) {
            if (daftar[i]->hitungGajiBersih() > daftar[idx]->hitungGajiBersih())
                idx = i;
        }
        return idx;
    }
};