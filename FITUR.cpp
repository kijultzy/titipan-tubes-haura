#include "FITUR.h"

// =========================================================================
// FUNGSIONALITAS WAJIB 1: Cari Barang via BST & Tampilkan Gudang Penyimpan
// =========================================================================
void cariBarangViaBST(adrNode root, string kodeSKU) {
    // I.S. root BST dan kodeSKU yang dicari terdefinisi
    // F.S. Menampilkan detail informasi barang beserta gudang tempat barang disimpan jika ditemukan
    adrNode nodeKetemu = searchBST(root, kodeSKU);

    if (nodeKetemu == nullptr) {
        cout << "Barang dengan kode SKU [" << kodeSKU << "] tidak ditemukan.\n";
    } else {
        adrGudang G = nodeKetemu->info.lokasiGudang;

        // Mencari node barang spesifik di dalam gudang G
        adrBarang curr = G->firstChild;
        adrBarang targetBarang = nullptr;
        while (curr != nullptr && targetBarang == nullptr) {
            if (curr->info.kodeSKU == kodeSKU) {
                targetBarang = curr;
            } else {
                curr = curr->next;
            }
        }

        if (targetBarang != nullptr) {
            cout << "=== INFORMASI BARANG DITEMUKAN ===\n";
            cout << "Kode SKU       : " << targetBarang->info.kodeSKU << "\n";
            cout << "Nama Barang    : " << targetBarang->info.namaBarang << "\n";
            cout << "Kategori       : " << targetBarang->info.kategori << "\n";
            cout << "Jumlah Stok    : " << targetBarang->info.jumlahUnit << " unit\n";
            cout << "Berat per Unit : " << targetBarang->info.beratPerUnit << " kg\n";
            cout << "Lokasi Gudang  : [" << G->info.kodeGudang << "] Kota " << G->info.kota << "\n";
        }
    }
}

// =========================================================================
// FUNGSIONALITAS WAJIB 2: Catat Barang Masuk & Keluar (Validasi Kapasitas & Stok)
// =========================================================================
void catatBarangMasuk(adrNode root, ListRiwayat &LR, string kodeSKU, int jumlahMasuk) {
    // I.S. root BST, kodeSKU, dan jumlahMasuk terdefinisi
    // F.S. Stok barang bertambah jika total berat baru tidak melebihi kapasitas maksimal gudang
    adrNode nodeKetemu = searchBST(root, kodeSKU);

    if (nodeKetemu == nullptr) {
        cout << "GAGAL: Barang dengan SKU [" << kodeSKU << "] tidak ditemukan.\n";
    } else if (jumlahMasuk <= 0) {
        cout << "GAGAL: Jumlah barang masuk harus lebih dari 0.\n";
    } else {
        adrGudang G = nodeKetemu->info.lokasiGudang;
        adrBarang curr = G->firstChild;
        adrBarang targetBarang = NULL;
        while (curr != nullptr && targetBarang == nullptr) {
            if (curr->info.kodeSKU == kodeSKU) {
                targetBarang = curr;
            } else {
                curr = curr->next;
            }
        }

        if (targetBarang != nullptr) {
            float beratTambahan = jumlahMasuk * targetBarang->info.beratPerUnit;
            float beratSaatIni = hitungBeratTerpakai(G);

            if (beratSaatIni + beratTambahan <= G->info.kapasitasMax) {
                targetBarang->info.jumlahUnit += jumlahMasuk;
                tambahRiwayat(LR, kodeSKU, "MASUK", jumlahMasuk);
                cout << "BERHASIL: Stok [" << kodeSKU << "] bertambah menjadi "
                     << targetBarang->info.jumlahUnit << " unit.\n";
                cout << "Kapasitas Gudang [" << G->info.kodeGudang << "] sekarang: "
                     << hitungBeratTerpakai(G) << " / " << G->info.kapasitasMax << " kg.\n";
            } else {
                cout << "GAGAL: Kapasitas Gudang [" << G->info.kodeGudang << "] tidak mencukupi!\n";
                cout << "Sisa kapasitas hanya " << (G->info.kapasitasMax - beratSaatIni) << " kg.\n";
            }
        }
    }
}

