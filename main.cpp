#include "structures.h"
#include "utils.h"
#include "transaksi.h"
#include "desa.h"
#include "menu.h"
#include "akun.h"
#include <iostream>
#include <limits>
#include <iomanip>

int main() {
    long double pemasukan = 0.0, pengeluaran = 0.0;
    bool exitProgram = false;

    // Load data desa dan transaksi dari file
    muatDataDesaDariFile();
    muatTransaksiDariFileDLL(pemasukan, pengeluaran);

    while (!exitProgram) {
        int pilihan;
        
        // Menu utama dengan opsi registrasi
        cout << "\n" << string(50, '=') << endl;
        cout << "|" << setw(48) << setfill(' ') << "SISTEM KEUANGAN DESA" << "|" << endl;
        cout << string(50, '=') << endl;
        cout << "| " << left << setw(4) << "1" 
             << "| " << setw(41) << "Login" << " |" << endl;
        cout << "| " << left << setw(4) << "2" 
             << "| " << setw(41) << "Registrasi Akun Baru" << " |" << endl;
        cout << "| " << left << setw(4) << "3" 
             << "| " << setw(41) << "Keluar Program" << " |" << endl;
        cout << string(50, '=') << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        
        switch (pilihan) {
            case 1: {
                // Login
                string username, password, role;
                bool logout = false;

                cout << "\n=== Login ===\n";
                cout << "Masukkan Username: ";
                cin.ignore();
                getline(cin, username);
                password = inputPassword();
                
                historyLogin.push(username);
                clearScreen();

                // Cek login dengan database akun
                if (cekLoginAkun(username, password, role)) {
                    catatRiwayatLogin(username);
                    if (role == "admin") {
                        MenuforAdmin(pemasukan, pengeluaran, logout, exitProgram);
                    } else if (role == "user") {
                        if (dataDesas.empty()) {
                            cout << "Data desa belum dimasukkan. Silakan login sebagai admin dulu.\n";
                            pauseScreen();
                            clearScreen();
                            continue;
                        }
                        printMenuUser(pemasukan, pengeluaran, logout, exitProgram);
                    }
                } else {
                    // Fallback ke sistem login lama untuk kompatibilitas
                    if (password == "admin") {
                        MenuforAdmin(pemasukan, pengeluaran, logout, exitProgram);
                    } else if (password == "user") {
                        if (dataDesas.empty()) {
                            cout << "Data desa belum dimasukkan. Silakan login sebagai admin dulu.\n";
                            pauseScreen();
                            clearScreen();
                            continue;
                        }
                        printMenuUser(pemasukan, pengeluaran, logout, exitProgram);
                    } else {
                        cout << "Login gagal. Username atau password salah.\n";
                        pauseScreen();
                        clearScreen();
                    }
                }
                break;
            }
            case 2:
                // Registrasi
                registrasiAkun();
                pauseScreen();
                clearScreen();
                break;
            case 3:
                // Keluar
                exitProgram = true;
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
                pauseScreen();
                clearScreen();
        }
    }

    return 0;
}