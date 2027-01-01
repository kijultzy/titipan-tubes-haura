#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"
#include "FITUR.h"

using namespace std;

int main() {
    // I.S. Program belum berjalan; struktur data ListGudang, BST, dan ListRiwayat belum diinisialisasi
    // F.S. Menjalankan menu interaktif Sistem Inventaris Gudang Distribusi hingga pengguna memilih keluar (0) dan mengembalikan 0
    ListGudang LG;
    adrNode rootBST;
    ListRiwayat LR;

    createListGudang(LG);
    createBST(rootBST);
    createListRiwayat(LR);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=============================================\n";
        cout << "   SISTEM INVENTARIS GUDANG DISTRIBUSI\n";
        cout << "=============================================\n";
        cout << "--- Manajemen Data Dasar (MLL & BST) ---\n";
        cout << "1.  Tambah Gudang Baru\n";
        cout << "2.  Tambah Barang Baru ke Gudang\n";
        cout << "3.  Tampilkan Semua Inventaris (MLL)\n";
        cout << "4.  Tampilkan Indeks & Statistik BST\n";
        cout << "5.  Hapus Barang / Hapus Gudang\n";
        cout << "-------- Fungsionalitas Khusus --------\n";
        cout << "6.  Cari Barang via BST (Kode SKU)\n";
        cout << "7.  Catat Barang Masuk / Keluar\n";
        cout << "8.  Mutasi Stok Antar-Gudang\n";
        cout << "9.  Laporan Kapasitas Tertinggi & Stok Minimum\n";
        cout << "10. Saran Gudang Tujuan Mutasi\n";
        cout << "11. Riwayat Barang Masuk / Keluar per SKU\n";
        cout << "12. Rekap Total Berat Barang per Kategori\n";
        cout << "0.  Keluar\n";
        cout << "Pilihan menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            InfotypeGudang g;
            cout << "\n--- Tambah Gudang Baru ---\n";
            cout << "Kode Gudang    : "; cin >> g.kodeGudang;
            if (findGudang(LG, g.kodeGudang) != nullptr) {
                cout << "GAGAL: Kode gudang sudah terdaftar!\n";
            } else {
                cout << "Kota           : "; cin.ignore(); getline(cin, g.kota);
                cout << "Kapasitas (kg) : "; cin >> g.kapasitasMax;
                if (g.kapasitasMax <= 0) {
                    cout << "GAGAL: Kapasitas gudang harus lebih dari 0!\n";
                } else {
                    insertFirstGudang(LG, alokasiGudang(g));
                    cout << "BERHASIL: Gudang [" << g.kodeGudang << "] ditambahkan.\n";
                }
            }

        } else if (pilihan == 2) {
            string kodeG;
            cout << "\n--- Tambah Barang Baru ---\n";
            cout << "Masukkan Kode Gudang tujuan: "; cin >> kodeG;
            adrGudang G = findGudang(LG, kodeG);
            if (G == nullptr) {
                cout << "GAGAL: Gudang tidak ditemukan.\n";
            } else {
                InfotypeBarang b;
                cout << "Kode SKU       : "; cin >> b.kodeSKU;
                if (b.kodeSKU[0] == '-') {
                    cout << "GAGAL: Kode SKU tidak boleh bernilai negatif!\n";
                } else if (searchBST(rootBST, b.kodeSKU) != nullptr) {
                    cout << "GAGAL: Kode SKU sudah terdaftar di sistem!\n";
                } else {
                    cout << "Nama Barang    : "; cin.ignore(); getline(cin, b.namaBarang);
                    cout << "Kategori       : "; getline(cin, b.kategori);
                    cout << "Jumlah Unit    : "; cin >> b.jumlahUnit;
                    cout << "Berat/Unit (kg): "; cin >> b.beratPerUnit;

                    if (b.jumlahUnit <= 0 || b.beratPerUnit <= 0) {
                        cout << "GAGAL: Jumlah unit dan berat per unit harus lebih dari 0!\n";
                    } else {
                        float totalBeratBaru = b.jumlahUnit * b.beratPerUnit;
                        if (hitungBeratTerpakai(G) + totalBeratBaru <= G->info.kapasitasMax) {
                            insertLastBarang(G, alokasiBarang(b));
                            insertBST(rootBST, alokasiNodeBST(b.kodeSKU, G));
                            tambahRiwayat(LR, b.kodeSKU, "STOK AWAL", b.jumlahUnit);
                            cout << "BERHASIL: Barang ditambahkan ke gudang [" << G->info.kodeGudang << "].\n";
                        } else {
                            cout << "GAGAL: Total berat melebihi sisa kapasitas gudang!\n";
                        }
                    }
                }
            }

        } else if (pilihan == 3) {
            cout << "\n";
            showAllInventaris(LG);

        } else if (pilihan == 4) {
            cout << "\n--- Traversal & Statistik BST ---\n";
            cout << "In-Order   : "; inOrder(rootBST); cout << "\n";
            cout << "Pre-Order  : "; preOrder(rootBST); cout << "\n";
            cout << "Post-Order : "; postOrder(rootBST); cout << "\n";
            showStatistikBST(rootBST);

        } else if (pilihan == 5) {
            int sub;
            cout << "\n--- Hapus Data ---\n";
            cout << "1. Hapus Barang (berdasarkan SKU)\n";
            cout << "2. Hapus Gudang (beserta isinya)\n";
            cout << "Pilih: "; cin >> sub;

            if (sub == 1) {
                string sku;
                cout << "Masukkan Kode SKU: "; cin >> sku;
                adrNode nodeB = searchBST(rootBST, sku);
                if (nodeB == nullptr) {
                    cout << "GAGAL: SKU tidak ditemukan.\n";
                } else {
                    adrBarang barangDihapus;
                    deleteBarangDiGudang(nodeB->info.lokasiGudang, sku, barangDihapus);

                    adrNode nodeBSTDihapus;
                    deleteBST(rootBST, sku, nodeBSTDihapus);
                    cout << "BERHASIL: Barang [" << sku << "] dilepas dari MLL dan BST.\n";
                }
            } else if (sub == 2) {
                string kodeG;
                cout << "Masukkan Kode Gudang: "; cin >> kodeG;
                adrGudang G = findGudang(LG, kodeG);
                if (G == nullptr) {
                    cout << "GAGAL: Gudang tidak ditemukan.\n";
                } else {
                    adrBarang C = G->firstChild;
                    while (C != nullptr) {
                        adrNode nodeBSTDihapus;
                        deleteBST(rootBST, C->info.kodeSKU, nodeBSTDihapus);
                        C = C->next;
                    }
                    deleteGudang(LG, kodeG);
                    cout << "BERHASIL: Gudang [" << kodeG << "] beserta seluruh barangnya dihapus.\n";
                }
            } else {
                cout << "Pilihan tidak valid.\n";
            }

        } else if (pilihan == 6) {
            string sku;
            cout << "\nMasukkan Kode SKU yang dicari: ";
            cin >> sku;
            cariBarangViaBST(rootBST, sku);

        } else if (pilihan == 7) {
            string sku;
            int jenis, jumlah;
            cout << "\n--- Transaksi Barang Masuk / Keluar ---\n";
            cout << "1. Barang Masuk\n";
            cout << "2. Barang Keluar\n";
            cout << "Pilih jenis transaksi: "; cin >> jenis;
            cout << "Masukkan Kode SKU    : "; cin >> sku;
            cout << "Jumlah Unit          : "; cin >> jumlah;

            if (jenis == 1) {
                catatBarangMasuk(rootBST, LR, sku, jumlah);
            } else if (jenis == 2) {
                catatBarangKeluar(rootBST, LR, sku, jumlah);
            } else {
                cout << "Pilihan transaksi tidak valid.\n";
            }

        } else if (pilihan == 8) {
            string sku, kodeTujuan;
            int unitPindah;
            cout << "\n--- Mutasi Stok Antar-Gudang ---\n";
            cout << "Kode SKU yang dimutasi     : "; cin >> sku;
            cout << "Kode Gudang Tujuan         : "; cin >> kodeTujuan;
            cout << "Jumlah Unit yang dipindah  : "; cin >> unitPindah;
            mutasiStokAntarGudang(LG, rootBST, sku, kodeTujuan, unitPindah);

        } else if (pilihan == 9) {
            int batasMin;
            cout << "\nMasukkan batas stok minimum (unit): ";
            cin >> batasMin;
            if (batasMin < 0) {
                cout << "GAGAL: Batas stok minimum tidak boleh negatif!\n";
            } else {
                tampilkanKapasitasTertinggiDanStokMin(LG, batasMin);
            }

        } else if (pilihan == 10) {
            cout << "\n";
            saranGudangTujuanMutasi(LG);

        } else if (pilihan == 11) {
            string sku;
            cout << "\nMasukkan Kode SKU yang ingin dicek riwayatnya: ";
            cin >> sku;
            tampilkanRiwayatPerSKU(LR, sku);

        } else if (pilihan == 12) {
            cout << "\n";
            rekapBeratPerKategori(LG);

        } else if (pilihan != 0) {
            cout << "Menu tidak tersedia.\n";
        }
    }

    cout << "Program selesai. Terima kasih!\n";
    return 0;
}
