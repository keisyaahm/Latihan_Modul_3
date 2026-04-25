// Kunci Jawaban Soal 2 — "Sistem Antrian Warung Makan" (SISI KASIR/WRITER)
// Topik: IPC — Named Pipe (FIFO)
// Compile: gcc -o kasir kasir.c
// Jalankan: ./kasir (setelah ./dapur berjalan di terminal lain)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/pesanan_warung"

int main() {
    char *menu[] = {
        "Nasi Goreng",
        "Mie Ayam",
        "Soto Betawi",
        "Es Teh Manis",
        "Gado-Gado"
    };
    int jumlah_menu = 5;
    int fd;

    // Buat FIFO jika belum ada
    mkfifo(FIFO_PATH, 0666);

    printf("=== KASIR PAK SAMSUL ===\n");
    printf("Mulai mencatat & mengirim pesanan...\n\n");

    for (int i = 0; i < jumlah_menu; i++) {
        // Buka FIFO untuk menulis (akan block sampai reader siap)
        fd = open(FIFO_PATH, O_WRONLY);
        if (fd < 0) {
            perror("Gagal membuka FIFO untuk write");
            exit(1);
        }

        printf("[KASIR] Mengirim pesanan: %s\n", menu[i]);

        // Tulis nama menu ke FIFO (+ null terminator)
        write(fd, menu[i], strlen(menu[i]) + 1);
        close(fd);

        sleep(1); // Jeda 1 detik antar pesanan
    }

    printf("\n[KASIR] Semua pesanan sudah dikirim ke dapur!\n");

    return 0;
}
