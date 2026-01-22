#include "Passenger.hpp"

#include "../Utils/Utilities.hpp"

std::istream& dg::railways::get_passenger(std::istream& stream, dg::railways::Passenger& passenger)
{
    dg::utils::get_string(stream, passenger.name);
    dg::utils::get_string(stream, passenger.coach);
    dg::utils::get_string(stream, passenger.seat);
    dg::utils::get_string(stream, passenger.gender);
    dg::utils::get_string(stream, passenger.food);
    return stream;
}
std::ostream& dg::railways::put_passenger(std::ostream& stream, const dg::railways::Passenger& passenger)
{
    dg::utils::put_string(stream, passenger.name);
    dg::utils::put_string(stream, passenger.coach);
    dg::utils::put_string(stream, passenger.seat);
    dg::utils::put_string(stream, passenger.gender);
    dg::utils::put_string(stream, passenger.food);
    return stream;
}