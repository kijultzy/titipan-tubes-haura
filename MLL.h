#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

struct InfotypeGudang {
    string kodeGudang;
    string kota;
    float kapasitasMax;
};

struct InfotypeBarang {
    string kodeSKU;
    string namaBarang;
    string kategori;
    int jumlahUnit;
    float beratPerUnit;
};

typedef struct ElmBarang *adrBarang;
typedef struct ElmGudang *adrGudang;

struct ElmBarang {
    InfotypeBarang info;
    adrBarang next;
};

struct ElmGudang {
    InfotypeGudang info;
    adrGudang next;
    adrBarang firstChild;
};

struct ListGudang {
    adrGudang first;
};

void createListGudang(ListGudang &L);
adrGudang alokasiGudang(InfotypeGudang x);
adrBarang alokasiBarang(InfotypeBarang x);
void insertFirstGudang(ListGudang &L, adrGudang G);
void insertLastBarang(adrGudang G, adrBarang B);
adrGudang findGudang(ListGudang L, string cariKodeGudang);
adrBarang findBarangDiGudang(adrGudang G, string cariKodeSKU);
float hitungBeratTerpakai(adrGudang G);
int hitungJumlahJenisBarang(adrGudang G);
void deleteBarangDiGudang(adrGudang G, string cariKodeSKU, adrBarang &B);
void deleteGudang(ListGudang &L, string cariKodeGudang);
void showAllInventaris(ListGudang L);

#endif
