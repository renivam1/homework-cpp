#pragma once

#include <iostream>
#include <cstring>
#include <algorithm>

class String {
public:
    String() : size_(0), capacity_(8), data_(new char[capacity_]) {
        data_[size_] = '\0';
    }
    String(size_t amount, char ch) : size_(amount), capacity_(size_ == 0 ? 2 : size_ * 2), data_(new char[capacity_]) {
        std::memset(data_, ch, size_);
        data_[size_] = '\0';
    }
    String(const char* str) {
        size_ = std::strlen(str);
        capacity_ = size_ == 0 ? 2 : size_ * 2;
        data_ = new char[capacity_];
        std::copy(str, str + size_, data_);
        data_[size_] = '\0';
    }
    String(const String& other) : size_(other.size_), capacity_(other.capacity_), data_(new char[capacity_]) {
        std::copy(other.data_, other.data_ + size_ + 1, data_);
    }

    ~String() {
        delete[] data_;
    }

    String& operator =(const String& other) {
        if(this == &other) {
            return *this;
        }
        String tmp(other);
        swap(tmp);
        return *this;
    }
    String& operator =(const char* str) {
        String other(str);
        if(this == &other) {
            return *this;
        }
        String tmp(other);
        swap(tmp);
        return *this;
    }

    char& operator [](size_t idx) {
        return data_[idx];
    }
    const char& operator [](size_t idx) const {
        return data_[idx];
    }

    bool operator ==(const String& other) const {
        if(size_ != other.size_) {
            return false;
        }
        for(size_t i = 0; i < size_; i++) {
            if(data_[i] != other.data_[i]) {
                return false;
            }
        }
        return true;
    }
    bool operator <(const String& other) const {
        size_t len = std::min(size_, other.size_);
        for(size_t i = 0; i < len; i++) {
            if(data_[i] != other.data_[i]) {
                return data_[i] < other.data_[i];
            }
        }
        return size_ < other.size_;
    }
    bool operator <(const char* str) const {
        String other = str;
        return *this < other;
    }
    friend bool operator <(const char* ls, const String& rs) {
        String lstr = ls;
        return lstr < rs;
    }
    bool operator >(const String& other) const {
        return other < *this;
    }
    bool operator >(const char* str) const {
        String other = str;
        return *this > other;
    }
    friend bool operator >(const char* ls, const String& rs) {
        String lstr = ls;
        return lstr > rs;
    }
    bool operator <=(const String& other) const {
        return *this < other || *this == other;
    }
    bool operator <=(const char* str) const {
        String other = str;
        return *this < other || *this == other;
    }
    friend bool operator <=(const char* ls, const String& rs) {
        String lstr = ls;
        return lstr <= rs;
    }
    bool operator >=(const String& other) const {
        return *this > other || *this == other;
    }
    bool operator >=(const char* str) const {
        String other = str;
        return *this > other || *this == other;
    }
    friend bool operator >=(const char* ls, const String& rs) {
        String lstr = ls;
        return lstr >= rs;
    }

    String& PushBack(char ch) {
        if(size_ + 1 >= capacity_) {
            realloc();
        }
        data_[size_++] = ch;
        data_[size_] = '\0';
        return *this;
    }
    String& PopBack() {
        if(size_ == 0) {
            return *this;
        }
        data_[--size_] = '\0';
        return *this;
    }

    char& Back() {
        return data_[size_ - 1];
    }
    const char& Back() const {
        return data_[size_ - 1];
    }
    char& Front() {
        return data_[0];
    }
    const char& Front() const {
        return data_[0];
    }

    String& operator +=(char ch) {
        this->PushBack(ch);
        return *this;
    }
    String& operator +=(const String& other) {
        size_t new_size = size_ + other.size_;
        if (new_size >= capacity_) {
            size_t new_cap = (capacity_ < 2) ? 2 : capacity_;
            while (new_cap <= new_size) {
                new_cap *= 2;
            }
            char* new_data = new char[new_cap];
            std::copy(data_, data_ + size_, new_data);
            delete[] data_;
            data_ = new_data;
            capacity_ = new_cap;
        }
        std::copy(other.data_, other.data_ + other.size_ + 1, data_ + size_);
        size_ = new_size;
        return *this;
    }
    String& operator +=(const char* tmp) {
        String other(tmp);
        *this += other;
        return *this;
    }

