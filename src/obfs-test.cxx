#include <cstdlib>
#include <iostream>
#include <string>
#define OBFUSTRING_ENABLE_MACROS
#include <obfustring/obfustring.hxx>

int main(void)
{
    std::string unenc = "This string is unencrypted. Spaghetti.";
    auto enc = ESTR("This string is encrypted. Meatballs.");
    std::string mix = "This half is unencrypted, (Oregano)" + ESTR("and this half is. Parmesan.");

    std::cout << unenc << std::endl << enc << std::endl << mix << std::endl;

    std::cout << ESTR("Searching for delicious phrases in executable data. You should only see Spaghetti and Oregano.") << std::endl;

    auto ret = std::system(ESTR("strings obfs-test | grep Spaghetti").c_str());
    ret = std::system(ESTR("strings obfs-test | grep Meatballs").c_str());
    ret = std::system(ESTR("strings obfs-test | grep Oregano").c_str());
    ret = std::system(ESTR("strings obfs-test | grep Parmesan").c_str());
    (void)ret;

    return 0;
}