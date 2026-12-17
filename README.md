# CPU Zamanlayıcı Simülatörü (CPU Scheduling Simulator)

C dili ile geliştirilmiş, işletim sistemlerinde kullanılan temel CPU zamanlama algoritmalarını simüle eden ve performanslarını karşılaştıran konsol uygulaması.

## Özellikler

Program, kullanıcıdan alınan süreç bilgileriyle aşağıdaki 3 algoritmayı sırayla çalıştırır ve sonuçları kıyaslar:

* **FCFS (First-Come, First-Served):** İlk gelen ilk çalışır.
* **SJF (Shortest Job First):** Kesintisiz (Non-preemptive) en kısa iş önce çalışır.
* **Round Robin (RR):** Belirlenen quantum süresine göre sırayla çalıştırır.

### Çıktılar ve Metrikler
* Her algoritma için metin tabanlı **Gantt Şeması** (boşta kalınan `BOS` süreler dahil)
* Her bir süreç için detay tablosu (`Gelis`, `CPU`, `Bitis`, `Donus`, `Bekleme`)
* **Ortalama Bekleme Süresi** (Average Waiting Time)
* **Ortalama Dönüş Süresi** (Average Turnaround Time)
* **Bağlam Değişimi Sayısı** (Context Switches)
* En düşük ortalama bekleme süresine sahip algoritmanın otomatik karşılaştırması

## Kurulum ve Çalıştırma

Projeyi derlemek için sisteminizde bir C derleyicisi (GCC vb.) kurulu olmalıdır.

1. Depoyu klonlayın veya dosyayı indirin.
2. Terminalde dosyanın bulunduğu dizine gidip derleyin:
   ```bash
   gcc main.c -o cpu_zamanlayici
   ```
   *(Not: `main.c` yerine kendi kaynak dosyanızın adını yazın.)*
3. Programı çalıştırın:
   ```bash
   ./cpu_zamanlayici
   ```

## Örnek Kullanım

Program çalıştığında sizden sırasıyla şu bilgileri ister:
1. Toplam süreç sayısı
2. Her bir sürecin (`P1`, `P2`, ...) geliş zamanı ve CPU çalışma süresi
3. Round Robin algoritması için quantum süresi

**Girdi Örneği:**
```text
Surec sayisi: 3
P1 gelis ve CPU suresi: 0 5
P2 gelis ve CPU suresi: 1 3
P3 gelis ve CPU suresi: 2 8
Quantum suresi: 2
```

## Kullanılan Fonksiyonlar

* `sifirla()`: Yeni algoritma başlamadan önce global sayaçları sıfırlar.
* `gantt_ciz()`: Gantt şeması bloklarını ekrana basar ve bağlam değişimini sayar.
* `ortalamalar()`: Pointer kullanarak ortalama bekleme ve dönüş sürelerini hesaplar.
* `tablo_bas()`: Süreç verilerini `P1`'den başlayarak düzenli bir tabloda listeler.
* `fcfs()`, `sjf()`, `rr()`: İlgili zamanlama algoritmalarının simülasyonunu yürütür.

## Yazar
* **Eylül**
