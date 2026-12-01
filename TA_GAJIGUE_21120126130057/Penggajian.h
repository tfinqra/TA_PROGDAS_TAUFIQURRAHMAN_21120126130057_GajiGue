#pragma once
#include "Karyawan.h"
using namespace std;


class Penggajian {
private:
    Karyawan* daftar[100];
    int jumlah;

public:
    Penggajian() {
        jumlah = 0;
    }

    ~Penggajian() {
        for (int i = 0; i < jumlah; i++) {
            delete daftar[i];
        }
    }

    int getJumlah() { return jumlah; }
    Karyawan* get(int i) { return daftar[i]; }


    int cariIndex(string id) {
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    void tambah(Karyawan* karyawan) {
        daftar[jumlah] = karyawan;
        jumlah++;
    }


    void hapus(int index) {
        delete daftar[index];
        for (int i = index; i < jumlah - 1; i++) {
            daftar[i] = daftar[i + 1];
        }
        jumlah--;
    }

    double hitungTotal() {
        double total = 0;
        for (int i = 0; i < jumlah; i++) {
            total += daftar[i]->hitungGajiBersih();
        }
        return total;
    }

    double hitungRataRata() {
        if (jumlah == 0) {
            return 0;
        }
        return hitungTotal() / jumlah;
    }

    int cariTertinggi() {
        if (jumlah == 0) {
            return -1;
        }
        int tertinggi = 0;
        for (int i = 1; i < jumlah; i++) {
            if (daftar[i]->hitungGajiBersih() > daftar[tertinggi]->hitungGajiBersih()) {
                tertinggi = i;
            }
        }
        return tertinggi;
    }
};
