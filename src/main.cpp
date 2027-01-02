#include "Depo.hpp"
#include "ElektronikUrun.hpp"
#include "GidaUrunu.hpp"
#include "Hatalar.hpp"
#include "TemizlikUrunu.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

void satiriTemizle() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int tamSayiOku(const std::string& istem) {
    int deger = 0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        satiriTemizle();
        std::cout << "Lütfen geçerli bir sayı girin: ";
    }
    satiriTemizle();
    return deger;
}

long long uzunSayiOku(const std::string& istem) {
    long long deger = 0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        satiriTemizle();
        std::cout << "Lütfen geçerli bir tamsayı girin: ";
    }
    satiriTemizle();
    return deger;
}

std::string satirOku(const std::string& istem) {
    std::string satir;
    std::cout << istem;
    std::getline(std::cin, satir);
    return satir;
}

depo::Tarih tarihOku(const std::string& istem) {
    depo::Tarih t;
    std::cout << istem;
    while (!(std::cin >> t)) {
        if (std::cin.eof()) {
            return depo::Tarih{2026, 11, 23};
        }
        std::cin.clear();
        satiriTemizle();
        std::cout << "Geçersiz tarih. Biçim: YYYY AA GG (ör. 2026 11 26): ";
    }
    satiriTemizle();
    return t;
}

void menuYazdir(const depo::Tarih& bugun) {
    std::cout << "\n====== DepoTakip ====== (bugün: " << bugun << ")\n"
              << "1) Ürün ekle        2) Listele          3) Stok giriş      4) Stok çıkış\n"
              << "5) Son hareketi geri al  6) Sipariş ver 7) Sipariş teslim al\n"
              << "8) Raporlar         9) Örnek veri yükle 10) Dosyaya kaydet 11) Dosyadan yükle\n"
              << "12) Tarihi değiştir 13) Barkod ile ara  0) Çıkış\n";
}

void urunEkleAkisi(depo::Depo& depo) {
    std::cout << "Ürün türü: 1) Gıda  2) Elektronik  3) Temizlik\n";
    int tur = tamSayiOku("Tür seçimi: ");
    if (tur < 1 || tur > 3) {
        std::cout << "Geçersiz tür seçimi.\n";
        return;
    }

    std::string barkod = satirOku("Barkod: ");
    std::string ad = satirOku("Ürün adı: ");
    long long kurus = uzunSayiOku("Birim fiyat (kuruş, ör. 3250 = 32,50 TL): ");
    int stok = tamSayiOku("Başlangıç stoğu: ");
    int esik = tamSayiOku("Kritik stok eşiği: ");

    if (tur == 1) {
        depo::Tarih skt = tarihOku("Son kullanma tarihi (YYYY AA GG): ");
        depo.urunEkle(std::make_unique<depo::GidaUrunu>(
            barkod, ad, depo::Para(kurus), stok, skt, esik));
    } else if (tur == 2) {
        int garanti = tamSayiOku("Garanti süresi (ay): ");
        depo.urunEkle(std::make_unique<depo::ElektronikUrun>(
            barkod, ad, depo::Para(kurus), stok, garanti, esik));
    } else {
        depo.urunEkle(std::make_unique<depo::TemizlikUrunu>(
            barkod, ad, depo::Para(kurus), stok, esik));
    }
    std::cout << "Ürün başarıyla eklendi.\n";
}

void urunleriListele(const depo::Depo& depo) {
    if (depo.urunSayisi() == 0) {
        std::cout << "Depoda henüz ürün yok.\n";
        return;
    }
    for (const auto& u : depo.urunler()) {
        std::cout << *u << '\n';
    }
}

void urunAraAkisi(const depo::Depo& depo) {
    std::string barkod = satirOku("Aranacak barkod: ");
    const depo::Urun* urun = depo.bul(barkod);
    if (!urun) {
        std::cout << "Barkod bulunamadı: " << barkod << '\n';
        return;
    }

    std::cout << *urun << '\n'
              << "  KDV oranı       : %" << urun->kdvYuzde() << '\n'
              << "  KDV dahil fiyat : " << urun->kdvDahilFiyat() << '\n'
              << "  Satış durumu    : "
              << (urun->satilabilirMi(depo.bugun()) ? "Satılabilir" : "Satılamaz")
              << '\n';
}