    String operator +(char ch) const {
        String res = *this;
        res += ch;
        return res;
    }
    friend String operator +(char ch, const String& rs) {
        String res = rs;
        size_t new_size = res.Size() + 1;
        if(new_size == res.Capacity()) {
            res.realloc();
        }
        char* new_data = new char[res.Capacity()];
        new_data[0] = ch;
        for(size_t i = 1; i < new_size; i++) {
            new_data[i] = res.data_[i - 1];
        }
        new_data[new_size] = '\0';
        delete[] res.data_;
        res.data_ = new_data;
        res.size_ = new_size;
        return res;
    }
    String operator +(const String& other) const {
        String res = *this;
        res += other;
        return res;
    }
    friend String operator +(const String& ls, const char* rs) {
        String res = ls;
        res += rs;
        return res;
    }
    friend String operator +(const char* ls, String& rs) {
        String res = ls;
        res += rs;
        return res;
    }

    size_t Find(const String& substr) const {
        int len = substr.Size();
        if(len > size_) {
            return this->Length();
        }
        for(size_t i = 0; i < size_ - len + 1; i++) {
            bool flag = true;
            for(size_t j = 0; j < len; j++) {
                if(data_[i + j] != substr[j]) {
                    flag = false;
                    break;
                }
            }
            if(flag) {
                return i;
            }
        }
        return this->Length();
    }
    size_t Find(const char* str) const {
        String substr = str;
        return Find(substr);
    }
    size_t Rfind(const String& substr) const {
        int len = substr.Size();
        if(len > size_) {
            return this->Length();
        }
        for(size_t i = size_ - 1; i >= len - 1; i--) {
            bool flag = true;
            for(size_t j = 0; j < len; j++) {
                if(data_[i - j] != substr[len - 1 - j]) {
                    flag = false;
                    break;
                }
            }
            if(flag) {
                return i - len + 1;
            }
        }
        return this->Length();
    }
    size_t Rfind(const char* str) const {
        String substr = str;
        return Rfind(substr);
    }

    String Substr(size_t start, size_t cnt) const {
        if (start + cnt > size_) {
            cnt = size_ - start;
        }
        String res(cnt, '\0');
        std::copy(data_ + start, data_ + start + cnt, res.data_);
        res.data_[cnt] = '\0';
        return res;
    }

    bool Empty() const {
        return size_ == 0;
    }

    String& Clear() {
        size_ = 0;
        data_[size_] = '\0';
        return *this;
    }

    String& ShrinkToFit() {
        if(size_ + 1 == capacity_) {
            return *this;
        }
        if(size_ == 0) {
            delete[] data_;
            capacity_ = 1;
            data_ = new char[capacity_]{'\0'};
        } else {
            size_t new_cap = size_ + 1;
            char* new_data = new char[new_cap];
            std::copy(data_, data_ + size_ + 1, new_data);
            delete[] data_;
            data_ = new_data;
            capacity_ = new_cap;
        }
        return *this;
    }

    friend std::ostream& operator <<(std::ostream& os, const String& str) {
        if (str.data_) {
            os.write(str.data_, str.size_);
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, String& str) {
        str.Clear();
        char ch;
        if (is >> ch) {
            str.PushBack(ch);
            while (is.get(ch) && !std::isspace(static_cast<unsigned char>(ch))) {
                str.PushBack(ch);
            }
        }
        return is;
    }

    char* Data() const {
        return data_;
    }

    size_t Length() const {
        return size_;
    }

    size_t Size() const {
        return size_;
    }

    size_t Capacity() const {
        return capacity_ - 1;
    }
private:
    size_t size_;
    size_t capacity_;
    char* data_;

    void swap(String& other) {
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        std::swap(data_, other.data_);
    }

    void realloc() {
        size_t new_cap = (capacity_ < 2) ? 2 : capacity_ * 2;
        char* new_data = new char[new_cap];
        std::copy(data_, data_ + size_ + 1, new_data);
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;      
    }
};
