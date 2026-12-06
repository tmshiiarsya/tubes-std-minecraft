#ifndef FURNACE_H_INCLUDED
#define FURNACE_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// Informasi tugas peleburan
struct SmeltTask {
    string namaItemMentah;
    int jumlah;
    string asalChestID;
};

// Definisi pointer Queue
typedef struct ElmQueue *adrQueue;

// Elemen Queue
struct ElmQueue {
    SmeltTask info;
    adrQueue next;
};

// Struktur Queue Furnace
struct QueueFurnace {
    adrQueue head;
    adrQueue tail;
};

void createQueue(QueueFurnace &Q);
bool isEmptyQueue(QueueFurnace Q);
adrQueue allocateQueue(SmeltTask data);
void enqueue(QueueFurnace &Q, adrQueue P);
void dequeue(QueueFurnace &Q, SmeltTask &X);
void printQueue(QueueFurnace Q);
void calculateFuelAndTime(QueueFurnace Q);

#endif // FURNACE_H_INCLUDED
