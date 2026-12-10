#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

class big_integer {
    std::vector<int> digits_;

    static void remove_leading_zeros(std::vector<int>& v) {
        while (v.size() > 1 && v.back() == 0) {
            v.pop_back();
        }
    }

public:
    explicit big_integer(const std::string& str = "0") {
        for (auto it = str.rbegin(); it != str.rend(); ++it) {
            if (std::isdigit(static_cast<unsigned char>(*it))) {
                digits_.push_back(*it - '0');
            }
        }
        if (digits_.empty()) {
            digits_.push_back(0);
        }
        remove_leading_zeros(digits_);
    }

    big_integer(const big_integer& other) = default;
    big_integer& operator=(const big_integer& other) = default;

    big_integer(big_integer&& other) noexcept
        : digits_(std::move(other.digits_)) {
        other.digits_.clear();
    }

    big_integer& operator=(big_integer&& other) noexcept {
        if (this != &other) {
            digits_ = std::move(other.digits_);
            other.digits_.clear();
        }
        return *this;
    }

    big_integer operator+(const big_integer& rhs) const {
        big_integer result;
        result.digits_.clear();

        size_t n = std::max(digits_.size(), rhs.digits_.size());
        int carry = 0;
        for (size_t i = 0; i < n || carry; ++i) {
            int sum = carry;
            if (i < digits_.size())      sum += digits_[i];
            if (i < rhs.digits_.size())  sum += rhs.digits_[i];
            result.digits_.push_back(sum % 10);
            carry = sum / 10;
        }
        remove_leading_zeros(result.digits_);
        return result;
    }

    big_integer operator*(int factor) const {
        big_integer result;
        result.digits_.clear();

        int carry = 0;
        for (size_t i = 0; i < digits_.size() || carry; ++i) {
            int cur = carry;
            if (i < digits_.size()) {
                cur += digits_[i] * factor;
            }
            result.digits_.push_back(cur % 10);
            carry = cur / 10;
        }
        remove_leading_zeros(result.digits_);
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const big_integer& num) {
        for (auto it = num.digits_.rbegin(); it != num.digits_.rend(); ++it) {
            os << *it;
        }
        return os;
    }
};
