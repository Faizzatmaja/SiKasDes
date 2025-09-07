#include "menu.h"
#include "structures.h"
#include "utils.h"
#include "desa.h"
#include "transaksi.h"
#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

void printMenuUser(long double &pemasukan, long double &pengeluaran, bool &logoutFlag, bool &exitFlag) {
    int pilihan;

    do {
        cout << "\n";
        cout << "+" << setfill('-') << setw(50) << "+" << endl;
        cout << "|" << setfill(' ') << setw(25) << "MENU USER" << setw(25) << "|" << endl;
        cout << "+" << setfill('-') << setw(50) << "+" << endl;
        cout << "| No |" << setfill(' ') << setw(35) << "Pilihan Menu" << setw(10) << "|" << endl;
        cout << "+" << setfill('-') << setw(50) << "+" << endl;
        cout << "| 1. |" << setfill(' ') << setw(35) << "Informasi Data Desa" << setw(10) << "|" << endl;
        cout << "| 2. |" << setfill(' ') << setw(35) << "Informasi Transaksi & Saldo" << setw(3) << "|" << endl;
        cout << "| 3. |" << setfill(' ') << setw(35) << "Cari Transaksi" << setw(12) << "|" << endl;
        cout << "| 4. |" << setfill(' ') << setw(35) << "Urutkan Transaksi" << setw(12) << "|" << endl;
        cout << "| 5. |" << setfill(' ') << setw(35) << "Cetak Transaksi" << setw(11) << "|" << endl;
        cout << "| 6. |" << setfill(' ') << setw(35) << "Statistik Keuangan" << setw(8) << "|" << endl;
        cout << "| 7. |" << setfill(' ') << setw(35) << "Log Out" << setw(19) << "|" << endl;
        cout << "| 8. |" << setfill(' ') << setw(35) << "Keluar Program" << setw(12) << "|" << endl;
        cout << "+" << setfill('-') << setw(50) << "+" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tampilkanDataDesaKonsol();
                pauseScreen();
                clearScreen();
                break;
            case 2:
                tampilkanTransaksi(pemasukan,pengeluaran);
                pauseScreen();
                clearScreen();
                break;
            case 3:{
                tampilkanSemuaTransaksiDenganNomor();
                searchmenu();
                pauseScreen();
                clearScreen();
                break;
            }
            case 4:{
                urutkanTransaksi();
                pauseScreen();
                clearScreen();
                break;
            }
            case 5:{
                cetakLaporanUser();
                pauseScreen();
                clearScreen();
                break;
            }
            case 6:
                tampilkanStatistikKeuangan(pemasukan,pengeluaran);
                pauseScreen();
                clearScreen();
                break;
            case 7:
                logoutFlag = true;
                return;
            case 8:
                exitFlag = true;
                return;
            default:
                cout << "Pilihan tidak valid.\n";
                pauseScreen();
                clearScreen();
        }

    } while (true);
}

int menuadmin() {
    int pilihan;
    
    cout << "\n" << string(65, '=') << endl;
    cout << "|" << setw(63) << setfill(' ') << "MENU ADMIN SISTEM KEUANGAN DESA" << "|" << endl;
    cout << string(65, '=') << endl;
    cout << "| " << left << setw(4) << "NO" 
         << "| " << setw(55) << "MENU PILIHAN" << " |" << endl;
    cout << string(65, '-') << endl;
    
    cout << "| " << left << setw(4) << "1" 
         << "| " << setw(55) << "Kelola Data Desa" << " |" << endl;
    cout << "| " << left << setw(4) << "2" 
         << "| " << setw(55) << "Kelola Transaksi Keuangan" << " |" << endl;
    cout << "| " << left << setw(4) << "3" 
         << "| " << setw(55) << "Informasi Transaksi & Saldo" << " |" << endl;
    cout << "| " << left << setw(4) << "4" 
         << "| " << setw(55) << "Lihat Riwayat Login" << " |" << endl;
    cout << "| " << left << setw(4) << "5" 
         << "| " << setw(55) << "Kelola Penghapusan Transaksi" << " |" << endl;
    cout << "| " << left << setw(4) << "6" 
         << "| " << setw(55) << "Kelola & Analisis Transaksi" << " |" << endl;
    cout << "| " << left << setw(4) << "7"
         << "| " << setw(55) << "Cetak Laporan Keuangan" << " |" << endl;
    cout << string(65, '-') << endl;
    cout << "| " << left << setw(4) << "8" 
         << "| " << setw(55) << "Log Out" << " |" << endl;
    cout << "| " << left << setw(4) << "9" 
         << "| " << setw(55) << "Keluar Program" << " |" << endl;
    cout << string(65, '=') << endl;
    
    cout << "\nPilih menu (1-9): ";
    cin >> pilihan;
    cin.ignore();
    return pilihan;
}

