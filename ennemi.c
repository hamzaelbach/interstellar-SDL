/*=============================================================
 *  ennemi.c  – Utilitaires SDL + logique ennemis (Level 2)
 *  Les ennemis combattent le joueur dans le level 2.
 *  L'obstacle L2 (mur mobile) limite leur zone de deplacement.
 *=============================================================*/
#include "header.h"

/*──────────────────────────────────────────────────────────────
 *  UTILITAIRES GENERAUX
 *──────────────────────────────────────────────────────────────*/
int randRange(int a, int b) { return a + rand() % (b - a + 1); }

void playMusic(Mix_Music *m)
{
    Mix_HaltMusic();
    if (m) Mix_PlayMusic(m, -1);
}

/* Collision rectangle / rectangle */
int aabb(SDL_Rect a, SDL_Rect b)
{
    return !(a.x+a.w < b.x || a.x > b.x+b.w ||
             a.y+a.h < b.y || a.y > b.y+b.h);
}

/* Collision cercle / rectangle */
int cercleRect(float cx, float cy, float r, SDL_Rect rect)
{
    float nearX = fmaxf((float)rect.x,
                        fminf(cx, (float)(rect.x+rect.w)));
    float nearY = fmaxf((float)rect.y,
                        fminf(cy, (float)(rect.y+rect.h)));
    float dx = cx - nearX, dy = cy - nearY;
    return (dx*dx + dy*dy) <= (r*r);
}

SDL_Texture *loadTexture(SDL_Renderer *ren, const char *path)
{
    SDL_Surface *s = IMG_Load(path);
    if (!s) {
        fprintf(stderr, "IMG_Load %s: %s\n", path, IMG_GetError());
        return NULL;
    }
    SDL_SetColorKey(s, SDL_TRUE, SDL_MapRGB(s->format,0,0,0));
    SDL_Texture *t = SDL_CreateTextureFromSurface(ren, s);
    SDL_FreeSurface(s);
    return t;
}

void drawText(SDL_Renderer *ren, TTF_Font *f,
              const char *txt, int x, int y, SDL_Color col)
{
    if (!f || !txt) return;
    SDL_Surface *s = TTF_RenderUTF8_Blended(f, txt, col);
    if (!s) return;
    SDL_Texture *t = SDL_CreateTextureFromSurface(ren, s);
    SDL_Rect dst = {x, y, s->w, s->h};
    SDL_RenderCopy(ren, t, NULL, &dst);
    SDL_DestroyTexture(t);
    SDL_FreeSurface(s);
}

void drawRect(SDL_Renderer *ren, int x, int y,
              int w, int h, SDL_Color c)
{
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
    SDL_RenderFillRect(ren, &(SDL_Rect){x,y,w,h});
}

void drawCoeur(SDL_Renderer *ren, SDL_Texture *texC,
               int x, int y, SDL_Color tint)
{
    if (!texC) {
        /* fallback dessin pixel art */
        drawRect(ren,x+2, y+6, 10,10,tint);
        drawRect(ren,x+12,y+6, 10,10,tint);
        drawRect(ren,x,   y+4,  6, 6,tint);
        drawRect(ren,x+16,y+4,  6, 6,tint);
        drawRect(ren,x+4, y+2, 16, 6,tint);
        drawRect(ren,x+2, y+14,18, 8,tint);
        drawRect(ren,x+6, y+22,12, 6,tint);
        drawRect(ren,x+9, y+28, 6, 4,tint);
        return;
    }
    SDL_SetTextureColorMod(texC, tint.r, tint.g, tint.b);
    SDL_SetTextureAlphaMod(texC, tint.a);
    SDL_RenderCopy(ren, texC, NULL,
                   &(SDL_Rect){x, y, COEUR_W, COEUR_H});
}

