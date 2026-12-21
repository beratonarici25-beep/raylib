// KULE SAVUNMA OYUNU
// Amaç: Soldaki kuleyi, sağdan gelen düşmanlara karşı fareyle ateş ederek korumak.
// Genel mantık: Oyun döngüsü her karede önce Guncelle() ile hesapları yapar,
// sonra ciz() ile sonucu ekrana çizer. Bu işlem saniyede 60 kez tekrarlanır.

#include "raylib.h"
#include <math.h>
#include <stdio.h>

// Sabitler: ekran boyutu ve aynı anda bulunabilecek en fazla mermi, düşman ve efekt sayısı
#define EKRAN_GENISLIK 1280
#define EKRAN_YUKSEKLIK 720
#define MAX_MERMI 50
#define MAX_DUSMAN 20
#define MAX_EFEKT 20
// En yüksek skorun tutulduğu dosya
#define SKOR_DOSYASI "skolar.txt"

// Oyunda kullanılan resimler (texture), main içinde bir kez yüklenir
Texture2D olum1;
Texture2D olum2;
Texture2D olum3;
Texture2D arkaplan;
Texture2D kule;
Texture2D namlu;
Texture2D mermi_resmi;
Texture2D zombi1;
Texture2D iskelet;
Texture2D dev;
Texture2D buton_can_resim;
Texture2D buton_hasar_resim;
Texture2D buton_hiz_resim;
// Oyun durumu (0: giriş ekranı, 1: oyun)
int durum = 0;
// Zamanla artan zorluk için sayaç
float zorluk_sayac = 0;
// Mermi hasarı
int mermi_hasar = 1;

// Atış bekleme değerleri
float atis_bekleme = 1.45f;
float atis_sayac = 0;
// Yükseltme butonlarının konum ve boyutları

// Rectangle sırası: x, y, genişlik, yükseklik
Rectangle buton_hiz = {20, 100, 220, 40};
Rectangle buton_can = {20, 150, 220, 40};
Rectangle buton_hasar = {20, 200, 220, 40};

// Oyuncunun coin miktarı
int coin = 100;

// Öldürülen düşman sayaçları
int sayac_dev = 0;
int sayac_zombi = 0;
int sayac_iskelet = 0;

// Skor = öldürülen zombi + iskelet + dev sayısı
int skor = 0;
int en_yuksek_skor = 0;     // Dosyadan okunan rekor
bool skor_kirildi = false;  // Son oyunda rekor kırıldıysa true olur

// Kule canı
int kule_cani = 10;

// Düşman doğma aralığı için değerler
float dusman_bekleme = 2.0f;
float dusman_sayac = 0;
// Ölüm efektinin verileri
typedef struct {
    Vector2 konum;
    float sure;
    bool aktif;

} olum;
// Aynı anda birden fazla ölüm efekti gösterebilmek için dizi
olum olumdizi[MAX_EFEKT];
typedef struct { // Düşmanın verileri
    Vector2 konum;
    Vector2 hiz;
    int tip;
    int can;
    bool aktifmi;

} dusman;
// Tüm düşmanlar bu dizide tutulur, aktif olmayan yerler yeni düşman için tekrar kullanılır
dusman dusmanlar[MAX_DUSMAN];

typedef struct { // Merminin verileri
    Vector2 konum;
    Vector2 hiz;
    bool mermi_aktifmi;

} Mermi;

// Mermiler de aynı mantıkla sabit boyutlu bir dizide tutulur
Mermi mermiler[MAX_MERMI];
// Kulenin canını azaltır. Can pointer ile alındığı için asıl değişkenin değeri değişir
void KulehasarAl(int *can , int miktar){
    *can -= miktar;
}

// Oyun açılırken dosyadaki sayıları okur, toplamları en yüksek skoru verir
void SkorOku(void) {
    int zombi = 0, isk = 0, devler = 0;
    FILE *dosya = fopen(SKOR_DOSYASI, "r");
    if (dosya == NULL) { // Dosya henüz yoksa rekor 0 kabul edilir
        return;
    }
    // Üç sayı da doğru okunduysa rekoru hesapla
    if (fscanf(dosya, "Zombi: %d Iskelet: %d Dev: %d", &zombi, &isk, &devler) == 3) {
        en_yuksek_skor = zombi + isk + devler;
    }
    fclose(dosya);
}

