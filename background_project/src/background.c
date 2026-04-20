#include "../include/background.h"
#include <stdio.h>
#include <string.h>

void init_level1_platforms(GameData *game);
void init_level2_platforms(GameData *game);
void init_meteors(GameData *game);
void update_platform_array(Platform *p, int count);
void update_meteors(GameData *game);
void draw_segment(SDL_Renderer *renderer, int x, int y, int w, int h);
void draw_digit(SDL_Renderer *renderer, int x, int y, int n);
void draw_number(SDL_Renderer *renderer, int x, int y, int value);
void draw_timer(SDL_Renderer *renderer, int seconds);
void draw_platforms(SDL_Renderer *renderer, GameData *game, Platform *p, int count, SDL_Rect *camera);
void draw_one_meteor(SDL_Renderer *renderer, Meteor *m, SDL_Rect *camera);
void draw_all_meteors(SDL_Renderer *renderer, GameData *game, SDL_Rect *camera);

int init_background(Background *bg, SDL_Renderer *renderer, char *day_path, char *night_path, char *mask_path)
{
    SDL_Surface *temp;

    bg->day = NULL;
    bg->night = NULL;
    bg->mask = NULL;
    bg->w = 0;
    bg->h = 0;

    temp = IMG_Load(day_path);
    if (temp == NULL)
    {
        printf("Erreur image jour : %s\n", day_path);
        return 0;
    }

    bg->day = SDL_CreateTextureFromSurface(renderer, temp);
    if (bg->day == NULL)
    {
        printf("Erreur texture jour\n");
        SDL_FreeSurface(temp);
        return 0;
    }

    bg->w = temp->w;
    bg->h = temp->h;
    SDL_FreeSurface(temp);

    temp = IMG_Load(night_path);
    if (temp == NULL)
    {
        printf("Erreur image nuit : %s\n", night_path);
        return 0;
    }

    bg->night = SDL_CreateTextureFromSurface(renderer, temp);
    if (bg->night == NULL)
    {
        printf("Erreur texture nuit\n");
        SDL_FreeSurface(temp);
        return 0;
    }

    SDL_FreeSurface(temp);

    bg->mask = IMG_Load(mask_path);
    if (bg->mask == NULL)
    {
        printf("Erreur mask : %s\n", mask_path);
        return 0;
    }

    return 1;
}

int free_background(Background *bg)
{
    if (bg->day != NULL)
    {
        SDL_DestroyTexture(bg->day);
        bg->day = NULL;
    }

    if (bg->night != NULL)
    {
        SDL_DestroyTexture(bg->night);
        bg->night = NULL;
    }

    if (bg->mask != NULL)
    {
        SDL_FreeSurface(bg->mask);
        bg->mask = NULL;
    }

    return 1;
}

int read_black_pixel(Background *bg, int x, int y)
{
    Uint8 *p;
    Uint32 pixel;
    Uint8 r;
    Uint8 g;
    Uint8 b;
    int bpp;

    if (bg->mask == NULL)
        return 0;

    if (x < 0 || y < 0 || x >= bg->mask->w || y >= bg->mask->h)
        return 1;

    bpp = bg->mask->format->BytesPerPixel;
    p = (Uint8 *)bg->mask->pixels + y * bg->mask->pitch + x * bpp;

    if (bpp == 4)
    {
        pixel = *(Uint32 *)p;
    }
    else if (bpp == 3)
    {
        if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
            pixel = p[0] << 16 | p[1] << 8 | p[2];
        else
            pixel = p[0] | p[1] << 8 | p[2] << 16;
    }
    else
    {
        return 0;
    }

    SDL_GetRGB(pixel, bg->mask->format, &r, &g, &b);

    if (r == 0 && g == 0 && b == 0)
        return 1;

    return 0;
}