/* Cercle rempli (pour le trou noir) */
void drawCircle(SDL_Renderer *ren, int cx, int cy,
                int r, SDL_Color c)
{
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
    for (int dy = -r; dy <= r; dy++) {
        int dx = (int)sqrtf((float)(r*r - dy*dy));
        SDL_RenderDrawLine(ren, cx-dx, cy+dy, cx+dx, cy+dy);
    }
}

/*──────────────────────────────────────────────────────────────
 *  INIT ENNEMI
 *──────────────────────────────────────────────────────────────*/
void initEnnemi(Ennemi *e, int idx, SDL_Texture *texER, SDL_Texture *texEL)
{
    /* Positions de depart decalees */
    float startX[] = {700.0f, 850.0f, 980.0f};

    e->x         = startX[idx];
    e->y         = (float)(GROUND_Y - ENNEMI_H);
    e->vitesse   = 2.0f + idx * 0.6f;
    e->vy        = 0.0f;
    e->up        = 0;    /* guide Atelier Saut : up=0 -> au sol */
    e->jumping   = 0;
    e->groundY   = (float)(GROUND_Y - ENNEMI_H);
    e->direction = DIR_GAUCHE;
    e->actif     = 1;
    e->coeurs    = 3;
    e->coeurs_max = 3;
    e->etat      = ETAT_VIVANT;
    e->blesseTimer = 0;
    e->score     = 0;
    e->type      = idx;
    e->followMode = 0;
    e->startTime = SDL_GetTicks();
    e->randTimer = 0;
    e->randDuration = randRange(800, 4000);
    e->trajAngle = 0.0f;
    e->scaleX = 1.0f; e->scaleY = 1.0f; e->scaleDir = 1;
    e->tirTimer  = 0;
    /* type 0 : tireur (tir periodique)
       type 1 : geant  (pas de tir, corps a corps puissant)
       type 2 : rapide (tir rapide, petits degats)        */
    e->tirDelay  = (idx == 0) ? 2200
                 : (idx == 2) ? 1400 : 0;

    e->bb = (SDL_Rect){(int)e->x+10,(int)e->y+10,
                       ENNEMI_W-20, ENNEMI_H-10};

    e->texDroite      = texER;
    e->texGauche      = texEL;
    e->anim.sprite    = texER;
    e->anim.mode      = ANIM_COURSE;
    e->anim.frame     = 0;
    e->anim.timer     = 0;
    e->anim.delay     = 130;
    e->anim.posEcran  = (SDL_Rect){(int)e->x,(int)e->y,ENNEMI_W,ENNEMI_H};
    e->anim.posSprite = (SDL_Rect){0,E_ROW_MARCHE*E_FRAME_H,
                                   E_FRAME_W,E_FRAME_H};
}

/*──────────────────────────────────────────────────────────────
 *  ANIMATION ENNEMI
 *──────────────────────────────────────────────────────────────*/
void updateAnimFrameEnnemi(Ennemi *e, int dtMs)
{
    Animation *a = &e->anim;
    a->timer += dtMs;
    if (a->timer < a->delay) return;
    a->timer = 0;
    int nb, row;
    switch (a->mode) {
        case ANIM_ATTAQUE: nb=E_NB_TIR;   row=E_ROW_TIR;    break;
        case ANIM_MORT:    nb=2;           row=E_ROW_MORT;   break;
        default:           nb=E_NB_MARCHE; row=E_ROW_MARCHE; break;
    }
    a->frame     = (a->frame+1) % nb;
    a->posSprite = (SDL_Rect){a->frame*E_FRAME_W, row*E_FRAME_H,
                               E_FRAME_W, E_FRAME_H};
}

void setAnimMode(Ennemi *e, AnimMode mode)
{
    if (e->anim.mode == mode) return;
    e->anim.mode = mode; e->anim.frame = 0; e->anim.timer = 0;
}

/*──────────────────────────────────────────────────────────────
 *  SAUT ENNEMI (style guide prof Atelier Saut : champ up)
 *  up=0 : au sol   up=1 : montee   up=2 : descente
 *──────────────────────────────────────────────────────────────*/
