#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_FLOWERS = 100;

struct Flower {
    string id;
    string nama;
    double harga;
    int stok;
};

Flower flowers[MAX_FLOWERS];
int flowerCount = 0;

// =========================
// LINKED LIST PELANGGAN
// =========================

struct Customer {
    string id;
    string nama;
    string telepon;
};

// =========================
// STACK RIWAYAT AKTIVITAS
// =========================

const int MAX_STACK = 100;

string activityStack[MAX_STACK];
int topStack = -1;

void pushActivity(string aktivitas);

struct CustomerNode {
    Customer data;
    CustomerNode* next;
};

// =========================
// QUEUE ANTRIAN PESANAN
// =========================

struct Order {
    string namaPelanggan;
    string namaBunga;
};

const int MAX_QUEUE = 100;

Order orderQueue[MAX_QUEUE];

int frontQueue = 0;
int rearQueue = -1;

// =========================
// BST KATEGORI BUNGA
// =========================

struct TreeNode {
    string kategori;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* root = NULL;

// =========================
// GRAPH KATEGORI BUNGA
// =========================

const int MAX_GRAPH = 5;

string kategoriGraph[MAX_GRAPH] =
{
    "Mawar",
    "Tulip",
    "Lily",
    "Anggrek",
    "Melati"
};

int graph[MAX_GRAPH][MAX_GRAPH] =
{
    {0,1,1,0,0},
    {1,0,0,1,0},
    {1,0,0,0,1},
    {0,1,0,0,1},
    {0,0,1,1,0}
};

CustomerNode* headCustomer = NULL;

// Tambah Data Bunga
void tambahBunga() {
    if (flowerCount >= MAX_FLOWERS) {
        cout << "\nData bunga penuh!\n";
        return;
    }

    cout << "\n=== TAMBAH DATA BUNGA ===\n";

    cout << "ID Bunga    : ";
    cin >> flowers[flowerCount].id;

    cin.ignore();

    cout << "Nama Bunga  : ";
    getline(cin, flowers[flowerCount].nama);

    cout << "Harga       : ";
    cin >> flowers[flowerCount].harga;

    cout << "Stok        : ";
    cin >> flowers[flowerCount].stok;

    flowerCount++;

pushActivity("Tambah bunga: " + flowers[flowerCount - 1].nama);

cout << "\nData berhasil ditambahkan!\n";
}

// Tampilkan Data Bunga
void tampilBunga() {

    if (flowerCount == 0) {
        cout << "\nBelum ada data bunga.\n";
        return;
    }

    cout << "\n========================================================\n";
    cout << "                    DATA BUNGA\n";
    cout << "========================================================\n";

    cout << left
         << setw(10) << "ID"
         << setw(20) << "Nama"
         << setw(15) << "Harga"
         << setw(10) << "Stok"
         << endl;

    cout << "--------------------------------------------------------\n";

    for (int i = 0; i < flowerCount; i++) {
        cout << left
             << setw(10) << flowers[i].id
             << setw(20) << flowers[i].nama
             << setw(15) << flowers[i].harga
             << setw(10) << flowers[i].stok
             << endl;
    }
}

void tambahPelanggan() {

    CustomerNode* baru = new CustomerNode();

    cout << "\n=== TAMBAH DATA PELANGGAN ===\n";

    cout << "ID Pelanggan : ";
    cin >> baru->data.id;

    cin.ignore();

    cout << "Nama         : ";
    getline(cin, baru->data.nama);

    cout << "Telepon      : ";
    getline(cin, baru->data.telepon);

    baru->next = NULL;

    if (headCustomer == NULL) {
        headCustomer = baru;
    }
    else {

        CustomerNode* temp = headCustomer;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = baru;
    }

    pushActivity("Tambah pelanggan: " + baru->data.nama);

cout << "\nData pelanggan berhasil ditambahkan!\n";
}

void tampilPelanggan() {

    if (headCustomer == NULL) {

        cout << "\nBelum ada data pelanggan.\n";
        return;
    }

    cout << "\n========================================================\n";
    cout << "                 DATA PELANGGAN\n";
    cout << "========================================================\n";

    cout << left
         << setw(10) << "ID"
         << setw(25) << "Nama"
         << setw(20) << "Telepon"
         << endl;

    cout << "--------------------------------------------------------\n";

    CustomerNode* temp = headCustomer;

    while (temp != NULL) {

        cout << left
             << setw(10) << temp->data.id
             << setw(25) << temp->data.nama
             << setw(20) << temp->data.telepon
             << endl;

        temp = temp->next;
    }
}

void tampilRiwayat() {

    if (topStack == -1) {
        cout << "\nBelum ada aktivitas.\n";
        return;
    }

    cout << "\n=========================================\n";
    cout << "         RIWAYAT AKTIVITAS\n";
    cout << "=========================================\n";

    for (int i = topStack; i >= 0; i--) {
        cout << i + 1 << ". " << activityStack[i] << endl;
    }
}

void tampilAntrian() {

    if (frontQueue > rearQueue) {

        cout << "\nAntrian kosong.\n";
        return;
    }

    cout << "\n=========================================\n";
    cout << "          ANTRIAN PESANAN\n";
    cout << "=========================================\n";

    for (int i = frontQueue; i <= rearQueue; i++) {

        cout << i - frontQueue + 1 << ". "
             << orderQueue[i].namaPelanggan
             << " - "
             << orderQueue[i].namaBunga
             << endl;
    }
}

// =========================
// TRANSAKSI PENJUALAN
// =========================

struct Transaction {
    string idBunga;
    string namaBunga;
    int jumlah;
    double total;
};

const int MAX_TRANSACTION = 100;

Transaction transactions[MAX_TRANSACTION];
int transactionCount = 0;

void transaksiPenjualan() {

    if (flowerCount == 0) {

        cout << "\nBelum ada data bunga.\n";
        return;
    }

    string idCari;
    int jumlah;

    cout << "\n=== TRANSAKSI PENJUALAN ===\n";

    cout << "Masukkan ID Bunga : ";
    cin >> idCari;

    bool ditemukan = false;

    for (int i = 0; i < flowerCount; i++) {

        if (flowers[i].id == idCari) {

            ditemukan = true;

            cout << "Nama Bunga : "
                 << flowers[i].nama << endl;

            cout << "Stok Tersedia : "
                 << flowers[i].stok << endl;

            cout << "Jumlah Beli : ";
            cin >> jumlah;

            if (jumlah > flowers[i].stok) {

                cout << "\nStok tidak mencukupi!\n";
                return;
            }

            flowers[i].stok -= jumlah;

            transactions[transactionCount].idBunga =
                flowers[i].id;

            transactions[transactionCount].namaBunga =
                flowers[i].nama;

            transactions[transactionCount].jumlah =
                jumlah;

            transactions[transactionCount].total =
                jumlah * flowers[i].harga;

            transactionCount++;

            pushActivity("Transaksi: " +
                         flowers[i].nama);

            cout << "\nTransaksi berhasil!\n";

            break;
        }
    }

    if (!ditemukan) {

        cout << "\nID bunga tidak ditemukan.\n";
    }
}

void laporanPenjualan() {

    if (transactionCount == 0) {

        cout << "\nBelum ada transaksi.\n";
        return;
    }

    double totalPendapatan = 0;

    cout << "\n=================================================\n";
    cout << "              LAPORAN PENJUALAN\n";
    cout << "=================================================\n";

    cout << left
         << setw(15) << "Nama Bunga"
         << setw(10) << "Qty"
         << setw(15) << "Total"
         << endl;

    cout << "-------------------------------------------------\n";

    for (int i = 0; i < transactionCount; i++) {

        cout << left
             << setw(15)
             << transactions[i].namaBunga

             << setw(10)
             << transactions[i].jumlah

             << setw(15)
             << transactions[i].total

             << endl;

        totalPendapatan += transactions[i].total;
    }

    cout << "\nTotal Pendapatan : Rp "
         << totalPendapatan
         << endl;
}

void pushActivity(string aktivitas) {

    if (topStack == MAX_STACK - 1) {
        cout << "\nStack penuh!\n";
        return;
    }

    topStack++;
    activityStack[topStack] = aktivitas;
}

void tambahAntrian() {

    if (rearQueue >= MAX_QUEUE - 1) {
        cout << "\nAntrian penuh!\n";
        return;
    }

    rearQueue++;

    cin.ignore();

    cout << "\n=== TAMBAH ANTRIAN PESANAN ===\n";

    cout << "Nama Pelanggan : ";
    getline(cin, orderQueue[rearQueue].namaPelanggan);

    cout << "Nama Bunga     : ";
    getline(cin, orderQueue[rearQueue].namaBunga);

    pushActivity("Tambah antrian: " +
                 orderQueue[rearQueue].namaPelanggan);

    cout << "\nPesanan berhasil masuk antrian.\n";
}

void prosesPesanan() {

    if (frontQueue > rearQueue) {

        cout << "\nTidak ada pesanan.\n";
        return;
    }

    cout << "\nPesanan diproses:\n";

    cout << orderQueue[frontQueue].namaPelanggan
         << " - "
         << orderQueue[frontQueue].namaBunga
         << endl;

    pushActivity("Proses pesanan: " +
                 orderQueue[frontQueue].namaPelanggan);

    frontQueue++;
}

void cariBunga() {

    if (flowerCount == 0) {

        cout << "\nBelum ada data bunga.\n";
        return;
    }

    string cari;

    cin.ignore();

    cout << "\nMasukkan nama bunga : ";
    getline(cin, cari);

    bool ditemukan = false;

    for (int i = 0; i < flowerCount; i++) {

        if (flowers[i].nama == cari) {

            cout << "\nData ditemukan\n";

            cout << "ID    : " << flowers[i].id << endl;
            cout << "Nama  : " << flowers[i].nama << endl;
            cout << "Harga : " << flowers[i].harga << endl;
            cout << "Stok  : " << flowers[i].stok << endl;

            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "\nData tidak ditemukan.\n";
    }
}

TreeNode* insertKategori(TreeNode* node, string kategori) {

    if (node == NULL) {

        TreeNode* baru = new TreeNode();

        baru->kategori = kategori;
        baru->left = NULL;
        baru->right = NULL;

        return baru;
    }

    if (kategori < node->kategori)
        node->left = insertKategori(node->left, kategori);

    else if (kategori > node->kategori)
        node->right = insertKategori(node->right, kategori);

    return node;
}

void inorder(TreeNode* node) {

    if (node == NULL)
        return;

    inorder(node->left);

    cout << "- " << node->kategori << endl;

    inorder(node->right);
}

void tambahKategori() {
    string kategori;

    cin.ignore();

    cout << "\nNama Kategori : ";
    getline(cin, kategori);

    root = insertKategori(root, kategori);

    pushActivity("Tambah kategori: " + kategori);

    cout << "\nKategori berhasil ditambahkan!\n";
}

void tampilGraph() {

    cout << "\n===== GRAPH KATEGORI BUNGA =====\n\n";

    for (int i = 0; i < MAX_GRAPH; i++) {

        cout << kategoriGraph[i] << " -> ";

        for (int j = 0; j < MAX_GRAPH; j++) {

            if (graph[i][j] == 1)
                cout << kategoriGraph[j] << " ";
        }

        cout << endl;
    }
}

void tampilKategori() {

    if (root == NULL) {

        cout << "\nBelum ada kategori.\n";
        return;
    }

    cout << "\n===== KATEGORI BUNGA =====\n";

    inorder(root);
}

void sortNamaBunga() {

    if (flowerCount == 0) {
        cout << "\nBelum ada data bunga.\n";
        return;
    }

    for (int i = 0; i < flowerCount - 1; i++) {

        for (int j = 0; j < flowerCount - i - 1; j++) {

            if (flowers[j].nama > flowers[j + 1].nama) {

                Flower temp = flowers[j];
                flowers[j] = flowers[j + 1];
                flowers[j + 1] = temp;
            }
        }
    }

    cout << "\nData bunga berhasil diurutkan.\n";
}
void binarySearchBunga() {

    if (flowerCount == 0) {
        cout << "\nBelum ada data bunga.\n";
        return;
    }

    string idCari;

    cout << "\nMasukkan ID Bunga : ";
    cin >> idCari;

    int kiri = 0;
    int kanan = flowerCount - 1;

    while (kiri <= kanan) {

        int tengah = (kiri + kanan) / 2;

        if (flowers[tengah].id == idCari) {

            cout << "\nData ditemukan\n";

            cout << "ID    : " << flowers[tengah].id << endl;
            cout << "Nama  : " << flowers[tengah].nama << endl;
            cout << "Harga : " << flowers[tengah].harga << endl;
            cout << "Stok  : " << flowers[tengah].stok << endl;

            return;
        }

        if (flowers[tengah].id < idCari)
            kiri = tengah + 1;
        else
            kanan = tengah - 1;
    }

    cout << "\nData tidak ditemukan.\n";
}

// Menu Utama
void menu() {

    int pilihan;

    do {

        cout << "\n========================================================\n";
        cout << "                BLOOMORA FLOWER SHOP\n";
        cout << "========================================================\n";

        cout << "01. Tambah Data Bunga\n";
cout << "02. Tampilkan Data Bunga\n";
cout << "03. Tambah Pelanggan\n";
cout << "04. Tampilkan Pelanggan\n";
cout << "05. Riwayat Aktivitas\n";
cout << "06. Tambah Antrian Pesanan\n";
cout << "07. Tampilkan Antrian\n";
cout << "08. Proses Pesanan\n";
cout << "09. Tambah Kategori Bunga\n";
cout << "10. Tampilkan Kategori Bunga\n";
cout << "11. Urutkan Data Bunga\n";
cout << "12. Cari Data Bunga\n";
cout << "13. Transaksi Penjualan\n";
cout << "14. Laporan Penjualan\n";
cout << "15. Pencarian Cepat Bunga\n";
cout << "16. Rekomendasi Kombinasi Bunga\n";
cout << "00. Keluar\n";

        cout << "\nPilihan : ";
        cin >> pilihan;

        switch (pilihan) {

        case 1:
            tambahBunga();
            break;

        case 2:
            tampilBunga();
            break;

        case 3:
            tambahPelanggan();
            break;
		
		case 4:
            tampilPelanggan();
            break;
            
        case 5:
            tampilRiwayat();
            break;
        
		case 6:
            tambahAntrian();
            break;
            
       case 7:
            tampilAntrian();
            break;

        case 8:
         prosesPesanan();
         break; 
		 
		case 9:
         tambahKategori();
         break;
         
        case 10:
          tampilKategori();
          break; 
          
		case 11:
         sortNamaBunga();
         break;
         
        case 12:
         cariBunga();
         break;
         
		case 13:
         transaksiPenjualan();
         break;
         
		case 14:
         laporanPenjualan();
         break;
         
		case 15:
         binarySearchBunga();
         break;
	
		case 16:
         tampilGraph();
         break;
		   
        case 0:
		 cout << "\n=========================================\n";
		 cout << " Terima kasih sudah berbelanja di\n";	
		 cout << "        BLOOMORA FLOWER SHOP\n";
	     cout << " Semoga harimu seindah bunga kami\n";
	     cout << "=========================================\n";
	     break;

        default:
            cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}

int main() {

    menu();

    return 0;
}
