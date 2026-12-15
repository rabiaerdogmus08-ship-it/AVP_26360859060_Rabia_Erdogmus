#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

double sayiAl(const char *mesaj);
int tamSayiAl(const char *mesaj);
void tutanakBaslikYaz(const char *muhendis, const char *sicil, int deneyNo, const char *deneyAdi);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void isiMiktariDeneyi(const char **malzemeler, const double *c, const double *m, const double *dT, const char *muhendis, const char *sicil);
void sicaklikDegisimiDeneyi(const char **malzemeler, const double *c, const double *Q, const double *m, const char *muhendis, const char *sicil);
void kutleOlcumDeneyi(const char **malzemeler, const double *rho, const double *V, const char *muhendis, const char *sicil);
void isiSigasiDeneyi(const char **malzemeler, const double *rho, const double *c, const double *V, const char *muhendis, const char *sicil);
void boycaUzamaDeneyi(const char **malzemeler, const double *alpha, const double *L0, const double *dT, const char *muhendis, const char *sicil);
void hacimceGenlesmeDeneyi(const char **malzemeler, const double *alpha, const double *V0, const double *dT, const char *muhendis, const char *sicil);
void isiIletimiDeneyi(const char **malzemeler, const double *k, const double *A, const double *d, const double *T1, const double *T2, const char *muhendis, const char *sicil);
void isiticiSuresiDeneyi(const char **malzemeler, const double *c, const double *m, const double *dT, const double *P, const char *muhendis, const char *sicil);
void isilDengeDeneyi(const char **malzemeler, const double *c, const double *m1, const double *T1, const double *m2, const double *T2, const char *muhendis, const char *sicil);
static void metinOku(const char *mesaj, char *tampon, size_t boyut) {
    size_t len;
    int satirBitti;
    int ch;
    do {
        printf("%s", mesaj);
        if (fgets(tampon, (int)boyut, stdin) == NULL) {
            *tampon = '\0';
            break;
        }
        len = strlen(tampon);
        satirBitti = 0;
        if (len > 0 && *(tampon + len - 1) == '\n') {
            satirBitti = 1;
        }
        while (len > 0 && (*(tampon + len - 1) == '\n' || *(tampon + len - 1) == '\r')) {
            *(tampon + len - 1) = '\0';
            len--;
        }
        if (!satirBitti) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        if (len == 0) {
            printf("Uyari: Bu alan bos birakilamaz.\n");
        }
    } while (len == 0);
}

