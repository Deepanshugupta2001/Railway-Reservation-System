#include "../include/classes/Booking.hpp"
#include "../include/classes/Train.hpp"

#include <ctime>
#include <iostream>

int main(int argc, char** argv)
{
    auto tt = time(NULL);

    std::string str(11ULL, '\0');
    strftime(str.data(), 11, "%d/%m/%Y", localtime(&tt));

    std::cout << "Current Date: " << str << "\n";

    dg::railways::Booking booking;
    booking.departure_date = str;
    booking.train = dg::railways::find_train_by_number(std::stoi(argv[1])).value();

    booking.passengers.push_back({
        "ABC", "LOWER", "", "", "Veg"
    });

    booking.passengers.push_back({
        "DEF", "LOWER", "", "", "Non-Veg"
    });

    booking.passengers.push_back({
        "EFG", "LOWER", "", "", "Veg"
    });

    booking.track();
}