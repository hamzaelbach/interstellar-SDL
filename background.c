/*=============================================================
 *  background.c  – Level 1 style Mario + Level 2 combat
 *
 *  Level 1 :
 *    - Plateformes fixes, mobiles, destructibles
 *    - Pieces (argent) : waves, toutes ramassees -> trou noir
 *    - Coeurs items : wave ramassable
 *    - Ennemis L1 : geres par ennemilev1.c
 *    - Trou noir : animation sprite sheet, transition level 2
 *  Level 2 :
 *    - Arene combat vs 3 ennemis (ennemi.c)
 *=============================================================*/
#include "header.h"

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES INTERNES
 *─────────────────────────────────────────────────────────────*/
void initPlatforms(GameState *gs);
void initPieces(GameState *gs);
void initCoeursItems(GameState *gs);
void initTrouNoir(GameState *gs);
void updatePlatforms(GameState *gs);
void updatePieces(GameState *gs, int dtMs);
void updateTrouNoir(GameState *gs, int dtMs);
void renderPlatforms(SDL_Renderer *ren, GameState *gs);
void renderPieces(SDL_Renderer *ren, GameState *gs);
void renderCoeursItems(SDL_Renderer *ren, GameState *gs);
void renderTrouNoir(SDL_Renderer *ren, GameState *gs);
void renderHUDL1(SDL_Renderer *ren, GameState *gs, Joueur *j);

/*─────────────────────────────────────────────────────────────
 *  PLATEFORMES LEVEL 1 (style Mario)
 *─────────────────────────────────────────────────────────────*/
void initPlatforms(GameState *gs)
{
    /* 10 plateformes reparties sur MAP_W = 3000
     * Plateformes plus grandes (w >= 200)
     * Le joueur peut revenir au debut (scrollX peut descendre a 0) */
    gs->nb_platforms = 10;

    /* 0 : fixe, debut map gauche */
    gs->platforms[0].rect.x = 80;
    gs->platforms[0].rect.y = GROUND_Y - 90;
    gs->platforms[0].rect.w = 260;
    gs->platforms[0].rect.h = 28;
    gs->platforms[0].type   = PLATFORM_FIXE;
    gs->platforms[0].dir    = 0;
    gs->platforms[0].min_x  = 0;
    gs->platforms[0].max_x  = 0;
    gs->platforms[0].active = 1;

    /* 1 : mobile, milieu-gauche */
    gs->platforms[1].rect.x = 420;
    gs->platforms[1].rect.y = GROUND_Y - 140;
    gs->platforms[1].rect.w = 220;
    gs->platforms[1].rect.h = 28;
    gs->platforms[1].type   = PLATFORM_MOBILE;
    gs->platforms[1].dir    = 1;
    gs->platforms[1].min_x  = 360;
    gs->platforms[1].max_x  = 680;
    gs->platforms[1].active = 1;

    /* 2 : destructible */
    gs->platforms[2].rect.x = 720;
    gs->platforms[2].rect.y = GROUND_Y - 180;
    gs->platforms[2].rect.w = 210;
    gs->platforms[2].rect.h = 28;
    gs->platforms[2].type   = PLATFORM_BREAK;
    gs->platforms[2].dir    = 0;
    gs->platforms[2].min_x  = 0;
    gs->platforms[2].max_x  = 0;
    gs->platforms[2].active = 1;

    /* 3 : fixe, milieu */
    gs->platforms[3].rect.x = 1000;
    gs->platforms[3].rect.y = GROUND_Y - 130;
    gs->platforms[3].rect.w = 240;
    gs->platforms[3].rect.h = 28;
    gs->platforms[3].type   = PLATFORM_FIXE;
    gs->platforms[3].dir    = 0;
    gs->platforms[3].min_x  = 0;
    gs->platforms[3].max_x  = 0;
    gs->platforms[3].active = 1;

    /* 4 : mobile, milieu-droite */
    gs->platforms[4].rect.x = 1300;
    gs->platforms[4].rect.y = GROUND_Y - 200;
    gs->platforms[4].rect.w = 230;
    gs->platforms[4].rect.h = 28;
    gs->platforms[4].type   = PLATFORM_MOBILE;
    gs->platforms[4].dir    = -1;
    gs->platforms[4].min_x  = 1200;
    gs->platforms[4].max_x  = 1560;
    gs->platforms[4].active = 1;

    /* 5 : fixe haute, pres du trou noir */
    gs->platforms[5].rect.x = 1600;
    gs->platforms[5].rect.y = GROUND_Y - 240;
    gs->platforms[5].rect.w = 260;
    gs->platforms[5].rect.h = 28;
    gs->platforms[5].type   = PLATFORM_FIXE;
    gs->platforms[5].dir    = 0;
    gs->platforms[5].min_x  = 0;
    gs->platforms[5].max_x  = 0;
    gs->platforms[5].active = 1;

    /* 6 : destructible, zone droite */
    gs->platforms[6].rect.x = 1900;
    gs->platforms[6].rect.y = GROUND_Y - 160;
    gs->platforms[6].rect.w = 210;
    gs->platforms[6].rect.h = 28;
    gs->platforms[6].type   = PLATFORM_BREAK;
    gs->platforms[6].dir    = 0;
    gs->platforms[6].min_x  = 0;
    gs->platforms[6].max_x  = 0;
    gs->platforms[6].active = 1;

    /* 7 : mobile, zone droite */
    gs->platforms[7].rect.x = 2200;
    gs->platforms[7].rect.y = GROUND_Y - 180;
    gs->platforms[7].rect.w = 240;
    gs->platforms[7].rect.h = 28;
    gs->platforms[7].type   = PLATFORM_MOBILE;
    gs->platforms[7].dir    = 1;
    gs->platforms[7].min_x  = 2100;
    gs->platforms[7].max_x  = 2480;
    gs->platforms[7].active = 1;

    /* 8 : fixe, fin de map */
    gs->platforms[8].rect.x = 2550;
    gs->platforms[8].rect.y = GROUND_Y - 220;
    gs->platforms[8].rect.w = 250;
    gs->platforms[8].rect.h = 28;
    gs->platforms[8].type   = PLATFORM_FIXE;
    gs->platforms[8].dir    = 0;
    gs->platforms[8].min_x  = 0;
    gs->platforms[8].max_x  = 0;
    gs->platforms[8].active = 1;

    /* 9 : fixe, toute fin (devant le trou noir) */
    gs->platforms[9].rect.x = 2750;
    gs->platforms[9].rect.y = GROUND_Y - 260;
    gs->platforms[9].rect.w = 260;
    gs->platforms[9].rect.h = 28;
    gs->platforms[9].type   = PLATFORM_FIXE;
    gs->platforms[9].dir    = 0;
    gs->platforms[9].min_x  = 0;
    gs->platforms[9].max_x  = 0;
    gs->platforms[9].active = 1;
}

