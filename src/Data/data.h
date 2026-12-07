#ifndef DATA_H
#define DATA_H

#define MAX_KATEGORI 100
#define MAX_TICKET 1000

typedef struct {
    int id;
    char nama[50];
    long long harga;
    int stok;
} Category;

typedef struct {
    int id;
    char nama[100];
    int kategoriId;
    int jumlah;
} Ticket;

extern Category DaftarKategori[MAX_KATEGORI];
extern Ticket DaftarTicket[MAX_TICKET];
extern int jumlahKategori;
extern int jumlahPesanan;

int loadData(void);
int saveData(void);
int generateIdCategory(void);
int findCategoryById(int CategoryId);
void showCategory(void);

#endif // DATA_H