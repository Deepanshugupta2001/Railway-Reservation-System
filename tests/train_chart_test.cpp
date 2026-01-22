#include "../include/classes/Train.hpp"
#include <iostream>
#include <iomanip>

int main(int argc, char** argv)
{
    auto trains = argc > 2 ? dg::railways::get_trains(argv[1], argv[2]) : dg::railways::all_trains;
    std::cout << "\n\t> Available Trains:\n";
    std::cout << "\t   | TRAIN    | " << std::setw(42) << "TRAIN NAME" << " | "
            << std::setw(4) << "DEPART" << " | "
            << std::setw(4) << "ARRIVE" << " |\n";
    for(size_t i=0; const auto& train : trains)
    {
        std::cout << std::setfill('\0');
        std::cout << "\t" << std::setw(2) << (++i) << " | DG "
            << std::setw(5)  << train.number << " | "
            << std::setw(42) << (train.board_point + "-" + train.off_point + " " + train.name) << " | "
            << std::setw(5)  << dg::railways::Train::time(train.board_time) << "  | "
            << std::setw(5)  << dg::railways::Train::time(train.off_time)   << "  |\n";
    }
    std::cout << "\n";
}