void updatePlatforms(GameState *gs)
{
    int i;
    Platform *p;

    for (i = 0; i < gs->nb_platforms; i++) {
        p = &gs->platforms[i];
        if (p->active == 0 || p->type != PLATFORM_MOBILE) continue;
        p->rect.x += p->dir * 2;
        if (p->rect.x <= p->min_x) p->dir =  1;
        if (p->rect.x + p->rect.w >= p->max_x) p->dir = -1;
    }
}

void renderPlatforms(SDL_Renderer *ren, GameState *gs)
{
    int i;
    Platform *p;
    SDL_Rect dst;
    SDL_Texture *tex;
    SDL_Color c;

    for (i = 0; i < gs->nb_platforms; i++) {
        p = &gs->platforms[i];
        if (p->active == 0) continue;

        dst.x = p->rect.x - gs->scrollX;
        dst.y = p->rect.y;
        dst.w = p->rect.w;
        dst.h = p->rect.h;

        tex = NULL;
        if (p->type == PLATFORM_FIXE)   tex = gs->texPlatformF;
        if (p->type == PLATFORM_MOBILE)  tex = gs->texPlatformM;
        if (p->type == PLATFORM_BREAK)   tex = gs->texPlatformB;

        if (tex != NULL) {
            SDL_RenderCopy(ren, tex, NULL, &dst);
        } else {
            if (p->type == PLATFORM_FIXE) {
                c.r=80;  c.g=60;  c.b=40;  c.a=255;
            } else if (p->type == PLATFORM_MOBILE) {
                c.r=60;  c.g=120; c.b=200; c.a=255;
            } else {
                c.r=200; c.g=80;  c.b=40;  c.a=255;
            }
            SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
            SDL_RenderFillRect(ren, &dst);
        }
    }
}

/*─────────────────────────────────────────────────────────────
 *  PIECES (ARGENT)
 *─────────────────────────────────────────────────────────────*/
