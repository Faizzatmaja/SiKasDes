#include "transaksi.h"
#include <iostream>
#include <fstream>
#include <iomanip> 
#include <algorithm>

void simpanTransaksiSimple() {
    ofstream file("transaksi_simple.txt");
    if (file.is_open()) {
        Node* current = head;
        while (current) {
            file << current->data.jenis << ";"
            << current->data.jumlah << ";"
            << current->data.deskripsi << ";"
            << current->data.tanggal << ";"
            << current->data.id << endl;
            current = current->next;
        }
        file.close();
    }
}

void tambahTransaksiDLL(const Transaksi& t) {
    Node* baru = new Node{t, nullptr, nullptr};
    if (!head) {
        head = tail = baru;
    } else {
        tail->next = baru;
        baru->prev = tail;
        tail = baru;
    }
}

int generateTransactionID() {
    static int lastID = 0;
    return ++lastID;
}

void tambahTransaksiDenganID(const Transaksi& t) {
    Node* baru = new Node;
    baru->data = t;
    baru->data.id = generateTransactionID(); // Generate ID otomatis
    baru->prev = nullptr;
    baru->next = nullptr;
    
    if (!head) {
        head = tail = baru;
    } else {
        tail->next = baru;
        baru->prev = tail;
        tail = baru;
    }
}

void tampilkanTransaksiEdit() {
    if (!head) {
        cout << "Tidak ada transaksi yang tersimpan.\n";
        return;
    }
    
    cout << "\n=== DAFTAR SEMUA TRANSAKSI ===" << endl;
    cout << "+----+-----------+-------------+----------------+-----------------------------+" << endl;
    cout << "| No | Tanggal   | Jenis       | Jumlah         | Deskripsi                   |" << endl;
    cout << "+----+-----------+-------------+----------------+-----------------------------+" << endl;
    
    Node* current = head;
    int i = 1;
    long double totalPemasukan = 0;
    long double totalPengeluaran = 0;
    
    while (current) {
        cout << "| " << setw(2) << i << " | " 
             << setw(9) << current->data.tanggal << " | "
             << setw(11) << current->data.jenis << " | "
             << "Rp " << setw(10) << fixed << setprecision(0) << current->data.jumlah << " | "
             << setw(27) << left << current->data.deskripsi.substr(0, 27) << right << " |" << endl;
        
        // Hitung total untuk ringkasan
        if (current->data.jenis == "Pemasukan") {
            totalPemasukan += current->data.jumlah;
        } else if (current->data.jenis == "Pengeluaran") {
            totalPengeluaran += current->data.jumlah;
        }
        
        current = current->next;
        i++;
    }
    
    cout << "+----+-----------+-------------+----------------+-----------------------------+" << endl;
}