double sayiAl(const char *mesaj) {
    double deger;
    int ch;
    int gecerli;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%lf", &deger) == 1) {
            gecerli = 1;
            ch = getchar();
            while (ch != '\n' && ch != EOF) {
                if (ch != ' ' && ch != '\t' && ch != '\r') {
                    gecerli = 0;
                }
                ch = getchar();
            }
            if (gecerli) {
                return deger;
            }
            printf("Gecersiz giris! Lutfen sadece sayisal bir deger giriniz.\n");
        } else {
            if (feof(stdin)) {
                return 0.0;
            }
            printf("Gecersiz giris! Lutfen sayisal bir deger giriniz.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    }
}

int tamSayiAl(const char *mesaj) {
    int deger;
    int ch;
    int gecerli;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%d", &deger) == 1) {
            gecerli = 1;
            ch = getchar();
            while (ch != '\n' && ch != EOF) {
                if (ch != ' ' && ch != '\t' && ch != '\r') {
                    gecerli = 0;
                }
                ch = getchar();
            }
            if (gecerli) {
                return deger;
            }
            printf("Gecersiz giris! Lutfen sadece tam sayi giriniz.\n");
        } else {
            if (feof(stdin)) {
                return 0;
            }
            printf("Gecersiz giris! Lutfen tam sayi giriniz.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    }
}

void tutanakBaslikYaz(const char *muhendis, const char *sicil, int deneyNo, const char *deneyAdi) {
    printf("\n============================================================\n");
    printf("                     DENEY TUTANAGI                         \n");
    printf("============================================================\n");
    printf("Deney No      : %d\n", deneyNo);
    printf("Deney Adi     : %s\n", deneyAdi);
    printf("Muhendis      : %s\n", muhendis);
    printf("Sicil No      : %s\n", sicil);
    printf("------------------------------------------------------------\n");
}
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    if (n <= 0 || sonuclar == NULL) {
        *maxIndis = 0;
        *minIndis = 0;
        return;
    }
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void isiMiktariDeneyi(const char **malzemeler, const double *c, const double *m, const double *dT, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double kutle = *m;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    kutle = (kutle < 0) ? -kutle : kutle;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = kutle * (*(c + i)) * (*dT);
    }
    tutanakBaslikYaz(muhendis, sicil, 1, "Isi Miktari Hesabi (Q = m * c * dT)");
    printf("Parametreler  : m = %.2f kg, dT = %.2f C\n", kutle, *dT);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek Q   : %s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk Q    : %s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    if (*dT < 0.0) {
        printf("Yorum         : Sicaklik dustugu icin cisim isi verdi.\n");
    } else if (*dT > 0.0) {
        printf("Yorum         : Sicaklik arttigi icin cisim isi aldi.\n");
    } else {
        printf("Yorum         : Sicaklik degismedigi icin isi alisverisi olmadi.\n");
    }
    printf("============================================================\n");

    free(sonuclar);
}

void sicaklikDegisimiDeneyi(const char **malzemeler, const double *c, const double *Q, const double *m, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double kutle = *m;
    int i;
    int maxIndis = 0;
    int minIndis = 0;

    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    kutle = (kutle < 0) ? -kutle : kutle;
    while (kutle == 0.0) {
        printf("Uyari: Kutle 0 olamaz! Sifira bolme hatasini onlemek icin yeni deger giriniz.\n");
        kutle = sayiAl("Kutle m (kg): ");
        kutle = (kutle < 0) ? -kutle : kutle;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / (kutle * (*(c + i)));
    }

    tutanakBaslikYaz(muhendis, sicil, 2, "Sicaklik Degisimi Hesabi (dT = Q / (m * c))");
    printf("Parametreler  : Q = %.2f J, m = %.2f kg\n", *Q, kutle);
    printf("------------------------------------------------------------\n");

    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek dT  : %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk dT   : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*Q > 0.0) {
        printf("Yorum         : Sisteme isi verildigi icin sicaklik artti.\n");
    } else if (*Q < 0.0) {
        printf("Yorum         : Sistemden isi cekildigi icin sicaklik azaldi.\n");
    } else {
        printf("Yorum         : Q = 0 oldugu icin sicaklik degisimi olmadi.\n");
    }
    printf("============================================================\n");

    free(sonuclar);
}

void kutleOlcumDeneyi(const char **malzemeler, const double *rho, const double *V, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double hacim = *V;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    hacim = (hacim < 0) ? -hacim : hacim;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * hacim;
    }

    tutanakBaslikYaz(muhendis, sicil, 3, "Kutle Olcumu Hesabi (m = rho * V)");
    printf("Parametreler  : V = %.4f m^3\n", hacim);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek m   : %s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk m    : %s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum         : Ayni hacimde kutle, ozkutle ile dogru orantilidir.\n");
    printf("============================================================\n");
    free(sonuclar);
}

void isiSigasiDeneyi(const char **malzemeler, const double *rho, const double *c, const double *V, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double hacim = *V;
    double kutle;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    hacim = (hacim < 0) ? -hacim : hacim;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(rho + i)) * hacim;
        *(sonuclar + i) = kutle * (*(c + i));
    }
    tutanakBaslikYaz(muhendis, sicil, 4, "Isi Sigasi Hesabi (C = rho * V * c)");
    printf("Parametreler  : V = %.4f m^3\n", hacim);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek C   : %s (%.2f J/K)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk C    : %s (%.2f J/K)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum         : Isi sigasi buyuk olan malzemenin sicakligini degistirmek daha zordur.\n");
    printf("============================================================\n");
    free(sonuclar);
}
void boycaUzamaDeneyi(const char **malzemeler, const double *alpha, const double *L0, const double *dT, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double ilkBoy = *L0;
    double dL_m;
    double dL_mm;
    double L;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    ilkBoy = (ilkBoy < 0) ? -ilkBoy : ilkBoy;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        dL_m = ilkBoy * (*(alpha + i)) * (*dT);
        dL_mm = dL_m * 1000.0;
        *(sonuclar + i) = dL_mm;
    }
    tutanakBaslikYaz(muhendis, sicil, 5, "Boyca Uzama Hesabi (dL = L0 * alpha * dT)");
    printf("Parametreler  : L0 = %.4f m, dT = %.2f C\n", ilkBoy, *dT);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        L = ilkBoy + (*(sonuclar + i) / 1000.0);
        printf("%-12s : dL = %.2f mm, L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L);
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek dL  : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk dL   : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    if (*dT > 0.0) {
        printf("Yorum         : Sicaklik arttigi icin malzemelerde boyca uzama olustu.\n");
    } else if (*dT < 0.0) {
        printf("Yorum         : Sicaklik dustugu icin malzemelerde boyca kisalma olustu.\n");
    } else {
        printf("Yorum         : Sicaklik degismedigi icin boyda degisim olmadi.\n");
    }
    printf("============================================================\n");

    free(sonuclar);
}