void init_level1_platforms(GameData *game)
{
    game->level1_count = 3;

    game->level1_platforms[0].rect.x = 120;
    game->level1_platforms[0].rect.y = 420;
    game->level1_platforms[0].rect.w = 260;
    game->level1_platforms[0].rect.h = 100;
    game->level1_platforms[0].type = 0;
    game->level1_platforms[0].dir = 0;
    game->level1_platforms[0].min_x = 0;
    game->level1_platforms[0].max_x = 0;
    game->level1_platforms[0].active = 1;

    game->level1_platforms[1].rect.x = 420;
    game->level1_platforms[1].rect.y = 300;
    game->level1_platforms[1].rect.w = 220;
    game->level1_platforms[1].rect.h = 90;
    game->level1_platforms[1].type = 1;
    game->level1_platforms[1].dir = 1;
    game->level1_platforms[1].min_x = 350;
    game->level1_platforms[1].max_x = 650;
    game->level1_platforms[1].active = 1;

    game->level1_platforms[2].rect.x = 660;
    game->level1_platforms[2].rect.y = 220;
    game->level1_platforms[2].rect.w = 180;
    game->level1_platforms[2].rect.h = 75;
    game->level1_platforms[2].type = 2;
    game->level1_platforms[2].dir = 0;
    game->level1_platforms[2].min_x = 0;
    game->level1_platforms[2].max_x = 0;
    game->level1_platforms[2].active = 1;
}

void init_level2_platforms(GameData *game)
{
    game->level2_count = 3;

    game->level2_platforms[0].rect.x = 100;
    game->level2_platforms[0].rect.y = 450;
    game->level2_platforms[0].rect.w = 260;
    game->level2_platforms[0].rect.h = 100;
    game->level2_platforms[0].type = 0;
    game->level2_platforms[0].dir = 0;
    game->level2_platforms[0].min_x = 0;
    game->level2_platforms[0].max_x = 0;
    game->level2_platforms[0].active = 1;

    game->level2_platforms[1].rect.x = 430;
    game->level2_platforms[1].rect.y = 310;
    game->level2_platforms[1].rect.w = 220;
    game->level2_platforms[1].rect.h = 90;
    game->level2_platforms[1].type = 1;
    game->level2_platforms[1].dir = 1;
    game->level2_platforms[1].min_x = 380;
    game->level2_platforms[1].max_x = 700;
    game->level2_platforms[1].active = 1;

    game->level2_platforms[2].rect.x = 700;
    game->level2_platforms[2].rect.y = 230;
    game->level2_platforms[2].rect.w = 180;
    game->level2_platforms[2].rect.h = 75;
    game->level2_platforms[2].type = 2;
    game->level2_platforms[2].dir = 0;
    game->level2_platforms[2].min_x = 0;
    game->level2_platforms[2].max_x = 0;
    game->level2_platforms[2].active = 1;
}

void init_meteors(GameData *game)
{
    game->meteor_count = 3;

    game->meteors[0].w = 40;
    game->meteors[0].h = 20;
    game->meteors[0].x = game->current_bg->w + 50;
    game->meteors[0].y = 40;
    game->meteors[0].dx = -7;
    game->meteors[0].dy = 4;

    game->meteors[1].w = 32;
    game->meteors[1].h = 18;
    game->meteors[1].x = game->current_bg->w + 250;
    game->meteors[1].y = 140;
    game->meteors[1].dx = -6;
    game->meteors[1].dy = 3;

    game->meteors[2].w = 28;
    game->meteors[2].h = 16;
    game->meteors[2].x = game->current_bg->w + 500;
    game->meteors[2].y = 220;
    game->meteors[2].dx = -8;
    game->meteors[2].dy = 5;
}

