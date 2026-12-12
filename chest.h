#ifndef CHEST_H_INCLUDED
#define CHEST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Definisi tipe data info
struct Chest {
    string idChest;
    string namaChest;
    int kapasitasSlot; // Maksimal slot per peti (10)
};

struct ItemSlot {
    string namaItem;
    int jumlahStack;   // Maksimal 64 item per slot
    bool isSmeltable;  // true jika bisa dilebur di Furnace
};

// Definisi pointer & elemen MLL
typedef struct ElmChest *adrChest;
typedef struct ElmItem *adrItem;

struct ElmItem {
    ItemSlot info;
    adrItem next;
};

struct ElmChest {
    Chest info;
    adrChest next;
    adrItem firstItem; // Pointer menuju list item (Child)
};

struct ListChest {
    adrChest first;
};

// === OPERASI PRIMITIF MLL ===
void createListChest(ListChest &L);
adrChest allocateChest(Chest data);
adrItem allocateItem(ItemSlot data);
void insertLastChest(ListChest &L, adrChest P);
adrChest findChest(ListChest L, string idChest);
adrItem findItemInChest(adrChest P, string namaItem);
int countUsedSlots(adrChest P);
void deleteItem(adrChest P, string namaItem);
void deleteChest(ListChest &L, string idChest);
void printAllChest(ListChest L);

// === SUBPROGRAM TAMBAHAN MEKANIK GAME ===
void autoStackItem(ListChest &L, string idChest, string namaItem, int jumlah, bool isSmeltable);

#endif // CHEST_H_INCLUDED
