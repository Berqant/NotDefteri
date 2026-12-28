#include "ders_kaydi.hpp"

#include <cmath>

namespace okul {

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> degerlendirme) {
    if (degerlendirme) {
        bilesenler_.push_back(std::move(degerlendirme));
    }
    return *this;
}

double DersKaydi::toplamAgirlik() const {
    double toplam = 0.0;
    for (const auto& b : bilesenler_) {
        toplam += b->agirlik();
    }
    return toplam;
}

bool DersKaydi::agirlikTamMi() const {
    return std::fabs(toplamAgirlik() - 100.0) < 1e-6;
}

double DersKaydi::ortalama() const {
    if (bilesenler_.empty()) {
        return 0.0;
    }
    double agirlikliToplam = 0.0;
    double agirlikToplami = 0.0;
    for (const auto& b : bilesenler_) {
        agirlikliToplam += b->puan() * b->agirlik();
        agirlikToplami += b->agirlik();
    }
    if (agirlikToplami <= 1e-9) {
        return 0.0;
    }
    return agirlikliToplam / agirlikToplami;
}

} // namespace okul
