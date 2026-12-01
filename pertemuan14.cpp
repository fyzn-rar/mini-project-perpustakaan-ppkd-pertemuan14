#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    int tersedia;
};

int cariBuku(vector<Buku>& daftarBuku, string id) {
    int jumlahBuku = daftarBuku.size();

    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].id == id) {
            return i;
        }
    }

    return -1;
}

void tampilkanTabel(vector<Buku>& daftarBuku) {
    int jumlahBuku = daftarBuku.size();

    cout << "\nID | JUDUL | PENGARANG | PENERBIT | TERSEDIA\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < jumlahBuku; i++) {
        cout << daftarBuku[i].id << " | "
             << daftarBuku[i].judul << " | "
             << daftarBuku[i].pengarang << " | "
             << daftarBuku[i].penerbit << " | "
             << daftarBuku[i].tersedia << endl;
    }
}

void tampilkanPinjaman(vector<string>& pinjaman, string noInduk) {
    cout << "\nNomor siswa " << noInduk
         << " sedang meminjam buku ";

    if (pinjaman.size() == 0) {
        cout << "tidak ada buku" << endl;
    } else {
        int jumlahPinjaman = pinjaman.size();

        for (int i = 0; i < jumlahPinjaman; i++) {
            cout << pinjaman[i];

            if (i < jumlahPinjaman - 1) {
                cout << ", ";
            }
        }

        cout << endl;
    }
}

void pinjamBuku(vector<Buku>& daftarBuku,
                vector<string>& pinjaman, string noInduk) {

    if (pinjaman.size() >= 2) {
        cout << "\nAnda sudah meminjam 2 buku, "
             << "tidak bisa meminjam lagi" << endl;
        return;
    }

    string id;

    cout << "\nTulis ID buku yang akan dipinjam: ";
    cin >> id;

    int posisi = cariBuku(daftarBuku, id);

    if (posisi == -1) {
        cout << "Mohon maaf buku " << id
             << " tidak ada di dalam daftar" << endl;
    }
    else if (daftarBuku[posisi].tersedia == 0) {
        cout << "Mohon maaf buku sedang dipinjam" << endl;
    }
    else {
        daftarBuku[posisi].tersedia = 0;
        pinjaman.push_back(id);

        cout << "Siswa " << noInduk
             << " telah berhasil meminjam buku "
             << id << endl;
    }
}

void kembalikanBuku(vector<Buku>& daftarBuku,
                    vector<string>& pinjaman, string noInduk) {

    string id;

    cout << "\nTulis ID buku yang akan dikembalikan: ";
    cin >> id;

    int posisi = cariBuku(daftarBuku, id);

    if (posisi == -1) {
        cout << "Mohon maaf buku " << id
             << " tidak ada di dalam daftar" << endl;
        return;
    }

    int ditemukan = -1;
    int jumlahPinjaman = pinjaman.size();

    for (int i = 0; i < jumlahPinjaman; i++) {
        if (pinjaman[i] == id) {
            ditemukan = i;
        }
    }

    if (ditemukan == -1) {
        cout << "Siswa " << noInduk
             << " tidak sedang meminjam buku "
             << id << endl;
    }
    else {
        daftarBuku[posisi].tersedia = 1;
        pinjaman.erase(pinjaman.begin() + ditemukan);

        cout << "Siswa " << noInduk
             << " telah berhasil mengembalikan buku "
             << id << endl;
    }
}

int main() {
    vector<Buku> daftarBuku;

    daftarBuku.push_back(
        {"01", "judul1", "pengarang1", "penerbit1", 1}
    );

    daftarBuku.push_back(
        {"02", "judul2", "pengarang2", "penerbit2", 0}
    );

    daftarBuku.push_back(
        {"03", "judul3", "pengarang3", "penerbit3", 0}
    );

    daftarBuku.push_back(
        {"04", "judul4", "pengarang4", "penerbit4", 0}
    );

    string noInduk = "007";

    vector<string> pinjaman;

    pinjaman.push_back("02");
    pinjaman.push_back("04");

    char pilihan;

    cout << "Selamat datang di perpustakaan sekolah!"
         << endl;

    while (true) {
        cout << "\nPilihan menu:" << endl;
        cout << "1. Lihat tabel ('T')" << endl;
        cout << "2. Lihat pinjaman saya ('S')" << endl;
        cout << "3. Pinjam buku ('P')" << endl;
        cout << "4. Kembalikan buku ('K')" << endl;
        cout << "5. Keluar ('L')" << endl;

        cout << "Your input: ";
        cin >> pilihan;

        if (pilihan >= 'a' && pilihan <= 'z') {
            pilihan = pilihan - 32;
        }

        switch (pilihan) {
            case 'T':
                tampilkanTabel(daftarBuku);
                break;

            case 'S':
                tampilkanPinjaman(pinjaman, noInduk);
                break;

            case 'P':
                pinjamBuku(daftarBuku, pinjaman, noInduk);
                break;

            case 'K':
                kembalikanBuku(daftarBuku, pinjaman, noInduk);
                break;

            case 'L':
                cout << "\nProgram ditutup" << endl;
                cout << "Terima kasih" << endl;
                return 0;

            default:
                cout << "\nInput tidak ada di pilihan menu" << endl;
        }
    }
}

