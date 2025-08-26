# MINITALK PROJECT (42 NORM COMPLIANT) - LINUX/WSL READY

## Proje Açıklaması

42 norm kurallarına uygun olarak geliştirilmiş Minitalk projesi. İki program arasında UNIX sinyalleri kullanarak iletişim kurar. **Linux/WSL ortamı için optimize edilmiştir.**

## Linux/WSL Kurulum ve Çalıştırma

### Sistem Gereksinimleri
- Linux dağıtımı (Ubuntu, Debian vb.) veya WSL
- GCC derleyici
- Make utility

### Kurulum
```bash
# WSL'de proje dizinine git
cd /mnt/c/Users/B/Desktop/piscine/MiniTalk

# Veya Linux'ta klonla
git clone <repo-url>
cd MiniTalk
```

### Derleme ve Test
```bash
# Mandatory ve bonus derleme
make
make bonus

# Linux için hazırlanmış test scripti
chmod +x test_linux.sh
./test_linux.sh

# Manuel test
./server &
./client <server_pid> "Hello Linux!"
```

## Özellikler

### Mandatory (Zorunlu) Kısım
- ✅ Server ve client executables
- ✅ SIGUSR1 ve SIGUSR2 sinyalleri kullanımı
- ✅ Server PID ekrana yazdırma
- ✅ String iletimi ve görüntüleme
- ✅ Çoklu client desteği
- ✅ Bellek sızıntısı yok
- ✅ 42 Norm uyumlu kod

### Bonus Kısım
- ✅ Server acknowledgment sistemi
- ✅ Client'ta progress indicator (nokta gösterimi)
- ✅ Message byte sayısı bildirimi
- ✅ Unicode karakter desteği

## 42 Norm Kuralları Uyumluluğu

- ✅ Her dosyada maksimum 5 fonksiyon
- ✅ Her fonksiyon maksimum 25 satır
- ✅ Global değişken kullanımı sadece gerekli yerlerde
- ✅ Değişkenler ayrı satırlarda tanımlandı
- ✅ Proper header include yapısı
- ✅ Error handling implementations

## Dosya Yapısı

```
MiniTalk/
├── Makefile              # Derleme kuralları
├── minitalk.h           # Ana header dosyası
├── minitalk_bonus.h     # Bonus header dosyası
├── server.c             # Zorunlu server
├── client.c             # Zorunlu client
├── server_bonus.c       # Bonus server
├── client_bonus.c       # Bonus client
├── utils.c              # Utility fonksiyonları
└── README.md            # Bu dosya
```

## Derleme ve Çalıştırma

### Zorunlu Kısım
```bash
make
./server
# Yeni terminal:
./client <server_pid> "Your message"
```

### Bonus Kısım
```bash
make bonus
./server_bonus
# Yeni terminal:
./client_bonus <server_pid> "Your message"
```

## Teknik Detaylar

### Signal Communication
- **SIGUSR1**: Bit değeri 0
- **SIGUSR2**: Bit değeri 1
- Her karakter 8 bit olarak MSB'den LSB'ye gönderilir
- `sigaction()` kullanılarak güvenli sinyal yakalama

### Bonus Features
1. **Acknowledgment System**: Server her bit aldığında client'a onay gönderir
2. **Progress Display**: Client mesaj gönderirken "." işaretleri gösterir
3. **Byte Count**: Server alınan mesaj byte sayısını bildirir
4. **Unicode Support**: UTF-8 karakterler desteklenir

### Memory Management
- Dinamik bellek tahsisi yapılmaz
- Global struct'lar kullanılarak state management
- Stack-based değişkenler ile bellek güvenliği

## Global Değişken Kullanımı

### Server
```c
t_server g_server; // Signal handler için gerekli state bilgisi
```

### Client  
```c
t_client g_client; // Acknowledgment tracking için gerekli
```

## Test Senaryoları

### Temel Testler
```bash
./client <pid> "Hello"
./client <pid> "123456789"
./client <pid> "Special chars: !@#$%"
```

### Unicode Test (Bonus)
```bash
./client_bonus <pid> "Türkçe: çğıöşü"
./client_bonus <pid> "Emoji: 🚀🎯"
```

### Performans Testi
```bash
# 100 karakter mesaj < 1 saniye
./client <pid> "Lorem ipsum dolor sit amet consectetur adipiscing elit sed do eiusmod tempor incididunt labore"
```

## Error Handling

- Invalid PID kontrolü
- Argument validation
- Signal sending error handling
- Process existence verification

## Norm Compliance Details

### Function Limits
- `server.c`: 4 fonksiyon (≤25 satır)
- `client.c`: 5 fonksiyon (≤25 satır)
- `utils.c`: 4 fonksiyon (≤25 satır)

### Coding Standards
- No variable initialization in declaration
- Proper bracket placement
- No more than 80 characters per line
- Consistent naming convention

## Known Limitations

- Linux sistemlerde signal queuing sorunu (bonus ile çözülür)
- Çok hızlı sinyal gönderiminde kayıp olabilir
- Network üzerinden çalışmaz (sadece local processes)

Bu proje 42 okulu kurallarına tam uyumlu olarak geliştirilmiştir ve hem zorunlu hem de bonus kısımlarını içermektedir.
