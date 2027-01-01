#ifndef FITUR_H_INCLUDED
#define FITUR_H_INCLUDED

#include "mll.h"
#include "bst.h"

// Struktur Linked List untuk menyimpan Riwayat Transaksi (Fungsionalitas Saran 2)
typedef struct ElmRiwayat *adrRiwayat;

struct ElmRiwayat {
    string kodeSKU;
    string jenis;       // "MASUK" atau "KELUAR"
    int jumlahUnit;
    adrRiwayat next;
};

struct ListRiwayat {
    adrRiwayat first;
};

// 1. Mencari barang berdasarkan kode SKU melalui BST dan menampilkan gudang penyimpannya
void cariBarangViaBST(adrNode root, string kodeSKU);

// 2. Mencatat barang masuk dan keluar dengan pengecekan kapasitas gudang dan stok yang tersedia
void catatBarangMasuk(adrNode root, ListRiwayat &LR, string kodeSKU, int jumlahMasuk);
void catatBarangKeluar(adrNode root, ListRiwayat &LR, string kodeSKU, int jumlahKeluar);

// 3. Memindahkan sebagian unit barang ke gudang lain (mutasi stok)
void mutasiStokAntarGudang(ListGudang L, adrNode &root, string kodeSKU, string kodeGudangTujuan, int unitPindah);

// 4. Menampilkan gudang dengan persentase pemakaian kapasitas tertinggi dan barang dengan stok di bawah batas minimum
void tampilkanKapasitasTertinggiDanStokMin(ListGudang L, int batasStokMinimum);

// Primitif pembantu riwayat
void createListRiwayat(ListRiwayat &LR);
void tambahRiwayat(ListRiwayat &LR, string kodeSKU, string jenis, int jumlahUnit);

// === 3 FUNGSIONALITAS SARAN (OPSIONAL) ===
void saranGudangTujuanMutasi(ListGudang L);
void tampilkanRiwayatPerSKU(ListRiwayat LR, string kodeSKU);
void rekapBeratPerKategori(ListGudang L);


#endif // FITUR_H_INCLUDED