void tampilkanTransaksi(long double &pemasukan, long double &pengeluaran) {
    Node* current = head;
    int iPemasukan = 1, iPengeluaran = 1;
    
    // TABEL PEMASUKAN
    cout << "\n" << string(95, '=') << endl;
    cout << "|" << setw(93) << setfill(' ') << "DAFTAR TRANSAKSI PEMASUKAN" << "|" << endl;
    cout << string(95, '=') << endl;
    cout << "| " << left << setw(3) << "NO"
         << "| " << setw(12) << "JENIS"
         << "| " << right << setw(15) << "JUMLAH (Rp)"
         << " | " << left << setw(35) << "DESKRIPSI"
         << "| " << setw(12) << "TANGGAL" << " |" << endl;
    cout << string(95, '-') << endl;
    
    // Data transaksi pemasukan
    current = head;
    bool adaPemasukan = false;
    while (current) {
        if (current->data.jenis == "Pemasukan") {
            adaPemasukan = true;
            string deskripsi = current->data.deskripsi;
            if (deskripsi.length() > 33) {
                deskripsi = deskripsi.substr(0, 30) + "...";
            }
            
            cout << "| " << left << setw(3) << iPemasukan++
                 << "| " << setw(12) << current->data.jenis
                 << "| " << right << setw(15) << fixed << setprecision(0) << current->data.jumlah
                 << " | " << left << setw(35) << deskripsi
                 << "| " << setw(12) << current->data.tanggal << " |" << endl;
        }
        current = current->next;
    }
    
    if (!adaPemasukan) {
        cout << "| " << setw(91) << "Tidak ada data pemasukan" << " |" << endl;
    }
    cout << string(95, '=') << endl;
    
    // TABEL PENGELUARAN
    cout << "\n" << string(95, '=') << endl;
    cout << "|" << setw(93) << setfill(' ') << "DAFTAR TRANSAKSI PENGELUARAN" << "|" << endl;
    cout << string(95, '=') << endl;
    cout << "| " << left << setw(3) << "NO"
         << "| " << setw(12) << "JENIS"
         << "| " << right << setw(15) << "JUMLAH (Rp)"
         << " | " << left << setw(35) << "DESKRIPSI"
         << "| " << setw(12) << "TANGGAL" << " |" << endl;
    cout << string(95, '-') << endl;
    
    // Data transaksi pengeluaran
    current = head;
    bool adaPengeluaran = false;
    while (current) {
        if (current->data.jenis == "Pengeluaran") {
            adaPengeluaran = true;
            string deskripsi = current->data.deskripsi;
            if (deskripsi.length() > 33) {
                deskripsi = deskripsi.substr(0, 30) + "...";
            }
            
            cout << "| " << left << setw(3) << iPengeluaran++
                 << "| " << setw(12) << current->data.jenis
                 << "| " << right << setw(15) << fixed << setprecision(0) << current->data.jumlah
                 << " | " << left << setw(35) << deskripsi
                 << "| " << setw(12) << current->data.tanggal << " |" << endl;
        }
        current = current->next;
    }
    
    if (!adaPengeluaran) {
        cout << "| " << setw(91) << "Tidak ada data pengeluaran" << " |" << endl;
    }
    cout << string(95, '=') << endl;
    
    // INFORMASI SALDO (Format rata kanan bawah tanpa tabel)
    long double saldo = pemasukan - pengeluaran;
    string statusSaldo = (saldo >= 0) ? "SURPLUS" : "DEFISIT";
    
    cout << "\n" << string(60, ' ') << "INFORMASI SALDO DESA" << endl;
    cout << string(60, ' ') << string(35, '=') << endl;
    cout << string(60, ' ') << "Total Pemasukan  : Rp " << right << setw(12) << fixed << setprecision(0) << pemasukan << endl;
    cout << string(60, ' ') << "Total Pengeluaran: Rp " << right << setw(12) << fixed << setprecision(0) << pengeluaran << endl;
    cout << string(60, ' ') << string(35, '-') << endl;
    cout << string(60, ' ') << "Saldo Akhir      : Rp " << right << setw(12) << fixed << setprecision(0) << saldo << endl;
    cout << string(60, ' ') << "Status           : " << left << setw(12) << statusSaldo << endl;
    cout << string(60, ' ') << string(35, '=') << endl;
}

void simpanSemuaTransaksiKeFile() {
    // Simpan format tabel untuk tampilan
    ofstream file("transaksi.txt", ios::trunc);
    if (file.is_open()) {
        // Header tabel
        file << "===================================================================================\n";
        file << "| NO |   JENIS    |    JUMLAH    |           DESKRIPSI           |     TANGGAL    |\n";
        file << "===================================================================================\n";
        
        Node* current = head;
        int nomor = 1;
        while (current) {
            // Format setiap baris dengan lebar kolom yang tetap
            file << "| " << right << setw(2) << nomor
                 << " | " << left << setw(10) << current->data.jenis
                 << " | " << right << setw(12) << current->data.jumlah
                 << " | " << left << setw(29) << current->data.deskripsi
                 << " | " << left << setw(14) << current->data.tanggal
                 << " |\n";
            current = current->next;
            nomor++;
        }
        
        // Footer tabel
        file << "===================================================================================\n";
        file.close();
        cout << "Data transaksi berhasil disimpan dalam format tabel ke transaksi.txt\n";
    } else {
        cout << "Gagal membuka file transaksi.txt\n";
    }
    
    // Juga simpan format sederhana untuk loading
    simpanTransaksiSimple();
}

