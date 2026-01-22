#include "User.hpp"
#include "../utils/Utilities.hpp"

#include <fstream>
#include <iostream>
#include <filesystem>

namespace dg
{
    std::ostream& operator << (std::ostream& os, const dg::Address& address)
    {
        os << address.line_1 << "\n";
        os << address.line_2 << "\n";
        os << address.street << ", " << address.area << ", " << "\n";
        os << address.city << ", " << address.state << ", " << address.country << " - " << address.pin_code;
        return os;
    }

    std::ostream& operator << (std::ostream& os, const dg::User& user)
    {
        os << user.user_id << " : " << user.password << "\n";
        os << "> Personal Details: \n";
        os << "\tName               : " << user.name() << "\n";
        os << "\tGender             : " << user.gender << "\n";
        os << "\tDate of Birth      : " << user.date_of_birth << "\n";
        os << "\tE-Mail Address     : " << user.email << "\n";
        os << "\tPhone Number       : " << user.phone << "\n";
        os << "\tOccupation         : " << user.occupation << "\n";
        os << "\tNationality        : " << user.nationality << "\n";
        os << "\tLanguage Preference: " << user.language << "\n";
        os << "\tMarried?           : " << (user.is_married ? "Yes" : "No") << "\n";
        os << "> Security Choices: \n";
        os << "\tSecurity Question: " << user.security_question << "\n";
        os << "\tSecurity Answer  : " << user.security_answer << "\n";
        os << "> Address       : \n" << user.address;
        return os;
    }
}

std::string dg::User::name() const noexcept
{
    std::string name_str = first_name;
    if(not middle_name.empty()) name_str += " " + middle_name;
    if(not last_name.empty()) name_str += " " + last_name;
    return name_str;
}

void dg::User::add_booking(std::string_view root_path, const railways::Booking& booking)
{
    auto user_dir = std::filesystem::path { root_path } / user_id;
    if(!std::filesystem::exists(user_dir))
        std::filesystem::create_directory(user_dir);
    std::ofstream booking_file { (user_dir / (booking.RLOC + ".bin")).c_str(), std::ios::binary };
    dg::railways::put_booking(booking_file, booking);
}
std::vector<dg::railways::Booking> dg::User::get_bookings(std::string_view root_path) const
{
    std::vector<dg::railways::Booking> bookings; dg::railways::Booking booking;
    auto user_dir = std::filesystem::path { root_path } / user_id;
    if(not std::filesystem::exists(user_dir)) return {};
    for(const auto& entry : std::filesystem::directory_iterator(user_dir))
    {
        std::ifstream file { entry.path().c_str(), std::ios::binary };
        dg::railways::get_booking(file, booking); bookings.push_back(booking);
        booking.passengers.clear();
    }
    return bookings;
}

std::istream& dg::get_address(std::istream& stream, dg::Address& address)
{
    dg::utils::get_string(stream, address.line_1);
    dg::utils::get_string(stream, address.line_2);
    dg::utils::get_string(stream, address.street);
    dg::utils::get_string(stream, address.area);
    dg::utils::get_string(stream, address.city);
    dg::utils::get_string(stream, address.state);
    dg::utils::get_string(stream, address.country);
    stream.read(reinterpret_cast<char*>(&address.pin_code), sizeof(address.pin_code));
    return stream;
}

std::ostream& dg::put_address(std::ostream& stream, const dg::Address& address)
{
    dg::utils::put_string(stream, address.line_1);
    dg::utils::put_string(stream, address.line_2);
    dg::utils::put_string(stream, address.street);
    dg::utils::put_string(stream, address.area);
    dg::utils::put_string(stream, address.city);
    dg::utils::put_string(stream, address.state);
    dg::utils::put_string(stream, address.country);
    stream.write(reinterpret_cast<const char*>(&address.pin_code), sizeof(address.pin_code));
    return stream;
}

std::istream& dg::get_user(std::istream& stream, User& user)
{
    dg::utils::get_string(stream, user.user_id);
    dg::utils::get_string(stream, user.first_name);
    dg::utils::get_string(stream, user.middle_name);
    dg::utils::get_string(stream, user.last_name);
    dg::utils::get_string(stream, user.password);
    dg::utils::get_string(stream, user.gender);
    dg::utils::get_string(stream, user.date_of_birth);
    dg::utils::get_string(stream, user.phone);
    dg::utils::get_string(stream, user.email);
    dg::utils::get_string(stream, user.occupation);
    dg::utils::get_string(stream, user.nationality);
    dg::utils::get_string(stream, user.security_question);
    dg::utils::get_string(stream, user.security_answer);
    dg::utils::get_string(stream, user.language);
    stream.read(reinterpret_cast<char*>(&user.is_married), sizeof(user.is_married));
    return dg::get_address(stream, user.address);
}

std::ostream& dg::put_user(std::ostream& stream, const User& user)
{
    dg::utils::put_string(stream, user.user_id);
    dg::utils::put_string(stream, user.first_name);
    dg::utils::put_string(stream, user.middle_name);
    dg::utils::put_string(stream, user.last_name);
    dg::utils::put_string(stream, user.password);
    dg::utils::put_string(stream, user.gender);
    dg::utils::put_string(stream, user.date_of_birth);
    dg::utils::put_string(stream, user.phone);
    dg::utils::put_string(stream, user.email);
    dg::utils::put_string(stream, user.occupation);
    dg::utils::put_string(stream, user.nationality);
    dg::utils::put_string(stream, user.security_question);
    dg::utils::put_string(stream, user.security_answer);
    dg::utils::put_string(stream, user.language);
    stream.write(reinterpret_cast<const char*>(&user.is_married), sizeof(user.is_married));
    return dg::put_address(stream, user.address);
}