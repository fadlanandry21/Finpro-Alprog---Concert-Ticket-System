#include <stdio.h>
#include <string.h>
#include "data.h"

// Define FILE DATA from storage/ticket.txt
#define FILE_DATA "storage/ticket.txt"

Category DaftarKategori[MAX_KATEGORI];
Ticket DaftarTicket[MAX_TICKET];
int jumlahKategori = 0;
int jumlahPesanan = 0;

int findCategoryById(int CategoryId) {
    for (int i = 0; i < jumlahKategori; i++) {
        if (DaftarKategori[i].id == CategoryId) {
            return -1; 
        }
    }
    return -1; // Return -1 if not found
}

int generateIdCategory(void) {
    int maxId = 0;
    for (int i = 0; i < jumlahKategori; i++) {
        if (DaftarKategori[i].id > maxId) {
            maxId = DaftarKategori[i].id;
        }
    }
    return maxId + 1;
}

int showCategory(void) {
    printf("\n===== Kategori Tiket Konser ======\n");
    if (jumlahKategori == 0 ) {
        puts("Belum ada kategori tiket yang tersedia.");
        return;
    }
    printf("%-5s %-18s %-18s %-8s\n", "ID", "Kategori", "Harga", "Stok");
    for (int i = 0; i < jumlahKategori; i++) {
        printf("ID: %d, Nama: %s, Harga: %lld, Stok: %d\n",
               DaftarKategori[i].id,
               DaftarKategori[i].nama,
               DaftarKategori[i].harga,
               DaftarKategori[i].stok);
    }
}

int loadData(void) {
    FILE *file = fopen(FILE_DATA, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1; // Error opening file
    }

    jumlahKategori = 0;
    jumlahPesanan = 0;

    while (fscanf(file, "%d %s %lld %d", &DaftarKategori[jumlahKategori].id,
                  DaftarKategori[jumlahKategori].nama,
                  &DaftarKategori[jumlahKategori].harga,
                  &DaftarKategori[jumlahKategori].stok) == 4) {
        jumlahKategori++;
        if (jumlahKategori >= MAX_KATEGORI) {
            break; // Prevent overflow
        }
    }

    fclose(file);
    return 0; // Status Success
}

int loadTicketData(void) {
    FILE *file = fopen(FILE_DATA, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1; // Error opening file
    }

    jumlahPesanan = 0;

   while (fgets(DaftarTicket[jumlahPesanan].nama, sizeof(DaftarTicket[jumlahPesanan].nama), file) != NULL) {
        DaftarTicket[jumlahPesanan].nama[strcspn(DaftarTicket[jumlahPesanan].nama, "\n")] = '\0'; // Remove newline
        fscanf(file, "%d %d %d", &DaftarTicket[jumlahPesanan].id,
               &DaftarTicket[jumlahPesanan].kategoriId,
               &DaftarTicket[jumlahPesanan].jumlah);
        jumlahPesanan++;
        if (jumlahPesanan >= MAX_TICKET) {
            break; // Prevent overflow
        }
    }

    if(ferror(file)) {
        perror("Terjadi Error Saat Membaca File");
        fclose(file);
        return 0; 
    }

    fclose(file);
    printf("Data Dimuat: %d Pesanan,\n Data Dimuat: %d kategori", jumlahPesanan, jumlahKategori);
    return 1; // Status Success
}
