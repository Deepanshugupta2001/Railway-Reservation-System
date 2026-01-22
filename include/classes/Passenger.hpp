#ifndef DG_PASSENGER_HPP_INCLUDED
#define DG_PASSENGER_HPP_INCLUDED

#include <array>
#include <string>
#include <string_view>

namespace dg::railways
{
    struct Passenger
    {
        std::string name, coach, seat, gender, food;
    };

    std::istream& get_passenger(std::istream& stream, Passenger& passenger);
    std::ostream& put_passenger(std::ostream& stream, const Passenger& passenger);

    const std::array<std::string_view, 14> food_choices = {
        "Vegetarian Thali",
        "Non-Vegetarian Thali",
        "Veg. Pizza",
        "Non-Veg. Pizza",
        "Veg. Pasta",
        "Non-Veg. Pasta",
        "Veg. Burger",
        "Non-Veg. Burger",
        "Chilli Potato",
        "Samosa",
        "Veg. Momos",
        "Non-Veg. Momos",
        "Veg. Noodles",
        "Veg. Patties",
    };
}

#endif // DG_PASSENGER_HPP_INCLUDED