void initPieces(GameState *gs)
{
    /* 10 pieces reparties sur toute la map (x de 100 a 2800) */
    float px[MAX_PIECES] = {
        150.0f, 400.0f, 700.0f, 950.0f, 1150.0f,
        1380.0f, 1650.0f, 1950.0f, 2260.0f, 2780.0f
    };
    float py[MAX_PIECES] = {
        (float)(GROUND_Y - 90  - PIECE_H - 12),
        (float)(GROUND_Y - 200 - PIECE_H - 12),
        (float)(GROUND_Y - 180 - PIECE_H - 12),
        (float)(GROUND_Y - 130 - PIECE_H - 12),
        (float)(GROUND_Y - 200 - PIECE_H - 12),
        (float)(GROUND_Y - 240 - PIECE_H - 12),
        (float)(GROUND_Y - 160 - PIECE_H - 12),
        (float)(GROUND_Y - 220 - PIECE_H - 12),
        (float)(GROUND_Y - 180 - PIECE_H - 12),
        (float)(GROUND_Y - 260 - PIECE_H - 12)
    };
    int i;

    gs->nb_pieces_ramassees = 0;

    for (i = 0; i < MAX_PIECES; i++) {
        gs->pieces[i].x     = px[i];
        gs->pieces[i].y     = py[i];
        gs->pieces[i].actif = 1;
        gs->pieces[i].angle = 0.0f;
        gs->pieces[i].bb.x  = (int)px[i];
        gs->pieces[i].bb.y  = (int)py[i];
        gs->pieces[i].bb.w  = PIECE_W;
        gs->pieces[i].bb.h  = PIECE_H;
    }
}

void updatePieces(GameState *gs, int dtMs)
{
    int i;
    for (i = 0; i < MAX_PIECES; i++)
        if (gs->pieces[i].actif)
            gs->pieces[i].angle += dtMs * 0.003f;
}

void renderPieces(SDL_Renderer *ren, GameState *gs)
{
    int i;
    SDL_Rect dst;

    for (i = 0; i < MAX_PIECES; i++) {
        if (gs->pieces[i].actif == 0) continue;

        dst.x = (int)gs->pieces[i].x - gs->scrollX;
        dst.y = (int)gs->pieces[i].y;
        dst.w = PIECE_W;
        dst.h = PIECE_H;

        if (gs->texPiece != NULL) {
            double angle = gs->pieces[i].angle * 60.0;
            SDL_RenderCopyEx(ren, gs->texPiece, NULL,
                             &dst, angle, NULL, SDL_FLIP_NONE);
        } else {
            drawCircle(ren, dst.x + PIECE_W/2, dst.y + PIECE_H/2,
                       PIECE_W/2, (SDL_Color){255,210,0,255});
        }
    }
}

/*─────────────────────────────────────────────────────────────
 *  COEURS ITEMS (wave)
 *─────────────────────────────────────────────────────────────*/
void initCoeursItems(GameState *gs)
{
    float cx[MAX_COEURS_ITEMS] = {260.0f, 490.0f, 750.0f};
    float cy[MAX_COEURS_ITEMS] = {
        (float)(GROUND_Y - 200 - COEUR_H - 10),
        (float)(GROUND_Y - 120 - COEUR_H - 10),
        (float)(GROUND_Y - 200 - COEUR_H - 10)
    };
    int i;

    for (i = 0; i < MAX_COEURS_ITEMS; i++) {
        gs->coeursItems[i].x     = cx[i];
        gs->coeursItems[i].y     = cy[i];
        gs->coeursItems[i].actif = 1;
        gs->coeursItems[i].bb.x  = (int)cx[i];
        gs->coeursItems[i].bb.y  = (int)cy[i];
        gs->coeursItems[i].bb.w  = COEUR_W;
        gs->coeursItems[i].bb.h  = COEUR_H;
    }
}

void renderCoeursItems(SDL_Renderer *ren, GameState *gs)
{
    int i;
    SDL_Rect dst;
    SDL_Color rouge;

    rouge.r = 220; rouge.g = 50; rouge.b = 80; rouge.a = 255;

    for (i = 0; i < MAX_COEURS_ITEMS; i++) {
        if (gs->coeursItems[i].actif == 0) continue;

        dst.x = (int)gs->coeursItems[i].x - gs->scrollX;
        dst.y = (int)gs->coeursItems[i].y;
        dst.w = COEUR_W;
        dst.h = COEUR_H;

        if (gs->texCoeur != NULL)
            SDL_RenderCopy(ren, gs->texCoeur, NULL, &dst);
        else
            drawCoeur(ren, NULL, dst.x, dst.y, rouge);
    }
}