// Submenu untuk Kelola Data Desa
int submenuDataDesa() {
    int pilihan;
    cout << "\n" << string(50, '=') << endl;
    cout << "|" << setw(48) << setfill(' ') << "KELOLA DATA DESA" << "|" << endl;
    cout << string(50, '=') << endl;
    cout << "| " << left << setw(4) << "1" 
         << "| " << setw(42) << "Input Data Desa" << " |" << endl;
    cout << "| " << left << setw(4) << "2" 
         << "| " << setw(42) << "Tampilkan Semua Data Desa" << " |" << endl;
    cout << string(50, '=') << endl;
    cout << "Pilih menu (1-2): ";
    cin >> pilihan;
    cin.ignore();
    return pilihan;
}

// Submenu untuk Kelola Transaksi Keuangan
int submenuTransaksiKeuangan() {
    int pilihan;
    cout << "\n" << string(50, '=') << endl;
    cout << "|" << setw(48) << setfill(' ') << "KELOLA TRANSAKSI KEUANGAN" << "|" << endl;
    cout << string(50, '=') << endl;
    cout << "| " << left << setw(4) << "1" 
         << "| " << setw(42) << "Tambah Pemasukan" << " |" << endl;
    cout << "| " << left << setw(4) << "2" 
         << "| " << setw(42) << "Tambah Pengeluaran" << " |" << endl;
    cout << string(50, '=') << endl;
    cout << "Pilih menu (1-2): ";
    cin >> pilihan;
    cin.ignore();
    return pilihan;
}

// Submenu untuk Kelola Penghapusan Transaksi
int submenuHapusTransaksi() {
    int pilihan;
    cout << "\n" << string(55, '=') << endl;
    cout << "|" << setw(53) << setfill(' ') << "KELOLA PENGHAPUSAN TRANSAKSI" << "|" << endl;
    cout << string(55, '=') << endl;
    cout << "| " << left << setw(4) << "1" 
         << "| " << setw(47) << "Hapus Transaksi Berdasarkan ID/NO" << " |" << endl;
    cout << "| " << left << setw(4) << "2" 
         << "| " << setw(47) << "Hapus Transaksi Terakhir" << " |" << endl;
    cout << string(55, '=') << endl;
    cout << "Pilih menu (1-2): ";
    cin >> pilihan;
    cin.ignore();
    return pilihan;
}

// Submenu untuk Kelola & Analisis Transaksi
int submenuAnalisisTransaksi() {
    int pilihan;
    cout << "\n" << string(55, '=') << endl;
    cout << "|" << setw(53) << setfill(' ') << "KELOLA & ANALISIS TRANSAKSI" << "|" << endl;
    cout << string(55, '=') << endl;
    cout << "| " << left << setw(4) << "1" 
         << "| " << setw(47) << "Cari Transaksi" << " |" << endl;
    cout << "| " << left << setw(4) << "2" 
         << "| " << setw(47) << "Edit Transaksi" << " |" << endl;
    cout << "| " << left << setw(4) << "3" 
         << "| " << setw(47) << "Urutkan Transaksi" << " |" << endl;
    cout << string(55, '=') << endl;
    cout << "Pilih menu (1-3): ";
    cin >> pilihan;
    cin.ignore();
    return pilihan;
}


