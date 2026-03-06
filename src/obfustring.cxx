#include <cstdint>
#include <string>
#include "obfustring/obfustring.hxx"

using namespace obfustring;

std::string EncryptedStringBase::Decrypt() const
{
    std::string result;
    result.reserve(_size);
    for (std::size_t i = 0; i < _size; ++i)
    {
        result += static_cast<char>(_data[i] ^ _key[i % _keyLen]);
    }

    return result;
}