# DepoTakip — Envanter ve Stok Takip Sistemi

Karadeniz Teknik Üniversitesi — Bilgisayar Bilimleri Bölümü  
**Yazılım Geliştirme I (BILB2001)** · 2026–2027 Güz Yarıyılı · Dönem Projesi (Proje 2)

## Proje Tanımı

**DepoTakip**, bir marketin ürünlerini, fiyatlarını ve stoklarını yöneten; son kullanma tarihini (SKT) ve kritik stok eşiklerini izleyen, her stok hareketini kaydedip geri alabilen ve tedarikçi siparişlerini FIFO (ilk giren ilk çıkar) sırasıyla işleyen bir **C++20 konsol uygulamasıdır**.

Tüm sınıflar, şablon kaplar ve algoritmalar `depo` ad uzayı içinde geliştirilmiştir; ham `new`/`delete` yerine RAII ve `std::unique_ptr` kullanılmıştır.

## Ekip Üyeleri

| Ad Soyad | Öğrenci No | GitHub | Sorumluluk Alanı |
|---|---|---|---|
| Sefa Çiçek | `444020` | [@Sefa46](https://github.com/Sefa46) | Çekirdek değer tipleri (`Para`, `Tarih`), ürün hiyerarşisi, `Depo`, dosya akışları (E6), testler |
| Mehmet Ali Keçe | `458401` | [@mehmetali-devv](https://github.com/mehmetali-devv) | Şablon kaplar (`Yigin`, `Kuyruk`, `HashTablosu`, `Obek`, `IkiliAramaAgaci`), generic algoritmalar (E5), menü, rapor & demo |

## Klasör Yapısı

```text
DepoTakip/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── Algoritmalar.hpp      # E5: filtrele, topla, sirala
│   ├── Depo.hpp              # Ana iş mantığı ve envanter yönetimi
│   ├── ElektronikUrun.hpp    # Z3: Garanti süreli elektronik ürünler
│   ├── GidaUrunu.hpp         # Z3: SKT kontrollü gıda ürünleri
│   ├── Hatalar.hpp           # E4: DepoHatasi, UrunBulunamadi, YetersizStok, GecersizVeri
│   ├── HashTablosu.hpp       # E1: Barkoda göre O(1) arama için şablon hash tablosu
│   ├── IkiliAramaAgaci.hpp   # E3: Alfabetik katalog için şablon BST
│   ├── Kayitlar.hpp          # StokHareketi ve Siparis kayıt yapıları
│   ├── Kuyruk.hpp            # Z6: O(1) FIFO şablon kuyruk + const_iterator
│   ├── Obek.hpp              # E2: Acil sipariş önceliği için şablon max-heap
│   ├── Para.hpp              # Z1: Kuruş tabanlı değer tipi ve operatörler
│   ├── Tarih.hpp             # Z2: Yıl/ay/gün sırası ile <=> ve akış operatörleri
│   ├── TemizlikUrunu.hpp     # Z3: Temizlik ürünleri
│   ├── Urun.hpp              # Z3: Soyut taban sınıf
│   └── Yigin.hpp             # Z5: Şablon yığın + const_iterator
├── src/
│   ├── Depo.cpp
│   ├── ElektronikUrun.cpp
│   ├── GidaUrunu.cpp
│   ├── Para.cpp
│   ├── Tarih.cpp
│   ├── TemizlikUrunu.cpp
│   ├── Urun.cpp
│   └── main.cpp
├── tests/
│   └── testler.cpp           # ctest ile çalışan kapsamlı birim testleri
└── docs/
    ├── rapor.pdf             # 6 sayfalık tasarım ve doğrulama raporu
    └── sinif-diyagrami.png   # UML sınıf diyagramı
```

## Derleme, Çalıştırma ve Test Komutları

Gereksinimler: **C++20** destekli derleyici (`g++ 11+`, `clang++ 14+` veya `Visual Studio 2022`) ve **CMake 3.20+**.

### macOS / Linux

```bash
# Derleme (-Wall -Wextra -Wpedantic ile 0 uyarı)
cmake -S . -B build && cmake --build build

# Uygulamayı çalıştırma
./build/uygulama

# Birim testlerini çalıştırma (ctest)
ctest --test-dir build --output-on-failure

# AddressSanitizer ve UndefinedBehaviorSanitizer ile doğrulama
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

### Windows (PowerShell / Visual Studio 2022 veya MinGW)

```powershell
# Türkçe karakterlerin konsolda doğru görünmesi için
chcp 65001

# Derleme (/W4 ile 0 uyarı)
cmake -S . -B build
cmake --build build --config Debug

# Uygulamayı çalıştırma
.\build\Debug\uygulama.exe

# Birim testlerini çalıştırma
ctest --test-dir build -C Debug --output-on-failure
```

## Örnek Veri

Menüden `9) Örnek veri yükle` seçildiğinde (veya `Depo::ornekVeriEkle()` çağrıldığında) başlangıç tarihi `2026-11-23` olarak aşağıdaki üç ürün belleğe eklenir:

| Kategori | Barkod | Ürün Adı | Birim Fiyat | Stok | Kritik Eşik | Ek Özellik |
|---|---|---|---|---|---|---|
| Gıda (%10 KDV) | `8690001` | Süt 1 L | `32,50 TL` | 12 | 5 | SKT: `2026-11-26` (3 gün) |
| Elektronik (%20 KDV) | `8690042` | AA Pil (4'lü) | `89,90 TL` | 3 | 5 | Garanti: `24 ay` (kritik stok) |
| Temizlik (%20 KDV) | `8690077` | Bulaşık Det. | `74,00 TL` | 20 | 5 | — |

Bu örnek veriyle toplam envanter değeri tam olarak **`2139,70 TL`** hesaplanır.

## Tamamlanan Ek Puan Maddeleri (E1–E6)

- **E1 — Hash Tablosu (+3):** `HashTablosu<Anahtar, Deger>` şablonu ile barkoda göre ortalama `O(1)` arama (`Depo` sahipliğini korur, tablo gözlemci `Urun*` tutar; silme işleminde eşzamanlı temizlenir).
- **E2 — Öbek / Heap (+3):** `Obek<T, Karsilastir>` şablonu ile stoğu kritik eşiğin en çok altına düşen ürünü ilk sıraya alan acil sipariş öncelik listesi.
- **E3 — İkili Arama Ağacı (+3):** `IkiliAramaAgaci<T, Karsilastir>` şablonu ve iç-sıra (in-order) gezinme ile ada göre alfabetik ürün kataloğu.
- **E4 — İstisnalar ve Güçlü Garanti (+3):** `DepoHatasi` tabanından türeyen `UrunBulunamadi`, `YetersizStok` ve `GecersizVeri` istisnaları; hata durumunda stok, hareket geçmişi ve depo durumu hiç değişmez.
- **E5 — Generic Algoritmalar (+3):** Kendi yazdığımız `filtrele`, `topla` (başlangıç `Para(0)`) ve kararlı birleştirme sıralaması `sirala` şablonları ile raporlar.
- **E6 — Dosya Akışları (+3):** Tür etiketli metin biçimiyle (`GIDA;...`, `ELEKTRONIK;...`, `TEMIZLIK;...`, `SIPARIS;...`) ürünleri ve bekleyen siparişleri dosyaya kaydetme ve güçlü garantiyle geri yükleme.

## Demo Videosu

- Demo videosu bağlantısı (3–5 dk): *`<Demo video linkini buraya ekleyin>`*
