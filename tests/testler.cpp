#include "Algoritmalar.hpp"
#include "Depo.hpp"
#include "ElektronikUrun.hpp"
#include "GidaUrunu.hpp"
#include "Hatalar.hpp"
#include "HashTablosu.hpp"
#include "IkiliAramaAgaci.hpp"
#include "Kuyruk.hpp"
#include "Obek.hpp"
#include "Para.hpp"
#include "Tarih.hpp"
#include "TemizlikUrunu.hpp"
#include "Yigin.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

std::string metneCevir(const depo::Para& p) {
    std::ostringstream oss;
    oss << p;
    return oss.str();
}

void testPara() {
    using depo::Para;

    assert(metneCevir(Para(0)) == "0,00 TL");
    assert(metneCevir(Para(1250) * 3) == "37,50 TL");
    assert(metneCevir(3 * Para(5)) == "0,15 TL");
    assert(metneCevir(Para(-1250)) == "-12,50 TL");
    assert(metneCevir(Para(-5)) == "-0,05 TL");

    Para a(100);
    Para b(250);
    assert(a < b);
    assert(a + b == Para(350));
    assert(b - a == Para(150));
    a += Para(150);
    assert(a == b);
    a -= Para(50);
    assert(a == Para(200));
    assert(-Para(75) == Para(-75));
}

void testTarih() {
    using depo::Tarih;

    Tarih t1{2026, 11, 23};
    Tarih t2{2026, 11, 26};
    assert(t2 > t1);
    assert(t1 < t2);
    assert((t1 == Tarih{2026, 11, 23}));
    assert(t1.gunFarki(t2) == 3);
    assert(t2.gunFarki(t1) == -3);

    // Artık yıl doğrulama
    assert((Tarih{2024, 2, 29}).gecerliMi());
    assert(!(Tarih{2026, 2, 29}).gecerliMi());
    assert(!(Tarih{2026, 13, 1}).gecerliMi());
    assert(!(Tarih{2026, 4, 31}).gecerliMi());

    // Akış operatörleri
    std::ostringstream oss;
    oss << t1;
    assert(oss.str() == "2026-11-23");

    std::istringstream iss("2026 11 26");
    Tarih okunan;
    assert(static_cast<bool>(iss >> okunan));
    assert(okunan == t2);

    std::istringstream hatali("2026 02 30");
    Tarih gecersiz;
    assert(!(hatali >> gecersiz));
}

void testUrunHiyerarsisi() {
    using namespace depo;

    static_assert(std::is_abstract_v<Urun>, "Urun soyut taban olmalıdır.");
    static_assert(!std::is_copy_constructible_v<Depo>, "Depo kopyalanamaz olmalıdır.");

    Tarih bugun{2026, 11, 23};

    GidaUrunu tazeSut("8690001", "Süt 1 L", Para(3250), 12, Tarih{2026, 11, 26}, 5);
    GidaUrunu bayatSut("8690002", "Bayat Süt", Para(3250), 12, Tarih{2026, 11, 22}, 5);
    ElektronikUrun pil("8690042", "AA Pil (4'lü)", Para(8990), 3, 24, 5);
    TemizlikUrunu deterjan("8690077", "Bulaşık Det.", Para(7400), 0, 5);

    const Urun& u1 = tazeSut;
    const Urun& u2 = bayatSut;
    const Urun& u3 = pil;
    const Urun& u4 = deterjan;

    assert(u1.kategori() == "Gıda");
    assert(u1.kdvYuzde() == 10);
    assert(u1.satilabilirMi(bugun));

    // SKT geçmiş süt, stoğu 12 olsa bile satılamaz (polimorfik çağrı)
    assert(!u2.satilabilirMi(bugun));

    assert(u3.kategori() == "Elektronik");
    assert(u3.kdvYuzde() == 20);
    assert(u3.satilabilirMi(bugun));
    assert(u3.kritikStoktaMi());
    assert(u3.kritikAcik() == 2);

    assert(u4.kategori() == "Temizlik");
    assert(u4.kdvYuzde() == 20);
    assert(!u4.satilabilirMi(bugun)); // Stok 0 -> satılamaz
}