void cetakLaporanKeuangan() {
    ofstream file("laporan_keuangan.txt");
    if (file.is_open()) {
        Node* current = head;
        int i = 1;
        file << "LAPORAN KEUANGAN DESA\n";
        while (current) {
            file << i++ << ". [" << current->data.jenis << "] "
                 << current->data.deskripsi << " - Rp" 
                 << current->data.jumlah << " || "
                 <<current->data.tanggal<< endl;
            current = current->next;
        }
        file.close();
        cout << "Laporan berhasil disimpan ke laporan_keuangan.txt\n";
    } else {
        cout << "Gagal membuat laporan.\n";
    }
}

void muatTransaksiDariFileDLL(long double &pemasukan, long double &pengeluaran) {
    ifstream file("transaksi_simple.txt");
    if (file.is_open()) {
        string line, jenis, deskripsi;
        int tanggal;
        long double jumlah;
        
        while (getline(file, line)) {
            size_t p1 = line.find(';');
            size_t p2 = line.find(';', p1 + 1);
            size_t p3 = line.find(';', p2 + 1);
            size_t p4 = line.find(';', p3 + 1);
            if (p1 != string::npos && p2 != string::npos && p3 != string::npos && p4 != string::npos) {
                jenis = line.substr(0, p1);
                jumlah = stold(line.substr(p1 + 1, p2 - p1 - 1));
                deskripsi = line.substr(p2 + 1, p3 - p2 - 1);
                tanggal = stoi(line.substr(p3 + 1, p4 - p3 - 1));
                int id = stoi(line.substr(p4 + 1));

                Transaksi t = {jenis, jumlah, deskripsi, tanggal, id};
                tambahTransaksiDLL(t);

                
                if (jenis == "Pemasukan") pemasukan += jumlah;
                else if (jenis == "Pengeluaran") pengeluaran += jumlah;
            }
        }
        file.close();
    }
}

