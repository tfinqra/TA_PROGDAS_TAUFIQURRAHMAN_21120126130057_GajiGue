#pragma once
#include "Penggajian.h"
#include <msclr/marshal_cppstd.h>
using namespace std;

namespace PayrollIn {
    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;


    string KeStd(String^ teks) {
        return msclr::interop::marshal_as<string>(teks);
    }

    String^ KeNet(string teks) {
        return gcnew String(teks.c_str());
    }

    String^ Rupiah(double nilai) {
        return "Rp " + nilai.ToString("N0",
            System::Globalization::CultureInfo::GetCultureInfo("id-ID"));
    }

    public ref class PayrollForm : public Form
    {
    private:
        Penggajian* penggajian;

        TextBox^ txtId;
        TextBox^ txtNama;
        TextBox^ txtGajiPokok;
        ComboBox^ cmbJenis;
        NumericUpDown^ numMasaKerja;
        NumericUpDown^ numLembur;
        DataGridView^ tabel;
        Label^ lblTotal;
        Label^ lblRataRata;
        Label^ lblTertinggi;

    public:
        PayrollForm()
        {
            penggajian = new Penggajian();
            BuatTampilan();
            cmbJenis->SelectedIndex = 0;
            TampilkanTabel();
        }

        ~PayrollForm()
        {
            delete penggajian;
        }

    private:

        Label^ BuatLabel(String^ teks, int x, int y)
        {
            Label^ label = gcnew Label();
            label->Text = teks;
            label->Location = Point(x, y);
            label->AutoSize = true;
            Controls->Add(label);
            return label;
        }

        TextBox^ BuatTextBox(int x, int y, int lebar)
        {
            TextBox^ kotak = gcnew TextBox();
            kotak->Location = Point(x, y);
            kotak->Width = lebar;
            Controls->Add(kotak);
            return kotak;
        }

        NumericUpDown^ BuatAngka(int x, int y, int maksimal)
        {
            NumericUpDown^ angka = gcnew NumericUpDown();
            angka->Location = Point(x, y);
            angka->Width = 70;
            angka->Maximum = maksimal;
            Controls->Add(angka);
            return angka;
        }

        Button^ BuatTombol(String^ teks, int x)
        {
            Button^ tombol = gcnew Button();
            tombol->Text = teks;
            tombol->Location = Point(x, 105);
            tombol->Size = System::Drawing::Size(125, 32);
            tombol->FlatStyle = FlatStyle::Flat;
            tombol->BackColor = Color::FromArgb(46, 117, 182);
            tombol->ForeColor = Color::White;
            Controls->Add(tombol);
            return tombol;
        }


        void BuatTampilan()
        {
            // jendela
            Text = "PayrollIn - Sistem Penggajian Karyawan";
            ClientSize = System::Drawing::Size(820, 560);
            StartPosition = FormStartPosition::CenterScreen;
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            MaximizeBox = false;
            Font = gcnew System::Drawing::Font("Segoe UI", 9.5f);

            // input baris 1
            BuatLabel("ID", 20, 23);
            txtId = BuatTextBox(110, 20, 150);

            BuatLabel("Nama", 290, 23);
            txtNama = BuatTextBox(340, 20, 200);

            BuatLabel("Jenis", 570, 23);
            cmbJenis = gcnew ComboBox();
            cmbJenis->Location = Point(620, 20);
            cmbJenis->Width = 150;
            cmbJenis->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbJenis->Items->Add("Tetap");
            cmbJenis->Items->Add("Kontrak");
            cmbJenis->Items->Add("Magang");
            cmbJenis->SelectedIndexChanged += gcnew EventHandler(this, &PayrollForm::JenisDiganti);
            Controls->Add(cmbJenis);

            // input baris 2
            BuatLabel("Gaji Pokok", 20, 63);
            txtGajiPokok = BuatTextBox(110, 60, 150);

            BuatLabel("Masa Kerja (thn)", 290, 63);
            numMasaKerja = BuatAngka(410, 60, 50);

            BuatLabel("Jam Lembur", 510, 63);
            numLembur = BuatAngka(595, 60, 200);

            // tombol, masing-masing dihubungkan ke fungsinya
            BuatTombol("Tambah", 20)->Click += gcnew EventHandler(this, &PayrollForm::KlikTambah);
            BuatTombol("Update Lembur", 155)->Click += gcnew EventHandler(this, &PayrollForm::KlikUpdateLembur);
            BuatTombol("Slip Gaji", 290)->Click += gcnew EventHandler(this, &PayrollForm::KlikSlip);
            BuatTombol("Hapus", 425)->Click += gcnew EventHandler(this, &PayrollForm::KlikHapus);
            BuatTombol("Reset Form", 560)->Click += gcnew EventHandler(this, &PayrollForm::KlikReset);

            // tabel
            tabel = gcnew DataGridView();
            tabel->Location = Point(20, 150);
            tabel->Size = System::Drawing::Size(780, 330);
            tabel->Columns->Add("colId", "ID");
            tabel->Columns->Add("colNama", "Nama");
            tabel->Columns->Add("colJenis", "Jenis");
            tabel->Columns->Add("colKotor", "Gaji Kotor");
            tabel->Columns->Add("colPotongan", "Potongan");
            tabel->Columns->Add("colBersih", "Gaji Bersih");
            tabel->ReadOnly = true;
            tabel->AllowUserToAddRows = false;
            tabel->AllowUserToDeleteRows = false;
            tabel->MultiSelect = false;
            tabel->RowHeadersVisible = false;
            tabel->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            tabel->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

            // urutan baris tabel harus tetap sama dengan urutan array
            for (int i = 0; i < tabel->Columns->Count; i++) {
                tabel->Columns[i]->SortMode = DataGridViewColumnSortMode::NotSortable;
            }
            Controls->Add(tabel);

            // rekap di bagian bawah
            lblTotal = BuatLabel("", 20, 492);
            lblRataRata = BuatLabel("", 420, 492);
            lblTertinggi = BuatLabel("", 20, 520);
        }

        // ================= FUNGSI BANTU =================

        // Isi ulang tabel dan rekap
        void TampilkanTabel()
        {
            tabel->Rows->Clear();

            for (int i = 0; i < penggajian->getJumlah(); i++)
            {
                Karyawan* k = penggajian->get(i);
                double gajiKotor = k->hitungGajiKotor();

                tabel->Rows->Add(
                    KeNet(k->getId()),
                    KeNet(k->getNama()),
                    KeNet(k->getJenis()),
                    Rupiah(gajiKotor),
                    Rupiah(k->hitungPotongan(gajiKotor)),
                    Rupiah(k->hitungGajiBersih()));
            }

            lblTotal->Text = "Total Pengeluaran Gaji: " + Rupiah(penggajian->hitungTotal());
            lblRataRata->Text = "Rata-rata Gaji: " + Rupiah(penggajian->hitungRataRata());

            int tertinggi = penggajian->cariTertinggi();
            if (tertinggi == -1) {
                lblTertinggi->Text = "Gaji Tertinggi: -";
            }
            else {
                Karyawan* k = penggajian->get(tertinggi);
                lblTertinggi->Text = "Gaji Tertinggi: " + KeNet(k->getNama())
                    + " (" + Rupiah(k->hitungGajiBersih()) + ")";
            }
        }

        void BersihkanForm()
        {
            txtId->Clear();
            txtNama->Clear();
            txtGajiPokok->Clear();
            numMasaKerja->Value = 0;
            numLembur->Value = 0;
            cmbJenis->SelectedIndex = 0;
            txtId->Focus();
        }

        void Peringatan(String^ pesan)
        {
            MessageBox::Show(pesan, "Peringatan", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }

        // true jika ada baris tabel yang dipilih
        bool AdaYangDipilih()
        {
            if (tabel->CurrentRow == nullptr) {
                MessageBox::Show("Pilih karyawan di tabel dulu!", "Info");
                return false;
            }
            return true;
        }

        // ================= AKSI TOMBOL =================

        void JenisDiganti(Object^ sender, EventArgs^ e)
        {
            numMasaKerja->Enabled = (cmbJenis->Text == "Tetap");  // hanya karyawan tetap
            numLembur->Enabled = (cmbJenis->Text != "Magang");    // magang tanpa lembur
        }

        void KlikTambah(Object^ sender, EventArgs^ e)
        {
            String^ teksId = txtId->Text->Trim();
            String^ teksNama = txtNama->Text->Trim();
            String^ teksGaji = txtGajiPokok->Text->Replace(".", "")->Trim();
            double gaji = 0;

            // periksa input
            if (teksId == "" || teksNama == "") {
                Peringatan("ID dan Nama wajib diisi!");
                return;
            }
            if (!Double::TryParse(teksGaji, gaji) || gaji <= 0) {
                Peringatan("Gaji pokok harus berupa angka lebih dari 0!");
                return;
            }
            if (penggajian->cariIndex(KeStd(teksId)) != -1) {
                Peringatan("ID sudah terdaftar!");
                return;
            }
            if (penggajian->getJumlah() >= 100) {
                Peringatan("Kapasitas karyawan penuh (100)!");
                return;
            }

            string id = KeStd(teksId);
            string nama = KeStd(teksNama);
            int masaKerja = Convert::ToInt32(numMasaKerja->Value);
            int lembur = Convert::ToInt32(numLembur->Value);

            // buat objek sesuai jenis karyawan
            Karyawan* k;
            if (cmbJenis->Text == "Tetap") {
                k = new KaryawanTetap(id, nama, gaji, masaKerja);
            }
            else if (cmbJenis->Text == "Kontrak") {
                k = new KaryawanKontrak(id, nama, gaji);
            }
            else {
                k = new Magang(id, nama, gaji);
            }
            k->setJamLembur(lembur);

            penggajian->tambah(k);
            TampilkanTabel();
            BersihkanForm();
        }

        void KlikUpdateLembur(Object^ sender, EventArgs^ e)
        {
            if (!AdaYangDipilih()) return;

            int index = tabel->CurrentRow->Index;
            penggajian->get(index)->setJamLembur(Convert::ToInt32(numLembur->Value));
            TampilkanTabel();
        }

        void KlikSlip(Object^ sender, EventArgs^ e)
        {
            if (!AdaYangDipilih()) return;

            Karyawan* k = penggajian->get(tabel->CurrentRow->Index);
            double gajiKotor = k->hitungGajiKotor();

            String^ slip = "========== SLIP GAJI ==========\n";
            slip += "Nama         : " + KeNet(k->getNama()) + "\n";
            slip += "Jenis        : " + KeNet(k->getJenis()) + "\n";
            slip += "-------------------------------\n";
            slip += "Gaji Pokok   : " + Rupiah(k->getGajiPokok()) + "\n";
            slip += "Tunjangan    : " + Rupiah(k->hitungTunjangan()) + "\n";
            slip += "Lembur       : " + Rupiah(k->hitungLembur()) + "\n";
            slip += "Gaji Kotor   : " + Rupiah(gajiKotor) + "\n";
            slip += "Potongan     : " + Rupiah(k->hitungPotongan(gajiKotor)) + "\n";
            slip += "-------------------------------\n";
            slip += "GAJI BERSIH  : " + Rupiah(k->hitungGajiBersih()) + "\n";
            slip += "===============================";

            MessageBox::Show(slip, "Slip Gaji", MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        void KlikHapus(Object^ sender, EventArgs^ e)
        {
            if (!AdaYangDipilih()) return;

            System::Windows::Forms::DialogResult jawaban = MessageBox::Show(
                "Yakin ingin menghapus karyawan ini?", "Konfirmasi",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);

            if (jawaban == System::Windows::Forms::DialogResult::Yes) {
                penggajian->hapus(tabel->CurrentRow->Index);
                TampilkanTabel();
            }
        }

        void KlikReset(Object^ sender, EventArgs^ e)
        {
            BersihkanForm();
        }
    };
}