/*─────────────────────────────────────────────────────────────
 *  TROU NOIR (animation sprite sheet)
 *─────────────────────────────────────────────────────────────*/
void initTrouNoir(GameState *gs)
{
    gs->trouNoir.x         = 2900.0f;  /* fin de la map */
    gs->trouNoir.y         = (float)TROU_Y;
    gs->trouNoir.rayon     = (float)TROU_R;
    gs->trouNoir.rayon_vis = (float)TROU_R;
    gs->trouNoir.pulse_dir = 1;
    gs->trouNoir.etat      = TROU_INACTIF;
    gs->trouNoir.timer     = 0;
    gs->trouNoir.frame     = 0;
    gs->trouNoir.animTimer = 0;
    gs->trouNoir.posSprite.x = 0;
    gs->trouNoir.posSprite.y = 0;
    gs->trouNoir.posSprite.w = TROU_FRAME_W;
    gs->trouNoir.posSprite.h = TROU_FRAME_H;
}

void updateTrouNoir(GameState *gs, int dtMs)
{
    TrouNoir *tn;

    tn = &gs->trouNoir;
    if (tn->etat == TROU_INACTIF) return;

    /* Pulse du rayon */
    tn->rayon_vis += tn->pulse_dir * 0.10f;
    if (tn->rayon_vis > tn->rayon + 10) tn->pulse_dir = -1;
    if (tn->rayon_vis < tn->rayon -  6) tn->pulse_dir =  1;

    /* Animation sprite sheet (8 frames en ligne) */
    tn->animTimer += dtMs;
    if (tn->animTimer >= TROU_ANIM_DELAY) {
        tn->animTimer = 0;
        tn->frame     = (tn->frame + 1) % TROU_NB_FRAMES;
        tn->posSprite.x = tn->frame * TROU_FRAME_W;
        tn->posSprite.y = 0;
        tn->posSprite.w = TROU_FRAME_W;
        tn->posSprite.h = TROU_FRAME_H;
    }

    if (tn->etat == TROU_ASPIRE) {
        tn->timer += dtMs;
        if (tn->timer >= TROU_ASPIRE_MS) {
            tn->etat  = TROU_TRANS;
            tn->timer = 0;
        }
    } else if (tn->etat == TROU_TRANS) {
        tn->timer += dtMs;
        if (tn->timer >= TROU_TRANS_MS) {
            tn->etat  = TROU_PUZZLE;
            tn->timer = 0;
        }
    }
}

void renderTrouNoir(SDL_Renderer *ren, GameState *gs)
{
    TrouNoir *tn;
    int r, cx, cy, a;
    float ra;
    SDL_Rect dst;

    tn = &gs->trouNoir;
    if (tn->etat == TROU_INACTIF) return;
    if (tn->etat == TROU_TRANS || tn->etat == TROU_PUZZLE || tn->etat == TROU_DONE)
        return;

    cx = (int)tn->x - gs->scrollX;
    cy = (int)tn->y;
    r  = (int)tn->rayon_vis;

    /* Halos violets */
    drawCircle(ren, cx, cy, r+14, (SDL_Color){80,0,140,60});
    drawCircle(ren, cx, cy, r+8,  (SDL_Color){120,0,200,100});

    /* Sprite sheet ou fallback */
    if (gs->texTrouNoir != NULL) {
        dst.x = cx - r;
        dst.y = cy - r;
        dst.w = r * 2;
        dst.h = r * 2;
        SDL_RenderCopy(ren, gs->texTrouNoir, &tn->posSprite, &dst);
    } else {
        drawCircle(ren, cx, cy, r, (SDL_Color){0,0,0,255});
    }

    /* Anneau lumineux */
    SDL_SetRenderDrawColor(ren, 180, 80, 255, 200);
    for (a = 0; a < 360; a += 4) {
        ra = (float)a * 3.14159f / 180.0f;
        SDL_RenderDrawPoint(ren,
            cx + (int)(cosf(ra) * (r + 2)),
            cy + (int)(sinf(ra) * (r + 2)));
    }

    drawText(ren, gs->fontSm, "TROU NOIR",
             cx - 42, cy + r + 8, (SDL_Color){200,100,255,255});
}

/*─────────────────────────────────────────────────────────────
 *  HUD LEVEL 1 : pieces ramassees en haut
 *─────────────────────────────────────────────────────────────*/