void hapusTransaksiBerdasarkanID(long double &pemasukan, long double &pengeluaran) {
    if (!head) {
        cout << "Tidak ada transaksi yang bisa dihapus.\n";
        return;
    }
    
    // Tampilkan daftar transaksi dalam format tabel
    cout << "\n=== DAFTAR TRANSAKSI ===" << endl;
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    cout << "| No | Tanggal   | Jenis       | Jumlah         | Deskripsi          |" << endl;
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    
    Node* temp = head;
    int nomor = 1;
    while (temp) {
        cout << "| " << setw(2) << nomor << " | " 
             << setw(9) << temp->data.tanggal << " | "
             << setw(11) << temp->data.jenis << " | "
             << "Rp " << setw(10) << fixed << setprecision(0) << temp->data.jumlah << " | "
             << setw(18) << left << temp->data.deskripsi.substr(0, 18) << right << " |" << endl;
        temp = temp->next;
        nomor++;
    }
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    
    int idHapus;
    cout << "\nMasukkan nomor transaksi yang ingin dihapus: ";
    cin >> idHapus;
    
    // Validasi input
    if (idHapus < 1 || idHapus >= nomor) {
        cout << "Nomor transaksi tidak valid!\n";
        return;
    }
    
    // Cari node yang akan dihapus
    Node* nodeHapus = head;
    for (int i = 1; i < idHapus; i++) {
        nodeHapus = nodeHapus->next;
    }
    
    // Simpan data transaksi yang akan dihapus untuk konfirmasi
    Transaksi t = nodeHapus->data;
    
    // Tampilkan konfirmasi dalam format tabel
    cout << "\n=== KONFIRMASI PENGHAPUSAN ===" << endl;
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    cout << "| No | Tanggal   | Jenis       | Jumlah         | Deskripsi          |" << endl;
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    cout << "| " << setw(2) << idHapus << " | " 
         << setw(9) << t.tanggal << " | "
         << setw(11) << t.jenis << " | "
         << "Rp " << setw(10) << fixed << setprecision(0) << t.jumlah << " | "
         << setw(18) << left << t.deskripsi.substr(0, 18) << right << " |" << endl;
    cout << "+----+-----------+-------------+----------------+--------------------+" << endl;
    
    char konfirmasi;
    cout << "Apakah Anda yakin ingin menghapus transaksi ini? (y/n): ";
    cin >> konfirmasi;
    
    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }
    
    // Update pemasukan/pengeluaran
    if (t.jenis == "Pemasukan") {
        pemasukan -= t.jumlah;
    } else if (t.jenis == "Pengeluaran") {
        pengeluaran -= t.jumlah;
    }
    
    // Hapus node dari linked list
    if (nodeHapus->prev) {
        nodeHapus->prev->next = nodeHapus->next;
    } else {
        // Node yang dihapus adalah head
        head = nodeHapus->next;
    }
    
    if (nodeHapus->next) {
        nodeHapus->next->prev = nodeHapus->prev;
    } else {
        // Node yang dihapus adalah tail
        tail = nodeHapus->prev;
    }
    
    delete nodeHapus;
    simpanSemuaTransaksiKeFile();
    
    cout << "\n✓ Transaksi nomor " << idHapus << " berhasil dihapus!\n";
}

void hapusTransaksiTerakhir(long double &pemasukan, long double &pengeluaran) {
    if (!tail) {
        cout << "Tidak ada transaksi yang bisa dihapus.\n";
        return;
    }
    
    Transaksi t = tail->data;
    if (t.jenis == "Pemasukan") pemasukan -= t.jumlah;
    else if (t.jenis == "Pengeluaran") pengeluaran -= t.jumlah;
    
    Node* hapus = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    
    delete hapus;
    simpanSemuaTransaksiKeFile();
    cout << "Transaksi terakhir berhasil dihapus.\n";
}

void tampilkanSemuaTransaksiDenganNomor() {
    Node* current = head;
    int nomor = 1;
    
    if (!current) {
        cout << "Tidak ada transaksi yang tersimpan.\n";
        return;
    }
    
    cout << "\n" << string(100, '=') << endl;
    cout << "|" << setw(98) << setfill(' ') << "DAFTAR SEMUA TRANSAKSI" << "|" << endl;
    cout << string(100, '=') << endl;
    cout << "| " << left << setw(5) << "NO"
         << "| " << setw(8) << "ID"
         << "| " << setw(12) << "JENIS"
         << "| " << right << setw(15) << "JUMLAH (Rp)"
         << " | " << left << setw(30) << "DESKRIPSI"
         << "| " << setw(12) << "TANGGAL" << " |" << endl;
    cout << string(100, '-') << endl;
    
    while (current) {
        string deskripsi = current->data.deskripsi;
        if (deskripsi.length() > 28) {
            deskripsi = deskripsi.substr(0, 25) + "...";
        }
        
        cout << "| " << left << setw(5) << nomor
             << "| " << setw(8) << current->data.id
             << "| " << setw(12) << current->data.jenis
             << "| " << right << setw(15) << fixed << setprecision(0) << current->data.jumlah
             << " | " << left << setw(30) << deskripsi
             << "| " << setw(12) << current->data.tanggal << " |" << endl;
        
        current = current->next;
        nomor++;
    }
    cout << string(100, '=') << endl;
}

