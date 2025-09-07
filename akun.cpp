#include "akun.h"
#include "structures.h"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>
#include <conio.h>

using namespace std;

// Fungsi untuk mendapatkan tanggal sekarang (format sederhana)

string getTanggalSekarang() {
    time_t now = time(0);
    tm* timeinfo = localtime(&now);
    
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y", timeinfo);
    return string(buffer);
}

string generatePasswordAdmin() {
    srand(time(0) + rand());
    
    string karakter = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%";
    string password = "admin";
    
    for (int i = 0; i < 8; i++) {
        password += karakter[rand() % karakter.length()];
    }
    
    return password;
}

string potongString(const string& str, int maxLength) {
    if (str.length() > maxLength) {
        return str.substr(0, maxLength - 3) + "...";
    }
    return str;
}

vector<Akun> bacaSemuaAkun() {
    vector<Akun> daftarAkun;
    ifstream file("akun.txt");
    string line;
    
    if (!file.is_open()) return daftarAkun;
    
    while (getline(file, line)) {
        if (line.find("| ") == 0 && line.find("USERNAME") != string::npos) {
            getline(file, line);
            break;
        }
    }
    
    while (getline(file, line)) {
        if (line.find("| ") == 0 && line.length() > 10) {
            Akun akun;
            size_t pos = 2;
            size_t nextPos;
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                string no = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                akun.username = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                akun.password = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                akun.role = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                akun.nama_lengkap = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" | ", pos);
            if (nextPos != string::npos) {
                akun.email = line.substr(pos, nextPos - pos);
                pos = nextPos + 3;
            }
            
            nextPos = line.find(" |", pos);
            if (nextPos != string::npos) {
                akun.tanggal_daftar = line.substr(pos, nextPos - pos);
            }
            
            akun.username.erase(akun.username.find_last_not_of(" ") + 1);
            akun.password.erase(akun.password.find_last_not_of(" ") + 1);
            akun.role.erase(akun.role.find_last_not_of(" ") + 1);
            akun.nama_lengkap.erase(akun.nama_lengkap.find_last_not_of(" ") + 1);
            akun.email.erase(akun.email.find_last_not_of(" ") + 1);
            akun.tanggal_daftar.erase(akun.tanggal_daftar.find_last_not_of(" ") + 1);
            
            if (!akun.username.empty()) {
                daftarAkun.push_back(akun);
            }
        }
    }
    
    file.close();
    return daftarAkun;
}

bool cekUsernameAda(const string& username) {
    vector<Akun> daftarAkun = bacaSemuaAkun();
    
    for (const auto& akun : daftarAkun) {
        if (akun.username == username) {
            return true;
        }
    }
    return false;
}

void simpanSemuaAkunKeFile(const vector<Akun>& daftarAkun) {
    ofstream file("akun.txt");
    
    file << "\n" << string(140, '=') << endl;
    file << "|" << setw(138) << setfill(' ') << "DATABASE AKUN PENGGUNA SISTEM KEUANGAN DESA" << "|" << endl;
    file << string(140, '=') << endl;
    file << "| " << left << setw(12) << "NO"
         << "| " << setw(15) << "USERNAME"
         << "| " << setw(18) << "PASSWORD"
         << "| " << setw(8) << "ROLE"
         << "| " << setw(25) << "NAMA LENGKAP"
         << "| " << setw(30) << "EMAIL"
         << "| " << setw(12) << "TGL DAFTAR" << " |" << endl;
    file << string(140, '-') << endl;
    
    for (size_t i = 0; i < daftarAkun.size(); i++) {
        const Akun& akun = daftarAkun[i];
        
        file << "| " << left << setw(12) << (i + 1)
             << "| " << setw(15) << potongString(akun.username, 15)
             << "| " << setw(18) << potongString(akun.password, 18)
             << "| " << setw(8) << akun.role
             << "| " << setw(25) << potongString(akun.nama_lengkap, 25)
             << "| " << setw(30) << potongString(akun.email, 30)
             << "| " << setw(12) << akun.tanggal_daftar << " |" << endl;
    }
    
    file << string(140, '=') << endl;
    
    int jumlahAdmin = 0, jumlahUser = 0;
    for (const auto& akun : daftarAkun) {
        if (akun.role == "admin") jumlahAdmin++;
        else jumlahUser++;
    }
    
    file << "\n" << string(60, ' ') << "STATISTIK AKUN" << endl;
    file << string(60, ' ') << string(25, '=') << endl;
    file << string(60, ' ') << "Total Akun    : " << daftarAkun.size() << endl;
    file << string(60, ' ') << "Admin         : " << jumlahAdmin << endl;
    file << string(60, ' ') << "User          : " << jumlahUser << endl;
    file << string(60, ' ') << "Terakhir Update: " << getTanggalSekarang() << endl;
    file << string(60, ' ') << string(25, '=') << endl;
    
    file.close();
}

bool validasiEmail(const string& email) {
    return email.find('@') != string::npos && email.find('.') != string::npos;
}