void renderHUDL1(SDL_Renderer *ren, GameState *gs, Joueur *j)
{
    char buf[64];
    SDL_Rect box;

    /* Fond barre pieces */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 120);
    box.x = SCREEN_W/2 - 120; box.y = 5;
    box.w = 240; box.h = 36;
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    snprintf(buf, sizeof(buf), "PIECES: %d / %d",
             gs->nb_pieces_ramassees, MAX_PIECES);
    drawText(ren, gs->fontSm, buf,
             SCREEN_W/2 - 100, 12, (SDL_Color){255,210,0,255});

    /* Indicateur trou noir disponible */
    if (gs->trouNoir.etat != TROU_INACTIF) {
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 80, 0, 140, 180);
        box.x = SCREEN_W - 180; box.y = 5;
        box.w = 170; box.h = 36;
        SDL_RenderFillRect(ren, &box);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        drawText(ren, gs->fontSm, ">>> TROU NOIR",
                 SCREEN_W - 175, 12, (SDL_Color){200,100,255,255});
    }

    (void)j;
}

/*─────────────────────────────────────────────────────────────
 *  INIT LEVEL 1
 *─────────────────────────────────────────────────────────────*/
void initLevel1(GameState *gs, SDL_Renderer *ren)
{
    int i;

    (void)ren;
    gs->level     = LEVEL_1;
    gs->scrollX   = 0;
    gs->scrollVit = 0.0f;

    /* guide Scrolling */
    gs->camera_pos.x = 0;
    gs->camera_pos.y = 0;
    gs->camera_pos.w = SCREEN_W;
    gs->camera_pos.h = SCREEN_H;

    /* Obstacles anciens L1 (inactifs en mode Mario) */
    for (i = 0; i < MAX_OBS_L1; i++) gs->obsL1[i].actif = 0;

    initPlatforms(gs);
    initPieces(gs);
    initCoeursItems(gs);
    initEnnemisL1(gs);
    initTrouNoir(gs);
}

/*─────────────────────────────────────────────────────────────
 *  INIT LEVEL 2
 *─────────────────────────────────────────────────────────────*/
void initLevel2(GameState *gs, SDL_Renderer *ren,
                Ennemi *ennemis, SDL_Texture *texER, SDL_Texture *texEL)
{
    int i;

    (void)ren;
    gs->level = LEVEL_2;

    gs->obsL2.x       = 120.0f;
    gs->obsL2.vitesse = 0.8f;
    gs->obsL2.dir     = 1;
    gs->obsL2.limG    = 80.0f;
    gs->obsL2.limD    = 380.0f;
    gs->obsL2.texture = gs->texObs2;
    gs->obsL2.bb      = (SDL_Rect){(int)gs->obsL2.x, 0, OBS2_W, SCREEN_H};

    for (i = 0; i < NB_ENNEMIS; i++)
        initEnnemi(&ennemis[i], i, texER, texEL);
}

/*─────────────────────────────────────────────────────────────
 *  UPDATE LEVEL 1
 *─────────────────────────────────────────────────────────────*/
void updateLevel1(GameState *gs, Joueur *j, int dtMs)
{
    /* Plateformes */
    updatePlatforms(gs);

    /* Pieces */
    updatePieces(gs, dtMs);

    /* Ennemis L1 */
    updateAllEnnemisL1(gs, dtMs);

    /* Trou noir */
    updateTrouNoir(gs, dtMs);

    /* guide Scrolling : sync camera_pos */
    gs->camera_pos.x = gs->scrollX;

    (void)j;
}

/*─────────────────────────────────────────────────────────────
 *  UPDATE LEVEL 2
 *─────────────────────────────────────────────────────────────*/
void updateLevel2(GameState *gs, int dtMs)
{
    ObstacleL2 *o;

    o = &gs->obsL2;
    o->x += o->vitesse * o->dir;
    if (o->x > o->limD) o->dir = -1;
    if (o->x < o->limG) o->dir =  1;
    o->bb.x = (int)o->x;

    (void)dtMs;
}

/*─────────────────────────────────────────────────────────────
 *  COLLISIONS LEVEL 1
 *─────────────────────────────────────────────────────────────*/