void catatBarangKeluar(adrNode root, ListRiwayat &LR, string kodeSKU, int jumlahKeluar) {
    // I.S. root BST, kodeSKU, dan jumlahKeluar terdefinisi
    // F.S. Stok barang berkurang jika jumlah stok saat ini mencukupi jumlahKeluar
    adrNode nodeKetemu = searchBST(root, kodeSKU);

    if (nodeKetemu == nullptr) {
        cout << "GAGAL: Barang dengan SKU [" << kodeSKU << "] tidak ditemukan.\n";
    } else if (jumlahKeluar <= 0) {
        cout << "GAGAL: Jumlah barang keluar harus lebih dari 0.\n";
    } else {
        adrGudang G = nodeKetemu->info.lokasiGudang;
        adrBarang curr = G->firstChild;
        adrBarang targetBarang = NULL;
        while (curr != nullptr && targetBarang == nullptr) {
            if (curr->info.kodeSKU == kodeSKU) {
                targetBarang = curr;
            } else {
                curr = curr->next;
            }
        }

        if (targetBarang != nullptr) {
            if (targetBarang->info.jumlahUnit >= jumlahKeluar) {
                targetBarang->info.jumlahUnit -= jumlahKeluar;
                tambahRiwayat(LR, kodeSKU, "KELUAR", jumlahKeluar);
                cout << "BERHASIL: Stok [" << kodeSKU << "] berkurang menjadi "
                     << targetBarang->info.jumlahUnit << " unit.\n";
            } else {
                cout << "GAGAL: Stok tidak mencukupi! Stok tersedia hanya "
                     << targetBarang->info.jumlahUnit << " unit.\n";
            }
        }
    }
}

