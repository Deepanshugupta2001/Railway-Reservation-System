#include "Booking.hpp"

#include <iostream>
#include <iomanip>
#include <chrono>

#include "../utils/Utilities.hpp"

using namespace std::chrono_literals;

void dg::railways::Booking::display()
{
    std::cout << "\tBooking Details:\n";
    std::cout << "\t~~~~~~~~~~~~~~~~\n\n";

    std::cout << "\t  RLOC          : " << RLOC << "\n";
    std::cout << "\t  Origin        : " << origin << "\n";
    std::cout << "\t  Destination   : " << destination << "\n";
    std::cout << "\t  Departure Date: " << departure_date << "\n\n";

    std::cout << "\t> Train Details:\n";
    train.display();

    std::cout << "\n\t> Passenger Information:\n";
    std::cout << "\t  ) "
        << std::setw(30)  << "NAME"   << " | "
        << std::setw(6)   << "GENDER" << " | "
        << std::setw(10)  << "COACH"  << " | "
        << std::setw(4)   << "SEAT"   << " | "
        << std::setw(4)   << "FOOD"   << "\n";
    for(size_t i=0; const auto& passenger : passengers)
    {
        std::cout << "\t" << std::setw(2) << (++i) << ") "
            << std::setw(30) << passenger.name   << " | "
            << std::setw(6)  << passenger.gender << " | "
            << std::setw(10) << passenger.coach  << " | "
            << std::setw(4)  << passenger.seat   << " | "
            << std::setw(4)  << (passenger.food.empty() ? 'N' : 'Y') << "\n";
    }
}

void show_duration(std::int64_t duration_in_mins)
{
    auto hrs = duration_in_mins / 60, mins = duration_in_mins % 60;
    if(hrs != 0)
    {
        if(hrs == 1) std::cout << "an hour ";
        else std::cout << hrs << " hours ";
    }
    if(mins != 0)
    {
        if(hrs != 0) std::cout << "and ";
        if(mins == 1) std::cout << "a minute";
        else std::cout << mins << " minutes";
    }
    else
    {
        std::cout << "a few seconds";
    }
}

