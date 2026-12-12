#include <iostream>
#include <string>
#include <limits>
#include "chest.h"
#include "furnace.h"

using namespace std;

string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + ('a' - 'A');
        }
    }
    return s;
}

string getSmeltedResult(string namaItemMentah) {
    string key = toLowerStr(namaItemMentah);

    if (key == "raw iron") return "Iron Ingot";
    if (key == "raw gold") return "Gold Ingot";
    if (key == "raw copper") return "Copper Ingot";
    if (key == "raw beef") return "Steak";
    if (key == "raw porkchop") return "Cooked Porkchop";
    if (key == "raw chicken") return "Cooked Chicken";
    if (key == "raw mutton") return "Cooked Mutton";
    if (key == "sand") return "Glass";
    if (key == "cobblestone") return "Stone";
    if (key == "clay") return "Brick";
    if (key == "oak log") return "Charcoal";

    return "Smelted " + namaItemMentah;
}

void printSingleChest(adrChest P) {
    if (P == nullptr) return;

    int terpakai = countUsedSlots(P);
    cout << "\n---------------------------------------------------" << endl;
    cout << "Chest [" << P->info.idChest << "] : " << P->info.namaChest
         << " (Slot: " << terpakai << "/" << P->info.kapasitasSlot << ")" << endl;
    cout << "---------------------------------------------------" << endl;

    adrItem Q = P->firstItem;
    if (Q == nullptr) {
        cout << "  (Kosong)" << endl;
    } else {
        int nomor = 1;
        while (Q != nullptr) {
            cout << "  " << nomor << ". " << Q->info.namaItem
                 << " [" << Q->info.jumlahStack << "/64]"
                 << (Q->info.isSmeltable ? " (Bisa Dilebur)" : "") << endl;
            Q = Q->next;
            nomor++;
        }
    }
}

// SUBPROGRAM INTEGRASI 1: MLL -> QUEUE
void transferToFurnace(ListChest &L, QueueFurnace &Q, string idChest, string namaItem) {
    adrChest P = findChest(L, idChest);
    if (P == nullptr) {
        cout << "[GAGAL] Chest dengan ID '" << idChest << "' tidak ditemukan!" << endl;
        return;
    }

    // 2. Cari item di dalam Chest tersebut
    adrItem item = findItemInChest(P, namaItem);
    if (item == nullptr) {
        cout << "[GAGAL] Item '" << namaItem << "' tidak ditemukan di " << P->info.namaChest << "!" << endl;
        return;
    }

    // 3. Validasi apakah item bisa dilebur (isSmeltable == true)
    if (!item->info.isSmeltable) {
        cout << "[GAGAL] Item '" << item->info.namaItem << "' tidak dapat dilebur di Furnace!" << endl;
        return;
    }

    // 4. Salin data ke SmeltTask sebelum node dihapus dari MLL
    SmeltTask task;
    task.namaItemMentah = item->info.namaItem;
    task.jumlah = item->info.jumlahStack;
    task.asalChestID = P->info.idChest;

    // 5. Hapus slot item dari Chest (MLL) dan masukkan ke antrean Furnace (Queue)
    deleteItem(P, namaItem);
    enqueue(Q, allocateQueue(task));

    cout << "[SUKSES] " << task.jumlah << "x " << task.namaItemMentah
         << " dari " << P->info.namaChest << " [" << task.asalChestID << "]"
         << " berhasil dimasukkan ke antrean Furnace." << endl;
}

