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
→ C'nin standart giriş/çıkış kütüphanesi (printf vs.). Bu projede aslında kullanılmıyor.

---

## 3. Sabitler ve Resim Değişkenleri (Satır 10–30)

### Sabitler (Satır 10–15)

`#define İSİM DEĞER` → "Kodda bu ismi gördüğün her yere bu sayıyı koy" demek. Değişmeyen değerler için kullanılır.
Avantajı: bir sayıyı değiştirmek istersen tek yerden değiştirirsin.

- **Satır 11:** `#define EKRAN_GENISLIK 1280` → Pencere 1280 piksel genişliğinde.
- **Satır 12:** `#define EKRAN_YUKSEKLIK 720` → Pencere 720 piksel yüksekliğinde.
- **Satır 13:** `#define MAX_MERMI 50` → Ekranda aynı anda en fazla 50 mermi olabilir.
- **Satır 14:** `#define MAX_DUSMAN 20` → Ekranda aynı anda en fazla 20 düşman olabilir.
- **Satır 15:** `#define MAX_EFEKT 20` → Aynı anda en fazla 20 ölüm efekti olabilir.

### Resim değişkenleri (Satır 17–30)

`Texture2D` raylib'in "resim" tipidir. Resmi ekran kartına yükler, sonra hızlıca çizebiliriz.
Burada sadece **kutular açıyoruz**, resimler daha sonra `main` içinde yükleniyor (Satır 415–427).

Bu değişkenler fonksiyonların **dışında** tanımlandığı için **global**. Yani her fonksiyon (Guncelle, ciz, main) bunları kullanabilir.

- **Satır 18–20:** `olum1`, `olum2`, `olum3` → Düşman ölünce çıkan patlama efektinin 3 karesi.
- **Satır 21:** `arkaplan` → Arka plan resmi.
- **Satır 22:** `kule` → Kulenin gövdesi.
- **Satır 23:** `namlu` → Kulenin dönen namlusu (fareyi takip eden kısım).
- **Satır 24:** `mermi_resmi` → Merminin resmi.
- **Satır 25:** `zombi1` → Zombi resmi.
- **Satır 26:** `iskelet` → İskelet resmi.
- **Satır 27:** `dev` → Dev resmi.
- **Satır 28–30:** `buton_can_resim`, `buton_hasar_resim`, `buton_hiz_resim` → 3 geliştirme butonunun resimleri.