int init_game(GameData *game, SDL_Renderer *renderer)
{
    game->platform_fixe = NULL;
    game->platform_mobile = NULL;
    game->platform_break = NULL;
    game->mode_players = 2;

    if (init_background(&game->bg1, renderer, "assets/bg1.png", "assets/bg1_night.png", "assets/bg1_mask.png") == 0)
        return 0;

    if (init_background(&game->bg2, renderer, "assets/bg2.png", "assets/bg2_night.png", "assets/bg2_mask.png") == 0)
    {
        free_background(&game->bg1);
        return 0;
    }

    if (init_background(&game->bg_solo_day, renderer, "assets/bg_solo_day.png", "assets/bg_solo_day.png", "assets/bg1_mask.png") == 0)
    {
        free_background(&game->bg1);
        free_background(&game->bg2);
        return 0;
    }

    if (init_background(&game->bg_solo_night, renderer, "assets/bg_solo_night.png", "assets/bg_solo_night.png", "assets/bg2_mask.png") == 0)
    {
        free_background(&game->bg1);
        free_background(&game->bg2);
        free_background(&game->bg_solo_day);
        return 0;
    }

    game->platform_fixe = IMG_LoadTexture(renderer, "assets/platform_fixe.png");
    game->platform_mobile = IMG_LoadTexture(renderer, "assets/platform_mobile.png");
    game->platform_break = IMG_LoadTexture(renderer, "assets/platform_break.png");

    if (game->platform_fixe == NULL || game->platform_mobile == NULL || game->platform_break == NULL)
    {
        printf("Erreur chargement images plateformes\n");
        free_background(&game->bg1);
        free_background(&game->bg2);
        free_background(&game->bg_solo_day);
        free_background(&game->bg_solo_night);
        return 0;
    }

    SDL_SetTextureBlendMode(game->platform_fixe, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(game->platform_mobile, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(game->platform_break, SDL_BLENDMODE_BLEND);

    game->current_bg = &game->bg1;

    game->camera1.x = 0;
    game->camera1.y = 0;
    game->camera1.w = 800;
    game->camera1.h = 600;

    game->camera2.x = 0;
    game->camera2.y = 0;
    game->camera2.w = 800;
    game->camera2.h = 600;

    game->view1.x = 0;
    game->view1.y = 0;
    game->view1.w = 400;
    game->view1.h = 600;

    game->view2.x = 400;
    game->view2.y = 0;
    game->view2.w = 400;
    game->view2.h = 600;

    init_level1_platforms(game);
    init_level2_platforms(game);

    game->start_time = SDL_GetTicks();
    init_meteors(game);

    return 1;
}

int free_game(GameData *game)
{
    if (game->platform_fixe != NULL)
    {
        SDL_DestroyTexture(game->platform_fixe);
        game->platform_fixe = NULL;
    }

    if (game->platform_mobile != NULL)
    {
        SDL_DestroyTexture(game->platform_mobile);
        game->platform_mobile = NULL;
    }

    if (game->platform_break != NULL)
    {
        SDL_DestroyTexture(game->platform_break);
        game->platform_break = NULL;
    }

    free_background(&game->bg1);
    free_background(&game->bg2);
    free_background(&game->bg_solo_day);
    free_background(&game->bg_solo_night);

    return 1;
}

int reset_cameras(GameData *game)
{
    int i;

    game->camera1.x = 0;
    game->camera1.y = 0;
    game->camera2.x = 0;
    game->camera2.y = 0;

    for (i = 0; i < game->level1_count; i++)
    {
        if (game->level1_platforms[i].type == 2)
            game->level1_platforms[i].active = 1;
    }

    for (i = 0; i < game->level2_count; i++)
    {
        if (game->level2_platforms[i].type == 2)
            game->level2_platforms[i].active = 1;
    }

    init_meteors(game);
    return 1;
}

int move_camera(GameData *game, SDL_Rect *camera, int dx, int dy)
{
    int new_x;
    int new_y;
    int max_x;
    int max_y;
    int use_mask;

    new_x = camera->x + dx;
    new_y = camera->y + dy;

    max_x = game->current_bg->w - camera->w;
    max_y = game->current_bg->h - camera->h;

    if (max_x < 0)
        max_x = 0;
    if (max_y < 0)
        max_y = 0;

    if (new_x < 0)
        new_x = 0;
    if (new_y < 0)
        new_y = 0;
    if (new_x > max_x)
        new_x = max_x;
    if (new_y > max_y)
        new_y = max_y;

    use_mask = 0;
    if (game->current_bg->mask != NULL)
    {
        if (game->current_bg->mask->w == game->current_bg->w && game->current_bg->mask->h == game->current_bg->h)
            use_mask = 1;
    }

    if (use_mask == 1 && dy > 0)
    {
        if (read_black_pixel(game->current_bg, new_x + camera->w / 2, new_y + camera->h - 5) == 1)
            return 0;
    }

    camera->x = new_x;
    camera->y = new_y;

    return 1;
}

void update_platform_array(Platform *p, int count)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (p[i].active == 1 && p[i].type == 1)
        {
            p[i].rect.x += p[i].dir * 2;

            if (p[i].rect.x <= p[i].min_x)
                p[i].dir = 1;

            if (p[i].rect.x + p[i].rect.w >= p[i].max_x)
                p[i].dir = -1;
        }
    }
}