void MenuforAdmin(long double &pemasukan, long double &pengeluaran, bool &logoutFlag, bool &exitFlag) {
    int pilihan;
    long double jumlah;
    int tanggal;
    int id;

    do {
        pilihan = menuadmin();
        switch (pilihan) {
            case 1: {
                int subPilihan = submenuDataDesa();
                if (subPilihan == 1) {
                    inputDataDesa();
                } else if (subPilihan == 2) {
                    tampilkanDataDesaKonsol();
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                pauseScreen();
                clearScreen();
                break;
            }
            case 2: {
                int subPilihan = submenuTransaksiKeuangan();
                if (subPilihan == 1) {
                    cout << "Masukkan jumlah pemasukan: ";
                    cin >> jumlah;
                    cin.ignore();
                    cout << "Deskripsi pemasukan: ";
                    string deskripsi;
                    getline(cin, deskripsi);
                    cout << "Tanggal: ";
                    cin >> tanggal;
                    Transaksi t = {"Pemasukan", jumlah, deskripsi, tanggal};
                    pemasukan += jumlah;
                    tambahTransaksiDenganID(t);
                    simpanSemuaTransaksiKeFile();
                    cout << "Pemasukan berhasil ditambahkan!\n";
                } else if (subPilihan == 2) {
                    cout << "Masukkan jumlah pengeluaran: ";
                    cin >> jumlah;
                    cin.ignore();
                    cout << "Deskripsi pengeluaran: ";
                    string deskripsi;
                    getline(cin, deskripsi);
                    cout << "Tanggal: ";
                    cin >> tanggal;
                    Transaksi t = {"Pengeluaran", jumlah, deskripsi, tanggal};
                    pengeluaran += jumlah;
                    tambahTransaksiDenganID(t);
                    simpanSemuaTransaksiKeFile();
                    cout << "Pengeluaran berhasil ditambahkan!\n";
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                pauseScreen();
                clearScreen();
                break;
            }
            case 3:
                tampilkanTransaksi(pemasukan, pengeluaran);
                pauseScreen();
                clearScreen();
                break;
            case 4: {
                cout << "Riwayat login terakhir:\n";
                stack<string> temp = historyLogin;
                while (!temp.empty()) {
                    cout << temp.top() << endl;
                    temp.pop();
                }
                pauseScreen();
                clearScreen();
                break;
            }
            case 5: {
                int subPilihan = submenuHapusTransaksi();
                if (subPilihan == 1) {
                    hapusTransaksiBerdasarkanID(pemasukan, pengeluaran);
                } else if (subPilihan == 2) {
                    hapusTransaksiTerakhir(pemasukan, pengeluaran);
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                pauseScreen();
                clearScreen();
                break;
            }
            case 6: {
                int subPilihan = submenuAnalisisTransaksi();
                if (subPilihan == 1) {
                    tampilkanSemuaTransaksiDenganNomor();
                    searchmenu();
                } else if (subPilihan == 2) {
                    tampilkanTransaksiEdit();
                    int index;
                    cout << "Masukkan nomor transaksi yang ingin diedit: ";
                    cin >> index;
                    cin.ignore();
                    editTransaksi(index, pemasukan, pengeluaran);
                } else if (subPilihan == 3) {
                    urutkanTransaksi();
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                pauseScreen();
                clearScreen();
                break;
            }
            case 7:
                cetakLaporanKeuangan();
                pauseScreen();
                clearScreen();
                break;
            case 8:
                logoutFlag = true;
                return;
            case 9:
                exitFlag = true;
                return;
            default:
                cout << "Pilihan tidak valid.\n";
                pauseScreen();
                clearScreen();
                break;
        }
    } while (!logoutFlag && !exitFlag);
}