> **Görseller hakkında:** `resimler/` klasöründeki bütün `.png` dosyaları (arka plan, kule, namlu, mermi,
> düşmanlar, ölüm efekti, butonlar) yapay zekâ aracı Claude ile üretildi (README'de yazıyor).
> Resimlerin boyutları koddaki sayılarla uyumlu: mesela namlu 128×48, mermi 40×16, normal düşman kutusu 96×128, dev 160×192.

---

## 4. Oyunun Ayarları / Durum Değişkenleri (Satır 31–61)

**Satır 32:** `int durum = 0;`
→ Oyun hangi ekranda? `0` = giriş ekranı ("SPACE'e bas"), `1` = oyun oynanıyor.
`int` = tam sayı.

**Satır 34:** `float zorluk_sayac = 0;`
→ Oyunun zamanla zorlaşması için süre sayacı. `float` = ondalıklı sayı (1.5 gibi).

**Satır 36:** `int mermi_hasar = 1;`
→ Bir mermi düşmanın canından kaç götürür. Başta 1.

**Satır 39:** `float atis_bekleme = 1.45f;`
→ İki atış arası en az kaç saniye beklenir. 1.45 saniye.
Sondaki `f` "bu float bir sayı" demek.

**Satır 40:** `float atis_sayac = 0;`
→ Bir sonraki atışa ne kadar süre kaldı. 0 veya altıysa ateş edebilirsin.

### Geliştirme butonları (Satır 41–46)
```c
Rectangle buton_hiz   = {20, 100, 220, 40};
Rectangle buton_can   = {20, 150, 220, 40};
Rectangle buton_hasar = {20, 200, 220, 40};
```
`Rectangle` = dikdörtgen. **Satır 43**'teki yorumda yazdığı gibi değerler sırasıyla `{x, y, genişlik, yükseklik}`.
Yani hız butonu sol üstten 20 piksel sağda, 100 piksel aşağıda, 220×40 boyutunda.
Can butonu y=150'de, hasar butonu y=200'de, yani alt alta 50'şer piksel arayla diziliyorlar.

Bu dikdörtgenler **iki yerde** kullanılıyor:
1. **Tıklamayı algılamak için** (Satır 273–290): Fare bu dikdörtgenin içinde mi?
2. **Resmi çizmek için** (Satır 392–394): Butonun resmi dikdörtgenin x, y noktasına çiziliyor.

Böylece butonun görüntüsü ile tıklanan alan hep aynı yerde oluyor.

> **Not:** Raylib'de (0,0) noktası ekranın **sol üst köşesi**. x sağa doğru, y **aşağı doğru** artar.

**Satır 49:** `int coin = 100;` → Başlangıç parası 100.

**Satır 52–54:** `sayac_dev`, `sayac_zombi`, `sayac_iskelet`
→ Kaç tane dev, zombi, iskelet öldürdük. Oyun sonunda gösterilir.

**Satır 57:** `int kule_cani = 10;` → Kulenin canı 10 ile başlıyor.

**Satır 60:** `float dusman_bekleme = 2.0f;` → Her 2 saniyede bir yeni düşman doğar.

**Satır 61:** `float dusman_sayac = 0;` → Bir sonraki düşmana ne kadar süre kaldı.

> **Sayaç mantığı (sunumda anlat!):** Sayaç her karede azalır. 0'a inince olay olur
> (ateş et / düşman doğsun), sonra sayaç tekrar "bekleme" değerine kurulur.
> Böylece olay belli aralıklarla gerçekleşir.

---

## 5. Struct'lar ve İşaretçi Fonksiyonu (Satır 62–94)

`struct` = birden fazla bilgiyi tek pakette toplamak. Mesela bir düşmanın konumu, hızı, canı, tipi var;
bunları ayrı ayrı değişkenlerde tutmak yerine tek bir "düşman" paketinde tutuyoruz.

`typedef` = bu pakete bir isim veriyoruz ki sonra kolayca kullanalım (her seferinde `struct ...` yazmayalım).

`Vector2` = raylib'in hazır tipi, içinde `x` ve `y` var. Konum veya hız için kullanılır.

`bool` = sadece doğru (1) veya yanlış (0) olabilen tip.

### 5.1 Ölüm efekti (Satır 63–70)
```c
typedef struct {
    Vector2 konum;   // efekt ekranın neresinde çıkacak
    float sure;      // efekt kaç saniyedir ekranda
    bool aktif;      // efekt şu an kullanımda mı
} olum;
olum olumdizi[MAX_EFEKT];   // 20 tane efektlik dizi
```
- **Satır 63–68:** `olum` adında yeni bir tip tanımlanıyor.
- **Satır 70:** `olum` tipinde 20 elemanlı bir **dizi** açıyoruz. Dizi = aynı tipten birçok elemanı sıralı tutmak.
  `olumdizi[0]`, `olumdizi[1]`, ... `olumdizi[19]` şeklinde erişilir (sayma **0'dan** başlar).
  Dizi olmasının sebebi: aynı anda birden fazla düşman ölebilir, her birinin efekti ayrı gösterilir.

### 5.2 Düşman (Satır 71–80)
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
- **Satır 71–78:** `dusman` tipi. Üç düşman türü için ayrı struct yok, hepsi aynı struct'ı kullanıyor;
  hangisi olduğu `tip` alanından anlaşılıyor.
- **Satır 80:** 20 düşmanlık dizi.

### 5.3 Mermi (Satır 82–90)
```c
typedef struct {
    Vector2 konum;        // mermi nerede
    Vector2 hiz;          // ne hızla, hangi yöne gidiyor
    bool mermi_aktifmi;   // şu an uçuyor mu
} Mermi;
Mermi mermiler[MAX_MERMI];   // 50 mermilik dizi
```
- **Satır 82–87:** `Mermi` tipi.
- **Satır 90:** 50 mermilik dizi.

> **ÖNEMLİ FİKİR (sunumda mutlaka söyle):** Oyunda yeni mermi/düşman "yaratılmıyor".
> Baştan 50 mermilik, 20 düşmanlık "havuz" var. Yeni mermi lazım olunca dizide
> **aktif olmayan** (boş) bir yer bulunup aktif yapılıyor. Mermi ekrandan çıkınca / düşman ölünce
> tekrar pasif yapılıyor ve o yer tekrar kullanılabiliyor. Buna **"object pool" (nesne havuzu)** denir.
> Bellek açısından verimli ve basit bir yöntem.

### 5.4 İşaretçi (Pointer) Fonksiyonu — KulehasarAl (Satır 91–94) — ÖDEVDE ZORUNLU
```c
void KulehasarAl(int *can, int miktar) {
    *can -= miktar;
}
```
**Satır 91:** Yorum: fonksiyonun ne yaptığını anlatıyor.

**Satır 92:** Fonksiyon tanımı. Geriye bir şey döndürmez (`void`). İki parametre alır:
- `int *can` → bir int'in **adresi** (işaretçi). `*` "bu bir adres" demek.
- `int miktar` → canın ne kadar azalacağı.

**Satır 93:** `*can -= miktar;` → `*can` = "o adresteki değer". Adresteki değerden `miktar` kadar çıkar.

**Satır 94:** Fonksiyon biter.

**Nasıl çağrılır?** `KulehasarAl(&kule_cani, 2);` (Satır 210, 213, 216) → `&` = "adresini ver".
Fonksiyona kule_cani'nin kendisi değil, adresi gider.

> **Sunumda böyle anlat:** "Normalde fonksiyona değişken verince kopyası gider, içeride değiştirsen
> asıl değişken değişmez. Biz `&` ile kule_cani'nin adresini verdik, fonksiyon da `*` ile o adrese gidip
> asıl canı azalttı. İşaretçiyi bu yüzden kullandık."

---

## 6. Guncelle() — Oyunun Beyni (Satır 96–308)

Bu fonksiyon **her karede** (saniyede 60 kez) çalışır. Hiçbir şey çizmez, sadece hesaplar.

**Satır 97:** `void Guncelle(void) {`
→ Fonksiyon tanımı. `void` = geriye bir şey döndürmez. Parantez içindeki `void` = parametre almaz.

### 6.1 Giriş ekranı (Satır 98–104)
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

### 6.2 Oyun bitti ve yeniden başlatma (Satır 105–126)
**Satır 105:** `if (kule_cani <= 0) {` → Kulenin canı 0 veya altına indiyse oyun bitti.

**Satır 106:** `if (IsKeyPressed(KEY_R)) {` → R tuşuna basıldıysa yeniden başlat:

- **Satır 108:** `mermi_hasar = 1;` → Hasar başa döner.
- **Satır 109:** `atis_bekleme = 1.45f;` → Atış bekleme başlangıç değerine (1.45 sn) döner.
- **Satır 110:** `dusman_bekleme = 2.0f;` → Düşman doğma aralığı başlangıç değerine (2 sn) döner. Zorluk sıfırlanır.
- **Satır 112:** `kule_cani = 10;` → Can 10'a döner.
- **Satır 113:** `coin = 0;` → Coin sıfırlanır.
- **Satır 114–116:** Öldürme sayaçları sıfırlanır.
- **Satır 117–119:** `for` döngüsüyle 20 düşmanın hepsi pasif yapılır (ekrandan silinir).
- **Satır 120–122:** Aynı şekilde 50 merminin hepsi pasif yapılır.

**`for` döngüsü nasıl okunur?**
```c
for (int i = 0; i < MAX_DUSMAN; i++)
```
"i'yi 0'dan başlat; i, 20'den küçük olduğu sürece tekrarla; her turda i'yi 1 artır."
Yani i = 0, 1, 2, ... 19 için içerideki kod çalışır. Dizinin her elemanını gezmek için kullanılır.

**Satır 125:** `return;` → Oyun bittiyse aşağıdaki oyun kodu çalışmasın.

### 6.3 Sayaçları azaltma (Satır 127–129)
```c
atis_sayac -= GetFrameTime();
dusman_sayac -= GetFrameTime();
```
`GetFrameTime()` = son kareden bu yana geçen süre (60 FPS'de ≈ 0.016 saniye).
`a -= b` demek `a = a - b` demek. Her karede sayaçlardan geçen süre düşülür.

### 6.4 Ateş etme (Satır 130–153)
**Satır 131–134:** Ateş etmek için **hepsi** doğru olmalı (`&&` = VE):
- `IsMouseButtonPressed(MOUSE_BUTTON_LEFT)` → Sol tık yapıldı,
- `atis_sayac <= 0` → Bekleme süresi doldu,
- `!CheckCollisionPointRec(GetMousePosition(), buton_hiz)` → Fare hız butonunun üstünde **değil** (`!` = DEĞİL),
- aynısı hasar ve can butonu için.

Yani butona tıklayınca yanlışlıkla ateş etmiyoruz.

**Satır 135:** `for (int i = 0; i < MAX_MERMI; i++) {` → 50 mermiyi tek tek gez.

**Satır 136:** `if (!mermiler[i].mermi_aktifmi) {` → Bu mermi boşta mı? (aktif değil mi?)

**Satır 137:** `mermiler[i].mermi_aktifmi = 1;` → Mermiyi aktif yap. `.` ile struct'ın içindeki alana erişiyoruz.

**Satır 139:** `mermiler[i].konum = (Vector2){136, 296};` → Mermiyi namlunun dönme merkezine koy (x=136, y=296).

**Satır 140:** `Vector2 fare = GetMousePosition();` → Farenin ekrandaki konumunu al.

**Satır 142–143:** Farenin namluya göre yatay ve dikey uzaklığı:
```c
float yatay_fark = fare.x - 136;
float dikey_fark = fare.y - 296;
```

**Satır 144:** `float aci = atan2f(dikey_fark, yatay_fark);`
→ Bu iki farktan **açıyı** hesapla. `atan2f` matematik fonksiyonu; sonucu **radyan** cinsinden verir.

**Satır 146–147:** Açıyı hıza çevir:
```c
mermiler[i].hiz.x = cosf(aci) * 800;
mermiler[i].hiz.y = sinf(aci) * 800;
```
cos → yatay bileşen, sin → dikey bileşen. 800 ile çarpınca mermi saniyede 800 piksel hızla **fareye doğru** gider.

> **Sunumda böyle anlat:** "Fare ile namlu arasında bir dik üçgen düşünün. atan2 ile açıyı bulduk,
> cos ve sin ile o açıyı x ve y hızına böldük. Böylece mermi tam farenin olduğu yöne gidiyor."

**Satır 148:** `atis_sayac = atis_bekleme;` → Bekleme süresini yeniden başlat.

**Satır 150:** `break;` → Döngüden çık. Bir tıkta **sadece 1** mermi atılsın diye.

### 6.5 Mermileri hareket ettirme (Satır 154–165)
**Satır 155:** 50 mermiyi gez.

**Satır 156:** Sadece aktif olanlarla ilgilen.

**Satır 157–158:**
```c
mermiler[j].konum.x += mermiler[j].hiz.x * GetFrameTime();
mermiler[j].konum.y += mermiler[j].hiz.y * GetFrameTime();
```
**Yeni konum = eski konum + hız × süre** (fizikteki yol = hız × zaman).
`GetFrameTime()` ile çarpmamızın sebebi: bilgisayar hızlı da olsa yavaş da olsa mermi aynı hızda gitsin.

**Satır 159–163:** Mermi ekranın dışına çıktıysa (x 1280'den büyük veya 0'dan küçük, ya da y 720'den büyük veya 0'dan küçük)
pasif yap. `||` = VEYA (biri doğruysa yeter).

### 6.6 Düşman doğurma (Satır 166–201)
**Satır 166:** `if (dusman_sayac <= 0)` → Düşman zamanı geldiyse.

**Satır 168:** 20 düşmanı gez.

**Satır 170:** Boşta olan bir düşman yeri bul.

**Satır 171:** Aktif yap.

**Satır 173:** `dusmanlar[i].konum = (Vector2){EKRAN_GENISLIK, 488};`
→ Ekranın en sağına (x=1280), yere (y=488) koy.

**Satır 174:** `dusmanlar[i].hiz = (Vector2){-60, 0};`
→ x hızı **-60** = saniyede 60 piksel **sola** gider. y hızı 0 = yukarı aşağı gitmez.

**Satır 175–176:** `dusmanlar[i].tip = GetRandomValue(0, 2);`
→ 0, 1 veya 2 arasında rastgele sayı seç. Bu düşmanın tipi olur.

**Satır 178–180:** Tip 2 (dev) ise y=424 yap. Dev daha uzun olduğu için biraz yukarıdan çizilir, ayakları yere bassın.

**Satır 182–193:** Tipe göre can ver:
- Zombi (tip 0) → 2 can
- İskelet (tip 1) → 1 can
- Dev (tip 2) → 4 can

**Satır 196:** `dusman_sayac = dusman_bekleme;` → Sayacı yeniden kur (2 saniye sonra yeni düşman).

**Satır 198:** `break;` → Sadece 1 düşman doğsun.

### 6.7 Düşmanları yürütme ve kuleye vurma (Satır 202–221)
**Satır 203–204:** Aktif düşmanları gez.

**Satır 205–206:** `konum.x += hiz.x * GetFrameTime();` → Düşmanı sola doğru ilerlet (hız negatif olduğu için x azalır).

**Satır 208:** `if (dusmanlar[j].konum.x <= 210)` → Düşman kuleye ulaştı mı? (x=210 kulenin önü)

**Satır 209–217:** Ulaştıysa kuleye hasar ver:
- Zombi → `KulehasarAl(&kule_cani, 2);` (−2 can)
- İskelet → `KulehasarAl(&kule_cani, 1);` (−1 can)
- Dev → `KulehasarAl(&kule_cani, 4);` (−4 can)

`&kule_cani` = kule_cani'nin **adresi**. Fonksiyon bu adrese gidip asıl canı azaltıyor (bkz. Bölüm 5.4).

**Satır 218:** Düşmanı pasif yap (kuleye çarpıp yok oldu).

### 6.8 Mermi–düşman çarpışması (Satır 222–270) — EN ÖNEMLİ KISIM
**Satır 224–225:** **İç içe iki döngü.** Her mermiyi her düşmanla tek tek karşılaştırıyoruz (50 × 20 = 1000 kontrol her karede).

**Satır 226:** İkisi de aktifse kontrol et.

**Satır 229:** `Rectangle kutu = {konum.x, konum.y, 96, 128};`
→ Düşmanın etrafına görünmez bir kutu çiz (96 genişlik, 128 yükseklik). Buna **hitbox** denir.

**Satır 231–234:** Dev büyük olduğu için kutusunu 160×192 yap.

**Satır 235–236:** `CheckCollisionPointRec(mermiler[j].konum, kutu)`
→ Raylib fonksiyonu: "Bu nokta (mermi) bu kutunun içinde mi?" Evet ise çarpışma var.

**Satır 237:** Mermi isabet etti, mermiyi sil (pasif yap).

**Satır 238:** `dusmanlar[k].can -= mermi_hasar;` → Düşmanın canını mermi hasarı kadar azalt.

**Satır 239:** `if (dusmanlar[k].can <= 0)` → Düşman öldü mü?

**Satır 241–255:** Öldüyse tipine göre sayaç artır ve coin ver:
- Zombi → `sayac_zombi++` (1 artır), `coin += 5`
- İskelet → `sayac_iskelet++`, `coin += 3`
- Dev → `sayac_dev++`, `coin += 10`

**Satır 256:** Düşmanı pasif yap (öldü).

**Satır 258–265:** Ölüm efekti başlat: efekt dizisinde boş yer bul, aktif yap,
süresini 0'dan başlat, konumunu ölen düşmanın konumu yap. `break` ile 1 efekt aç.

### 6.9 Butonlar — Geliştirmeler (Satır 271–290)
Üç butonun da mantığı aynı: **sol tık + fare butonun üstünde + yeterli coin + sınır aşılmamış** ise geliştirme yapılır.
Fare butonun üstünde mi sorusu, Bölüm 4'teki `Rectangle` ile `CheckCollisionPointRec` kullanılarak cevaplanıyor.

**Hız butonu (Satır 272–278):**
Sol tık + fare hız butonunun üstünde + en az 20 coin + bekleme 0.1'den büyükse:
→ 20 coin öde, `atis_bekleme -= 0.15f` (daha hızlı ateş).

**Can butonu (Satır 279–284):**
Sol tık + fare can butonunda + en az 20 coin + can 20 veya altındaysa:
→ `kule_cani += 2` (+2 can), 20 coin öde.

**Hasar butonu (Satır 285–290):**
Sol tık + fare hasar butonunda + en az 30 coin + hasar 4'ten küçükse:
→ `mermi_hasar += 1`, 30 coin öde. (En fazla 4 hasar.)

### 6.10 Ölüm efektinin süresi (Satır 291–299)
Aktif efektlerin süresini artır (`sure += GetFrameTime()`, Satır 294). 0.3 saniyeyi geçince efekti kapat (Satır 295–296).

### 6.11 Zorluk artışı (Satır 300–307)
**Satır 301:** Geçen süreyi zorluk sayacına ekle.

**Satır 302:** 10 saniye dolduysa:

**Satır 303:** Sayacı sıfırla.

**Satır 304–306:** Düşman doğma aralığı 0.6'dan büyükse 0.05 azalt.
→ **Her 10 saniyede düşmanlar biraz daha sık gelir.** En hızlı yaklaşık 0.6 saniyede bir.

**Satır 308:** `}` → Guncelle fonksiyonu bitti.

---

## 7. ciz() — Ekrana Çizme (Satır 310–408)

Raylib'de çizimler **her zaman** `BeginDrawing()` ile `EndDrawing()` arasında yapılır.
**Sıra önemli:** önce çizilen altta, sonra çizilen üstte kalır (önce arka plan, sonra karakterler, en son yazılar).

**Satır 311:** `void ciz(void) {` → Çizim fonksiyonu başlıyor.

### 7.1 Giriş ekranı (Satır 312–319)
- **Satır 313:** Oyun başlamadıysa (`durum == 0`):
- **Satır 314:** Çizime başla.
- **Satır 315:** `DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.7f));` → Tüm ekranı %70 siyah boya. `Fade` = saydamlık.
- **Satır 316:** `DrawText("BASLAMAK ICIN SPACE BAS", 350, 300, 50, WHITE);` → (350,300) noktasına 50 boyutunda beyaz yazı.
- **Satır 317:** Çizimi bitir.
- **Satır 318:** `return` → Oyunun geri kalanını çizme.

### 7.2 Arka plan ve kule (Satır 320–323)
- **Satır 320:** Çizime başla.
- **Satır 322:** `DrawTexture(arkaplan, 0, 0, WHITE);` → Arka planı sol üst köşeden çiz. `WHITE` = resmi olduğu gibi (renk değiştirmeden) çiz.
- **Satır 323:** Kuleyi (40, 264) noktasına çiz.

### 7.3 Dönen namlu (Satır 324–333)
`DrawTexturePro` resmi döndürerek çizebilen fonksiyon. Bizden **kaynak**, **hedef**, **merkez** ve **açı** istiyor:

- **Satır 324:** Yorum: bu değerleri `DrawTexturePro` istediği için hazırlıyoruz.
- **Satır 325:** `kaynak = {0, 0, 128, 48}` → **Kaynak**: png dosyasının hangi kısmını keseceğiz. (0,0)'dan başlayıp 128×48, yani resmin tamamı.
- **Satır 326:** `hedef = {136, 296, 128, 48}` → **Hedef**: kesilen resim ekranda nereye, hangi boyutta konacak.
- **Satır 327:** `merkez = {24, 24}` → Namlu hangi noktanın etrafında dönecek (dönme ekseni).
- **Satır 329–331:** Farenin konumu ve namluya uzaklığı (ateş etmedeki ile aynı).
- **Satır 332:** `aci = atan2f(...) * RAD2DEG;` → Açıyı bul, radyandan **dereceye** çevir (çizim fonksiyonu derece istiyor).
- **Satır 333:** `DrawTexturePro(namlu, kaynak, hedef, merkez, aci, WHITE);` → Namluyu **döndürerek** çiz. Böylece namlu fareyi takip eder.

### 7.4 Can barı (Satır 334–344)
- **Satır 335:** `bar_dolu = kule_cani * 8;` → Bar 160 piksel; max can 20 → 20 × 8 = 160.
- **Satır 336–337:** 160'tan büyükse 160 yap (taşmasın).
- **Satır 338–339:** 0'dan küçükse 0 yap (eksiye düşmesin).
- **Satır 342:** Gri arka plan kutusu (boş bar).
- **Satır 343:** Üstüne yeşil kutu, can kadar genişlikte (dolu kısım).
- **Satır 344:** Siyah çerçeve.

### 7.5 Mermileri çiz (Satır 346–355)
Aktif her mermi için:
- **Satır 349:** Dönme merkezi (20, 8) → merminin ortası.
- **Satır 350:** Kaynak: resmin tamamı (40×16).
- **Satır 351:** Hedef: ekranda merminin konumu.
- **Satır 352:** Merminin hızından açı bul → mermi gittiği yöne baksın.
- **Satır 353:** Döndürerek çiz.

### 7.6 Düşmanları çiz (Satır 356–373)
Aktif her düşman için tipine bak: 0 ise zombi (Satır 361), 1 ise iskelet (Satır 365), 2 ise dev (Satır 370) resmini çiz.
`DrawTextureV` = konumu `Vector2` olarak alan çizim fonksiyonu.

### 7.7 Ölüm efekti (Satır 374–386)
Aktif her efekt için süreye bak:
- 0 – 0.1 sn → `olum1` (Satır 379)
- 0.1 – 0.2 sn → `olum2` (Satır 381)
- 0.2 – 0.3 sn → `olum3` (Satır 383)

Resimler arka arkaya değiştiği için **animasyon** gibi görünür.

### 7.8 Yazılar ve butonlar (Satır 388–394)
- **Satır 389:** `DrawText(TextFormat("Can: %d", kule_cani), 20, 20, 30, WHITE);`
  → `TextFormat` yazının içine sayı koyar. `%d` yerine `kule_cani` değeri gelir. Ekranda "Can: 10" yazar.
- **Satır 390:** Aynısı coin için, sarı renkte.
- **Satır 392–394:** 3 butonun resmini, dikdörtgenlerinin x,y konumuna çiz
  (`buton_hiz.x`, `buton_hiz.y` gibi). Resim, tıklama alanıyla aynı yere çizildiği için buton doğru yerde görünür.

### 7.9 Oyun sonu ekranı (Satır 396–405)
Can 0 veya altıysa:
- Ekranı %70 karart,
- "OYUN BITTI" (kırmızı),
- Toplam coin (sarı),
- "Oldurugun Yaratiklar" (yeşil),
- Zombi, İskelet, Dev sayıları (beyaz),
- "Yeniden baslamak icin R".

**Satır 407:** `EndDrawing();` → Çizim bitti, kareyi ekrana gönder.

---

## 8. main() — Program Buradan Başlar (Satır 410–453)

C'de her program `main` fonksiyonundan başlar.

**Satır 413:** `InitWindow(1280, 720, "Kule Savunma");` → Pencereyi aç, başlığı "Kule Savunma".

**Satır 415–427:** `LoadTexture("resimler/....png")` → Her resmi dosyadan yükle ve değişkenine koy.
(Pencere açılmadan resim yüklenemez, o yüzden önce `InitWindow`. Satır 414'teki yorum da bunu söylüyor.)

**Satır 429:** `SetTargetFPS(60);` → Saniyede 60 kare çalış.

**Satır 431:** `while (!WindowShouldClose()) {`
→ **Oyun döngüsü.** "Pencere kapatılmadığı sürece tekrarla." (ESC'ye veya X'e basınca kapanır.)

**Satır 432:** `Guncelle();` → Önce hesapla.

**Satır 433:** `ciz();` → Sonra çiz.

**Satır 436–448:** `UnloadTexture(...)` → Oyun kapanınca resimleri bellekten sil (temizlik).

**Satır 450:** `CloseWindow();` → Pencereyi kapat.

**Satır 452:** `return 0;` → Program hatasız bitti.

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
- **FPS:** Saniyedeki kare sayısı
- **Texture:** Ekran kartına yüklenmiş resim
- **Hitbox:** Çarpışma için kullanılan görünmez kutu
- **Radyan / derece:** Açı birimleri. `atan2f` radyan verir, `RAD2DEG` ile dereceye çevrilir