void update_meteors(GameData *game)
{
    int i;

    for (i = 0; i < game->meteor_count; i++)
    {
        game->meteors[i].x += game->meteors[i].dx;
        game->meteors[i].y += game->meteors[i].dy;

        if (game->meteors[i].x < -120 || game->meteors[i].y > game->current_bg->h + 120)
        {
            game->meteors[i].x = game->current_bg->w + 100 + i * 180;
            game->meteors[i].y = 40 + i * 80;
        }
    }
}

int update_game(GameData *game)
{
    update_platform_array(game->level1_platforms, game->level1_count);
    update_platform_array(game->level2_platforms, game->level2_count);
    update_meteors(game);
    return 1;
}

int destroy_destructible_platforms(GameData *game)
{
    int i;

    if (game->current_bg == &game->bg1 || game->current_bg == &game->bg_solo_day)
    {
        for (i = 0; i < game->level1_count; i++)
        {
            if (game->level1_platforms[i].type == 2)
                game->level1_platforms[i].active = 0;
        }
    }
    else
    {
        for (i = 0; i < game->level2_count; i++)
        {
            if (game->level2_platforms[i].type == 2)
                game->level2_platforms[i].active = 0;
        }
    }

    return 1;
}

void draw_segment(SDL_Renderer *renderer, int x, int y, int w, int h)
{
    SDL_Rect r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;

    SDL_RenderFillRect(renderer, &r);
}

void draw_digit(SDL_Renderer *renderer, int x, int y, int n)
{
    int seg[10][7] = {
        {1,1,1,1,1,1,0},
        {0,1,1,0,0,0,0},
        {1,1,0,1,1,0,1},
        {1,1,1,1,0,0,1},
        {0,1,1,0,0,1,1},
        {1,0,1,1,0,1,1},
        {1,0,1,1,1,1,1},
        {1,1,1,0,0,0,0},
        {1,1,1,1,1,1,1},
        {1,1,1,1,0,1,1}
    };

    int sw = 14;
    int sh = 4;
    int vh = 14;

    if (seg[n][0]) draw_segment(renderer, x + 4,  y,      sw, sh);
    if (seg[n][1]) draw_segment(renderer, x + 18, y + 4,  sh, vh);
    if (seg[n][2]) draw_segment(renderer, x + 18, y + 22, sh, vh);
    if (seg[n][3]) draw_segment(renderer, x + 4,  y + 36, sw, sh);
    if (seg[n][4]) draw_segment(renderer, x,      y + 22, sh, vh);
    if (seg[n][5]) draw_segment(renderer, x,      y + 4,  sh, vh);
    if (seg[n][6]) draw_segment(renderer, x + 4,  y + 18, sw, sh);
}

void draw_number(SDL_Renderer *renderer, int x, int y, int value)
{
    char txt[32];
    int i;
    int len;

    sprintf(txt, "%d", value);
    len = strlen(txt);

    for (i = 0; i < len; i++)
    {
        draw_digit(renderer, x + i * 28, y, txt[i] - '0');
    }
}

void draw_timer(SDL_Renderer *renderer, int seconds)
{
    SDL_Rect box;

    if (seconds < 0)
        seconds = 0;

    box.x = 8;
    box.y = 8;
    box.w = 100;
    box.h = 50;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 120);
    SDL_RenderFillRect(renderer, &box);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    draw_number(renderer, 18, 14, seconds);
}

void draw_platforms(SDL_Renderer *renderer, GameData *game, Platform *p, int count, SDL_Rect *camera)
{
    int i;
    SDL_Rect r;
    SDL_Texture *tex;

    for (i = 0; i < count; i++)
    {
        if (p[i].active == 1)
        {
            r.x = p[i].rect.x - camera->x;
            r.y = p[i].rect.y - camera->y;
            r.w = p[i].rect.w;
            r.h = p[i].rect.h;

            tex = NULL;

            if (p[i].type == 0)
                tex = game->platform_fixe;
            else if (p[i].type == 1)
                tex = game->platform_mobile;
            else if (p[i].type == 2)
                tex = game->platform_break;

            if (tex != NULL)
                SDL_RenderCopy(renderer, tex, NULL, &r);
        }
    }
}

