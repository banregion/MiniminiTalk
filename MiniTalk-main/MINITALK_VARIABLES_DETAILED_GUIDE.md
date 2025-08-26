# 🔧 MINITALK PROJESİ - DEĞIŞKENLER VE KULLANIM AMAÇLARI
## 📚 DETAYLI AÇIKLAMA REHBERİ

Bu dokümanda Minitalk projesinde kullanılan tüm değişkenler, veri tipleri, komutlar ve bunların kullanım amaçları detaylı bir şekilde açıklanmaktadır.

---

## 📊 1. STRUCT YAPILARI

### 🏗️ 1.1 `t_server` STRUCT'I (Server Veri Yapısı)

```c
typedef struct s_server
{
    unsigned char   character;    // Oluşturulmakta olan karakter
    int            bit_count;     // Toplanan bit sayısı
    pid_t          client_pid;    // Client process ID'si
} t_server;
```

#### 🔍 DETAYLI AÇIKLAMALAR:

**• `character` (unsigned char):**
- **AMAÇ:** Gelen sinyallerden oluşturulan karakteri bit bit biriktirmek
- **BOYUT:** 8 bit (0-255 arası değer)
- **ÇALIŞMA PRENSİBİ:** Her sinyal geldiğinde bitleri sola kaydırır, yeni bit ekler
- **ÖRNEK:** 'A' karakteri için `01000001` binary değeri oluşturulur
- **NEDEN unsigned char?** Negatif değer riski olmadan 0-255 tam aralığı

