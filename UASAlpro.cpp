#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <fstream>
#include <vector>
#include <sstream>
#include <limits>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
#ifdef _WIN32
    system("pause");
#else
    cout << "\nTekan Enter untuk melanjutkan...";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}

struct Barang {
    int    id;
    string kategori;
    string nama;
    int    harga;
    int    stok;
    int    tipeUkuran;
};

struct Keranjang {
    int    id;
    string nama;
    string ukuran;
    int    harga;
    int    jumlah;
    int    subtotal;
};

struct ItemPesanan {
    string nama;
    string ukuran;
    int    harga;
    int    jumlah;
    int    subtotal;
};

struct Riwayat {
    string idTransaksi;
    string waktu;
    string usernameKasir;
    string namaPelanggan;
    string metodeBayar;
    vector<ItemPesanan> items;
    long long totalBelanja;
    long long tunai;
    long long kembalian;
};

vector<Barang>   katalog;
vector<Keranjang> keranjangUser;
vector<Riwayat>  daftarRiwayat;

const string FILE_KATALOG  = "data_katalog.txt";
const string FILE_RIWAYAT  = "data_riwayat.txt";

// ================= DAFTAR KASIR TERDAFTAR =================
vector<string> daftarKasir = {
    "Fabian",
    "Abyan",
    "Rafael",
    "Royhan"
};

// ================= LOGIN KASIR =================
bool loginKasir(string &loggedInUser) {
    int percobaan = 3;

    while (percobaan > 0) {
        clearScreen();

        cout << "====================================\n";
        cout << "      LOGIN KASIR CLOTHIFY\n";
        cout << "====================================\n";
        cout << "Masukkan Nama Kasir: ";

        getline(cin, loggedInUser);

        bool ditemukan = false;

        // Linear Search
        for (auto nama : daftarKasir) {
            if (loggedInUser == nama) {
                ditemukan = true;
                break;
            }
        }

        if (ditemukan) {
            cout << "\n[SUKSES] Login berhasil.\n";
            cout << "Selamat datang " << loggedInUser << "!\n";
            pauseScreen();
            return true;
        }

        percobaan--;

        cout << "\n[AKSES DITOLAK]\n";
        cout << "Nama kasir tidak terdaftar!\n";
        cout << "Sisa percobaan login: "
             << percobaan << "\n";

        pauseScreen();
    }

    cout << "\n====================================\n";
    cout << "LOGIN GAGAL 3 KALI!\n";
    cout << "Program ditutup.\n";
    cout << "====================================\n";

    return false;
}

static int safeStoi(const string &s) {
    try { return s.empty() ? 0 : stoi(s); } catch (...) { return 0; }
}
static long long safeStoll(const string &s) {
    try { return s.empty() ? 0LL : stoll(s); } catch (...) { return 0LL; }
}

//FILE I/O (TULIS & BACA DATA)
void simpanKatalog() {
    ofstream f(FILE_KATALOG);
    if (!f) return;
    for (auto &b : katalog)
        f << b.id << "|" << b.kategori << "|" << b.nama << "|"
          << b.harga << "|" << b.stok << "|" << b.tipeUkuran << "\n";
}

void muatKatalog() {
    ifstream f(FILE_KATALOG);
    if (!f) {
        katalog = {
            {101,"ATASAN","Kaos Polos Cotton",85000,50,1},
            {102,"ATASAN","Hoodie Oversize",250000,20,1},
            {103,"ATASAN","Kemeja Flanel",185000,15,1},
            {104,"ATASAN","Jaket Denim",375000,10,1},
            {201,"BAWAHAN","Celana Jeans Slimfit",350000,25,1},
            {202,"BAWAHAN","Celana Cargo",275000,15,1},
            {203,"BAWAHAN","Celana Chino",225000,20,1},
            {204,"BAWAHAN","Celana Jogger",150000,30,1},
            {301,"SEPATU","Sneakers Kanvas",400000,12,2},
            {302,"SEPATU","Sepatu Boots Kulit",850000,5,2},
            {303,"SEPATU","Sepatu Lari (Running)",600000,8,2},
            {304,"SEPATU","Sandal Gunung",125000,20,2}
        };
        simpanKatalog();
        return;
    }
    string line;
    //PERULANGAN (While)
    while (getline(f, line)) {
        if (line.empty()) continue;
        try {
            stringstream ss(line);
            Barang b;
            string tmp;
            getline(ss, tmp, '|'); b.id         = safeStoi(tmp);
            getline(ss, b.kategori,  '|');
            getline(ss, b.nama,      '|');
            getline(ss, tmp, '|'); b.harga      = safeStoi(tmp);
            getline(ss, tmp, '|'); b.stok       = safeStoi(tmp);
            getline(ss, tmp, '|'); b.tipeUkuran = safeStoi(tmp);
            if (b.id > 0 && !b.nama.empty()) katalog.push_back(b);
        } catch (...) { continue; }
    }
}