void searchmenu() {
    int pilihan;
    cout << "1. Cari berdasarkan nomor urut" << endl;
    cout << "2. Cari berdasarkan ID transaksi" << endl;
    cout << "3. Cari berdasarkan deskripsi" << endl;
    cout << "4. Cari berdasarkan jenis (Pemasukan/Pengeluaran)" << endl;
    cout << "5. Cari berdasarkan tanggal (DDMMYYYY)" << endl;
    cout << "6. Cari berdasarkan rentang jumlah" << endl;
    cout << "7. Keluar" << endl;
    cout << "Pilih jenis pencarian (1-7): ";
    cin >> pilihan;
    cin.ignore();

    string keyword;

    switch (pilihan) {
        case 1:
            cout << "Masukkan nomor urut transaksi: ";
            getline(cin, keyword);
            cariTransaksi(keyword, "nomor");
            break;
        case 2:
            cout << "Masukkan ID transaksi: ";
            getline(cin, keyword);
            cariTransaksi(keyword, "id");
            break;
        case 3:
            cout << "Masukkan kata kunci deskripsi: ";
            getline(cin, keyword);
            cariTransaksi(keyword, "deskripsi");
            break;
        case 4:
            cout << "Masukkan jenis (Pemasukan/Pengeluaran): ";
            getline(cin, keyword);
            cariTransaksi(keyword, "jenis");
            break;
        case 5:
            cout << "Masukkan tanggal (DDMMYYYY): ";
            getline(cin, keyword);
            cariTransaksi(keyword, "tanggal");
            break;
        case 6: {
            long double minJumlah, maxJumlah;
            cout << "Masukkan jumlah minimum: ";
            cin >> minJumlah;
            cout << "Masukkan jumlah maksimum: ";
            cin >> maxJumlah;

            Node* current = head;
            bool ditemukan = false;
            int nomor = 1;

            cout << "\n" << string(100, '=') << endl;
            cout << "TRANSAKSI DENGAN JUMLAH Rp " << minJumlah << " - Rp " << maxJumlah << endl;
            cout << string(100, '-') << endl;
            cout << "| " << left << setw(5) << "NO"
                 << "| " << setw(8) << "ID"
                 << "| " << setw(12) << "JENIS"
                 << "| " << right << setw(15) << "JUMLAH (Rp)"
                 << " | " << left << setw(30) << "DESKRIPSI"
                 << "| " << setw(12) << "TANGGAL" << " |" << endl;
            cout << string(100, '-') << endl;

            while (current) {
                if (current->data.jumlah >= minJumlah && current->data.jumlah <= maxJumlah) {
                    string deskripsi = current->data.deskripsi;
                    if (deskripsi.length() > 28)
                        deskripsi = deskripsi.substr(0, 25) + "...";

                    cout << "| " << left << setw(5) << nomor
                         << "| " << setw(8) << current->data.id
                         << "| " << setw(12) << current->data.jenis
                         << "| " << right << setw(15) << fixed << setprecision(0) << current->data.jumlah
                         << " | " << left << setw(30) << deskripsi
                         << "| " << setw(12) << current->data.tanggal << " |" << endl;

                    ditemukan = true;
                }
                current = current->next;
                nomor++;
            }

            if (!ditemukan) {
                cout << "Tidak ada transaksi dalam rentang jumlah tersebut." << endl;
            }
            cout << string(100, '=') << endl;
            break;
        }
        case 7:
            break;
        default:
            cout << "Pilihan tidak valid!" << endl;
    }
}

