#include <cstdint>
#include <string>
#include "obfustring/obfustring.hxx"

using namespace obfustring;


std::string EncryptedStringBase::Decrypt(const uint8_t* data, std::size_t size,
                                         const uint8_t* key,  std::size_t keyLen)
{
    //read through volatile pointers so the optimizer cannot see the key and
    //ciphertext as compile-time constants and fold the result back to plaintext
    const volatile uint8_t* vData = data;
    const volatile uint8_t* vKey  = key;

    std::string result;
    result.reserve(size);
    for (std::size_t i = 0; i < size; ++i)
    {
        result += static_cast<char>(vData[i] ^ vKey[i % keyLen]);
    }
    return result;
}