string bersihkanNewline(const string &s) {
    string hasil = s;
    while (!hasil.empty() && (hasil.back() == '\n' || hasil.back() == '\r'))
        hasil.pop_back();
    return hasil;
}

void simpanRiwayat() {
    ofstream f(FILE_RIWAYAT);
    if (!f) return;
    for (auto &r : daftarRiwayat) {
        string waktuBersih = bersihkanNewline(r.waktu);
        f << r.idTransaksi << "|" << waktuBersih << "|" << r.usernameKasir << "|"
          << r.namaPelanggan << "|" << r.metodeBayar << "|" << r.totalBelanja << "|"
          << r.tunai << "|" << r.kembalian << "|" << r.items.size() << "\n";
        for (auto &it : r.items)
            f << it.nama << "|" << it.ukuran << "|"
              << it.harga << "|" << it.jumlah << "|" << it.subtotal << "\n";
    }
}

void muatRiwayat() {
    daftarRiwayat.clear();
    ifstream f(FILE_RIWAYAT);
    if (!f) return;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        try {
            stringstream ss(line);
            Riwayat r;
            string tmp;
            getline(ss, r.idTransaksi,        '|');
            getline(ss, r.waktu,              '|');
            r.waktu += "\n";
            getline(ss, r.usernameKasir,      '|');
            getline(ss, r.namaPelanggan,      '|');
            getline(ss, r.metodeBayar,        '|');
            getline(ss, tmp, '|'); r.totalBelanja = safeStoll(tmp);
            getline(ss, tmp, '|'); r.tunai        = safeStoll(tmp);
            getline(ss, tmp, '|'); r.kembalian    = safeStoll(tmp);

            int itemCount = 0;
            getline(ss, tmp);
            itemCount = safeStoi(tmp);
            for (int i = 0; i < itemCount; i++) {
                if (!getline(f, line)) break;
                if (line.empty()) { i--; continue; }
                try {
                    stringstream si(line);
                    ItemPesanan it;
                    getline(si, it.nama,   '|');
                    getline(si, it.ukuran, '|');
                    getline(si, tmp, '|'); it.harga    = safeStoi(tmp);
                    getline(si, tmp, '|'); it.jumlah   = safeStoi(tmp);
                    getline(si, tmp);      it.subtotal = safeStoi(tmp);
                    if (!it.nama.empty()) r.items.push_back(it);
                } catch (...) { continue; }
            }
            if (!r.idTransaksi.empty()) daftarRiwayat.push_back(r);
        } catch (...) { continue; }
    }
}

int inputInt(const string &prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "[ERROR] Masukkan angka antara " << minVal << " dan " << maxVal << "!\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool konfirmasi(const string &pesan) {
    char c;
    cout << pesan << " (Y/N): ";
    cin >> c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return toupper(c) == 'Y';
}

void cetakTabelKatalogUtama() {
    cout << "===================================================================================\n";
    cout << "                            KATALOG CLOTHIFY STORE\n";
    cout << "===================================================================================\n";
    cout << left << setw(6) << "ID" << setw(12) << "KATEGORI"
         << setw(27) << "NAMA BARANG" << setw(15) << "HARGA" << "STOK\n";
    cout << string(85, '-') << "\n";
    for (auto &b : katalog)
        cout << left << setw(6) << b.id << setw(12) << b.kategori
             << setw(27) << b.nama << "Rp " << setw(12) << b.harga
             << b.stok << "\n";
    cout << "===================================================================================\n";
}

void tampilkanKeranjang() {
    cout << "=========================================================================\n";
    cout << "                         DAFTAR BELANJA PELANGGAN\n";
    cout << "=========================================================================\n";
    cout << left << setw(5) << "NO" << setw(27) << "NAMA BARANG"
         << setw(10) << "UKURAN" << setw(10) << "JUMLAH" << "SUBTOTAL\n";
    cout << string(75, '-') << "\n";
    long long total = 0;
    for (int i = 0; i < (int)keranjangUser.size(); i++) {
        cout << left << setw(5) << (i + 1)
             << setw(27) << keranjangUser[i].nama
             << setw(10) << keranjangUser[i].ukuran
             << setw(10) << keranjangUser[i].jumlah
             << "Rp " << keranjangUser[i].subtotal << "\n";
        total += keranjangUser[i].subtotal;
    }
    cout << "=========================================================================\n";
    cout << "SUBTOTAL BELANJA: Rp " << total << "\n";
    cout << "=========================================================================\n";
}

