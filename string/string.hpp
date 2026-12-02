#pragma once

#include <iostream>
#include <cstring>
#include <algorithm>

class String {
public:
    String() : size_(0), capacity_(8), data_(new char[capacity_ + 1]) {
        data_[size_] = '\0';
    }
    String(size_t amount, char ch) : size_(amount), capacity_(size_ == 0 ? 2 : size_ * 2), data_(new char[capacity_ + 1]) {
        std::memset(data_, ch, size_);
        data_[size_] = '\0';
    }
    String(const char* str) {
        size_ = std::strlen(str);
        capacity_ = size_ == 0 ? 2 : size_ * 2;
        data_ = new char[capacity_ + 1];
        std::copy(str, str + size_, data_);
        data_[size_] = '\0';
    }
    String(const String& other) : size_(other.size_), capacity_(other.capacity_), data_(new char[capacity_ + 1]) {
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

    char& operator [](size_t idx) {
        return data_[idx];
    }
    const char& operator [](size_t idx) const {
        return data_[idx];
    }

    void PushBack(char ch) {
        if(size_ >= capacity_) {
            realloc();
        }
        data_[size_++] = ch;
        data_[size_] = '\0';
    }
    void PopBack() {
        if(size_ == 0) {
            return;
        }
        data_[--size_] = '\0';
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

    String Substr(size_t start, size_t cnt) const {
        if(start >= size_) {
            throw std::out_of_range("String: pos out of range!");
        }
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

    void Clear() {
        size_ = 0;
        data_[size_] = '\0';
    }

    void ShrinkToFit() {
        if(size_ + 1 == capacity_) {
            return;
        }
        if(size_ == 0) {
            delete[] data_;
            capacity_ = 0;
            data_ = new char[capacity_ + 1]{'\0'};
        } else {
            size_t new_cap = size_;
            char* new_data = new char[new_cap + 1];
            std::copy(data_, data_ + size_ + 1, new_data);
            delete[] data_;
            data_ = new_data;
            capacity_ = new_cap;
        }
    }

    char* Data() {
        return data_;
    }

    const char* Data() const {
        return data_;
    }

    void setData(char* data_) {
        this->data_ = data_;
    }

    size_t Length() const {
        return size_;
    }

    size_t Size() const {
        return size_;
    }

    void setSize(size_t size_) {
        this->size_ = size_;
    }

    size_t Capacity() const {
        return capacity_;
    }

    void setCapacity(size_t capacity_) {
        this->capacity_ = capacity_;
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
        char* new_data = new char[new_cap + 1];
        std::copy(data_, data_ + size_ + 1, new_data);
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;      
    }
};

inline bool operator ==(const String& ls, const String& rs) {
    if(ls.Size() != rs.Size()) {
        return false;
    }
    for(size_t i = 0; i < ls.Size(); i++) {
        if(ls.Data()[i] != rs.Data()[i]) {
            return false;
        }
    }
    return true;
}

inline bool operator <(const String& ls, const String& rs) {
    size_t len = std::min(ls.Size(), rs.Size());
    for(size_t i = 0; i < len; i++) {
        if(ls.Data()[i] != rs.Data()[i]) {
            return ls.Data()[i] < rs.Data()[i];
        }
    }
    return ls.Size() < rs.Size();
}

inline bool operator >(const String& ls, const String& rs) {
    return rs < ls;
}

inline bool operator <=(const String& ls, const String& rs) {
    return ls < rs || ls == rs;
}
inline bool operator >=(const String& ls, const String& rs) {
    return ls > rs || ls == rs;
}

inline String& operator +=(String& ls, char ch) {
    ls.PushBack(ch);
    return ls;
}

inline String& operator +=(String& ls, const String& rs) {
    size_t new_size = ls.Size() + rs.Size();
    if (new_size >= ls.Capacity()) {
        size_t new_cap = (ls.Capacity() < 2) ? 2 : ls.Capacity();
        while (new_cap <= new_size) {
            new_cap *= 2;
        }
        char* new_data = new char[new_cap + 1];
        std::copy(ls.Data(), ls.Data() + ls.Size() + 1, new_data);
        delete[] ls.Data();
        ls.setData(new_data);
        ls.setCapacity(new_cap);
    }
    std::copy(rs.Data(), rs.Data() + rs.Size() + 1, ls.Data()+ ls.Size());
    ls.setSize(new_size);
    return ls;
}


inline String operator +(const String& ls, char ch) {
    String res = ls;
    res += ch;
    return res;
}
inline String operator +(char ch, const String& rs) {
    String res(1, ch);
    res += rs;
    return res;
}
inline String operator +(const String& ls, const String& rs) {
    String res = ls;
    res += rs;
    return res;
}

inline std::ostream& operator <<(std::ostream& os, const String& str) {
    if (str.Data()) {
        os.write(str.Data(), str.Size());
    }
    return os;
}

inline std::istream& operator>>(std::istream& is, String& str) {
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
