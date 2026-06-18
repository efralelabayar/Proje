#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define KOLTUK_SAYISI 20

// ANSI Renk Kodları
#define RENK_SIFIRLA "\033[0m"
#define RENK_KIRMIZI  "\033[1;31m" 
#define RENK_YESIL    "\033[1;32m" 
#define RENK_MAVI     "\033[1;34m" 
#define RENK_SARI     "\033[1;33m"

typedef struct {
    int id;
    bool dolu;
} Koltuk;

// Durakta yolcu inme/binme simülasyonu
void durakSimulasyonu(Koltuk otobus[]) {
    for (int i = 0; i < KOLTUK_SAYISI; i++) {
        if (rand() % 100 < 35) {
            otobus[i].dolu = !otobus[i].dolu;
        }
    }
}

// Otobüsün istatistiklerini hesaplayan fonksiyon
void raporuYazdir(Koltuk otobus[]) {
    int doluSayisi = 0;
    for (int i = 0; i < KOLTUK_SAYISI; i++) {
        if (otobus[i].dolu) doluSayisi++;
    }
    int bosSayisi = KOLTUK_SAYISI - doluSayisi;
    float dolulukOrani = ((float)doluSayisi / KOLTUK_SAYISI) * 100;

    printf(RENK_SARI "\n--- ANLIK OTOBÜS RAPORU ---\n" RENK_SIFIRLA);
    printf("Toplam Koltuk : %d\n", KOLTUK_SAYISI);
    printf("Dolu Koltuk   : " RENK_KIRMIZI "%d\n" RENK_SIFIRLA, doluSayisi);
    printf("Boş Koltuk    : " RENK_YESIL "%d\n" RENK_SIFIRLA, bosSayisi);
    printf("Doluluk Oranı : %%.1f\n", dolulukOrani);
    printf(RENK_SARI "---------------------------\n" RENK_SIFIRLA);
}

// Verileri dosyaya kaydeden fonksiyon (File I/O)
void dosyayaKaydet(Koltuk otobus[], char* durakAdi) {
    FILE *dosya = fopen("otobus_raporu.txt", "w");
    if (dosya == NULL) {
        printf("\nDosya açılırken hata oluştu!\n");
        return;
    }

    int doluSayisi = 0;
    for (int i = 0; i < KOLTUK_SAYISI; i++) {
        if (otobus[i].dolu) doluSayisi++;
    }

    fprintf(dosya, "========== İETT RAPOR DOSYASI ==========\n");
    fprintf(dosya, "Rapor Tarihi  : 11 Haziran 2026\n");
    fprintf(dosya, "Son Durak     : %s\n", durakAdi);
    fprintf(dosya, "Doluluk Oranı : %%.1f\n", ((float)doluSayisi / KOLTUK_SAYISI) * 100);
    fprintf(dosya, "----------------------------------------\n");
    fprintf(dosya, "KOLTUK DETAYLARI:\n");

    for (int i = 0; i < KOLTUK_SAYISI; i++) {
        fprintf(dosya, "Koltuk %02d: %s\n", otobus[i].id, otobus[i].dolu ? "DOLU" : "BOS");
    }
    fprintf(dosya, "========================================\n");

    fclose(dosya); // Dosyayı kapatmayı unutmamak şart
    printf(RENK_YESIL "\nRapor 'otobus_raporu.txt' dosyasına başarıyla kaydedildi!\n" RENK_SIFIRLA);
}

