#include "Train.hpp"

#include <iomanip>
#include <iostream>
#include <algorithm>

#include "../utils/Utilities.hpp"

using namespace dg::railways;

auto with_reverse_trains(const std::vector<Train>& trains)
{
    std::vector<Train> reverse_trains, all_trains;
    for(const auto& train : trains)
    {
        all_trains.push_back(train);
        std::size_t departure = (train.off_time + 100) % 2400;
        all_trains.push_back(Train {
            train.number + 1, train.name, train.off_point, train.board_point,
            departure, (departure + train.duration()) % 2400,
            train.number_of_stops, train.fare_details
        });
    }

    return all_trains;
}

std::vector<Train> trains = {
    {
        42069, "Rajdhani Express", "Delhi", "Mumbai",
        900, 500, 20, { 1600, 40, 45, 100, 200 }
    },
    {
        42071, "Duronto Express", "Delhi", "Mumbai",
        1000, 700, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42073, "Garib Rath Express", "Delhi", "Mumbai",
        1200, 900, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42075, "Mumbai Mail", "Delhi", "Mumbai",
        1400, 1200, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42077, "Sampark Kranti Express", "Delhi", "Mumbai",
        1500, 1300, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42079, "Delhi-Pune Rajdhani Express", "Delhi", "Mumbai",
        1430, 1230, 20, { 1600, 40, 45, 100, 200 }
    },
    {
        42081, "Uttranchal Express", "Delhi", "Mumbai",
        1600, 1400, 20, { 1500, 40, 0, 90, 200}
    },
    {
        42083, "Delhi-Pune Duronto Express", "Delhi", "Mumbai",
        1700, 1400, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42085, "Delhi-Pune Garib Rath Express", "Delhi", "Mumbai",
        1800, 1500, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42087, "Superfast Express", "Delhi", "Mumbai",
        1900, 1600, 20, { 1550, 40, 45, 95, 190 }
    },
    {
        42089, "Rajdhani Express", "Delhi", "Chennai",
        1000, 2000, 36, { 2500, 80, 90, 150, 250 }
    },
    {
        42091, "Duronto Express", "Delhi", "Chennai",
        900, 2100, 36, { 2450, 80, 90, 150, 250 }
    },
    {
        42093, " Garib Rath Express", "Delhi", "Chennai",
        800, 2030, 36, { 2450, 80, 90, 150, 250 }
    },
    {
        42095, "Tamil Nadu Express", "Delhi", "Chennai",
        2030, 900, 36, { 2300, 80, 0, 120, 250 }
    },
    {
        42097, "Sampark Kranti Express", "Delhi", "Chennai",
        1100, 2200, 36, { 2450, 80, 90, 150, 250 }
    },
    {
        42099, "G T Express", "Delhi", "Chennai",
        1100, 2300, 36, { 2300, 80, 0, 120, 250 }
    },
    {
        43011, "Chennai mail", "Delhi", "Chennai",
        1030, 2130, 36, { 2450, 80, 90, 150, 250 }
    },
    {
        43013, "Superfast Express", "Delhi", "Chennai",
        1130, 2230, 36, { 2450, 80, 90, 150, 250 }
    },
    {
        43015, "Rajdhani Express", "Delhi", "Ahmedabad",
        2100, 1100, 15, { 1400, 30, 40, 70, 150}
    },
    {
        43017, "Duronto Express", "Delhi", "Ahmedabad",
        1900, 1000, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43019, "Garib Rath Express", "Delhi", "Ahmedabad",
        1800, 900, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43021, "Sampark Kranti Express", "Delhi", "Ahmedabad",
        1830, 930, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43023, "Superfast Express", "Delhi", "Ahmedabad",
        1845, 945, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43025, "Porbander Express", "Delhi", "Ahmedabad",
        1700, 1015, 15, { 1350, 30, 0, 55, 150}
    },
    {
        43027, "Jamnagar Express", "Delhi", "Ahmedabad",
        1730, 1115, 15, { 1350, 30, 0, 55, 150}
    },
    {
        43029,"Ahmedabad Mail", "Delhi", "Ahmedabad",
        1745, 1030, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43031, "Ashram Express", "Delhi", "Ahmedabad",
        1645, 930, 15, { 1350, 30, 40, 65, 150}
    },
    {
        43033, "Bhuj Express", "Delhi", "Ahmedabad",
        1715, 1130, 15, { 1350, 30, 0, 55, 150}
    },
    {
        43035, "Rajdhani Express", "Delhi", "Kolkata",
        1000, 1200, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43037, "Duronto Express", "Delhi", "Kolkata",
        1030, 1230, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43039, "Garib Rath Express", "Delhi", "Kolkata",
        1100, 1300, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43041, "Howrah Mail", "Delhi", "Kolkata",
        1200, 1400, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43043, "Samparak Kranti Express", "Delhi", "Kolkata",
        1300, 1500, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43045, "Superfast Express", "Delhi", "Kolkata",
        1400, 1600, 40, { 2600, 80, 100, 180,250}
    },
    {
        43047, "Kalka Mail", "Delhi", "Kolkata",
        1500, 1700, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43049, "Poorva Express", "Delhi", "Kolkata",
        1600, 1800, 40, { 2600, 80, 100, 180, 250}
    },
    {
        43051, "Rajdhani Express", "Delhi", "Bengaluru",
        900, 700, 40, {2500, 80, 90, 170, 250}
    },
    {
        43053, "Duronto Express", "Delhi", "Bengaluru",
        1000, 800, 40, {2500, 80, 90, 170, 250}
    },
    {
        43055, "Garib Rath Express", "Delhi", "Bengaluru",
        1100, 900, 40, {2500, 80, 90, 170, 250}
    },
    {
        43057, "Samparak Kranti Express", "Delhi", "Bengaluru",
        1200, 1000, 40, {2500, 80, 90, 170, 250}
    },
    {
        43059, "Bengaluru Mail", "Delhi", "Bengaluru",
        1300, 900, 40, {2500, 80, 90, 170, 250}
    },
    {
        43061, "Superfast Express", "Delhi", "Bengaluru",
        1400, 1000, 40, {2500, 80, 90, 170, 250}
    },
    {
        43063, "Dakshin Express", "Delhi", "Bengaluru",
        1500, 1100, 40, {2500, 80, 90, 170, 250}
    },
    {
        43065, "Rajdhani Express", "Delhi", "Hyderabad",
        1000, 800, 40, {2400, 80, 90, 170, 250}
    },
    {
        43067, "Duronto Express", "Delhi", "Hyderabad",
        1100, 900, 40, {2400, 80, 90, 170, 250}
    },
    {
        43069, "Garib Rath Express", "Delhi", "Hyderabad",
        1200, 1000, 40, {2400, 80, 90, 170, 250}
    },
    {
        43071, "Hyderabad Mail", "Delhi", "Hyderabad",
        1300, 1100, 40, {2400, 80, 90, 170, 250}
    },
    {
        43073, "Samparak Kranti Express", "Delhi", "Hyderabad",
        1400, 1200, 40, {2400, 80, 90, 170, 250}
    },
    {
        43075, "Dakshin Express", "Delhi", "Hyderabad",
        1500, 1300, 40, {2400, 80, 90, 170, 250}
    },
}, dg::railways::all_trains = with_reverse_trains(trains);

