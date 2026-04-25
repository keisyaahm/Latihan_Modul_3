// Kunci Jawaban Soal 3 — "Sistem Pengumuman Nilai Online" (CLIENT)
// Topik: RPC — Socket TCP
// Compile: gcc -o client_mahasiswa client_mahasiswa.c
// Jalankan: ./client_mahasiswa (setelah server berjalan)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT        9090
#define IP          "127.0.0.1"
#define BUFFER_SIZE 256

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char nrp[15];
    char buffer[BUFFER_SIZE];

    printf("=== PORTAL CEK NILAI TEKNOLOGI INFORMASI ITS ===\n");
    printf("Terhubung ke server di %s:%d\n\n", IP, PORT);

    // Minta input NRP dari user
    printf("Masukkan NRP: ");
    scanf("%14s", nrp);

    // 1. Buat socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Gagal membuat socket");
        exit(EXIT_FAILURE);
    }

    // 2. Konfigurasi alamat server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port   = htons(PORT);

    if (inet_pton(AF_INET, IP, &serv_addr.sin_addr) <= 0) {
        perror("Alamat tidak valid");
        exit(EXIT_FAILURE);
    }

    // 3. Connect ke server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Koneksi ke server gagal. Pastikan server sudah berjalan!");
        exit(EXIT_FAILURE);
    }

    // 4. Kirim NRP ke server
    send(sock, nrp, strlen(nrp), 0);

    // 5. Baca respons dari server
    memset(buffer, 0, sizeof(buffer));
    int bytes_read = read(sock, buffer, sizeof(buffer));
    if (bytes_read > 0) {
        printf("\n[SERVER MENJAWAB]: %s\n", buffer);
    } else {
        printf("[Error] Tidak ada respons dari server.\n");
    }

    close(sock);
    printf("\nKoneksi ditutup. Sampai jumpa!\n");

    return 0;
}
