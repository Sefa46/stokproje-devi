#pragma once

#include "Hatalar.hpp"

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

namespace depo {

template <typename T>
class Kuyruk {
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;
    };

public:
    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const Dugum* d = nullptr) : dugum_(d) {}

        const T& operator*() const { return dugum_->deger; }
        const T* operator->() const { return &dugum_->deger; }

        const_iterator& operator++() {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator eski = *this;
            ++(*this);
            return eski;
        }

        bool operator==(const const_iterator& diger) const {
            return dugum_ == diger.dugum_;
        }

        bool operator!=(const const_iterator& diger) const {
            return dugum_ != diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Kuyruk() = default;

    ~Kuyruk() { temizle(); }

    Kuyruk(const Kuyruk&) = delete;
    Kuyruk& operator=(const Kuyruk&) = delete;

    Kuyruk(Kuyruk&& diger) noexcept
        : bas_(std::move(diger.bas_)), son_(diger.son_), boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Kuyruk& operator=(Kuyruk&& diger) noexcept {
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

    void ekle(T deger) {
        auto yeni = std::make_unique<Dugum>(Dugum{std::move(deger), nullptr});
        Dugum* ham = yeni.get(); // Sahiplik taşınmadan önce gözlemci işaretçiyi al
        if (!bas_) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) {
            throw GecersizVeri("Boş kuyruktan eleman çıkarılamaz.");
        }
        bas_ = std::move(bas_->sonraki);
        if (!bas_) {
            son_ = nullptr;
        }
        --boyut_;
    }

    const T& on() const {
        if (bosMu()) {
            throw GecersizVeri("Boş kuyruğun ön elemanı yok.");
        }
        return bas_->deger;
    }

    bool bosMu() const { return bas_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    void temizle() noexcept {
        while (bas_) {
            bas_ = std::move(bas_->sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    const_iterator begin() const { return const_iterator(bas_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }

private:
    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr; // Gözlemci işaretçi; sahiplik almaz
    std::size_t boyut_ = 0;
};

} // namespace depo
