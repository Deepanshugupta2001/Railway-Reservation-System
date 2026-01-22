#ifndef DG_UTILITIES_HPP_INCLUDED
#define DG_UTILITIES_HPP_INCLUDED

#include <string>
#include <istream>
#include <ostream>
#include <string_view>

namespace dg::utils
{
    std::string tolower(std::string_view src);
    std::string toupper(std::string_view src);
    std::string totitle(std::string_view src);

    std::istream& get_string(std::istream& os, std::string& s);
    std::ostream& put_string(std::ostream& os, const std::string& s);
}

#endif // DG_UTILITIES_HPP_INCLUDED