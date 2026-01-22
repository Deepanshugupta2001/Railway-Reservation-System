#include "Application.hpp"
#include<iomanip>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <filesystem>
#include "utils/Console.hpp"
#include "utils/Security.hpp"

using namespace dg::railways;

Application Application::_instance {};

void Application::create_booking_page()
{
    dg::railways::Booking booking; char c = 'n';

    do
    {
        std::cout << "\t> Available travel destinations:\n";
        size_t i=0; for( const auto& dest : dg::railways::travel_points)
            std::cout << "\t  " << (++i) << ". " << dest << "\n";
        std::cout << "\n";

        int try_count = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tEnter a boarding point (origin)           : "; getline(std::cin, booking.origin);
            try
            {
                auto index = std::stoull(booking.origin);
                if(index >= 1 and index <= dg::railways::travel_points.size())
                {
                    booking.origin = dg::railways::travel_points[index - 1];
                    break;
                }
                else std::cout << "\t[!] Error: Invalid board point specified.\n";
            }
            catch(std::exception& e)
            {
                if(not std::binary_search(
                    dg::railways::travel_points.begin(),
                    dg::railways::travel_points.end(),
                    booking.origin
                )) { std::cout << "\t[!] Error: Invalid board point specified.\n"; }
                else { break; }
            }
            try_count ++;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for entering the board point.\n";
            std::cout << "\tYou will now be redirected to the user menu.";
            return;
        }

        try_count = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tEnter the off point (destination)         : "; getline(std::cin, booking.destination);
            try
            {
                auto index = std::stoull(booking.destination);
                if(index >= 1 and index <= dg::railways::travel_points.size())
                {
                    booking.destination = dg::railways::travel_points[index - 1];
                    if(booking.origin == booking.destination)
                        std::cout << "\t[!] Error: Booking destination cannot be the same as the origin.\n";
                    else break;
                }
                else std::cout << "\t[!] Error: Invalid off point specified.\n";
            }
            catch(std::exception& e)
            {
                if(not std::binary_search(
                    dg::railways::travel_points.begin(),
                    dg::railways::travel_points.end(),
                    booking.destination
                )) { std::cout << "\t[!] Error: Invalid off point specified.\n"; }
                else if(booking.origin == booking.destination)
                    std::cout << "\t[!] Error: Booking destination cannot be the same as the origin.\n";
                else { break; }
            }
            try_count ++;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for entering the off point.\n";
            std::cout << "\tYou will now be redirected to the user menu.";
            return;
        }

        auto cur_tt = std::chrono::system_clock::now();
        std::time_t tt = std::chrono::system_clock::to_time_t(cur_tt);
        std::tm current_tm = *std::localtime(&tt), travel_tm;
        auto cur_time = current_tm.tm_hour * 100 + current_tm.tm_min;

        try_count = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tSpecify the date of departure (DD/MM/YYYY): "; getline(std::cin, booking.departure_date);
            std::stringstream ss { booking.departure_date }; ss >> std::get_time(&travel_tm, "%d/%m/%Y");

            travel_tm.tm_hour = current_tm.tm_hour;
            travel_tm.tm_min = current_tm.tm_min;
            travel_tm.tm_sec = current_tm.tm_sec;
            auto dep_tt = std::chrono::system_clock::from_time_t(mktime(&travel_tm));

            if(dep_tt < cur_tt) std::cout << "\t[!] Error: Specify a valid date for departure.\n";
            else break;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for entering the departure date.\n";
            std::cout << "\tYou will now be redirected to the user menu.";
            return;
        }

        std::cout << "\n\tSearching for Available trains ( " << booking.origin << " -> " << booking.destination << " )...\n";
        auto trains = dg::railways::get_trains(booking.origin, booking.destination);

        // Filter out trains which have already departed.
        if(travel_tm.tm_mday == current_tm.tm_mday)
        {
            trains.erase(
                std::remove_if(
                    trains.begin(), trains.end(), [&cur_time](auto& train) {
                        return cur_time >= train.board_time;
                    }
                ), trains.end()
            );
        }

        if(trains.empty())
        {
            std::cout << "\tUnfortunately, no trains were found for the given details.";
            return;
        }
        else
        {
            std::cout << "\n\t> Available Trains:\n";
            std::cout << "\t   | TRAIN    | " << std::setw(42) << "TRAIN NAME" << " | "
                    << std::setw(4) << "DEPART" << " | "
                    << std::setw(4) << "ARRIVE" << " |\n";
            size_t i=0; for( const auto& train : trains)
            {
                std::cout << "\t" << std::setw(2) << (++i) << " | DG "
                    << std::setw(5)  << train.number << " | "
                    << std::setw(42) << (train.board_point + "-" + train.off_point + " " + train.name) << " | "
                    << std::setw(5)  << dg::railways::Train::time(train.board_time) << "  | "
                    << std::setw(5)  << dg::railways::Train::time(train.off_time)   << "  |\n";
            }
            std::cout << "\n";

            try_count = 0; int choice = 0;
            while (try_count < Application::max_field_tries)
            {
                std::cout << "\tSelect the train to board                : "; std::cin >> choice; std::cin.ignore();
                if(choice < 1 or choice > trains.size())
                    std::cout << "\t[!] Error: Invalid train index specified.";
                else { break; }
                try_count ++;
            }
            if(try_count == Application::max_field_tries)
            {
                std::cout << "\tYou have exceeded the maximum attempts for selecting the train.\n";
                std::cout << "\tYou will now be redirected to the user menu.";
                return;
            }
            booking.train = trains[choice - 1];
        }

        try_count = 0; int num_of_pax = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tSpecify the number of passengers         : "; std::cin >> num_of_pax; std::cin.ignore();
            if(num_of_pax < 1) std::cout << "\t[!] Error: Specify at least 1 passenger.\n";
            else if(num_of_pax > 9) std::cout << "\t[!] There may only be upto 9 passengers per booking.\n";
            else { break; }
            try_count ++;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for specifying the passengers.\n";
            std::cout << "\tYou will now be redirected to the user menu.";
            return;
        }

        std::cout << "\n\t> Passenger Information:\n";

        for(int i=0; i<num_of_pax; i++)
        {
            dg::railways::Passenger passenger; std::cout << "\n";
            bool user_fill = i == 0;
            if(user_fill)
            {
                std::cout << "\tWould you like to register yourself as the primary passenger for this booking? [Y/n]: ";
                char choice = std::cin.get(); std::cin.ignore();
                user_fill = choice == 'y' or choice == 'Y'; std::cout << "\n\n";
            }

            std::cout << "\tPassenger #" << (i+1) << "'s Name                          : ";
            if(user_fill)
            {
                passenger.name = current_user.value().name();
                std::cout << passenger.name << "\n";
            }
            else getline(std::cin, passenger.name);
            std::cout << "\tPassenger #" << (i+1) << "'s Gender                        : ";
            if(user_fill)
            {
                passenger.gender = current_user.value().gender;
                std::cout << passenger.gender << "\n";
            }
            else getline(std::cin, passenger.gender);
            std::cout << "\tPassenger #" << (i+1) << "'s Coach Preference              : "; getline(std::cin, passenger.coach);
            std::cout << "\tPassenger #" << (i+1) << "'s Seat Preference               : "; getline(std::cin, passenger.seat);
            bool wants_food; char choice;
            std::cout << "\tWould Passenger #" << (i+1) << " like to order food? [Y/N] : ";
            choice = std::cin.get(); std::cin.ignore(); wants_food = choice == 'y' || choice == 'Y';
            if(wants_food)
            {
                std::cout << "\tThe following food menu is available:\n";
                size_t i=0; for( const auto& food : dg::railways::food_choices)
                    std::cout << "\t  " << (++i) << ") " << food << "\n";
                std::cout << "\tSelect the preferred food item (charges apply): ";
                int choice; std::cin >> choice; std::cin.ignore();
                if(choice >= 1 and choice <= dg::railways::food_choices.size())
                    passenger.food = std::string { dg::railways::food_choices[choice - 1].data() };
            }
            booking.passengers.push_back(passenger);
        }

        std::cout << "\n"; booking.display();

        std::cout << "\n\tDo you wish to reset specified details? [Y/n/c] : ";
        c = std::cin.get(); std::cin.ignore();
        if(c == 'c') return; // User cancelled.
    }
    while(c != 'n');

    this->current_user.value().add_booking(Application::data_directory, booking);
}