void cetakLaporanUser() {
    ofstream file("laporan_user.txt");
    if (file.is_open()) {
        Node* current = head;
        int i = 1;
        file << "LAPORAN KEUANGAN UNTUK USER\n\n";
        file << left << setw(5) << "No" 
             << setw(15) << "Jenis"
             << setw(20) << "Jumlah (Rp)"
             << setw(40) << "Deskripsi"
             << setw(12) << "Tanggal" << endl;
        file << string(95, '-') << endl;

        while (current) {
            file << left << setw(5) << i++
                 << setw(15) << current->data.jenis
                 << setw(20) << fixed << setprecision(0) << current->data.jumlah
                 << setw(40) << current->data.deskripsi
                 << setw(12) << current->data.tanggal << endl;
            current = current->next;
        }
        file.close();
        cout << "Laporan berhasil disimpan ke 'laporan_user.txt'\n";
    } else {
        cout << "Gagal membuat laporan.\n";
    }
}

void tampilkanStatistikKeuangan(long double pemasukan, long double pengeluaran) {
    long double total = pemasukan + pengeluaran;
    if (total == 0) {
        cout << "Belum ada data transaksi.\n";
        return;
    }

    int barLength = 30;
    int barPemasukan = static_cast<int>((pemasukan / total) * barLength);
    int barPengeluaran = static_cast<int>((pengeluaran / total) * barLength);

    cout << "\nSTATISTIK KEUANGAN VISUAL\n";

    cout << "Pemasukan   : ";
    cout << "\033[1;32m"; // Warna hijau
    for (int i = 0; i < barPemasukan; i++) cout << "+";
    cout << "\033[0m"; // Reset warna
    cout << " (" << fixed << setprecision(0) << (pemasukan / total) * 100 << "%)\n";

    cout << "Pengeluaran : ";
    cout << "\033[1;31m"; // Warna merah
    for (int i = 0; i < barPengeluaran; i++) cout << "-";
    cout << "\033[0m";
    cout << " (" << fixed << setprecision(0) << (pengeluaran / total) * 100 << "%)\n";
}

void cariTransaksi(const string& keyword, const string& mode) {
    Node* current = head;
    bool ditemukan = false;
    int nomor = 1;

    cout << "\nHasil Pencarian Transaksi\n";
    cout << string(100, '=') << endl;
    cout << "| " << left << setw(5) << "NO"
         << "| " << setw(8) << "ID"
         << "| " << setw(12) << "JENIS"
         << "| " << right << setw(15) << "JUMLAH (Rp)"
         << " | " << left << setw(30) << "DESKRIPSI"
         << "| " << setw(12) << "TANGGAL" << " |" << endl;
    cout << string(100, '-') << endl;

    while (current) {
        bool cocok = false;

        if (mode == "nomor") {
            cocok = (to_string(nomor) == keyword);
        } else if (mode == "id") {
            cocok = (to_string(current->data.id) == keyword);  // ✅ Cocokkan ID!
        } else if (mode == "jenis") {
            cocok = (current->data.jenis == keyword);
        } else if (mode == "tanggal") {
            cocok = (to_string(current->data.tanggal) == keyword);
        } else if (mode == "deskripsi") {
            cocok = (current->data.deskripsi.find(keyword) != string::npos);
        }

        if (cocok) {
            string deskripsi = current->data.deskripsi;
            if (deskripsi.length() > 28)
                deskripsi = deskripsi.substr(0, 25) + "...";

            cout << "| " << left << setw(5) << nomor
                 << "| " << setw(8) << current->data.id
                 << "| " << setw(12) << current->data.jenis
                 << "| " << right << setw(15) << fixed << setprecision(0) << current->data.jumlah
                 << " | " << left << setw(30) << deskripsi
                 << "| " << setw(12) << current->data.tanggal << " |" << endl;

            ditemukan = true;
        }

        current = current->next;
        nomor++;
    }

    if (!ditemukan) {
        cout << "Transaksi tidak ditemukan.\n";
    }

    cout << string(100, '=') << endl;
}

void hitungUlangTotal(long double &pemasukan, long double &pengeluaran) {
    pemasukan = 0;
    pengeluaran = 0;
    Node* current = head;
    while (current) {
        if (current->data.jenis == "Pemasukan") {
            pemasukan += current->data.jumlah;
        } else if (current->data.jenis == "Pengeluaran") {
            pengeluaran += current->data.jumlah;
        }
        current = current->next;
    }
}

