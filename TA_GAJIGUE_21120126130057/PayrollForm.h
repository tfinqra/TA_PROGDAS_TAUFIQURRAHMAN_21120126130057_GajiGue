#pragma once
#pragma once
#include "Penggajian.h"
#include <msclr/marshal_cppstd.h>
using namespace std;

namespace PayrollIn {
    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    inline string KeStd(String^ s) {
        return msclr::interop::marshal_as<string>(s);
    }
    inline String^ KeNet(const string& s) {
        return gcnew String(s.c_str());
    }
    inline String^ Rupiah(double nilai) {
        return "Rp " + nilai.ToString("N0",
            System::Globalization::CultureInfo::GetCultureInfo("id-ID"));
    }

    public ref class PayrollForm : public Form
    {
    private:
        Penggajian* pg;

        TextBox^ txtId;
        TextBox^ txtNama;
        ComboBox^ cmbJenis;
        TextBox^ txtGajiPokok;
        NumericUpDown^ numMasaKerja;
        NumericUpDown^ numLembur;
        Button^ btnTambah;
        Button^ btnUpdateLembur;
        Button^ btnSlip;
        Button^ btnHapus;
        Button^ btnReset;
        DataGridView^ dgvKaryawan;
        Label^ lblTotal;
        Label^ lblTertinggi;
        Label^ lblRataRata;

    public:
        PayrollForm()
        {
            pg = new Penggajian();
            BuatTampilan();
            cmbJenis->SelectedIndex = 0;
            TampilkanTabel();
        }

        ~PayrollForm()
        {
            delete pg;
        }

    private:
        // ---------- helper pembuat kontrol ----------
        Label^ BuatLabel(String^ teks, int x, int y)
        {
            Label^ l = gcnew Label();
            l->Text = teks;
            l->Location = Point(x, y);
            l->AutoSize = true;
            this->Controls->Add(l);
            return l;
        }

        TextBox^ BuatTextBox(int x, int y, int w)
        {
            TextBox^ t = gcnew TextBox();
            t->Location = Point(x, y);
            t->Width = w;
            this->Controls->Add(t);
            return t;
        }

        NumericUpDown^ BuatNumeric(int x, int y, int w, int maks)
        {
            NumericUpDown^ n = gcnew NumericUpDown();
            n->Location = Point(x, y);
            n->Width = w;
            n->Minimum = 0;
            n->Maximum = maks;
            this->Controls->Add(n);
            return n;
        }

        Button^ BuatTombol(String^ teks, int x, EventHandler^ aksi)
        {
            Button^ b = gcnew Button();
            b->Text = teks;
            b->Location = Point(x, 105);
            b->Size = System::Drawing::Size(125, 32);
            b->FlatStyle = FlatStyle::Flat;
            b->BackColor = Color::FromArgb(46, 117, 182);
            b->ForeColor = Color::White;
            b->Click += aksi;
            this->Controls->Add(b);
            return b;
        }

        // ---------- susun tampilan ----------
        void BuatTampilan()
        {
            this->Text = "PayrollIn - Sistem Penggajian Karyawan";
            this->ClientSize = System::Drawing::Size(820, 560);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f);

            // baris 1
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
            cmbJenis->SelectedIndexChanged +=
                gcnew EventHandler(this, &PayrollForm::cmbJenis_Changed);
            this->Controls->Add(cmbJenis);

            // baris 2
            BuatLabel("Gaji Pokok", 20, 63);
            txtGajiPokok = BuatTextBox(110, 60, 150);
            BuatLabel("Masa Kerja (thn)", 290, 63);
            numMasaKerja = BuatNumeric(410, 60, 70, 50);
            BuatLabel("Jam Lembur", 510, 63);
            numLembur = BuatNumeric(595, 60, 70, 200);

            // tombol
            btnTambah = BuatTombol("Tambah", 20,
                gcnew EventHandler(this, &PayrollForm::btnTambah_Click));
            btnUpdateLembur = BuatTombol("Update Lembur", 155,
                gcnew EventHandler(this, &PayrollForm::btnUpdateLembur_Click));
            btnSlip = BuatTombol("Slip Gaji", 290,
                gcnew EventHandler(this, &PayrollForm::btnSlip_Click));
            btnHapus = BuatTombol("Hapus", 425,
                gcnew EventHandler(this, &PayrollForm::btnHapus_Click));
            btnReset = BuatTombol("Reset Form", 560,
                gcnew EventHandler(this, &PayrollForm::btnReset_Click));

            // tabel
            dgvKaryawan = gcnew DataGridView();
            dgvKaryawan->Location = Point(20, 150);
            dgvKaryawan->Size = System::Drawing::Size(780, 330);
            dgvKaryawan->Columns->Add("colId", "ID");
            dgvKaryawan->Columns->Add("colNama", "Nama");
            dgvKaryawan->Columns->Add("colJenis", "Jenis");
            dgvKaryawan->Columns->Add("colKotor", "Gaji Kotor");
            dgvKaryawan->Columns->Add("colPotongan", "Potongan");
            dgvKaryawan->Columns->Add("colBersih", "Gaji Bersih");
            dgvKaryawan->ReadOnly = true;
            dgvKaryawan->AllowUserToAddRows = false;
            dgvKaryawan->MultiSelect = false;
            dgvKaryawan->RowHeadersVisible = false;
            dgvKaryawan->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvKaryawan->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->Controls->Add(dgvKaryawan);

            // label rekap
            lblTotal = BuatLabel("Total Pengeluaran Gaji: -", 20, 492);
            lblRataRata = BuatLabel("Rata-rata Gaji: -", 420, 492);
            lblTertinggi = BuatLabel("Gaji Tertinggi: -", 20, 520);
        }

