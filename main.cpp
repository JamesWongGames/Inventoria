#include <iostream>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

using namespace std;

// Turns a string into a texture and sets the rect to its size
SDL_Texture* makeText(SDL_Renderer* renderer, TTF_Font* font,
                      const char* text, SDL_FRect& rect) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, 0, {230, 230, 230, 255});
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    SDL_GetTextureSize(texture, &rect.w, &rect.h);
    return texture;
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO) || !TTF_Init()) {
        cerr << "Init Error: " << SDL_GetError() << endl;
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer("Inventoria", 1080, 720,
                                     SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        cerr << "Window Error: " << SDL_GetError() << endl;
        SDL_Quit();
        return 1;
    }

    // Fonts
    TTF_Font* font = TTF_OpenFont("C:/Windows/Fonts/segoeui.ttf", 18);
    TTF_Font* titleFont = TTF_OpenFont("C:/Windows/Fonts/segoeui.ttf", 26);
    if (!font || !titleFont) {
        cerr << "Font Error: " << SDL_GetError() << endl;
        return 1;
    }

    // Text
    SDL_FRect titleRect { 20, 20, 0, 0 };
    SDL_Texture* titleTexture = makeText(renderer, titleFont, "Inventoria", titleRect);

    SDL_FRect textRect { 60, 102, 0, 0 };
    SDL_Texture* textTexture = makeText(renderer, font, "Backpack", textRect);

    // Icon
    const char* basePath = SDL_GetBasePath();
    string backpackPath = string(basePath ? basePath : "") + "Icons/backpack.png";

    SDL_Surface* backpackSurface = SDL_LoadPNG(backpackPath.c_str());
    if (!backpackSurface) {
        cerr << "Icon Error: " << SDL_GetError() << endl;
        return 1;
    }

    SDL_Texture* backpackTexture = SDL_CreateTextureFromSurface(renderer, backpackSurface);
    SDL_DestroySurface(backpackSurface);

    SDL_FRect sidebar { 0, 0, 220, 720 };
    SDL_FRect iconRect { 20, 100, 28, 28 };

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
        }

        SDL_SetRenderDrawColor(renderer, 17, 17, 27, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 25, 24, 39, 255);
        SDL_RenderFillRect(renderer, &sidebar);

        SDL_SetRenderDrawColor(renderer, 64, 52, 80, 255);
        SDL_RenderLine(renderer, 220, 0, 220, 720);

        SDL_RenderTexture(renderer, titleTexture, nullptr, &titleRect);
        SDL_RenderTexture(renderer, backpackTexture, nullptr, &iconRect);
        SDL_RenderTexture(renderer, textTexture, nullptr, &textRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyTexture(titleTexture);
    SDL_DestroyTexture(textTexture);
    SDL_DestroyTexture(backpackTexture);
    TTF_CloseFont(titleFont);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}