void draw_one_meteor(SDL_Renderer *renderer, Meteor *m, SDL_Rect *camera)
{
    SDL_Rect glow1;
    SDL_Rect glow2;
    SDL_Rect body;
    SDL_Rect tail1;
    SDL_Rect tail2;
    SDL_Rect tail3;
    int sx;
    int sy;

    sx = m->x - camera->x;
    sy = m->y - camera->y;

    glow1.x = sx - 16;
    glow1.y = sy - 16;
    glow1.w = m->w + 32;
    glow1.h = m->h + 32;

    glow2.x = sx - 8;
    glow2.y = sy - 8;
    glow2.w = m->w + 16;
    glow2.h = m->h + 16;

    body.x = sx;
    body.y = sy;
    body.w = m->w;
    body.h = m->h;

    tail1.x = sx + m->w / 2;
    tail1.y = sy + 2;
    tail1.w = 28;
    tail1.h = 4;

    tail2.x = sx + m->w / 2 + 12;
    tail2.y = sy + 6;
    tail2.w = 22;
    tail2.h = 4;

    tail3.x = sx + m->w / 2 + 20;
    tail3.y = sy + 10;
    tail3.w = 16;
    tail3.h = 4;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 100, 220, 255, 50);
    SDL_RenderFillRect(renderer, &glow1);

    SDL_SetRenderDrawColor(renderer, 170, 240, 255, 90);
    SDL_RenderFillRect(renderer, &glow2);

    SDL_SetRenderDrawColor(renderer, 220, 250, 255, 255);
    SDL_RenderFillRect(renderer, &body);

    SDL_SetRenderDrawColor(renderer, 140, 235, 255, 180);
    SDL_RenderFillRect(renderer, &tail1);
    SDL_RenderFillRect(renderer, &tail2);
    SDL_RenderFillRect(renderer, &tail3);
}

void draw_all_meteors(SDL_Renderer *renderer, GameData *game, SDL_Rect *camera)
{
    int i;

    for (i = 0; i < game->meteor_count; i++)
    {
        draw_one_meteor(renderer, &game->meteors[i], camera);
    }
}

int draw_game(GameData *game, SDL_Renderer *renderer)
{
    Platform *p;
    int count;
    Uint32 elapsed_ms;
    int elapsed;
    int night;
    SDL_Texture *bgtex;
    SDL_Rect full_view;

    SDL_RenderClear(renderer);

    elapsed_ms = SDL_GetTicks() - game->start_time;
    elapsed = elapsed_ms / 1000;

    if (elapsed < 0)
        elapsed = 0;

    night = (elapsed / 10) % 2;

    if (game->mode_players == 1)
    {
        full_view.x = 0;
        full_view.y = 0;
        full_view.w = 800;
        full_view.h = 600;

        if (game->current_bg == &game->bg1)
        {
            p = game->level1_platforms;
            count = game->level1_count;
            bgtex = game->bg_solo_day.day;
        }
        else
        {
            p = game->level2_platforms;
            count = game->level2_count;
            bgtex = game->bg_solo_night.day;
        }

        SDL_RenderSetViewport(renderer, NULL);
        SDL_RenderCopy(renderer, bgtex, &game->camera1, NULL);
        draw_platforms(renderer, game, p, count, &game->camera1);
        draw_all_meteors(renderer, game, &game->camera1);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_timer(renderer, elapsed);
    }
    else
    {
        if (game->current_bg == &game->bg1)
        {
            p = game->level1_platforms;
            count = game->level1_count;
        }
        else
        {
            p = game->level2_platforms;
            count = game->level2_count;
        }

        if (night == 0)
            bgtex = game->current_bg->day;
        else
            bgtex = game->current_bg->night;

        SDL_RenderSetViewport(renderer, &game->view1);
        SDL_RenderCopy(renderer, bgtex, &game->camera1, NULL);
        draw_platforms(renderer, game, p, count, &game->camera1);
        draw_all_meteors(renderer, game, &game->camera1);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_timer(renderer, elapsed);

        SDL_RenderSetViewport(renderer, &game->view2);
        SDL_RenderCopy(renderer, bgtex, &game->camera2, NULL);
        draw_platforms(renderer, game, p, count, &game->camera2);
        draw_all_meteors(renderer, game, &game->camera2);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_timer(renderer, elapsed);

        SDL_RenderSetViewport(renderer, NULL);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawLine(renderer, 400, 0, 400, 600);
    }

    SDL_RenderPresent(renderer);
    return 1;
}
