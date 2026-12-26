# Ödev 2 · TM4C123GH6P ile LCD’de Dijital Saat

Bu projede TM4C123GH6P mikrodenetleyicisiyle bir karakter LCD’sinin üst satırına adımı, alt satırına ise 24 saat biçiminde çalışan bir dijital saat yazdırdım. Üst satırı yalnızca başlangıçta yazdırıyorum. Her saniye sadece saatin sekiz karakterini güncelliyorum.

[Kaynak kodu incele](./main.c) · [Başlangıç saatini ayarla](#başlangıç-saatini-ayarlama)

![LCD’nin üst satırında IBRAHIM AKCAY yazıyor. Alt satırdaki saat 23:59:59’dan 00:00:00’a geçiyor.](./lcd.gif)

*Animasyon, gece yarısı geçişini göstermek için 23:59:54’ten başlar. Programın varsayılan başlangıç saati 00:00:00’dır.*

## Gece yarısında ne oluyor?

Gün içinde geçen saniye sayısını `gunSaniyesi` değişkeninde tutuyorum. Timer0A her saniye zaman aşımı bayrağını ayarladığında ana döngü bu bayrağı temizleyip sayacı güncelliyor.

```c
gunSaniyesi = (gunSaniyesi + 1U) % 86400U;
```

Bir gün 86.400 saniye sürer. Saat `23:59:59` olduğunda sayaç 86.399 değerindedir. Bir saniye sonra bölümden kalan sıfır olur ve ekranda `00:00:00` görünür.

Sayaç bellekte tutulduğu için kart yeniden başlatıldığında saat, kodda tanımlanan başlangıç değerine döner.

## LCD bağlantıları

LCD’yi 4 bit modunda sürmek için Port B üzerindeki altı GPIO pinini kullandım.

| LCD sinyali | TM4C123GH6P pini | Görevi |
| --- | --- | --- |
| RS | PB0 | Komut veya karakter verisini seçer |
| E | PB1 | Her 4 bitlik aktarım için darbe üretir |
| D4 | PB4 | Veri biti 4 |
| D5 | PB5 | Veri biti 5 |
| D6 | PB6 | Veri biti 6 |
| D7 | PB7 | Veri biti 7 |

Tablo yalnızca yazılımın kontrol ettiği sinyalleri gösterir. LCD’nin besleme, kontrast ve yazma modu (R/W) bağlantılarını kullandığın modülün veri sayfasına göre yap.

## Saat nasıl çalışıyor?

1. **LCD’yi başlatma.** `LCD_Baslat()` ekranı 4 bit ve iki satır moduna ayarlar. `LCD_Gonder()` her baytın önce üst, sonra alt dört bitini gönderir.
2. **Saniyeleri sayma.** Timer0A periyodik modda çalışır. Ana döngü zaman aşımı bayrağını kontrol eder, her zaman aşımında bayrağı temizler ve sayacı bir artırır.
3. **Saati biçimlendirme.** `SaatiYaz()` gün içinde geçen saniyeleri saat, dakika ve saniyeye dönüştürür. `IkiHane()` tek basamaklı değerlerin başına sıfır ekler.
4. **Ekranı güncelleme.** `0x81` komutu adı ilk satırın ikinci sütunundan, `0xC4` komutu saati ikinci satırın beşinci sütunundan başlatır.

## Başlangıç saatini ayarlama

Örneğin saati **14:30:00** değerinden başlatmak için [main.c](./main.c) dosyasının başındaki üç sabiti değiştirip programı yeniden derle.

```c
#define BASLANGIC_SAAT   14U
#define BASLANGIC_DAKIKA 30U
#define BASLANGIC_SANIYE 0U
```

Saat için 0–23, dakika ve saniye için 0–59 aralığında değerler kullan. Üst satırdaki metni değiştirmek için `LCD_Yazi("IBRAHIM AKCAY");` satırını düzenle.

## Code Composer Studio ile derleme

1. TM4C123GH6P hedefli bir CCS projesi oluştur. Hedefe uygun başlangıç dosyasını ve bağlayıcı komut dosyasını projeye ekle.
2. Projedeki örnek ana programı [main.c](./main.c) ile değiştir. Projede yalnızca bir `main()` fonksiyonu bulunmalı.
3. TivaWare ana klasörünü derleyicinin başlık dosyası arama yollarına, `driverlib/ccs/Debug/driverlib.lib` dosyasını bağlayıcının kütüphanelerine ekle.
4. **Project → Build Project** ile derle. Kod, ana osilatör için 16 MHz kristal kullanacak şekilde ayarlanmıştır.

**Derleme kontrolü** — TI ARM Compiler 20.2.7.LTS ve TivaWare 2.2.0.295 ile derleme ve bağlama tamamlandı. Fiziksel kart üzerinde test yapılmadı.

---

[Ibrahim Akcay · EVNLuzia](https://github.com/EVNLuzia) · [Ödev 1 – LCD’de kayan yazı](https://github.com/EVNLuzia/TM4C123GH6P-ile-LCD-ye-yazma)