void testYiginVeKuyruk() {
    using namespace depo;

    // Boş yığın sınır durumları
    Yigin<int> y;
    assert(y.bosMu());
    assert(y.boyut() == 0);
    bool hataAlindi = false;
    try {
        y.cikar();
    } catch (const GecersizVeri&) {
        hataAlindi = true;
    }
    assert(hataAlindi);

    // Tek eleman ve çoklu eleman + const_iterator (tepeden tabana)
    y.ekle(10);
    assert(y.tepe() == 10);
    y.ekle(20);
    y.ekle(30);
    assert(y.boyut() == 3);

    std::vector<int> yiginGezisi;
    for (int deger : y) {
        yiginGezisi.push_back(deger);
    }
    assert((yiginGezisi == std::vector<int>{30, 20, 10}));

    y.cikar();
    assert(y.tepe() == 20);

    // Kuyruk sınır durumları (boş -> 1 eleman -> boşalt -> tekrar ekle)
    Kuyruk<int> k;
    assert(k.bosMu());
    hataAlindi = false;
    try {
        (void)k.on();
    } catch (const GecersizVeri&) {
        hataAlindi = true;
    }
    assert(hataAlindi);

    k.ekle(1);
    assert(k.on() == 1);
    k.cikar();
    assert(k.bosMu()); // son_ nullptr olmalı

    k.ekle(100);
    k.ekle(200);
    k.ekle(300);
    std::vector<int> kuyrukGezisi;
    for (int deger : k) {
        kuyrukGezisi.push_back(deger);
    }
    assert((kuyrukGezisi == std::vector<int>{100, 200, 300}));
    assert(k.boyut() == 3); // const_iterator kuyruğu bozmamalı

    k.cikar();
    assert(k.on() == 200);
    assert(k.boyut() == 2);
}

void testHashObekAgacAlgoritmalar() {
    using namespace depo;

    // E1: HashTablosu (yeniden hashleme dahil)
    HashTablosu<std::string, int> tablo(4);
    for (int i = 0; i < 60; ++i) {
        tablo.ekle("KOD" + std::to_string(i), i * 10);
    }
    assert(tablo.boyut() == 60);
    assert(tablo.kovaSayisi() >= 64);
    assert(tablo.bul("KOD42") != nullptr && *tablo.bul("KOD42") == 420);
    assert(tablo.bul("YOK") == nullptr);
    assert(tablo.sil("KOD42"));
    assert(!tablo.varMi("KOD42"));
    assert(tablo.boyut() == 59);

    // E2: Obek (max-heap)
    Obek<int> obek;
    assert(obek.bosMu());
    for (int v : {4, 15, 2, 30, 9, 30, 1}) {
        obek.ekle(v);
    }
    std::vector<int> cikanlar;
    while (!obek.bosMu()) {
        cikanlar.push_back(obek.tepe());
        obek.cikar();
    }
    assert((cikanlar == std::vector<int>{30, 30, 15, 9, 4, 2, 1}));

    // E3: IkiliAramaAgaci
    IkiliAramaAgaci<std::string> agac;
    assert(agac.bosMu());
    agac.ekle("Zeytin");
    agac.ekle("Ayran");
    agac.ekle("Makarna");
    agac.ekle("Ayran"); // Yinelenen anahtar kaybolmamalı
    auto sirali = agac.siraliListe();
    assert((sirali == std::vector<std::string>{"Ayran", "Ayran", "Makarna", "Zeytin"}));

    // E5: Generic algoritmalar
    std::vector<int> bosVektor;
    assert(topla(bosVektor, 0, [](int a, int b) { return a + b; }) == 0);
    sirala(bosVektor, [](int a, int b) { return a < b; });
    assert(bosVektor.empty());

    std::vector<int> sayilar{5, 1, 4, 2, 3};
    auto ciftler = filtrele(sayilar, [](int x) { return x % 2 == 0; });
    assert((ciftler == std::vector<int>{4, 2}));
    assert(topla(sayilar, 0, [](int a, int b) { return a + b; }) == 15);
    sirala(sayilar, [](int a, int b) { return a < b; });
    assert((sayilar == std::vector<int>{1, 2, 3, 4, 5}));
}

