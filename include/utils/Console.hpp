#ifndef DG_CONSOLE_HPP_INCLUDED
#define DG_CONSOLE_HPP_INCLUDED

#include <string_view>

namespace dg::console
{
    void textbox(std::string_view string, std::size_t left_margin = 4);
}

#endif // DG_CONSOLE_HPP_INCLUDED