
// SiNilai v0.8: semua mahasiswa disimpan dalam larik, lalu diolah lewat fungsi berparameter larik.
// Semua fungsi v0.7 dipakai apa adanya (bacaJumlah hanya ditambah batas atas MAKS).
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

// Fungsi-fungsi v0.7
int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

// Fungsi baru v0.8 yang menerima larik
double rerataKelas(const double nilai_akhir[], int jumlah);
int hitungLulus(const double nilai_akhir[], int jumlah);
int indeksTertinggi(const double nilai_akhir[], int mulai, int jumlah);
void tukarAngka(double& a, double& b);
void tukarTeks(string& a, string& b);
void urutkanMenurun(string nama[], string npm[], double nilai_akhir[], string huruf[], int jumlah);
void cetakPeringkat(const string nama[], const string npm[], const double nilai_akhir[], const string huruf[], int jumlah);
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e);

int main() {
    cout << "=== SiNilai v0.8 ===\n";
    int jumlah_mahasiswa = bacaJumlah();
    cout << fixed << setprecision(2);

    // Empat larik sejajar: indeks yang sama menyimpan data mahasiswa yang sama.
    string nama[MAKS];
    string npm[MAKS];
    double nilai_akhir[MAKS] = {};
    string huruf[MAKS];

    // Membaca data setiap mahasiswa dan menyimpan hasilnya ke larik.
    for (int i = 0; i < jumlah_mahasiswa; i++) {
        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i + 1 << " dari " << jumlah_mahasiswa << " ---\n";
        bacaData(nama[i], npm[i], kehadiran, mingguan, uts, uas);

        nilai_akhir[i] = hitungNilaiAkhir(kehadiran, mingguan, uts, uas);
        huruf[i] = hurufMutu(nilai_akhir[i]);

        cetakBaris(nama[i], nilai_akhir[i], huruf[i], nilai_akhir[i] >= 60);
    }

    // Urutkan data mahasiswa berdasarkan nilai akhir tertinggi.
    urutkanMenurun(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);
    cetakPeringkat(nama, npm, nilai_akhir, huruf, jumlah_mahasiswa);

    // Menghitung jumlah mahasiswa yang lulus.
    int jumlah_lulus = hitungLulus(nilai_akhir, jumlah_mahasiswa);

    // Penghitung sebaran huruf mutu.
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    hitungSebaran(huruf, jumlah_mahasiswa, jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    // Menampilkan laporan akhir kelas.
    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << rerataKelas(nilai_akhir, jumlah_mahasiswa) << "\n";
    cout << "Tertinggi        : " << nama[0] << " (" << nilai_akhir[0] << ")\n";

    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    return 0;
}

// ---------- Fungsi v0.7 ----------

// Meminta jumlah mahasiswa 1 sampai MAKS sampai input sah.
int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (1 sampai " << MAKS << "): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1 || jumlah > MAKS) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat 1 sampai " << MAKS << ". Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');
    return jumlah;
}

// Membaca nama dan memastikan nama tidak kosong atau mengandung angka.
string bacaNama() {
    string nama;
    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;

        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(nama[k])) {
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

    // Mengubah huruf awal setiap kata menjadi kapital.
    int panjang = nama.length();
    bool awal_kata = true;

    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = toupper(nama[k]);
            awal_kata = false;
        } else {
            nama[k] = tolower(nama[k]);
        }
    }

    return nama;
}

// Membaca nilai komponen antara 0 sampai 100.
double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. " << label << ": ";
        cin >> nilai;
    }

    return nilai;
}

// Membaca data mahasiswa.
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    cin.ignore(1000, '\n');
}

// Menghitung nilai akhir berdasarkan bobot setiap komponen.
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

// Menentukan huruf mutu berdasarkan nilai akhir.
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

// Menampilkan kartu nilai mahasiswa.
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus) {
    cout << "  " << left << setw(20) << nama
         << right << setw(7) << nilai_akhir
         << "  " << left << setw(3) << huruf;

    if (lulus) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

// Menambah penghitung sesuai huruf mutu.
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    switch (awal) {
        case 'A':
            a++;
            break;
        case 'B':
            b++;
            break;
        case 'C':
            c++;
            break;
        case 'D':
            d++;
            break;
        default:
            e++;
    }
}

// Menampilkan sebaran huruf mutu.
void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }

        cout << huruf << " | ";

        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }
}

// ---------- Fungsi baru v0.8 ----------

// TODO 1: menghitung rata-rata seluruh nilai akhir mahasiswa.
double rerataKelas(const double nilai_akhir[], int jumlah) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += nilai_akhir[i];
    }

    return total / jumlah;
}

// TODO 2: menghitung jumlah mahasiswa yang lulus.
int hitungLulus(const double nilai_akhir[], int jumlah) {
    int jumlah_lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (nilai_akhir[i] >= 60) {
            jumlah_lulus++;
        }
    }

    return jumlah_lulus;
}

// TODO 3: mencari indeks nilai tertinggi dari indeks mulai sampai akhir.
int indeksTertinggi(const double nilai_akhir[], int mulai, int jumlah) {
    int indeks_tertinggi = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        // Operator > menjaga mahasiswa pertama tetap dipilih jika nilainya sama.
        if (nilai_akhir[i] > nilai_akhir[indeks_tertinggi]) {
            indeks_tertinggi = i;
        }
    }

    return indeks_tertinggi;
}

// Menukar dua nilai angka.
void tukarAngka(double& a, double& b) {
    double sementara = a;
    a = b;
    b = sementara;
}

// Menukar dua data teks.
void tukarTeks(string& a, string& b) {
    string sementara = a;
    a = b;
    b = sementara;
}

// TODO 4: mengurutkan mahasiswa dari nilai tertinggi menggunakan selection sort.
void urutkanMenurun(string nama[], string npm[], double nilai_akhir[], string huruf[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int indeks = indeksTertinggi(nilai_akhir, i, jumlah);

        if (indeks != i) {
            // Keempat larik harus ditukar bersama agar data tetap sesuai.
            tukarAngka(nilai_akhir[i], nilai_akhir[indeks]);
            tukarTeks(nama[i], nama[indeks]);
            tukarTeks(npm[i], npm[indeks]);
            tukarTeks(huruf[i], huruf[indeks]);
        }
    }
}

// TODO 5: menampilkan daftar peringkat kelas.
void cetakPeringkat(const string nama[], const string npm[], const double nilai_akhir[], const string huruf[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {
        // right ditulis lagi karena cetakBaris sebelumnya menggunakan left.
        cout << right << setw(2) << i + 1 << ". "
             << npm[i] << "                         "
             << left << setw(20) << nama[i]
             << right << setw(7) << nilai_akhir[i]
             << "                          "
             << huruf[i] << "\n";
    }
}

// TODO 6: menghitung sebaran huruf mutu dari larik huruf.
void hitungSebaran(const string huruf[], int jumlah, int& a, int& b, int& c, int& d, int& e) {
    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(huruf[i][0], a, b, c, d, e);
    }
}
