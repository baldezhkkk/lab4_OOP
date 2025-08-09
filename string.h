#ifndef STRING_H
#define STRING_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cctype>

// --- Абстрактний клас для динамічного поліморфізму ---
template <typename T>
class Transformer {
public:
    virtual T operator()(const T& ch) const = 0;
    virtual ~Transformer() = default;
};

// --- Клас узагальненого рядка ---
template <typename T>
class String {
private:
    std::vector<T> data;

public:
    // Конструктори
    String();
    String(const String& other);
    String(String&& other) noexcept;
    String(size_t count, const T& ch);
    String(const T* cstr);
    String(const T* begin, const T* end);

    template <typename U>
    String(const String<U>& other);

    // Присвоєння
    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;

    // Методи
    size_t length() const;
    bool empty() const;
    void clear();

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    String substr(size_t pos, size_t len) const;

    // Конкатенація
    String operator+(const String& other) const;
    String operator+(const T& ch) const;
    template <typename U>
    friend String<U> operator+(const U& ch, const String<U>& str);

    // Повторення
    friend String operator*(const String& str, int count) {
        if (count < 0) throw std::invalid_argument("Negative repeat count");
        String result;
        for (int i = 0; i < count; ++i) {
            result.data.insert(result.data.end(), str.data.begin(), str.data.end());
        }
        return result;
    }
    friend String operator*(int count, const String& str) {
        return str * count;
    }

    // Порівняння
    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator<(const String& other) const;
    bool operator>(const String& other) const;
    bool operator<=(const String& other) const;
    bool operator>=(const String& other) const;

    // Трансформації
    void apply(const Transformer<T>& t); // динамічний поліморфізм
    template <typename Trans>
    void modify(const Trans& t); // статичний поліморфізм
    template <typename Trans>
    String transformed(const Trans& t) const;

    // Ввід/вивід для char
    friend std::ostream& operator<<(std::ostream& os, const String<char>& str);
    friend std::istream& operator>>(std::istream& is, String<char>& str);
};

#include "string.tpp"

#endif