void dg::railways::Booking::track()
{
    std::cout << "\tTrain Status:\n";
    std::cout << "\t~~~~~~~~~~~~~\n\n";

    auto cur_tt = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(cur_tt);
    std::tm current_tm = *std::localtime(&tt), travel_tm;

    std::stringstream ss { departure_date }; ss >> std::get_time(&travel_tm, "%d/%m/%Y");

    std::cout << "\t  Departure: " << travel_tm.tm_mday << "/"
        << travel_tm.tm_mon << "/" << travel_tm.tm_year + 1900
        << " " << Train::time(train.board_time) << "\n";

    std::cout << "\t  Current  : " << current_tm.tm_mday << "/"
        << current_tm.tm_mon << "/" << current_tm.tm_year + 1900
        << " " << Train::time(current_tm.tm_hour * 100 + current_tm.tm_min) << "\n";

    std::cout << "\t  Arrival  : " << travel_tm.tm_mday + (train.off_time < train.board_time ? 1 : 0) << "/"
        << travel_tm.tm_mon << "/" << travel_tm.tm_year + 1900
        << " " << Train::time(train.off_time) << "\n\n";

    travel_tm.tm_hour = 14; travel_tm.tm_min = 0; travel_tm.tm_sec = 0;
    auto food_tt = std::chrono::system_clock::from_time_t(mktime(&travel_tm));

    travel_tm.tm_hour = (train.board_time) / 100;
    travel_tm.tm_min = (train.board_time) % 100;
    travel_tm.tm_sec = 0;
    auto dep_tt = std::chrono::system_clock::from_time_t(mktime(&travel_tm));

    if(food_tt < dep_tt) food_tt += 6h;

    travel_tm.tm_hour = (train.off_time) / 100;
    travel_tm.tm_min = (train.off_time) % 100;
    travel_tm.tm_sec = 0;
    if(train.off_time < train.board_time)
    {
        travel_tm.tm_mday ++;
        travel_tm.tm_yday ++;
        travel_tm.tm_wday = (travel_tm.tm_wday + 1) % 7;
    }
    auto arr_tt = std::chrono::system_clock::from_time_t(mktime(&travel_tm));

    auto duration_interval = (train.duration() * 60) / (train.number_of_stops);
    auto covered_duration  = std::chrono::duration_cast<std::chrono::seconds>((cur_tt - dep_tt));
    auto stops_covered     = covered_duration.count() / static_cast<double>(duration_interval);
    auto next_stop         = std::ceil(stops_covered);

    auto stop_display_size = 90 / ( train.number_of_stops + 1 );
    if(stop_display_size > 2)
    {
        std::cout << "\tO";
        for(size_t i=0; i<train.number_of_stops; i++)
        {
            std::cout << std::setw(stop_display_size) << (i+1);
        }
        std::cout << std::setw(stop_display_size) << "D" << "\n";
    }
    else
    {
        std::cout << "\tO";
        for(size_t i=1; i<train.number_of_stops; i+=2)
        {
            std::cout << std::setw(stop_display_size << 1) << (i+1);
        }
        if(train.number_of_stops & 1)
            std::cout << std::setw(stop_display_size << 1) << "D";
        std::cout << "\n";
    }
    std::cout << "\t" << (next_stop <= 0 ? "├" : "┣");
    for(size_t i=0; i<=train.number_of_stops; i++)
    {
        for(size_t j=1; j<stop_display_size; j++) std::cout << (next_stop <= i+1 ? "─" : "━");
        std::cout << (i < train.number_of_stops ? (next_stop <= i+1 ? "┼" : "╋") : (next_stop <= i+1 ? "┤" : "┫"));
    }
    std::cout << "\n";
    if(stop_display_size <= 2)
    {
        std::cout << "\t " << std::setw(stop_display_size) << "1";
        for(size_t i=2; i<train.number_of_stops; i+=2)
        {
            std::cout << std::setw(stop_display_size << 1) << (i+1);
        }
        if((train.number_of_stops & 1) == 0)
            std::cout << std::setw(stop_display_size << 1) << "D";
        std::cout << "\n";
    }

    if(cur_tt < dep_tt)
    {
        std::cout << "\n\tTrain is yet to depart from " << train.board_point << ".\n";
        if((dep_tt - cur_tt) < 2h)
        {
            std::cout << "\tTrain will be departing in about ";
            show_duration(std::chrono::round<std::chrono::minutes>(dep_tt - cur_tt).count());
            std::cout << ".\n";
        }
    }
    else if(cur_tt > arr_tt)
    {
        std::cout << "\n\tTrain has already arrived at " << train.off_point << ".\n";
    }
    else
    {
        std::cout << "\n\tTrain is on route from " << train.board_point << " to " << train.off_point << ".\n";

        auto time_to_stop = (next_stop - stops_covered);
        if(next_stop >= train.number_of_stops)
            std::cout << "\tTrain will reach the destination in about ";
        else
            std::cout << "\tTrain will reach Stop #" << next_stop << " in about ";
        auto seconds = std::chrono::seconds { static_cast<size_t>(time_to_stop * duration_interval) };
        show_duration(std::chrono::round<std::chrono::minutes>(seconds).count());
        std::cout << ".\n";

        std::vector<std::size_t> pax;
        for(size_t i=0; auto& passenger : passengers)
        { ++i; if(not passenger.food.empty()) pax.push_back(i); }

        if(not pax.empty() and (cur_tt < food_tt))
        {
            auto time_to_food  = std::chrono::duration_cast<std::chrono::seconds>((food_tt - cur_tt));
            auto food_duration = std::chrono::duration_cast<std::chrono::seconds>((food_tt - dep_tt));
            auto food_stop     = std::ceil(food_duration.count() / static_cast<double>(duration_interval));

            std::cout << "\n\tFood will be delivered to passenger" << (pax.size() == 1 ? "s" : "");
            for(auto& pax_i : pax)
                std::cout << (pax_i == pax.front() ? " " : (pax_i == pax.back() ? " & " : ", ")) << pax_i;
            std::cout << " in about\n\t";
            show_duration(std::chrono::round<std::chrono::minutes>(time_to_food).count());
            std::cout << ", on Stop #" << food_stop << ".\n";

            std::cout << "\n\t> To be delivered:\n";
            for(const auto& pax_i : pax)
                std::cout << "\t  " << passengers[pax_i-1].food << " to Passenger "
                    << pax_i << " (" << passengers[pax_i-1].name << ")\n";
        }
    }

}

std::istream& dg::railways::get_booking(std::istream& stream, dg::railways::Booking& booking)
{
    dg::utils::get_string(stream, booking.RLOC);
    dg::utils::get_string(stream, booking.origin);
    dg::utils::get_string(stream, booking.destination);
    dg::utils::get_string(stream, booking.departure_date);
    dg::railways::get_train(stream, booking.train);
    dg::railways::Passenger passenger;
    while(dg::railways::get_passenger(stream, passenger))
        booking.passengers.push_back(passenger);
    return stream;
}
std::ostream& dg::railways::put_booking(std::ostream& stream, const dg::railways::Booking& booking)
{
    dg::utils::put_string(stream, booking.RLOC);
    dg::utils::put_string(stream, booking.origin);
    dg::utils::put_string(stream, booking.destination);
    dg::utils::put_string(stream, booking.departure_date);
    dg::railways::put_train(stream, booking.train);
    for(const auto& passenger : booking.passengers)
        dg::railways::put_passenger(stream, passenger);
    return stream;
}