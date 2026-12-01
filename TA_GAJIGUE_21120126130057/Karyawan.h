#pragma once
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
    Karyawan(string i, string n, double g)
        : id(i), nama(n), gajiPokok(g), jamLembur(0) {
    }
    virtual ~Karyawan() {}

    string getId() const { return id; }
    string getNama() const { return nama; }
    double getGajiPokok() const { return gajiPokok; }
    int getJamLembur() const { return jamLembur; }
    void setJamLembur(int j) { jamLembur = j; }

    virtual string getJenis() const = 0;
    virtual double hitungTunjangan() const = 0;
    virtual double hitungLembur() const = 0;
    virtual double hitungPotongan(double gajiKotor) const = 0;

    double hitungGajiKotor() const {
        return gajiPokok + hitungTunjangan() + hitungLembur();
    }
    double hitungGajiBersih() const {
        double kotor = hitungGajiKotor();
        return kotor - hitungPotongan(kotor);
    }
};

class KaryawanTetap : public Karyawan {
private:
    int masaKerja;
public:
    KaryawanTetap(string i, string n, double g, int mk)
        : Karyawan(i, n, g), masaKerja(mk) {
    }

    string getJenis() const override { return "Tetap"; }

    double hitungTunjangan() const override {
        int tahun = (masaKerja > 10) ? 10 : masaKerja;
        return gajiPokok * 0.02 * tahun;
    }
    double hitungLembur() const override { return jamLembur * 20000.0; }

    double hitungPotongan(double gajiKotor) const override {
        double bpjs = gajiKotor * 0.02;
        double pajak = 0;
        if (gajiKotor > 5000000) pajak = gajiKotor * 0.05;
        return bpjs + pajak;
    }
};

class KaryawanKontrak : public Karyawan {
public:
    KaryawanKontrak(string i, string n, double g) : Karyawan(i, n, g) {}

    string getJenis() const override { return "Kontrak"; }
    double hitungTunjangan() const override { return 0; }
    double hitungLembur() const override { return jamLembur * 15000.0; }
    double hitungPotongan(double gajiKotor) const override {
        return gajiKotor * 0.01;
    }
};

class Magang : public Karyawan {
public:
    Magang(string i, string n, double g) : Karyawan(i, n, g) {}

    string getJenis() const override { return "Magang"; }
    double hitungTunjangan() const override { return 0; }
    double hitungLembur() const override { return 0; }
    double hitungPotongan(double) const override { return 0; }
};