# proje.c — Satır Satır Açıklama (Sunum Notu)

> VS Code'da bu dosyayı sağa, `proje.c`'yi sola koy, beraber oku.
> Önizleme için: bu dosya açıkken `Cmd+Shift+V`.

---

## 0. Önce Büyük Resim (sunuma bununla başla)

**Oyun ne?** Kule savunma oyunu. Solda bir kule var. Sağdan zombi, iskelet ve dev geliyor.
Fareyle nişan alıp sol tıkla ateş ediyorsun. Düşman öldürünce coin kazanıyorsun,
coin'le kuleyi güçlendiriyorsun (hız, can, hasar). Düşman kuleye ulaşırsa kulenin canı azalıyor, can bitince oyun bitiyor.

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

---

## 1. Kütüphaneler (Satır 1–3)

**Satır 1:** `#include "raylib.h"`
→ Raylib kütüphanesini projeye dahil ediyoruz. `InitWindow`, `DrawTexture`, `IsKeyPressed`
gibi bütün hazır fonksiyonlar buradan geliyor.

**Satır 2:** `#include <math.h>`
→ Matematik kütüphanesi. Açı hesabı için `atan2f`, `cosf`, `sinf` fonksiyonlarını kullanacağız.

**Satır 3:** `#include <stdio.h>`
→ C'nin standart giriş/çıkış kütüphanesi (printf vs.). Bu projede aslında kullanılmıyor.

**Satır 4:** boş satır, okunabilirlik için.

---

## 2. Sabitler (Satır 5–9)

`#define İSİM DEĞER` → "Kodda bu ismi gördüğün her yere bu sayıyı koy" demek. Değişmeyen değerler için kullanılır.
Avantajı: bir sayıyı değiştirmek istersen tek yerden değiştirirsin.

**Satır 5:** `#define EKRAN_GENISLIK 1280` → Pencere 1280 piksel genişliğinde.

**Satır 6:** `#define EKRAN_YUKSEKLIK 720` → Pencere 720 piksel yüksekliğinde.

**Satır 7:** `#define MAX_MERMI 50` → Ekranda aynı anda en fazla 50 mermi olabilir.

**Satır 8:** `#define MAX_DUSMAN 20` → Ekranda aynı anda en fazla 20 düşman olabilir.

**Satır 9:** `#define MAX_EFEKT 20` → Aynı anda en fazla 20 ölüm efekti olabilir.

---

## 3. Resim Değişkenleri (Satır 11–23)

`Texture2D` raylib'in "resim" tipidir. Resmi ekran kartına yükler, sonra hızlıca çizebiliriz.
Burada sadece **kutular açıyoruz**, resimler daha sonra `main` içinde yükleniyor.

Bu değişkenler fonksiyonların **dışında** tanımlandığı için **global**. Yani her fonksiyon (Guncelle, ciz, main) bunları kullanabilir.

- **Satır 11–13:** `olum1`, `olum2`, `olum3` → Düşman ölünce çıkan patlama efektinin 3 karesi.
- **Satır 14:** `arkaplan` → Arka plan resmi.
- **Satır 15:** `kule` → Kulenin gövdesi.
- **Satır 16:** `namlu` → Kulenin dönen namlusu (fareyi takip eden kısım).
- **Satır 17:** `mermi_resmi` → Merminin resmi.
- **Satır 18:** `zombi1` → Zombi resmi.
- **Satır 19:** `iskelet` → İskelet resmi.
- **Satır 20:** `dev` → Dev resmi.
- **Satır 21–23:** `buton_can_resim`, `buton_hasar_resim`, `buton_hiz_resim` → 3 geliştirme butonunun resimleri.

---

## 4. Oyunun Ayarları / Durum Değişkenleri (Satır 24–52)

`//` ile başlayan yerler **yorum satırı**. Bilgisayar okumaz, insanlar için not.

**Satır 25:** `int durum = 0;`
→ Oyun hangi ekranda? `0` = giriş ekranı ("SPACE'e bas"), `1` = oyun oynanıyor.
`int` = tam sayı.

**Satır 27:** `float zorluk_sayac = 0;`
→ Oyunun zamanla zorlaşması için süre sayacı. `float` = ondalıklı sayı (1.5 gibi).