// Oyun bitince bir kez çağrılır: skoru hesaplar, rekor kırıldıysa dosyaya yazar
void SkorKaydet(void) {
    skor = sayac_zombi + sayac_iskelet + sayac_dev;
    skor_kirildi = skor > en_yuksek_skor;
    if (!skor_kirildi) { // Rekor kırılmadıysa dosyadaki eski rekor kalır
        return;
    }
    en_yuksek_skor = skor;
    FILE *dosya = fopen(SKOR_DOSYASI, "w"); // "w" eski rekoru silip yenisini yazar
    if (dosya == NULL) {
        printf("%s dosyasi yazilamadi\n", SKOR_DOSYASI);
        return;
    }
    fprintf(dosya, "Zombi: %d\nIskelet: %d\nDev: %d\nSkor: %d\n", sayac_zombi, sayac_iskelet,
            sayac_dev, skor);
    fclose(dosya);
}

// Oyunun tüm hesapları burada yapılır: ateş etme, hareket, çarpışma, butonlar ve zorluk
void Guncelle(void) {
    // Giriş ekranında SPACE beklenir, basılana kadar oyunun geri kalanı çalışmaz
    if (durum == 0) {
        if (IsKeyPressed(KEY_SPACE)) {
            durum = 1;
        }
        return;
    }
    if (kule_cani <= 0) { // Kule canı bitince oyun durur, R ile yeniden başlar
        if (IsKeyPressed(KEY_R)) {
            // Yeniden başlarken değerler ayarlanır, düşmanlar ve mermiler temizlenir
            mermi_hasar = 1;
            atis_bekleme = 1.45f;
            dusman_bekleme = 2.0f;

            kule_cani = 10;
            coin = 0;
            sayac_zombi = 0;
            sayac_iskelet = 0;
            sayac_dev = 0;
            for (int i = 0; i < MAX_DUSMAN; i++) {
                dusmanlar[i].aktifmi = 0;
            }
            for (int j = 0; j < MAX_MERMI; j++) {
                mermiler[j].mermi_aktifmi = 0;
            }
        }

        return;
    }
    // GetFrameTime son karede geçen süreyi verir, sayaçlar bu süre kadar azalır
    atis_sayac -= GetFrameTime();
    dusman_sayac -= GetFrameTime();
    // Ateşleme şartları: sol tık, bekleme süresinin dolması ve farenin butonların üzerinde olmaması
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && atis_sayac <= 0 &&
        !CheckCollisionPointRec(GetMousePosition(), buton_hiz) &&
        !CheckCollisionPointRec(GetMousePosition(), buton_hasar) &&
        !CheckCollisionPointRec(GetMousePosition(), buton_can)) {
        for (int i = 0; i < MAX_MERMI; i++) { // Mermileri gez
            if (!mermiler[i].mermi_aktifmi) { // Boş mermi yeri var mı?
                mermiler[i].mermi_aktifmi = 1;
                // Mermi, namlunun dönme merkezinden çıkar
                mermiler[i].konum = (Vector2){136, 296};
                Vector2 fare = GetMousePosition();
                // Fare ile namlu arasındaki farktan atan2f ile atış açısı bulunur
                float yatay_fark = fare.x - 136;
                float dikey_fark = fare.y - 296;
                float aci = atan2f(dikey_fark, yatay_fark);
                // Açının cos ve sin değerleri hızın x ve y bileşenini verir (hız: saniyede 800 piksel)
                mermiler[i].hiz.x = cosf(aci) * 800;
                mermiler[i].hiz.y = sinf(aci) * 800;
                atis_sayac = atis_bekleme; // Atış beklemesini yeniden başlat

                break;
            }
        }
    }
    // Mermi hareketi: hız, geçen süre ile çarpılır. Böylece hız FPS'ten bağımsız olur
    for (int j = 0; j < MAX_MERMI; j++) {                              // Mermileri gez
        if (mermiler[j].mermi_aktifmi) {                               // Mermi aktif mi?
            mermiler[j].konum.x += mermiler[j].hiz.x * GetFrameTime(); // Merminin x konumunu güncelle
            mermiler[j].konum.y += mermiler[j].hiz.y * GetFrameTime(); // Merminin y konumunu güncelle
            if (mermiler[j].konum.x > EKRAN_GENISLIK || mermiler[j].konum.x < 0 ||
                mermiler[j].konum.y > EKRAN_YUKSEKLIK ||
                mermiler[j].konum.y < 0) { // Ekrandan çıkan mermiyi pasif yap
                mermiler[j].mermi_aktifmi = 0;
            }
        }
    }
    if (dusman_sayac <= 0) // Düşmanların belli aralıklarla doğmasını sağlar
    {
        for (int i = 0; i < MAX_DUSMAN; i++) // Düşmanları gez
        {
            if (!dusmanlar[i].aktifmi) {
                dusmanlar[i].aktifmi = 1;
                // Düşman ekranın sağ kenarında doğar ve sola doğru yürür (hız: saniyede 60 piksel)
                dusmanlar[i].konum = (Vector2){EKRAN_GENISLIK, 488};
                dusmanlar[i].hiz = (Vector2){-60, 0};
                dusmanlar[i].tip =
                    GetRandomValue(0, 2); // 0-2 arasında rastgele bir düşman tipi seç
                // Dev daha uzun olduğu için ayakları aynı zemine bassın diye daha yukarıda başlar
                if (dusmanlar[i].tip == 2) {
                    dusmanlar[i].konum.y = 424;
                }
                // Her düşman tipinin canı farklıdır
                if (dusmanlar[i].tip == 0) // Zombinin canı
                {
                    dusmanlar[i].can = 2;
                }
                if (dusmanlar[i].tip == 1) // İskeletin canı
                {
                    dusmanlar[i].can = 1;
                }
                if (dusmanlar[i].tip == 2) // Devin canı
                {
                    dusmanlar[i].can = 4;
                }

                // Sayaç yeniden kurulur, break ile her seferinde tek düşman doğar
                dusman_sayac = dusman_bekleme;

                break;
            }
        }
    }
    // Düşman hareketi ve kuleye ulaşma kontrolü
    for (int j = 0; j < MAX_DUSMAN; j++) {
        if (dusmanlar[j].aktifmi) {
            dusmanlar[j].konum.x +=
                dusmanlar[j].hiz.x * GetFrameTime(); // Düşmanın konumunu hızına göre güncelle
            // Kuleye ulaşan düşman tipine göre hasar verir (zombi 2, iskelet 1, dev 4) ve silinir
            if (dusmanlar[j].konum.x <= 210) {
                if (dusmanlar[j].tip == 0) {
                    KulehasarAl(&kule_cani,2);
                }
                if (dusmanlar[j].tip == 1) {
                     KulehasarAl(&kule_cani,1);
                }
                if (dusmanlar[j].tip == 2) {
                     KulehasarAl(&kule_cani,4);
                }
                dusmanlar[j].aktifmi = 0;
            }
        }
    }
    // Mermi ile düşman kutusunun çarpışma kontrolü
    // İç içe iki döngü ile her mermi her düşmanla karşılaştırılır
    for (int j = 0; j < MAX_MERMI; j++) {
        for (int k = 0; k < MAX_DUSMAN; k++) {
            if (mermiler[j].mermi_aktifmi && dusmanlar[k].aktifmi) {

              // Düşmanın bulunduğu yerde görünmez bir çarpışma kutusu oluşturulur
              Rectangle kutu = {dusmanlar[k].konum.x, dusmanlar[k].konum.y, 96, 128};

                if (dusmanlar[k].tip == 2) { // Dev daha büyük olduğu için kutuyu büyüt
                    kutu.width = 160;
                    kutu.height = 192;
                }
                if (CheckCollisionPointRec(mermiler[j].konum,
                                           kutu)) {  // Mermi kutunun içinde mi?
                    mermiler[j].mermi_aktifmi = 0;   // Çarpan mermiyi pasif yap
                    dusmanlar[k].can -= mermi_hasar; // Düşmanın canını azalt
                    if (dusmanlar[k].can <= 0)       // Düşmanın canı bitti mi?
                    {
                        if (dusmanlar[k].tip ==
                            0) { // Zombi: öldürme sayısını ve coini artır
                            sayac_zombi++;
                            coin += 5;
                        }
                        if (dusmanlar[k].tip ==
                            1) { // İskelet: öldürme sayısını ve coini artır
                            sayac_iskelet++;
                            coin += 3;
                        }
                        if (dusmanlar[k].tip ==
                            2) { // Dev: öldürme sayısını ve coini artır
                            sayac_dev++;
                            coin += 10;
                        }
                        dusmanlar[k].aktifmi = 0; // Canı biten düşmanı pasif yap
                        // Düşmanın öldüğü yerde ölüm efekti başlatılır
                        for (int e = 0; e < MAX_EFEKT; e++) {
                            if (!olumdizi[e].aktif) {
                                olumdizi[e].aktif = 1;
                                olumdizi[e].sure = 0;
                                olumdizi[e].konum = dusmanlar[k].konum;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    // Butonlara tıklama ve işlevleri
    // Hız butonu: 20 coin karşılığında iki atış arasındaki beklemeyi kısaltır
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), buton_hiz) && coin >= 20 &&
        atis_bekleme > 0.1f) {
        coin -= 20;
        atis_bekleme -= 0.15f;
    }
    // Can butonu: 20 coin karşılığında kuleye 3 can ekler
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), buton_can) && coin >= 20 && kule_cani <= 20) {
        kule_cani += 3;
        coin -= 20;
    }
    // Hasar butonu: 30 coin karşılığında mermi hasarını 1 artırır (en fazla 4)
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), buton_hasar) && coin >= 30 && mermi_hasar < 4) {
        mermi_hasar += 1;
        coin -= 30;
    }
    // Ölüm efektlerinin süresi takip edilir, her efekt 0.3 saniye sürer
    for (int e = 0; e < MAX_EFEKT; e++) {
        if (olumdizi[e].aktif) {
            olumdizi[e].sure += GetFrameTime(); // Efekt süresini artır
            if (olumdizi[e].sure >= 0.3f) {
                olumdizi[e].aktif = 0; // Süresi dolan efekti pasif yap
            }
        }
    }
    // Zorluk: her 10 saniyede bir düşmanların doğma aralığı kısalır, yaklaşık 0.6 saniyeye kadar iner
    zorluk_sayac += GetFrameTime();
    if (zorluk_sayac >= 10) {
        zorluk_sayac = 0;
        if (dusman_bekleme > 0.6f) {
            dusman_bekleme -= 0.05f;
        }
    }
    // Kule bu karede yıkıldıysa skoru kaydet. Sonraki karelerde fonksiyon yukarıdaki
    // oyun bitti kontrolünde return ettiği için burası oyun başına bir kez çalışır
    if (kule_cani <= 0) {
        SkorKaydet();
    }
}

