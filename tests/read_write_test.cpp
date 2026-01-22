#include <iostream>
#include <fstream>

#include "../include/utils/Security.hpp"
#include "../include/utils/Utilities.hpp"
#include "../include/classes/User.hpp"

int main()
{
    std::vector<dg::User> users = {
        {
            "kinshuk_h", "Kinshuk", "", "", "1234", "Male", "04/06/2000", "", "", "Student", "Indian",
            dg::User::security_questions[0].data(), "Cat", "English", false,
            {
                "192, Gulmohar Enclave", "", "Balbir Saxena Marg",
                "Green Park", "New Delhi", "Delhi", "India", 110049
            },
        },
        {
            "kinshuk_2", "Kinshuk2", "", "", "12345", "Male", "04/06/2001", "", "", "Student", "Indian",
            dg::User::security_questions[1].data(), "Mr.Cat", "English", false,
            {
                "194, Gulmohar Enclave", "", "Balbir Saxena Marg",
                "Green Park", "New Delhi", "Delhi", "India", 110016
            },
        }
    };

    // std::vector<dg::Address> addresses = {
    //     // {
    //     //     "192, Gulmohar Enclave", "", "Balbir Saxena Marg",
    //     //     "Green Park", "New Delhi", "Delhi", "India", 110049
    //     // },
    //     // {
    //     //     "194, Gulmohar Enclave", "", "Balbir Saxena Marg",
    //     //     "Green Park", "New Delhi", "Delhi", "India", 110016
    //     // },
    //     // {
    //     //     "196, Gulmohar Enclave", "", "Balbir Saxena Marg",
    //     //     "Yusuf Sarai", "New Delhi", "Delhi", "India", 110016
    //     // }
    // };

    {
        std::ofstream file { "data/temp.bin", std::ios::binary };
        // for(const auto& address : addresses)
        //     dg::put_address(file, address);
        for(const auto& user : users)
            dg::put_user(file, user);
    }

    // addresses.clear();
    users.clear();

    {
        // dg::Address address;
        // std::ifstream file { "data/temp.bin", std::ios::binary };
        // while(dg::get_address(file, address))
        //     addresses.push_back(address);
        dg::User user;
        std::ifstream file { "data/temp.bin", std::ios::binary };
        while(dg::get_user(file, user))
            users.push_back(user);
    }

    // for(size_t i=0; const auto& address : addresses)
    //     std::cout << "#" << (++i) << ":\n" << address << "\n";

    for(size_t i=0; const auto& user : users)
        std::cout << "#" << (++i) << ":\n" << user << "\n\n";
}