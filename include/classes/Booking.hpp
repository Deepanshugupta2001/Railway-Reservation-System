#ifndef DG_BOOKING_HPP_INCLUDED
#define DG_BOOKING_HPP_INCLUDED

#include <string>
#include <vector>
#include "Train.hpp"
#include "Passenger.hpp"

#include "../Utils/Security.hpp"

namespace dg::railways
{
    struct Booking
    {
        std::string RLOC, origin, destination, departure_date;
        std::vector<Passenger> passengers;
        Train train;

        Booking() : RLOC(dg::security::generate_RLOC()) {  }

        void display();
        void track();
    };

    std::istream& get_booking(std::istream& stream, Booking& booking);
    std::ostream& put_booking(std::ostream& stream, const Booking& booking);
}

#endif // DG_BOOKING_HPP_INCLUDED