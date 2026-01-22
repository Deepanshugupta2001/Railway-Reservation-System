#include "./include/Application.hpp"
#include <iostream>

int main()
{
    auto app = dg::railways::Application::instance();
    app.run();
}