// Ekrana çizim burada yapılır. Sonra çizilen öncekinin üstünde görünür, bu yüzden önce arka plan çizilir
void ciz(void) {
    // Oyun başlamadıysa sadece giriş ekranı çizilir
    if (durum == 0) {
        BeginDrawing();
        DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, Fade(BLACK, 0.7f));
        DrawText(TextFormat("BASLAMAK ICIN SPACE BAS "), 350, 300, 50, WHITE);
        EndDrawing();
        return;
    }
    BeginDrawing();

    DrawTexture(arkaplan, 0, 0, WHITE);
    DrawTexture(kule, 40, 264, WHITE);
    //Namlu ıcın kaynak ve hedef belırlıyoruz cunku Drawtexturepro fonk bu degerlerı bızden ıstıyor
    Rectangle kaynak = {0, 0, 128, 48};    // Namlu resminden alınacak bölge (kaynak = resmin png dosyasından kesılecegı yerı belırlıyor)
    Rectangle hedef = {136, 296, 128, 48}; // Namlunun ekranda çizileceği yer (hedef = kaynakda kesılen resmin nereye konulacagını belırlıyor)
    Vector2 merkez = {24, 24};             // Namlunun etrafında döneceği merkez
    // Namlunun fareyi takip etmesi için açı hesaplanır, RAD2DEG radyanı dereceye çevirir
    Vector2 fare = GetMousePosition();
    float yatay_fark = fare.x - 136;
    float dikey_fark = fare.y - 296;
    float aci = atan2f(dikey_fark, yatay_fark) * RAD2DEG; // Namlunun fareye göre açısı
    DrawTexturePro(namlu, kaynak, hedef, merkez, aci, WHITE);
    // Kule can barı
    int bar_dolu = kule_cani * 8; // Bar 160 piksel, tam can 20 olduğu için 8 ile çarpılır
    if (bar_dolu > 160)
        bar_dolu = 160; // Barın taşmasını önler
    if (bar_dolu < 0)
        bar_dolu = 0; // Can eksiye düşünce barın geriye taşmasını önler

    // Barın sırasıyla arka planı, dolu kısmı ve çerçevesi çizilir
    DrawRectangle(52, 340, 160, 20, DARKGRAY);
    DrawRectangle(52, 340, bar_dolu, 20, GREEN);
    DrawRectangleLines(52, 340, 160, 20, BLACK);

    for (int d = 0; d < MAX_MERMI; d++) { // Mermilerin çizimi
        if ((mermiler[d].mermi_aktifmi)) {
            // Mermi resmi, gittiği yöne bakacak şekilde döndürülerek çizilir
            Vector2 m_mermi = {20, 8};
            Rectangle k_mermi = {0, 0, 40, 16};
            Rectangle h_mermi = {mermiler[d].konum.x, mermiler[d].konum.y, 40, 16};
            float mermi_aci = atan2f(mermiler[d].hiz.y, mermiler[d].hiz.x) * RAD2DEG;
            DrawTexturePro(mermi_resmi, k_mermi, h_mermi, m_mermi, mermi_aci, WHITE);
        }
    }
    // Aktif düşmanlar tipine göre kendi resmiyle çizilir
    for (int i = 0; i < MAX_DUSMAN; i++) {
        if (dusmanlar[i].aktifmi) {
            if (dusmanlar[i].tip == 0) // Tip 0 ise zombi çiz
            {
                DrawTextureV(zombi1, dusmanlar[i].konum, WHITE);
            }
            if (dusmanlar[i].tip == 1) // Tip 1 ise iskelet çiz
            {
                DrawTextureV(iskelet, dusmanlar[i].konum, WHITE);
            }
            if (dusmanlar[i].tip == 2) // Tip 2 ise dev çiz
            {

                DrawTextureV(dev, dusmanlar[i].konum, WHITE);
            }
        }
    }
    for (int d = 0; d < MAX_EFEKT; d++) // Ölüm efektinin çizimi
    {
        if (olumdizi[d].aktif) {
            if (olumdizi[d].sure < 0.1f) // Süreye göre görselleri sırayla çizerek efekt oluştur
            {
                DrawTextureV(olum1, olumdizi[d].konum, WHITE);
            } else if (olumdizi[d].sure >= 0.1f && olumdizi[d].sure < 0.2f) {
                DrawTextureV(olum2, olumdizi[d].konum, WHITE);
            } else {
                DrawTextureV(olum3, olumdizi[d].konum, WHITE);
            }
        }
    }

    // Can ve coin bilgisi sol üstte gösterilir
    DrawText(TextFormat("Can: %d", kule_cani), 20, 20, 30, WHITE);
    DrawText(TextFormat("Coin: %d", coin), 20, 50, 30, YELLOW);
    // Butonların çizimi
    DrawTexture(buton_hiz_resim, buton_hiz.x, buton_hiz.y, WHITE);
    DrawTexture(buton_can_resim, buton_can.x, buton_can.y, WHITE);
    DrawTexture(buton_hasar_resim, buton_hasar.x, buton_hasar.y, WHITE);

    if (kule_cani <= 0) { // Kule canı bitince oyun sonu ekranı
        DrawRectangle(0, 0, EKRAN_GENISLIK, EKRAN_YUKSEKLIK, Fade(BLACK, 0.7f));
        DrawText(TextFormat("OYUN BITTI"), 400, 150, 60, RED);
        DrawText(TextFormat("Toplam Coin : %d", coin), 400, 250, 50, YELLOW);
        DrawText(TextFormat("Oldurdugun Yaratiklar"), 400, 300, 60, GREEN);
        DrawText(TextFormat("Zombi: %d", sayac_zombi), 400, 350, 50, WHITE);
        DrawText(TextFormat("Iskelet: %d", sayac_iskelet), 400, 400, 50, WHITE);
        DrawText(TextFormat("Dev: %d", sayac_dev), 400, 450, 50, WHITE);
        DrawText(TextFormat("Skor: %d", skor), 400, 500, 50, YELLOW);
        // Rekor kırıldıysa kutlama yazısı, kırılmadıysa mevcut rekor gösterilir
        if (skor_kirildi) {
            DrawText("SKOR KIRILDI!", 400, 560, 50, GOLD);
        } else {
            DrawText(TextFormat("En Yuksek Skor: %d", en_yuksek_skor), 400, 560, 50, WHITE);
        }
        DrawText("Yeniden baslamak icin R", 400, 630, 30, WHITE);
    }

    EndDrawing();
}