void updateSautEnnemi(Ennemi *e)
{
    float seuil = e->groundY - 140.0f;

    if (e->up == 0) {
        /* Declenchement aleatoire quand l'IA est active */
        if (e->followMode && rand()%400 == 0) {
            e->up      = 1;
            e->jumping = 1;
            e->vy      = JUMP_FORCE_VAL * 0.7f;
        }
        return;
    }
    if (e->up == 1) {
        /* Phase montee */
        e->vy += GRAVITY_VAL;
        e->y  += e->vy;
        if (e->y <= seuil) {
            e->y  = seuil;
            e->vy = 0.0f;
            e->up = 2;
        }
    } else if (e->up == 2) {
        /* Phase descente */
        e->vy += GRAVITY_VAL;
        e->y  += e->vy;
        if (e->y >= e->groundY) {
            e->y      = e->groundY;
            e->vy     = 0.0f;
            e->up     = 0;
            e->jumping = 0;
        }
    }
}

/*──────────────────────────────────────────────────────────────
 *  DEPLACEMENT ENNEMI LEVEL 2
 *  L'obstacle L2 est un mur mobile qui forme la limite gauche
 *  de la zone de deplacement des ennemis.
 *──────────────────────────────────────────────────────────────*/
void suivreJoueur(Ennemi *e, Joueur *j)
{
    float dx = j->x - e->x;
    e->direction = (dx > 0) ? DIR_DROITE : DIR_GAUCHE;
    e->x += e->direction * e->vitesse * 1.3f;
}

void deplacerAleatoire(Ennemi *e, int dtMs, ObstacleL2 *obs)
{
    /* Rebond sur les bords et sur le mur obstacle */
    if (e->x > SCREEN_W - ENNEMI_W - 5) e->direction = DIR_GAUCHE;
    if (e->x < obs->x + OBS2_W + 2)     e->direction = DIR_DROITE;

    e->randTimer += dtMs;
    if (e->randTimer > e->randDuration) {
        e->randTimer = 0;
        e->randDuration = randRange(600, 4000);
        e->direction = (rand()%2) ? DIR_DROITE : DIR_GAUCHE;
    }
    e->x += e->direction * e->vitesse;
}

/*──────────────────────────────────────────────────────────────
 *  TIR ENNEMI
 *──────────────────────────────────────────────────────────────*/
int ajouterBullet(Projectile *bullets, float x, float y,
                  float vx, int owner)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].actif) {
            bullets[i].x  = x; bullets[i].y  = y;
            bullets[i].vx = vx; bullets[i].vy = 0;
            bullets[i].bb = (SDL_Rect){(int)x,(int)y,BULLET_W,BULLET_H};
            bullets[i].actif = 1; bullets[i].owner = owner;
            return i;
        }
    }
    return -1;
}

void tirEnnemi(Ennemi *e, Projectile *bullets, Mix_Chunk *sndT)
{
    float bx = (e->direction == DIR_DROITE)
               ? e->x + ENNEMI_W : e->x - BULLET_W;
    float vx  = e->direction * 8.0f;
    ajouterBullet(bullets, bx, e->y+30.0f, vx, 1);
    if (sndT) Mix_PlayChannel(-1, sndT, 0);
    setAnimMode(e, ANIM_ATTAQUE);
}

/*──────────────────────────────────────────────────────────────
 *  DEGATS ENNEMI
 *──────────────────────────────────────────────────────────────*/