void raporlariGoster(const depo::Depo& depo) {
    std::cout << "\n--- Depo Raporları ---\n";

    // Kritik stok (E5 filtrele)
    auto kritikler = depo.kritikStokRaporu();
    std::cout << "Kritik stok (eşik altı): ";
    if (kritikler.empty()) {
        std::cout << "Yok\n";
    } else {
        std::cout << '\n';
        for (const auto* u : kritikler) {
            std::cout << "  - " << u->ad() << " (" << u->barkod() << ") "
                      << u->stok() << " < " << u->kritikEsik() << '\n';
        }
    }

    // SKT'ye 7 gün kalanlar (E5 filtrele)
    auto yaklasanlar = depo.sktYaklasanlar(7);
    std::cout << "SKT'ye 7 gün kalanlar  : ";
    if (yaklasanlar.empty()) {
        std::cout << "Yok\n";
    } else {
        std::cout << '\n';
        for (const auto* g : yaklasanlar) {
            int gun = depo.bugun().gunFarki(g->skt());
            std::cout << "  - " << g->ad() << " (" << gun << " gün, SKT "
                      << g->skt() << ")\n";
        }
    }

    // Toplam envanter değeri (E5 topla)
    std::cout << "Toplam envanter değeri : " << depo.toplamEnvanterDegeri() << '\n';

    // Acil sipariş önceliği (E2 Öbek)
    auto aciller = depo.acilSiparisOnceligi();
    if (!aciller.empty()) {
        std::cout << "\nAcil sipariş önceliği (Öbek - en büyük açık önce):\n";
        for (const auto* u : aciller) {
            std::cout << "  - " << u->ad() << " | stok: " << u->stok()
                      << ", eşik: " << u->kritikEsik()
                      << " (açık: " << u->kritikAcik() << ")\n";
        }
    }

    // Alfabetik katalog (E3 BST)
    auto katalog = depo.alfabetikKatalog();
    if (!katalog.empty()) {
        std::cout << "\nAlfabetik katalog (İkili Arama Ağacı):\n";
        for (const auto* u : katalog) {
            std::cout << "  - " << u->ad() << " [" << u->kategori()
                      << ", KDV %" << u->kdvYuzde() << "] "
                      << u->birimFiyat() << '\n';
        }
    }

    // Değere göre sıralı liste (E5 sirala)
    auto degereGore = depo.degereGoreSiraliUrunler();
    if (!degereGore.empty()) {
        std::cout << "\nToplam envanter değerine göre sıralı ürünler:\n";
        for (const auto* u : degereGore) {
            std::cout << "  - " << u->ad() << " : " << u->toplamDeger() << '\n';
        }
    }

    // Hareket geçmişi (Z5 Yigin const_iterator)
    std::cout << "\nStok hareket geçmişi (en yeniden en eskiye):\n";
    if (depo.gecmis().bosMu()) {
        std::cout << "  (Hareket yok)\n";
    } else {
        for (const auto& h : depo.gecmis()) {
            std::cout << "  " << h << '\n';
        }
    }

    // Bekleyen siparişler (Z6 Kuyruk const_iterator)
    std::cout << "\nBekleyen tedarikçi siparişleri (FIFO):\n";
    if (depo.bekleyenSiparisler().bosMu()) {
        std::cout << "  (Bekleyen sipariş yok)\n";
    } else {
        for (const auto& s : depo.bekleyenSiparisler()) {
            std::cout << "  " << s << '\n';
        }
    }
}

} // namespace

int main() {
    depo::Depo depo(depo::Tarih{2026, 11, 23});

    while (true) {
        menuYazdir(depo.bugun());
        int secim = tamSayiOku("Seçiminiz: ");
        if (std::cin.eof() && secim == 0) {
            break;
        }

        if (secim == 0) {
            std::cout << "Çıkış yapılıyor.\n";
            break;
        }

        try {
            switch (secim) {
                case 1:
                    urunEkleAkisi(depo);
                    break;
                case 2:
                    urunleriListele(depo);
                    break;
                case 3: {
                    std::string barkod = satirOku("Barkod: ");
                    int miktar = tamSayiOku("Miktar: ");
                    depo.stokGirisi(barkod, miktar);
                    std::cout << "Stok girişi kaydedildi.\n";
                    break;
                }
                case 4: {
                    std::string barkod = satirOku("Barkod: ");
                    int miktar = tamSayiOku("Miktar: ");
                    depo.stokCikisi(barkod, miktar);
                    std::cout << "Stok çıkışı kaydedildi.\n";
                    break;
                }
                case 5: {
                    depo::StokHareketi geri = depo.geriAl();
                    std::cout << "Geri alındı: " << geri << '\n';
                    break;
                }
                case 6: {
                    std::string barkod = satirOku("Barkod: ");
                    int miktar = tamSayiOku("Sipariş miktarı: ");
                    std::string tedarikci = satirOku("Tedarikçi adı: ");
                    depo.siparisVer(barkod, miktar,
                                    tedarikci.empty() ? "Genel Tedarikçi" : tedarikci);
                    std::cout << "Sipariş kuyruğa eklendi.\n";
                    break;
                }
                case 7: {
                    depo::Siparis teslim = depo.siparisTeslimAl();
                    std::cout << "Sipariş teslim alındı: " << teslim << '\n';
                    break;
                }
                case 8:
                    raporlariGoster(depo);
                    break;
                case 9:
                    depo.ornekVeriEkle();
                    std::cout << "Örnek ürünler yüklendi.\n";
                    break;
                case 10: {
                    std::string yol = satirOku("Kaydedilecek dosya yolu (ör. depo.txt): ");
                    depo.dosyayaKaydet(yol);
                    std::cout << "Depo verileri dosyaya kaydedildi: " << yol << '\n';
                    break;
                }
                case 11: {
                    std::string yol = satirOku("Yüklenecek dosya yolu (ör. depo.txt): ");
                    depo.dosyadanYukle(yol);
                    std::cout << "Depo verileri dosyadan yüklendi: " << yol << '\n';
                    break;
                }
                case 12: {
                    depo::Tarih yeni = tarihOku("Yeni tarih (YYYY AA GG): ");
                    depo.tarihAyarla(yeni);
                    std::cout << "Tarih güncellendi: " << depo.bugun() << '\n';
                    break;
                }
                case 13:
                    urunAraAkisi(depo);
                    break;
                default:
                    std::cout << "Geçersiz seçim. Lütfen 0-13 arası bir sayı girin.\n";
                    break;
            }
        } catch (const depo::DepoHatasi& hata) {
            std::cout << hata.what() << '\n';
        }
    }

    return 0;
}
