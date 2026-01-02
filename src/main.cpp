#include <SDL3/SDL.h>
#include <string>
#include <array>
#include <iostream>
#include <vector>

int main () {
    
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    constexpr std::string_view WIN_TITLE = "FallingSand";
    constexpr int WIN_X = 1280;
    constexpr int WIN_Y = 720;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_PRIORITY_CRITICAL, "Could not init SDL: %s", SDL_GetError());
        return 1;
    }

    if (!SDL_CreateWindowAndRenderer(WIN_TITLE.data(), WIN_X, WIN_Y, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_LogError(SDL_LOG_PRIORITY_CRITICAL, "Could not create window / renderer: %s", SDL_GetError());
        return 1;
    }

    constexpr int GRID_SIZE_FACTOR = 20;
    constexpr int GRID_X = WIN_X / GRID_SIZE_FACTOR;
    constexpr int GRID_Y = WIN_Y / GRID_SIZE_FACTOR;
    constexpr int NUM_CELLS = GRID_X * GRID_Y;

    std::array<bool, NUM_CELLS> grid = {};

    constexpr int CELL_SIDE_LENGTH = (WIN_X / GRID_X < WIN_Y / GRID_Y) ? (WIN_X / GRID_X) : (WIN_Y / GRID_Y);

    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i] = SDL_rand(2);
    }

    bool running = true;
    bool play = false;
    int frame = 0;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_SPACE) {
                play = !play;
            }
        }

        if (play)
        {
            for (int y = GRID_Y - 2; y >= 0; --y) {
                for (int x = 0; x < GRID_X; ++x) {
                    int idx = y * GRID_X + x;
                    if (!grid[idx]) continue;
                    int below_idx = (y + 1) * GRID_X + x;
                    int right_idx = (x + 1 < GRID_X) ? (y * GRID_X + (x + 1)) : -1;
                    int below_right_idx = (x + 1 < GRID_X) ? ((y + 1) * GRID_X + (x + 1)) : -1;
                    int left_idx = (x - 1 >= 0) ? (y * GRID_X + (x - 1)) : -1;
                    int below_left_idx = (x - 1 >= 0) ? ((y + 1) * GRID_X + (x - 1)) : -1;

                    // down
                    if (!grid[below_idx]) {
                        grid[below_idx] = true;
                        grid[idx] = false;
                        continue;
                    }

                    // down right
                    if (below_right_idx != -1 && !grid[below_right_idx]) {
                        grid[below_right_idx] = true;
                        grid[idx] = false;
                        continue;
                    }
                    // down left
                    if (below_left_idx != -1 && !grid[below_left_idx]) {
                        grid[below_left_idx] = true;
                        grid[idx] = false;
                        continue;
                    }
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 122, 184, 184, 255);
        SDL_RenderClear(renderer);

        for (int i = 0; i < NUM_CELLS; i++) {
            int x = i % GRID_X;
            int y = i / GRID_X;
            bool cell = grid[i];
            if (cell) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 153, 255);
                SDL_FRect rect_to_draw = {
                    .x = static_cast<float>(x * CELL_SIDE_LENGTH),
                    .y = static_cast<float>(y * CELL_SIDE_LENGTH),
                    .w = static_cast<float>(CELL_SIDE_LENGTH),
                    .h = static_cast<float>(CELL_SIDE_LENGTH)
                    };
                SDL_RenderFillRect(renderer, &rect_to_draw);
            };
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(1000/10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}