void Application::view_bookings_page()
{
    auto bookings = this->current_user.value().get_bookings(Application::data_directory);
    if(bookings.empty())
    {
        std::cout << "\tNo bookings found. Try creating one using the user menu.";
        return;
    }

    std::cout << "\t> " << current_user.value().first_name << "'s Bookings:\n";
    size_t i=0; for( const auto& booking : bookings)
    {
        std::cout << "\t  #" << (++i) << ": " << booking.RLOC << " | "
            << std::setw(30) << booking.origin + " -> " + booking.destination << " | "
            << booking.departure_date << " (DG " << booking.train.number << ")\n";
    }

    int choice; std::cout << "\n\tSelect the booking to view: ";
    std::cin >> choice; std::cin.ignore(); std::cout << "\n";

    if(choice >= 1 && choice <= bookings.size())
    {
        bookings[choice-1].display(); std::cout << "\n";
        bookings[choice-1].track(); std::cout << "\n";
    }
    else std::cout << "\tNo such booking exists.";
}

void Application::user_page()
{
    int opt;
    do {
        dg::console::textbox("Welcome, " + this->current_user.value().name(), 16);
        std::cout << "\n\nSelect an action:\n";
        std::cout << "\t1.\tCreate a new booking.\n";
        std::cout << "\t2.\tView existing bookings.\n";
        std::cout << "\t*.\tLogout.\n\n";

        std::cout << "Select an action: ";
        std::cin >> opt; std::cin.ignore(); std::cout << "\n";

        switch (opt)
        {
            case 1: this->create_booking_page(); break;
            case 2: this->view_bookings_page(); break;
            default: break;
        }

        std::cout << "\n\n";
    }
    while (opt == 1 or opt == 2);
}

