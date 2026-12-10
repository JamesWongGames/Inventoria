#include <iostream>
#include <SDL3/SDL.h>
using namespace std;

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_INFORMATION,
        "Hello World",
        "I HATE CODING IN C++",
        nullptr
    );

    SDL_Quit();

    return 0;
}
