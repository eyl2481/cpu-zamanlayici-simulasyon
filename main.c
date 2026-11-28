#include <stdio.h>

int sayac = 0;
int degisim = 0;
int son_islem = -1;
int satir_sayisi = 0;

// Yazan: Eylul - Yeni algoritma oncesi sayaclari sifirlar
void sifirla() {
    sayac = 0;
    degisim = 0;
    son_islem = -1;
    satir_sayisi = 0;
}

// Yazan: Eylul - Gantt semasini yazdirir ve baglam degisimini sayar
void gantt_ciz(int islem_no, int basla, int bitir) {
    static int toplam_blok = 0;
    toplam_blok++;

    if (islem_no == 0) {
        printf("[BOS %d-%d] ", basla, bitir);
    } else {
        printf("[P%d %d-%d] ", islem_no, basla, bitir);
        if (son_islem != -1 && son_islem != islem_no) {
            degisim++;
        }
        son_islem = islem_no;
    }

    satir_sayisi++;
    if (satir_sayisi == 6) {
        printf("\n");
        satir_sayisi = 0;
    }
}

// Yazan: Eylul - Ortalama bekleme ve donus surelerini pointer ile hesaplar
void ortalamalar(int adet, int donus[], int bekleme[], float *ort_bek, float *ort_don) {
    int i;
    float top_b = 0, top_d = 0;

    for (i = 0; i < adet; i++) {
        top_b = top_b + bekleme[i];
        top_d = top_d + donus[i];
    }

    *ort_bek = top_b / adet;
    *ort_don = top_d / adet;
}

// Yazan: Eylul - Sonuclari P1'den baslayarak sirayla tabloya yazdirir
void tablo_bas(int adet, int sira[], int gelis[], int sure[], int bitis[], int donus[], int bekleme[]) {
    int i, j;
    printf("\n\nNo\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 1; i <= adet; i++) {
        for (j = 0; j < adet; j++) {
            if (sira[j] == i) {
                printf("P%d\t%d\t%d\t%d\t%d\t%d\n", sira[j], gelis[j], sure[j], bitis[j], donus[j], bekleme[j]);
            }
        }
    }
}

// Yazan: Eylul - FCFS (Ilk Gelen Ilk Calisir) algoritmasi
void fcfs(int adet, int ana_gelis[], int ana_sure[], float *ob, float *od) {
    int sira[50], gelis[50], sure[50], bitis[50], donus[50], bekleme[50];
    int i, j, yedek;

    sifirla();
    printf("\n--- FCFS ---\n");

    for (i = 0; i < adet; i++) {
        sira[i] = i + 1;
        gelis[i] = ana_gelis[i];
        sure[i] = ana_sure[i];
    }

    // Gelis zamanina gore kucukten buyuge sirala
    for (i = 0; i < adet - 1; i++) {
        for (j = 0; j < adet - 1; j++) {
            if (gelis[j] > gelis[j + 1] || (gelis[j] == gelis[j + 1] && sira[j] > sira[j + 1])) {
                yedek = gelis[j]; gelis[j] = gelis[j + 1]; gelis[j + 1] = yedek;
                yedek = sure[j];  sure[j] = sure[j + 1];   sure[j + 1] = yedek;
                yedek = sira[j];  sira[j] = sira[j + 1];   sira[j + 1] = yedek;
            }
        }
    }

    for (i = 0; i < adet; i++) {
        if (sayac < gelis[i]) {
            gantt_ciz(0, sayac, gelis[i]);
            sayac = gelis[i];
        }
        gantt_ciz(sira[i], sayac, sayac + sure[i]);
        sayac = sayac + sure[i];
        bitis[i] = sayac;
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - sure[i];
    }

    tablo_bas(adet, sira, gelis, sure, bitis, donus, bekleme);
    ortalamalar(adet, donus, bekleme, ob, od);
    printf("\nOrt. Bekleme: %.2f | Ort. Donus: %.2f | Baglam Degisimi: %d\n", *ob, *od, degisim);
}

