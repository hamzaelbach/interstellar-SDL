#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

typedef struct
{
    SDL_Texture *day;
    SDL_Texture *night;
    SDL_Surface *mask;
    int w;
    int h;
} Background;

typedef struct
{
    SDL_Rect rect;
    int type;   /* 0 fixe, 1 mobile, 2 destructible */
    int dir;
    int min_x;
    int max_x;
    int active;
} Platform;

typedef struct
{
    int x;
    int y;
    int w;
    int h;
    int dx;
    int dy;
} Meteor;

typedef struct
{
    Background bg1;
    Background bg2;
    Background bg_solo_day;
    Background bg_solo_night;
    Background *current_bg;

    Platform level1_platforms[6];
    Platform level2_platforms[6];
    int level1_count;
    int level2_count;

    SDL_Texture *platform_fixe;
    SDL_Texture *platform_mobile;
    SDL_Texture *platform_break;

    SDL_Rect camera1;
    SDL_Rect camera2;

    SDL_Rect view1;
    SDL_Rect view2;

    Uint32 start_time;

    Meteor meteors[3];
    int meteor_count;

    int mode_players; /* 1 = solo, 2 = duo */
} GameData;

int init_background(Background *bg, SDL_Renderer *renderer, char *day_path, char *night_path, char *mask_path);
int free_background(Background *bg);
int read_black_pixel(Background *bg, int x, int y);

int init_game(GameData *game, SDL_Renderer *renderer);
int free_game(GameData *game);
int reset_cameras(GameData *game);
int move_camera(GameData *game, SDL_Rect *camera, int dx, int dy);
int update_game(GameData *game);
int destroy_destructible_platforms(GameData *game);
int draw_game(GameData *game, SDL_Renderer *renderer);

#endif
