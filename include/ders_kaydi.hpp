#pragma once

#include "degerlendirme.hpp"
#include "ders.hpp"

#include <memory>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> degerlendirme);

    const DersTanimi& ders() const { return *ders_; }
    const std::shared_ptr<const DersTanimi>& dersPtr() const { return ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const { return bilesenler_; }

    bool notVarMi() const { return !bilesenler_.empty(); }
    double toplamAgirlik() const;
    bool agirlikTamMi() const;
    double ortalama() const;

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

} // namespace okul
