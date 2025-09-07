#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <vector>
#include <stack>
using namespace std;

// Struktur data

struct Akun {
    string username;
    string password;
    string role;        // "admin" atau "user"
    string nama_lengkap;
    string email;
    string tanggal_daftar;
};

struct Desa {
    string kebutuhan;
    string tujuandana;
    string lokasi;
    string penanggungJawab;
    int tahunAnggaran;
};

struct Transaksi {
    string jenis;
    long double jumlah;
    string deskripsi;
    int tanggal;
    int id;
};

struct Node {
    Transaksi data;
    Node* prev;
    Node* next;
};

// Global variables declarations
extern Node* head;
extern Node* tail;
extern stack<string> historyLogin;
extern vector<Desa> dataDesas;

#endif