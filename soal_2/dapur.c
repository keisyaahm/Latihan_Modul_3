// Kunci Jawaban Soal 2 — "Sistem Antrian Warung Makan" (SISI DAPUR/READER)
// Topik: IPC — Named Pipe (FIFO)
// Compile: gcc -o dapur dapur.c
// Jalankan: ./dapur (jalankan DULUAN sebelum kasir)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define FIFO_PATH    "/tmp/pesanan_warung"
#define JUMLAH_MENU  5
#define BUFFER_SIZE  100

int main() {
    int fd;
    char buffer[BUFFER_SIZE];

    // Buat FIFO jika belum ada
    mkfifo(FIFO_PATH, 0666);

    printf("=== DAPUR PAK SAMSUL ===\n");
    printf("Menunggu pesanan masuk dari kasir...\n\n");

    for (int i = 0; i < JUMLAH_MENU; i++) {
        // Buka FIFO untuk membaca (akan block sampai writer mengirim data)
        fd = open(FIFO_PATH, O_RDONLY);
        if (fd < 0) {
            perror("Gagal membuka FIFO untuk read");
            exit(1);
        }

        // Bersihkan buffer sebelum dipakai
        memset(buffer, 0, sizeof(buffer));
        read(fd, buffer, sizeof(buffer));
        close(fd);

        printf("[DAPUR] Menerima pesanan: %s — Sedang dimasak!\n", buffer);
    }

    printf("\n[DAPUR] Semua pesanan selesai dimasak!\n");

    return 0;
}
