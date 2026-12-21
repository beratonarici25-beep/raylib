# proje.c — Satır Satır Açıklama (Sunum Notu)

> VS Code'da bu dosyayı sağa, `proje.c`'yi sola koy, beraber oku.
> Önizleme için: bu dosya açıkken `Cmd+Shift+V` (Windows'ta `Ctrl+Shift+V`).
> Satır numaraları `proje.c`'nin güncel haline göredir.

---

## 0. Önce Büyük Resim (sunuma bununla başla)

**Oyun ne?** Kule savunma oyunu. Solda bir kule var. Sağdan zombi, iskelet ve dev geliyor.
Fareyle nişan alıp sol tıkla ateş ediyorsun. Düşman öldürünce coin kazanıyorsun,
coin'le kuleyi güçlendiriyorsun (hız, can, hasar). Düşman kuleye ulaşırsa kulenin canı azalıyor, can bitince oyun bitiyor.

**Kontroller:** `SPACE` başla · Fare ile nişan · `Sol tık` ateş / buton · `R` yeniden başla · `ESC` çıkış

**Kod nasıl çalışıyor?** Bütün oyunlar şu döngüyle çalışır:

```
Pencereyi aç, resimleri yükle
TEKRAR ET (saniyede 60 kere):
    1) Guncelle()  -> hesapla: kim nereye gitti, kim kime çarptı, tuşa basıldı mı
    2) ciz()       -> hesaplananları ekrana çiz
Pencere kapanınca resimleri sil, çık
```

Saniyede 60 kere çizildiği için göz bunu hareket olarak görür (film gibi).

**Raylib nedir?** C dilinde oyun yapmak için kullanılan basit bir kütüphane.
Pencere açma, resim çizme, klavye/fare okuma gibi işleri bizim yerimize yapıyor.

### Ekip görev paylaşımı (README'ye göre) — kim hangi bölümü iyi bilmeli

| Kişi | Kısmı | Bu dosyada |
|---|---|---|
| Berat Onarıcı | `ciz()` fonksiyonu | Bölüm 7 |
| Numan Mak | `Guncelle()` fonksiyonu | Bölüm 6 |
| Fatih Tezcan | Görseller, geliştirme butonları, struct'lar | Bölüm 3, 4 (butonlar), 5, 6.9, 7.8 |

Herkes ayrıca **Bölüm 5.4 (işaretçi)** ve **Bölüm 9 (sorular)** kısmını bilmeli.

---

## 1. Dosya Başı Yorumu (Satır 1–4)

**Satır 1–4:** `//` ile başlayan **yorum satırları**. Bilgisayar okumaz, insanlar için not.
Oyunun adı, amacı ve genel mantığı (önce `Guncelle()`, sonra `ciz()`, saniyede 60 kez) yazılmış.

---

## 2. Kütüphaneler (Satır 6–8)

**Satır 6:** `#include "raylib.h"`
→ Raylib kütüphanesini projeye dahil ediyoruz. `InitWindow`, `DrawTexture`, `IsKeyPressed`
gibi bütün hazır fonksiyonlar buradan geliyor.

**Satır 7:** `#include <math.h>`
→ Matematik kütüphanesi. Açı hesabı için `atan2f`, `cosf`, `sinf` fonksiyonlarını kullanacağız.

**Satır 8:** `#include <stdio.h>`
→ C'nin standart giriş/çıkış kütüphanesi (printf vs.). Skoru dosyaya yazıp okumak için
`fopen`, `fscanf`, `fprintf`, `fclose` fonksiyonlarını buradan kullanıyoruz.

---

## 3. Sabitler ve Resim Değişkenleri (Satır 10–32)

### Sabitler (Satır 10–17)

`#define İSİM DEĞER` → "Kodda bu ismi gördüğün her yere bu sayıyı koy" demek. Değişmeyen değerler için kullanılır.
Avantajı: bir sayıyı değiştirmek istersen tek yerden değiştirirsin.

- **Satır 11:** `#define EKRAN_GENISLIK 1280` → Pencere 1280 piksel genişliğinde.
- **Satır 12:** `#define EKRAN_YUKSEKLIK 720` → Pencere 720 piksel yüksekliğinde.
- **Satır 13:** `#define MAX_MERMI 50` → Ekranda aynı anda en fazla 50 mermi olabilir.
- **Satır 14:** `#define MAX_DUSMAN 20` → Ekranda aynı anda en fazla 20 düşman olabilir.
- **Satır 15:** `#define MAX_EFEKT 20` → Aynı anda en fazla 20 ölüm efekti olabilir.
- **Satır 17:** `#define SKOR_DOSYASI "skolar.txt"` → En yüksek skorun tutulduğu dosyanın adı.

### Resim değişkenleri (Satır 19–32)

`Texture2D` raylib'in "resim" tipidir. Resmi ekran kartına yükler, sonra hızlıca çizebiliriz.
Burada sadece **kutular açıyoruz**, resimler daha sonra `main` içinde yükleniyor (Satır 466–478).

Bu değişkenler fonksiyonların **dışında** tanımlandığı için **global**. Yani her fonksiyon (Guncelle, ciz, main) bunları kullanabilir.

- **Satır 20–22:** `olum1`, `olum2`, `olum3` → Düşman ölünce çıkan patlama efektinin 3 karesi.
- **Satır 23:** `arkaplan` → Arka plan resmi.
- **Satır 24:** `kule` → Kulenin gövdesi.
- **Satır 25:** `namlu` → Kulenin dönen namlusu (fareyi takip eden kısım).
- **Satır 26:** `mermi_resmi` → Merminin resmi.
- **Satır 27:** `zombi1` → Zombi resmi.
- **Satır 28:** `iskelet` → İskelet resmi.
- **Satır 29:** `dev` → Dev resmi.
- **Satır 30–32:** `buton_can_resim`, `buton_hasar_resim`, `buton_hiz_resim` → 3 geliştirme butonunun resimleri.

> **Görseller hakkında:** `resimler/` klasöründeki bütün `.png` dosyaları (arka plan, kule, namlu, mermi,
> düşmanlar, ölüm efekti, butonlar) yapay zekâ aracı Claude ile üretildi (README'de yazıyor).
> Resimlerin boyutları koddaki sayılarla uyumlu: mesela namlu 128×48, mermi 40×16, normal düşman kutusu 96×128, dev 160×192.

---

## 4. Oyunun Ayarları / Durum Değişkenleri (Satır 33–68)

**Satır 34:** `int durum = 0;`
→ Oyun hangi ekranda? `0` = giriş ekranı ("SPACE'e bas"), `1` = oyun oynanıyor.
`int` = tam sayı.

**Satır 36:** `float zorluk_sayac = 0;`
→ Oyunun zamanla zorlaşması için süre sayacı. `float` = ondalıklı sayı (1.5 gibi).

**Satır 38:** `int mermi_hasar = 1;`
→ Bir mermi düşmanın canından kaç götürür. Başta 1.

**Satır 41:** `float atis_bekleme = 1.45f;`
→ İki atış arası en az kaç saniye beklenir. 1.45 saniye.
Sondaki `f` "bu float bir sayı" demek.

**Satır 42:** `float atis_sayac = 0;`
→ Bir sonraki atışa ne kadar süre kaldı. 0 veya altıysa ateş edebilirsin.

### Geliştirme butonları (Satır 43–48)
```c
Rectangle buton_hiz   = {20, 100, 220, 40};
Rectangle buton_can   = {20, 150, 220, 40};
Rectangle buton_hasar = {20, 200, 220, 40};
```
`Rectangle` = dikdörtgen. **Satır 45**'teki yorumda yazdığı gibi değerler sırasıyla `{x, y, genişlik, yükseklik}`.
Yani hız butonu sol üstten 20 piksel sağda, 100 piksel aşağıda, 220×40 boyutunda.
Can butonu y=150'de, hasar butonu y=200'de, yani alt alta 50'şer piksel arayla diziliyorlar.

Bu dikdörtgenler **iki yerde** kullanılıyor:
1. **Tıklamayı algılamak için** (Satır 312–329): Fare bu dikdörtgenin içinde mi?
2. **Resmi çizmek için** (Satır 436–438): Butonun resmi dikdörtgenin x, y noktasına çiziliyor.

Böylece butonun görüntüsü ile tıklanan alan hep aynı yerde oluyor.

> **Not:** Raylib'de (0,0) noktası ekranın **sol üst köşesi**. x sağa doğru, y **aşağı doğru** artar.

**Satır 51:** `int coin = 100;` → Başlangıç parası 100.

**Satır 54–56:** `sayac_dev`, `sayac_zombi`, `sayac_iskelet`
→ Kaç tane dev, zombi, iskelet öldürdük. Oyun sonunda gösterilir.

**Satır 59–61:** Skor değişkenleri:
- `skor` → Son oyunun skoru (zombi + iskelet + dev toplamı).
- `en_yuksek_skor` → Şimdiye kadarki rekor, dosyadan okunur.
- `skor_kirildi` → Son oyunda rekor kırıldıysa `true` olur.

**Satır 64:** `int kule_cani = 10;` → Kulenin canı 10 ile başlıyor.

**Satır 67:** `float dusman_bekleme = 2.0f;` → Her 2 saniyede bir yeni düşman doğar.

**Satır 68:** `float dusman_sayac = 0;` → Bir sonraki düşmana ne kadar süre kaldı.

> **Sayaç mantığı (sunumda anlat!):** Sayaç her karede azalır. 0'a inince olay olur
> (ateş et / düşman doğsun), sonra sayaç tekrar "bekleme" değerine kurulur.
> Böylece olay belli aralıklarla gerçekleşir.

---

## 5. Struct'lar, İşaretçi ve Skor Fonksiyonları (Satır 69–133)

`struct` = birden fazla bilgiyi tek pakette toplamak. Mesela bir düşmanın konumu, hızı, canı, tipi var;
bunları ayrı ayrı değişkenlerde tutmak yerine tek bir "düşman" paketinde tutuyoruz.

`typedef` = bu pakete bir isim veriyoruz ki sonra kolayca kullanalım (her seferinde `struct ...` yazmayalım).

`Vector2` = raylib'in hazır tipi, içinde `x` ve `y` var. Konum veya hız için kullanılır.

`bool` = sadece doğru (1) veya yanlış (0) olabilen tip.

### 5.1 Ölüm efekti (Satır 70–77)
```c
typedef struct {
    Vector2 konum;   // efekt ekranın neresinde çıkacak
    float sure;      // efekt kaç saniyedir ekranda
    bool aktif;      // efekt şu an kullanımda mı
} olum;
olum olumdizi[MAX_EFEKT];   // 20 tane efektlik dizi
```
- **Satır 70–75:** `olum` adında yeni bir tip tanımlanıyor.
- **Satır 77:** `olum` tipinde 20 elemanlı bir **dizi** açıyoruz. Dizi = aynı tipten birçok elemanı sıralı tutmak.
  `olumdizi[0]`, `olumdizi[1]`, ... `olumdizi[19]` şeklinde erişilir (sayma **0'dan** başlar).
  Dizi olmasının sebebi: aynı anda birden fazla düşman ölebilir, her birinin efekti ayrı gösterilir.

### 5.2 Düşman (Satır 78–87)
```c
typedef struct {
    Vector2 konum;   // düşman nerede
    Vector2 hiz;     // ne hızla, hangi yöne gidiyor
    int tip;         // 0 = zombi, 1 = iskelet, 2 = dev
    int can;         // kaç canı kaldı
    bool aktifmi;    // şu an oyunda mı
} dusman;
dusman dusmanlar[MAX_DUSMAN];   // 20 düşmanlık dizi
```
- **Satır 78–85:** `dusman` tipi. Üç düşman türü için ayrı struct yok, hepsi aynı struct'ı kullanıyor;
  hangisi olduğu `tip` alanından anlaşılıyor.
- **Satır 87:** 20 düşmanlık dizi.

### 5.3 Mermi (Satır 89–97)
```c
typedef struct {
    Vector2 konum;        // mermi nerede
    Vector2 hiz;          // ne hızla, hangi yöne gidiyor
    bool mermi_aktifmi;   // şu an uçuyor mu
} Mermi;
Mermi mermiler[MAX_MERMI];   // 50 mermilik dizi
```
- **Satır 89–94:** `Mermi` tipi.
- **Satır 97:** 50 mermilik dizi.

> **ÖNEMLİ FİKİR (sunumda mutlaka söyle):** Oyunda yeni mermi/düşman "yaratılmıyor".
> Baştan 50 mermilik, 20 düşmanlık "havuz" var. Yeni mermi lazım olunca dizide
> **aktif olmayan** (boş) bir yer bulunup aktif yapılıyor. Mermi ekrandan çıkınca / düşman ölünce
> tekrar pasif yapılıyor ve o yer tekrar kullanılabiliyor. Buna **"object pool" (nesne havuzu)** denir.
> Bellek açısından verimli ve basit bir yöntem.

### 5.4 İşaretçi (Pointer) Fonksiyonu — KulehasarAl (Satır 98–101) — ÖDEVDE ZORUNLU
```c
void KulehasarAl(int *can, int miktar) {
    *can -= miktar;
}
```
**Satır 98:** Yorum: fonksiyonun ne yaptığını anlatıyor.

**Satır 99:** Fonksiyon tanımı. Geriye bir şey döndürmez (`void`). İki parametre alır:
- `int *can` → bir int'in **adresi** (işaretçi). `*` "bu bir adres" demek.
- `int miktar` → canın ne kadar azalacağı.

**Satır 100:** `*can -= miktar;` → `*can` = "o adresteki değer". Adresteki değerden `miktar` kadar çıkar.

**Satır 101:** Fonksiyon biter.

**Nasıl çağrılır?** `KulehasarAl(&kule_cani, 2);` (Satır 249, 252, 255) → `&` = "adresini ver".
Fonksiyona kule_cani'nin kendisi değil, adresi gider.

> **Sunumda böyle anlat:** "Normalde fonksiyona değişken verince kopyası gider, içeride değiştirsen
> asıl değişken değişmez. Biz `&` ile kule_cani'nin adresini verdik, fonksiyon da `*` ile o adrese gidip
> asıl canı azalttı. İşaretçiyi bu yüzden kullandık."

### 5.5 Skor Fonksiyonları — SkorOku ve SkorKaydet (Satır 103–133)
Rekor, oyun kapanınca kaybolmasın diye `skolar.txt` dosyasında tutulur:
```
Zombi: 3
Iskelet: 2
Dev: 1
Skor: 6
```

**`SkorOku()` (Satır 104–115):** Oyun açılırken bir kez çalışır.
- **Satır 106:** `fopen(SKOR_DOSYASI, "r")` → Dosyayı okumak için aç (`r` = read).
- **Satır 107–109:** Dosya yoksa `fopen` `NULL` verir. O zaman çık, rekor 0 kalsın.
- **Satır 111:** `fscanf` ile üç sayıyı oku. Kaç sayı okuduğunu döndürür; 3 ise dosya düzgündür.
- **Satır 112:** Üç sayının toplamı rekordur.
- **Satır 114:** Dosyayı kapat.

**`SkorKaydet()` (Satır 118–133):** Kule yıkılınca bir kez çalışır.
- **Satır 119:** `skor = sayac_zombi + sayac_iskelet + sayac_dev;` → Her düşman 1 puan.
- **Satır 120:** Skor eski rekordan büyük mü? Eşitse rekor kırılmış sayılmaz.
- **Satır 121–123:** Rekor kırılmadıysa çık, dosyaya dokunma.
- **Satır 125:** `"w"` (write) dosyanın eski içeriğini siler, yenisini yazmaya hazırlar.
- **Satır 130–131:** `fprintf` ile sayıları ve skoru dosyaya yaz.

> `fscanf`'te de `&zombi` gibi **adres** veriyoruz: fonksiyon okuduğu sayıyı o adrese yazıyor.
> Mantığı `KulehasarAl(&kule_cani, ...)` ile aynı.

---

## 6. Guncelle() — Oyunun Beyni (Satır 135–352)

Bu fonksiyon **her karede** (saniyede 60 kez) çalışır. Hiçbir şey çizmez, sadece hesaplar.

**Satır 136:** `void Guncelle(void) {`
→ Fonksiyon tanımı. `void` = geriye bir şey döndürmez. Parantez içindeki `void` = parametre almaz.

### 6.1 Giriş ekranı (Satır 137–143)
```c
if (durum == 0) {                 // giriş ekranındaysak
    if (IsKeyPressed(KEY_SPACE)) {  // SPACE tuşuna basıldıysa
        durum = 1;                  // oyunu başlat
    }
    return;                         // fonksiyondan çık, aşağısı çalışmasın
}
```
`==` karşılaştırma (eşit mi?), `=` atama (değer ver). Karıştırma!
`return` sayesinde giriş ekranındayken düşman doğmaz, mermi uçmaz; oyun "donmuş" bekler.

### 6.2 Oyun bitti ve yeniden başlatma (Satır 144–165)
**Satır 144:** `if (kule_cani <= 0) {` → Kulenin canı 0 veya altına indiyse oyun bitti.

**Satır 145:** `if (IsKeyPressed(KEY_R)) {` → R tuşuna basıldıysa yeniden başlat:

- **Satır 147:** `mermi_hasar = 1;` → Hasar başa döner.
- **Satır 148:** `atis_bekleme = 1.45f;` → Atış bekleme başlangıç değerine (1.45 sn) döner.
- **Satır 149:** `dusman_bekleme = 2.0f;` → Düşman doğma aralığı başlangıç değerine (2 sn) döner. Zorluk sıfırlanır.
- **Satır 151:** `kule_cani = 10;` → Can 10'a döner.
- **Satır 152:** `coin = 0;` → Coin sıfırlanır.
- **Satır 153–155:** Öldürme sayaçları sıfırlanır.
- **Satır 156–158:** `for` döngüsüyle 20 düşmanın hepsi pasif yapılır (ekrandan silinir).
- **Satır 159–161:** Aynı şekilde 50 merminin hepsi pasif yapılır.

**`for` döngüsü nasıl okunur?**
```c
for (int i = 0; i < MAX_DUSMAN; i++)
```
"i'yi 0'dan başlat; i, 20'den küçük olduğu sürece tekrarla; her turda i'yi 1 artır."
Yani i = 0, 1, 2, ... 19 için içerideki kod çalışır. Dizinin her elemanını gezmek için kullanılır.

**Satır 164:** `return;` → Oyun bittiyse aşağıdaki oyun kodu çalışmasın.

### 6.3 Sayaçları azaltma (Satır 166–168)
```c
atis_sayac -= GetFrameTime();
dusman_sayac -= GetFrameTime();
```
`GetFrameTime()` = son kareden bu yana geçen süre (60 FPS'de ≈ 0.016 saniye).
`a -= b` demek `a = a - b` demek. Her karede sayaçlardan geçen süre düşülür.

### 6.4 Ateş etme (Satır 169–192)
**Satır 170–173:** Ateş etmek için **hepsi** doğru olmalı (`&&` = VE):
- `IsMouseButtonPressed(MOUSE_BUTTON_LEFT)` → Sol tık yapıldı,
- `atis_sayac <= 0` → Bekleme süresi doldu,
- `!CheckCollisionPointRec(GetMousePosition(), buton_hiz)` → Fare hız butonunun üstünde **değil** (`!` = DEĞİL),
- aynısı hasar ve can butonu için.

Yani butona tıklayınca yanlışlıkla ateş etmiyoruz.

**Satır 174:** `for (int i = 0; i < MAX_MERMI; i++) {` → 50 mermiyi tek tek gez.

**Satır 175:** `if (!mermiler[i].mermi_aktifmi) {` → Bu mermi boşta mı? (aktif değil mi?)

**Satır 176:** `mermiler[i].mermi_aktifmi = 1;` → Mermiyi aktif yap. `.` ile struct'ın içindeki alana erişiyoruz.

**Satır 178:** `mermiler[i].konum = (Vector2){136, 296};` → Mermiyi namlunun dönme merkezine koy (x=136, y=296).

**Satır 179:** `Vector2 fare = GetMousePosition();` → Farenin ekrandaki konumunu al.

**Satır 181–182:** Farenin namluya göre yatay ve dikey uzaklığı:
```c
float yatay_fark = fare.x - 136;
float dikey_fark = fare.y - 296;
```

**Satır 183:** `float aci = atan2f(dikey_fark, yatay_fark);`
→ Bu iki farktan **açıyı** hesapla. `atan2f` matematik fonksiyonu; sonucu **radyan** cinsinden verir.

**Satır 185–186:** Açıyı hıza çevir:
```c
mermiler[i].hiz.x = cosf(aci) * 800;
mermiler[i].hiz.y = sinf(aci) * 800;
```
cos → yatay bileşen, sin → dikey bileşen. 800 ile çarpınca mermi saniyede 800 piksel hızla **fareye doğru** gider.

> **Sunumda böyle anlat:** "Fare ile namlu arasında bir dik üçgen düşünün. atan2 ile açıyı bulduk,
> cos ve sin ile o açıyı x ve y hızına böldük. Böylece mermi tam farenin olduğu yöne gidiyor."

**Satır 187:** `atis_sayac = atis_bekleme;` → Bekleme süresini yeniden başlat.

**Satır 189:** `break;` → Döngüden çık. Bir tıkta **sadece 1** mermi atılsın diye.

### 6.5 Mermileri hareket ettirme (Satır 193–204)
**Satır 194:** 50 mermiyi gez.

**Satır 195:** Sadece aktif olanlarla ilgilen.

**Satır 196–197:**
```c
mermiler[j].konum.x += mermiler[j].hiz.x * GetFrameTime();
mermiler[j].konum.y += mermiler[j].hiz.y * GetFrameTime();
```
**Yeni konum = eski konum + hız × süre** (fizikteki yol = hız × zaman).
`GetFrameTime()` ile çarpmamızın sebebi: bilgisayar hızlı da olsa yavaş da olsa mermi aynı hızda gitsin.

**Satır 198–202:** Mermi ekranın dışına çıktıysa (x 1280'den büyük veya 0'dan küçük, ya da y 720'den büyük veya 0'dan küçük)
pasif yap. `||` = VEYA (biri doğruysa yeter).

### 6.6 Düşman doğurma (Satır 205–240)
**Satır 205:** `if (dusman_sayac <= 0)` → Düşman zamanı geldiyse.

**Satır 207:** 20 düşmanı gez.

**Satır 209:** Boşta olan bir düşman yeri bul.

**Satır 210:** Aktif yap.

**Satır 212:** `dusmanlar[i].konum = (Vector2){EKRAN_GENISLIK, 488};`
→ Ekranın en sağına (x=1280), yere (y=488) koy.

**Satır 213:** `dusmanlar[i].hiz = (Vector2){-60, 0};`
→ x hızı **-60** = saniyede 60 piksel **sola** gider. y hızı 0 = yukarı aşağı gitmez.

**Satır 214–215:** `dusmanlar[i].tip = GetRandomValue(0, 2);`
→ 0, 1 veya 2 arasında rastgele sayı seç. Bu düşmanın tipi olur.

**Satır 217–219:** Tip 2 (dev) ise y=424 yap. Dev daha uzun olduğu için biraz yukarıdan çizilir, ayakları yere bassın.

**Satır 221–232:** Tipe göre can ver:
- Zombi (tip 0) → 2 can
- İskelet (tip 1) → 1 can
- Dev (tip 2) → 4 can

**Satır 235:** `dusman_sayac = dusman_bekleme;` → Sayacı yeniden kur (2 saniye sonra yeni düşman).

**Satır 237:** `break;` → Sadece 1 düşman doğsun.

### 6.7 Düşmanları yürütme ve kuleye vurma (Satır 241–260)
**Satır 242–243:** Aktif düşmanları gez.

**Satır 244–245:** `konum.x += hiz.x * GetFrameTime();` → Düşmanı sola doğru ilerlet (hız negatif olduğu için x azalır).

**Satır 247:** `if (dusmanlar[j].konum.x <= 210)` → Düşman kuleye ulaştı mı? (x=210 kulenin önü)

**Satır 248–256:** Ulaştıysa kuleye hasar ver:
- Zombi → `KulehasarAl(&kule_cani, 2);` (−2 can)
- İskelet → `KulehasarAl(&kule_cani, 1);` (−1 can)
- Dev → `KulehasarAl(&kule_cani, 4);` (−4 can)

`&kule_cani` = kule_cani'nin **adresi**. Fonksiyon bu adrese gidip asıl canı azaltıyor (bkz. Bölüm 5.4).

**Satır 257:** Düşmanı pasif yap (kuleye çarpıp yok oldu).

### 6.8 Mermi–düşman çarpışması (Satır 261–309) — EN ÖNEMLİ KISIM
**Satır 263–264:** **İç içe iki döngü.** Her mermiyi her düşmanla tek tek karşılaştırıyoruz (50 × 20 = 1000 kontrol her karede).

**Satır 265:** İkisi de aktifse kontrol et.

**Satır 268:** `Rectangle kutu = {konum.x, konum.y, 96, 128};`
→ Düşmanın etrafına görünmez bir kutu çiz (96 genişlik, 128 yükseklik). Buna **hitbox** denir.

**Satır 270–273:** Dev büyük olduğu için kutusunu 160×192 yap.

**Satır 274–275:** `CheckCollisionPointRec(mermiler[j].konum, kutu)`
→ Raylib fonksiyonu: "Bu nokta (mermi) bu kutunun içinde mi?" Evet ise çarpışma var.

**Satır 276:** Mermi isabet etti, mermiyi sil (pasif yap).

**Satır 277:** `dusmanlar[k].can -= mermi_hasar;` → Düşmanın canını mermi hasarı kadar azalt.

**Satır 278:** `if (dusmanlar[k].can <= 0)` → Düşman öldü mü?

**Satır 280–294:** Öldüyse tipine göre sayaç artır ve coin ver:
- Zombi → `sayac_zombi++` (1 artır), `coin += 5`
- İskelet → `sayac_iskelet++`, `coin += 3`
- Dev → `sayac_dev++`, `coin += 10`

**Satır 295:** Düşmanı pasif yap (öldü).

**Satır 297–304:** Ölüm efekti başlat: efekt dizisinde boş yer bul, aktif yap,
süresini 0'dan başlat, konumunu ölen düşmanın konumu yap. `break` ile 1 efekt aç.

### 6.9 Butonlar — Geliştirmeler (Satır 310–329)
Üç butonun da mantığı aynı: **sol tık + fare butonun üstünde + yeterli coin + sınır aşılmamış** ise geliştirme yapılır.
Fare butonun üstünde mi sorusu, Bölüm 4'teki `Rectangle` ile `CheckCollisionPointRec` kullanılarak cevaplanıyor.

**Hız butonu (Satır 311–317):**
Sol tık + fare hız butonunun üstünde + en az 20 coin + bekleme 0.1'den büyükse:
→ 20 coin öde, `atis_bekleme -= 0.15f` (daha hızlı ateş).

**Can butonu (Satır 318–323):**
Sol tık + fare can butonunda + en az 20 coin + can 20 veya altındaysa:
→ `kule_cani += 3` (+3 can), 20 coin öde.

**Hasar butonu (Satır 324–329):**
Sol tık + fare hasar butonunda + en az 30 coin + hasar 4'ten küçükse:
→ `mermi_hasar += 1`, 30 coin öde. (En fazla 4 hasar.)

### 6.10 Ölüm efektinin süresi (Satır 330–338)
Aktif efektlerin süresini artır (`sure += GetFrameTime()`, Satır 333). 0.3 saniyeyi geçince efekti kapat (Satır 334–335).

### 6.11 Zorluk artışı (Satır 339–346)
**Satır 340:** Geçen süreyi zorluk sayacına ekle.

**Satır 341:** 10 saniye dolduysa:

**Satır 342:** Sayacı sıfırla.

**Satır 343–345:** Düşman doğma aralığı 0.6'dan büyükse 0.05 azalt.
→ **Her 10 saniyede düşmanlar biraz daha sık gelir.** En hızlı yaklaşık 0.6 saniyede bir.

### 6.12 Oyun bitince skoru kaydetme (Satır 347–351)
**Satır 349–351:** Kule bu karede yıkıldıysa (`kule_cani <= 0`) `SkorKaydet()` çağrılır.
Sonraki karelerde fonksiyon 6.2'deki kontrolde `return` ettiği için buraya gelinmez,
yani skor oyun başına **bir kez** kaydedilir.

**Satır 352:** `}` → Guncelle fonksiyonu bitti.

---

## 7. ciz() — Ekrana Çizme (Satır 354–459)

Raylib'de çizimler **her zaman** `BeginDrawing()` ile `EndDrawing()` arasında yapılır.
**Sıra önemli:** önce çizilen altta, sonra çizilen üstte kalır (önce arka plan, sonra karakterler, en son yazılar).

**Satır 355:** `void ciz(void) {` → Çizim fonksiyonu başlıyor.

### 7.1 Giriş ekranı (Satır 356–363)
- **Satır 357:** Oyun başlamadıysa (`durum == 0`):
- **Satır 358:** Çizime başla.
- **Satır 359:** `DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.7f));` → Tüm ekranı %70 siyah boya. `Fade` = saydamlık.
- **Satır 360:** `DrawText("BASLAMAK ICIN SPACE BAS", 350, 300, 50, WHITE);` → (350,300) noktasına 50 boyutunda beyaz yazı.
- **Satır 361:** Çizimi bitir.
- **Satır 362:** `return` → Oyunun geri kalanını çizme.

### 7.2 Arka plan ve kule (Satır 364–367)
- **Satır 364:** Çizime başla.
- **Satır 366:** `DrawTexture(arkaplan, 0, 0, WHITE);` → Arka planı sol üst köşeden çiz. `WHITE` = resmi olduğu gibi (renk değiştirmeden) çiz.
- **Satır 367:** Kuleyi (40, 264) noktasına çiz.

### 7.3 Dönen namlu (Satır 368–377)
`DrawTexturePro` resmi döndürerek çizebilen fonksiyon. Bizden **kaynak**, **hedef**, **merkez** ve **açı** istiyor:

- **Satır 368:** Yorum: bu değerleri `DrawTexturePro` istediği için hazırlıyoruz.
- **Satır 369:** `kaynak = {0, 0, 128, 48}` → **Kaynak**: png dosyasının hangi kısmını keseceğiz. (0,0)'dan başlayıp 128×48, yani resmin tamamı.
- **Satır 370:** `hedef = {136, 296, 128, 48}` → **Hedef**: kesilen resim ekranda nereye, hangi boyutta konacak.
- **Satır 371:** `merkez = {24, 24}` → Namlu hangi noktanın etrafında dönecek (dönme ekseni).
- **Satır 373–375:** Farenin konumu ve namluya uzaklığı (ateş etmedeki ile aynı).
- **Satır 376:** `aci = atan2f(...) * RAD2DEG;` → Açıyı bul, radyandan **dereceye** çevir (çizim fonksiyonu derece istiyor).
- **Satır 377:** `DrawTexturePro(namlu, kaynak, hedef, merkez, aci, WHITE);` → Namluyu **döndürerek** çiz. Böylece namlu fareyi takip eder.

### 7.4 Can barı (Satır 378–388)
- **Satır 379:** `bar_dolu = kule_cani * 8;` → Bar 160 piksel; max can 20 → 20 × 8 = 160.
- **Satır 380–381:** 160'tan büyükse 160 yap (taşmasın).
- **Satır 382–383:** 0'dan küçükse 0 yap (eksiye düşmesin).
- **Satır 386:** Gri arka plan kutusu (boş bar).
- **Satır 387:** Üstüne yeşil kutu, can kadar genişlikte (dolu kısım).
- **Satır 388:** Siyah çerçeve.

### 7.5 Mermileri çiz (Satır 390–399)
Aktif her mermi için:
- **Satır 393:** Dönme merkezi (20, 8) → merminin ortası.
- **Satır 394:** Kaynak: resmin tamamı (40×16).
- **Satır 395:** Hedef: ekranda merminin konumu.
- **Satır 396:** Merminin hızından açı bul → mermi gittiği yöne baksın.
- **Satır 397:** Döndürerek çiz.

### 7.6 Düşmanları çiz (Satır 400–417)
Aktif her düşman için tipine bak: 0 ise zombi (Satır 405), 1 ise iskelet (Satır 409), 2 ise dev (Satır 414) resmini çiz.
`DrawTextureV` = konumu `Vector2` olarak alan çizim fonksiyonu.

### 7.7 Ölüm efekti (Satır 418–430)
Aktif her efekt için süreye bak:
- 0 – 0.1 sn → `olum1` (Satır 423)
- 0.1 – 0.2 sn → `olum2` (Satır 425)
- 0.2 – 0.3 sn → `olum3` (Satır 427)

Resimler arka arkaya değiştiği için **animasyon** gibi görünür.

### 7.8 Yazılar ve butonlar (Satır 432–438)
- **Satır 433:** `DrawText(TextFormat("Can: %d", kule_cani), 20, 20, 30, WHITE);`
  → `TextFormat` yazının içine sayı koyar. `%d` yerine `kule_cani` değeri gelir. Ekranda "Can: 10" yazar.
- **Satır 434:** Aynısı coin için, sarı renkte.
- **Satır 436–438:** 3 butonun resmini, dikdörtgenlerinin x,y konumuna çiz
  (`buton_hiz.x`, `buton_hiz.y` gibi). Resim, tıklama alanıyla aynı yere çizildiği için buton doğru yerde görünür.

### 7.9 Oyun sonu ekranı (Satır 440–456)
Can 0 veya altıysa:
- Ekranı %70 karart,
- "OYUN BITTI" (kırmızı),
- Toplam coin (sarı),
- "Oldurdugun Yaratiklar" (yeşil),
- Zombi, İskelet, Dev sayıları (beyaz),
- Skor (sarı, Satır 448),
- Rekor kırıldıysa "SKOR KIRILDI!" (Satır 451), kırılmadıysa "En Yuksek Skor" (Satır 453),
- "Yeniden baslamak icin R".

**Satır 458:** `EndDrawing();` → Çizim bitti, kareyi ekrana gönder.

---

## 8. main() — Program Buradan Başlar (Satır 461–506)

C'de her program `main` fonksiyonundan başlar.

**Satır 464:** `InitWindow(1280, 720, "Kule Savunma");` → Pencereyi aç, başlığı "Kule Savunma".

**Satır 466–478:** `LoadTexture("resimler/....png")` → Her resmi dosyadan yükle ve değişkenine koy.
(Pencere açılmadan resim yüklenemez, o yüzden önce `InitWindow`. Satır 465'teki yorum da bunu söylüyor.)

**Satır 480:** `SkorOku();` → Önceki oyunlardan kalan rekoru `skolar.txt` dosyasından oku.

**Satır 482:** `SetTargetFPS(60);` → Saniyede 60 kare çalış.

**Satır 484:** `while (!WindowShouldClose()) {`
→ **Oyun döngüsü.** "Pencere kapatılmadığı sürece tekrarla." (ESC'ye veya X'e basınca kapanır.)

**Satır 485:** `Guncelle();` → Önce hesapla.

**Satır 486:** `ciz();` → Sonra çiz.

**Satır 489–501:** `UnloadTexture(...)` → Oyun kapanınca resimleri bellekten sil (temizlik).

**Satır 503:** `CloseWindow();` → Pencereyi kapat.

**Satır 505:** `return 0;` → Program hatasız bitti.

---

## 9. Sunumda Sorulabilecek Sorular ve Cevapları

**S: Mermi fareye doğru nasıl gidiyor?**
C: Fare ile namlu arasındaki x ve y farkından `atan2f` ile açıyı buluyoruz. `cos(açı)` ve `sin(açı)` ile
bu açıyı x ve y hızına çeviriyoruz, 800 ile çarpıp hız veriyoruz.

**S: Çarpışmayı nasıl kontrol ediyorsunuz?**
C: Her düşmanın etrafına görünmez bir dikdörtgen (hitbox) koyuyoruz. Raylib'in `CheckCollisionPointRec`
fonksiyonu ile merminin konumu bu dikdörtgenin içinde mi diye bakıyoruz.

**S: Neden `GetFrameTime()` ile çarpıyorsunuz?**
C: Bilgisayar hızına bağlı olmasın diye. Hız "kare başına" değil "saniye başına" olsun.
Yavaş bilgisayarda da hızlı bilgisayarda da oyun aynı hızda oynanır.

**S: Mermi ve düşmanları nasıl oluşturuyorsunuz?**
C: Baştan sabit boyutlu diziler açtık (50 mermi, 20 düşman). Her elemanın `aktif` bilgisi var.
Yeni mermi lazım olunca boş (aktif olmayan) bir yer bulup aktif yapıyoruz. Buna nesne havuzu (object pool) denir.

**S: Oyun nasıl zorlaşıyor?**
C: Her 10 saniyede düşman doğma süresi 0.05 saniye azalıyor (en az yaklaşık 0.6 saniye). Düşmanlar giderek daha sık geliyor.

**S: İşaretçiyi nerede, neden kullandınız?**
C: `KulehasarAl(int *can, int miktar)` fonksiyonunda. Düşman kuleye ulaşınca `KulehasarAl(&kule_cani, 2)` ile
kule canının adresini veriyoruz, fonksiyon `*can -= miktar` ile asıl değişkeni azaltıyor. Kopya verseydik asıl can değişmezdi.

**S: Skoru nasıl hesaplıyor ve saklıyorsunuz?**
C: Skor, öldürülen zombi, iskelet ve devlerin toplamı. Oyun bitince eski rekorla karşılaştırıyoruz; geçildiyse
`fprintf` ile `skolar.txt` dosyasına yazıp ekranda "SKOR KIRILDI!" gösteriyoruz. Oyun açılırken `fscanf` ile geri okuyoruz.

**S: `skolar.txt` silinirse ne olur?**
C: `fopen` `NULL` döndürür, rekor 0 kabul edilir. Oyun çökmez; ilk rekorda dosya yeniden oluşur.

**S: Struct neden kullandınız?**
C: Bir düşmanın konumu, hızı, tipi, canı gibi bilgilerini tek pakette tutmak için. Kod daha düzenli oluyor.
Üç düşman türü için ayrı struct yazmadık; hepsi `dusman` struct'ını kullanıyor, türünü `tip` alanı belirliyor.

**S: Butona tıklayınca neden ateş edilmiyor?**
C: Ateş etme şartında farenin butonların üstünde **olmaması** gerekiyor (`!CheckCollisionPointRec`).
Fare butonun üstündeyse tıklama ateş değil, geliştirme olarak sayılıyor.

**S: Butonların yeri nasıl belirleniyor?**
C: Her buton bir `Rectangle` (x, y, genişlik, yükseklik). Aynı dikdörtgen hem tıklamayı kontrol etmek
hem de buton resmini çizmek için kullanılıyor, bu yüzden görüntü ile tıklanan alan aynı yerde.

**S: Namlu fareyi nasıl takip ediyor?**
C: Her karede fare ile namlu arasındaki açıyı `atan2f` ile hesaplıyoruz, dereceye çevirip `DrawTexturePro`
ile namluyu o açıyla döndürerek çiziyoruz.

**S: Görselleri nasıl hazırladınız?**
C: Yapay zekâ aracı Claude ile ürettik. Boyutlarını koddaki değerlere uygun hazırladık (namlu 128×48, mermi 40×16 gibi).

**S: Guncelle ve ciz neden ayrı?**
C: Mantık (hesaplama) ile görüntüyü (çizim) ayırmak kodu düzenli yapar. Her karede önce hesaplıyoruz, sonra çiziyoruz.

**S: Neden düşman ve mermi sayısının sınırı var?**
C: Diziler sabit boyutlu. 50 mermi ve 20 düşman bu oyun için yeterli, bellek de sabit kalıyor.

---

## 10. Kısa Sözlük

- **Değişken:** Bilgi saklayan kutu (`int coin = 100;`)
- **int / float / bool:** Tam sayı / ondalıklı sayı / doğru-yanlış
- **Dizi (array):** Aynı tipten çok elemanı sırayla tutar, 0'dan başlar
- **struct:** Birden fazla bilgiyi bir pakette toplar
- **typedef:** Bir tipe kısa isim verir
- **Fonksiyon:** Bir işi yapan kod bloğu (`Guncelle`, `ciz`)
- **if:** Şart doğruysa çalıştır
- **for:** Belli sayıda tekrarla
- **while:** Şart doğru olduğu sürece tekrarla
- **break:** Döngüden hemen çık
- **return:** Fonksiyondan çık
- **&& / || / !:** VE / VEYA / DEĞİL
- **++ / --:** 1 artır / 1 azalt
- **+= / -=:** Üstüne ekle / üstünden çıkar
- **İşaretçi (pointer):** Bir değişkenin bellekteki adresini tutar (`int *can`)
- **& / \*:** Adresini al / adresteki değere git
- **fopen / fclose:** Dosyayı aç / kapat
- **fscanf / fprintf:** Dosyadan oku / dosyaya yaz
- **NULL:** "Hiçbir yeri göstermeyen" işaretçi; `fopen` dosyayı açamazsa bunu verir
- **FPS:** Saniyedeki kare sayısı
- **Texture:** Ekran kartına yüklenmiş resim
- **Hitbox:** Çarpışma için kullanılan görünmez kutu
- **Radyan / derece:** Açı birimleri. `atan2f` radyan verir, `RAD2DEG` ile dereceye çevrilir
