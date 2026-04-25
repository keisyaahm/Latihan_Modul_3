// Kunci Jawaban Soal 1 — "Para Koki Restoran"
// Topik: Thread & Mutex
// Compile: gcc -pthread -o koki koki.c

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Variabel global bersama
int total_pesanan = 0;
pthread_mutex_t lock;

// Struct untuk mengirim data ke tiap thread
typedef struct {
    char nama[20];
} ArgKoki;

void *koki_bekerja(void *arg) {
    ArgKoki *data = (ArgKoki *)arg;

    for (int i = 1; i <= 5; i++) {
        pthread_mutex_lock(&lock);

        printf("[%s] sedang memasak pesanan ke-%d...\n", data->nama, i);
        total_pesanan++;
        printf("[%s] selesai! Total pesanan sekarang: %d\n", data->nama, total_pesanan);

        pthread_mutex_unlock(&lock);
        usleep(100000); // sedikit delay agar output lebih terlihat bergantian
    }

    return NULL;
}

int main() {
    pthread_t tid[3];

    // Inisialisasi mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        fprintf(stderr, "Gagal inisialisasi mutex!\n");
        return 1;
    }

    // Siapkan argumen untuk tiap koki
    ArgKoki koki[3];
    snprintf(koki[0].nama, sizeof(koki[0].nama), "Chef A");
    snprintf(koki[1].nama, sizeof(koki[1].nama), "Chef B");
    snprintf(koki[2].nama, sizeof(koki[2].nama), "Chef C");

    printf("=== Warung Concurrency Dibuka! ===\n\n");

    // Buat 3 thread
    for (int i = 0; i < 3; i++) {
        if (pthread_create(&tid[i], NULL, koki_bekerja, (void *)&koki[i]) != 0) {
            fprintf(stderr, "Gagal membuat thread ke-%d!\n", i);
            return 1;
        }
    }

    // Tunggu semua thread selesai
    for (int i = 0; i < 3; i++) {
        pthread_join(tid[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    printf("\nSemua koki selesai! Total pesanan hari ini: %d\n", total_pesanan);

    return 0;
}
