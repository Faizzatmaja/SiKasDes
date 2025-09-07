#include "utils.h"
#include "structures.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Node* head = nullptr;
Node* tail = nullptr;
stack<string> historyLogin;
vector<Desa> dataDesas;
vector<Akun> daftarAkun;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.ignore();
    cin.get();
}

