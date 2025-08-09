// --- Реалізація методів шаблону ---

template <typename T>
String<T>::String() = default;

template <typename T>
String<T>::String(const String& other) : data(other.data) {}

template <typename T>
String<T>::String(String&& other) noexcept : data(std::move(other.data)) {}

template <typename T>
String<T>::String(size_t count, const T& ch) : data(count, ch) {}

template <typename T>
String<T>::String(const T* cstr) {
    if (!cstr) throw std::invalid_argument("Null pointer in constructor");
    const T* ptr = cstr;
    while (*ptr != T()) ptr++;
    data.assign(cstr, ptr);
}

template <typename T>
String<T>::String(const T* begin, const T* end) {
    if (begin > end) throw std::invalid_argument("Invalid range");
    data.assign(begin, end);
}

template <typename T>
template <typename U>
String<T>::String(const String<U>& other) {
    data.reserve(other.length());
    for (size_t i = 0; i < other.length(); ++i) {
        data.push_back(static_cast<T>(other[i]));
    }
}

template <typename T>
String<T>& String<T>::operator=(const String& other) {
    data = other.data;
    return *this;
}

template <typename T>
String<T>& String<T>::operator=(String&& other) noexcept {
    data = std::move(other.data);
    return *this;
}

template <typename T>
size_t String<T>::length() const { return data.size(); }

template <typename T>
bool String<T>::empty() const { return data.empty(); }

template <typename T>
void String<T>::clear() { data.clear(); }

template <typename T>
T& String<T>::operator[](size_t index) {
    if (index >= data.size()) throw std::out_of_range("Index out of range");
    return data[index];
}

template <typename T>
const T& String<T>::operator[](size_t index) const {
    if (index >= data.size()) throw std::out_of_range("Index out of range");
    return data[index];
}

template <typename T>
String<T> String<T>::substr(size_t pos, size_t len) const {
    if (pos > data.size()) throw std::out_of_range("Invalid substring position");
    size_t end = std::min(pos + len, data.size());
    return String(&data[pos], &data[end]);
}

template <typename T>
String<T> String<T>::operator+(const String& other) const {
    String result = *this;
    result.data.insert(result.data.end(), other.data.begin(), other.data.end());
    return result;
}

template <typename T>
String<T> String<T>::operator+(const T& ch) const {
    String result = *this;
    result.data.push_back(ch);
    return result;
}

template <typename T>
String<T> operator+(const T& ch, const String<T>& str) {
    String<T> result(1, ch);
    result.data.insert(result.data.end(), str.data.begin(), str.data.end());
    return result;
}

template <typename T> 
bool String<T>::operator==(const String& other) const { return data == other.data; }

template <typename T>
bool String<T>::operator!=(const String& other) const { return !(*this == other); }

template <typename T>
bool String<T>::operator<(const String& other) const {
    return std::lexicographical_compare(data.begin(), data.end(), other.data.begin(), other.data.end());
}

template <typename T>
bool String<T>::operator>(const String& other) const { return other < *this; }

template <typename T>
bool String<T>::operator<=(const String& other) const { return !(other < *this); }

template <typename T>
bool String<T>::operator>=(const String& other) const { return !(*this < other); }

template <typename T>
void String<T>::apply(const Transformer<T>& t) {
    for (auto& ch : data) ch = t(ch);
}

template <typename T>
template <typename Trans>
void String<T>::modify(const Trans& t) {
    for (auto& ch : data) ch = t(ch);
}

template <typename T>
template <typename Trans>
String<T> String<T>::transformed(const Trans& t) const {
    String result;
    for (auto& ch : data) result.data.push_back(t(ch));
    return result;
}

// Ввід/вивід для char
inline std::ostream& operator<<(std::ostream& os, const String<char>& str) {
    for (char ch : str.data) os << ch;
    return os;
}

inline std::istream& operator>>(std::istream& is, String<char>& str) {
    std::string temp;
    std::getline(is, temp); // підтримка пробілів
    str = String<char>(temp.c_str());
    return is;
}