// SUBPROGRAM INTEGRASI 2: QUEUE -> MLL
void processSmelting(ListChest &L, QueueFurnace &Q) {
    // 1. Cek apakah antrean kosong
    if (isEmptyQueue(Q)) {
        cout << "[INFO] Antrean Furnace kosong! Tidak ada item yang dapat dilebur." << endl;
        return;
    }

    // 2. Keluarkan elemen terdepan (FIFO) dari Queue
    SmeltTask task;
    dequeue(Q, task);

    // 3. Konversi nama item mentah menjadi hasil matang
    string hasilMatang = getSmeltedResult(task.namaItemMentah);
    int waktu = task.jumlah * 10;
    int coal = (task.jumlah + 7) / 8;

    cout << "\n===== PROSES PELEBURAN SELESAI =====" << endl;
    cout << "Bahan Mentah : " << task.jumlah << "x " << task.namaItemMentah << endl;
    cout << "Hasil Matang : " << task.jumlah << "x " << hasilMatang << endl;
    cout << "Durasi       : " << waktu << " detik | Coal terpakai: " << coal << endl;
    cout << "Kembali ke   : Chest [" << task.asalChestID << "]" << endl;
    cout << "====================================" << endl;

    // 4. Kembalikan item matang ke Chest asal menggunakan autoStackItem (isSmeltable = false)
    autoStackItem(L, task.asalChestID, hasilMatang, task.jumlah, false);
}

// SUBPROGRAM PENCARIAN (SEARCH CHEST & ITEM)
void menuSearch(ListChest L) {
    if (L.first == nullptr) {
        cout << "[INFO] Belum ada Chest yang tersedia untuk dicari." << endl;
        return;
    }

    int subPilihan;
    cout << "\n--- Pencarian (Search) ---" << endl;
    cout << "1. Cari Chest berdasarkan ID" << endl;
    cout << "2. Cari Item di Chest tertentu" << endl;
    cout << "3. Cari Item di seluruh Chest" << endl;
    cout << "Pilih metode pencarian (1-3): ";

    if (!(cin >> subPilihan)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[GAGAL] Pilihan harus berupa angka 1 - 3!" << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (subPilihan == 1) {
        string idChest;
        cout << "Masukkan ID Chest yang dicari : ";
        getline(cin, idChest);

        adrChest P = findChest(L, idChest);
        if (P == nullptr) {
            cout << "[INFO] Chest dengan ID '" << idChest << "' tidak ditemukan." << endl;
        } else {
            cout << "[DITEMUKAN] Detail Chest:" << endl;
            printSingleChest(P);
        }
    } else if (subPilihan == 2) {
        string idChest, namaItem;
        cout << "Masukkan ID Chest             : ";
        getline(cin, idChest);

        adrChest P = findChest(L, idChest);
        if (P == nullptr) {
            cout << "[GAGAL] Chest dengan ID '" << idChest << "' tidak ditemukan!" << endl;
            return;
        }

        cout << "Masukkan Nama Item (persis)   : ";
        getline(cin, namaItem);

        adrItem item = findItemInChest(P, namaItem);
        if (item == nullptr) {
            cout << "[INFO] Item '" << namaItem << "' tidak ditemukan di " << P->info.namaChest << "." << endl;
        } else {
            int totalJumlah = 0;
            int jumlahSlot = 0;
            adrItem Q = P->firstItem;
            while (Q != nullptr) {
                if (Q->info.namaItem == namaItem) {
                    totalJumlah += Q->info.jumlahStack;
                    jumlahSlot++;
                }
                Q = Q->next;
            }

            cout << "\n[DITEMUKAN] Item berada di " << P->info.namaChest << " [" << P->info.idChest << "]" << endl;
            cout << "Nama Item    : " << item->info.namaItem << endl;
            cout << "Total Jumlah : " << totalJumlah << " (" << jumlahSlot << " slot)" << endl;
            cout << "Bisa Dilebur : " << (item->info.isSmeltable ? "Ya" : "Tidak") << endl;
        }
    } else if (subPilihan == 3) {
        string namaItem;
        cout << "Masukkan Nama Item (persis)   : ";
        getline(cin, namaItem);

        adrChest P = L.first;
        bool ketemu = false;

        cout << "\n=== HASIL PENCARIAN ITEM '" << namaItem << "' ===" << endl;
        while (P != nullptr) {
            adrItem item = findItemInChest(P, namaItem);
            if (item != nullptr) {
                ketemu = true;
                int totalDiChest = 0;
                int slotDiChest = 0;
                adrItem Q = P->firstItem;
                while (Q != nullptr) {
                    if (Q->info.namaItem == namaItem) {
                        totalDiChest += Q->info.jumlahStack;
                        slotDiChest++;
                    }
                    Q = Q->next;
                }
                cout << "- Chest [" << P->info.idChest << "] " << P->info.namaChest
                     << " -> " << totalDiChest << "x (" << slotDiChest << " slot)"
                     << (item->info.isSmeltable ? " [Bisa Dilebur]" : "") << endl;
            }
            P = P->next;
        }

        if (!ketemu) {
            cout << "[INFO] Item '" << namaItem << "' tidak ditemukan di Chest mana pun." << endl;
        }
    } else {
        cout << "[PERINGATAN] Pilihan pencarian tidak tersedia (pilih 1 - 3)." << endl;
    }
}

