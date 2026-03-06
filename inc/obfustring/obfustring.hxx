#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace obfustring
{

//─── base class ───────────────────────────────────────────────────────────────
//decryption logic only - no pointers stored, no UB from member init order
class EncryptedStringBase
{
public:
    //takes the encrypted bytes and key by pointer/length at call time,
    //both are already fully constructed by the time Decrypt() is called
    static std::string Decrypt(const uint8_t* data, std::size_t size,
                               const uint8_t* key,  std::size_t keyLen);
};

//─── storage subclass (shared by both variants) ───────────────────────────────
//owns the encrypted byte array and key; N = ciphertext length, KN = key length
template<std::size_t N, std::size_t KN>
class EncryptedString : public EncryptedStringBase
{
public:
    constexpr EncryptedString(const std::array<uint8_t, N>&  ciphertext,
                              const std::array<uint8_t, KN>& key)
        : _encrypted(ciphertext), _key(key)
    {
    }

    std::string Decrypt() const
    {
        return EncryptedStringBase::Decrypt(_encrypted.data(), N,
                                            _key.data(), KN);
    }

private:
    std::array<uint8_t, N>  _encrypted;
    std::array<uint8_t, KN> _key;
};

//─── auto key (derived from __TIME__ / __DATE__) ─────────────────────────────
namespace detail
{
    static constexpr std::size_t kAutoKeyLen = 13;
    static constexpr std::array<uint8_t, kAutoKeyLen> kAutoKey =
    {{
        static_cast<uint8_t>(__TIME__[0] ^ __DATE__[0]),
        static_cast<uint8_t>(__TIME__[1] ^ __DATE__[1]),
        static_cast<uint8_t>(__TIME__[2] ^ __DATE__[2]),
        static_cast<uint8_t>(__TIME__[3] ^ __DATE__[3]),
        static_cast<uint8_t>(__TIME__[4] ^ __DATE__[4]),
        static_cast<uint8_t>(__TIME__[5] ^ __DATE__[5]),
        static_cast<uint8_t>(__TIME__[6] ^ __DATE__[6]),
        static_cast<uint8_t>(__TIME__[7] ^ __DATE__[0]),
        static_cast<uint8_t>(__TIME__[0] ^ __DATE__[7]),
        static_cast<uint8_t>(__TIME__[1] ^ __DATE__[8]),
        static_cast<uint8_t>(__TIME__[2] ^ __DATE__[6]),
        static_cast<uint8_t>(__TIME__[6] ^ __DATE__[3]),
        static_cast<uint8_t>(__TIME__[7] ^ __DATE__[5]),
    }};

    template<std::size_t KN>
    constexpr uint8_t EncryptChar(char c, std::size_t idx,
                                  const std::array<uint8_t, KN>& key)
    {
        return static_cast<uint8_t>(c) ^ key[idx % KN];
    }

    template<std::size_t N, std::size_t KN, std::size_t... Is>
    constexpr std::array<uint8_t, N - 1>
    MakeEncryptedArray(const char (&str)[N],
                       const std::array<uint8_t, KN>& key,
                       std::index_sequence<Is...>)
    {
        return {{ EncryptChar(str[Is], Is, key)... }};
    }

    template<std::size_t KN, std::size_t... Ks>
    constexpr std::array<uint8_t, KN - 1>
    MakeKeyArray(const char (&rawKey)[KN], std::index_sequence<Ks...>)
    {
        return {{ static_cast<uint8_t>(rawKey[Ks])... }};
    }
} //namespace detail

} //namespace obfustring

//─── convenience macros ───────────────────────────────────────────────────────
//the encrypted byte array and key are marked constexpr so the compiler is
//required to evaluate them at compile time - they land in .rodata as ciphertext.
//the EncryptedString object itself is constructed at runtime from those arrays,
//sidestepping the self-referential pointer issue that prevented the whole object
//from being constexpr. volatile reads in Decrypt() then block the optimizer
//from folding the result back to plaintext.
#ifdef OBFUSTRING_ENABLE_MACROS
#define ESTR(s)                                                                     \
    ([&]()                                                                          \
    {                                                                               \
        static constexpr auto _arr =                                                \
            ::obfustring::detail::MakeEncryptedArray(                               \
                s, ::obfustring::detail::kAutoKey,                                  \
                std::make_index_sequence<sizeof(s) - 1>{});                         \
        ::obfustring::EncryptedString<sizeof(s) - 1,                                \
                                      ::obfustring::detail::kAutoKeyLen> _e(        \
            _arr, ::obfustring::detail::kAutoKey);                                  \
        return _e.Decrypt();                                                        \
    }())

#define ESTRK(s, k)                                                                 \
    ([&]()                                                                          \
    {                                                                               \
        static constexpr auto _key =                                                \
            ::obfustring::detail::MakeKeyArray(                                     \
                k, std::make_index_sequence<sizeof(k) - 1>{});                      \
        static constexpr auto _arr =                                                \
            ::obfustring::detail::MakeEncryptedArray(                               \
                s, _key,                                                            \
                std::make_index_sequence<sizeof(s) - 1>{});                         \
        ::obfustring::EncryptedString<sizeof(s) - 1, sizeof(k) - 1> _e(_arr, _key);\
        return _e.Decrypt();                                                        \
    }())
#endif