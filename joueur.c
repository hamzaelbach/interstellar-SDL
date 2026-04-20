#include "header.h"

#define SHEET_COLS 4

int loadTextureReplace(SDL_Renderer* renderer, const char* path, SDL_Texture** target)
{
    SDL_Surface* surface;
    SDL_Texture* texture;

    surface = IMG_Load(path);
    if (!surface) return -1;

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture) return -1;

    if (*target) SDL_DestroyTexture(*target);
    *target = texture;
    return 0;
}

void configJoueurSprites(Joueur *j, SDL_Texture *runL, SDL_Texture *jumpR, SDL_Texture *jumpL)
{
    int w;
    int h;

    if (!j) return;

    j->texRunL = runL;
    j->texJumpR = jumpR;
    j->texJumpL = jumpL;

    if (j->texRunR && SDL_QueryTexture(j->texRunR, NULL, NULL, &w, &h) == 0) {
        j->runFrameW = w / SHEET_COLS;
        j->runFrameH = h;
    }

    if (j->texJumpR && SDL_QueryTexture(j->texJumpR, NULL, NULL, &w, &h) == 0) {
        j->jumpFrameW = w / SHEET_COLS;
        j->jumpFrameH = h;
    } else {
        j->jumpFrameW = j->runFrameW;
        j->jumpFrameH = j->runFrameH;
    }

    j->anim.posSprite.x = 0;
    j->anim.posSprite.y = 0;
    j->anim.posSprite.w = j->runFrameW;
    j->anim.posSprite.h = j->runFrameH;
}

void initJoueur(Joueur *j, SDL_Texture *texJ)
{
    int w;
    int h;

    j->x            = 80.0f;
    j->y            = (float)(GROUND_Y - JOUEUR_H);
    j->vitesse_base = 4.5f;
    j->vitesse      = j->vitesse_base;
    j->vy           = 0.0f;
    j->up           = 0;
    j->jumping      = 0;
    j->groundY      = (float)(GROUND_Y - JOUEUR_H);
    j->direction    = DIR_DROITE;
    j->coeurs       = 5;
    j->coeurs_max   = 5;
    j->etat         = ETAT_VIVANT;
    j->blesseTimer  = 0;
    j->tirTimer     = 0;
    j->tirDelay     = 350;
    j->attacking    = 0;
    j->nb_pieces    = 0;

    j->bb = (SDL_Rect){(int)j->x + 10, (int)j->y + 10, JOUEUR_W - 20, JOUEUR_H - 10};

    j->anim.sprite   = texJ;
    j->anim.mode     = ANIM_COURSE;
    j->anim.frame    = 0;
    j->anim.timer    = 0;
    j->anim.delay    = 100;
    j->anim.posEcran = (SDL_Rect){(int)j->x, (int)j->y, JOUEUR_W, JOUEUR_H};

    j->texRunR = texJ;
    j->texRunL = NULL;
    j->texJumpR = NULL;
    j->texJumpL = NULL;

    j->runFrameW = J_FRAME_W;
    j->runFrameH = J_FRAME_H;
    j->jumpFrameW = J_FRAME_W;
    j->jumpFrameH = J_FRAME_H;

    if (texJ && SDL_QueryTexture(texJ, NULL, NULL, &w, &h) == 0) {
        j->runFrameW = w / SHEET_COLS;
        j->runFrameH = h;
        j->jumpFrameW = j->runFrameW;
        j->jumpFrameH = j->runFrameH;
    }

    j->anim.posSprite = (SDL_Rect){0, 0, j->runFrameW, j->runFrameH};
}

int loadRunSprite(Joueur* j, SDL_Renderer* renderer, const char* path)
{
    int rc;
    rc = loadTextureReplace(renderer, path, &j->texRunR);
    if (rc == 0 && !j->anim.sprite) j->anim.sprite = j->texRunR;
    return rc;
}

int loadRunSpriteL(Joueur* j, SDL_Renderer* renderer, const char* path)
{
    return loadTextureReplace(renderer, path, &j->texRunL);
}

int loadJumpSprite(Joueur* j, SDL_Renderer* renderer, const char* path)
{
    return loadTextureReplace(renderer, path, &j->texJumpR);
}

