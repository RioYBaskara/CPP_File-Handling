# Sistem Manajemen Data Mahasiswa (C++)

Program berbasis *console* (CLI) yang dikembangkan menggunakan C++ untuk mengelola data mahasiswa. Program ini mengimplementasikan konsep operasi File I/O (Create, Read, Update/Overwrite), *Linear Searching*, dan *Merge Sort* algorithm dengan visualisasi tahapan pengurutan.

## Fitur Utama

1. **File Dinamis:** Pengguna dapat menentukan nama file penyimpanan `.txt` di awal program.
2. **Input Data (Reset File):** Memasukkan data mahasiswa baru secara dinamis (NIM, Nama, IPK). Operasi ini akan menimpa (*overwrite*) data lama pada file.
3. **Tampil Data:** Membaca dan menampilkan seluruh data yang tersimpan di dalam file secara rapi.
4. **Searching Data (Linear Search):** Mencari data spesifik berdasarkan *field* pilihan pengguna (NIM, Nama, atau IPK). Mendukung pencarian *substring* untuk nama dan akan menampilkan semua data yang cocok (*multiple matches*).
5. **Sorting Data (Merge Sort):** Mengurutkan data secara *Ascending* berdasarkan *field* yang dipilih (NIM, Nama, atau IPK). Fitur ini dilengkapi dengan **Visualisasi Tahapan** proses *Divide and Conquer* saat data digabungkan (*merge*).

## Struktur Data

Program ini menggunakan `struct` untuk menyimpan entitas mahasiswa dengan 3 tipe data yang berbeda:
```cpp
struct Mahasiswa {
    int nim;          // Tipe data integer untuk Nomor Induk Mahasiswa
    char nama[100];   // Array of char untuk Nama (menghindari error I/O C-style)
    float ipk;        // Tipe data float untuk Indeks Prestasi Kumulatif
};
```
## Detail Teknis

* **Bahasa:** C++
* **I/O Console:** Menggunakan `<iostream>` (`cin`, `cout`).
* **I/O File:** Secara spesifik menggunakan library standar C `<stdio.h>` (`fopen`, `fprintf`, `fscanf`) untuk memastikan performa pembacaan dan penulisan teks yang lebih terstruktur antar baris.
* **Manipulasi String:** Menggunakan `<string.h>` (`strcmp`, `strstr`) untuk keperluan *sorting* dan *searching* tipe data *char array*.

## Cara Menjalankan Program

1. *Clone* repositori ini ke dalam direktori lokal komputermu.
2. *Compile* file *source code* menggunakan *compiler* C++ (misalnya GCC/G++):
```bash
g++ main.cpp -o program_mahasiswa
```

3. Jalankan file *executable* yang telah di-*compile*


4. Saat program berjalan, masukkan nama file dengan ekstensi `.txt` (contoh: `data_kelas.txt`) tanpa spasi.
