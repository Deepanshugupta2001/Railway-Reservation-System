#include <iostream>
#include <cmath>

int main()
{
    int size[] = { 16, 21, 37, 41 };
    int widths[] = { 70, 80, 90, 100 };
    for(auto w : widths)
    {
        std::cout << "On " << w << ":\n";
        for(auto s : size)
        {
            int s2 = std::round(w/static_cast<double>(s));
            std::cout << "W/ round: " << s2 * s << "\n";
            std::cout << "\t┣";
            for(size_t i=0; i<s; i++)
            {
                for(size_t j=1; j<s2; j++)
                    std::cout << "━";
                std::cout << (i < (s-1) ? "╋" : "┫");
            }
            std::cout << "\n";
        }
        std::cout << "\n\n";
        for(auto s : size)
        {
            std::cout << "W/O round: " << (w/s) * s << "\n";
            std::cout << "\t┣";
            for(size_t i=0; i<s; i++)
            {
                for(size_t j=1; j<(w/s); j++)
                    std::cout << "━";
                std::cout << (i < (s-1) ? "╋" : "┫");
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }
}