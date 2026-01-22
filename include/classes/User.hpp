#ifndef DG_APPLICATION_USER_HPP_INCLUDED
#define DG_APPLICATION_USER_HPP_INCLUDED

#include <string>
#include <vector>
#include <istream>
#include <ostream>
#include <string_view>
#include "Booking.hpp"

namespace dg
{
    struct Address
    {
        std::string line_1, line_2, street, area, city, state, country;
        unsigned int pin_code;

        friend std::ostream& operator<<(std::ostream& os, const Address& address);
    };

    struct User
    {
        static constexpr std::string_view security_questions[] = {
            "What is your pet's name?",
            "Who is your favorite actor/actress?",
            "What was the name of your first school?",
            "Name of someone very special in your life?"
        };

        std::string user_id, first_name, middle_name, last_name, password,
            gender, date_of_birth, phone, email, occupation, nationality,
            security_question, security_answer, language;
        bool is_married; Address address;

        std::string name() const noexcept;

        void add_booking(std::string_view root_path, const railways::Booking& booking);
        std::vector<railways::Booking> get_bookings(std::string_view root_path) const;

        friend std::ostream& operator<<(std::ostream& os, const User& user);
    };

    std::istream& get_address(std::istream& stream, Address& address);
    std::ostream& put_address(std::ostream& stream, const Address& address);

    std::istream& get_user(std::istream& stream, User& user);
    std::ostream& put_user(std::ostream& stream, const User& user);
}

#endif // DG_APPLICATION_USER_HPP_INCLUDED