std::vector<Train> dg::railways::get_trains(std::string_view board_point, std::string_view off_point)
{
    std::vector<Train> specific_trains;
    std::copy_if(
        dg::railways::all_trains.begin(), dg::railways::all_trains.end(),
        std::back_inserter(specific_trains),
        [&board_point, &off_point] (auto& train) {
            return (board_point.empty() or board_point == train.board_point)
                and (off_point.empty() or off_point == train.off_point);
        }
    );
    return specific_trains;
}

std::optional<Train> dg::railways::find_train_by_number(std::size_t train_number)
{
    auto it = std::find_if(
        dg::railways::all_trains.begin(), dg::railways::all_trains.end(),
        [train_number](auto& train) { return train.number == train_number; }
    );
    if(it != dg::railways::all_trains.end()) return *it;
    else return std::nullopt;
}

std::string Train::time(std::size_t time_in_minutes)
{
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << ( time_in_minutes / 100 ) << ":"
       << std::setfill('0') << std::setw(2) << ( time_in_minutes % 100 );
    return ss.str();
}

void Train::display()
{
    std::cout << "\t  Train: DG " << number << ": " << board_point << "-" << off_point << " " << name << "\n";
    std::cout << "\t  Departure         : " << Train::time(board_time) << " hours\n";
    std::cout << "\t  Arrival           : " << Train::time(off_time) << " hours"
        << (off_time < board_time ? " (+1)" : "") << "\n";
    std::cout << "\t  Duration          : " << (duration() / 100.0) << " hours\n";
    std::cout << "\t  Intermediate Stops: " << number_of_stops << "\n";
    std::cout << "\t  > Fare Breakdown:\n";
    std::cout << "\t    Base Fare            : Rs. " << std::setw(4) << fare_details.base << "\n";
    std::cout << "\t    Reserve Charge       : Rs. " << std::setw(4) << fare_details.reserve_charge << "\n";
    std::cout << "\t    Superfast Charge     : Rs. " << std::setw(4) << fare_details.superfast_charge << "\n";
    std::cout << "\t    GST                  : Rs. " << std::setw(4) << fare_details.gst << "\n";
    std::cout << "\t    Miscellaneous Charges: Rs. " << std::setw(4) << fare_details.misc_charges << "\n";
    std::cout << "\t    Total Fare           : Rs. " << std::setw(4) << fare_details.total() << "\n";
}