// Otobüsü kuşbakışı ekrana çizme fonksiyonu
void otobusuCiz(Koltuk otobus[], char* durakAdi) {
    printf("\033[H\033[J"); // Ekranı temizle

    printf(RENK_MAVI "=========================================\n" RENK_SIFIRLA);
    printf("   İETT AKILLI OTOBÜS PANELİ\n");
    printf("   Mevcut Durak: %s\n", durakAdi);
    printf(RENK_MAVI "=========================================\n\n" RENK_SIFIRLA);

    printf("         [ SOFOR MAHALLI ]\n\n");

    for (int i = 0; i < KOLTUK_SAYISI; i += 4) {
        // Sol taraftaki 2 koltuk
        for (int j = 0; j < 2; j++) {
            if (otobus[i + j].dolu)
                printf(RENK_KIRMIZI "[%02d:Dolu] " RENK_SIFIRLA, otobus[i + j].id);
            else
                printf(RENK_YESIL "[%02d:Bos ] " RENK_SIFIRLA, otobus[i + j].id);
        }

        printf("     "); // Koridor

        // Sağ taraftaki 2 koltuk
        for (int j = 2; j < 4; j++) {
            if (otobus[i + j].dolu)
                printf(RENK_KIRMIZI "[%02d:Dolu] " RENK_SIFIRLA, otobus[i + j].id);
            else
                printf(RENK_YESIL "[%02d:Bos ] " RENK_SIFIRLA, otobus[i + j].id);
        }
        printf("\n"); 
    }
    printf(RENK_MAVI "\n=========================================\n" RENK_SIFIRLA);
}

int main() {
    srand(time(NULL));
    Koltuk otobus[KOLTUK_SAYISI];
    char* duraklar[] = {"Besiktas", "Zincirlikuyu", "Mecidiyekoy", "Caglayan", "Cevizlibag"};
    int mevcutDurakIndis = 0;
    int secim = 0;

    // Koltukları başlangıçta boş ayarla
    for (int i = 0; i < KOLTUK_SAYISI; i++) {
        otobus[i].id = i + 1;
        otobus[i].dolu = false;
    }

    // İlk durağı simüle et
    durakSimulasyonu(otobus);

    while (true) {
        otobusuCiz(otobus, duraklar[mevcutDurakIndis]);
        
        // Menü Seçenekleri
        printf("\n" RENK_SARI "--- YÖNETİM MENÜSÜ ---\n" RENK_SIFIRLA);
        printf("[1] Sonraki Durağa İlerle\n");
        printf("[2] Doluluk Raporunu Göster\n");
        printf("[3] Koltuk Durumunu Manuel Değiştir\n");
        printf("[4] Raporu Dosyaya Kaydet (.txt)\n");
        printf("[5] Seferi Bitir ve Çık\n");
        printf("Seçiminiz: ");
        
        if (scanf("%d", &secim) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (secim == 1) {
            if (mevcutDurakIndis < 4) {
                mevcutDurakIndis++;
                durakSimulasyonu(otobus);
            } else {
                printf("\nSon durağa ulaştınız! Yeni durak yok.\n");
                printf("Devam etmek için ENTER'a basın...");
                getchar(); getchar();
            }
        } 
        else if (secim == 2) {
            raporuYazdir(otobus);
            printf("\nMenüye dönmek için ENTER'a basın...");
            getchar(); getchar();
        } 
        else if (secim == 3) {
            int secilenKoltuk;
            printf("\nDurumunu değiştirmek istediğiniz koltuk no (1-%d): ", KOLTUK_SAYISI);
            scanf("%d", &secilenKoltuk);
            
            if (secilenKoltuk >= 1 && secilenKoltuk <= KOLTUK_SAYISI) {
                otobus[secilenKoltuk - 1].dolu = !otobus[secilenKoltuk - 1].dolu;
                printf("\n%d numaralı koltuk durumu güncellendi!\n", secilenKoltuk);
            } else {
                printf("\nGeçersiz koltuk numarası!\n");
            }
            printf("Devam etmek için ENTER'a basın...");
            getchar(); getchar();
        } 
        else if (secim == 4) {
            dosyayaKaydet(otobus, duraklar[mevcutDurakIndis]);
            printf("Devam etmek için ENTER'a basın...");
            getchar(); getchar();
        }
        else if (secim == 5) {
            printf("\nSefer sonlandırıldı. İyi günler!\n");
            break;
        }
    }

    return 0;
}