void hacimceGenlesmeDeneyi(const char **malzemeler, const double *alpha, const double *V0, const double *dT, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double ilkHacim = *V0;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    ilkHacim = (ilkHacim < 0) ? -ilkHacim : ilkHacim;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ilkHacim * (3.0 * (*(alpha + i))) * (*dT) * 1000000.0;
    }
    tutanakBaslikYaz(muhendis, sicil, 6, "Hacimce Genlesme Hesabi (dV = V0 * 3 * alpha * dT)");
    printf("Parametreler  : V0 = %.4f m^3, dT = %.2f C\n", ilkHacim, *dT);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek dV  : %s (%.2f cm^3)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk dV   : %s (%.2f cm^3)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    if (*dT > 0.0) {
        printf("Yorum         : Sicaklik artisi nedeniyle hacimce genlesme gozlendi.\n");
    } else if (*dT < 0.0) {
        printf("Yorum         : Sicaklik azalisi nedeniyle hacimce buzulme gozlendi.\n");
    } else {
        printf("Yorum         : Sicaklik degisimi olmadigi icin hacim degismedi.\n");
    }
    printf("============================================================\n");
    free(sonuclar);
}

void isiIletimiDeneyi(const char **malzemeler, const double *k, const double *A, const double *d, const double *T1, const double *T2, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double alan = *A;
    double kalinlik = *d;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    alan = (alan < 0) ? -alan : alan;
    kalinlik = (kalinlik < 0) ? -kalinlik : kalinlik;
    while (kalinlik == 0.0) {
        printf("Uyari: Kalinlik 0 olamaz! Sifira bolme hatasini onlemek icin yeni deger giriniz.\n");
        kalinlik = sayiAl("Kalinlik d (m): ");
        kalinlik = (kalinlik < 0) ? -kalinlik : kalinlik;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(k + i)) * alan * ((*T1) - (*T2)) / kalinlik;
    }
    tutanakBaslikYaz(muhendis, sicil, 7, "Isi Iletimi Hizi Hesabi (P = k * A * (T1 - T2) / d)");
    printf("Parametreler  : A = %.4f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C\n", alan, kalinlik, *T1, *T2);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek P   : %s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk P    : %s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    if (*T1 > *T2) {
        printf("Yorum         : T1 > T2 oldugu icin isi akisi 1. yuzeyden 2. yuzeye dogrudur.\n");
    } else if (*T1 < *T2) {
        printf("Yorum         : T1 < T2 oldugu icin isi akisi 2. yuzeyden 1. yuzeye dogrudur.\n");
    } else {
        printf("Yorum         : Sicakliklar esit oldugu icin net isi iletimi olmadi.\n");
    }
    printf("============================================================\n");
    free(sonuclar);
}

