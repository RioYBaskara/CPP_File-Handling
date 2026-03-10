#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;

struct Mahasiswa {
    int nim;
    char nama[100];
    float ipk;
};

char filename[100];

int hitungData() {
    FILE *file = fopen(filename, "r");
    if (!file) return 0;
    int count = 0;
    Mahasiswa temp;
    while (fscanf(file, "%d\n", &temp.nim) != EOF) {
        fscanf(file, "%[^\n]\n", temp.nama);
        fscanf(file, "%f\n", &temp.ipk);
        count++;
    }
    fclose(file);
    return count;
}

void muatKeArray(Mahasiswa arr[], int n) {
    FILE *file = fopen(filename, "r");
    if (!file) return;
    for (int i = 0; i < n; i++) {
        fscanf(file, "%d\n", &arr[i].nim);
        fscanf(file, "%[^\n]\n", arr[i].nama);
        fscanf(file, "%f\n", &arr[i].ipk);
    }
    fclose(file);
}

void simpanDariArray(Mahasiswa arr[], int n) {
    FILE *file = fopen(filename, "w");
    if (!file) return;
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d\n%s\n%.2f\n", arr[i].nim, arr[i].nama, arr[i].ipk);
    }
    fclose(file);
}

void inputData() {
    int n;
    cout << "\nBerapa banyak data mahasiswa yang ingin diinput? ";
    cin >> n;

    // mode menimpa
    FILE *file = fopen(filename, "w");
    if (!file) {
        cout << "Gagal membuka file!\n";
        return;
    }

    Mahasiswa mhs;
    for (int i = 0; i < n; i++) {
        cout << "\nData ke-" << i + 1 << endl;
        cout << "NIM   : "; cin >> mhs.nim;
        cin.ignore();
        cout << "Nama  : "; cin.getline(mhs.nama, 100);
        cout << "IPK   : "; cin >> mhs.ipk;

        // simpan file per baris
        fprintf(file, "%d\n%s\n%.2f\n", mhs.nim, mhs.nama, mhs.ipk);
    }
    fclose(file);
    cout << "\nData berhasil disimpan ke file!\n";
}

void tampilData() {
    FILE *file = fopen(filename, "r");
    if (!file) {
        cout << "\nFile tidak ditemukan atau masih kosong!\n";
        return;
    }

    Mahasiswa mhs;
    int i = 1;
    cout << "\n=== DATA MAHASISWA ===\n";
    while (fscanf(file, "%d\n", &mhs.nim) != EOF) {
        fscanf(file, "%[^\n]\n", mhs.nama);
        fscanf(file, "%f\n", &mhs.ipk);
        cout << i++ << ". NIM: " << mhs.nim << " | Nama: " << mhs.nama << " | IPK: " << mhs.ipk << endl;
    }
    fclose(file);
    if (i == 1) cout << "Data kosong!\n";
}

void searchData() {
    FILE *file = fopen(filename, "r");
    if (!file) {
        cout << "\nFile tidak ditemukan atau masih kosong!\n";
        return;
    }

    int pilihan;
    cout << "\nCari berdasarkan:\n1. NIM\n2. Nama\n3. IPK\nPilih field (1-3): ";
    cin >> pilihan;

    Mahasiswa mhs;
    bool found = false;

    if (pilihan == 1) {
        int cariNim;
        cout << "Masukkan NIM yang dicari: "; cin >> cariNim;
        cout << "\nHasil Pencarian:\n";
        while (fscanf(file, "%d\n", &mhs.nim) != EOF) {
            fscanf(file, "%[^\n]\n", mhs.nama);
            fscanf(file, "%f\n", &mhs.ipk);
            if (mhs.nim == cariNim) {
                cout << "- NIM: " << mhs.nim << " | Nama: " << mhs.nama << " | IPK: " << mhs.ipk << endl;
                found = true;
            }
        }
    } else if (pilihan == 2) {
        char cariNama[100];
        cin.ignore();
        cout << "Masukkan Nama yang dicari: "; cin.getline(cariNama, 100);
        cout << "\nHasil Pencarian:\n";
        while (fscanf(file, "%d\n", &mhs.nim) != EOF) {
            fscanf(file, "%[^\n]\n", mhs.nama);
            fscanf(file, "%f\n", &mhs.ipk);
            if (strstr(mhs.nama, cariNama) != NULL) { 
                cout << "- NIM: " << mhs.nim << " | Nama: " << mhs.nama << " | IPK: " << mhs.ipk << endl;
                found = true;
            }
        }
    } else if (pilihan == 3) {
        float cariIpk;
        cout << "Masukkan IPK yang dicari: "; cin >> cariIpk;
        cout << "\nHasil Pencarian:\n";
        while (fscanf(file, "%d\n", &mhs.nim) != EOF) {
            fscanf(file, "%[^\n]\n", mhs.nama);
            fscanf(file, "%f\n", &mhs.ipk);
            if (mhs.ipk == cariIpk) {
                cout << "- NIM: " << mhs.nim << " | Nama: " << mhs.nama << " | IPK: " << mhs.ipk << endl;
                found = true;
            }
        }
    } else {
        cout << "Pilihan field tidak valid!\n";
    }

    if (!found) cout << "Data tidak ditemukan!\n";
    fclose(file);
}

