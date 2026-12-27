// FILE: main.cpp
// PROJECT: Modelling and visualization of terrain with vegetation in OpenGL
// AUTHOR: Otakar Kočí <xkocio00@stud.fit.vutbr.cz>
// DATE: 2026
// NOTE: Application entry point.

#include <exception>
#include <iostream>

#include <SDL3/SDL_main.h>

#include "core/app.hpp"

int main(int, char*[]) {
    try {
        core::App app;
        app.run();
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
        return -1;
    }

    return 0;
}
