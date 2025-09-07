#ifndef MENU_H
#define MENU_H

// Fungsi menu
void printMenuUser(long double &pemasukan, long double &pengeluaran, bool &logoutFlag, bool &exitFlag);
int menuadmin();
void MenuforAdmin(long double &pemasukan, long double &pengeluaran, bool &logoutFlag, bool &exitFlag);
// Submenu untuk Kelola Data Desa
int submenuDataDesa();
// Submenu untuk Kelola Transaksi Keuangan
int submenuTransaksiKeuangan();
// Submenu untuk Kelola Penghapusan Transaksi
int submenuHapusTransaksi();
// Submenu untuk Kelola & Analisis Transaksi
int submenuAnalisisTransaksi();

#endif