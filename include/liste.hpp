#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
struct ListeDugum {
    T deger;
    std::unique_ptr<ListeDugum<T>> sonraki;

    ListeDugum(T v, std::unique_ptr<ListeDugum<T>> s = nullptr)
        : deger(std::move(v)), sonraki(std::move(s)) {}
};

template <typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(ListeDugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }
    T* operator->() const { return &dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator==(const ListeYineleyici& diger) const { return dugum_ == diger.dugum_; }
    bool operator!=(const ListeYineleyici& diger) const { return dugum_ != diger.dugum_; }

private:
    ListeDugum<T>* dugum_;
};

template <typename T>
class ListeSabitYineleyici {
public:
    explicit ListeSabitYineleyici(const ListeDugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->deger; }
    const T* operator->() const { return &dugum_->deger; }

    ListeSabitYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator==(const ListeSabitYineleyici& diger) const { return dugum_ == diger.dugum_; }
    bool operator!=(const ListeSabitYineleyici& diger) const { return dugum_ != diger.dugum_; }

private:
    const ListeDugum<T>* dugum_;
};

template <typename T>
class Liste {
public:
    using iterator = ListeYineleyici<T>;
    using const_iterator = ListeSabitYineleyici<T>;

    Liste() = default;
    ~Liste() { temizle(); }

    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;

    Liste(Liste&& diger) noexcept
        : bas_(std::move(diger.bas_)), son_(diger.son_), boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekleSona(T deger) {
        auto yeni = std::make_unique<ListeDugum<T>>(std::move(deger));
        ListeDugum<T>* ham = yeni.get();
        if (bas_ == nullptr) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    void temizle() noexcept {
        while (bas_ != nullptr) {
            auto sonraki = std::move(bas_->sonraki);
            bas_ = std::move(sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    iterator begin() { return iterator(bas_.get()); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return const_iterator(bas_.get()); }
    const_iterator cend() const { return const_iterator(nullptr); }

private:
    std::unique_ptr<ListeDugum<T>> bas_;
    ListeDugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace okul
