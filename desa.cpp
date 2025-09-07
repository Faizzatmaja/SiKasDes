#include "desa.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <iomanip>


// Fungsi untuk menampilkan data desa dalam format tabel
void tampilkanDataDesaKonsol() {
    if (dataDesas.empty()) {
        cout << "Belum ada data desa yang tersimpan.\n";
        return;
    }

    cout << "\n" << string(120, '=') << endl;
    cout << "|" << setw(118) << setfill(' ') << "DATA DESA TERDAFTAR" << "|" << endl;
    cout << string(120, '=') << endl;
    
    // Header tabel
    cout << "| " << left << setw(3) << "No" 
         << "| " << setw(15) << "Nama Desa" 
         << "| " << setw(6) << "Tahun" 
         << "| " << setw(20) << "Penanggung Jawab" 
         << "| " << setw(25) << "Kebutuhan" 
         << "| " << setw(35) << "Tujuan Dana" << " |" << endl;
    cout << string(120, '-') << endl;
    
    // Data
    for (size_t i = 0; i < dataDesas.size(); i++) {
        string kebutuhan = dataDesas[i].kebutuhan;
        string tujuanDana = dataDesas[i].tujuandana;
        
        // Potong string jika terlalu panjang
        if (kebutuhan.length() > 23) kebutuhan = kebutuhan.substr(0, 20) + "...";
        if (tujuanDana.length() > 33) tujuanDana = tujuanDana.substr(0, 30) + "...";
        
        cout << "| " << left << setw(3) << (i + 1)
             << "| " << setw(15) << dataDesas[i].lokasi
             << "| " << setw(6) << dataDesas[i].tahunAnggaran
             << "| " << setw(20) << dataDesas[i].penanggungJawab
             << "| " << setw(25) << kebutuhan
             << "| " << setw(35) << tujuanDana << " |" << endl;
    }
    cout << string(120, '=') << endl;
}

// Fungsi untuk menyimpan data desa ke file dalam format tabel
void simpanDataDesaKeFile() {
    ofstream file("data_desa.txt");
    if (!file.is_open()) {
        cout << "Gagal membuka file data_desa.txt untuk penulisan.\n";
        return;
    }

    file << string(120, '=') << endl;
    file << "|" << setw(118) << setfill(' ') << "DATA DESA TERDAFTAR" << "|" << endl;
    file << string(120, '=') << endl;
    
    // Header tabel
    file << "| " << left << setw(3) << "No" 
         << "| " << setw(15) << "Nama Desa" 
         << "| " << setw(6) << "Tahun" 
         << "| " << setw(20) << "Penanggung Jawab" 
         << "| " << setw(25) << "Kebutuhan" 
         << "| " << setw(35) << "Tujuan Dana" << " |" << endl;
    file << string(120, '-') << endl;
    
    // Data
    for (size_t i = 0; i < dataDesas.size(); i++) {
        string kebutuhan = dataDesas[i].kebutuhan;
        string tujuanDana = dataDesas[i].tujuandana;
        
        // Potong string jika terlalu panjang untuk tampilan tabel
        if (kebutuhan.length() > 23) kebutuhan = kebutuhan.substr(0, 20) + "...";
        if (tujuanDana.length() > 33) tujuanDana = tujuanDana.substr(0, 30) + "...";
        
        file << "| " << left << setw(3) << (i + 1)
             << "| " << setw(15) << dataDesas[i].lokasi
             << "| " << setw(6) << dataDesas[i].tahunAnggaran
             << "| " << setw(20) << dataDesas[i].penanggungJawab
             << "| " << setw(25) << kebutuhan
             << "| " << setw(35) << tujuanDana << " |" << endl;
    }
    file << string(120, '=') << endl;
    
    // Tambahan: Detail lengkap setiap desa
    file << "\n\nDETAIL LENGKAP DATA DESA:\n";
    file << string(80, '=') << endl;
    
    for (size_t i = 0; i < dataDesas.size(); i++) {
        file << "\nDESA #" << (i + 1) << endl;
        file << string(40, '-') << endl;
        file << "Nama Desa         : " << dataDesas[i].lokasi << endl;
        file << "Tahun Anggaran    : " << dataDesas[i].tahunAnggaran << endl;
        file << "Penanggung Jawab  : " << dataDesas[i].penanggungJawab << endl;
        file << "Kebutuhan         : " << dataDesas[i].kebutuhan << endl;
        file << "Tujuan Dana       : " << dataDesas[i].tujuandana << endl;
        file << string(40, '-') << endl;
    }
    
    file.close();
    cout << "Data desa berhasil disimpan ke file 'data_desa.txt'\n";
}

// Fungsi untuk memuat data desa dari file
void muatDataDesaDariFile() {
    ifstream file("data_desa_simple.txt");
    if (!file.is_open()) {
        return; // File belum ada, tidak masalah
    }

    string line;
    while (getline(file, line)) {
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);
        size_t p4 = line.find(';', p3 + 1);
        
        if (p1 != string::npos && p2 != string::npos && p3 != string::npos && p4 != string::npos) {
            Desa desa;
            desa.lokasi = line.substr(0, p1);
            desa.tahunAnggaran = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            desa.penanggungJawab = line.substr(p2 + 1, p3 - p2 - 1);
            desa.kebutuhan = line.substr(p3 + 1, p4 - p3 - 1);
            desa.tujuandana = line.substr(p4 + 1);
            dataDesas.push_back(desa);
        }
    }
    file.close();
}

// Fungsi untuk menyimpan data desa dalam format sederhana untuk loading
void simpanDataDesaSimple() {
    ofstream file("data_desa_simple.txt");
    if (!file.is_open()) {
        return;
    }

    for (const auto& desa : dataDesas) {
        file << desa.lokasi << ";" 
             << desa.tahunAnggaran << ";" 
             << desa.penanggungJawab << ";" 
             << desa.kebutuhan << ";" 
             << desa.tujuandana << endl;
    }
    file.close();
}

// Fungsi untuk input data desa (bisa multiple)
void inputDataDesa() {
    char lanjut;
    do {
        Desa desaBaru;
        cout << "\n=== INPUT DATA DESA BARU ===\n";
        cout << "Masukkan Nama Desa: ";
        getline(cin, desaBaru.lokasi);

        cout << "Masukkan Tahun Anggaran: ";
        cin >> desaBaru.tahunAnggaran;
        cin.ignore();

        cout << "Masukkan Nama Penanggung Jawab: ";
        getline(cin, desaBaru.penanggungJawab);

        cout << "Masukkan Kebutuhan Desa: ";
        getline(cin, desaBaru.kebutuhan);

        cout << "Masukkan Tujuan Penggunaan Dana: ";
        getline(cin, desaBaru.tujuandana);

        dataDesas.push_back(desaBaru);
        cout << "\nData desa berhasil ditambahkan!\n";

        cout << "\nApakah ingin menambah data desa lagi? (y/n): ";
        cin >> lanjut;
        cin.ignore();
        
    } while (lanjut == 'y' || lanjut == 'Y');

    // Simpan ke file setelah selesai input
    simpanDataDesaKeFile();
    simpanDataDesaSimple();
    
    cout << "\nTotal data desa tersimpan: " << dataDesas.size() << endl;
}