#include "chest.h"

void createListChest(ListChest &L) {
    L.first = nullptr;
}

adrChest allocateChest(Chest data) {
    adrChest P = new ElmChest;
    P->info = data;
    P->next = nullptr;
    P->firstItem = nullptr;
    return P;
}

adrItem allocateItem(ItemSlot data) {
    adrItem P = new ElmItem;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertLastChest(ListChest &L, adrChest P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrChest Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrChest findChest(ListChest L, string idChest) {
    adrChest P = L.first;
    while (P != nullptr) {
        if (P->info.idChest == idChest) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrItem findItemInChest(adrChest P, string namaItem) {
    if (P == nullptr) return nullptr;
    adrItem Q = P->firstItem;
    while (Q != nullptr) {
        if (Q->info.namaItem == namaItem) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

int countUsedSlots(adrChest P) {
    int count = 0;
    if (P != nullptr) {
        adrItem Q = P->firstItem;
        while (Q != nullptr) {
            count++;
            Q = Q->next;
        }
    }
    return count;
}

void deleteItem(adrChest P, string namaItem) {
    if (P == nullptr || P->firstItem == nullptr) return;

    adrItem curr = P->firstItem;
    adrItem prev = nullptr;

    while (curr != nullptr && curr->info.namaItem != namaItem) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != nullptr) {
        if (prev == nullptr) {
            P->firstItem = curr->next;
        } else {
            prev->next = curr->next;
        }
        delete curr;
    }
}

void printAllChest(ListChest L) {
    if (L.first == nullptr) {
        cout << "[INFO] Belum ada Chest yang dibuat." << endl;
        return;
    }

    adrChest P = L.first;
    while (P != nullptr) {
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
        P = P->next;
    }
}

void deleteChest(ListChest &L, string idChest) {
    adrChest curr = findChest(L, idChest);
    if (curr == nullptr) {
        cout << "[GAGAL] Chest dengan ID '" << idChest << "' tidak ditemukan!" << endl;
        return;
    }

    adrItem itemCurr = curr->firstItem;
    while (itemCurr != nullptr) {
        adrItem temp = itemCurr;
        itemCurr = itemCurr->next;
        delete temp;
    }
    curr->firstItem = nullptr;

    if (curr == L.first) {
        L.first = curr->next;
    } else {
        adrChest prev = L.first;
        while (prev->next != curr) {
            prev = prev->next;
        }
        prev->next = curr->next;
    }

    cout << "[SUKSES] Chest '" << curr->info.namaChest << "' [" << idChest << "] beserta seluruh isinya berhasil dihapus." << endl;
    delete curr;
}

// === SUBPROGRAM TAMBAHAN: AUTO-STACKING (MAKSIMAL 64 PER SLOT) ===
void autoStackItem(ListChest &L, string idChest, string namaItem, int jumlah, bool isSmeltable) {
    adrChest P = findChest(L, idChest);
    if (P == nullptr) {
        cout << "[GAGAL] Chest dengan ID '" << idChest << "' tidak ditemukan!" << endl;
        return;
    }

    if (jumlah <= 0) {
        cout << "[GAGAL] Jumlah item harus lebih dari 0!" << endl;
        return;
    }

    int sisa = jumlah;

    // 1. Cari slot yang sudah ada dengan nama sama dan belum penuh (< 64)
    adrItem Q = P->firstItem;
    while (Q != nullptr && sisa > 0) {
        if (Q->info.namaItem == namaItem && Q->info.jumlahStack < 64) {
            int ruangTersedia = 64 - Q->info.jumlahStack;
            if (sisa <= ruangTersedia) {
                Q->info.jumlahStack += sisa;
                sisa = 0;
            } else {
                Q->info.jumlahStack = 64;
                sisa -= ruangTersedia;
            }
        }
        Q = Q->next;
    }

    // 2. Jika masih ada sisa item, buat slot (node child) baru selama kapasitas mencukupi
    while (sisa > 0) {
        if (countUsedSlots(P) >= P->info.kapasitasSlot) {
            cout << "[PERINGATAN] Kapasitas slot " << P->info.namaChest
                 << " penuh! Sisa " << sisa << "x " << namaItem << " tidak dapat disimpan." << endl;
            break;
        }

        int masukSlot = (sisa > 64) ? 64 : sisa;
        ItemSlot dataBaru = {namaItem, masukSlot, isSmeltable};
        adrItem nodeBaru = allocateItem(dataBaru);

        // Insert Last pada Child List
        if (P->firstItem == nullptr) {
            P->firstItem = nodeBaru;
        } else {
            adrItem lastItem = P->firstItem;
            while (lastItem->next != nullptr) {
                lastItem = lastItem->next;
            }
            lastItem->next = nodeBaru;
        }
        sisa -= masukSlot;
    }

    if (sisa == 0) {
        cout << "[SUKSES] " << jumlah << "x " << namaItem << " berhasil disimpan ke " << P->info.namaChest << "." << endl;
    }
}
