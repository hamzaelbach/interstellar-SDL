#include "../include/background.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>

int main()
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;
    GameData game;
    int run;

    window = NULL;
    renderer = NULL;
    run = 1;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("Erreur SDL_Init\n");
        return 1;
    }

    if ((IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & (IMG_INIT_PNG | IMG_INIT_JPG)) == 0)
    {
        printf("Erreur IMG_Init\n");
        SDL_Quit();
        return 1;
    }

    window = SDL_CreateWindow(
        "Projet Background",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        0
    );

    if (window == NULL)
    {
        printf("Erreur fenetre\n");
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL)
    {
        printf("Erreur renderer\n");
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    if (init_game(&game, renderer) == 0)
    {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    /* ===========================
       MENU CHOIX MODE (POPUP)
       =========================== */

    const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Solo" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 2, "Duo" }
    };

    const SDL_MessageBoxData messageboxdata = {
        SDL_MESSAGEBOX_INFORMATION,
        window,
        "Mode de jeu",
        "Choisissez le mode:",
        2,
        buttons,
        NULL
    };

    int buttonid;
    if (SDL_ShowMessageBox(&messageboxdata, &buttonid) < 0)
    {
        printf("Erreur message box\n");
        game.mode_players = 2;
    }
    else
    {
        if (buttonid == 1)
            game.mode_players = 1;
        else
            game.mode_players = 2;
    }

    /* ===========================
       GUIDE
       =========================== */

    SDL_ShowSimpleMessageBox(
        SDL_MESSAGEBOX_INFORMATION,
        "Guide",
        "Fleches = joueur 1\n"
        "W A S D = joueur 2\n"
        "1 = Level 1\n"
        "2 = Level 2\n"
        "X = detruire plateforme\n"
        "R = reset cameras\n"
        "ESC = quitter",
        window
    );

    game.start_time = SDL_GetTicks();

    while (run == 1)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                run = 0;

            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    run = 0;

                if (event.key.keysym.sym == SDLK_RIGHT)
                    move_camera(&game, &game.camera1, 10, 0);

                if (event.key.keysym.sym == SDLK_LEFT)
                    move_camera(&game, &game.camera1, -10, 0);

                if (event.key.keysym.sym == SDLK_UP)
                    move_camera(&game, &game.camera1, 0, -10);

                if (event.key.keysym.sym == SDLK_DOWN)
                    move_camera(&game, &game.camera1, 0, 10);

                if (game.mode_players == 2)
                {
                    if (event.key.keysym.sym == SDLK_d)
                        move_camera(&game, &game.camera2, 10, 0);

                    if (event.key.keysym.sym == SDLK_a)
                        move_camera(&game, &game.camera2, -10, 0);

                    if (event.key.keysym.sym == SDLK_w)
                        move_camera(&game, &game.camera2, 0, -10);

                    if (event.key.keysym.sym == SDLK_s)
                        move_camera(&game, &game.camera2, 0, 10);
                }

                if (event.key.keysym.sym == SDLK_1)
                {
                    game.current_bg = &game.bg1;
                    reset_cameras(&game);
                    game.start_time = SDL_GetTicks();
                }

                if (event.key.keysym.sym == SDLK_2)
                {
                    game.current_bg = &game.bg2;
                    reset_cameras(&game);
                    game.start_time = SDL_GetTicks();
                }

                if (event.key.keysym.sym == SDLK_x)
                    destroy_destructible_platforms(&game);

                if (event.key.keysym.sym == SDLK_r)
                {
                    reset_cameras(&game);
                    game.start_time = SDL_GetTicks();
                }
            }
        }

        update_game(&game);
        draw_game(&game, renderer);

        SDL_Delay(16);
    }

    free_game(&game);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