void hitEnnemi(int idx, Ennemi *ennemis,
               float *ca, float *cy,
               Mix_Chunk *sndB, Mix_Chunk *sndM)
{
    Ennemi *e = &ennemis[idx];
    e->coeurs--;
    e->score += 10;
    ca[idx] = 255.0f;
    cy[idx] = e->y - 20.0f;

    /* Quand un ennemi est affaibli, le boss (idx 2) accelere */
    if (idx != 2 && ennemis[2].etat != ETAT_MORT && e->coeurs <= 1)
        ennemis[2].vitesse = fminf(ennemis[2].vitesse + 1.0f, 8.0f);

    if (e->coeurs <= 0) {
        e->etat = ETAT_MORT; setAnimMode(e, ANIM_MORT);
        if (sndM) Mix_PlayChannel(-1, sndM, 0);
    } else {
        e->etat = ETAT_BLESSE; e->blesseTimer = 1200;
        setAnimMode(e, ANIM_ATTAQUE);
        if (sndB) Mix_PlayChannel(-1, sndB, 0);
    }
}

/*──────────────────────────────────────────────────────────────
 *  UPDATE ENNEMI (appele chaque frame en Level 2)
 *──────────────────────────────────────────────────────────────*/
void updateEnnemi(Ennemi *e, int idx, int dtMs,
                  Joueur *j, ObstacleL2 *obs, Ennemi *ennemis,
                  Projectile *bullets, float *ca, float *cy,
                  Mix_Chunk *sndT, Mix_Chunk *sndB, Mix_Chunk *sndM)
{
    (void)ennemis; (void)sndB; (void)sndM;
    if (!e->actif || e->etat == ETAT_MORT) return;

    /* Activation de l'IA apres delai */
    if (!e->followMode &&
        (SDL_GetTicks() - e->startTime) > (Uint32)AI_DELAY_MS)
        e->followMode = 1;

    /* Deplacement */
    if (!e->followMode)
        deplacerAleatoire(e, dtMs, obs);
    else
        suivreJoueur(e, j);

    /* Bornes ecran et mur obstacle (limite gauche) */
    if (e->x < obs->x + OBS2_W + 2) {
        e->x = obs->x + OBS2_W + 2; e->direction = DIR_DROITE;
    }
    if (e->x > SCREEN_W - ENNEMI_W - 5) {
        e->x = (float)(SCREEN_W - ENNEMI_W - 5); e->direction = DIR_GAUCHE;
    }

    updateSautEnnemi(e);

    /* Effet scale pour le geant (idx 1) */
    if (idx == 1) {
        e->scaleX += e->scaleDir * 0.003f;
        e->scaleY += e->scaleDir * 0.002f;
        if (e->scaleX > 1.55f) e->scaleDir = -1;
        if (e->scaleX < 0.7f)  e->scaleDir =  1;
    }

    /* Tir (type 0 et 2) */
    if (e->tirDelay > 0) {
        e->tirTimer += dtMs;
        if (e->tirTimer >= e->tirDelay) {
            e->tirTimer = 0;
            tirEnnemi(e, bullets, sndT);
        }
    }

    /* Recovery apres blesse */
    if (e->etat == ETAT_BLESSE) {
        e->blesseTimer -= dtMs;
        if (e->blesseTimer <= 0 && e->coeurs > 0) {
            e->etat = ETAT_VIVANT; setAnimMode(e, ANIM_COURSE);
        }
    }

    /* Coeur flottant */
    if (ca[idx] > 0) {
        ca[idx] -= dtMs * 0.12f;
        cy[idx] -= dtMs * 0.03f;
        if (ca[idx] < 0) ca[idx] = 0;
    }

    /* Mise a jour bounding box (avec scale pour le geant) */
    e->bb = (SDL_Rect){
        (int)e->x + 10,
        (int)e->y + 10,
        (int)(ENNEMI_W * e->scaleX) - 20,
        (int)(ENNEMI_H * e->scaleY) - 10
    };

    updateAnimFrameEnnemi(e, dtMs);
    e->anim.posEcran = (SDL_Rect){
        (int)e->x, (int)e->y,
        (int)(ENNEMI_W * e->scaleX),
        (int)(ENNEMI_H * e->scaleY)
    };
}

