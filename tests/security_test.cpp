#include "../include/utils/Security.hpp"
#include "../include/utils/Console.hpp"
#include<iostream>
int main()
{
    auto captcha = dg::security::generate_captcha();
    std::cout << "Captcha for this session: \n\n";
    dg::console::textbox(captcha);
    std::cout << "\n\n";
    std::cout << "To verify your identity, kindly enter the characters in the box above.\n\n";

    std::cout << "Type the captcha        : ";
    auto response = dg::security::read_password(true);
    std::cout << "\n";

    std::cout << "Your response           : < " << response << " >\n\n";

    if(captcha == response)
        std::cout << "Captcha validation successful. You may now proceed.\n";
    else
        std::cout << "Captcha validation failed. Perhaps you're a robot?\n";
}
