// Kunci Jawaban Soal 3 — "Sistem Pengumuman Nilai Online" (SERVER)
// Topik: RPC — Socket TCP
// Compile: gcc -o server_nilai server_nilai.c
// Jalankan: ./server_nilai (jalankan DULUAN)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT        9090
#define BUFFER_SIZE 256

// Definisi struct data mahasiswa
struct Mahasiswa {
    char nrp[15];
    char nama[50];
    int  nilai;
};

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    int opt = 1;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Data nilai mahasiswa
    struct Mahasiswa data[] = {
        {"5027251058", "Arlita Zahwa Zahida Asmara",    88},
        {"5027251061", "I Ketut Wuda Adikusuma",        75},
        {"5027251064", "I Made Tobby Anantha",          92},
        {"5027251068", "Muhammad Faturrohman",          65},
        {"5027251070", "Sultan Ahmad Maulana",          80},
    };
    int jumlah_data = 5;

    // 1. Buat socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Gagal membuat socket");
        exit(EXIT_FAILURE);
    }

    // 2. Set opsi agar port bisa langsung dipakai ulang
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt gagal");
        exit(EXIT_FAILURE);
    }

    // 3. Konfigurasi alamat
    address.sin_family      = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port        = htons(PORT);

    // 4. Bind socket ke port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind gagal");
        exit(EXIT_FAILURE);
    }

    // 5. Mulai listen
    if (listen(server_fd, 5) < 0) {
        perror("Listen gagal");
        exit(EXIT_FAILURE);
    }

    printf("=== SERVER NILAI TEKNOLOGI INFORMASI ITS ===\n");
    printf("[SERVER] Mendengarkan di port %d...\n\n", PORT);

    // 6. Loop menerima koneksi
    while (1) {
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept gagal");
            continue;
        }

        printf("[SERVER] Client terhubung, menunggu NRP...\n");

        // 7. Baca NRP dari client
        memset(buffer, 0, sizeof(buffer));
        int bytes_read = read(client_fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            printf("[SERVER] Client disconnect sebelum mengirim data.\n");
            close(client_fd);
            continue;
        }
        printf("[SERVER] Menerima NRP: %s\n", buffer);

        // 8. Cari NRP di database
        int ditemukan = 0;
        for (int i = 0; i < jumlah_data; i++) {
            if (strcmp(buffer, data[i].nrp) == 0) {
                snprintf(response, sizeof(response),
                         "Nama: %s | Nilai: %d", data[i].nama, data[i].nilai);
                printf("[SERVER] Mengirim nilai untuk %s\n", data[i].nama);
                ditemukan = 1;
                break;
            }
        }

        if (!ditemukan) {
            snprintf(response, sizeof(response), "NRP tidak ditemukan dalam database.");
            printf("[SERVER] NRP tidak ditemukan.\n");
        }

        // 9. Kirim respons ke client
        send(client_fd, response, strlen(response), 0);
        close(client_fd);
        printf("\n");
    }

    close(server_fd);
    return 0;
}
