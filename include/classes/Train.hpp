#ifndef DG_RAILWAYS_TRAIN_HPP_INCLUDED
#define DG_RAILWAYS_TRAIN_HPP_INCLUDED

#include <array>
#include <vector>
#include <string>
#include <optional>
#include <string_view>

namespace dg::railways
{
    struct Train
    {
        struct Fare
        {
            double base, reserve_charge, superfast_charge = 0.0,
                gst, misc_charges;

            double total() const noexcept
            {
                return base + reserve_charge + superfast_charge
                    + gst + misc_charges;
            }
        };

        size_t number; std::string name, board_point, off_point;
        std::size_t board_time, off_time, number_of_stops;
        Fare fare_details;

        std::size_t duration() const noexcept
        {
            size_t _duration = off_time - board_time;
            if(_duration > 2400) _duration += 2400;
            return _duration;
        }

        static std::string time(std::size_t time_in_minutes);

        void display();
        void track();
    };

    std::vector<Train> get_trains(std::string_view board_point, std::string_view off_point);
    std::optional<Train> find_train_by_number(std::size_t train_number);

    std::istream& get_train(std::istream& stream, Train& train);
    std::ostream& put_train(std::ostream& stream, const Train& train);

    const std::array<std::string_view, 7> travel_points = {
        "Ahmedabad", "Bengaluru", "Chennai", "Delhi",
        "Hyderabad", "Kolkata", "Mumbai"
    };

    extern std::vector<Train> all_trains;
}

#endif // DG_RAILWAYS_TRAIN_HPP_INCLUDED