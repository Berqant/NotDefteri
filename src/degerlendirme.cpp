#include "degerlendirme.hpp"

#include <algorithm>
#include <sstream>

namespace okul {

namespace {
double sinirla(double deger) {
    return std::clamp(deger, 0.0, 100.0);
}
} // namespace

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {}

Sinav::Sinav(std::string ad, double agirlik, double ham)
    : Degerlendirme(std::move(ad), agirlik), ham_(sinirla(ham)) {}

double Sinav::puan() const {
    return ham_;
}

std::string Sinav::tur() const {
    return "Sinav";
}

Odev::Odev(std::string ad, double agirlik, double ham, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      ham_(sinirla(ham)),
      gecikmeGun_(std::max(0, gecikmeGun)) {}

double Odev::puan() const {
    double ceza = gecikmeGun_ * 5.0;
    return std::max(0.0, ham_ - ceza);
}

std::string Odev::tur() const {
    return "Odev";
}

std::string Odev::detay() const {
    if (gecikmeGun_ == 0) {
        return "zamaninda";
    }
    std::ostringstream oss;
    oss << gecikmeGun_ << " gun gecikme";
    return oss.str();
}

Proje::Proje(std::string ad, double agirlik, double rapor, double sunum)
    : Degerlendirme(std::move(ad), agirlik),
      rapor_(sinirla(rapor)),
      sunum_(sinirla(sunum)) {}

double Proje::puan() const {
    return rapor_ * 0.6 + sunum_ * 0.4;
}

std::string Proje::tur() const {
    return "Proje";
}

std::string Proje::detay() const {
    std::ostringstream oss;
    oss << "rapor:" << rapor_ << ", sunum:" << sunum_;
    return oss.str();
}

} // namespace okul