// INISIALISASI DATA DUMMY AWAL
void initDummyData(ListChest &L, QueueFurnace &Q) {
    cout << "=== MEMUAT DATA DUMMY AWAL ===" << endl;

    // Buat 2 Chest awal
    Chest c1 = {"C01", "Peti Tambang", 10};
    Chest c2 = {"C02", "Peti Makanan", 10};
    insertLastChest(L, allocateChest(c1));
    insertLastChest(L, allocateChest(c2));

    // Isi item ke C01 (Peti Tambang)
    autoStackItem(L, "C01", "Raw Iron", 40, true);
    autoStackItem(L, "C01", "Raw Gold", 16, true);
    autoStackItem(L, "C01", "Cobblestone", 64, true);
    autoStackItem(L, "C01", "Diamond", 12, false);

    // Isi item ke C02 (Peti Makanan)
    autoStackItem(L, "C02", "Raw Beef", 16, true);
    autoStackItem(L, "C02", "Raw Chicken", 8, true);
    autoStackItem(L, "C02", "Apple", 10, false);

    // Tambahkan 1 antrean awal di Furnace
    SmeltTask initTask = {"Raw Copper", 12, "C01"};
    enqueue(Q, allocateQueue(initTask));

    cout << "[INIT] 1 antrean awal (12x Raw Copper dari C01) ditambahkan ke Furnace." << endl;
    cout << "==============================\n" << endl;
}

// TAMPILAN MENU
void tampilkanMenu() {
    cout << "\n===================================================" << endl;
    cout << "   MINECRAFT CHEST STORAGE & FURNACE SIMULATOR     " << endl;
    cout << "===================================================" << endl;
    cout << "1. Tambah Chest Baru" << endl;
    cout << "2. Simpan Item ke Chest (Auto-Stacking)" << endl;
    cout << "3. Tampilkan Semua Isi Chest" << endl;
    cout << "4. Masukkan Item ke Antrean Furnace (Chest -> Furnace)" << endl;
    cout << "5. Lihat Antrean Furnace & Estimasi Bahan Bakar" << endl;
    cout << "6. Proses Peleburan Terdepan (Furnace -> Chest)" << endl;
    cout << "7. Cari Chest / Item (Search)" << endl;
    cout << "8. Hapus Item dari Chest (Delete Item)" << endl;
    cout << "9. Hapus Chest (Delete Chest)" << endl;
    cout << "0. Keluar" << endl;
    cout << "---------------------------------------------------" << endl;
    cout << "Pilihan Anda: ";
}

