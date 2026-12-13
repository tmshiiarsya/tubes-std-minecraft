# Tugas Besar Mata Kuliah Struktur Data

**Simulasi Sistem Penyimpanan Peti dan Peleburan - Minecraft**

Aplikasi _console_ berbasis C++ ini mereplikasi mekanik **Chest Storage** dan **Furnace Smelting** dari game Minecraft menggunakan kombinasi struktur data nonlinier (**Multi Linked List**) dan linier (**Queue FIFO**) tanpa _library_ struktur data siap pakai (STL container).

## Anggota Kelompok 6 (DS-49-02)

**Dosen Pengampu:** Nando Alhasanain, S.Kom., M.Eng.

| No  | Nama                            | NIM          | Peran & Tanggung Jawab                                                                                                                                      |
| :-- | :------------------------------ | :----------- | :---------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | Tamashii Arsya Puteri Ramadhani | 103052500051 | Ketua — ADT Multi Linked List (`chest.h`, `chest.cpp`), `autoStackItem`, `deleteChest`, Dokumentasi GitHub, & Laporan (Cover, Bab 3, Bab 4.3, Bab 5, Bab 7) |
| 2   | Kesya Verlita Melati            | 103052500060 | Anggota 1 — ADT Queue (`furnace.h`, `furnace.cpp`), `calculateFuelAndTime`, & Laporan (Bab 3, Bab 4.1, Bab 5, Bab 6)                                        |
| 3   | Jafar Shiddiq                   | 103052500002 | Anggota 2 — Integrasi ADT & Menu (`main.cpp`), `README.md`, Pengujian Demo, & Laporan (Bab 3.3c, Bab 4.2, Bab 5)                                            |

---

## Struktur Data yang Digunakan

1. **Multi Linked List (1-to-N, Singly Linked List) $\rightarrow$ `chest.h` & `chest.cpp`**
   - **Parent (`ElmChest`):** Menyimpan daftar peti (`idChest`, `namaChest`, `kapasitasSlot`).
   - **Child (`ElmItem`):** Menyimpan daftar slot item di dalam tiap peti (`namaItem`, `jumlahStack`, `isSmeltable`).
   - Mendukung fitur **Auto-Stacking** dengan batas maksimal **64 item per slot** dan validasi kapasitas slot peti.

2. **Queue (FIFO, Singly Linked List) $\rightarrow$ `furnace.h` & `furnace.cpp`**
   - Menyimpan antrean tugas peleburan (`namaItemMentah`, `jumlah`, `asalChestID`) menggunakan pointer `head` dan `tail`.
   - Menghitung estimasi durasi peleburan (**10 detik/item**) dan kebutuhan bahan bakar (**1 Coal untuk 8 item**).

---

## Fitur Utama Program

1. **Tambah Chest Baru** $\rightarrow$ Menambahkan peti penyimpanan secara dinamis dengan validasi ID unik.
2. **Simpan Item ke Chest (Auto-Stacking)** $\rightarrow$ Menggabungkan item sejenis hingga penuh 64/slot dan otomatis membuat slot baru untuk sisanya.
3. **Tampilkan Semua Isi Chest** $\rightarrow$ Menampilkan seluruh peti, jumlah slot terpakai, dan detail item.
4. **Masukkan Item ke Antrean Furnace (`transferToFurnace`)** $\rightarrow$ Memvalidasi status `isSmeltable`, menghapus item dari MLL, lalu memasukkannya ke Queue Furnace.
5. **Lihat Antrean Furnace & Estimasi Bahan Bakar** $\rightarrow$ Menampilkan daftar antrean FIFO beserta total waktu dan kebutuhan Coal.
6. **Proses Peleburan Terdepan (`processSmelting`)** $\rightarrow$ Melakukan `dequeue`, mengonversi item mentah menjadi item matang (misalnya _Raw Iron_ $\rightarrow$ _Iron Ingot_, _Raw Beef_ $\rightarrow$ _Steak_), dan mengembalikannya ke peti asal melalui `autoStackItem`.
7. **Cari Item di Seluruh Chest** $\rightarrow$ Menelusuri seluruh peti untuk menampilkan lokasi peti, jumlah tumpukan, dan status kelayakan lebur suatu item.
8. **Hapus Item dari Chest** $\rightarrow$ Menghapus slot item tertentu dari dalam peti tujuan.
9. **Hapus Chest** $\rightarrow$ Menghapus node peti beserta seluruh slot item di dalamnya.

---

## Struktur Direktori

```text
tubes-std-minecraft/
├── TubesSTD_06_Minecraft.cbp   # File project Code::Blocks
├── chest.h                     # Deklarasi ADT Multi Linked List (Chest)
├── chest.cpp                   # Implementasi ADT Multi Linked List
├── furnace.h                   # Deklarasi ADT Queue (Furnace)
├── furnace.cpp                 # Implementasi ADT Queue
├── main.cpp                    # Menu interaktif, data dummy, & integrasi ADT
└── README.md                   # Dokumentasi proyek
```

---
## Cara Menjalankan Program

1. **Clone Repository:**
   ```bash
   git clone https://github.com/tmshiiarsya/tubes-std-minecraft.git
   ```

2. **Buka dan Jalankan via Code::Blocks:**
	- Buka aplikasi **Code::Blocks IDE**.
	- Pilih menu **File > Open...**, lalu buka file `TubesSTD_06_Minecraft.cbp` di dalam folder hasil _clone_.
	- Tekan tombol **Build and Run (`F9`)** untuk mengompilasi dan menjalankan program.
	
3. **Atau Jalankan via Terminal (`g++`):**
```bash
cd tubes-std-minecraft
g++ main.cpp chest.cpp furnace.cpp -o minecraft_sim
./minecraft_sim
```
