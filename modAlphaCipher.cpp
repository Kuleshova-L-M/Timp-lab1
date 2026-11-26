#include "modAlphaCipher.h"

namespace {
const std::wstring UPPER = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const std::wstring LOWER = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

bool isUpperRussian(wchar_t c) { return UPPER.find(c) != std::wstring::npos; }
bool isLowerRussian(wchar_t c) { return LOWER.find(c) != std::wstring::npos; }
wchar_t toUpperRussian(wchar_t c) {
    size_t pos = LOWER.find(c);
    return (pos == std::wstring::npos) ? c : UPPER[pos];
}
}
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) const {
    if (s.empty())
        throw cipher_error("Empty key");

    std::wstring tmp;
    for (wchar_t c : s) {
        if (isLowerRussian(c))
            tmp.push_back(toUpperRussian(c));
        else if (isUpperRussian(c))
            tmp.push_back(c);
        else
            throw cipher_error("Invalid key: only Russian letters are allowed");
    }

    if (tmp.empty())
        throw cipher_error("Empty key");

    // ИЗМЕНЕНО: одинаковые буквы считаем вырожденным ключом только для длины > 1,
    // чтобы однобуквенный ключ L"В" не падал
    if (tmp.size() > 1) {
        bool weak = true;
        for (size_t i = 1; i < tmp.size(); ++i) {
            if (tmp[i] != tmp[0]) {
                weak = false;
                break;
            }
        }
        if (weak)
            throw cipher_error("Weak key");
    }

    // ИЗМЕНЕНО: проверка на ключ с преобладанием 'А' (нулевой сдвиг)
    int zeroShifts = 0;
    for (wchar_t c : tmp) {
        if (c == L'А') {
            ++zeroShifts;
        }
    }
    if (zeroShifts * 2 > static_cast<int>(tmp.size())) {
        throw cipher_error("Weak key");
    }

    return tmp;
}

std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) const {
    std::wstring tmp;
    for (wchar_t c : s) {
        if (isLowerRussian(c))
            tmp.push_back(toUpperRussian(c));
        else if (isUpperRussian(c))
            tmp.push_back(c);
    }
    if (tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) const {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    for (wchar_t c : s) {
        if (!isUpperRussian(c))
            throw cipher_error("Invalid cipher text: only uppercase Russian letters are allowed");
    }
    return s;
}

modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (size_t i = 0; i < numAlpha.size(); ++i) {
        alphaNum[numAlpha[i]] = static_cast<int>(i);
    }
    key = convert(getValidKey(skey));
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    int n = static_cast<int>(alphaNum.size());

    for (size_t i = 0; i < work.size(); ++i) {
        work[i] = (work[i] + key[i % key.size()]) % n;
    }
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    int n = static_cast<int>(alphaNum.size());

    for (size_t i = 0; i < work.size(); ++i) {
        work[i] = (work[i] + n - key[i % key.size()]) % n;
    }
    return convert(work);
}

std::vector<int> modAlphaCipher::convert(const std::wstring& s) const {
    std::vector<int> result;
    result.reserve(s.size());
    for (wchar_t c : s) {
        auto it = alphaNum.find(c);
        if (it == alphaNum.end())
            throw cipher_error("Invalid character in text");
        result.push_back(it->second);
    }
    return result;
}

std::wstring modAlphaCipher::convert(const std::vector<int>& v) const {
    std::wstring result;
    result.reserve(v.size());
    for (int i : v) {
        if (i < 0 || i >= static_cast<int>(numAlpha.size()))
            throw cipher_error("Invalid character code");
        result.push_back(numAlpha[i]);
    }
    return result;
}