void testSablonKapEkSinirDurumlari() {
    using namespace depo;

    // HashTablosu: mevcut anahtarı güncelleme, olmayan anahtarı silme ve temizle()
    HashTablosu<std::string, int> tablo(4);
    tablo.ekle("8690001", 10);
    tablo.ekle("8690001", 25); // Üzerine yazmalı, boyut artmamalı
    assert(tablo.boyut() == 1);
    assert(tablo.bul("8690001") != nullptr && *tablo.bul("8690001") == 25);
    assert(!tablo.sil("YOK"));

    tablo.temizle();
    assert(tablo.bosMu());
    assert(tablo.boyut() == 0);
    assert(!tablo.varMi("8690001"));
    tablo.ekle("8690002", 50);
    assert(tablo.boyut() == 1 && *tablo.bul("8690002") == 50);

    // Obek: boş öbekte istisna + özel karşılaştırıcı ile min-heap + temizle()
    Obek<int> bosObek;
    bool tepeHatasi = false;
    try {
        (void)bosObek.tepe();
    } catch (const GecersizVeri&) {
        tepeHatasi = true;
    }
    assert(tepeHatasi);

    bool cikarHatasi = false;
    try {
        bosObek.cikar();
    } catch (const GecersizVeri&) {
        cikarHatasi = true;
    }
    assert(cikarHatasi);

    Obek<int, std::greater<int>> minObek;
    for (int deger : {12, 3, 19, 7, 3}) {
        minObek.ekle(deger);
    }
    assert(minObek.tepe() == 3);
    minObek.cikar();
    assert(minObek.tepe() == 3);
    minObek.cikar();
    assert(minObek.tepe() == 7);
    minObek.temizle();
    assert(minObek.bosMu());

    // IkiliAramaAgaci: boş ağaç, tek eleman ve temizle() sonrası yeniden kullanım
    IkiliAramaAgaci<int> agac;
    assert(agac.siraliListe().empty());
    agac.ekle(42);
    assert(agac.boyut() == 1);
    assert((agac.siraliListe() == std::vector<int>{42}));
    agac.temizle();
    assert(agac.bosMu());
    agac.ekle(30);
    agac.ekle(10);
    agac.ekle(20);
    assert((agac.siraliListe() == std::vector<int>{10, 20, 30}));

    // Algoritmalar: tek elemanlı dizi ve sirala() kararlılık (stability) testi
    std::vector<int> tek{99};
    sirala(tek, [](int a, int b) { return a < b; });
    assert((tek == std::vector<int>{99}));

    std::vector<std::pair<int, std::string>> kayitlar{
        {20, "ilk"},
        {10, "en_kucuk"},
        {20, "ikinci"},
        {20, "ucuncu"},
    };
    sirala(kayitlar, [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    assert(kayitlar[0].second == "en_kucuk");
    assert(kayitlar[1].second == "ilk");
    assert(kayitlar[2].second == "ikinci");
    assert(kayitlar[3].second == "ucuncu");
}

void testDepoSenaryolariVeGucluGaranti() {
    using namespace depo;

    Depo depo(Tarih{2026, 11, 23});
    assert(depo.toplamEnvanterDegeri() == Para(0));

    depo.ornekVeriEkle();
    // 12 * 32,50 + 3 * 89,90 + 20 * 74,00 = 390,00 + 269,70 + 1480,00 = 2139,70 TL
    assert(depo.toplamEnvanterDegeri() == Para(213970));

    // O(1) arama
    assert(depo.bul("8690001") != nullptr);
    assert(depo.bul("9999999") == nullptr);

    // E4 Güçlü garanti: yetersiz stokta ne stok ne geçmiş değişir
    std::size_t oncekiGecmis = depo.gecmis().boyut();
    int oncekiStok = depo.bul("8690001")->stok();
    bool yetersizYakalandi = false;
    try {
        depo.stokCikisi("8690001", 15);
    } catch (const YetersizStok& e) {
        yetersizYakalandi = true;
        assert(e.mevcutStok() == 12);
        assert(e.istenenMiktar() == 15);
    }
    assert(yetersizYakalandi);
    assert(depo.bul("8690001")->stok() == oncekiStok);
    assert(depo.gecmis().boyut() == oncekiGecmis);

    // Olmayan barkodda UrunBulunamadi
    bool bulunamadiYakalandi = false;
    try {
        depo.stokGirisi("0000000", 5);
    } catch (const UrunBulunamadi&) {
        bulunamadiYakalandi = true;
    }
    assert(bulunamadiYakalandi);
    assert(depo.gecmis().boyut() == oncekiGecmis);

    // Stok hareketleri + geri alma
    depo.stokGirisi("8690001", 8);  // 12 -> 20
    depo.stokCikisi("8690001", 5);  // 20 -> 15
    depo.stokGirisi("8690042", 2);  // 3 -> 5
    assert(depo.gecmis().boyut() == 3);
    assert(depo.gecmis().tepe().barkod == "8690042"); // En son hareket tepede

    depo.geriAl(); // AA Pil 5 -> 3
    assert(depo.bul("8690042")->stok() == 3);
    depo.geriAl(); // Süt 15 -> 20
    assert(depo.bul("8690001")->stok() == 20);
    depo.geriAl(); // Süt 20 -> 12
    assert(depo.bul("8690001")->stok() == 12);
    assert(depo.gecmis().bosMu());

    // Sipariş kuyruğu (FIFO): 3 sipariş ver, 1 teslim al -> ilk verilen işlenir
    depo.siparisVer("8690042", 10, "Tedarikçi A");
    depo.siparisVer("8690001", 6, "Tedarikçi B");
    depo.siparisVer("8690077", 4, "Tedarikçi C");
    assert(depo.bekleyenSiparisler().boyut() == 3);

    Siparis teslim = depo.siparisTeslimAl();
    assert(teslim.barkod == "8690042" && teslim.miktar == 10);
    assert(depo.bul("8690042")->stok() == 13);
    assert(depo.bekleyenSiparisler().boyut() == 2);

    std::vector<std::string> kalanSiparisler;
    for (const auto& s : depo.bekleyenSiparisler()) {
        kalanSiparisler.push_back(s.barkod);
    }
    assert((kalanSiparisler == std::vector<std::string>{"8690001", "8690077"}));

    // Acil sipariş önceliği (E2 - Öbek)
    depo.urunEkle(std::make_unique<TemizlikUrunu>("8690099", "Sabun", Para(2500), 1, 10));  // açık 9
    depo.urunEkle(std::make_unique<TemizlikUrunu>("8690098", "Şampuan", Para(9500), 2, 6)); // açık 4
    auto aciller = depo.acilSiparisOnceligi();
    assert(aciller.size() == 2);
    assert(aciller[0]->barkod() == "8690099"); // açık 9 en önce
    assert(aciller[1]->barkod() == "8690098"); // açık 4 sonra

    // Alfabetik katalog (E3 - BST)
    auto katalog = depo.alfabetikKatalog();
    assert(katalog.size() == 5);
    assert(katalog[0]->ad() == "AA Pil (4'lü)");
    assert(katalog[1]->ad() == "Bulaşık Det.");

    // SKT yaklaşanlar ve değere göre sıralama (E5)
    auto sktListesi = depo.sktYaklasanlar(7);
    assert(sktListesi.size() == 1 && sktListesi[0]->barkod() == "8690001");

    auto degereGore = depo.degereGoreSiraliUrunler();
    assert(degereGore.front()->barkod() == "8690077"); // 1480,00 TL en yüksek

    // Ürün silme -> sarkan işaretçi olmamalı
    assert(depo.urunSil("8690098"));
    assert(depo.bul("8690098") == nullptr);
}

void testDosyaKaydetYukle() {
    using namespace depo;

    const std::string dosyaYolu = "test_depo_gecici.txt";
    {
        Depo d1(Tarih{2026, 11, 23});
        d1.ornekVeriEkle();
        d1.siparisVer("8690042", 15, "Pil A.Ş.");
        d1.dosyayaKaydet(dosyaYolu);

        Depo d2;
        d2.dosyadanYukle(dosyaYolu);
        assert((d2.bugun() == Tarih{2026, 11, 23}));
        assert(d2.urunSayisi() == 3);
        assert(d2.toplamEnvanterDegeri() == Para(213970));
        assert(d2.bekleyenSiparisler().boyut() == 1);
        assert(d2.bekleyenSiparisler().on().barkod == "8690042");
        assert(d2.bekleyenSiparisler().on().miktar == 15);
    }

    // PDF kısa GIDA biçimi (8 alan) + bozuk dosyada güçlü garanti
    {
        std::ofstream f(dosyaYolu);
        f << "GIDA;8690001;Süt 1 L;3250;12;2026;11;26\n";
    }
    {
        Depo d3(Tarih{2026, 11, 23});
        d3.dosyadanYukle(dosyaYolu);
        assert(d3.urunSayisi() == 1);
        assert(d3.bul("8690001") != nullptr);
        assert(d3.bul("8690001")->birimFiyat() == Para(3250));

        // Bozuk dosya yüklenmeye çalışılırsa d3 değişmemeli
        {
            std::ofstream f(dosyaYolu);
            f << "BILINMEYEN_TUR;123\n";
        }
        bool hataYakalandi = false;
        try {
            d3.dosyadanYukle(dosyaYolu);
        } catch (const GecersizVeri&) {
            hataYakalandi = true;
        }
        assert(hataYakalandi);
        assert(d3.urunSayisi() == 1);
    }

    std::remove(dosyaYolu.c_str());
}

} // namespace

int main() {
    testPara();
    testTarih();
    testUrunHiyerarsisi();
    testYiginVeKuyruk();
    testHashObekAgacAlgoritmalar();
    testSablonKapEkSinirDurumlari();
    testDepoSenaryolariVeGucluGaranti();
    testDosyaKaydetYukle();

    std::cout << "Tüm DepoTakip testleri başarıyla geçti!\n";
    return 0;
}
