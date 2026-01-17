# 🦅 Raven-1: UDP Tabanlı İHA Telemetri ve SQLite Log Sistemi

Bu proje, bir İnsansız Hava Aracı (İHA) ile Yer Kontrol İstasyonu (GCS) arasındaki yüksek hızlı telemetri haberleşmesini ve veri kayıt süreçlerini simüle eden profesyonel bir C++ sistemidir.

## 🎯 Proje Vizyonu
Savunma sanayii haberleşme protokollerini anlamak amacıyla geliştirilen bu sistem; düşük gecikmeli veri transferi, veri bütünlüğü doğrulaması (Checksum) ve uçuş verilerinin kalıcı olarak saklanması (Logging) mimarilerini kapsamaktadır.

## 🚀 Öne Çıkan Özellikler
- **Gerçek Zamanlı Haberleşme:** UDP protokolü kullanılarak saniyede 10 paket (100ms aralıklarla) veri transferi.
- **Binary Paketleme:** Veriler, ağ yükünü azaltmak amacıyla `struct padding-free` (binary) formatında iletilir.
- **Güvenli Veri Akışı:** Her paket içine gömülen `checksum` ile verinin yolda bozulup bozulmadığı anlık olarak doğrulanır.
- **Profesyonel Veritabanı Kaydı:** Gelen telemetri verileri (İrtifa, Hız, Batarya, Hava Kalitesi) SQLite veritabanına `ISO 8601` zaman damgasıyla otomatik işlenir.
- **Kritik Durum Analizi:** Batarya %20'nin altına indiğinde veya irtifa limiti aşıldığında terminal üzerinden görsel uyarılar (Kırmızı Alarm) verilir.

## 🛠️ Teknoloji Yığını
- **Dil:** C++ (MinGW-w64 / G++)
- **Veritabanı:** SQLite3
- **Haberleşme:** Socket Programming (Winsock2)
- **Protokol:** Özel Tasarlanmış UDP Telemetri Protokolü

## 📂 Dosya Yapısı
- `src/producer/`: Sanal İHA (Veri Gönderici)
- `src/receiver/`: Yer Kontrol İstasyonu (Veri Alıcı & Kayıt)
- `src/common/`: Ortak veri yapıları (protocol.h) ve SQLite kütüphanesi
- `build/`: Derlenmiş yürütülebilir dosyalar (.exe)

## 💿 Kurulum ve Derleme
Projenin çalışması için sisteminizde `g++` (MinGW) kurulu olmalıdır.

```bash
Stop-Process -Name "producer", "receiver" -Force -ErrorAction SilentlyContinue

gcc -c src/common/sqlite3.c -o build/sqlite3.o

g++ src/receiver/main_receiver.cpp build/sqlite3.o -o build/receiver.exe -lws2_32 -mconsole

g++ src/producer/main_producer.cpp -o build/producer.exe -lws2_32 -mconsole

./build/receiver.exe

./build/producer.exe

'''


**Geliştirici:** Arda Karadağ | Bilgisayar Programcılığı Öğrencisi

