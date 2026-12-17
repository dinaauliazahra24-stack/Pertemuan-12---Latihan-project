#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAKS = 50;

// ---------- FUNGSI ----------
double hitungRata(double nilai[], int n) {
    double total = 0;
    for (int i = 0; i < n; i++) {          // perulangan
        total += nilai[i];
    }
    return total / n;
}

int cariIndeksTertinggi(double nilai[], int n) {
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (nilai[i] > nilai[idx]) idx = i;
    }
    return idx;
}

int cariIndeksTerendah(double nilai[], int n) {
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (nilai[i] < nilai[idx]) idx = i;
    }
    return idx;
}

char tentukanGrade(double nilai) {          // percabangan if - else if - else
    if (nilai >= 85)      return 'A';
    else if (nilai >= 70) return 'B';
    else if (nilai >= 55) return 'C';
    else if (nilai >= 40) return 'D';
    else                  return 'E';
}

string tentukanKeterangan(char grade) {     // percabangan switch
    switch (grade) {
        case 'A': return "Sangat Baik";
        case 'B': return "Baik";
        case 'C': return "Cukup";
        case 'D': return "Kurang";
        default:  return "Tidak Lulus";
    }
}

void urutkanMenurun(string nama[], double nilai[], int n) {   // bubble sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (nilai[j] < nilai[j + 1]) {
                double tmpN = nilai[j];  nilai[j] = nilai[j + 1];  nilai[j + 1] = tmpN;
                string tmpS = nama[j];   nama[j]  = nama[j + 1];   nama[j + 1]  = tmpS;
            }
        }
    }
}

void tampilkanTabel(string nama[], double nilai[], int n) {
    cout << left << setw(5) << "No" << setw(20) << "Nama"
         << setw(10) << "Nilai" << setw(8) << "Grade" << "Keterangan" << endl;
    cout << string(55, '-') << endl;
    for (int i = 0; i < n; i++) {
        char g = tentukanGrade(nilai[i]);
        cout << left << setw(5) << i + 1 << setw(20) << nama[i]
             << setw(10) << fixed << setprecision(1) << nilai[i]
             << setw(8) << g << tentukanKeterangan(g) << endl;
    }
    cout << string(55, '-') << endl;
}

int main() {
    string nama[MAKS];                      // array
    double nilai[MAKS];
    int n;

    cout << "=== PROGRAM PENGOLAHAN NILAI MAHASISWA ===" << endl;

    // validasi jumlah data (perulangan do-while + percabangan)
    do {
        cout << "Jumlah mahasiswa (1-" << MAKS << "): ";
        cin >> n;
        if (n < 1 || n > MAKS) cout << "Jumlah tidak valid, ulangi!" << endl;
    } while (n < 1 || n > MAKS);

    // input data
    for (int i = 0; i < n; i++) {
        cout << "\nMahasiswa ke-" << i + 1 << endl;
        cout << "  Nama  : ";
        cin >> nama[i];
        do {
            cout << "  Nilai : ";
            cin >> nilai[i];
            if (nilai[i] < 0 || nilai[i] > 100) cout << "  Nilai harus 0-100!" << endl;
        } while (nilai[i] < 0 || nilai[i] > 100);
    }

    cout << "\n=== DAFTAR NILAI ===" << endl;
    tampilkanTabel(nama, nilai, n);

    int iMax = cariIndeksTertinggi(nilai, n);
    int iMin = cariIndeksTerendah(nilai, n);
    double rata = hitungRata(nilai, n);

    int lulus = 0;
    for (int i = 0; i < n; i++) {
        if (nilai[i] >= 55) lulus++;
    }

    cout << "\n=== STATISTIK ===" << endl;
    cout << fixed << setprecision(2);
    cout << "Rata-rata       : " << rata << endl;
    cout << "Nilai tertinggi : " << nilai[iMax] << " (" << nama[iMax] << ")" << endl;
    cout << "Nilai terendah  : " << nilai[iMin] << " (" << nama[iMin] << ")" << endl;
    cout << "Jumlah lulus    : " << lulus << " dari " << n << endl;

    urutkanMenurun(nama, nilai, n);
    cout << "\n=== PERINGKAT (NILAI TERTINGGI KE TERENDAH) ===" << endl;
    tampilkanTabel(nama, nilai, n);

    return 0;
}
