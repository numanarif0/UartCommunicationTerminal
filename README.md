<div align="center">

# UART Communication Terminal

**Windows için Seri Port (UART) Haberleşme Terminali**

STM32 gibi mikrodenetleyicilerle seri port üzerinden haberleşmek için geliştirilmiş, GTKmm tabanlı masaüstü uygulaması.

</div>

---

## Hakkında

UART Communication Terminal, bir bilgisayarın seri (COM) portları üzerinden mikrodenetleyiciler ve diğer cihazlarla iki yönlü veri alışverişi yapmayı sağlayan grafik arayüzlü bir terminal uygulamasıdır. Kullanılabilir portları tarar, seçilen porta bağlanır, gelen veriyi canlı olarak gösterir ve kullanıcının gönderdiği komutları cihaza iletir.

Seri haberleşme katmanı doğrudan Windows API (Win32) üzerine kurulmuştur ve 8 veri biti, parity yok, 1 stop biti (8N1) yapılandırmasıyla çalışır.

---

## Özellikler

- **Port tarama** — Sistemdeki kullanılabilir COM portlarını otomatik olarak listeler.
- **Bağlan / kes** — Seçilen porta istenen baud hızında bağlanır.
- **Komut gönderme** — Giriş alanına yazılan komutları seri port üzerinden iletir.
- **Canlı kayıt** — Gelen veriler gerçek zamanlı olarak günlük (log) penceresinde görüntülenir.
- **Durum çubuğu** — Bağlantı durumunu ve geri bildirimleri gösterir.

---

## Teknoloji Yığını

- **Dil:** C++17
- **Arayüz:** [GTKmm 4.0](https://gtkmm.org/)
- **Seri haberleşme:** Windows API (Win32 `CreateFile`, `DCB`, `SetCommState`, `CommTimeouts`)
- **Eşzamanlılık:** `std::thread`, `std::mutex`
- **Derleme:** Makefile (g++)

> **Not:** Seri haberleşme katmanı Win32 API kullandığından uygulama **Windows** içindir (örneğin MSYS2 / MinGW ortamı).

---

## Proje Yapısı

```
UartCommunicationTerminal/
├── main.cpp            # Uygulama giriş noktası (GTKmm Application)
├── MainWindow.hpp/.cpp # Arayüz mantığı: port tarama, bağlantı, log
├── serial.hpp/.cpp     # Win32 tabanlı seri port sınıfı
├── window.ui           # GTK arayüz tanımı
└── makefile            # Derleme yapılandırması
```

---

## Kurulum ve Çalıştırma

### Gereksinimler
- Windows üzerinde MSYS2 / MinGW (g++) ortamı
- GTKmm 4.0 (`pkg-config` ile bulunabilir olmalı)
- `make`

### Derleme

```bash
make
```

Bu komut `arayuz_app.exe` dosyasını üretir.

### Çalıştırma

```bash
./arayuz_app.exe
```

Uygulama açıldığında **portları tara**, listeden bir COM portu seç, **bağlan** ve komut girişinden cihazına veri gönder.

---

## İletişim

- **E-posta:** numanarifdeniz@gmail.com
- **GitHub:** [github.com/numanarif0](https://github.com/numanarif0)
- **LinkedIn:** [linkedin.com/in/numanarifdeniz](https://linkedin.com/in/numanarifdeniz)