void updateCollisionsL1(Joueur *j, GameState *gs)
{
    int i;
    int landedIdx;
    int bestY;
    int currBottom;
    int prevBottom;
    SDL_Rect pbb;
    Piece *p;
    TrouNoir *tn;

    /* Collisions avec plateformes (atterrissage depuis le haut). */
    landedIdx = -1;
    bestY = SCREEN_H + 1;
    currBottom = j->bb.y + j->bb.h;
    prevBottom = currBottom - (int)ceilf(fmaxf(j->vy, 0.0f));

    for (i = 0; i < gs->nb_platforms; i++) {
        int overlapX;
        int crossedTop;

        if (gs->platforms[i].active == 0) continue;

        pbb.x = gs->platforms[i].rect.x - gs->scrollX;
        pbb.y = gs->platforms[i].rect.y;
        pbb.w = gs->platforms[i].rect.w;
        pbb.h = gs->platforms[i].rect.h;

        overlapX = (j->bb.x < pbb.x + pbb.w) && (j->bb.x + j->bb.w > pbb.x);
        if (!overlapX) continue;

        crossedTop = (prevBottom <= pbb.y + 8) && (currBottom >= pbb.y);
        if (j->vy >= 0.0f && crossedTop && pbb.y < bestY) {
            bestY = pbb.y;
            landedIdx = i;
        }
    }

    if (landedIdx >= 0) {
        j->y       = (float)(bestY - JOUEUR_H);
        j->groundY = j->y;
        j->vy      = 0.0f;
        j->up      = 0;
        j->jumping = 0;
        j->bb.y    = (int)j->y + 10;
        j->anim.posEcran.y = (int)j->y;

        if (gs->platforms[landedIdx].type == PLATFORM_BREAK) {
            gs->platforms[landedIdx].active = 0;
            j->jumping = 1;
            j->up = 2;
            j->groundY = (float)(GROUND_Y - JOUEUR_H);
        }
    } else if (j->y < (float)(GROUND_Y - JOUEUR_H)) {
        if (j->vy <= 0.0f) {
            j->jumping = 1;
            j->up = 1;
        } else {
            j->jumping = 1;
            j->up = 2;
        }
    } else {
        j->groundY = (float)(GROUND_Y - JOUEUR_H);
        if (j->y >= j->groundY) {
            j->y = j->groundY;
            j->vy = 0.0f;
            j->jumping = 0;
            j->up = 0;
            j->bb.y = (int)j->y + 10;
            j->anim.posEcran.y = (int)j->y;
        }
    }

    /* Mettre a jour la bbox X apres resolution verticale. */
    j->bb.x = (int)j->x + 10;

    /* Joueur sort de l ecran par le bas -> tombe -> perd coeur, respawn */
    if (j->y > SCREEN_H + 50) {
        hitJoueur(j, &gs->gameOver, gs->musEchec, gs->sndBlesse);
        j->x       = 80.0f;
        j->y       = (float)(GROUND_Y - JOUEUR_H);
        j->groundY = j->y;
        j->vy      = 0.0f;
        j->up      = 0;
        j->jumping = 0;
        j->bb.x    = (int)j->x + 10;
        j->bb.y    = (int)j->y + 10;
        j->anim.posEcran.x = (int)j->x;
        j->anim.posEcran.y = (int)j->y;
    }

    /* Pieces */
    for (i = 0; i < MAX_PIECES; i++) {
        p = &gs->pieces[i];
        if (p->actif == 0) continue;
        /* Bounding box avec scrollX */
        pbb.x = (int)p->x - gs->scrollX;
        pbb.y = (int)p->y;
        pbb.w = PIECE_W;
        pbb.h = PIECE_H;
        if (aabb(j->bb, pbb)) {
            p->actif = 0;
            gs->nb_pieces_ramassees++;
            j->nb_pieces++;
            j->vitesse = j->vitesse_base + j->nb_pieces * PIECE_VITESSE_BONUS;
            if (gs->sndPiece) Mix_PlayChannel(-1, gs->sndPiece, 0);
            /* Toutes les pieces -> activer trou noir */
            if (gs->nb_pieces_ramassees >= MAX_PIECES &&
                gs->trouNoir.etat == TROU_INACTIF) {
                gs->trouNoir.etat = TROU_VISIBLE;
                if (gs->sndTrou) Mix_PlayChannel(-1, gs->sndTrou, 0);
            }
        }
    }

    /* Coeurs items (wave) */
    for (i = 0; i < MAX_COEURS_ITEMS; i++) {
        if (gs->coeursItems[i].actif == 0) continue;
        pbb.x = (int)gs->coeursItems[i].x - gs->scrollX;
        pbb.y = (int)gs->coeursItems[i].y;
        pbb.w = COEUR_W;
        pbb.h = COEUR_H;
        if (aabb(j->bb, pbb)) {
            gs->coeursItems[i].actif = 0;
            if (j->coeurs < j->coeurs_max) {
                j->coeurs++;
                j->etat = (j->coeurs <= 2) ? ETAT_BLESSE : ETAT_VIVANT;
            }
        }
    }

    /* Ennemis L1 : joueur saute dessus -> gagne coeur */
    if (joueurSauteEnnemiL1(gs, j)) {
        if (j->coeurs < j->coeurs_max) {
            j->coeurs++;
            j->etat = (j->coeurs <= 2) ? ETAT_BLESSE : ETAT_VIVANT;
        }
        if (gs->sndEcrase) Mix_PlayChannel(-1, gs->sndEcrase, 0);
    }

    /* Ennemis L1 : collision laterale -> joueur perd coeur */
    if (ennemiL1ToucheJoueur(gs, j->bb))
        hitJoueur(j, &gs->gameOver, gs->musEchec, gs->sndBlesse);

    /* Trou noir : joueur entre dedans -> aspiration */
    tn = &gs->trouNoir;
    if (tn->etat == TROU_VISIBLE) {
        if (cercleRect(tn->x - gs->scrollX, tn->y, tn->rayon, j->bb)) {
            tn->etat    = TROU_ASPIRE;
            tn->timer   = 0;
            tn->jx_save = j->x;
            tn->jy_save = j->y;
        }
    }
}