void isiticiSuresiDeneyi(const char **malzemeler, const double *c, const double *m, const double *dT, const double *P, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double kutle = *m;
    double sicaklikFarki = *dT;
    double guc = *P;
    int toplamSn;
    int dk;
    int sn;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    kutle = (kutle < 0) ? -kutle : kutle;
    while (sicaklikFarki < 0.0) {
        printf("Uyari: Isitici suresi deneyinde sicaklik farki (dT) negatif olamaz!\n");
        sicaklikFarki = sayiAl("Sicaklik farki dT (C): ");
    }
    guc = (guc < 0) ? -guc : guc;
    while (guc == 0.0) {
        printf("Uyari: Isitici gucu 0 olamaz! Sifira bolme hatasini onlemek icin yeni deger giriniz.\n");
        guc = sayiAl("Isitici gucu P (W): ");
        guc = (guc < 0) ? -guc : guc;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (kutle * (*(c + i)) * sicaklikFarki) / guc;
    }
    tutanakBaslikYaz(muhendis, sicil, 8, "Isitici Suresi Hesabi (t = (m * c * dT) / P)");
    printf("Parametreler  : m = %.2f kg, dT = %.2f C, P = %.2f W\n", kutle, sicaklikFarki, guc);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        toplamSn = (int)(*(sonuclar + i) + 0.5);
        dk = toplamSn / 60;
        sn = toplamSn % 60;
        printf("%-12s : %.2f s (%d dk : %02d sn)\n", *(malzemeler + i), *(sonuclar + i), dk, sn);
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    toplamSn = (int)(*(sonuclar + maxIndis) + 0.5);
    printf("En Uzun Sure  : %s (%.2f s, %d dk : %02d sn)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), toplamSn / 60, toplamSn % 60);
    toplamSn = (int)(*(sonuclar + minIndis) + 0.5);
    printf("En Kisa Sure  : %s (%.2f s, %d dk : %02d sn)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), toplamSn / 60, toplamSn % 60);
    printf("Yorum         : Ozgul isisi yuksek olan malzemenin isinma suresi daha uzundur.\n");
    printf("============================================================\n");
    free(sonuclar);
}
void isilDengeDeneyi(const char **malzemeler, const double *c, const double *m1, const double *T1, const double *m2, const double *T2, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    double kutle1 = *m1;
    double kutle2 = *m2;
    int i;
    int maxIndis = 0;
    int minIndis = 0;
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    kutle1 = (kutle1 < 0) ? -kutle1 : kutle1;
    kutle2 = (kutle2 < 0) ? -kutle2 : kutle2;
    while (kutle1 == 0.0 && kutle2 == 0.0) {
        printf("Uyari: Malzeme ve su kutlesi ayni anda 0 olamaz!\n");
        kutle1 = sayiAl("Malzeme kutlesi m1 (kg): ");
        kutle1 = (kutle1 < 0) ? -kutle1 : kutle1;
        kutle2 = sayiAl("Su kutlesi m2 (kg): ");
        kutle2 = (kutle2 < 0) ? -kutle2 : kutle2;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (kutle1 * (*(c + i)) * (*T1) + kutle2 * C_SU * (*T2)) / (kutle1 * (*(c + i)) + kutle2 * C_SU);
    }
    tutanakBaslikYaz(muhendis, sicil, 9, "Isil Denge Sicakligi Hesabi (Su ile)");
    printf("Parametreler  : m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C\n", kutle1, *T1, kutle2, *T2);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En Yuksek Tson: %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En Dusuk Tson : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    if (*T1 > *T2) {
        printf("Yorum         : Baslangicta malzeme daha sicak oldugu icin malzeme isi verdi, su isi aldi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum         : Baslangicta su daha sicak oldugu icin su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum         : Baslangic sicakliklari esit oldugu icin isi alisverisi olmadi.\n");
    }
    printf("============================================================\n");
    free(sonuclar);
}

int main(void) {
    const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
    double ozgulIsi[8] = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    double ozkutle[8] = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    double uzamaKatsayisi[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double isiIletkenligi[8] = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};
    char muhendis[100];
    char sicil[50];
    int secim;
    int deneySayisi = 0;
    double m;
    double m1;
    double m2;
    double dT;
    double Q;
    double V;
    double V0;
    double L0;
    double A;
    double d;
    double T1;
    double T2;
    double P;
    printf("============================================================\n");
    printf("          KONSOL TABANLI ISIL DENEY SIMULASYONU             \n");
    printf("============================================================\n");
    metinOku("Muhendis Adi Soyadi : ", muhendis, sizeof(muhendis));
    metinOku("Sicil Numarasi      : ", sicil, sizeof(sicil));
    do {
        printf("\n-------------------- DENEY MENUSU --------------------------\n");
        printf("1. Isi Miktari Hesabi (Q = m * c * dT)\n");
        printf("2. Sicaklik Degisimi Hesabi (dT = Q / (m * c))\n");
        printf("3. Kutle Olcumu Hesabi (m = rho * V)\n");
        printf("4. Isi Sigasi Hesabi (C = rho * V * c)\n");
        printf("5. Boyca Uzama Hesabi (dL = L0 * alpha * dT)\n");
        printf("6. Hacimce Genlesme Hesabi (dV = V0 * 3 * alpha * dT)\n");
        printf("7. Isi Iletimi Hizi Hesabi (P = k * A * (T1 - T2) / d)\n");
        printf("8. Isitici Suresi Hesabi (t = (m * c * dT) / P)\n");
        printf("9. Isil Denge Sicakligi Hesabi (Su ile)\n");
        printf("0. Cikis\n");
        printf("------------------------------------------------------------\n");
        secim = tamSayiAl("Seciminiz (0-9): ");
        if (secim == 1) {
            m = sayiAl("Kutle m (kg): ");
            m = (m < 0) ? -m : m;
            dT = sayiAl("Sicaklik degisimi dT (C): ");
            isiMiktariDeneyi(malzemeler, ozgulIsi, &m, &dT, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 2) {
            Q = sayiAl("Isi miktari Q (J): ");
            m = sayiAl("Kutle m (kg): ");
            m = (m < 0) ? -m : m;
            sicaklikDegisimiDeneyi(malzemeler, ozgulIsi, &Q, &m, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 3) {
            V = sayiAl("Hacim V (m^3): ");
            V = (V < 0) ? -V : V;
            kutleOlcumDeneyi(malzemeler, ozkutle, &V, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 4) {
            V = sayiAl("Hacim V (m^3): ");
            V = (V < 0) ? -V : V;
            isiSigasiDeneyi(malzemeler, ozkutle, ozgulIsi, &V, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 5) {
            L0 = sayiAl("Ilk boy L0 (m): ");
            L0 = (L0 < 0) ? -L0 : L0;
            dT = sayiAl("Sicaklik degisimi dT (C): ");
            boycaUzamaDeneyi(malzemeler, uzamaKatsayisi, &L0, &dT, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 6) {
            V0 = sayiAl("Ilk hacim V0 (m^3): ");
            V0 = (V0 < 0) ? -V0 : V0;
            dT = sayiAl("Sicaklik degisimi dT (C): ");
            hacimceGenlesmeDeneyi(malzemeler, uzamaKatsayisi, &V0, &dT, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 7) {
            A = sayiAl("Kesit alani A (m^2): ");
            A = (A < 0) ? -A : A;
            d = sayiAl("Kalinlik d (m): ");
            d = (d < 0) ? -d : d;
            T1 = sayiAl("1. yuzey sicakligi T1 (C): ");
            T2 = sayiAl("2. yuzey sicakligi T2 (C): ");
            isiIletimiDeneyi(malzemeler, isiIletkenligi, &A, &d, &T1, &T2, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 8) {
            m = sayiAl("Kutle m (kg): ");
            m = (m < 0) ? -m : m;
            dT = sayiAl("Sicaklik farki dT (C): ");
            P = sayiAl("Isitici gucu P (W): ");
            P = (P < 0) ? -P : P;
            isiticiSuresiDeneyi(malzemeler, ozgulIsi, &m, &dT, &P, muhendis, sicil);
            deneySayisi++;
        } else if (secim == 9) {
            m1 = sayiAl("Malzeme kutlesi m1 (kg): ");
            m1 = (m1 < 0) ? -m1 : m1;
            T1 = sayiAl("Malzeme baslangic sicakligi T1 (C): ");
            m2 = sayiAl("Su kutlesi m2 (kg): ");
            m2 = (m2 < 0) ? -m2 : m2;
            T2 = sayiAl("Su baslangic sicakligi T2 (C): ");
            isilDengeDeneyi(malzemeler, ozgulIsi, &m1, &T1, &m2, &T2, muhendis, sicil);
            deneySayisi++;
        } else if (secim != 0) {
            printf("Gecersiz secim! Lutfen 0 ile 9 arasinda bir secenek giriniz.\n");
        }
    } while (secim != 0);
    printf("\n============================================================\n");
    printf("                     OTURUM OZETI                           \n");
    printf("============================================================\n");
    printf("Muhendis        : %s\n", muhendis);
    printf("Sicil No        : %s\n", sicil);
    printf("Yapilan Deney   : %d\n", deneySayisi);
    printf("Program sonlandirildi.\n");
    printf("============================================================\n");
    return 0;
}
