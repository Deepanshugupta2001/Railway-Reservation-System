#include "Console.hpp"

#include <string>
#include <iostream>

void dg::console::textbox(std::string_view string, std::size_t left_margin)
{
    const auto length = string.size() + 2;
    const auto margin_str = std::string(left_margin, ' ');
    std::string bar_str;
    for (size_t i = 0; i < length; ++i) bar_str += "─";

    std::cout << margin_str << "┌"  << bar_str <<  "┐\n";
    std::cout << margin_str << "│ " << string  << " │\n";
    std::cout << margin_str << "└"  << bar_str <<  "┘";
}