string inputPassword() {
    string password;
    char ch;
    bool tampilkan = false;

    cout << "Masukkan Password (Tekan TAB untuk tampil/sembunyi): ";

    while (true) {
        ch = _getch();

        if (ch == 13) { // Enter
            cout << endl;
            break;
        } else if (ch == 8) { // Backspace
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        } else if (ch == 9) { // TAB (toggle)
            tampilkan = !tampilkan;

            // Redraw password setelah toggle
            cout << "\rMasukkan Password (Tekan TAB untuk tampil/sembunyi): ";
            for (char c : password)
                cout << (tampilkan ? c : '*')<<flush;
        } else if (isprint(ch)) {
            password += ch;
            cout << (tampilkan ? ch : '*')<<flush;
        }
    }

    return password;
}

void registrasiAkun() {
    Akun akunBaru;
    char pilihan;
    
    cout << "\n" << string(50, '=') << endl;
    cout << setw(35) << "REGISTRASI AKUN BARU" << endl;
    cout << string(50, '=') << endl;
    
    do {
        cout << "Masukkan Username: ";
        cin.ignore();
        getline(cin, akunBaru.username);
        
        if (cekUsernameAda(akunBaru.username)) {
            cout << "Username sudah digunakan! Pilih username lain." << endl;
        }
    } while (cekUsernameAda(akunBaru.username));
    
    cout << "\nPilih Role:" << endl;
    cout << "1. Admin" << endl;
    cout << "2. User" << endl;
    cout << "Pilihan (1/2): ";
    cin >> pilihan;
    
    if (pilihan == '1') {
        akunBaru.role = "admin";
        akunBaru.password = generatePasswordAdmin();
        cout << "\nPassword admin telah di-generate otomatis!" << endl;
        cout << "Password Anda: " << akunBaru.password << endl;
        cout << "HARAP CATAT PASSWORD INI!" << endl;
    } else {
        akunBaru.role = "user";
        cout << "Masukkan Password: ";
        cin.ignore();
        akunBaru.password = inputPassword();
    }
    
    cout << "Masukkan Nama Lengkap: ";
    if (pilihan == '1') cin.ignore();
    getline(cin, akunBaru.nama_lengkap);
    
    do {
        cout << "Masukkan Email: ";
        getline(cin, akunBaru.email);
        
        if (!validasiEmail(akunBaru.email)) {
            cout << "Format email tidak valid! Masukkan email yang benar." << endl;
        }
    } while (!validasiEmail(akunBaru.email));
    
    akunBaru.tanggal_daftar = getTanggalSekarang();
    
    vector<Akun> daftarAkun = bacaSemuaAkun();
    daftarAkun.push_back(akunBaru);
    
    simpanSemuaAkunKeFile(daftarAkun);
    
    cout << "\n" << string(50, '=') << endl;
    cout << setw(35) << "REGISTRASI BERHASIL!" << endl;
    cout << string(50, '=') << endl;
    cout << "Username: " << akunBaru.username << endl;
    cout << "Role: " << akunBaru.role << endl;
    cout << "Nama: " << akunBaru.nama_lengkap << endl;
    cout << "Email: " << akunBaru.email << endl;
    cout << "Tanggal Daftar: " << akunBaru.tanggal_daftar << endl;
    cout << "Data telah disimpan ke akun.txt" << endl;
    cout << string(50, '=') << endl;
}

bool cekLoginAkun(const string& username, const string& password, string& role) {
    vector<Akun> daftarAkun = bacaSemuaAkun();
    
    for (const auto& akun : daftarAkun) {
        if (akun.username == username && akun.password == password) {
            role = akun.role;
            return true;
        }
    }
    return false;
}

void tampilkanRiwayatLogin() {
    ifstream file("log_login.txt");
    if (!file.is_open()) {
        cout << "Belum ada riwayat login.\n";
        return;
    }

    string line;
    int nomor = 1;
    cout << "\n" << string(80, '=') << endl;
    cout << "|" << setw(78) << left << "RIWAYAT LOGIN PENGGUNA SISTEM" << "|\n";
    cout << string(80, '=') << endl;
    cout << "| " << setw(4) << "No"
         << "| " << setw(15) << "Username"
         << "| " << setw(25) << "Nama Lengkap"
         << "| " << setw(10) << "Role"
         << "| " << setw(15) << "Tanggal" << "|\n";
    cout << string(80, '-') << endl;

    while (getline(file, line)) {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);

        if (p1 != string::npos && p2 != string::npos && p3 != string::npos) {
            string user = line.substr(0, p1);
            string nama = line.substr(p1 + 1, p2 - p1 - 1);
            string role = line.substr(p2 + 1, p3 - p2 - 1);
            string tanggal = line.substr(p3 + 1);

            cout << "| " << setw(4) << nomor++
                 << "| " << setw(15) << user
                 << "| " << setw(25) << nama
                 << "| " << setw(10) << role
                 << "| " << setw(15) << tanggal << "|\n";
        }
    }

    cout << string(80, '=') << endl;
    file.close();
}


void catatRiwayatLogin(const string& username) {
    vector<Akun> daftar = bacaSemuaAkun();
    ofstream file("log_login.txt", ios::app); // mode append
    if (file.is_open()) {
        for (const auto& akun : daftar) {
            if (akun.username == username) {
                file << akun.username << ";" 
                     << akun.nama_lengkap << ";" 
                     << akun.role << ";" 
                     << getTanggalSekarang() << endl;
                break;
            }
        }
        file.close();
    }
}

