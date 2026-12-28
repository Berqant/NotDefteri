#pragma once

#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    virtual std::string detay() const { return ""; }

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }

private:
    std::string ad_;
    double agirlik_;
};

class Sinav final : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double ham);

    double puan() const override;
    std::string tur() const override;

private:
    double ham_;
};

class Odev final : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double ham, int gecikmeGun);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;

private:
    double ham_;
    int gecikmeGun_;
};

class Proje final : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double rapor, double sunum);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;

private:
    double rapor_;
    double sunum_;
};

} // namespace okul
