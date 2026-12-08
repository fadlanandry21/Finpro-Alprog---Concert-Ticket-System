#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "../Data/data.h"
#include "order.h"

static int inputInteger(const char *prompt, int *result) {
    char line[100], *end;
    long value;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) return 0; {
            value = strtol(line, &end, 10);
            if (end == line || *end != '\n' && *end != '\0' || value < 0 || value > INT_MAX) {
                puts("Input tidak valid. Silakan masukkan angka.\n");
                continue;
            }
            *result = (int)value;
            return 1;
        } 
    }
}

static int inputCustomerName(char *name, size_t size) {
    while (1) {
        printf("Nama pemesan: ");
        if (!fgets(name, (int)size, stdin)) return 0;

        char *newline = strchr(name, '\n');
        if (newline) {
            *newline = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Nama terlalu panjang (maksimal %zu karakter).\n", size - 1);
            continue;
        }

        if (name[0] == '\0') {
            puts("Nama tidak boleh kosong.");
            continue;
        }
        if (strchr(name, '|')) {
            puts("Nama tidak boleh mengandung karakter '|'.");
            continue;
        }
        return 1;
    }
}

void createOrder(void) {
    Ticket DaftarTicket;
    int categoryId, quantity;

    if (jumlahKategori == 0) {
        puts("Belum ada kategori tiket yang tersedia. Silakan tambahkan kategori terlebih dahulu.");
        return;
    }

    char customerName[100];
    if (!inputCustomerName(customerName, sizeof(customerName))) {
        puts("Terjadi kesalahan saat membaca nama pemesan.");
        return;
    }

    if (!inputInteger("Masukkan ID kategori tiket: ", &categoryId)) {
        puts("Terjadi kesalahan saat membaca ID kategori.");
        return;
    }

    int categoryIndex = findCategoryById(categoryId);
    if (categoryIndex == -1) {
        puts("Kategori tiket tidak ditemukan.");
        return;
    }

    int jumlahPesananInput;
    if (!inputInteger("Masukkan jumlah tiket yang dipesan: ", &jumlahPesananInput)) {
        puts("Terjadi kesalahan saat membaca jumlah tiket.");
        return;
    }

    if (jumlahPesananInput <= 0 || jumlahPesananInput > DaftarKategori[categoryIndex].stok) {
        puts("Jumlah tiket tidak valid atau melebihi stok yang tersedia.");
        return;
    }

    DaftarKategori[categoryIndex].stok -= jumlahPesananInput;

    Ticket newTicket;
    newTicket.id = generateIdCategory();
    strncpy(newTicket.nama, customerName, sizeof(newTicket.nama) - 1);
    newTicket.nama[sizeof(newTicket.nama) - 1] = '\0';
    newTicket.kategoriId = categoryId;
    newTicket.jumlah = jumlahPesananInput;

    // DaftarTicket[jumlahPesanan++] = newTicket;

    printf("Pesanan berhasil dibuat untuk %s dengan ID tiket %d.\n", customerName, newTicket.id);
}

void readOrderByID(void) {
    int targetID;
    puts("\n========== CARI PESANAN BERDASARKAN ID ==========");
    if (!inputInteger("Masukkan ID pesanan: ", &targetID)) {
        puts("Terjadi kesalahan saat membaca ID tiket.");
        return;
    }

    for (int i = 0; i < jumlahPesanan; i++) {
        if (DaftarTicket[i].id == targetID) {
            int index = findCategoryById(DaftarTicket[i].kategoriId);
            printf("\nID Pesanan       : %d\n", DaftarTicket[i].id);
            printf("Nama               : %s\n", DaftarTicket[i].nama);
            printf("ID Kategori Tiket  : %d\n", index >= 0 ? DaftarTicket[i].kategoriId : "Tidak Tersedia");
            printf("Jumlah Tiket       : %d\n", DaftarTicket[i].jumlah);
            printf("Total              : Rp %lld\n", DaftarTicket[i].jumlah * DaftarKategori[index].harga);
            return;
        }
    }

    printf("Pesanan dengan ID %d tidak ditemukan.\n", targetID);

}