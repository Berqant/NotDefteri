#include "not_defteri.hpp"

#include <limits>

namespace okul {

bool NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi()) {
        return false;
    }
    if (ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }
    ogrenciler_.ekleSona(ogrenci);
    karneler_.emplace_back(ogrenci.no());
    return true;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) {
            return &o;
        }
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(const std::string& kod,
                                                       const std::string& ad,
                                                       int kredi) {
    if (auto mevcut = dersBul(kod)) {
        return mevcut;
    }
    auto yeni = std::make_shared<DersTanimi>(DersTanimi{kod, ad, kredi});
    dersler_.push_back(yeni);
    return yeni;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) {
            return d;
        }
    }
    return nullptr;
}

DersKaydi* NotDefteri::derseKaydet(const std::string& ogrenciNo,
                                   const std::shared_ptr<const DersTanimi>& ders) {
    if (!ders || ogrenciBul(ogrenciNo) == nullptr) {
        return nullptr;
    }
    Karne* k = karneBul(ogrenciNo);
    if (!k) {
        return nullptr;
    }
    return &k->kayitEkle(ders);
}

Karne* NotDefteri::karneBul(const std::string& ogrenciNo) {
    for (auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

const Karne* NotDefteri::karneBul(const std::string& ogrenciNo) const {
    for (const auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

DersRaporu NotDefteri::dersRaporu(const std::string& dersKod) const {
    DersRaporu rapor;
    auto ders = dersBul(dersKod);
    if (!ders) {
        return rapor;
    }
    rapor.dersVar = true;
    rapor.dersKod = ders->kod;
    rapor.dersAd = ders->ad;

    double toplam = 0.0;
    double enYuksek = -1.0;
    double enDusuk = std::numeric_limits<double>::infinity();

    for (const auto& k : karneler_) {
        const DersKaydi* kayit = k.kayitBul(dersKod);
        if (!kayit) {
            continue;
        }
        ++rapor.kayitliSayisi;
        if (!kayit->notVarMi()) {
            continue;
        }
        ++rapor.notuOlanSayisi;
        double ort = kayit->ortalama();
        toplam += ort;

        const Ogrenci* ogr = ogrenciBul(k.ogrenciNo());
        std::string adSoyad = ogr ? (ogr->ad() + " " + ogr->soyad()) : k.ogrenciNo();

        if (ort > enYuksek) {
            enYuksek = ort;
            rapor.enYuksekOgrenci = adSoyad;
        }
        if (ort < enDusuk) {
            enDusuk = ort;
            rapor.enDusukOgrenci = adSoyad;
        }
    }

    if (rapor.notuOlanSayisi > 0) {
        rapor.ortalama = toplam / rapor.notuOlanSayisi;
        rapor.enYuksek = enYuksek;
        rapor.enDusuk = enDusuk;
    }
    return rapor;
}

void NotDefteri::ornekVeriEkle() {
    auto bilb2001 = dersEkle("BILB2001", "Yazilim Gelistirme I", 5);
    auto mat101 = dersEkle("MAT101", "Matematik I", 6);
    auto fiz101 = dersEkle("FIZ101", "Fizik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayse", "Yilmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Demir"));

    if (auto* k = derseKaydet("202612345", bilb2001)) {
        *k += std::make_unique<Sinav>("Vize", 40.0, 85.0);
        *k += std::make_unique<Odev>("Odev 1", 20.0, 95.0, 0);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 90.0, 88.0);
    }
    if (auto* k = derseKaydet("202612345", mat101)) {
        *k += std::make_unique<Sinav>("Vize", 40.0, 78.0);
        *k += std::make_unique<Sinav>("Final", 60.0, 84.0);
    }
    if (auto* k = derseKaydet("202612345", fiz101)) {
        *k += std::make_unique<Sinav>("Vize", 50.0, 70.0);
        *k += std::make_unique<Odev>("Lab Raporu", 50.0, 80.0, 1);
    }

    if (auto* k = derseKaydet("202612346", bilb2001)) {
        *k += std::make_unique<Sinav>("Vize", 40.0, 65.0);
        *k += std::make_unique<Odev>("Odev 1", 20.0, 70.0, 2);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 75.0, 72.0);
    }

    if (auto* k = derseKaydet("202612347", bilb2001)) {
        *k += std::make_unique<Sinav>("Vize", 40.0, 92.0);
        *k += std::make_unique<Odev>("Odev 1", 20.0, 100.0, 0);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 96.0, 95.0);
    }
}

} // namespace okul