// --- MERGGGEEEE ---

void merge(Mahasiswa arr[], int left, int mid, int right, int sortBy) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Mahasiswa* L = new Mahasiswa[n1];
    Mahasiswa* R = new Mahasiswa[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    cout << "\n[Tahap Merge] Index " << left << " sampai " << right << "\n";
    cout << "  Kiri  : ";
    for (int x = 0; x < n1; x++) {
        if (sortBy == 1) cout << "[" << L[x].nim << "] ";
        else if (sortBy == 2) cout << "[" << L[x].nama << "] ";
        else if (sortBy == 3) cout << "[" << L[x].ipk << "] ";
    }
    cout << "\n  Kanan : ";
    for (int x = 0; x < n2; x++) {
        if (sortBy == 1) cout << "[" << R[x].nim << "] ";
        else if (sortBy == 2) cout << "[" << R[x].nama << "] ";
        else if (sortBy == 3) cout << "[" << R[x].ipk << "] ";
    }
    cout << "\n";

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        bool condition = false;
        if (sortBy == 1) condition = L[i].nim <= R[j].nim;
        else if (sortBy == 2) condition = strcmp(L[i].nama, R[j].nama) <= 0;
        else if (sortBy == 3) condition = L[i].ipk <= R[j].ipk;

        if (condition) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }

    cout << "  Hasil : ";
    for(int x = left; x <= right; x++) {
        if(sortBy == 1) cout << "[" << arr[x].nim << "] ";
        else if(sortBy == 2) cout << "[" << arr[x].nama << "] ";
        else if(sortBy == 3) cout << "[" << arr[x].ipk << "] ";
    }
    cout << "\n--------------------------------------------------\n";

    delete[] L;
    delete[] R;
}

void mergeSort(Mahasiswa arr[], int left, int right, int sortBy) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, sortBy);
        mergeSort(arr, mid + 1, right, sortBy);
        merge(arr, left, mid, right, sortBy);
    }
}

void sortData() {
    int n = hitungData();
    if (n == 0) {
        cout << "\nData kosong, tidak ada yang bisa diurutkan!\n";
        return;
    }

    Mahasiswa* arr = new Mahasiswa[n];
    muatKeArray(arr, n);

    int pilihan;
    cout << "\nUrutkan (Ascending) berdasarkan:\n1. NIM\n2. Nama\n3. IPK\nPilih field (1-3): ";
    cin >> pilihan;

    if (pilihan >= 1 && pilihan <= 3) {
        cout << "\nMemulai proses Merge Sort...\n";
        mergeSort(arr, 0, n - 1, pilihan);
        simpanDariArray(arr, n); 
        cout << "\nData berhasil diurutkan dan disimpan ke file!\n";
    } else {
        cout << "Pilihan field tidak valid!\n";
    }

    delete[] arr;
}

int main() {
    int pilihan;

    cout << "=== PERSIAPAN FILE ===\n";
    cout << "Masukkan nama file penyimpanan (contoh: dataku.txt): ";
    cin >> filename;

    do {
        cout << "\n=== MENU DATA MAHASISWA ===\n";
        cout << "File Aktif: " << filename << "\n";
        cout << "1. Input Data (Reset File)\n";
        cout << "2. Tampil Data\n";
        cout << "3. Searching Data\n";
        cout << "4. Sorting Data (Merge Sort)\n";
        cout << "5. Exit\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: inputData(); break;
            case 2: tampilData(); break;
            case 3: searchData(); break;
            case 4: sortData(); break;
            case 5: cout << "Keluar dari program. Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 5);

    return 0;
}
