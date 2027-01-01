#include <iostream>
#include <string>
#include "MLL.h"
using namespace std;

void createListGudang(ListGudang &L) {
    // I.S. ListGudang L sembarang
    // F.S. Terbentuk ListGudang kosong (L.first = nullptr)
    L.first = nullptr;
}

adrGudang alokasiGudang(InfotypeGudang x) {
    // I.S. Data gudang x terdefinisi
    // F.S. Mengembalikan alamat elemen gudang baru dengan info = x, next = nullptr, dan firstChild = nullptr
    adrGudang G = new ElmGudang;
    G->info = x;
    G->next = nullptr;
    G->firstChild = nullptr;
    return G;
}

adrBarang alokasiBarang(InfotypeBarang x) {
    // I.S. Data barang x terdefinisi
    // F.S. Mengembalikan alamat elemen barang baru dengan info = x dan next = nullptr
    adrBarang B = new ElmBarang;
    B->info = x;
    B->next = nullptr;
    return B;
}

void insertFirstGudang(ListGudang &L, adrGudang G) {
    // I.S. ListGudang L mungkin kosong, elemen gudang G teralokasi
    // F.S. Elemen gudang G ditambahkan sebagai elemen pertama pada ListGudang L
    if (L.first == nullptr) {
        L.first = G;
    } else {
        G->next = L.first;
        L.first = G;
    }
}

void insertLastBarang(adrGudang G, adrBarang B) {
    // I.S. Elemen gudang G terdefinisi (child mungkin kosong), elemen barang B teralokasi
    // F.S. Elemen barang B ditambahkan sebagai elemen terakhir pada daftar barang (child) gudang G
    if (G != nullptr) {
        if (G->firstChild == nullptr) {
            G->firstChild = B;
        } else {
            adrBarang Q = G->firstChild;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = B;
        }
    }
}

adrGudang findGudang(ListGudang L, string cariKodeGudang) {
    // I.S. ListGudang L dan cariKodeGudang terdefinisi
    // F.S. Mengembalikan alamat elemen gudang dengan kodeGudang sesuai cariKodeGudang, atau nullptr jika tidak ditemukan
    adrGudang P = L.first;
    adrGudang found = nullptr;
    while (P != NULL && found == nullptr) {
        if (P->info.kodeGudang == cariKodeGudang) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

adrBarang findBarangDiGudang(adrGudang G, string cariKodeSKU) {
    // I.S. Elemen gudang G dan cariKodeSKU terdefinisi
    // F.S. Mengembalikan alamat elemen barang dengan kodeSKU sesuai cariKodeSKU di gudang G, atau nullptr jika tidak ditemukan
    adrBarang Q ;
    adrBarang found = nullptr;
    if (G != nullptr) {
        Q = G->firstChild;
        while (Q != nullptr && found == nullptr) {
            if (Q->info.kodeSKU == cariKodeSKU) {
                found = Q;
            } else {
                Q = Q->next;
            }
        }
    }
    return found;
}

float hitungBeratTerpakai(adrGudang G) {
    // I.S. Elemen gudang G terdefinisi
    // F.S. Mengembalikan total berat (kg) seluruh barang yang tersimpan di gudang G
    float total = 0.0;
    if (G != nullptr) {
        adrBarang Q = G->firstChild;
        while (Q != nullptr) {
            total += (Q->info.jumlahUnit * Q->info.beratPerUnit);
            Q = Q->next;
        }
    }
    return total;
}

int hitungJumlahJenisBarang(adrGudang G) {
    // I.S. Elemen gudang G terdefinisi
    // F.S. Mengembalikan jumlah jenis barang (SKU) yang tersimpan di gudang G
    int Jumlah = 0;
    if (G != nullptr) {
        adrBarang Q = G->firstChild;
        while (Q != nullptr) {
            Jumlah++;
            Q = Q->next;
        }
    }
    return Jumlah;
}

void deleteBarangDiGudang(adrGudang G, string cariKodeSKU, adrBarang &B) {
    // I.S. Elemen gudang G dan cariKodeSKU terdefinisi
    // F.S. Elemen barang dengan cariKodeSKU dilepas dari daftar barang gudang G dan disimpan pada B (atau B = nullptr jika tidak ditemukan)
    B = nullptr;
    if (G != nullptr && G->firstChild != nullptr) {
        adrBarang Q = G->firstChild;
        adrBarang prev = nullptr;
        //bool ketemu = false;
        adrBarang ketemu = findBarangDiGudang(G, cariKodeSKU);

       // while (Q != nullptr && !ketemu) {
            //if (Q->info.kodeSKU == cariKodeSKU) { //tanyain kknya
                //ketemu = true;
            //} else {
               // prev = Q;
                //Q = Q->next;
            //}
        //}

        if (ketemu != nullptr) {
            B = Q;
            if (prev == nullptr) {
                G->firstChild = Q->next;
            } else {
                prev->next = Q->next;
            }
            B->next = nullptr;
        }
    }
}

void deleteGudang(ListGudang &L, string cariKodeGudang) {
    // I.S. ListGudang L dan cariKodeGudang terdefinisi
    // F.S. Elemen gudang dengan cariKodeGudang beserta daftar barangnya dilepas dari ListGudang L jika ditemukan

    adrGudang P = L.first;
    adrGudang prev = nullptr;
    adrGudang ketemu = findGudang(L,cariKodeGudang) ;

   // while (P != nullptr && !ketemu) {
      //  if (P->info.kodeGudang == cariKodeGudang) {
        //    ketemu = true;
        //} else {
         //   prev = P;
           // P = P->next;
       // }
    //}

    if (ketemu != nullptr) {
        P->firstChild = nullptr;

        if (prev == nullptr) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
    }else{
        P = nullptr;
    }
}

void showAllInventaris(ListGudang L) {
    // I.S. ListGudang L terdefinisi (mungkin kosong)
    // F.S. Menampilkan seluruh daftar gudang beserta kapasitas dan detail barang di dalamnya
    if (L.first == nullptr) {
        cout << "Belum ada data gudang yang terdaftar.\n";
    } else {
        adrGudang P = L.first;
        while (P != nullptr) {
            float terpakai = hitungBeratTerpakai(P);
            cout << "========================================\n";
            cout << "Gudang : [" << P->info.kodeGudang << "] Kota: " << P->info.kota << "\n";
            cout << "Kapasitas: " << terpakai << " / " << P->info.kapasitasMax << " kg ("
                 << hitungJumlahJenisBarang(P) << " jenis SKU)\n";
            cout << "Daftar Barang:\n";
            adrBarang Q = P->firstChild;
            if (Q == nullptr) {
                cout << "  - (Kosong)\n";
            } else {
                while (Q != NULL) {
                    cout << "  SKU: " << Q->info.kodeSKU
                         << " | Nama: " << Q->info.namaBarang
                         << " | Kategori: " << Q->info.kategori
                         << " | Stok: " << Q->info.jumlahUnit << " unit"
                         << " | Berat/unit: " << Q->info.beratPerUnit << " kg\n";
                    Q = Q->next;
                }
            }
            P = P->next;
        }
        cout << "========================================\n";
    }
}
