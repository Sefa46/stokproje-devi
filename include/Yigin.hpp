#pragma once

#include "Hatalar.hpp"

#include <cstddef>
#include <iterator>
#include <memory>
#include <utility>

namespace depo {

template <typename T>
class Yigin {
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

    Yigin() = default;

    ~Yigin() { temizle(); }

    Yigin(const Yigin&) = delete;
    Yigin& operator=(const Yigin&) = delete;

    Yigin(Yigin&& diger) noexcept
        : tepe_(std::move(diger.tepe_)), boyut_(diger.boyut_) {
        diger.boyut_ = 0;
    }

    Yigin& operator=(Yigin&& diger) noexcept {
        if (this != &diger) {
            temizle();
            tepe_ = std::move(diger.tepe_);
            boyut_ = diger.boyut_;
            diger.boyut_ = 0;
        }
        return *this;
    }

    void ekle(T deger) {
        auto yeni = std::make_unique<Dugum>(Dugum{std::move(deger), std::move(tepe_)});
        tepe_ = std::move(yeni);
        ++boyut_;
    }

    void cikar() {
        if (bosMu()) {
            throw GecersizVeri("Boş yığından eleman çıkarılamaz.");
        }
        tepe_ = std::move(tepe_->sonraki);
        --boyut_;
    }

    const T& tepe() const {
        if (bosMu()) {
            throw GecersizVeri("Boş yığının tepe elemanı yok.");
        }
        return tepe_->deger;
    }

    bool bosMu() const { return tepe_ == nullptr; }
    std::size_t boyut() const { return boyut_; }

    void temizle() noexcept {
        while (tepe_) {
            tepe_ = std::move(tepe_->sonraki);
        }
        boyut_ = 0;
    }

    const_iterator begin() const { return const_iterator(tepe_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }

private:
    std::unique_ptr<Dugum> tepe_;
    std::size_t boyut_ = 0;
};

} // namespace depo
