#include "karne.hpp"

namespace okul {

std::string harfNotu(double ortalama) {
    if (ortalama >= 90.0) return "AA";
    if (ortalama >= 85.0) return "BA";
    if (ortalama >= 80.0) return "BB";
    if (ortalama >= 75.0) return "CB";
    if (ortalama >= 65.0) return "CC";
    if (ortalama >= 58.0) return "DC";
    if (ortalama >= 50.0) return "DD";
    return "FF";
}

double harfKatsayisi(const std::string& harf) {
    if (harf == "AA") return 4.0;
    if (harf == "BA") return 3.5;
    if (harf == "BB") return 3.0;
    if (harf == "CB") return 2.5;
    if (harf == "CC") return 2.0;
    if (harf == "DC") return 1.5;
    if (harf == "DD") return 1.0;
    return 0.0;
}

Karne::Karne(std::string ogrenciNo) : ogrenciNo_(std::move(ogrenciNo)) {}

DersKaydi& Karne::kayitEkle(std::shared_ptr<const DersTanimi> ders) {
    if (auto* mevcut = kayitBul(ders->kod)) {
        return *mevcut;
    }
    kayitlar_.emplace_back(std::move(ders));
    return kayitlar_.back();
}

DersKaydi* Karne::kayitBul(const std::string& dersKod) {
    for (auto& k : kayitlar_) {
        if (k.ders().kod == dersKod) {
            return &k;
        }
    }
    return nullptr;
}

const DersKaydi* Karne::kayitBul(const std::string& dersKod) const {
    for (const auto& k : kayitlar_) {
        if (k.ders().kod == dersKod) {
            return &k;
        }
    }
    return nullptr;
}

double Karne::gano() const {
    double puanXKredi = 0.0;
    int toplamKredi = 0;
    for (const auto& k : kayitlar_) {
        if (!k.notVarMi()) {
            continue;
        }
        const std::string harf = harfNotu(k.ortalama());
        puanXKredi += harfKatsayisi(harf) * k.ders().kredi;
        toplamKredi += k.ders().kredi;
    }
    if (toplamKredi == 0) {
        return 0.0;
    }
    return puanXKredi / toplamKredi;
}

} // namespace okul