/*─────────────────────────────────────────────────────────────
 *  COLLISIONS LEVEL 2
 *─────────────────────────────────────────────────────────────*/
void updateCollisionsL2(Joueur *j, Ennemi *ennemis,
                         Projectile *bullets, GameState *gs, int *htj)
{
    int i, k;

    /* Projectiles */
    for (i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].actif == 0) continue;
        bullets[i].x += bullets[i].vx;
        bullets[i].bb.x = (int)bullets[i].x;

        if (bullets[i].x < 0 || bullets[i].x > SCREEN_W) {
            bullets[i].actif = 0; continue;
        }
        if (bullets[i].owner == 1 && aabb(bullets[i].bb, j->bb)) {
            bullets[i].actif = 0;
            hitJoueur(j, &gs->gameOver, gs->musEchec, gs->sndBlesse);
            continue;
        }
        if (bullets[i].owner == 0) {
            for (k = 0; k < NB_ENNEMIS; k++) {
                if (ennemis[k].actif == 0 || ennemis[k].etat == ETAT_MORT)
                    continue;
                if (aabb(bullets[i].bb, ennemis[k].bb)) {
                    bullets[i].actif = 0;
                    hitEnnemi(k, ennemis, gs->coeurAlpha, gs->coeurY,
                              gs->sndBlesse, gs->sndMort);
                    break;
                }
            }
        }
    }

    /* Corps a corps */
    for (i = 0; i < NB_ENNEMIS; i++) {
        if (ennemis[i].actif == 0 || ennemis[i].etat == ETAT_MORT) {
            htj[i] = 0; continue;
        }
        if (aabb(j->bb, ennemis[i].bb)) {
            htj[i]++;
            if (htj[i] > 55) {
                htj[i] = 0;
                hitJoueur(j, &gs->gameOver, gs->musEchec, gs->sndBlesse);
            }
        } else { htj[i] = 0; }
    }

    /* Mur obstacle L2 */
    if (aabb(j->bb, gs->obsL2.bb))
        j->x = gs->obsL2.x + OBS2_W + 1;
}

/*─────────────────────────────────────────────────────────────
 *  RENDU LEVEL 1
 *─────────────────────────────────────────────────────────────*/