/*──────────────────────────────────────────────────────────────
 *  RENDU ENNEMI
 *──────────────────────────────────────────────────────────────*/
void renderEnnemi(SDL_Renderer *ren, Ennemi *e,
                  float *ca, float *cy,
                  SDL_Texture *texC, TTF_Font *fs)
{
    (void)fs;
    if (!e->actif) return;
    Animation *a = &e->anim;
    SDL_Texture *spriteToUse;

    spriteToUse = (e->direction == DIR_GAUCHE) ? e->texGauche : e->texDroite;
    if (!spriteToUse) spriteToUse = a->sprite;
    if (!spriteToUse) return;

    if (e->etat == ETAT_BLESSE) {
        Uint8 f = (SDL_GetTicks()/80)%2 ? 255 : 80;
        SDL_SetTextureColorMod(spriteToUse, 255, f, f);
    } else if (e->etat == ETAT_MORT) {
        SDL_SetTextureColorMod(spriteToUse, 80, 80, 80);
    } else {
        SDL_SetTextureColorMod(spriteToUse, 255, 255, 255);
    }
    SDL_RenderCopy(ren, spriteToUse, &a->posSprite, &a->posEcran);

    /* Coeur flottant */
    int idx = e->type;
    if (ca[idx] > 0) {
        SDL_Color tint = {220,50,50,(Uint8)ca[idx]};
        drawCoeur(ren, texC,
                  (int)e->x + ENNEMI_W/2 - COEUR_W/2,
                  (int)cy[idx], tint);
    }
}

void renderInfoCadre(SDL_Renderer *ren, Ennemi *e, int idx,
                     TTF_Font *fs, SDL_Texture *texC)
{
    if (!e->actif) return;
    int x=(int)e->x-5, y=(int)e->y-88, w=115, h=83;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0,0,0,155);
    SDL_RenderFillRect(ren, &(SDL_Rect){x,y,w,h});
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    SDL_Color bcs[] = {{255,140,0,255},{180,60,220,255},{50,210,210,255}};
    SDL_Color bc = bcs[idx%3];
    SDL_SetRenderDrawColor(ren, bc.r,bc.g,bc.b,bc.a);
    SDL_RenderDrawRect(ren, &(SDL_Rect){x,y,w,h});

    const char *noms[] = {"Tireur","Geant","Rapide"};
    drawText(ren, fs, noms[idx], x+5, y+4, bc);

    for (int c=0; c<e->coeurs_max; c++) {
        SDL_Color hc = (c<e->coeurs)?(SDL_Color){220,50,50,255}
                                    :(SDL_Color){55,55,55,255};
        drawCoeur(ren, texC, x+4+c*30, y+24, hc);
    }
    char buf[32];
    snprintf(buf,sizeof(buf),"Spd:%.1f",e->vitesse);
    drawText(ren, fs, buf, x+4, y+52, (SDL_Color){180,220,255,255});
    snprintf(buf,sizeof(buf),"Scr:%d",e->score);
    drawText(ren, fs, buf, x+64, y+52, (SDL_Color){255,230,50,255});
    drawText(ren, fs, e->followMode?"IA:ON":"IA:--",
             x+4, y+68,
             e->followMode?(SDL_Color){255,140,0,255}
                          :(SDL_Color){80,200,80,255});
}

/*──────────────────────────────────────────────────────────────
 *  RENDU PROJECTILES
 *──────────────────────────────────────────────────────────────*/
void renderBullets(SDL_Renderer *ren, Projectile *bullets)
{
    for (int i=0; i<MAX_BULLETS; i++) {
        if (!bullets[i].actif) continue;
        SDL_Color bc = (bullets[i].owner==0)
                     ? (SDL_Color){255,230,50,255}
                     : (SDL_Color){220,60,60,255};
        drawRect(ren,(int)bullets[i].x,(int)bullets[i].y,
                 BULLET_W,BULLET_H,bc);
    }
}
