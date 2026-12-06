#include "test.h"

#include <iostream>
#include <box2d/box2d.h>
#include <SDL.h> // Подключаем SDL
#include <SDL2_gfxPrimitives.h> // Подключаем SDL2_gfx
#include <box2d/box2d.h>        // Подключаем Box2D

void test() {
    // 1. Инициализация SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    }

    // 2. Создание окна и рендерера
    SDL_Window* window = SDL_CreateWindow("SDL2_gfx + Box2D Test",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 600, SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Window Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Renderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    // 3. Инициализация Box2D (просто чтобы проверить, что нет конфликтов)
    b2Vec2 gravity(0.0f, -10.0f);
    b2World world(gravity);
    std::cout << "Box2D initialized successfully." << std::endl;

    // 4. Главный цикл (будет работать 3 секунды)
    bool quit = false;
    SDL_Event e;
    Uint32 startTime = SDL_GetTicks();

    while (!quit) {
        // Обработка событий (выход по крестику)
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }

        // Очистка экрана (темно-серый цвет)
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        // --- ПРОВЕРКА SDL2_GFX ---
        // Рисуем красный круг в центре
        // Функция circleRGBA(renderer, x, y, radius, R, G, B, A)
        circleRGBA(renderer, 400, 300, 100, 255, 0, 0, 255);

        // Рисуем зеленую рамку (эллипс)
        // Функция ellipseRGBA(renderer, x, y, rx, ry, R, G, B, A)
        ellipseRGBA(renderer, 400, 300, 150, 100, 0, 255, 0, 255);

        // Рисуем синюю линию
        lineRGBA(renderer, 100, 100, 700, 500, 0, 0, 255, 255);

        // Показываем нарисованное
        SDL_RenderPresent(renderer);

        // Небольшая задержка, чтобы не грузить процессор на 100%
        SDL_Delay(16);
    }

    // 5. Очистка ресурсов
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "Program finished successfully." << std::endl;
}