// =========================================================================
// FUNGSIONALITAS WAJIB 3: Mutasi Sebagian Unit Barang Antar-Gudang
// =========================================================================
void mutasiStokAntarGudang(ListGudang L, adrNode &root, string kodeSKU, string kodeGudangTujuan, int unitPindah) {
    // I.S. ListGudang L, root BST, kodeSKU, kodeGudangTujuan, dan unitPindah terdefinisi
    // F.S. Sebagian atau seluruh unit barang dipindahkan ke gudang tujuan (otomatis digabung jika sudah ada)
    adrNode nodeAsal = searchBST(root, kodeSKU);
    adrGudang gTujuan = findGudang(L, kodeGudangTujuan);

    if (nodeAsal == nullptr) {
        cout << "GAGAL: Barang dengan SKU [" << kodeSKU << "] tidak ditemukan.\n";
    } else if (gTujuan == nullptr) {
        cout << "GAGAL: Gudang tujuan [" << kodeGudangTujuan << "] tidak ditemukan.\n";
    } else {
        adrGudang gAsal = nodeAsal->info.lokasiGudang;
        if (gAsal == gTujuan) {
            cout << "GAGAL: Gudang tujuan tidak boleh sama dengan gudang asal.\n";
        } else {
            adrBarang curr = gAsal->firstChild;
            adrBarang bAsal = nullptr;
            while (curr != nullptr && bAsal == nullptr) {
                if (curr->info.kodeSKU == kodeSKU) {
                    bAsal = curr;
                } else {
                    curr = curr->next;
                }
            }

            if (bAsal != nullptr) {
                if (unitPindah <= 0 || unitPindah > bAsal->info.jumlahUnit) {
                    cout << "GAGAL: Jumlah unit mutasi tidak valid (Stok tersedia: "
                         << bAsal->info.jumlahUnit << " unit).\n";
                } else {
                    float beratPindah = unitPindah * bAsal->info.beratPerUnit;
                    float sisaKapasitasTujuan = gTujuan->info.kapasitasMax - hitungBeratTerpakai(gTujuan);

                    if (beratPindah > sisaKapasitasTujuan) {
                        cout << "GAGAL: Kapasitas gudang tujuan tidak mencukupi (Sisa: "
                             << sisaKapasitasTujuan << " kg).\n";
                    } else {
                        // Kurangi stok di gudang asal
                        bAsal->info.jumlahUnit -= unitPindah;

                        if (bAsal->info.jumlahUnit == 0) {
                            string skuTujuanCek = kodeSKU + "-" + gTujuan->info.kodeGudang;
                            adrNode cekSudahAda = searchBST(root, skuTujuanCek);

                            if (cekSudahAda != nullptr) {
                                // Jika di gudang tujuan sudah ada SKU hasil mutasi sebelumnya, gabungkan stoknya
                                adrBarang currTujuan = gTujuan->firstChild;
                                adrBarang bTujuan = nullptr;
                                while (currTujuan != nullptr && bTujuan == nullptr) {
                                    if (currTujuan->info.kodeSKU == skuTujuanCek) {
                                        bTujuan = currTujuan;
                                    } else {
                                        currTujuan = currTujuan->next;
                                    }
                                }
                                if (bTujuan != nullptr) {
                                    bTujuan->info.jumlahUnit += unitPindah;
                                }

                                // Lepas barang kosong dari gudang asal dan hapus SKU lama dari BST
                                adrBarang dipindah;
                                deleteBarangDiGudang(gAsal, kodeSKU, dipindah);
                                adrNode nodeLamaDihapus;
                                deleteBST(root, kodeSKU, nodeLamaDihapus);

                                cout << "BERHASIL: Sisa stok digabungkan ke [" << skuTujuanCek
                                     << "] di Gudang [" << gTujuan->info.kodeGudang << "].\n";
                            } else {
                                // Jika belum pernah ada mutasi sebelumnya, pindahkan node & update pointer BST
                                adrBarang dipindah;
                                deleteBarangDiGudang(gAsal, kodeSKU, dipindah);
                                dipindah->info.jumlahUnit = unitPindah;
                                insertLastBarang(gTujuan, dipindah);
                                nodeAsal->info.lokasiGudang = gTujuan;
                                cout << "BERHASIL: Seluruh unit [" << kodeSKU << "] dipindahkan ke Gudang ["
                                     << gTujuan->info.kodeGudang << "].\n";
                            }
                        } else {
                            // Jika hanya sebagian unit yang dimutasi
                            string skuBaru = kodeSKU + "-" + gTujuan->info.kodeGudang;
                            adrNode cekNodeTujuan = searchBST(root, skuBaru);

                            if (cekNodeTujuan != nullptr) {
                                adrBarang currTujuan = gTujuan->firstChild;
                                adrBarang bTujuan = nullptr;
                                while (currTujuan != nullptr && bTujuan == nullptr) {
                                    if (currTujuan->info.kodeSKU == skuBaru) {
                                        bTujuan = currTujuan;
                                    } else {
                                        currTujuan = currTujuan->next;
                                    }
                                }
                                if (bTujuan != nullptr) {
                                    bTujuan->info.jumlahUnit += unitPindah;
                                }
                            } else {
                                InfotypeBarang infoBaru = bAsal->info;
                                infoBaru.kodeSKU = skuBaru;
                                infoBaru.jumlahUnit = unitPindah;
                                insertLastBarang(gTujuan, alokasiBarang(infoBaru));
                                insertBST(root, alokasiNodeBST(skuBaru, gTujuan));
                            }
                            cout << "BERHASIL: " << unitPindah << " unit dimutasi ke Gudang ["
                                 << gTujuan->info.kodeGudang << "] dengan SKU [" << skuBaru << "].\n";
                        }
                    }
                }
            }
        }
    }
}


