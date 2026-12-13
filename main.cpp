
#include <iostream>
#include <SDL3/SDL.h>
using namespace std;

void SDL_SetRenderDrawColor(SDL_FRect sidebar);

int main(int argc, char* argv[]) {
    //Intialize SDL3
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_INIT ERROR: "
            << SDL_GetError() << std::endl;
        return 1;
    }

    // Game Variables
    int WIDTH = 1080;
    int Height = 720;

    // Create Window And Renderer
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer(
        "Inventoria",
        WIDTH, Height,
        SDL_WINDOW_RESIZABLE,
        &window, &renderer
    )) {
        std::cerr << "SDL_CreateWindowAndRenderer Error: "
            << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Game Loop
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 24, 26, 40, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;

    SDL_FRect sidebar {
        0, // x
        0, // y
        220, // height
        720 // width
    };

    SDL_SetRenderDrawColor(renderer, 48, 43, 69, 255);

    SDL_RenderFillRect(renderer, &sidebar);
}