void hapusBarangDariKeranjang() {
    tampilkanKeranjang();
    int idx = inputInt("Masukkan NO item yang ingin dihapus (0=batal): ", 0, (int)keranjangUser.size());
    if (idx == 0) return;
    keranjangUser.erase(keranjangUser.begin() + idx - 1);
    cout << "[SUKSES] Item berhasil dihapus dari nota!\n";
    pauseScreen();
}

void ubahJumlahBarangDiKeranjang() {
    tampilkanKeranjang();
    int idx = inputInt("Masukkan NO item yang ingin diubah jumlahnya (0=batal): ", 0, (int)keranjangUser.size());
    if (idx == 0) return;

    int realIdx = idx - 1;
    int stokMaks = 0;
    for (auto &b : katalog) {
        if (b.id == keranjangUser[realIdx].id) { stokMaks = b.stok; break; }
    }

    int jumlahBaru = inputInt("Jumlah baru untuk " + keranjangUser[realIdx].nama + " (Stok maks: " + to_string(stokMaks) + "): ", 1, stokMaks);

    keranjangUser[realIdx].jumlah   = jumlahBaru;
    keranjangUser[realIdx].subtotal = jumlahBaru * keranjangUser[realIdx].harga;
    cout << "[SUKSES] Jumlah item berhasil diperbarui!\n";
    pauseScreen();
}

void menuKatalog() {
    int pil;
    do {
        clearScreen();
        cetakTabelKatalogUtama();

        cout << "\nOpsi Fitur Katalog:\n";
        cout << "1. Input Item ke Nota\n2. Cari Barang\n0. Kembali\n";
        pil = inputInt("Pilih opsi (0-2): ", 0, 2);

        //SWITCH CASE
        switch(pil) {
            case 1: {
                clearScreen();
                cetakTabelKatalogUtama();

                int idPilih = inputInt("Masukkan ID Barang: ", 1, 99999);
                int idx = -1;
                for (int i = 0; i < (int)katalog.size(); i++) {
                    if (katalog[i].id == idPilih) { idx = i; break; }
                }
                if (idx == -1) { cout << "[GAGAL] ID tidak ditemukan dalam sistem.\n"; pauseScreen(); continue; }

                if (katalog[idx].stok == 0) {
                    cout << "[ERROR] Maaf, stok barang ini habis!\n"; pauseScreen(); continue;
                }

                string ukuran;
                bool ukuranValid = false;
                while (!ukuranValid) {
                    if (katalog[idx].tipeUkuran == 1) {
                        cout << "Pilih Ukuran (S/M/L/XL): "; getline(cin, ukuran);
                        for (char &c : ukuran) c = toupper(c);
                        ukuranValid = (ukuran=="S"||ukuran=="M"||ukuran=="L"||ukuran=="XL");
                    } else {
                        cout << "Pilih Ukuran (39/40/41/42/43): "; getline(cin, ukuran);
                        ukuranValid = (ukuran=="39"||ukuran=="40"||ukuran=="41"||ukuran=="42"||ukuran=="43");
                    }
                    if (!ukuranValid) cout << "[ERROR] Ukuran tidak valid.\n";
                }

                int jumlah = inputInt("Jumlah (stok tersedia: " + to_string(katalog[idx].stok) + "): ", 1, katalog[idx].stok);

                Keranjang k;
                k.id       = katalog[idx].id;
                k.nama     = katalog[idx].nama;
                k.ukuran   = ukuran;
                k.harga    = katalog[idx].harga;
                k.jumlah   = jumlah;
                k.subtotal = jumlah * katalog[idx].harga;
                keranjangUser.push_back(k);
                cout << "[SUKSES] Item berhasil dimasukkan ke nota! Subtotal: Rp " << k.subtotal << "\n";
                pauseScreen();
                break;
            }
            case 2: {
                clearScreen();
                cetakTabelKatalogUtama();

                string kata;
                cout << "Masukkan nama barang yang dicari: "; getline(cin, kata);
                for (char &c : kata) c = tolower(c);

                cout << "\n--- HASIL PENCARIAN DATA STOK ---\n";
                bool ada = false;

                //ALGORITMA SEARCH (LINEAR SEARCH)
                for (auto &b : katalog) {
                    string nm = b.nama;
                    for (char &c : nm) c = tolower(c);
                    if (nm.find(kata) != string::npos) {
                        cout << "- [ID:" << b.id << "] " << b.nama
                             << " | Rp " << b.harga << " (Stok: " << b.stok << ")\n";
                        ada = true;
                    }
                }
                if (!ada) cout << "Barang tidak ditemukan dalam sistem.\n";
                pauseScreen();
                break;
            }
        }
    } while (pil != 0);
}