// =========================================================================
// FUNGSIONALITAS WAJIB 4: Gudang Kapasitas Tertinggi & Barang Stok Minimum
// =========================================================================
void tampilkanKapasitasTertinggiDanStokMin(ListGudang L, int batasStokMinimum) {
    // I.S. ListGudang L dan batasStokMinimum terdefinisi
    // F.S. Menampilkan gudang dengan % pemakaian kapasitas tertinggi dan daftar barang di bawah batasStokMinimum
    if (L.first == nullptr) {
        cout << "Belum ada data gudang yang terdaftar.\n";
    } else {
        // Bagian A: Mencari gudang dengan persentase pemakaian kapasitas tertinggi
        adrGudang P = L.first;
        adrGudang gudangTerpadat = nullptr;
        float persenMax = -1.0;

        while (P != nullptr) {
            float terpakai = hitungBeratTerpakai(P);
            float persen = 0.0;
            if (P->info.kapasitasMax > 0) {
                persen = (terpakai / P->info.kapasitasMax) * 100.0;
            }

            if (persen > persenMax) {
                persenMax = persen;
                gudangTerpadat = P;
            }
            P = P->next;
        }

        cout << "=== GUDANG DENGAN PEMAKAIAN KAPASITAS TERTINGGI ===\n";
        if (gudangTerpadat != nullptr) {
            cout << "Gudang     : [" << gudangTerpadat->info.kodeGudang << "] Kota "
                 << gudangTerpadat->info.kota << "\n";
            cout << "Pemakaian  : " << hitungBeratTerpakai(gudangTerpadat) << " / "
                 << gudangTerpadat->info.kapasitasMax << " kg (" << persenMax << "%)\n";
        }

        // Bagian B: Menampilkan barang dengan stok di bawah batas minimum
        cout << "\n=== BARANG DENGAN STOK DI BAWAH MINIMUM (< " << batasStokMinimum << " unit) ===\n";
        P = L.first;
        bool ditemukan = false;
        while (P != nullptr) {
            adrBarang C = P->firstChild;
            while (C != nullptr) {
                if (C->info.jumlahUnit < batasStokMinimum) {
                    cout << "- SKU: " << C->info.kodeSKU << " | " << C->info.namaBarang
                         << " | Sisa Stok: " << C->info.jumlahUnit << " unit"
                         << " | Lokasi: [" << P->info.kodeGudang << "]\n";
                    ditemukan = true;
                }
                C = C->next;
            }
            P = P->next;
        }

        if (!ditemukan) {
            cout << "Tidak ada barang dengan stok di bawah batas minimum.\n";
        }
    }
}

// =========================================================================
// PRIMITIF PEMBANTU RIWAYAT TRANSAKSI
// =========================================================================
void createListRiwayat(ListRiwayat &LR) {
    // I.S. ListRiwayat LR sembarang
    // F.S. Terbentuk ListRiwayat kosong (first = nullptr)
    LR.first = nullptr;
}

void tambahRiwayat(ListRiwayat &LR, string kodeSKU, string jenis, int jumlahUnit) {
    // I.S. LR, kodeSKU, jenis transaksi, dan jumlahUnit terdefinisi
    // F.S. Catatan transaksi baru ditambahkan di akhir ListRiwayat LR
    adrRiwayat baru = new ElmRiwayat;
    baru->kodeSKU = kodeSKU;
    baru->jenis = jenis;
    baru->jumlahUnit = jumlahUnit;
    baru->next = nullptr;

    if (LR.first == nullptr) {
        LR.first = baru;
    } else {
        adrRiwayat P = LR.first;
        while (P->next != nullptr) {
            P = P->next;
        }
        P->next = baru;
    }
}