int loadJumpSpriteL(Joueur* j, SDL_Renderer* renderer, const char* path)
{
    return loadTextureReplace(renderer, path, &j->texJumpL);
}

void animateJoueur(Joueur* j)
{
    int nextAnim;
    int nb;

    if (j->jumping) {
        nextAnim = 2;
        if (j->direction == DIR_GAUCHE && j->texJumpL) j->anim.sprite = j->texJumpL;
        else if (j->texJumpR) j->anim.sprite = j->texJumpR;
        else if (j->direction == DIR_GAUCHE && j->texRunL) j->anim.sprite = j->texRunL;
        else j->anim.sprite = j->texRunR;
        j->anim.posSprite.w = j->jumpFrameW;
        j->anim.posSprite.h = j->jumpFrameH;
        nb = SHEET_COLS;
    } else {
        nextAnim = 1;
        if (j->direction == DIR_GAUCHE && j->texRunL) j->anim.sprite = j->texRunL;
        else j->anim.sprite = j->texRunR;
        j->anim.posSprite.w = j->runFrameW;
        j->anim.posSprite.h = j->runFrameH;
        nb = SHEET_COLS;
    }

    if (j->etat == ETAT_MORT) {
        nextAnim = 3;
        nb = 1;
    }

    if (j->anim.mode != nextAnim) {
        j->anim.mode = nextAnim;
        j->anim.frame = 0;
    } else {
        j->anim.frame = (j->anim.frame + 1) % nb;
    }

    j->anim.posSprite.x = j->anim.frame * j->anim.posSprite.w;
    j->anim.posSprite.y = 0;
}

void updateJoueur(Joueur* j)
{
    j->vy += GRAVITY_VAL;
    j->y += j->vy;

    if (j->y >= j->groundY) {
        j->y = j->groundY;
        j->jumping = 0;
        j->up = 0;
        j->vy = 0.0f;
    } else if (j->vy < 0.0f) {
        j->jumping = 1;
        j->up = 1;
    } else {
        j->jumping = 1;
        j->up = 2;
    }
}

void startJump(Joueur* j)
{
    if (j->jumping) return;
    j->jumping = 1;
    j->up = 1;
    j->vy = JUMP_FORCE_VAL;
    j->anim.frame = 0;
}

void drawJoueur(Joueur* j, SDL_Renderer* renderer)
{
    if (!j->anim.sprite) return;
    SDL_RenderCopy(renderer, j->anim.sprite, &j->anim.posSprite, &j->anim.posEcran);
}

void destroyJoueur(Joueur* j)
{
    j->texRunR = NULL;
    j->texRunL = NULL;
    j->texJumpR = NULL;
    j->texJumpL = NULL;
    j->anim.sprite = NULL;
}

void updateAnimFrameJoueur(Joueur *j, int dtMs)
{
    j->anim.timer += dtMs;
    if (j->anim.timer < j->anim.delay) return;
    j->anim.timer = 0;
    animateJoueur(j);
}

void sautJoueur(Joueur *j, Mix_Chunk *sndS)
{
    if (j->up != 0) return;
    startJump(j);
    if (sndS) Mix_PlayChannel(-1, sndS, 0);
}

void updateSautJoueur(Joueur *j)
{
    updateJoueur(j);
}

void tirJoueur(Joueur *j, Projectile *bullets, Mix_Chunk *sndT)
{
    float bx = (j->direction == DIR_DROITE) ? j->x + JOUEUR_W : j->x - BULLET_W;
    ajouterBullet(bullets, bx, j->y + 30.0f, j->direction * 12.0f, 0);
    if (sndT) Mix_PlayChannel(-1, sndT, 0);
    j->attacking = 1;
}

void hitJoueur(Joueur *j, int *gameOver, Mix_Music *musEc, Mix_Chunk *sndB)
{
    if (j->blesseTimer > 0 || j->coeurs <= 0 || *gameOver) return;
    j->coeurs--;
    j->etat = (j->coeurs == 0) ? ETAT_MORT : (j->coeurs <= 2) ? ETAT_BLESSE : ETAT_VIVANT;
    j->blesseTimer = INVINCIBLE_MS;
    if (sndB) Mix_PlayChannel(-1, sndB, 0);
    if (j->etat == ETAT_MORT) { *gameOver = 1; playMusic(musEc); }
}

