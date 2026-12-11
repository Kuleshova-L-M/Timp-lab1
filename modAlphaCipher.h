/**
 * @file modAlphaCipher.h
 * @brief Заголовочный файл модуля шифрования русскоязычных сообщений методом Гронсфельда
 * @details Содержит объявление класса исключения cipher_error и класса modAlphaCipher,
 *          работающего со строками широких символов std::wstring и русским алфавитом.
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept> // Для std::invalid_argument

/**
 * @brief Класс-исключение для модуля шифрования
 * @details Наследуется от std::invalid_argument и возбуждается при ошибках
 *          валидации ключа, открытого текста или зашифрованного текста.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения от строки std::string
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор исключения от C-строки
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Шифрование методом Гронсфельда для русского алфавита
 * @details Ключ задаётся в конструкторе. Для зашифрования и расшифрования
 *          используются методы encrypt и decrypt.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит по порядку
    std::map<wchar_t, int> alphaNum; ///< Ассоциативный массив «символ — номер»
    std::vector<int> key; ///< Ключ в виде числового вектора

    /**
     * @brief Проверка и нормализация ключа
     * @param [in] s Исходный ключ
     * @return Ключ в верхнем регистре
     * @throw cipher_error Если ключ пуст, содержит недопустимые символы или вырожден
     */
    std::wstring getValidKey(const std::wstring& s) const;

    /**
     * @brief Проверка и нормализация открытого текста
     * @param [in] s Исходный открытый текст
     * @return Строка из прописных букв русского алфавита
     * @throw cipher_error Если после фильтрации открытый текст пуст
     */
    std::wstring getValidOpenText(const std::wstring& s) const;

    /**
     * @brief Проверка зашифрованного текста
     * @param [in] s Зашифрованный текст
     * @return Проверенный шифротекст
     * @throw cipher_error Если шифротекст пуст или содержит недопустимые символы
     */
    std::wstring getValidCipherText(const std::wstring& s) const;

    /**
     * @brief Преобразование строки в числовой вектор
     * @param [in] s Строка символов алфавита
     * @return Вектор числовых индексов символов
     */
    std::vector<int> convert(const std::wstring& s) const;

    /**
     * @brief Преобразование числового вектора в строку
     * @param [in] v Вектор числовых индексов символов
     * @return Строка, составленная из символов алфавита
     */
    std::wstring convert(const std::vector<int>& v) const;

public:
    modAlphaCipher() = delete; ///< Запрет конструктора без параметров

    /**
     * @brief Конструктор для установки ключа
     * @param [in] skey Строка ключа
     * @throw cipher_error Если ключ некорректен
     */
    modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифрование открытого текста
     * @param [in] open_text Открытый текст
     * @return Зашифрованная строка
     * @throw cipher_error Если открытый текст некорректен
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифрование шифротекста
     * @param [in] cipher_text Зашифрованный текст
     * @return Расшифрованная строка
     * @throw cipher_error Если шифротекст некорректен
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
