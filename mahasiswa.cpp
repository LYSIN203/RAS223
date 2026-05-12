/*
 * Program Manajemen Data Mahasiswa
 * Bahasa: C++
 * ======================================
 * Pertanyaan A: Deklarasi Struct & Input Data
 * Pertanyaan B: Pencarian & Statistik
 */

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ============================================================
// PERTANYAAN A – Deklarasi Struct
// ============================================================
struct Mahasiswa {
    string nim;
    string nama;
    int    semester;
    float  ipk;
};

// ============================================================
// Fungsi cetak tabel
// ============================================================
void cetakTabel(Mahasiswa data[], int n) {
    cout << "\n";
    cout << "+----+--------------+-------------------------+----------+------+\n";
    cout << "| No | NIM          | Nama                    | Semester | IPK  |\n";
    cout << "+----+--------------+-------------------------+----------+------+\n";
    for (int i = 0; i < n; i++) {
        cout << "| "  << left << setw(2)  << (i + 1)
             << " | " << left << setw(12) << data[i].nim
             << " | " << left << setw(23) << data[i].nama
             << " | " << right << setw(8) << data[i].semester
             << " | " << fixed << setprecision(2) << setw(4) << data[i].ipk
             << " |\n";
    }
    cout << "+----+--------------+-------------------------+----------+------+\n";
    cout << "\n";
}

// ============================================================
// MAIN
// ============================================================
int main() {
    // Array statis kapasitas maksimal 5
    const int MAKS = 5;
    Mahasiswa data[MAKS];
    int n;

    cout << "==============================================\n";
    cout << "   PROGRAM MANAJEMEN DATA MAHASISWA (C++)    \n";
    cout << "==============================================\n\n";

    // ----------------------------------------------------------
    // PERTANYAAN A – Input Data
    // ----------------------------------------------------------

    // Validasi jumlah mahasiswa
    do {
        cout << "Masukkan jumlah mahasiswa (1-" << MAKS << "): ";
        cin >> n;
        if (n < 1 || n > MAKS)
            cout << "  [!] Input tidak valid. Masukkan angka 1 sampai " << MAKS << ".\n";
    } while (n < 1 || n > MAKS);

    cin.ignore(); // bersihkan buffer setelah cin >>

    // Loop input data tiap mahasiswa
    for (int i = 0; i < n; i++) {
        cout << "\n--- Data Mahasiswa ke-" << (i + 1) << " ---\n";

        cout << "  NIM      : ";
        getline(cin, data[i].nim);

        cout << "  Nama     : ";
        getline(cin, data[i].nama);

        cout << "  Semester : ";
        cin >> data[i].semester;

        cout << "  IPK      : ";
        cin >> data[i].ipk;

        cin.ignore(); // bersihkan buffer sebelum getline berikutnya
    }

    // Tampilkan tabel hasil input
    cout << "\n=== DATA MAHASISWA ===";
    cetakTabel(data, n);

    // ----------------------------------------------------------
    // PERTANYAAN B – Pencarian & Statistik
    // ----------------------------------------------------------

    // B.1 – Cari mahasiswa dengan IPK tertinggi
    cout << "=== MAHASISWA DENGAN IPK TERTINGGI ===\n";
    int idxTertinggi = 0;
    for (int i = 1; i < n; i++) {
        if (data[i].ipk > data[idxTertinggi].ipk)
            idxTertinggi = i;
    }
    cout << "  NIM      : " << data[idxTertinggi].nim      << "\n";
    cout << "  Nama     : " << data[idxTertinggi].nama     << "\n";
    cout << "  Semester : " << data[idxTertinggi].semester  << "\n";
    cout << "  IPK      : " << fixed << setprecision(2)
                             << data[idxTertinggi].ipk      << "\n\n";

    // B.2 – Rata-rata IPK
    cout << "=== RATA-RATA IPK ===\n";
    float total = 0.0;
    for (int i = 0; i < n; i++)
        total += data[i].ipk;
    float rataRata = total / n; // dibagi jumlah aktual, bukan MAKS
    cout << "  Rata-rata IPK: " << fixed << setprecision(2) << rataRata << "\n\n";

    // B.3 – Filter berdasarkan semester
    cout << "=== FILTER BERDASARKAN SEMESTER ===\n";
    int semesterSasaran;
    cout << "  Masukkan nomor semester yang dicari: ";
    cin >> semesterSasaran;

    bool ditemukan = false; // flag penanda
    cout << "\n  Mahasiswa pada Semester " << semesterSasaran << ":\n";
    for (int i = 0; i < n; i++) {
        if (data[i].semester == semesterSasaran) {
            cout << "  -> " << left << setw(12) << data[i].nim
                 << " | " << setw(23) << data[i].nama
                 << " | IPK: " << fixed << setprecision(2) << data[i].ipk << "\n";
            ditemukan = true;
        }
    }

    // Edge case: tidak ada yang cocok
    if (!ditemukan)
        cout << "  Tidak ada mahasiswa pada semester tersebut.\n";

    cout << "\n==============================================\n";
    cout << "   Program selesai. Terima kasih!\n";
    cout << "==============================================\n";

    return 0;
}