void updateJoueurL1(Joueur *j, int dtMs, const Uint8 *keys, GameState *gs)
{
    int moving = 0;

    if (j->etat == ETAT_MORT) return;

    if (gs->trouNoir.etat == TROU_ASPIRE) {
        float dx = gs->trouNoir.x - (j->x + JOUEUR_W / 2.0f);
        float dy = gs->trouNoir.y - (j->y + JOUEUR_H / 2.0f);
        float dist = sqrtf(dx * dx + dy * dy) + 1.0f;
        float force = 7.0f;
        j->x += (dx / dist) * force;
        j->y += (dy / dist) * force;
        if (j->anim.posEcran.w > 6) {
            j->anim.posEcran.w -= 3;
            j->anim.posEcran.h -= 3;
        }
        j->bb = (SDL_Rect){(int)j->x, (int)j->y, j->anim.posEcran.w, j->anim.posEcran.h};
        updateAnimFrameJoueur(j, dtMs);
        return;
    }

    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
        j->x -= j->vitesse;
        j->direction = DIR_GAUCHE;
        moving = 1;
    }
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
        j->x += j->vitesse;
        j->direction = DIR_DROITE;
        moving = 1;
    }

    if (j->x > SCREEN_W * 0.60f && gs->scrollX < MAP_W - SCREEN_W) {
        float delta = j->x - SCREEN_W * 0.60f;
        gs->scrollX += (int)(delta * 1.3f);
        if (gs->scrollX > MAP_W - SCREEN_W) gs->scrollX = MAP_W - SCREEN_W;
        j->x = SCREEN_W * 0.60f;
    }
    if (j->x < SCREEN_W * 0.35f && gs->scrollX > 0) {
        float delta = SCREEN_W * 0.35f - j->x;
        gs->scrollX -= (int)(delta * 1.3f);
        if (gs->scrollX < 0) gs->scrollX = 0;
        j->x = SCREEN_W * 0.35f;
    }
    if (gs->scrollX == 0 && j->x < 10.0f) j->x = 10.0f;

    /* Par defaut, le sol de reference est le sol global.
     * Les collisions plateformes vont l'ecraser si le joueur atterrit dessus. */
    j->groundY = (float)(GROUND_Y - JOUEUR_H);

    updateJoueur(j);

    if (j->blesseTimer > 0) {
        j->blesseTimer -= dtMs;
        if (j->blesseTimer < 0) j->blesseTimer = 0;
    }
    if (j->etat == ETAT_BLESSE && j->blesseTimer == 0 && j->coeurs > 1)
        j->etat = ETAT_VIVANT;

    if (!moving && !j->jumping) {
        j->anim.frame = 0;
    }
    updateAnimFrameJoueur(j, dtMs);

    j->bb = (SDL_Rect){(int)j->x + 10, (int)j->y + 10, JOUEUR_W - 20, JOUEUR_H - 10};
    j->anim.posEcran = (SDL_Rect){(int)j->x, (int)j->y, JOUEUR_W, JOUEUR_H};
}

void updateJoueurL2(Joueur *j, int dtMs, const Uint8 *keys, Projectile *bullets, GameState *gs, Ennemi *ennemis)
{
    (void)ennemis;

    if (j->etat == ETAT_MORT) return;

    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
        j->x -= j->vitesse;
        j->direction = DIR_GAUCHE;
    }
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
        j->x += j->vitesse;
        j->direction = DIR_DROITE;
    }

    if (j->x < 0) j->x = 0;
    if (j->x > SCREEN_W - JOUEUR_W) j->x = (float)(SCREEN_W - JOUEUR_W);

    updateJoueur(j);

    if (j->blesseTimer > 0) {
        j->blesseTimer -= dtMs;
        if (j->blesseTimer < 0) j->blesseTimer = 0;
    }
    if (j->etat == ETAT_BLESSE && j->blesseTimer == 0 && j->coeurs > 1)
        j->etat = ETAT_VIVANT;

    j->tirTimer += dtMs;
    if ((keys[SDL_SCANCODE_F] || keys[SDL_SCANCODE_LCTRL]) && j->tirTimer >= j->tirDelay) {
        j->tirTimer = 0;
        tirJoueur(j, bullets, gs->sndTir);
    } else if (!keys[SDL_SCANCODE_F] && !keys[SDL_SCANCODE_LCTRL]) {
        j->attacking = 0;
    }

    updateAnimFrameJoueur(j, dtMs);
    j->bb = (SDL_Rect){(int)j->x + 10, (int)j->y + 10, JOUEUR_W - 20, JOUEUR_H - 10};
    j->anim.posEcran = (SDL_Rect){(int)j->x, (int)j->y, JOUEUR_W, JOUEUR_H};
}

