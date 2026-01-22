#include "Security.hpp"

#include <chrono>
#include <cctype>
#include <iostream>

std::mt19937 dg::security::make_prng_engine()
{
    auto time_seed = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    std::random_device entropy;
    return std::mt19937 { entropy() ^ static_cast<std::mt19937::result_type>(time_seed) };
}

std::string dg::security::read_password(bool show_first_character_hint)
{
    std::string password; char key;
    while(key = getch())
    {
        if(key == '\n' || key == '\r') {
            if(show_first_character_hint && password.size() > 1)
                std::cout << "\b*";
            break;
        }
        else if(std::isprint(key))
        {
            password.push_back(key);
            if(show_first_character_hint && password.size() > 1)
                std::cout << "\b*";
            std::cout << (show_first_character_hint ? key : '*');
        }
        else if(key == '\b')
        {
            if(not password.empty()) {
                password.pop_back();
                std::cout << "\b \b";
            }
        }
    }
    return password;
}

std::string dg::security::generate_captcha(std::size_t length)
{
    auto engine = dg::security::make_prng_engine();

    std::string captcha;
    std::uniform_int_distribution<std::size_t> distribution { 0ULL, captcha_letters.size() - 1 };
    while (captcha.length() < length)
        captcha.push_back(captcha_letters[distribution(engine)]);
    return captcha;
}

std::string dg::security::generate_RLOC()
{
    auto engine = dg::security::make_prng_engine();

    std::string rloc;
    std::uniform_int_distribution<std::size_t> distribution { 0ULL, alnum_letters.size() - 1 };
    while (rloc.length() < 6) rloc.push_back(alnum_letters[distribution(engine)]);
    return rloc;
}