// =========================================================================
// FUNGSIONALITAS SARAN 1: Saran Gudang Tujuan Mutasi (Sisa Kapasitas Terbesar)
// =========================================================================
void saranGudangTujuanMutasi(ListGudang L) {
    // I.S. ListGudang L terdefinisi
    // F.S. Menampilkan informasi gudang yang memiliki sisa kapasitas (kg) paling besar
    if (L.first == nullptr) {
        cout << "Belum ada data gudang yang terdaftar.\n";
    } else {
        adrGudang P = L.first;
        adrGudang gudangTerluas = nullptr;
        float sisaTerbesar = -1.0f;

        while (P != nullptr) {
            float sisaKapasitas = P->info.kapasitasMax - hitungBeratTerpakai(P);
            if (sisaKapasitas > sisaTerbesar) {
                sisaTerbesar = sisaKapasitas;
                gudangTerluas = P;
            }
            P = P->next;
        }

        cout << "=== SARAN GUDANG TUJUAN MUTASI ===\n";
        if (gudangTerluas != nullptr) {
            cout << "Gudang Disarankan : [" << gudangTerluas->info.kodeGudang << "] Kota "
                 << gudangTerluas->info.kota << "\n";
            cout << "Sisa Kapasitas    : " << sisaTerbesar << " kg (dari total "
                 << gudangTerluas->info.kapasitasMax << " kg)\n";
        }
    }
}

// =========================================================================
// FUNGSIONALITAS SARAN 2: Riwayat Barang Masuk / Keluar per SKU
// =========================================================================
void tampilkanRiwayatPerSKU(ListRiwayat LR, string kodeSKU) {
    // I.S. ListRiwayat LR dan kodeSKU yang dicari terdefinisi
    // F.S. Menampilkan seluruh riwayat transaksi masuk/keluar untuk kodeSKU tersebut
    cout << "=== RIWAYAT TRANSAKSI SKU [" << kodeSKU << "] ===\n";
    adrRiwayat P = LR.first;
    int nomor = 1;
    bool adaRiwayat = false;

    while (P != nullptr) {
        if (P->kodeSKU == kodeSKU) {
            cout << nomor << ". [" << P->jenis << "] Sebanyak " << P->jumlahUnit << " unit\n";
            nomor++;
            adaRiwayat = true;
        }
        P = P->next;
    }

    if (!adaRiwayat) {
        cout << "Belum ada riwayat transaksi masuk/keluar untuk SKU [" << kodeSKU << "].\n";
    }
}

// =========================================================================
// FUNGSIONALITAS SARAN 3: Rekap Total Berat Barang per Kategori
// =========================================================================
void rekapBeratPerKategori(ListGudang L) {
    // I.S. ListGudang L terdefinisi
    // F.S. Menampilkan akumulasi total berat (kg) barang untuk setiap kategori di seluruh gudang
    if (L.first == nullptr) {
        cout << "Belum ada data gudang dan barang.\n";
    } else {
        string daftarKategori[100];
        float totalBerat[100];
        int jumlahKategori = 0;

        adrGudang P = L.first;
        while (P != nullptr) {
            adrBarang C = P->firstChild;
            while (C != nullptr) {
                float beratItem = C->info.jumlahUnit * C->info.beratPerUnit;

                int idx = 0;
                bool ketemu = false;
                while (idx < jumlahKategori && !ketemu) {
                    if (daftarKategori[idx] == C->info.kategori) {
                        ketemu = true;
                    } else {
                        idx++;
                    }
                }

                if (ketemu) {
                    totalBerat[idx] += beratItem;
                } else if (jumlahKategori < 100) {
                    daftarKategori[jumlahKategori] = C->info.kategori;
                    totalBerat[jumlahKategori] = beratItem;
                    jumlahKategori++;
                }

                C = C->next;
            }
            P = P->next;
        }

        cout << "=== REKAP TOTAL BERAT BARANG PER KATEGORI ===\n";
        if (jumlahKategori == 0) {
            cout << "Belum ada barang yang tersimpan di gudang mana pun.\n";
        } else {
            int i = 0;
            while (i < jumlahKategori) {
                cout << (i + 1) << ". Kategori: " << daftarKategori[i]
                     << " -> Total Berat: " << totalBerat[i] << " kg\n";
                i++;
            }
        }
    }
}