void renderJoueur(SDL_Renderer *ren, Joueur *j)
{
    if (j->etat == ETAT_BLESSE) {
        Uint8 f = (SDL_GetTicks() / 80) % 2 ? 255 : 100;
        SDL_SetTextureColorMod(j->anim.sprite, 255, f, f);
    } else if (j->etat == ETAT_MORT) {
        SDL_SetTextureColorMod(j->anim.sprite, 80, 80, 80);
    } else {
        SDL_SetTextureColorMod(j->anim.sprite, 255, 255, 255);
    }

    drawJoueur(j, ren);
}

void renderHUD(SDL_Renderer *ren, Joueur *j, Ennemi *ennemis, GameState *gs)
{
    SDL_Color pal[5];
    char buf[64];
    int i;

    pal[0].r=255; pal[0].g=50;  pal[0].b=50;  pal[0].a=255;
    pal[1].r=255; pal[1].g=140; pal[1].b=0;   pal[1].a=255;
    pal[2].r=255; pal[2].g=230; pal[2].b=50;  pal[2].a=255;
    pal[3].r=80;  pal[3].g=200; pal[3].b=60;  pal[3].a=255;
    pal[4].r=60;  pal[4].g=160; pal[4].b=255; pal[4].a=255;

    drawText(ren, gs->fontSm, "VIE:", 10, 10, (SDL_Color){200,200,200,255});
    for (i = 0; i < j->coeurs_max; i++) {
        SDL_Color hc = (i < j->coeurs) ? pal[i] : (SDL_Color){40,40,40,255};
        drawCoeur(ren, gs->texCoeur, 52 + i * 32, 8, hc);
    }

    if (gs->level == LEVEL_1) {
        snprintf(buf, sizeof(buf), "Pieces: %d   Vitesse: %.1f", j->nb_pieces, j->vitesse);
        drawText(ren, gs->fontSm, buf, 10, 46, (SDL_Color){255,220,50,255});
        drawText(ren, gs->fontSm, ">>> Trou Noir >>>", SCREEN_W - 280, 10, (SDL_Color){160,100,255,255});
        return;
    }

    {
        int total = 0;
        for (i = 0; i < NB_ENNEMIS; i++) total += ennemis[i].score;
        snprintf(buf, sizeof(buf), "SCORE: %d", total);
        drawText(ren, gs->font, buf, SCREEN_W / 2 - 60, 10, (SDL_Color){255,230,50,255});
    }

    {
        Uint32 t = (SDL_GetTicks() - gs->startTime) / 1000;
        snprintf(buf, sizeof(buf), "%02d:%02d", (int)(t / 60), (int)(t % 60));
        drawText(ren, gs->fontSm, buf, SCREEN_W - 80, 10, (SDL_Color){50,210,210,255});
    }
}

void renderGameOver(SDL_Renderer *ren, TTF_Font *f, TTF_Font *fs)
{
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 175);
    SDL_RenderFillRect(ren, &(SDL_Rect){0,0,SCREEN_W,SCREEN_H});
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    drawText(ren, f, "GAME OVER", SCREEN_W/2-130, SCREEN_H/2-50, (SDL_Color){220,50,50,255});
    drawText(ren, fs, "R = Recommencer", SCREEN_W/2-120, SCREEN_H/2+20, (SDL_Color){200,200,200,255});
}

void renderWin(SDL_Renderer *ren, TTF_Font *f, TTF_Font *fs)
{
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 150);
    SDL_RenderFillRect(ren, &(SDL_Rect){0,0,SCREEN_W,SCREEN_H});
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
    drawText(ren, f, "VICTOIRE !", SCREEN_W/2-110, SCREEN_H/2-50, (SDL_Color){80,220,80,255});
    drawText(ren, fs, "R = Rejouer", SCREEN_W/2-80, SCREEN_H/2+20, (SDL_Color){200,200,200,255});
}