void renderLevel1(SDL_Renderer *ren, GameState *gs, Joueur *j)
{
    TrouNoir *tn;
    float alpha;
    SDL_Rect full;

    /* Background scrollant */
    if (gs->texBG1) {
        int bgW = 0, bgH = 0;
        SDL_Rect src, dst;
        SDL_QueryTexture(gs->texBG1, NULL, NULL, &bgW, &bgH);
        src.x = gs->scrollX % bgW; src.y = 0;
        src.w = SDL_min(bgW, SCREEN_W); src.h = bgH;
        dst.x = 0; dst.y = 0; dst.w = SCREEN_W; dst.h = SCREEN_H;
        SDL_RenderCopy(ren, gs->texBG1, &src, &dst);
    } else {
        int y;
        for (y = 0; y < GROUND_Y; y++) {
            int b = 40 + y * 120 / GROUND_Y;
            SDL_SetRenderDrawColor(ren, 8, 8, b, 255);
            SDL_RenderDrawLine(ren, 0, y, SCREEN_W, y);
        }
        SDL_SetRenderDrawColor(ren, 50, 100, 50, 255);
        full.x=0; full.y=GROUND_Y; full.w=SCREEN_W; full.h=SCREEN_H-GROUND_Y;
        SDL_RenderFillRect(ren, &full);
    }

    /* Sol */
    SDL_SetRenderDrawColor(ren, 40, 120, 40, 255);
    SDL_RenderDrawLine(ren, 0, GROUND_Y, SCREEN_W, GROUND_Y);

    /* Plateformes */
    renderPlatforms(ren, gs);

    /* Pieces */
    renderPieces(ren, gs);

    /* Coeurs */
    renderCoeursItems(ren, gs);

    /* Ennemis L1 */
    renderEnnemisL1(ren, gs);

    /* Trou noir */
    renderTrouNoir(ren, gs);

    /* Joueur */
    renderJoueur(ren, j);

    /* HUD pieces */
    renderHUDL1(ren, gs, j);

    /* Aspiration trou noir : retrecissement du joueur */
    tn = &gs->trouNoir;
    if (tn->etat == TROU_ASPIRE) {
        float dx = (tn->x - gs->scrollX) - (j->x + JOUEUR_W / 2.0f);
        float dy = tn->y - (j->y + JOUEUR_H / 2.0f);
        float dist = sqrtf(dx * dx + dy * dy) + 1.0f;
        float force = 7.0f;
        j->x += (dx / dist) * force;
        j->y += (dy / dist) * force;
        if (j->anim.posEcran.w > 6) {
            j->anim.posEcran.w -= 3;
            j->anim.posEcran.h -= 3;
        }
    }

    /* Ecran de transition */
    if (tn->etat == TROU_TRANS) {
        alpha = 255.0f * tn->timer / TROU_TRANS_MS;
        if (alpha > 255.0f) alpha = 255.0f;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, (Uint8)alpha);
        full.x=0; full.y=0; full.w=SCREEN_W; full.h=SCREEN_H;
        SDL_RenderFillRect(ren, &full);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        if (tn->timer > TROU_TRANS_MS / 2)
            drawText(ren, gs->font, "LEVEL 2",
                     SCREEN_W/2 - 80, SCREEN_H/2 - 20,
                     (SDL_Color){200,100,255,255});
    }
}

/*─────────────────────────────────────────────────────────────
 *  RENDU LEVEL 2
 *─────────────────────────────────────────────────────────────*/
void renderLevel2(SDL_Renderer *ren, GameState *gs,
                  Joueur *j, Ennemi *ennemis, Projectile *bullets)
{
    ObstacleL2 *o;
    int i, y;
    SDL_Rect full;

    if (gs->texBG2) {
        SDL_RenderCopy(ren, gs->texBG2, NULL, NULL);
    } else {
        for (y = 0; y < GROUND_Y; y++) {
            int r2 = 10 + y * 30 / GROUND_Y;
            SDL_SetRenderDrawColor(ren, r2, 4, 4, 255);
            SDL_RenderDrawLine(ren, 0, y, SCREEN_W, y);
        }
        SDL_SetRenderDrawColor(ren, 40, 20, 10, 255);
        full.x=0; full.y=GROUND_Y; full.w=SCREEN_W; full.h=SCREEN_H-GROUND_Y;
        SDL_RenderFillRect(ren, &full);
        SDL_SetRenderDrawColor(ren, 120, 30, 30, 255);
        SDL_RenderDrawLine(ren, 0, GROUND_Y, SCREEN_W, GROUND_Y);
    }

    o = &gs->obsL2;
    if (o->texture) {
        SDL_Rect dst;
        dst.x=(int)o->x; dst.y=0; dst.w=OBS2_W; dst.h=SCREEN_H;
        SDL_RenderCopy(ren, o->texture, NULL, &dst);
    } else {
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 200, 30, 30, 180);
        SDL_Rect dst;
        dst.x=(int)o->x; dst.y=0; dst.w=OBS2_W; dst.h=SCREEN_H;
        SDL_RenderFillRect(ren, &dst);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        drawText(ren, gs->fontSm, "LIMITE",
                 (int)o->x - 5, SCREEN_H/2 - 10,
                 (SDL_Color){255,120,120,255});
    }

    for (i = 0; i < NB_ENNEMIS; i++) {
        renderEnnemi(ren, &ennemis[i], gs->coeurAlpha, gs->coeurY,
                     gs->texCoeur, gs->fontSm);
        renderInfoCadre(ren, &ennemis[i], i, gs->fontSm, gs->texCoeur);
    }

    renderJoueur(ren, j);
    renderBullets(ren, bullets);
}