void menuKeranjang() {
    if (keranjangUser.empty()) {
        cout << "\n[INFO] Belum ada item yang diinput ke nota.\n"; pauseScreen(); return;
    }
    int pil;
    do {
        clearScreen();
        tampilkanKeranjang();
        cout << "\n1. Ubah Jumlah Item\n2. Hapus Item\n3. Kembali\n";
        pil = inputInt("Pilih (1-3): ", 1, 3);
        if (pil == 1) ubahJumlahBarangDiKeranjang();
        else if (pil == 2) hapusBarangDariKeranjang();
    } while (pil != 3 && !keranjangUser.empty());
}

void cetakStruk(ostream &out, const Riwayat &r) {
    out << "=========================================================================\n";
    out << "                 STRUK PENJUALAN - CLOTHIFY STORE\n";
    out << "=========================================================================\n";
    out << "No. Struk         : " << r.idTransaksi << "\n";
    out << "Waktu Transaksi   : " << r.waktu;
    out << "Kasir Bertugas    : " << r.usernameKasir << "\n";
    out << "Nama Pelanggan    : " << r.namaPelanggan << "\n";
    out << "Status            : LUNAS\n";
    out << string(75, '-') << "\n";
    for (auto &it : r.items)
        out << left << setw(27) << it.nama << setw(8) << it.ukuran
            << "x" << setw(4) << it.jumlah
            << "Rp " << it.subtotal << "\n";
    out << string(75, '-') << "\n";
    out << left << setw(40) << "TOTAL PEMBAYARAN" << ": Rp " << r.totalBelanja << "\n";
    out << left << setw(40) << ("METODE BAYAR (" + r.metodeBayar + ")") << ": Rp " << r.tunai << "\n";
    out << left << setw(40) << "KEMBALIAN"        << ": Rp " << r.kembalian << "\n";
    out << "=========================================================================\n\n";
}

