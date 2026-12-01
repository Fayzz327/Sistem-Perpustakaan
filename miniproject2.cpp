#include <iostream>
#include <string>

using namespace std;

struct Buku {
    string noID;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

struct Siswa {
    string nomorSiswa;
    string pinjaman[2];
    int jumlahPinjam;
};

void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "  1. Lihat tabel ('T')\n";
    cout << "  2. Lihat pinjaman saya ('S')\n";
    cout << "  3. Pinjam buku ('P')\n";
    cout << "  4. Kembalikan buku ('K')\n";
    cout << "  5. Keluar ('L')\n";
    cout << "Your input: ";
}
    
void tampilkanTabel(Buku daftarBuku[], int jumlahBuku) {
    cout << "\nID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA\n";
    cout << "-----------------------------------------------\n";
    for (int i = 0; i < jumlahBuku; i++) {
        cout << daftarBuku[i].noID << " | "
             << daftarBuku[i].judul << " | "
             << daftarBuku[i].pengarang << " | "
             << daftarBuku[i].penerbit << " | "
             << daftarBuku[i].tersedia << "\n";
    }
}

void lihatPinjaman(Siswa siswa) {
    cout << "\n";
    if (siswa.jumlahPinjam == 0) {
        cout << "Nomor siswa " << siswa.nomorSiswa << " tidak sedang meminjam buku\n";
        return;     
    }

    cout << "Nomor siswa " << siswa.nomorSiswa << " sedang meminjam buku ";
    bool pertama = true;
    for (int i = 0; i < 2; i++) {
        if (siswa.pinjaman[i] != "") {
            if (!pertama) {
                cout << ", ";
            }
            cout << siswa.pinjaman[i];
            pertama = false;
        }
    }
    cout << "\n";
}

void pinjamBuku(Buku daftarBuku[], int jumlahBuku, Siswa &siswa) {
    if (siswa.jumlahPinjam >= 2) {
        cout << "\nAnda sudah meminjam 2 buku, tidak bisa meminjam lagi\n";
        return;
    }

    string idInput;
    cout << "\nTulis ID buku yang akan dipinjam:\n";
    cout << "Your input: ";
    cin >> idInput;

    int indeks = -1;
    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].noID == idInput) {
            indeks = i;
            break;
        }
    }

    if (indeks == -1) {
        cout << "\nMohon maaf buku " << idInput << " tidak ada di dalam daftar\n";
    } else if (!daftarBuku[indeks].tersedia) {
        cout << "\nMohon maaf buku sedang dipinjam.\n";
    } else {
        daftarBuku[indeks].tersedia = false;
        for (int i = 0; i < 2; i++) {
            if (siswa.pinjaman[i] == "") {
                siswa.pinjaman[i] = idInput;
                break;
            }
        }
        siswa.jumlahPinjam++;
        cout << "\nSiswa " << siswa.nomorSiswa << " telah berhasil meminjam buku " << idInput << "\n";
    }
}

void kembalikanBuku(Buku daftarBuku[], int jumlahBuku, Siswa &siswa) {
    string idInput;
    cout << "\nTulis ID buku yang akan dikembalikan:\n";
    cout << "Your input: ";
    cin >> idInput;

    int slotPinjam = -1;
    for (int i = 0; i < 2; i++) {
        if (siswa.pinjaman[i] == idInput) {
            slotPinjam = i;
            break;
        }
    }

    if (slotPinjam == -1) {
        cout << "\nBuku " << idInput << " tidak ada dalam daftar pinjaman Anda\n";
        return;
    }

    siswa.pinjaman[slotPinjam] = "";
    siswa.jumlahPinjam--;

    for (int i = 0; i < jumlahBuku; i++) {
        if (daftarBuku[i].noID == idInput) {
            daftarBuku[i].tersedia = true;
            break;
        }
    }

    cout << "\nSiswa " << siswa.nomorSiswa << " telah berhasil mengembalikan buku " << idInput << "\n";
}

int main() {
    const int JUMLAH_BUKU = 4;
    Buku daftarBuku[JUMLAH_BUKU] = {
        {"01", "judul1", "pengarang1", "penerbit1", true},
        {"02", "judul2", "pengarang2", "penerbit2", false},
        {"03", "judul3", "pengarang3", "penerbit3", false},
        {"04", "judul4", "pengarang4", "penerbit4", false}
    };

    Siswa siswa = {"007", {"02", "04"}, 2};

    char pilihan;
    bool jalan = true;

    cout << "Selamat datang di perpustakaan sekolah!\n";

    while (jalan) {
        tampilkanMenu();
        cin >> pilihan;

        switch (pilihan) {
            case 'T':
            case 't':
                tampilkanTabel(daftarBuku, JUMLAH_BUKU);
                break;
            case 'S':
            case 's':
                lihatPinjaman(siswa);
                break;
            case 'P':
            case 'p':
                pinjamBuku(daftarBuku, JUMLAH_BUKU, siswa);
                break;
            case 'K':
            case 'k':
                kembalikanBuku(daftarBuku, JUMLAH_BUKU, siswa);
                break;
            case 'L':
            case 'l':
                cout << "\nProgram ditutup\n\nTerima kasih\n";
                jalan = false;
                break;
            default:
                cout << "\nInput tidak ada di pilihan menu\n";
                break;
        }
    }

    return 0;
}       