**• `bit_count` (int):**
- **AMAÇ:** Mevcut karakter için kaç bit toplandığını sayar
- **ARALIK:** 0-7 arası (8'e ulaşınca karakter tamamlanır)
- **SIFIRLAMA:** Her karakter tamamlandığında 0'a döner
- **KRİTİK ROL:** 8 bit = 1 byte = 1 karakter kontrolü yapar

**• `client_pid` (pid_t):**
- **AMAÇ:** Bonus kısmında acknowledgment sinyali göndermek için
- **KULLANIM:** siginfo_t ile gelen client'ın PID'sini saklar
- **MANDATORY'DE:** Kullanılmaz (acknowledgment yok)
- **BONUS'TA:** Her bit alındığında client'a onay sinyali gönderir

### 🏗️ 1.2 `t_client` STRUCT'I (Client Veri Yapısı)

```c
typedef struct s_client
{
    int     received_signal;    // Acknowledgment flag'i
    pid_t   server_pid;        // Hedef server PID'si
} t_client;
```

#### 🔍 DETAYLI AÇIKLAMALAR:

**• `received_signal` (int):**
- **AMAÇ:** Server'dan acknowledgment sinyali gelip gelmediğini takip eder
- **DEĞERLER:** 0 (bekliyor) / 1 (sinyal geldi)
- **BONUS ÖZELLİĞİ:** Güvenli bit gönderimi için senkronizasyon
- **MANDATORY'DE:** Kullanılmaz

**• `server_pid` (pid_t):**
- **AMAÇ:** Mesajların gönderileceği server'ın process ID'sini saklar
- **ELDE EDİLİŞİ:** Komut satırı argümanından `ft_atoi()` ile dönüştürülür
- **KULLANIM:** `kill()` fonksiyonunda hedef PID olarak kullanılır

---

## 🌍 2. GLOBAL DEĞİŞKENLER

### 🔧 2.1 `g_server` (Global Server Değişkeni)

```c
t_server g_server;
```

**AMAÇ VE GEREKÇE:**
- ✅ Signal handler fonksiyonları sadece `(int signal)` parametresi alabilir
- ✅ Ek veri saklamak için global değişken zorunluluğu
- ✅ State bilgisini signal'lar arası korumak
- ✅ 42 Norm: Program başına 1 global değişkene izin verir

**KULLANIM ALANLARI:**
- `signal_handler()` içinde bit biriktirme
- Character oluşturma ve yazdırma
- Bonus'ta client PID tracking

### 🔧 2.2 `g_client` (Global Client Değişkeni)

```c
t_client g_client;
```

**AMAÇ VE GEREKÇE:**
- ✅ Acknowledgment sisteminde senkronizasyon
- ✅ Signal handler ile main fonksiyon arası iletişim
- ✅ Server PID'sini tüm fonksiyonlarda erişilebilir tutmak

---

## ⚙️ 3. BİT MANİPÜLASYON KOMUTLARI

### 🔀 3.1 LEFT SHIFT OPERATÖRÜ (`<<`)

```c
g_server.character = g_server.character << 1;
```

**AMAÇ:** Mevcut bitleri 1 pozisyon sola kaydırmak  
**SONUÇ:** En sağa yeni bir 0 bit eklenir

**ÖRNEK:**
```
Önceki durum: 0101 0011
<< 1 sonrası: 1010 0110
              └─ Yeni 0 bit
```

**PRATİK KULLANIM:** Her yeni bit için yer açar

### 🔀 3.2 BITWISE OR OPERATÖRÜ (`|`)

```c
g_server.character = (g_server.character << 1) | 1;
```

**AMAÇ:** En sağdaki bite 1 değeri eklemek  
**KOMBİNASYON:** Önce sola kaydır, sonra 1 bit ekle

**ÖRNEK:**
```
Önceki: 1010 0110
| 1   : 0000 0001
Sonuç : 1010 0111
         └─ Eklenen 1 bit
```

### 🔀 3.3 RIGHT SHIFT VE MASKELEME

```c
(c >> bit_index) & 1
```

**AMAÇ:** Karakterin belirli bitini çıkarmak

**ADIM ADIM ÖRNEK ('A' = 65 = 01000001):**

| Bit Index | İşlem | Sonuç |
|-----------|-------|-------|
| 6 | `01000001 >> 6 = 00000001` → `& 1 = 1` | 6. bit = 1 |
| 5 | `01000001 >> 5 = 00000010` → `& 1 = 0` | 5. bit = 0 |

---

## 📡 4. SİNYAL SİSTEMİ

### 🚦 4.1 SINYAL TİPLERİ

| Sinyal | Minitalk Anlamı | Sistem Değeri | Kullanım |
|--------|----------------|---------------|----------|
| **SIGUSR1** | Bit değeri 0 | 10 (Linux) | `kill(pid, SIGUSR1)` |
| **SIGUSR2** | Bit değeri 1 | 12 (Linux) | `kill(pid, SIGUSR2)` |

### 🔧 4.2 SİNYAL KOMUTLARI

#### 📻 `signal()` - Basit Sinyal Yakalama

```c
signal(SIGUSR1, signal_handler);
```

- ✅ **KULLANIM:** Gelen sinyali belirtilen fonksiyona yönlendir
- ✅ **MANDATORY'DE:** Yeterli
- ❌ **SINIRLAMA:** Client PID bilgisi alamaz

#### 📻 `sigaction()` - Gelişmiş Sinyal Yakalama

```c
sigaction(SIGUSR1, &sa, NULL);
```

- ✅ **AVANTAJ:** `siginfo_t` ile ek bilgi alabilir
- ✅ **BONUS'TA:** Client PID'sine erişim sağlar
- ✅ **DAHA GÜVENLİ:** Signal handling davranışı kontrol edilebilir

#### 📻 `kill()` - Sinyal Gönderme

```c
kill(target_pid, signal_type);
```

- ✅ **AMAÇ:** Belirtilen process'e sinyal gönder
- ✅ **DÖNÜŞ:** 0 (başarılı) / -1 (hata)
- ⚠️ **KRİTİK:** Yanlış PID sistem hatası yaratabilir

### 🔧 4.3 SİNYAL HANDLER YAPISI

#### 📝 Mandatory Versiyon:
```c
void signal_handler(int signal)
```
- **PARAMETRE:** Sadece sinyal tipi
- **SINIRLAMA:** Gönderen hakkında bilgi yok

#### 📝 Bonus Versiyon:
```c
void signal_handler(int signal, siginfo_t *info, void *context)
```
- **signal:** Sinyal tipi
- **info:** Gönderen process bilgileri
- **info->si_pid:** Gönderen process ID'si
- **context:** Kullanılmıyor (void)

---

## ⚡ 5. PROCESS YÖNETİMİ

### 🆔 5.1 PID (Process ID) SİSTEMİ

#### `pid_t` Veri Tipi:
- **AMAÇ:** Process ID saklamak için özel tip
- **BOYUT:** Sistem bağımlı (genelde int)
- **ARALIK:** Pozitif tam sayılar
- **UNIQUE:** Her çalışan process farklı PID'ye sahip

#### `getpid()` Fonksiyonu:
```c
pid_t my_pid = getpid();
```
- **AMAÇ:** Mevcut process'in PID'sini öğrenmek
- **SERVER'DA:** Ekrana yazdırılır, client'lar bu PID'yi kullanır

### 🎮 5.2 PROCESS KONTROLÜ

#### `pause()` Fonksiyonu:
```c
while(1) pause(); // sonsuz bekleme
```
- ✅ **AMAÇ:** Process'i signal gelene kadar durdur
- ✅ **SERVER'DA:** Sürekli sinyal beklemek için
- ✅ **ENERJİ ETKİN:** CPU kullanımı minimum

#### `exit()` Fonksiyonu:
```c
exit(0); // başarılı çıkış
```
- ✅ **AMAÇ:** Process'i sonlandır
- ✅ **CLIENT'TA:** Mesaj gönderimi tamamlandığında

---

## ⏰ 6. ZAMANLAMA SİSTEMİ

### ⏱️ 6.1 `usleep()` Fonksiyonu

```c
usleep(50); // 50 mikrosaniye bekle
```

**MINITALK'TA KULLANIM ALANLARI:**
- Signal gönderimi arası gecikme
- System overload'ını önleme
- Signal kaybını engelleme

**TIMING AYARLARI:**

| Süre | Kullanım | Açıklama |
|------|----------|----------|
| 50 µs | Bonus acknowledgment | Hızlı |
| 100 µs | Mandatory | Güvenli |
| 1000+ µs | Yavaş sistemler | Garantili |

---

## 📝 7. STRING İŞLEMLERİ

### 🔤 7.1 CHARACTER ENCODING SİSTEMİ

#### `unsigned char` Kullanımı:
- ✅ **AMAÇ:** 0-255 tam aralığında değer saklama
- ✅ **ASCII UYUMLULUĞU:** Standart karakterler (0-127)
- ✅ **EXTENDED ASCII:** Özel karakterler (128-255)
- ✅ **BINARY GÜVENLİK:** Negatif değer riski yok

#### String Sonlandırma:
- **NULL CHARACTER:** `'\0'` (ASCII değeri 0)
- **DETECTION:** `if (character == 0)` kontrolü
- **MINITALK:** String sonu için özel sinyal dizisi
- **BONUS:** Server mesaj tamamlandığını bildirir

### 🔄 7.2 CHARACTER-TO-BIT DÖNÜŞÜMÜ

#### `send_char()` Fonksiyonu Algoritması:
1. `bit_index = 7` (en anlamlı bitten başla)
2. Her bit için: `(c >> bit_index) & 1`
3. Bit değerine göre sinyal gönder
4. `bit_index--` (sonraki bite geç)
5. `bit_index >= 0` olana kadar tekrarla

#### ÖRNEK 'H' (ASCII 72 = 01001000):

| Bit | Değer | Sinyal |
|-----|-------|--------|
| 7 | 0 | SIGUSR1 |
| 6 | 1 | SIGUSR2 |
| 5 | 0 | SIGUSR1 |
| 4 | 0 | SIGUSR1 |
| 3 | 1 | SIGUSR2 |
| 2 | 0 | SIGUSR1 |
| 1 | 0 | SIGUSR1 |
| 0 | 0 | SIGUSR1 |

---

## 🛡️ 8. HATA YÖNETİMİ

### ✅ 8.1 ARGÜMAN DOĞRULAMA

#### `validate_args()` Fonksiyonu:
```c
int validate_args(int argc, char **argv)
```

**KONTROLLER:**
- ✅ **KONTROL 1:** `argc != 3` (parametre sayısı)
- ✅ **KONTROL 2:** `ft_atoi(argv[1]) <= 0` (geçersiz PID)
- ✅ **DÖNÜŞ:** 1 (geçerli) / 0 (geçersiz)
- ✅ **HATA MESAJI:** Kullanım talimatları gösterir

#### PID Doğrulama Mantığı:
- Pozitif sayı kontrolü
- 0 değeri geçersiz (system process)
- Negatif değer string parse hatası

### 🔒 8.2 SİNYAL GÜVENLİĞİ

#### Acknowledgment Sistemi (Bonus):
```c
while (!received_signal) usleep(50);
```

- ✅ **AMAÇ:** Her bitin güvenli iletimini garanti etmek
- ✅ **MEKANİZMA:** Client sinyal gönderir → bekler → server onay gönderir
- ⚠️ **TIMEOUT:** Sonsuz bekleme riski
- ✅ **ÇÖZÜM:** Kısa aralıklarla kontrol

#### Signal Handler Güvenliği:
- ✅ **ASYNC-SAFE:** Sadece güvenli fonksiyonlar kullanılır
- ✅ **GLOBAL DATA:** Minimal veri değişimi
- ✅ **REENTRANCY:** Handler'ın kendini çağırma riski

---

## 🔧 9. UTILITY FONKSİYONLARI

### 📤 9.1 OUTPUT FONKSİYONLARI

#### `ft_putchar(char c)`:
```c
void ft_putchar(char c) {
    write(1, &c, 1);
}
```
- **TEMEL:** `write(1, &c, 1)` wrapper'ı
- **AMAÇ:** Tek karakter çıktısı
- **STDOUT:** File descriptor 1 kullanır

#### `ft_putstr(char *str)`:
```c
void ft_putstr(char *str) {
    if (!str) return;
    while (*str) {
        ft_putchar(*str);
        str++;
    }
}
```
- **GÜVENLIK:** NULL pointer kontrolü
- **İTERASYON:** Her karakter için ft_putchar çağırır
- **KULLANIM:** Mesaj ve hata bildirimleri

#### `ft_putnbr(int n)`:
- **RECURSIVE:** Büyük sayılar için özyinelemeli
- **OVERFLOW:** INT_MIN özel durumu (-2147483648)
- **SIGN:** Negatif sayılar için '-' prefix

### 🔄 9.2 CONVERSION FONKSİYONLARI

#### `ft_atoi(const char *str)`:
```c
int ft_atoi(const char *str);
```

**ÖZELLİKLER:**
- ✅ **WHITESPACE:** Boşluk karakterlerini atlar
- ✅ **SIGN:** '+' ve '-' işaretlerini işler
- ⚠️ **OVERFLOW:** Kontrol edilmez (basit implementasyon)
- ✅ **KULLANIM:** PID string'ini integer'a çevirir

**Desteklenen Whitespace Karakterleri:**
- `' '` (space, ASCII 32)
- `'\t'` (tab, ASCII 9)
- `'\n'` (newline, ASCII 10)
- `'\v'` (vertical tab, ASCII 11)
- `'\f'` (form feed, ASCII 12)
- `'\r'` (carriage return, ASCII 13)

---

## ⚡ 10. PERFORMANS VE OPTİMİZASYON

### 💾 10.1 BELLEK YÖNETİMİ

#### Stack vs Heap:
| Tür | Kullanım | Avantaj |
|-----|----------|---------|
| **STACK** | Tüm değişkenler | Hızlı |
| **HEAP** | Kullanılmaz | Memory leak riski yok |
| **GLOBAL** | Minimal kullanım | Sadece gerekli olanlar |

#### Memory Footprint:
- struct boyutları küçük (< 16 byte)
- String bufferları yok (stream processing)
- System call minimizasyonu

### 🚀 10.2 SİNYAL PERFORMANSI

#### Timing Optimizasyonu:

| Durum | Sonuç |
|-------|-------|
| Çok hızlı | Signal loss riski |
| Çok yavaş | Kullanıcı deneyimi kötü |
| **Optimum** | **50-100 mikrosaniye arası** |

#### Throughput Hesaplaması:
```
1 karakter = 8 bit = 8 sinyal
100 mikrosaniye/bit × 8 bit = 800 mikrosaniye/karakter
1 saniye / 0.0008 saniye = 1250 karakter/saniye
```

#### 42 Performans Kriteri:
- **Hedef:** 100 karakter < 1 saniye
- **Teorik:** 800 mikrosaniye × 100 = 80 milisaniye ✅

---

## 🐛 11. DEBUGGING VE TEST

### 🔍 11.1 DEBUGGING TEKNİKLERİ

#### Signal Tracing:
```bash
strace -e signal ./client PID "test"
```
- Signal gönderim/alım logları
- System call analizi

#### Process Monitoring:
```bash
ps aux | grep server
```
- Process durumu kontrolü
- PID doğrulama

### 🧪 11.2 TEST SENARYOLARI

#### Temel Testler:
```bash
./client PID 'A'              # Tek karakter
./client PID 'Hello'          # String
./client PID '!@#$'           # Özel karakterler
./client PID 'çğıöşü'         # Unicode
```

#### Stress Test:
- Uzun string (>100 karakter)
- Hızlı ardışık mesajlar
- Çoklu client aynı anda

#### Edge Cases:
```bash
./client PID ''               # Boş string
./client PID '   '            # Sadece whitespace
```

---

## 🏆 SONUÇ

Bu dokümanda Minitalk projesinin tüm teknik detayları açıklanmıştır. Proje:

1. ✅ **UNIX sinyalleri** ile inter-process communication öğretir
2. ✅ **Bit manipülasyonu** ve binary işlemler kavramlarını geliştirir  
3. ✅ **System programming** ve low-level C programlama deneyimi sağlar
4. ✅ **Signal handling** ve asynchronous programming konularını kapsar
5. ✅ **42 School norm** kuralları çerçevesinde temiz kod yazımını pekiştirir

Proje başarıyla tamamlandığında, sistem programlama ve süreçler arası iletişim konularında sağlam bir temel elde edilmiş olur.

---

**📅 Son Güncelleme:** 23 Ağustos 2025  
**🔧 Proje Durumu:** Test edildi, çalışır durumda  
**💻 Platform:** Linux/WSL uyumlu  
**📋 42 Norm:** Uyumlu ✅
