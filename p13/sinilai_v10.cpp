#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir = 0;
    string huruf;
};

// Fungsi lama
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran,
              double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(string nama, double nilai_akhir,
                string huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b,
                        int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi pengolahan data mahasiswa
Mahasiswa bacaMahasiswa();
double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);
int indeksTertinggi(const Mahasiswa daftar[], int mulai, int jumlah);
void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);
void cetakPeringkat(const Mahasiswa daftar[], int jumlah);
void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v1.0 ===\n";

    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    Mahasiswa daftar[MAKS];

    for (int i = 0; i < jumlah_mahasiswa; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1
             << " dari " << jumlah_mahasiswa << " ---\n";

        daftar[i] = bacaMahasiswa();

        cetakBaris(
            daftar[i].nama,
            daftar[i].nilai_akhir,
            daftar[i].huruf,
            daftar[i].nilai_akhir >= 60
        );
    }

    urutkanMenurun(daftar, jumlah_mahasiswa);
    cetakPeringkat(daftar, jumlah_mahasiswa);

    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    hitungSebaran(
        daftar, jumlah_mahasiswa,
        jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e
    );

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << rerataKelas(daftar, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << daftar[0].nama
         << " (" << daftar[0].nilai_akhir << ")\n";

    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    return 0;
}

// ==========================================
// FUNGSI LAMA
// ==========================================

int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat 1 sampai "
             << MAKS << ". Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');
    return jumlah;
}

string bacaNama() {
    string nama;
    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        bool ada_huruf = false;
        bool ada_angka = false;

        for (int i = 0; i < static_cast<int>(nama.length()); i++) {
            unsigned char karakter =
                static_cast<unsigned char>(nama[i]);

            if (nama[i] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(karakter)) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }

    } while (!sah);

    bool awal_kata = true;

    for (int i = 0; i < static_cast<int>(nama.length()); i++) {
        unsigned char karakter =
            static_cast<unsigned char>(nama[i]);

        if (nama[i] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[i] = static_cast<char>(toupper(karakter));
            awal_kata = false;
        } else {
            nama[i] = static_cast<char>(tolower(karakter));
        }
    }

    return nama;
}

double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. "
             << label << ": ";
        cin >> nilai;
    }

    return nilai;
}

void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {

    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {

    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }

    return "E";
}

void cetakBaris(string nama, double nilai_akhir,
                string huruf, bool lulus) {

    cout << "  " << left << setw(20) << nama
         << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf;

    if (lulus) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

void perbaruiPenghitung(char awal, int& a, int& b,
                        int& c, int& d, int& e) {

    switch (awal) {
        case 'A': a++; break;
        case 'B': b++; break;
        case 'C': c++; break;
        case 'D': d++; break;
        default: e++;
    }
}

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    int jumlah[] = {a, b, c, d, e};

    for (int i = 0; i < 5; i++) {
        cout << static_cast<char>('A' + i) << " | ";

        for (int j = 0; j < jumlah[i]; j++) {
            cout << "#";
        }

        cout << " " << jumlah[i] << "\n";
    }
}

// ==========================================
// FUNGSI BARU SI NILAI v1.0
// ==========================================

Mahasiswa bacaMahasiswa() {
    Mahasiswa m;

    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;

    bacaData(
        m.nama, m.npm,
        kehadiran, mingguan, uts, uas
    );

    m.nilai_akhir = hitungNilaiAkhir(
        kehadiran, mingguan, uts, uas
    );

    m.huruf = hurufMutu(m.nilai_akhir);

    return m;
}

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }

    return total / jumlah;
}

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60) {
            lulus++;
        }
    }

    return lulus;
}

int indeksTertinggi(const Mahasiswa daftar[],
                    int mulai, int jumlah) {

    int tertinggi = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >
            daftar[tertinggi].nilai_akhir) {

            tertinggi = i;
        }
    }

    return tertinggi;
}

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int posisi = indeksTertinggi(daftar, i, jumlah);

        if (posisi != i) {
            tukarMahasiswa(daftar[i], daftar[posisi]);
        }
    }
}

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1 << ". "
             << daftar[i].npm << "                         "
             << left << setw(20) << daftar[i].nama
             << right << setw(7) << daftar[i].nilai_akhir
             << "                          "
             << daftar[i].huruf << "\n";
    }
}

void hitungSebaran(const Mahasiswa daftar[], int jumlah,
                   int& a, int& b, int& c, int& d, int& e) {

    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(
            daftar[i].huruf[0],
            a, b, c, d, e
        );
    }
}