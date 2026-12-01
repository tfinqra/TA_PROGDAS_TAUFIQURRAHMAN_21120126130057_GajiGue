#pragma once
#include <string>
using namespace std;

class Karyawan {
protected:
    string id;
    string nama;
    double gajiPokok;
    int jamLembur;

public:
    Karyawan(string id, string nama, double gajiPokok) {
        this->id = id;
        this->nama = nama;
        this->gajiPokok = gajiPokok;
        jamLembur = 0;
    }
    virtual ~Karyawan() {}

    string getId() { return id; }
    string getNama() { return nama; }
    double getGajiPokok() { return gajiPokok; }
    void setJamLembur(int jam) { jamLembur = jam; }


    virtual string getJenis() = 0;
    virtual double hitungTunjangan() = 0;
    virtual double hitungLembur() = 0;
    virtual double hitungPotongan(double gajiKotor) = 0;

    double hitungGajiKotor() {
        return gajiPokok + hitungTunjangan() + hitungLembur();
    }

    double hitungGajiBersih() {
        double gajiKotor = hitungGajiKotor();
        return gajiKotor - hitungPotongan(gajiKotor);
    }
};


class KaryawanTetap : public Karyawan {
private:
    int masaKerja;

public:
    KaryawanTetap(string id, string nama, double gajiPokok, int masaKerja)
        : Karyawan(id, nama, gajiPokok) {
        this->masaKerja = masaKerja;
    }

    string getJenis() { return "Tetap"; }


    double hitungTunjangan() {
        int tahun = masaKerja;
        if (tahun > 10) {
            tahun = 10;
        }
        return gajiPokok * 0.02 * tahun;
    }


    double hitungLembur() { return jamLembur * 20000.0; }


    double hitungPotongan(double gajiKotor) {
        double bpjs = gajiKotor * 0.02;
        double pajak = 0;
        if (gajiKotor > 5000000) {
            pajak = gajiKotor * 0.05;
        }
        return bpjs + pajak;
    }
};


class KaryawanKontrak : public Karyawan {
public:
    KaryawanKontrak(string id, string nama, double gajiPokok)
        : Karyawan(id, nama, gajiPokok) {
    }

    string getJenis() { return "Kontrak"; }
    double hitungTunjangan() { return 0; }
    double hitungLembur() { return jamLembur * 15000.0; }              
    double hitungPotongan(double gajiKotor) { return gajiKotor * 0.01; }
};


class Magang : public Karyawan {
public:
    Magang(string id, string nama, double gajiPokok)
        : Karyawan(id, nama, gajiPokok) {
    }

    string getJenis() { return "Magang"; }
    double hitungTunjangan() { return 0; }
    double hitungLembur() { return 0; }
    double hitungPotongan(double gajiKotor) { return 0; }
};
