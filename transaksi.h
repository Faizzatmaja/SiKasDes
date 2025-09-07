#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "structures.h"
#include <string>
using namespace std;

// Fungsi untuk manajemen transaksi
int generateTransactionID();
void tambahTransaksiDLL(const Transaksi& t);
void tambahTransaksiDenganID(const Transaksi& t);
void tampilkanTransaksiEdit();
void tampilkanTransaksi(long double &pemasukan,long double &pengeluaran);
void simpanSemuaTransaksiKeFile();
void cetakLaporanKeuangan();
void muatTransaksiDariFileDLL(long double &pemasukan, long double &pengeluaran);
void hapusTransaksiBerdasarkanID(long double &pemasukan, long double &pengeluaran);
void hapusTransaksiTerakhir(long double &pemasukan, long double &pengeluaran);
void tampilkanSemuaTransaksiDenganNomor();
void searchmenu();
void cetakLaporanUser();
void tampilkanStatistikKeuangan(long double pemasukan, long double pengeluaran);
void cariTransaksi(const string& keyword, const string& mode = "deskripsi");
void hitungUlangTotal(long double &pemasukan, long double &pengeluaran);
void editTransaksi(int index, long double &pemasukan, long double &pengeluaran);
void urutkanTransaksi();
#endif