// Programın başlangıç noktası: pencereyi açar, resimleri yükler ve oyun döngüsünü çalıştırır
int main() {

    InitWindow(EKRAN_GENISLIK, EKRAN_YUKSEKLIK, "Kule Savunma");
    // Resimler pencere açıldıktan sonra yüklenmelidir
    arkaplan = LoadTexture("resimler/arkaplan.png");
    kule = LoadTexture("resimler/kule.png");
    namlu = LoadTexture("resimler/kule_namlu.png");
    mermi_resmi = LoadTexture("resimler/mermi.png");
    zombi1 = LoadTexture("resimler/zombi_1.png");
    iskelet = LoadTexture("resimler/iskelet_1.png");
    dev = LoadTexture("resimler/dev_1.png");
    buton_can_resim = LoadTexture("resimler/buton_can.png");
    buton_hiz_resim = LoadTexture("resimler/buton_hiz.png");
    buton_hasar_resim = LoadTexture("resimler/buton_hasar.png");
    olum1 = LoadTexture("resimler/olum_1.png");
    olum2 = LoadTexture("resimler/olum_2.png");
    olum3 = LoadTexture("resimler/olum_3.png");
    // Önceki oyunlardan kalan rekoru dosyadan oku
    SkorOku();
    // Oyun saniyede en fazla 60 kare çalışır
    SetTargetFPS(60);
    // Oyun döngüsü: pencere kapatılana kadar önce hesapla, sonra çiz
    while (!WindowShouldClose()) {
        Guncelle();
        ciz();
    }
    // Oyun bitince resimler bellekten silinir ve pencere kapatılır
    UnloadTexture(arkaplan);
    UnloadTexture(kule);
    UnloadTexture(namlu);
    UnloadTexture(mermi_resmi);
    UnloadTexture(zombi1);
    UnloadTexture(iskelet);
    UnloadTexture(dev);
    UnloadTexture(buton_can_resim);
    UnloadTexture(buton_hasar_resim);
    UnloadTexture(buton_hiz_resim);
    UnloadTexture(olum1);
    UnloadTexture(olum2);
    UnloadTexture(olum3);

    CloseWindow();

    return 0;
}