std::istream& dg::railways::get_train(std::istream& stream, Train& train)
{
    stream.read(reinterpret_cast<char*>(&train.number), sizeof(train.number));
    dg::utils::get_string(stream, train.name);
    dg::utils::get_string(stream, train.board_point);
    dg::utils::get_string(stream, train.off_point);
    stream.read(reinterpret_cast<char*>(&train.board_time), sizeof(train.board_time));
    stream.read(reinterpret_cast<char*>(&train.off_time), sizeof(train.off_time));
    stream.read(reinterpret_cast<char*>(&train.number_of_stops), sizeof(train.number_of_stops));
    stream.read(reinterpret_cast<char*>(&train.fare_details.base), sizeof(train.fare_details.base));
    stream.read(reinterpret_cast<char*>(&train.fare_details.reserve_charge), sizeof(train.fare_details.reserve_charge));
    stream.read(reinterpret_cast<char*>(&train.fare_details.superfast_charge), sizeof(train.fare_details.superfast_charge));
    stream.read(reinterpret_cast<char*>(&train.fare_details.gst), sizeof(train.fare_details.gst));
    stream.read(reinterpret_cast<char*>(&train.fare_details.misc_charges), sizeof(train.fare_details.misc_charges));
    return stream;
}
std::ostream& dg::railways::put_train(std::ostream& stream, const Train& train)
{
    stream.write(reinterpret_cast<const char*>(&train.number), sizeof(train.number));
    dg::utils::put_string(stream, train.name);
    dg::utils::put_string(stream, train.board_point);
    dg::utils::put_string(stream, train.off_point);
    stream.write(reinterpret_cast<const char*>(&train.board_time), sizeof(train.board_time));
    stream.write(reinterpret_cast<const char*>(&train.off_time), sizeof(train.off_time));
    stream.write(reinterpret_cast<const char*>(&train.number_of_stops), sizeof(train.number_of_stops));
    stream.write(reinterpret_cast<const char*>(&train.fare_details.base), sizeof(train.fare_details.base));
    stream.write(reinterpret_cast<const char*>(&train.fare_details.reserve_charge), sizeof(train.fare_details.reserve_charge));
    stream.write(reinterpret_cast<const char*>(&train.fare_details.superfast_charge), sizeof(train.fare_details.superfast_charge));
    stream.write(reinterpret_cast<const char*>(&train.fare_details.gst), sizeof(train.fare_details.gst));
    stream.write(reinterpret_cast<const char*>(&train.fare_details.misc_charges), sizeof(train.fare_details.misc_charges));
    return stream;
}