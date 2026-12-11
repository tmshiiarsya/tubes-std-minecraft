# Tugas Besar Mata Kuliah Struktur Data

**Simulasi Sistem Penyimpanan Peti dan Peleburan - Minecraft**

Aplikasi *console* berbasis C++ ini mereplikasi mekanik **Chest Storage** dan **Furnace Smelting** dari game Minecraft menggunakan kombinasi struktur data nonlinier (**Multi Linked List**) dan linier (**Queue FIFO**) tanpa *library* struktur data siap pakai (STL container).

## Anggota Kelompok 6 (DS-49-02)
**Dosen Pengampu:** Nando Alhasanain, S.Kom., M.Eng.

| No | Nama | NIM | Peran & Tanggung Jawab |
| :--- | :--- | :--- | :--- |
| 1 | Tamashii Arsya Puteri Ramadhani | 103052500051 | Ketua - ADT Multi Linked List (`chest.h`, `chest.cpp`) & `autoStackItem` |
| 2 | Kesya Verlita Melati | 103052500060 | Anggota 1 - ADT Queue (`furnace.h`, `furnace.cpp`) & `calculateFuelAndTime` |
| 3 | Jafar Shiddiq | 103052500002 | Anggota 2 - Integrasi ADT & Menu (`main.cpp`), `README.md`, & Laporan Final |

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
6. **Proses Peleburan Terdepan (`processSmelting`)** $\rightarrow$ Melakukan `dequeue`, mengonversi item mentah menjadi item matang (misalnya *Raw Iron* $\rightarrow$ *Iron Ingot*, *Raw Beef* $\rightarrow$ *Steak*), dan mengembalikannya ke peti asal melalui `autoStackItem`.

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
