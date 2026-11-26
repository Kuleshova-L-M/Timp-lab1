#include <UnitTest++/UnitTest++.h>
#include <locale>
#include "modAlphaCipher.h"

namespace {
void initLocale() {
    static bool initialized = false;
    if (!initialized) {
        std::setlocale(LC_ALL, "");
        std::locale::global(std::locale(""));
        initialized = true;
    }
}
}

// ТЕСТЫ ДЛЯ КЛЮЧА
SUITE(KeyTest)
{
    TEST(ValidKey) {
        initLocale();
        CHECK(L"СБНСБ" == modAlphaCipher(L"СБН").encrypt(L"ААААА")); // ПРАВИЛЬНЫЙ КЛЮЧ
    }
    TEST(LongKey) {
        initLocale();
        CHECK(L"КНГМА" == modAlphaCipher(L"КНГМАРФ").encrypt(L"ААААА")); // КЛЮЧ ДЛИНЬШЕ СЛОВА
    }
    TEST(LowCaseKey) {
        initLocale();
        CHECK(L"ВСФВС" == modAlphaCipher(L"всф").encrypt(L"ААААА")); // КЛЮЧ ИЗ СТРОЧНЫХ БУКВ
    }
    TEST(DigitsInKey) {
        initLocale();
        CHECK_THROW(modAlphaCipher cp(L"Б1"), cipher_error); // КЛЮЧ СОДЕРЖИТ ЦИФРЫ
    }
    TEST(PunctuationInKey) {
        initLocale();
        CHECK_THROW(modAlphaCipher cp(L"Б,М"), cipher_error); // КЛЮЧ СОДЕРЖИТ ЗАПЯТЫЕ
    }
    TEST(WhitespaceInKey) {
        initLocale();
        CHECK_THROW(modAlphaCipher cp(L"Б М"), cipher_error); // КЛЮЧ СОДЕРЖИТ ПРОБЕЛ
    }
    TEST(EmptyKey) {
        initLocale();
        CHECK_THROW(modAlphaCipher cp(L""), cipher_error); // КЛЮЧ ПУСТОЕ ЗНАЧЕНИЕ
    }
    TEST(WeakKey) {
        initLocale();
        CHECK_THROW(modAlphaCipher cp(L"ААА"), cipher_error); // ВЫРОЖДЕННЫЙ КЛЮЧ
    }
}

struct KeyB_fixture {
    modAlphaCipher* p;
    KeyB_fixture() {
        initLocale();
        p = new modAlphaCipher(L"В");
    }
    ~KeyB_fixture() {
        delete p;
    }
};

SUITE(EncryptTest)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK(L"СТЖЁНРИЖПКЖЁНБСТРДЖТМК" ==
              p->encrypt(L"ПРЕДЛОЖЕНИЕДЛЯПРОВЕРКИ"));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK(L"СТЖЁНРИЖПКЖЁНБСТРДЖТМК" ==
              p->encrypt(L"предложениедляпроверки"));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithWhitspaceAndPunct) {
        CHECK(L"СТЖЁНРИЖПКЖЁНБСТРДЖТМК" ==
              p->encrypt(L"ПРЕДЛОЖЕНИЕ ДЛЯ ПРОВЕРКИ !!!"));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithNumbers) {
        CHECK(L"СТЖЁНРИЖПКЖЁНБСТРДЖТМК" ==
              p->encrypt(L"ПРЕДЛОЖЕНИЕ ДЛЯ ПРОВЕРКИ 111"));
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, NoAlphaString) {
        CHECK_THROW(p->encrypt(L"1234+8765=9999"), cipher_error);
    }
    TEST(MaxShiftKey) {
        initLocale();
        CHECK(L"АБХФЬЯЧХЮЩХФЬПАБЯТХБЫЩВФБДУЩЭЫЬОЗХЭ" ==
              modAlphaCipher(L"Р").encrypt(L"ПРЕДЛОЖЕНИЕДЛЯПРОВЕРКИСДРУГИМКЛЮЧЕМ"));
    }
}

SUITE(DecryptText)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK(L"ПРЕДЛОЖЕНИЕДЛЯПРОВЕРКИ" ==
              p->decrypt(L"СТЖЁНРИЖПКЖЁНБСТРДЖТМК"));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_THROW(p->decrypt(L"укеЫВАПРОЛЧСМИТЬБЮ"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, WhitespaceString) {
        CHECK_THROW(p->decrypt(L"ЙЦУ ЫВАПРГ АМИТОГ"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, DigitsString) {
        CHECK_THROW(p->decrypt(L"ЙЦУКЕ456НГШЩ"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, PunctString) {
        CHECK_THROW(p->decrypt(L"ЙЦУВА,ЙЦВАП"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    TEST(MaxShiftKey) {
        initLocale();
        CHECK(L"ПРЕДЛОЖЕНИЕДЛЯПРОВЕРКИСДРУГИМКЛЮЧЕМ" ==
              modAlphaCipher(L"Р").decrypt(L"АБХФЬЯЧХЮЩХФЬПАБЯТХБЫЩВФБДУЩЭЫЬОЗХЭ"));
    }
}

int main() {
    return UnitTest::RunAllTests();
}
