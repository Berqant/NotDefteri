#include "not_defteri.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

void satirTemizle() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int tamsayiOku(const std::string& mesaj) {
    while (true) {
        std::cout << mesaj;
        int deger = 0;
        if (std::cin >> deger) {
            satirTemizle();
            return deger;
        }
        std::cout << "Gecersiz giris, lutfen tam sayi girin.\n";
        satirTemizle();
    }
}

double ondalikOku(const std::string& mesaj) {
    while (true) {
        std::cout << mesaj;
        double deger = 0.0;
        if (std::cin >> deger) {
            satirTemizle();
            return deger;
        }
        std::cout << "Gecersiz giris, lutfen sayi girin.\n";
        satirTemizle();
    }
}

std::string satirOku(const std::string& mesaj) {
    std::cout << mesaj;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

void karneYazdir(const okul::NotDefteri& nd, const std::string& no) {
    const auto* ogr = nd.ogrenciBul(no);
    const auto* karne = nd.karneBul(no);
    if (!ogr || !karne) {
        std::cout << "Ogrenci bulunamadi.\n";
        return;
    }

    std::cout << "\n--- Karne: " << *ogr << " ---\n";
    if (karne->kayitlar().empty()) {
        std::cout << "Kayitli ders yok.\n";
        return;
    }

    for (const auto& k : karne->kayitlar()) {
        std::cout << k.ders().kod << " (" << k.ders().ad << ", " << k.ders().kredi << " kr): ";
        if (!k.notVarMi()) {
            std::cout << "Not girilmemis\n";
            continue;
        }
        double ort = k.ortalama();
        std::string harf = okul::harfNotu(ort);
        std::cout << std::fixed << std::setprecision(2) << ort << " (" << harf << ")";
        if (!k.agirlikTamMi()) {
            std::cout << " [Uyari: toplam agirlik " << k.toplamAgirlik() << "]";
        }
        std::cout << "\n";
        for (const auto& b : k.bilesenler()) {
            std::cout << "   - " << b->tur() << " '" << b->ad()
                      << "' (agirlik:" << b->agirlik() << "): " << b->puan();
            std::string det = b->detay();
            if (!det.empty()) {
                std::cout << " [" << det << "]";
            }
            std::cout << "\n";
        }
    }
    std::cout << "GANO: " << std::fixed << std::setprecision(2) << karne->gano() << "\n";
}

} // namespace

int main() {
    okul::NotDefteri nd;

    while (true) {
        std::cout << "\n====== NotDefteri ======\n"
                  << "1. Ogrenci ekle\n"
                  << "2. Ders ekle\n"
                  << "3. Ogrenciyi derse kaydet\n"
                  << "4. Degerlendirme (not) ekle\n"
                  << "5. Ogrenci karnesi goruntule\n"
                  << "6. Ders raporu goruntule\n"
                  << "7. Ornek veri yukle\n"
                  << "8. Ogrencileri listele\n"
                  << "0. Cikis\n";

        int secim = tamsayiOku("Seciminiz: ");
        if (secim == 0) {
            break;
        }

        switch (secim) {
        case 1: {
            std::string no = satirOku("Ogrenci No: ");
            std::string ad = satirOku("Ad: ");
            std::string soyad = satirOku("Soyad: ");
            if (nd.ogrenciEkle(okul::Ogrenci(no, ad, soyad))) {
                std::cout << "Ogrenci eklendi.\n";
            } else {
                std::cout << "Ogrenci eklenemedi (gecersiz bilgi veya mukerrer no).\n";
            }
            break;
        }
        case 2: {
            std::string kod = satirOku("Ders Kodu: ");
            std::string ad = satirOku("Ders Adi: ");
            int kredi = tamsayiOku("Kredi: ");
            if (nd.dersEkle(kod, ad, kredi)) {
                std::cout << "Ders kaydedildi.\n";
            }
            break;
        }
        case 3: {
            std::string no = satirOku("Ogrenci No: ");
            std::string kod = satirOku("Ders Kodu: ");
            auto ders = nd.dersBul(kod);
            if (nd.derseKaydet(no, ders)) {
                std::cout << "Kayit tamamlandi.\n";
            } else {
                std::cout << "Kayit basarisiz (ogrenci veya ders bulunamadi).\n";
            }
            break;
        }
        case 4: {
            std::string no = satirOku("Ogrenci No: ");
            std::string kod = satirOku("Ders Kodu: ");
            auto* karne = nd.karneBul(no);
            auto* kayit = karne ? karne->kayitBul(kod) : nullptr;
            if (!kayit) {
                std::cout << "Once ogrenciyi derse kaydedin.\n";
                break;
            }
            int tur = tamsayiOku("Tur (1: Sinav, 2: Odev, 3: Proje): ");
            std::string ad = satirOku("Bilesen Adi: ");
            double agirlik = ondalikOku("Agirlik: ");
            if (tur == 1) {
                double ham = ondalikOku("Puan (0-100): ");
                *kayit += std::make_unique<okul::Sinav>(ad, agirlik, ham);
            } else if (tur == 2) {
                double ham = ondalikOku("Puan (0-100): ");
                int gec = tamsayiOku("Gecikme Gun: ");
                *kayit += std::make_unique<okul::Odev>(ad, agirlik, ham, gec);
            } else if (tur == 3) {
                double rapor = ondalikOku("Rapor (0-100): ");
                double sunum = ondalikOku("Sunum (0-100): ");
                *kayit += std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
            } else {
                std::cout << "Gecersiz tur.\n";
            }
            break;
        }
        case 5: {
            std::string no = satirOku("Ogrenci No: ");
            karneYazdir(nd, no);
            break;
        }
        case 6: {
            std::string kod = satirOku("Ders Kodu: ");
            auto rapor = nd.dersRaporu(kod);
            if (!rapor.dersVar) {
                std::cout << "Ders bulunamadi.\n";
                break;
            }
            std::cout << "\n--- " << rapor.dersKod << " - " << rapor.dersAd << " ---\n"
                      << "Kayitli ogrenci: " << rapor.kayitliSayisi
                      << ", Notu olan: " << rapor.notuOlanSayisi << "\n";
            if (rapor.notuOlanSayisi > 0) {
                std::cout << std::fixed << std::setprecision(2)
                          << "Ortalama: " << rapor.ortalama
                          << ", En yuksek: " << rapor.enYuksek << " (" << rapor.enYuksekOgrenci << ")"
                          << ", En dusuk: " << rapor.enDusuk << " (" << rapor.enDusukOgrenci << ")\n";
            }
            break;
        }
        case 7:
            nd.ornekVeriEkle();
            std::cout << "Ornek veriler yuklendi.\n";
            break;
        case 8:
            std::cout << "\n--- Ogrenciler (" << nd.ogrenciler().boyut() << ") ---\n";
            for (const auto& o : nd.ogrenciler()) {
                std::cout << " - " << o << "\n";
            }
            break;
        default:
            std::cout << "Gecersiz secim.\n";
            break;
        }
    }

    return 0;
}
