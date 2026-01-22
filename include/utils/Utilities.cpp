#include "Utilities.hpp"

#include <locale>
#include <algorithm>

// std::string dg::utils::tolower(std::string_view src)
// {
//     std::string dest;
//     std::transform(
//         src.begin(), src.end(),
//         std::back_inserter(dest),
//         [] (char c) { return std::tolower(c); }
//     );
//     return dest;
// }

// std::string dg::utils::toupper(std::string_view src)
// {
//     std::string dest;
//     std::transform(
//         src.begin(), src.end(),
//         std::back_inserter(dest),
//         [] (char c) { return std::toupper(c); }
//     );
//     return dest;
// }

// std::string dg::utils::totitle(std::string_view src)
// {
//     std::string dest; size_t ref_pos = 0;
//     std::transform(
//         src.begin(), src.end(),
//         std::back_inserter(dest),
//         [&ref_pos, &src] (char c) {
//             ref_pos++;
//             if(ref_pos == 1
//                 || src[ref_pos-2] == ' '
//                 || src[ref_pos-2] == '.'
//                 || src[ref_pos-2] == '!'
//                 || src[ref_pos-2] == '?')
//                 return std::toupper(c);
//             else return std::tolower(c);
//         }
//     );
//     return dest;
// }

#include <iostream>

std::istream& dg::utils::get_string(std::istream& stream, std::string& s)
{
    if(!stream) return stream;
    std::size_t size; stream.read(reinterpret_cast<char*>(&size), sizeof(size));
    if(!stream) return stream;
    if(size > 0) { s.resize(size); stream.read(s.data(), size); }
    return stream;
}

std::ostream& dg::utils::put_string(std::ostream& stream, const std::string& s)
{
    std::size_t size = s.size();
    stream.write(reinterpret_cast<const char*>(&size), sizeof(size));
    stream.write(s.c_str(), size);
    return stream;
}