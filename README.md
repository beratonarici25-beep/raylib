# Kule Savunma (raylib / C)

## Ekip

| Ad Soyad | Öğrenci No |
|---|---|
| Berat Onarıcı | 26253030 |
| Fatih Tezcan | 26253050 |
| Numan Mak | 25253510 |

## Seçilen Proje Alternatifi

**Alternatif 3** – Kule savunma oyunu.

Solda sabit bir kule var, sağdan zombi, iskelet ve dev geliyor. Fareyle nişan alıp sol tıkla ateş edilir. Düşman öldürünce coin kazanılır, coin ile kule geliştirilir (atış hızı, kule canı, mermi hasarı). Zamanla düşmanlar daha sık gelir. Kule canı bitince oyun biter.

**Kontroller:** `SPACE` başla · Fare ile nişan · `Sol tık` ateş / buton · `R` yeniden başla · `ESC` çıkış

## Derleme ve Çalıştırma

Gereken: raylib (Windows'ta `C:\raylib` kurulumu, w64devkit gcc ile gelir).

**Windows:**
```
C:/raylib/w64devkit/bin/gcc.exe proje.c -o proje.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
proje.exe
```

**Linux:**
```
gcc proje.c -o proje -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./proje
```

> Oyun `resimler/` klasörünü **çalıştırıldığı klasörde** arar. Exe'yi proje klasörünün içinden çalıştırın.

## Dosya Yapısı

```
proje.c        Oyunun tüm kodu
resimler/      Görseller (.png)
skolar.txt     En yüksek skor (öldürülen zombi, iskelet, dev sayıları ve toplamı)
oynanis.gif    Oynanış görseli
```

## Zorunlu İşaretçi (Pointer) Kullanımı

**Dosya:** `proje.c` · **Fonksiyon:** `void KulehasarAl(int *can, int miktar)`

```c
void KulehasarAl(int *can, int miktar) {
    *can -= miktar;
}
```

**Amacı:** Düşman kuleye ulaştığında kulenin canını azaltmak. Fonksiyona `kule_cani` değişkeninin kopyası değil **adresi** verilir (`&kule_cani`). Fonksiyon `*can` ile o adresteki asıl değeri değiştirir. Kopya verilseydi fonksiyon içindeki azalma asıl cana yansımazdı.

**Kullanıldığı yer:** `Guncelle()` içinde, düşman tipine göre:
- Zombi: `KulehasarAl(&kule_cani, 2);`
- İskelet: `KulehasarAl(&kule_cani, 1);`
- Dev: `KulehasarAl(&kule_cani, 4);`

## Ekip Görev Paylaşımı

| Kişi | Yaptığı kısım |
|---|---|
| Berat Onarıcı | `ciz()` fonksiyonu: arka plan, kule, dönen namlu, can barı, mermi/düşman/ölüm efekti çizimi, yazılar, giriş ve oyun bitti ekranları |
| Numan Mak | `Guncelle()` fonksiyonu: başlatma, ateş etme, mermi ve düşman hareketi, çarpışma, coin, geliştirmeler, zorluk artışı, yeniden başlatma |
| Fatih Tezcan | Görseller (`resimler/`), geliştirme butonları ve struct'lar (`olum`, `dusman`, `Mermi`) |

## Kullanılan Görsel Kaynakları

`resimler/` klasöründeki tüm görseller (arka plan, kule, namlu, mermi, zombi, iskelet, dev, ölüm efekti, butonlar) yapay zekâ aracı **Claude (Anthropic)** ile üretilmiştir.
