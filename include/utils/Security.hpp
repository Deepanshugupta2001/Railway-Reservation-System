#ifndef DG_SECURITY_HPP_INCLUDED
#define DG_SECURITY_HPP_INCLUDED

#include <string>
#include <random>
#include <string_view>

#include <conio.h>

namespace dg::security
{
    std::mt19937 make_prng_engine();

    constexpr inline std::string_view captcha_letters {
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz1234567890!@#$%^&*+~/*"
    }, alnum_letters { "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890" };

    std::string read_password(bool show_first_character_hint = false);
    std::string generate_captcha(std::size_t length = 7);

    std::string generate_RLOC();
}

#endif // DG_SECURITY_HPP_INCLUDED