void editTransaksi(int index,long double &pemasukan,long double &pengeluaran) {
    Node* current = head;
    int i = 1;
    while (current && i < index) {
        current = current->next;
        i++;
    }
    if (!current) {
        cout << "Transaksi tidak ditemukan.\n";
        return;
    }
    cout << "Deskripsi baru: ";
    getline(cin, current->data.deskripsi);
    cout << "Jumlah baru: ";
    cin >> current->data.jumlah;
    cin.ignore();
    simpanSemuaTransaksiKeFile();
    hitungUlangTotal(pemasukan, pengeluaran);
    cout << "Transaksi berhasil diubah.\n";
} 

void urutkanTransaksi() {
    if (!head) {
        cout << "Belum ada data transaksi.\n";
        return;
    }

    vector<Transaksi> daftar;
    Node* current = head;
    while (current) {
        daftar.push_back(current->data);
        current = current->next;
    }

    int pilihan;
    cout << "\n=== MENU URUTKAN TRANSAKSI ===\n";
    cout << "1. Urutkan berdasarkan Jumlah (Terbesar ke Terkecil)\n";
    cout << "2. Urutkan berdasarkan Jumlah (Terkecil ke Terbesar)\n";
    cout << "3. Urutkan berdasarkan Tanggal (Terbaru ke Terlama)\n";
    cout << "4. Urutkan berdasarkan Tanggal (Terlama ke Terbaru)\n";
    cout << "5. Urutkan berdasarkan Jenis Transaksi (A-Z)\n";
    cout << "Pilih: ";
    cin >> pilihan;

    switch (pilihan) {
        case 1:
            sort(daftar.begin(), daftar.end(), [](const Transaksi& a, const Transaksi& b) {
                return a.jumlah > b.jumlah;
            });
            break;
        case 2:
            sort(daftar.begin(), daftar.end(), [](const Transaksi& a, const Transaksi& b) {
                return a.jumlah < b.jumlah;
            });
            break;
        case 3:
            sort(daftar.begin(), daftar.end(), [](const Transaksi& a, const Transaksi& b) {
                return a.tanggal > b.tanggal;
            });
            break;
        case 4:
            sort(daftar.begin(), daftar.end(), [](const Transaksi& a, const Transaksi& b) {
                return a.tanggal < b.tanggal;
            });
            break;
        case 5:
            sort(daftar.begin(), daftar.end(), [](const Transaksi& a, const Transaksi& b) {
                return a.jenis < b.jenis;
            });
            break;
        default:
            cout << "Pilihan tidak valid.\n";
            return;
    }

    cout << "\n" << string(100, '=') << endl;
    cout << "|" << setw(98) << left << "DAFTAR TRANSAKSI TERURUT" << "|\n";
    cout << string(100, '=') << endl;
    cout << "| " << left << setw(5) << "No"
         << "| " << setw(8) << "ID"
         << "| " << setw(12) << "JENIS"
         << "| " << right << setw(15) << "JUMLAH (Rp)"
         << " | " << left << setw(30) << "DESKRIPSI"
         << "| " << setw(12) << "TANGGAL" << " |\n";
    cout << string(100, '-') << endl;

    for (size_t i = 0; i < daftar.size(); ++i) {
        string deskripsi = daftar[i].deskripsi;
        if (deskripsi.length() > 28)
            deskripsi = deskripsi.substr(0, 25) + "...";

        cout << "| " << left << setw(5) << (i + 1)
             << "| " << setw(8) << daftar[i].id
             << "| " << setw(12) << daftar[i].jenis
             << "| " << right << setw(15) << fixed << setprecision(0) << daftar[i].jumlah
             << " | " << left << setw(30) << deskripsi
             << "| " << setw(12) << daftar[i].tanggal << " |\n";
    }

    cout << string(100, '=') << endl;
}