        // ---------- isi tabel + rekap (PERULANGAN) ----------
        void TampilkanTabel()
        {
            dgvKaryawan->Rows->Clear();
            for (int i = 0; i < pg->getJumlah(); i++)
            {
                Karyawan* k = pg->get(i);
                double kotor = k->hitungGajiKotor();
                double bersih = k->hitungGajiBersih();

                cli::array<Object^>^ baris = gcnew cli::array<Object^>(6);
                baris[0] = KeNet(k->getId());
                baris[1] = KeNet(k->getNama());
                baris[2] = KeNet(k->getJenis());
                baris[3] = Rupiah(kotor);
                baris[4] = Rupiah(kotor - bersih);
                baris[5] = Rupiah(bersih);
                dgvKaryawan->Rows->Add(baris);
            }

            lblTotal->Text = "Total Pengeluaran Gaji: " + Rupiah(pg->hitungTotal());
            lblRataRata->Text = "Rata-rata Gaji: " + Rupiah(pg->hitungRataRata());

            int idx = pg->cariTertinggi();
            if (idx >= 0)
                lblTertinggi->Text = "Gaji Tertinggi: " + KeNet(pg->get(idx)->getNama())
                + " (" + Rupiah(pg->get(idx)->hitungGajiBersih()) + ")";
            else
                lblTertinggi->Text = "Gaji Tertinggi: -";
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

        // ---------- event ----------
        void cmbJenis_Changed(Object^ sender, EventArgs^ e)
        {
            numMasaKerja->Enabled = (cmbJenis->SelectedIndex == 0);  // hanya Tetap
            numLembur->Enabled = (cmbJenis->SelectedIndex != 2);     // Magang tanpa lembur
        }

        void btnTambah_Click(Object^ sender, EventArgs^ e)
        {
            String^ idText = txtId->Text->Trim();
            String^ namaText = txtNama->Text->Trim();
            double gaji;

            if (idText->Length == 0 || namaText->Length == 0) {
                MessageBox::Show("ID dan Nama wajib diisi!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            String^ gajiText = txtGajiPokok->Text->Replace(".", "")->Trim();
            if (!Double::TryParse(gajiText, gaji) || gaji <= 0) {
                MessageBox::Show("Gaji pokok harus berupa angka lebih dari 0!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            string id = KeStd(idText);
            if (pg->cariIndex(id) != -1) {
                MessageBox::Show("ID sudah terdaftar!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            if (pg->getJumlah() >= 100) {
                MessageBox::Show("Kapasitas karyawan penuh (100)!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            string nama = KeStd(namaText);
            int masaKerja = Convert::ToInt32(numMasaKerja->Value);
            int lembur = Convert::ToInt32(numLembur->Value);

            Karyawan* k = nullptr;
            switch (cmbJenis->SelectedIndex) {
            case 0:  k = new KaryawanTetap(id, nama, gaji, masaKerja); break;
            case 1:  k = new KaryawanKontrak(id, nama, gaji); break;
            default: k = new Magang(id, nama, gaji); break;
            }
            k->setJamLembur(lembur);

            pg->tambah(k);
            TampilkanTabel();
            BersihkanForm();
        }

        void btnUpdateLembur_Click(Object^ sender, EventArgs^ e)
        {
            if (dgvKaryawan->CurrentRow == nullptr) {
                MessageBox::Show("Pilih karyawan di tabel dulu!", "Info");
                return;
            }
            int idx = dgvKaryawan->CurrentRow->Index;
            pg->get(idx)->setJamLembur(Convert::ToInt32(numLembur->Value));
            TampilkanTabel();
        }

        void btnSlip_Click(Object^ sender, EventArgs^ e)
        {
            if (dgvKaryawan->CurrentRow == nullptr) {
                MessageBox::Show("Pilih karyawan di tabel dulu!", "Info");
                return;
            }
            Karyawan* k = pg->get(dgvKaryawan->CurrentRow->Index);
            double kotor = k->hitungGajiKotor();

            String^ slip = "========== SLIP GAJI ==========\n";
            slip += "Nama         : " + KeNet(k->getNama()) + "\n";
            slip += "Jenis        : " + KeNet(k->getJenis()) + "\n";
            slip += "-------------------------------\n";
            slip += "Gaji Pokok   : " + Rupiah(k->getGajiPokok()) + "\n";
            slip += "Tunjangan    : " + Rupiah(k->hitungTunjangan()) + "\n";
            slip += "Lembur       : " + Rupiah(k->hitungLembur()) + "\n";
            slip += "Gaji Kotor   : " + Rupiah(kotor) + "\n";
            slip += "Potongan     : " + Rupiah(k->hitungPotongan(kotor)) + "\n";
            slip += "-------------------------------\n";
            slip += "GAJI BERSIH  : " + Rupiah(k->hitungGajiBersih()) + "\n";
            slip += "===============================";

            MessageBox::Show(slip, "Slip Gaji", MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }

        void btnHapus_Click(Object^ sender, EventArgs^ e)
        {
            if (dgvKaryawan->CurrentRow == nullptr) {
                MessageBox::Show("Pilih karyawan di tabel dulu!", "Info");
                return;
            }
            if (MessageBox::Show("Yakin ingin menghapus karyawan ini?", "Konfirmasi",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question)
                == System::Windows::Forms::DialogResult::Yes)
            {
                pg->hapus(dgvKaryawan->CurrentRow->Index);
                TampilkanTabel();
            }
        }

        void btnReset_Click(Object^ sender, EventArgs^ e)
        {
            BersihkanForm();
        }
    };
}