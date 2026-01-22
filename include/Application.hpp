#ifndef DG_APPLICATION_HPP_INCLUDED
#define DG_APPLICATION_HPP_INCLUDED

#include <vector>
#include <optional>
#include "classes/User.hpp"

namespace dg::railways
{
    class Application
    {
        static Application _instance;
        Application() : existing_users({}) {}

        std::vector<dg::User> existing_users {  };
        std::optional<dg::User> current_user;
    public:
        static constexpr std::string_view data_directory = "./data";
        static constexpr std::string_view users_file = "./data/users.bin";
        static constexpr int max_field_tries = 3;

        static Application& instance() { return _instance; }

        void run();

        dg::User find_user(std::string_view user_id);
        void load_existing_users();

        void home_page();
        void new_user_page();
        void existing_user_page();

        void user_page();
        void create_booking_page();
        void view_bookings_page();

        void train_chart();
        void track_train();
        void information_page();
    };

    class UserNotFoundException : public std::exception {};
}

#endif // DG_APPLICATION_HPP_INCLUDED