void Application::load_existing_users()
{
    auto user_file = std::ifstream { Application::users_file.data(), std::ios::binary };

    dg::User user;
    while (dg::get_user(user_file, user))
        this->existing_users.push_back(user);
}
dg::User Application::find_user(std::string_view user_id)
{
    if(std::filesystem::exists(Application::users_file) && this->existing_users.empty())
        this->load_existing_users();

    auto user = std::find_if(this->existing_users.begin(), this->existing_users.end(), [&](auto& user){
        return user.user_id == user_id;
    });
    if(user == this->existing_users.end()) throw UserNotFoundException{};
    return *user;
}

void Application::new_user_page()
{
    std::cout << "New User Registration:\n"
              << "~~~~~~~~~~~~~~~~~~~~~~\n\n";

    dg::User user; std::string str; int choice;

    int try_count = 0;
    while (try_count < Application::max_field_tries)
    {
        std::cout << "\tUser ID           : "; std::cin >> user.user_id; std::cin.ignore();
        try { this->find_user(user.user_id); std::cout << "\t[!] Error: User ID already exists.\n"; }
        catch(UserNotFoundException& e) { break; }
        try_count ++;
    }
    if(try_count == Application::max_field_tries)
    {
        std::cout << "\tYou have exceeded the maximum attempts for entering a new user ID.\n";
        std::cout << "\tYou will now be redirected to the main menu.";
        return;
    }

    try_count = 0;
    while (try_count < Application::max_field_tries)
    {
        std::cout << "\tSpecify a password: ";
        user.password = dg::security::read_password(true);
        if(user.password.empty())
            std::cout << "\t[!] Error: Password cannot be blank.\n";
        else if(user.password.size() < 4)
            std::cout << "\t[!] Error: Password is too short. Specify at least 4 characters.\n";
        else { std::cout << "\n"; break; }
        try_count ++;
    }
    if(try_count == Application::max_field_tries)
    {
        std::cout << "\tYou have exceeded the maximum attempts for entering the password.\n";
        std::cout << "\tYou will now be redirected to the main menu.";
        return;
    }

    try_count = 0;
    while (try_count < Application::max_field_tries)
    {
        std::cout << "\tConfirm password  : ";
        str = dg::security::read_password(true); std::cout << "\n";
        if(user.password != str)
            std::cout << "\tPassword must be the same as before.\n";
        else { break; }
        try_count ++;
    }
    if(try_count == Application::max_field_tries)
    {
        std::cout << "\tYou have exceeded the maximum attempts for entering the password.\n";
        std::cout << "\tYou will now be redirected to the main menu.";
        return;
    }

    std::cout << "\n\t> Specify personal details:\n";
    std::cout << "\tFirst Name                : "; getline(std::cin, user.first_name);
    std::cout << "\tMiddle Name               : "; getline(std::cin, user.middle_name);
    std::cout << "\tLast Name                 : "; getline(std::cin, user.last_name);

    std::cout << "\tGender (Male/Female/Other): ";
    std::cin >> user.gender; std::cin.ignore();

    std::cout << "\tMarried?         (Yes/No) : "; std::cin >> str;
    user.is_married = std::tolower(str[0]) == 'y'; std::cin.ignore();

    std::cout << "\tNationality               : "; getline(std::cin, user.nationality);
    std::cout << "\tOccupation                : "; getline(std::cin, user.occupation);
    std::cout << "\tPreferred Language        : "; getline(std::cin, user.language);
    std::cout << "\tDate Of Birth             : "; getline(std::cin, user.date_of_birth);
    std::cout << "\tE-Mail Address            : "; getline(std::cin, user.email);
    std::cout << "\tPhone Number              : "; getline(std::cin, user.phone);

    std::cout << "\n\t> Specify Address Details:\n";
    std::cout << "\tAddress Line 1 : "; getline(std::cin, user.address.line_1);
    std::cout << "\tAddress Line 2 : "; getline(std::cin, user.address.line_2);
    std::cout << "\tStreet / Lane  : "; getline(std::cin, user.address.street);
    std::cout << "\tArea / Locality: "; getline(std::cin, user.address.area);
    std::cout << "\tCity           : "; getline(std::cin, user.address.city);
    std::cout << "\tState          : "; getline(std::cin, user.address.state);
    std::cout << "\tCountry        : "; getline(std::cin, user.address.country);
    std::cout << "\tPin Code       : "; std::cin >> user.address.pin_code; std::cin.ignore();

    std::cout << "\n\t> Choose a security question:\n";
    size_t i=0; for( const auto& question : dg::User::security_questions)
        std::cout << "\t   " << (++i) << ". " << question << "\n";
    std::cout << "\tSelected security question      : "; std::cin >> choice; std::cin.ignore();
    user.security_question = std::string { dg::User::security_questions[choice-1].data() };
    std::cout << "\tAnswer for the security question: "; getline(std::cin, user.security_answer);

    this->existing_users.push_back(user);
    auto user_file = std::ofstream {
        Application::users_file.data(), std::ios::app | std::ios::binary
    };
    dg::put_user(user_file, user);
    user_file.close();
}