**Satır 29:** `int mermi_hasar = 1;`
→ Bir mermi düşmanın canından kaç götürür. Başta 1.

**Satır 32:** `float atis_bekleme = 1.45f;`
→ İki atış arası en az kaç saniye beklenir. 1.45 saniye.
Sondaki `f` "bu float bir sayı" demek.

**Satır 33:** `float atis_sayac = 0;`
→ Bir sonraki atışa ne kadar süre kaldı. 0 veya altıysa ateş edebilirsin.

**Satır 35–37:** Butonların yeri ve boyutu.
```c
Rectangle buton_hiz = {20, 100, 220, 40};
```
`Rectangle` = dikdörtgen. Değerler sırasıyla `{x, y, genişlik, yükseklik}`.
Yani hız butonu sol üstten 20 piksel sağda, 100 piksel aşağıda, 220×40 boyutunda.
Can butonu y=150'de, hasar butonu y=200'de (alt alta diziliyorlar).

> **Not:** Raylib'de (0,0) noktası ekranın **sol üst köşesi**. x sağa doğru, y **aşağı doğru** artar.

**Satır 40:** `int coin = 100;` → Başlangıç parası 100.

**Satır 43–45:** `sayac_dev`, `sayac_zombi`, `sayac_iskelet`
→ Kaç tane dev, zombi, iskelet öldürdük. Oyun sonunda gösterilir.

**Satır 48:** `int kule_cani = 10;` → Kulenin canı 10 ile başlıyor.

**Satır 51:** `float dusman_bekleme = 2.0f;` → Her 2 saniyede bir yeni düşman doğar.

**Satır 52:** `float dusman_sayac = 0;` → Bir sonraki düşmana ne kadar süre kaldı.

> **Sayaç mantığı (sunumda anlat!):** Sayaç her karede azalır. 0'a inince olay olur
> (ateş et / düşman doğsun), sonra sayaç tekrar "bekleme" değerine kurulur.
> Böylece olay belli aralıklarla gerçekleşir.

---

## 5. Struct'lar — Kendi Veri Tiplerimiz (Satır 53–78)

`struct` = birden fazla bilgiyi tek pakette toplamak. Mesela bir düşmanın konumu, hızı, canı, tipi var;
bunları ayrı ayrı değişkenlerde tutmak yerine tek bir "düşman" paketinde tutuyoruz.

`typedef` = bu pakete bir isim veriyoruz ki sonra kolayca kullanalım.

`Vector2` = raylib'in hazır tipi, içinde `x` ve `y` var. Konum veya hız için kullanılır.

`bool` = sadece doğru (1) veya yanlış (0) olabilen tip.