void menuCheckout(const string &loggedInUser) {
    if (keranjangUser.empty()) {
        cout << "\n[INFO] Belum ada item yang diinput ke nota.\n"; pauseScreen(); return;
    }

    clearScreen();
    cout << "=========================================================================\n";
    cout << "                       RINGKASAN TRANSAKSI PELANGGAN\n";
    cout << "=========================================================================\n";
    cout << left << setw(5) << "NO" << setw(27) << "NAMA BARANG"
         << setw(10) << "UKURAN" << setw(10) << "JUMLAH" << "SUBTOTAL\n";
    cout << string(75, '-') << "\n";
    long long totalBelanja = 0;
    for (int i = 0; i < (int)keranjangUser.size(); i++) {
        cout << left << setw(5) << (i + 1)
             << setw(27) << keranjangUser[i].nama
             << setw(10) << keranjangUser[i].ukuran
             << setw(10) << keranjangUser[i].jumlah
             << "Rp " << keranjangUser[i].subtotal << "\n";
        totalBelanja += keranjangUser[i].subtotal;
    }
    cout << "=========================================================================\n";
    cout << "TOTAL TRANSAKSI: Rp " << totalBelanja << "\n";
    cout << "=========================================================================\n";

    if (!konfirmasi("\nProses Pembayaran Nota?")) return;

    // Validasi Ulang Stok
    for (auto &k : keranjangUser) {
        for (auto &b : katalog) {
            if (b.id == k.id && b.stok < k.jumlah) {
                cout << "[ERROR] Stok " << b.nama << " tidak mencukupi! Tersisa: " << b.stok << "\n";
                pauseScreen(); return;
            }
        }
    }

    string namaPelanggan;
    cout << "\nMasukkan Nama Pelanggan: ";
    getline(cin, namaPelanggan);

    int pilMetode = inputInt("\nPilih Metode Pembayaran:\n1. TUNAI\n2. QRIS\nPilih (1/2): ", 1, 2);

    long long uangTunai = 0;
    long long kembalian = 0;
    string jenisBayar = "";
    
    //  PERCABANGAN & PERULANGAN (Validasi Uang Tunai)
    if (pilMetode == 1) {
        jenisBayar = "TUNAI";
        do {
            uangTunai = inputInt("\nMasukkan Uang Tunai Pelanggan: Rp ", 0, 2000000000);
            if (uangTunai < totalBelanja) {
                cout << "[ERROR] Uang tidak cukup! Kurang Rp " << (totalBelanja - uangTunai) << "\n";
            }
        } while (uangTunai < totalBelanja);
        kembalian = uangTunai - totalBelanja;
    } else {
        jenisBayar = "QRIS";
        cout << "\nSilakan arahkan pelanggan untuk scan QRIS...\n";
        uangTunai = totalBelanja;
        kembalian = 0;
        pauseScreen();
    }

    time_t now = time(0);
    tm *ltm = localtime(&now);
    stringstream ssId;
    ssId << "CS-" << (1900 + ltm->tm_year)
         << setfill('0') << setw(2) << (1 + ltm->tm_mon)
         << setfill('0') << setw(2) << ltm->tm_mday
         << "-" << setfill('0') << setw(3) << (rand() % 1000);
    string idTrx = ssId.str();

    cout << "\n=================================================================\n";
    cout << "               [SUKSES] TRANSAKSI SELESAI / LUNAS\n";
    cout << "=================================================================\n";
    cout << "No. Struk   : " << idTrx << "\n";
    if (pilMetode == 1) {
        cout << "Kembalian   : Rp " << kembalian << "\n";
    }

    Riwayat r;
    r.idTransaksi       = idTrx;
    r.waktu             = ctime(&now);
    r.usernameKasir     = loggedInUser;
    r.namaPelanggan     = namaPelanggan;
    r.metodeBayar       = jenisBayar;
    r.totalBelanja      = totalBelanja;
    r.tunai             = uangTunai;
    r.kembalian         = kembalian;

    for (auto &k : keranjangUser) {
        ItemPesanan ip = {k.nama, k.ukuran, k.harga, k.jumlah, k.subtotal};
        r.items.push_back(ip);
    }
    daftarRiwayat.push_back(r);
    simpanRiwayat();

    for (auto &k : keranjangUser)
        for (auto &b : katalog)
            if (b.id == k.id) { b.stok -= k.jumlah; break; }
    simpanKatalog();

    keranjangUser.clear();
    pauseScreen();
}

void menuRiwayat() {
    clearScreen();
    if (daftarRiwayat.empty()) {
        cout << "\n[INFO] Belum ada transaksi yang tercatat hari ini.\n";
        pauseScreen(); return;
    }

    cout << "=========================================================================\n";
    cout << "                  REKAPITULASI JURNAL PENJUALAN TOKO\n";
    cout << "=========================================================================\n";
    for (auto &r : daftarRiwayat) cetakStruk(cout, r);

    if (konfirmasi("Cetak / Ekspor Laporan Penjualan ke File (.txt)?")) {
        string namaFile = "Laporan_Penjualan_Toko.txt";
        ofstream fout(namaFile);
        if (fout.is_open()) {
            for (auto &r : daftarRiwayat) cetakStruk(fout, r);
            fout.close();
            cout << "[SUKSES] Laporan Penjualan Berhasil Diekspor!\n";
        } else {
            cout << "[ERROR] Gagal Mengekspor Laporan!\n";
        }
    }
    pauseScreen();
}

int main() {
    srand((unsigned)time(0));
    muatKatalog();
    muatRiwayat();

    string loggedInUser;

    // Login kasir
    if (!loginKasir(loggedInUser)) {
        return 0;
    }

    int pil;

    do {
        clearScreen();
        cout << "\n====================================\n";
        cout << "            MENU UTAMA\n";
        cout << "        Halo Kasir, " 
             << loggedInUser << "!\n";
        cout << "====================================\n";

        cout << "1. Katalog Barang\n";
        cout << "2. Periksa Keranjang Belanja Pelanggan\n";
        cout << "3. Proses Pembayaran / Transaksi\n";
        cout << "4. Laporan Penjualan Toko\n";
        cout << "0. Keluar\n";

        pil = inputInt("Pilih menu (0-4): ",0,4);

        switch(pil){
            case 1: menuKatalog(); break;
            case 2: menuKeranjang(); break;
            case 3: menuCheckout(loggedInUser); break;
            case 4: menuRiwayat(); break;
            case 0:
                cout << "\nSampai jumpa kembali di Clothify Store!\n";
                break;
        }

    } while(pil!=0);

    return 0;
}