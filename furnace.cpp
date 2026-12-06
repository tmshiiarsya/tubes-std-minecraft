
#include "furnace.h"

// 1. CREATE QUEUE
// Menginisialisasi Queue dalam keadaan kosong

void createQueue(QueueFurnace &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

// 2. ISEMPTY QUEUE
// Mengecek apakah Queue kosong

bool isEmptyQueue(QueueFurnace Q) {
    return Q.head == NULL;
}

// 3. ALLOCATE QUEUE
// Membuat node Queue baru

adrQueue allocateQueue(SmeltTask data) {
    adrQueue P = new ElmQueue;

    P->info = data;
    P->next = NULL;

    return P;
}

// 4. ENQUEUE
// Menambahkan data ke belakang Queue

void enqueue(QueueFurnace &Q, adrQueue P) {
    if (P != NULL) {
        P->next = NULL;

        if (isEmptyQueue(Q)) {
            Q.head = P;
            Q.tail = P;
        } else {
            Q.tail->next = P;
            Q.tail = P;
        }
    }
}

// 5. DEQUEUE
// Mengeluarkan data dari depan Queue

void dequeue(QueueFurnace &Q, SmeltTask &X) {
    if (isEmptyQueue(Q)) {
        cout << "Antrean Furnace kosong!" << endl;
    } else {
        adrQueue P = Q.head;

        X = P->info;
        Q.head = Q.head->next;

        if (Q.head == NULL) {
            Q.tail = NULL;
        }

        delete P;
    }
}

// 6. PRINT QUEUE
// Menampilkan seluruh antrean Furnace

void printQueue(QueueFurnace Q) {
    if (isEmptyQueue(Q)) {
        cout << "Antrean Furnace kosong!" << endl;
    } else {
        adrQueue P = Q.head;
        int nomor = 1;

        cout << "\n===== ANTREAN FURNACE =====" << endl;

        while (P != NULL) {
            cout << nomor << ". "
                 << P->info.namaItemMentah
                 << " | Jumlah: " << P->info.jumlah
                 << " | Asal Chest: " << P->info.asalChestID
                 << endl;

            P = P->next;
            nomor++;
        }

        cout << "===========================" << endl;
    }
}

// 7. CALCULATE FUEL AND TIME
// Menghitung kebutuhan Coal dan waktu

void calculateFuelAndTime(QueueFurnace Q) {
    int totalItem = 0;

    adrQueue P = Q.head;

    while (P != NULL) {
        totalItem += P->info.jumlah;
        P = P->next;
    }

    if (totalItem == 0) {
        cout << "Belum ada item dalam antrean Furnace."
             << endl;
    } else {
        int totalTime = totalItem * 10;
        int totalCoal = (totalItem + 7) / 8;

        cout << "\n===== ESTIMASI FURNACE =====" << endl;
        cout << "Total item       : " << totalItem << endl;
        cout << "Estimasi waktu   : " << totalTime
             << " detik" << endl;
        cout << "Kebutuhan Coal   : " << totalCoal
             << " Coal" << endl;
        cout << "============================" << endl;
    }
}