int main() {
    ListChest listChest;
    QueueFurnace queueFurnace;

    createListChest(listChest);
    createQueue(queueFurnace);

    // Muat data dummy awal
    initDummyData(listChest, queueFurnace);

    int pilihan = -1;

    do {
        tampilkanMenu();

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[PERINGATAN] Input tidak valid! Masukkan angka 0 - 9." << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: {
                Chest dataBaru;
                cout << "\n--- Tambah Chest Baru ---" << endl;
                cout << "Masukkan ID Chest (contoh: C03) : ";
                getline(cin, dataBaru.idChest);

                if (findChest(listChest, dataBaru.idChest) != nullptr) {
                    cout << "[GAGAL] Chest dengan ID '" << dataBaru.idChest << "' sudah ada!" << endl;
                    break;
                }

                cout << "Masukkan Nama Chest             : ";
                getline(cin, dataBaru.namaChest);
                cout << "Kapasitas Slot (default 10)     : ";
                if (!(cin >> dataBaru.kapasitasSlot) || dataBaru.kapasitasSlot <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    dataBaru.kapasitasSlot = 10;
                    cout << "[INFO] Kapasitas diatur ke default (10 slot)." << endl;
                } else {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                insertLastChest(listChest, allocateChest(dataBaru));
                cout << "[SUKSES] Chest '" << dataBaru.namaChest << "' [" << dataBaru.idChest << "] berhasil dibuat." << endl;
                break;
            }

            case 2: {
                string idChest, namaItem;
                int jumlah, smeltableInput;

                cout << "\n--- Simpan Item ke Chest (Auto-Stacking) ---" << endl;
                cout << "Masukkan ID Chest tujuan        : ";
                getline(cin, idChest);
                cout << "Masukkan Nama Item              : ";
                getline(cin, namaItem);
                cout << "Masukkan Jumlah Item            : ";
                if (!(cin >> jumlah)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[GAGAL] Jumlah harus berupa angka!" << endl;
                    break;
                }
                cout << "Bisa dilebur di Furnace? (1=Ya, 0=Tidak): ";
                if (!(cin >> smeltableInput)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "[GAGAL] Pilihan harus 1 atau 0!" << endl;
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                bool isSmeltable = (smeltableInput == 1);
                autoStackItem(listChest, idChest, namaItem, jumlah, isSmeltable);
                break;
            }

            case 3: {
                cout << "\n=== DAFTAR SELURUH CHEST ===" << endl;
                printAllChest(listChest);
                break;
            }

            case 4: {
                string idChest, namaItem;
                cout << "\n--- Masukkan Item ke Antrean Furnace ---" << endl;
                printAllChest(listChest);
                if (listChest.first == nullptr) break;

                cout << "\nMasukkan ID Chest asal          : ";
                getline(cin, idChest);
                cout << "Masukkan Nama Item (persis)     : ";
                getline(cin, namaItem);

                transferToFurnace(listChest, queueFurnace, idChest, namaItem);
                break;
            }

            case 5: {
                printQueue(queueFurnace);
                calculateFuelAndTime(queueFurnace);
                break;
            }

            case 6: {
                processSmelting(listChest, queueFurnace);
                break;
            }

            case 7: {
                menuSearch(listChest);
                break;
            }

            case 8: {
                string idChest, namaItem;
                cout << "\n--- Hapus Item dari Chest ---" << endl;
                printAllChest(listChest);
                if (listChest.first == nullptr) break;

                cout << "\nMasukkan ID Chest               : ";
                getline(cin, idChest);

                adrChest P = findChest(listChest, idChest);
                if (P == nullptr) {
                    cout << "[GAGAL] Chest dengan ID '" << idChest << "' tidak ditemukan!" << endl;
                    break;
                }

                cout << "Masukkan Nama Item yang dihapus : ";
                getline(cin, namaItem);

                if (findItemInChest(P, namaItem) == nullptr) {
                    cout << "[GAGAL] Item '" << namaItem << "' tidak ditemukan di " << P->info.namaChest << "!" << endl;
                    break;
                }

                deleteItem(P, namaItem);
                cout << "[SUKSES] Satu slot item '" << namaItem << "' berhasil dihapus dari " << P->info.namaChest << "." << endl;
                break;
            }

            case 9: {
                string idChest;
                cout << "\n--- Hapus Chest ---" << endl;
                printAllChest(listChest);
                if (listChest.first == nullptr) break;

                cout << "\nMasukkan ID Chest yang dihapus  : ";
                getline(cin, idChest);

                deleteChest(listChest, idChest);
                break;
            }

            case 0: {
                cout << "\nTerima kasih telah menggunakan Minecraft Chest & Furnace Simulator!" << endl;
                break;
            }

            default: {
                cout << "[PERINGATAN] Pilihan tidak tersedia. Pilih angka 0 - 9." << endl;
                break;
            }
        }
    } while (pilihan != 0);

    return 0;
}