### Ölüm efekti (Satır 54–60)
```c
typedef struct {
    Vector2 konum;   // efekt ekranın neresinde çıkacak
    float sure;      // efekt kaç saniyedir ekranda
    bool aktif;      // efekt şu an kullanımda mı
} olum;
olum olumdizi[MAX_EFEKT];   // 20 tane efektlik dizi
```
**Satır 60:** `olum` tipinde 20 elemanlı bir **dizi** açıyoruz. Dizi = aynı tipten birçok elemanı sıralı tutmak.
`olumdizi[0]`, `olumdizi[1]`, ... `olumdizi[19]` şeklinde erişilir (sayma **0'dan** başlar).

### Düşman (Satır 61–69)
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

### Mermi (Satır 71–78)
```c
typedef struct {
    Vector2 konum;        // mermi nerede
    Vector2 hiz;          // ne hızla, hangi yöne gidiyor
    bool mermi_aktifmi;   // şu an uçuyor mu
} Mermi;
Mermi mermiler[MAX_MERMI];   // 50 mermilik dizi
```

> **ÖNEMLİ FİKİR (sunumda mutlaka söyle):** Oyunda yeni mermi/düşman "yaratılmıyor".
> Baştan 50 mermilik, 20 düşmanlık "havuz" var. Yeni mermi lazım olunca dizide
> **aktif olmayan** (boş) bir yer bulunup aktif yapılıyor. Mermi ekrandan çıkınca / düşman ölünce
> tekrar pasif yapılıyor ve o yer tekrar kullanılabiliyor. Buna **"object pool" (nesne havuzu)** denir.
> Bellek açısından verimli ve basit bir yöntem.

---

### 5.1 İşaretçi (Pointer) Fonksiyonu — KulehasarAl (Satır 79–81) — ÖDEVDE ZORUNLU
```c
void KulehasarAl(int *can, int miktar) {
    *can -= miktar;
}
```
**Satır 79:** Fonksiyon tanımı. Geriye bir şey döndürmez (`void`). İki parametre alır:
- `int *can` → bir int'in **adresi** (işaretçi). `*` "bu bir adres" demek.
- `int miktar` → canın ne kadar azalacağı.

**Satır 80:** `*can -= miktar;` → `*can` = "o adresteki değer". Adresteki değerden `miktar` kadar çıkar.

**Satır 81:** Fonksiyon biter.

**Nasıl çağrılır?** `KulehasarAl(&kule_cani, 2);` → `&` = "adresini ver". Fonksiyona kule_cani'nin kendisi değil, adresi gider.

> **Sunumda böyle anlat:** "Normalde fonksiyona değişken verince kopyası gider, içeride değiştirsen
> asıl değişken değişmez. Biz `&` ile kule_cani'nin adresini verdik, fonksiyon da `*` ile o adrese gidip
> asıl canı azalttı. İşaretçiyi bu yüzden kullandık."

---

## 6. Guncelle() — Oyunun Beyni (Satır 83–272)

Bu fonksiyon **her karede** (saniyede 60 kez) çalışır. Hiçbir şey çizmez, sadece hesaplar.

**Satır 83:** `void Guncelle(void) {`
→ Fonksiyon tanımı. `void` = geriye bir şey döndürmez. Parantez içindeki `void` = parametre almaz.

### 6.1 Giriş ekranı (Satır 84–89)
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

### 6.2 Oyun bitti ve yeniden başlatma (Satır 90–109)
**Satır 90:** `if (kule_cani <= 0) {` → Kulenin canı 0 veya altına indiyse oyun bitti.

**Satır 91:** `if (IsKeyPressed(KEY_R)) {` → R tuşuna basıldıysa yeniden başlat:

- **Satır 92:** `mermi_hasar = 1;` → Hasar başa döner.
- **Satır 93:** `atis_bekleme = 0.5f;` → Atış bekleme 0.5 saniye olur.
- **Satır 95:** `kule_cani = 10;` → Can 10'a döner.
- **Satır 96:** `coin = 0;` → Coin sıfırlanır.
- **Satır 97–99:** Öldürme sayaçları sıfırlanır.
- **Satır 100–102:** `for` döngüsüyle 20 düşmanın hepsi pasif yapılır (ekrandan silinir).
- **Satır 103–105:** Aynı şekilde 50 merminin hepsi pasif yapılır.

**`for` döngüsü nasıl okunur?**
```c
for (int i = 0; i < MAX_DUSMAN; i++)
```
"i'yi 0'dan başlat; i, 20'den küçük olduğu sürece tekrarla; her turda i'yi 1 artır."
Yani i = 0, 1, 2, ... 19 için içerideki kod çalışır. Dizinin her elemanını gezmek için kullanılır.

**Satır 108:** `return;` → Oyun bittiyse aşağıdaki oyun kodu çalışmasın.

### 6.3 Sayaçları azaltma (Satır 110–111)
```c
atis_sayac -= GetFrameTime();
dusman_sayac -= GetFrameTime();
```
`GetFrameTime()` = son kareden bu yana geçen süre (60 FPS'de ≈ 0.016 saniye).
`a -= b` demek `a = a - b` demek. Her karede sayaçlardan geçen süre düşülür.

### 6.4 Ateş etme (Satır 113–132)
**Satır 113–116:** Ateş etmek için **hepsi** doğru olmalı (`&&` = VE):
- `IsMouseButtonPressed(MOUSE_BUTTON_LEFT)` → Sol tık yapıldı,
- `atis_sayac <= 0` → Bekleme süresi doldu,
- `!CheckCollisionPointRec(GetMousePosition(), buton_hiz)` → Fare hız butonunun üstünde **değil** (`!` = DEĞİL),
- aynısı hasar ve can butonu için.

Yani butona tıklayınca yanlışlıkla ateş etmiyoruz.

**Satır 117:** `for (int i = 0; i < MAX_MERMI; i++) {` → 50 mermiyi tek tek gez.

**Satır 118:** `if (!mermiler[i].mermi_aktifmi) {` → Bu mermi boşta mı? (aktif değil mi?)

**Satır 119:** `mermiler[i].mermi_aktifmi = 1;` → Mermiyi aktif yap. `.` ile struct'ın içindeki alana erişiyoruz.

**Satır 120:** `mermiler[i].konum = (Vector2){136, 296};` → Mermiyi namlunun ucuna koy (x=136, y=296).

**Satır 121:** `Vector2 fare = GetMousePosition();` → Farenin ekrandaki konumunu al.

**Satır 122–123:** Farenin namluya göre yatay ve dikey uzaklığı:
```c
float yatay_fark = fare.x - 136;
float dikey_fark = fare.y - 296;
```

**Satır 124:** `float aci = atan2f(dikey_fark, yatay_fark);`
→ Bu iki farktan **açıyı** hesapla. `atan2f` matematik fonksiyonu; sonucu **radyan** cinsinden verir.

**Satır 125–126:** Açıyı hıza çevir:
```c
mermiler[i].hiz.x = cosf(aci) * 800;
mermiler[i].hiz.y = sinf(aci) * 800;
```
cos → yatay bileşen, sin → dikey bileşen. 800 ile çarpınca mermi saniyede 800 piksel hızla **fareye doğru** gider.

> **Sunumda böyle anlat:** "Fare ile namlu arasında bir dik üçgen düşünün. atan2 ile açıyı bulduk,
> cos ve sin ile o açıyı x ve y hızına böldük. Böylece mermi tam farenin olduğu yöne gidiyor."

**Satır 127:** `atis_sayac = atis_bekleme;` → Bekleme süresini yeniden başlat.

**Satır 129:** `break;` → Döngüden çık. Bir tıkta **sadece 1** mermi atılsın diye.

### 6.5 Mermileri hareket ettirme (Satır 133–143)
**Satır 133:** 50 mermiyi gez.

**Satır 134:** Sadece aktif olanlarla ilgilen.

**Satır 135–136:**
```c
mermiler[j].konum.x += mermiler[j].hiz.x * GetFrameTime();
mermiler[j].konum.y += mermiler[j].hiz.y * GetFrameTime();
```
**Yeni konum = eski konum + hız × süre** (fizikteki yol = hız × zaman).
`GetFrameTime()` ile çarpmamızın sebebi: bilgisayar hızlı da olsa yavaş da olsa mermi aynı hızda gitsin.

**Satır 137–141:** Mermi ekranın dışına çıktıysa (x 1280'den büyük veya 0'dan küçük, ya da y 720'den büyük veya 0'dan küçük)
pasif yap. `||` = VEYA (biri doğruysa yeter).

### 6.6 Düşman doğurma (Satır 144–175)
**Satır 144:** `if (dusman_sayac <= 0)` → Düşman zamanı geldiyse.

**Satır 146:** 20 düşmanı gez.

**Satır 148:** Boşta olan bir düşman yeri bul.

**Satır 149:** Aktif yap.

**Satır 150:** `dusmanlar[i].konum = (Vector2){EKRAN_GENISLIK, 488};`
→ Ekranın en sağına (x=1280), yere (y=488) koy.

**Satır 151:** `dusmanlar[i].hiz = (Vector2){-60, 0};`
→ x hızı **-60** = saniyede 60 piksel **sola** gider. y hızı 0 = yukarı aşağı gitmez.

**Satır 152–153:** `dusmanlar[i].tip = GetRandomValue(0, 2);`
→ 0, 1 veya 2 arasında rastgele sayı seç. Bu düşmanın tipi olur.

**Satır 154–156:** Tip 2 (dev) ise y=424 yap. Dev daha uzun olduğu için biraz yukarıdan çizilir, ayakları yere bassın.

**Satır 157–168:** Tipe göre can ver:
- Zombi (tip 0) → 2 can
- İskelet (tip 1) → 1 can
- Dev (tip 2) → 4 can

**Satır 170:** `dusman_sayac = dusman_bekleme;` → Sayacı yeniden kur (2 saniye sonra yeni düşman).

**Satır 172:** `break;` → Sadece 1 düşman doğsun.

### 6.7 Düşmanları yürütme ve kuleye vurma (Satır 176–193)
**Satır 176–177:** Aktif düşmanları gez.

**Satır 178–179:** `konum.x += hiz.x * GetFrameTime();` → Düşmanı sola doğru ilerlet (hız negatif olduğu için x azalır).

**Satır 180:** `if (dusmanlar[j].konum.x <= 210)` → Düşman kuleye ulaştı mı? (x=210 kulenin önü)

**Satır 181–189:** Ulaştıysa kuleye hasar ver:
- Zombi → `KulehasarAl(&kule_cani, 2);` (−2 can)
- İskelet → `KulehasarAl(&kule_cani, 1);` (−1 can)
- Dev → `KulehasarAl(&kule_cani, 4);` (−4 can)

`&kule_cani` = kule_cani'nin **adresi**. Fonksiyon bu adrese gidip asıl canı azaltıyor (bkz. Bölüm 5.1).

**Satır 190:** Düşmanı pasif yap (kuleye çarpıp yok oldu).

### 6.8 Mermi–düşman çarpışması (Satır 195–239) — EN ÖNEMLİ KISIM
**Satır 195–196:** **İç içe iki döngü.** Her mermiyi her düşmanla tek tek karşılaştırıyoruz (50 × 20 = 1000 kontrol her karede).

**Satır 197:** İkisi de aktifse kontrol et.

**Satır 199:** `Rectangle kutu = {konum.x, konum.y, 96, 128};`
→ Düşmanın etrafına görünmez bir kutu çiz (96 genişlik, 128 yükseklik). Buna **hitbox** denir.

**Satır 201–204:** Dev büyük olduğu için kutusunu 160×192 yap.

**Satır 205–206:** `CheckCollisionPointRec(mermiler[j].konum, kutu)`
→ Raylib fonksiyonu: "Bu nokta (mermi) bu kutunun içinde mi?" Evet ise çarpışma var.

**Satır 207:** Mermi isabet etti, mermiyi sil (pasif yap).

**Satır 208:** `dusmanlar[k].can -= mermi_hasar;` → Düşmanın canını mermi hasarı kadar azalt.

**Satır 209:** `if (dusmanlar[k].can <= 0)` → Düşman öldü mü?

**Satır 211–225:** Öldüyse tipine göre sayaç artır ve coin ver:
- Zombi → `sayac_zombi++` (1 artır), `coin += 5`
- İskelet → `sayac_iskelet++`, `coin += 3`
- Dev → `sayac_dev++`, `coin += 10`

**Satır 226:** Düşmanı pasif yap (öldü).

**Satır 227–234:** Ölüm efekti başlat: efekt dizisinde boş yer bul, aktif yap,
süresini 0'dan başlat, konumunu ölen düşmanın konumu yap. `break` ile 1 efekt aç.

### 6.9 Butonlar — Geliştirmeler (Satır 241–256)
**Hız butonu (Satır 241–246):**
Sol tık + fare hız butonunun üstünde + en az 20 coin + bekleme 0.1'den büyükse:
→ 20 coin öde, `atis_bekleme -= 0.15f` (daha hızlı ateş).

**Can butonu (Satır 247–251):**
Sol tık + fare can butonunda + en az 20 coin + can 20 veya altındaysa:
→ `kule_cani += 2` (+2 can), 20 coin öde.

**Hasar butonu (Satır 252–256):**
Sol tık + fare hasar butonunda + en az 30 coin + hasar 4'ten küçükse:
→ `mermi_hasar += 1`, 30 coin öde. (En fazla 4 hasar.)

### 6.10 Ölüm efektinin süresi (Satır 257–264)
Aktif efektlerin süresini artır (`sure += GetFrameTime()`). 0.3 saniyeyi geçince efekti kapat.

### 6.11 Zorluk artışı (Satır 265–271)
**Satır 265:** Geçen süreyi zorluk sayacına ekle.

**Satır 266:** 10 saniye dolduysa:

**Satır 267:** Sayacı sıfırla.

**Satır 268–270:** Düşman doğma aralığı 0.6'dan büyükse 0.05 azalt.
→ **Her 10 saniyede düşmanlar biraz daha sık gelir.** En hızlı 0.6 saniyede bir.

**Satır 272:** `}` → Guncelle fonksiyonu bitti.

---

## 7. ciz() — Ekrana Çizme (Satır 274–364)

Raylib'de çizimler **her zaman** `BeginDrawing()` ile `EndDrawing()` arasında yapılır.
**Sıra önemli:** önce çizilen altta, sonra çizilen üstte kalır (önce arka plan, sonra karakterler, en son yazılar).

### 7.1 Giriş ekranı (Satır 275–281)
- **Satır 276:** Çizime başla.
- **Satır 277:** `DrawRectangle(0, 0, 1280, 720, Fade(BLACK, 0.7f));` → Tüm ekranı %70 siyah boya. `Fade` = saydamlık.
- **Satır 278:** `DrawText("BASLAMAK ICIN SPACE BAS", 350, 300, 50, WHITE);` → (350,300) noktasına 50 boyutunda beyaz yazı.
- **Satır 279:** Çizimi bitir.
- **Satır 280:** `return` → Oyunun geri kalanını çizme.

### 7.2 Arka plan ve kule (Satır 282–285)
- **Satır 282:** Çizime başla.
- **Satır 284:** `DrawTexture(arkaplan, 0, 0, WHITE);` → Arka planı sol üst köşeden çiz. `WHITE` = resmi olduğu gibi (renk değiştirmeden) çiz.
- **Satır 285:** Kuleyi (40, 264) noktasına çiz.

### 7.3 Dönen namlu (Satır 286–293)
- **Satır 286:** `kaynak = {0, 0, 128, 48}` → Namlu resminin hangi kısmını alacağız (tamamı: 128×48).
- **Satır 287:** `hedef = {136, 296, 128, 48}` → Ekranda nereye çizeceğiz.
- **Satır 288:** `merkez = {24, 24}` → Namlu hangi noktanın etrafında dönecek (dönme ekseni).
- **Satır 289–291:** Farenin konumu ve namluya uzaklığı (ateş etmedeki ile aynı).
- **Satır 292:** `aci = atan2f(...) * RAD2DEG;` → Açıyı bul, radyandan **dereceye** çevir (çizim fonksiyonu derece istiyor).
- **Satır 293:** `DrawTexturePro(namlu, kaynak, hedef, merkez, aci, WHITE);` → Namluyu **döndürerek** çiz. Böylece namlu fareyi takip eder.

### 7.4 Can barı (Satır 295–303)
- **Satır 295:** `bar_dolu = kule_cani * 8;` → Bar 160 piksel; max can 20 → 20 × 8 = 160.
- **Satır 296–297:** 160'tan büyükse 160 yap (taşmasın).
- **Satır 298–299:** 0'dan küçükse 0 yap (eksiye düşmesin).
- **Satır 301:** Gri arka plan kutusu (boş bar).
- **Satır 302:** Üstüne yeşil kutu, can kadar genişlikte (dolu kısım).
- **Satır 303:** Siyah çerçeve.

### 7.5 Mermileri çiz (Satır 305–313)
Aktif her mermi için:
- **Satır 307:** Dönme merkezi (20, 8) → merminin ortası.
- **Satır 308:** Resmin tamamı (40×16).
- **Satır 309:** Ekranda merminin konumuna çiz.
- **Satır 310:** Merminin hızından açı bul → mermi gittiği yöne baksın.
- **Satır 311:** Döndürerek çiz.

### 7.6 Düşmanları çiz (Satır 314–330)
Aktif her düşman için tipine bak: 0 ise zombi, 1 ise iskelet, 2 ise dev resmini çiz.
`DrawTextureV` = konumu `Vector2` olarak alan çizim fonksiyonu.

### 7.7 Ölüm efekti (Satır 331–343)
Aktif her efekt için süreye bak:
- 0 – 0.1 sn → `olum1`
- 0.1 – 0.2 sn → `olum2`
- 0.2 – 0.3 sn → `olum3`

Resimler arka arkaya değiştiği için **animasyon** gibi görünür.

### 7.8 Yazılar ve butonlar (Satır 345–350)
- **Satır 345:** `DrawText(TextFormat("Can: %d", kule_cani), 20, 20, 30, WHITE);`
  → `TextFormat` yazının içine sayı koyar. `%d` yerine `kule_cani` değeri gelir. Ekranda "Can: 10" yazar.
- **Satır 346:** Aynısı coin için, sarı renkte.
- **Satır 348–350:** 3 butonun resmini, dikdörtgenlerinin x,y konumuna çiz.

### 7.9 Oyun sonu ekranı (Satır 352–361)
Can 0 veya altıysa:
- Ekranı %70 karart,
- "OYUN BITTI" (kırmızı),
- Toplam coin (sarı),
- "Oldurugun Yaratiklar" (yeşil),
- Zombi, İskelet, Dev sayıları (beyaz),
- "Yeniden baslamak icin R".

**Satır 363:** `EndDrawing();` → Çizim bitti, kareyi ekrana gönder.

---

## 8. main() — Program Buradan Başlar (Satır 366–404)

C'de her program `main` fonksiyonundan başlar.

**Satır 368:** `InitWindow(1280, 720, "Kule Savunma");` → Pencereyi aç, başlığı "Kule Savunma".

**Satır 369–381:** `LoadTexture("resimler/....png")` → Her resmi dosyadan yükle ve değişkenine koy.
(Pencere açılmadan resim yüklenemez, o yüzden önce `InitWindow`.)

**Satır 382:** `SetTargetFPS(60);` → Saniyede 60 kare çalış.

**Satır 383:** `while (!WindowShouldClose()) {`
→ **Oyun döngüsü.** "Pencere kapatılmadığı sürece tekrarla." (ESC'ye veya X'e basınca kapanır.)

**Satır 384:** `Guncelle();` → Önce hesapla.

**Satır 385:** `ciz();` → Sonra çiz.

**Satır 387–399:** `UnloadTexture(...)` → Oyun kapanınca resimleri bellekten sil (temizlik).

**Satır 401:** `CloseWindow();` → Pencereyi kapat.

**Satır 403:** `return 0;` → Program hatasız bitti.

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
C: Her 10 saniyede düşman doğma süresi 0.05 saniye azalıyor (en az 0.6 saniye). Düşmanlar giderek daha sık geliyor.

**S: İşaretçiyi nerede, neden kullandınız?**
C: `KulehasarAl(int *can, int miktar)` fonksiyonunda. Düşman kuleye ulaşınca `KulehasarAl(&kule_cani, 2)` ile
kule canının adresini veriyoruz, fonksiyon `*can -= miktar` ile asıl değişkeni azaltıyor. Kopya verseydik asıl can değişmezdi.

**S: Struct neden kullandınız?**
C: Bir düşmanın konumu, hızı, tipi, canı gibi bilgilerini tek pakette tutmak için. Kod daha düzenli oluyor.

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
- **Fonksiyon:** Bir işi yapan kod bloğu (`Guncelle`, `ciz`)
- **if:** Şart doğruysa çalıştır
- **for:** Belli sayıda tekrarla
- **while:** Şart doğru olduğu sürece tekrarla
- **break:** Döngüden hemen çık
- **return:** Fonksiyondan çık
- **&& / || / !:** VE / VEYA / DEĞİL
- **++ / --:** 1 artır / 1 azalt
- **İşaretçi (pointer):** Bir değişkenin bellekteki adresini tutar (`int *can`)
- **& / *:** Adresini al / adresteki değere git
- **+= / -=:** Üstüne ekle / üstünden çıkar
- **FPS:** Saniyedeki kare sayısı
- **Texture:** Ekran kartına yüklenmiş resim
- **Hitbox:** Çarpışma için kullanılan görünmez kutu
