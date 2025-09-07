#ifndef AKUN_H
#define AKUN_H

#include "structures.h"

// Fungsi untuk mendapatkan tanggal sekarang (format sederhana)
string getTanggalSekarang();

// Fungsi untuk generate password random untuk admin
string generatePasswordAdmin();

// Fungsi untuk memotong string jika terlalu panjang
string potongString(const string& str, int maxLength);

// Fungsi untuk membaca semua akun dari file
vector<Akun> bacaSemuaAkun();
// Fungsi untuk mengecek apakah username sudah ada
bool cekUsernameAda(const string& username);
bool cekLoginAkun(const string& username, const string& password, string& role);
void tampilkanRiwayatLogin();
void catatRiwayatLogin(const string& username);

// Fungsi untuk menyimpan semua akun ke file dalam format tabel
void simpanSemuaAkunKeFile(const vector<Akun>& daftarAkun);

// Fungsi untuk validasi email sederhana
bool validasiEmail(const string& email);
string inputPassword();
// Fungsi registrasi akun
void registrasiAkun();

// Fungsi untuk melihat semua akun (khusus admin)
void lihatSemuaAkun();

// Fungsi untuk generate password admin baru
void generatePasswordAdminBaru();

// Fungsi untuk menghapus akun
void hapusAkun();

// Menu utama untuk sistem akun
void menuSistemAkun();


#endif