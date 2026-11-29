
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Konstanta bobot nilai setiap komponen.
// Konstanta global aman digunakan karena nilainya tidak berubah.
const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Prototipe fungsi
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

int main() {
    cout << "=== SiNilai v0.7 ===\n";

    // Membaca jumlah mahasiswa yang akan diproses.
    int jumlah_mahasiswa = bacaJumlah();

    // Mengatur tampilan nilai menjadi dua angka di belakang koma.
    cout << fixed << setprecision(2);

    // Variabel untuk laporan kelas.
    double total_nilai = 0;
    int jumlah_lulus = 0;

    // Penghitung jumlah mahasiswa berdasarkan huruf mutu.
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    // Menyimpan nilai tertinggi dan nama mahasiswa.
    double nilai_tertinggi = -1;
    string nama_tertinggi;

    // Memproses data setiap mahasiswa.
    for (int i = 1; i <= jumlah_mahasiswa; i++) {
        string nama;
        string npm;
        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i
             << " dari " << jumlah_mahasiswa << " ---\n";

        // Membaca seluruh data mahasiswa.
        bacaData(nama, npm, kehadiran, mingguan, uts, uas);

        // Menghitung nilai akhir dan menentukan huruf mutu.
        double nilai_akhir =
            hitungNilaiAkhir(kehadiran, mingguan, uts, uas);

        string huruf = hurufMutu(nilai_akhir);

        // Mahasiswa dinyatakan lulus jika nilai akhir minimal 60.
        bool lulus = nilai_akhir >= 60;

        // Menampilkan hasil nilai mahasiswa.
        cetakBaris(nama, nilai_akhir, huruf, lulus);

        // Menambahkan nilai ke total nilai kelas.
        total_nilai += nilai_akhir;

        // Menghitung jumlah mahasiswa yang lulus.
        if (lulus) {
            jumlah_lulus++;
        }

        // Memperbarui jumlah mahasiswa berdasarkan huruf mutu.
        perbaruiPenghitung(huruf[0], jumlah_a, jumlah_b,
                           jumlah_c, jumlah_d, jumlah_e);

        // Memeriksa apakah nilai mahasiswa merupakan nilai tertinggi.
        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    // Menampilkan laporan akhir kelas.
    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << total_nilai / jumlah_mahasiswa << "\n";
    cout << "Tertinggi        : " << nama_tertinggi
         << " (" << nilai_tertinggi << ")\n";

    // Menampilkan sebaran huruf mutu seluruh mahasiswa.
    cetakSebaran(jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e);

    return 0;
}

// Meminta jumlah mahasiswa berupa bilangan bulat minimal 1.
int bacaJumlah() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (paling sedikit 1): ";
    cin >> jumlah;

    // Mengulang input jika jumlah tidak sesuai ketentuan.
    while (cin.fail() || jumlah < 1) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat paling sedikit 1. Coba lagi: ";
        cin >> jumlah;
    }

    // Membersihkan sisa karakter pada baris input.
    cin.ignore(1000, '\n');

    return jumlah;
}

// Membaca nama mahasiswa, memvalidasi, dan merapikan hurufnya.
string bacaNama() {
    string nama;
    bool valid;

    do {
        cout << "Nama: ";
        getline(cin, nama);

        valid = true;

        // Nama tidak boleh kosong atau hanya berisi spasi.
        bool hanya_spasi = true;

        for (char karakter : nama) {
            if (!isspace(static_cast<unsigned char>(karakter))) {
                hanya_spasi = false;
            }

            // Nama tidak boleh mengandung angka.
            if (isdigit(static_cast<unsigned char>(karakter))) {
                valid = false;
            }
        }

        if (hanya_spasi) {
            valid = false;
        }

        if (!valid) {
            cout << "Nama tidak boleh kosong atau mengandung angka. "
                 << "Coba lagi.\n";
        }

    } while (!valid);

    // Mengubah nama menjadi huruf kecil terlebih dahulu.
    for (char& karakter : nama) {
        karakter = static_cast<char>(
            tolower(static_cast<unsigned char>(karakter))
        );
    }

    // Mengubah huruf pertama setiap kata menjadi huruf besar.
    bool awal_kata = true;

    for (char& karakter : nama) {
        if (isspace(static_cast<unsigned char>(karakter))) {
            awal_kata = true;
        } else if (awal_kata) {
            karakter = static_cast<char>(
                toupper(static_cast<unsigned char>(karakter))
            );
            awal_kata = false;
        }
    }

    return nama;
}

// Membaca satu komponen nilai dan memastikan nilainya 0 sampai 100.
double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    // Mengulang input jika bukan angka atau di luar rentang.
    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. "
             << label << ": ";
        cin >> nilai;
    }

    return nilai;
}

// Membaca data mahasiswa melalui parameter referensi.
// Data yang dibaca langsung mengisi variabel milik main().
void bacaData(string& nama, string& npm, double& kehadiran,
              double& mingguan, double& uts, double& uas) {

    // Membaca nama melalui fungsi bacaNama().
    nama = bacaNama();

    // Membaca NPM menggunakan getline().
    cout << "NPM: ";
    getline(cin, npm);

    // Membaca empat komponen nilai menggunakan fungsi bacaKomponen().
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    // Membersihkan sisa karakter agar getline berikutnya bersih.
    cin.ignore(1000, '\n');
}

// Menghitung nilai akhir berdasarkan bobot setiap komponen.
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {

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
    } else if (nilai_akhir >= 50) {
        return "D";
    } else {
        return "E";
    }
}

// Menampilkan nama, nilai akhir, huruf mutu, dan status kelulusan.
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

// Memperbarui penghitung berdasarkan huruf pertama huruf mutu.
void perbaruiPenghitung(char awal, int& a, int& b,
                        int& c, int& d, int& e) {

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
            break;
    }
}

// Menampilkan sebaran huruf mutu dalam bentuk tanda pagar.
void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    // Menyimpan jumlah mahasiswa setiap huruf mutu.
    int jumlah[] = {a, b, c, d, e};

    // Menampilkan huruf A sampai E beserta tanda pagar.
    for (int i = 0; i < 5; i++) {
        char huruf = static_cast<char>('A' + i);

        cout << huruf << ": ";

        // Satu tanda pagar mewakili satu mahasiswa.
        for (int j = 0; j < jumlah[i]; j++) {
            cout << "#";
        }

        cout << "\n";
    }
}