// Yazan: Eylul - SJF (En Kisa Is Once) algoritmasi
void sjf(int adet, int gelis[], int sure[], float *ob, float *od) {
    int sira[50], bitis[50], donus[50], bekleme[50], bitti[50];
    int biten = 0, i, secilen, min_sure, min_gelis;

    sifirla();
    printf("\n--- SJF ---\n");

    for (i = 0; i < adet; i++) {
        sira[i] = i + 1;
        bitti[i] = 0;
    }

    while (biten < adet) {
        secilen = -1;
        min_sure = 10000;

        for (i = 0; i < adet; i++) {
            if (bitti[i] == 0 && gelis[i] <= sayac) {
                if (sure[i] < min_sure) {
                    min_sure = sure[i];
                    secilen = i;
                }
                if (sure[i] == min_sure && secilen != -1) {
                    if (gelis[i] < gelis[secilen]) {
                        secilen = i;
                    }
                    if (gelis[i] == gelis[secilen] && sira[i] < sira[secilen]) {
                        secilen = i;
                    }
                }
            }
        }

        if (secilen == -1) {
            min_gelis = 10000;
            for (i = 0; i < adet; i++) {
                if (bitti[i] == 0 && gelis[i] < min_gelis) {
                    min_gelis = gelis[i];
                }
            }
            gantt_ciz(0, sayac, min_gelis);
            sayac = min_gelis;
        } else {
            gantt_ciz(sira[secilen], sayac, sayac + sure[secilen]);
            sayac = sayac + sure[secilen];
            bitis[secilen] = sayac;
            donus[secilen] = bitis[secilen] - gelis[secilen];
            bekleme[secilen] = donus[secilen] - sure[secilen];
            bitti[secilen] = 1;
            biten++;
        }
    }

    tablo_bas(adet, sira, gelis, sure, bitis, donus, bekleme);
    ortalamalar(adet, donus, bekleme, ob, od);
    printf("\nOrt. Bekleme: %.2f | Ort. Donus: %.2f | Baglam Degisimi: %d\n", *ob, *od, degisim);
}

// Yazan: Eylul - Round Robin (Tur Tabanli) algoritmasi
void rr(int adet, int gelis[], int sure[], int q, float *ob, float *od) {
    int sira[50], kalan_sure[50], bitis[50], donus[50], bekleme[50];
    int biten = 0, i, calisti, parca, min_gelis;

    sifirla();
    printf("\n--- ROUND ROBIN ---\n");

    for (i = 0; i < adet; i++) {
        sira[i] = i + 1;
        kalan_sure[i] = sure[i];
    }

    while (biten < adet) {
        calisti = 0;

        for (i = 0; i < adet; i++) {
            if (kalan_sure[i] > 0 && gelis[i] <= sayac) {
                calisti = 1;
                if (kalan_sure[i] > q) {
                    parca = q;
                } else {
                    parca = kalan_sure[i];
                }

                gantt_ciz(sira[i], sayac, sayac + parca);
                sayac = sayac + parca;
                kalan_sure[i] = kalan_sure[i] - parca;

                if (kalan_sure[i] == 0) {
                    biten++;
                    bitis[i] = sayac;
                    donus[i] = bitis[i] - gelis[i];
                    bekleme[i] = donus[i] - sure[i];
                }
            }
        }

        if (calisti == 0) {
            min_gelis = 10000;
            for (i = 0; i < adet; i++) {
                if (kalan_sure[i] > 0 && gelis[i] < min_gelis) {
                    min_gelis = gelis[i];
                }
            }
            gantt_ciz(0, sayac, min_gelis);
            sayac = min_gelis;
        }
    }

    tablo_bas(adet, sira, gelis, sure, bitis, donus, bekleme);
    ortalamalar(adet, donus, bekleme, ob, od);
    printf("\nOrt. Bekleme: %.2f | Ort. Donus: %.2f | Baglam Degisimi: %d\n", *ob, *od, degisim);
}

// Yazan: Eylul - Ana fonksiyon
int main() {
    int adet, q, i;
    int gelis[50], sure[50];
    float b1, d1, b2, d2, b3, d3;

    printf("Surec sayisi: ");
    scanf("%d", &adet);

    for (i = 0; i < adet; i++) {
        printf("P%d gelis ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &sure[i]);
    }

    printf("Quantum suresi: ");
    scanf("%d", &q);

    fcfs(adet, gelis, sure, &b1, &d1);
    sjf(adet, gelis, sure, &b2, &d2);
    rr(adet, gelis, sure, q, &b3, &d3);

    printf("\n--- KARSILASTIRMA ---\n");
    printf("FCFS: %.2f | SJF: %.2f | RR: %.2f\n", b1, b2, b3);

    if (b1 <= b2 && b1 <= b3) {
        printf("En dusuk ortalama bekleme: FCFS\n");
    } else if (b2 <= b1 && b2 <= b3) {
        printf("En dusuk ortalama bekleme: SJF\n");
    } else {
        printf("En dusuk ortalama bekleme: Round Robin\n");
    }

    return 0;
}