void Application::existing_user_page()
{
    std::string user_id, user_captcha, user_password;
    std::cout << "\tEnter your User ID\t\t: "; getline(std::cin, user_id);

    try
    {
        auto user = this->find_user(user_id);
        std::cout << "\n\tTo continue, enter the captcha from the box below:\n\n";

        auto captcha = dg::security::generate_captcha(6);
        dg::console::textbox(captcha, 8); std::cout << "\n\n";

        int try_count = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tEnter the captcha\t\t: ";
            user_captcha = dg::security::read_password(true); std::cout << "\n";
            if(user_captcha != captcha)
                std::cout << "\t[!] Error: Invalid Captcha specified.\n";
            else { std::cout << "\n"; break; }
            try_count ++;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for entering the captcha.\n";
            std::cout << "\tYou will now be redirected to the main menu.";
            return;
        }

        try_count = 0;
        while (try_count < Application::max_field_tries)
        {
            std::cout << "\tEnter the password\t\t: ";
            user_password = dg::security::read_password(true); std::cout << "\n";
            if(user_password != user.password)
                std::cout << "\t[!] Error: Incorrect Password specified.\n";
            else { std::cout << "\n"; break; }
            try_count ++;
        }
        if(try_count == Application::max_field_tries)
        {
            std::cout << "\tYou have exceeded the maximum attempts for entering the password.\n";
            std::cout << "\tYou will now be redirected to the main menu.";
            return;
        }

        this->current_user = user; this->user_page();
    }
    catch(UserNotFoundException& e)
    {
        std::cout
            << "\tSorry, no such user exists in the database.\n"
            << "\tTo create a new user, use the New user option from the main menu.";
    }
}

void Application::train_chart()
{
    std::string boardpoint, offpoint;
    std::cout << "\tEnter a boardpoint (leave blank for general search): "; getline(std::cin, boardpoint);
    std::cout << "\tEnter an offpoint  (leave blank for general search): "; getline(std::cin, offpoint);

    auto trains = dg::railways::get_trains(boardpoint, offpoint);
    if(boardpoint.empty()) boardpoint = "*";
    if(offpoint.empty()) offpoint = "*";

    if(trains.empty())
    {
        std::cout << "No trains between given travel points were found.";
        return;
    }

    std::cout << "\n\t> Trains from " << boardpoint << " to " << offpoint << ":\n";
    std::cout << "\t   | TRAIN    | " << std::setw(42) << "TRAIN NAME" << " | "
            << std::setw(4) << "DEPART" << " | "
            << std::setw(4) << "ARRIVE" << " |\n";
    size_t i=0; for( const auto& train : trains)
    {
        std::cout << std::setfill('\0');
        std::cout << "\t" << std::setw(2) << (++i) << " | DG "
            << std::setw(5)  << train.number << " | "
            << std::setw(42) << (train.board_point + "-" + train.off_point + " " + train.name) << " | "
            << std::setw(5)  << dg::railways::Train::time(train.board_time) << "  | "
            << std::setw(5)  << dg::railways::Train::time(train.off_time)   << "  |\n";
    }
}

void Application::track_train()
{
    auto tt = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::string date_str(11ULL, '\0');
    strftime(date_str.data(), date_str.size(), "%d/%m/%Y", localtime(&tt));

    std::size_t number;
    std::cout << "\tSpecify the train number to track: ";
    std::cin >> number; std::cin.ignore();

    auto train = dg::railways::find_train_by_number(number);
    if(train.has_value())
    {
        dg::railways::Booking dummy_booking;
        dummy_booking.departure_date = date_str;
        dummy_booking.train = train.value();
        dummy_booking.track();
    }
    else std::cout << "\tNo such train exists.";
}

void Application::information_page()
{
    int opt;
    do {
        dg::console::textbox("Information Bulletin", 16);
        std::cout << "\n\nSelect an action:\n";
        std::cout << "\t1.\tView Train Charts.\n";
        std::cout << "\t2.\tTrack a train.\n";
        std::cout << "\t*.\tExit.\n\n";

        std::cout << "Select an action: ";
        std::cin >> opt; std::cin.ignore(); std::cout << "\n";

        switch (opt)
        {
            case 1: this->train_chart(); break;
            case 2: this->track_train(); break;
            default: break;
        }

        std::cout << "\n\n";
    }
    while (opt == 1 or opt == 2);
}

void Application::home_page()
{
    int opt;
    do {
        dg::console::textbox("Welcome to DG Railways", 16);
        std::cout << "\n\nSelect an action:\n";
        std::cout << "\t1.\tCreate a new account.\n";
        std::cout << "\t2.\tLogin with an existing account.\n";
        std::cout << "\t3.\tView public information and train charts.\n";
        std::cout << "\t*.\tExit.\n\n";

        std::cout << "Select an action: ";
        std::cin >> opt; std::cin.ignore(); std::cout << "\n";

        switch (opt)
        {
            case 1: this->new_user_page(); break;
            case 2: this->existing_user_page(); break;
            case 3: this->information_page(); break;
            default: break;
        }

        std::cout << "\n\n";
    }
    while (opt == 1 or opt == 2 or opt == 3);
}

void Application::run()
{
    this->home_page();
}
