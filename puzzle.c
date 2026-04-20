/*=============================================================
 *  puzzle.c  – Mini-jeu puzzle drag-and-drop Level 2
 *
 *  Principe :
 *    - Une image est affichee avec un trou (piece manquante)
 *    - 3 pieces sont proposees en bas (1 correcte, 2 fausses)
 *    - Le joueur fait glisser la bonne piece dans le trou
 *    - Si correct -> coeurs_gagnes++ (max 1 ici, car 1 seule piece)
 *    - Resultat : nb coeurs gagnes = coeurs rendus au joueur
 *    - Timer de PZ_TIMER_TOTAL secondes
 *    - Appele 1 seule fois en Level 2 quand joueur perd tous coeurs
 *
 *  Contraintes :
 *    Pas de static, pas de enum, pas de bool, pas de variables globales
 *=============================================================*/
#include "header.h"

/*─────────────────────────────────────────────────────────────
 *  HELPERS INTERNES
 *─────────────────────────────────────────────────────────────*/

/* Cree la texture de la piece correcte : region hole_src de l image */
static SDL_Texture *creer_piece_correcte(SDL_Renderer *ren,
                                          SDL_Texture *puzzle_tex,
                                          SDL_Rect hole_src)
{
    SDL_Texture *piece;

    piece = SDL_CreateTexture(ren,
                              SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_TARGET,
                              PZ_PIECE_W, PZ_PIECE_H);
    if (!piece) return NULL;
    SDL_SetRenderTarget(ren, piece);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, puzzle_tex, &hole_src, NULL);
    SDL_SetRenderTarget(ren, NULL);
    return piece;
}

/* Cree une fausse piece : region aleatoire differente du trou */
static SDL_Texture *creer_piece_fausse(SDL_Renderer *ren,
                                        SDL_Texture *puzzle_tex,
                                        SDL_Rect hole_src)
{
    SDL_Texture *piece;
    SDL_Rect alt;
    int essais;

    piece = SDL_CreateTexture(ren,
                              SDL_PIXELFORMAT_RGBA8888,
                              SDL_TEXTUREACCESS_TARGET,
                              PZ_PIECE_W, PZ_PIECE_H);
    if (!piece) return NULL;

    alt.w = PZ_PIECE_W;
    alt.h = PZ_PIECE_H;
    essais = 0;
    do {
        alt.x = PZ_HOLE_MARGIN + rand() % (PZ_IMG_W - PZ_PIECE_W - PZ_HOLE_MARGIN * 2);
        alt.y = PZ_HOLE_MARGIN + rand() % (PZ_IMG_H - PZ_PIECE_H - PZ_HOLE_MARGIN * 2);
        essais++;
    } while (essais < 20 &&
             abs(alt.x - hole_src.x) < PZ_PIECE_W / 2 &&
             abs(alt.y - hole_src.y) < PZ_PIECE_H / 2);

    SDL_SetRenderTarget(ren, piece);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, puzzle_tex, &alt, NULL);
    /* Teinte rouge legere pour signaler que c est une fausse piece */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 160, 20, 20, 30);
    SDL_RenderFillRect(ren, NULL);
    SDL_SetRenderTarget(ren, NULL);
    return piece;
}

/* Charge une image puzzle et la redimensionne en PZ_IMG_W x PZ_IMG_H */
static SDL_Texture *charger_image_puzzle(SDL_Renderer *ren, const char *path)
{
    SDL_Surface *surf;
    SDL_Surface *scaled;
    SDL_Texture *tex;

    surf = IMG_Load(path);
    if (!surf) {
        fprintf(stderr, "puzzle: IMG_Load %s: %s\n", path, IMG_GetError());
        return NULL;
    }
    scaled = SDL_CreateRGBSurface(0, PZ_IMG_W, PZ_IMG_H, 32,
                                   0x00FF0000, 0x0000FF00,
                                   0x000000FF, 0xFF000000);
    if (!scaled) {
        SDL_FreeSurface(surf);
        return NULL;
    }
    SDL_BlitScaled(surf, NULL, scaled, NULL);
    SDL_FreeSurface(surf);
    tex = SDL_CreateTextureFromSurface(ren, scaled);
    SDL_FreeSurface(scaled);
    return tex;
}

/*─────────────────────────────────────────────────────────────
 *  INIT
 *─────────────────────────────────────────────────────────────*/
void initPuzzleL2(PuzzleMini *pz, SDL_Renderer *ren)
{
    const char *imgs[PZ_NB_IMAGES];
    int hx, hy, total_w, start_x, piece_y, i;
    int deja_charge;

    imgs[0] = PATH_PZ_IMG1;
    imgs[1] = PATH_PZ_IMG2;
    imgs[2] = PATH_PZ_IMG3;

    deja_charge = (pz->puzzle_tex != NULL);
    for (i = 0; i < PZ_NB_PIECES && deja_charge; i++)
        if (!pz->pieces[i].tex) deja_charge = 0;

    if (!deja_charge) {
        /* Choisir une image aleatoire */
        pz->img_idx    = rand() % PZ_NB_IMAGES;
        pz->puzzle_tex = charger_image_puzzle(ren, imgs[pz->img_idx]);

        /* Si impossible a charger : fallback texture coloree */
        if (!pz->puzzle_tex) {
            pz->puzzle_tex = SDL_CreateTexture(ren,
                                                SDL_PIXELFORMAT_RGBA8888,
                                                SDL_TEXTUREACCESS_TARGET,
                                                PZ_IMG_W, PZ_IMG_H);
            if (pz->puzzle_tex) {
                SDL_SetRenderTarget(ren, pz->puzzle_tex);
                SDL_SetRenderDrawColor(ren, 60, 80, 160, 255);
                SDL_RenderClear(ren);
                SDL_SetRenderTarget(ren, NULL);
            }
        }
    }

    if (!deja_charge) {
        /* Choisir position du trou */
        hx = PZ_HOLE_MARGIN + rand() % (PZ_IMG_W - PZ_PIECE_W - PZ_HOLE_MARGIN * 2);
        hy = PZ_HOLE_MARGIN + rand() % (PZ_IMG_H - PZ_PIECE_H - PZ_HOLE_MARGIN * 2);

        pz->hole_src.x = hx; pz->hole_src.y = hy;
        pz->hole_src.w = PZ_PIECE_W; pz->hole_src.h = PZ_PIECE_H;

        /* Position du trou a l ecran = image + offset */
        pz->hole_dst.x = PZ_IMG_X + hx;
        pz->hole_dst.y = PZ_IMG_Y + hy;
        pz->hole_dst.w = PZ_PIECE_W;
        pz->hole_dst.h = PZ_PIECE_H;
    }

    /* Generer les 3 pieces */
    if (!deja_charge) pz->correct_idx = rand() % PZ_NB_PIECES;
    else pz->correct_idx = 0;
    total_w  = PZ_NB_PIECES * PZ_PIECE_W + (PZ_NB_PIECES - 1) * PZ_PIECE_GAP;
    start_x  = (SCREEN_W - total_w) / 2;
    piece_y  = PZ_IMG_Y + PZ_IMG_H + 45;

    i = 0;
    while (i < PZ_NB_PIECES) {
        pz->pieces[i].dragging = 0;
        pz->pieces[i].placed   = 0;
        pz->pieces[i].origin.x = start_x + i * (PZ_PIECE_W + PZ_PIECE_GAP);
        pz->pieces[i].origin.y = piece_y;
        pz->pieces[i].origin.w = PZ_PIECE_W;
        pz->pieces[i].origin.h = PZ_PIECE_H;
        pz->pieces[i].dst      = pz->pieces[i].origin;
        pz->pieces[i].dx       = 0;
        pz->pieces[i].dy       = 0;

        if (!deja_charge) {
            if (i == pz->correct_idx) {
                pz->pieces[i].tex     = creer_piece_correcte(ren, pz->puzzle_tex, pz->hole_src);
                pz->pieces[i].correct = 1;
            } else {
                pz->pieces[i].tex     = creer_piece_fausse(ren, pz->puzzle_tex, pz->hole_src);
                pz->pieces[i].correct = 0;
            }
        } else if (pz->pieces[i].correct) {
            pz->correct_idx = i;
        }
        i++;
    }

    pz->actif        = 1;
    pz->time_left    = PZ_TIMER_TOTAL;
    pz->start_ticks  = SDL_GetTicks();
    pz->termine      = 0;
    pz->succes       = 0;
    pz->result_start = 0;
    pz->anim_alpha   = 0.0f;
    pz->coeurs_gagnes = 0;
}

/*─────────────────────────────────────────────────────────────
 *  FREE
 *─────────────────────────────────────────────────────────────*/
void freePuzzleL2(PuzzleMini *pz)
{
    int i;

    if (pz->puzzle_tex) {
        SDL_DestroyTexture(pz->puzzle_tex);
        pz->puzzle_tex = NULL;
    }
    i = 0;
    while (i < PZ_NB_PIECES) {
        if (pz->pieces[i].tex) {
            SDL_DestroyTexture(pz->pieces[i].tex);
            pz->pieces[i].tex = NULL;
        }
        i++;
    }
}

/*─────────────────────────────────────────────────────────────
 *  HANDLE EVENTS (drag-and-drop)
 *─────────────────────────────────────────────────────────────*/
void handleEventsPuzzle(PuzzleMini *pz, SDL_Event *e)
{
    int mx, my, cx, cy, hcx, hcy, i;
    PuzzlePiece *p;

    if (pz->actif == 0 || pz->termine) return;

    if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT) {
        mx = e->button.x; my = e->button.y;
        /* Priorite a la piece du dessus (indice le plus haut) */
        i = PZ_NB_PIECES - 1;
        while (i >= 0) {
            p = &pz->pieces[i];
            if (!p->placed &&
                mx >= p->dst.x && mx < p->dst.x + PZ_PIECE_W &&
                my >= p->dst.y && my < p->dst.y + PZ_PIECE_H) {
                p->dragging = 1;
                p->dx = mx - p->dst.x;
                p->dy = my - p->dst.y;
                break;
            }
            i--;
        }
    }

    if (e->type == SDL_MOUSEMOTION) {
        i = 0;
        while (i < PZ_NB_PIECES) {
            if (pz->pieces[i].dragging) {
                pz->pieces[i].dst.x = e->motion.x - pz->pieces[i].dx;
                pz->pieces[i].dst.y = e->motion.y - pz->pieces[i].dy;
            }
            i++;
        }
    }

    if (e->type == SDL_MOUSEBUTTONUP && e->button.button == SDL_BUTTON_LEFT) {
        i = 0;
        while (i < PZ_NB_PIECES) {
            p = &pz->pieces[i];
            if (p->dragging) {
                p->dragging = 0;
                cx  = p->dst.x + PZ_PIECE_W / 2;
                cy  = p->dst.y + PZ_PIECE_H / 2;
                hcx = pz->hole_dst.x + PZ_PIECE_W / 2;
                hcy = pz->hole_dst.y + PZ_PIECE_H / 2;

                if (abs(cx - hcx) < PZ_PIECE_W / 2 &&
                    abs(cy - hcy) < PZ_PIECE_H / 2) {
                    /* Piece deposee dans le trou */
                    p->dst    = pz->hole_dst;
                    p->placed = 1;
                    pz->termine      = 1;
                    pz->succes       = p->correct;
                    pz->result_start = SDL_GetTicks();
                    pz->anim_alpha   = 0.0f;
                    /* coeurs_gagnes : 1 si correct, 0 si faux */
                    pz->coeurs_gagnes = p->correct ? 1 : 0;
                } else {
                    /* Retour a l origine */
                    p->dst = p->origin;
                }
            }
            i++;
        }
    }
}

/*─────────────────────────────────────────────────────────────
 *  UPDATE
 *─────────────────────────────────────────────────────────────*/
void updatePuzzle(PuzzleMini *pz, int dtMs, Joueur *j,
                  Mix_Music *musL2, Mix_Music *musEchec)
{
    float t;

    if (pz->actif == 0) return;

    /* Timer compte a rebours */
    if (!pz->termine) {
        pz->time_left = PZ_TIMER_TOTAL -
                        (SDL_GetTicks() - pz->start_ticks) / 1000.0f;
        if (pz->time_left <= 0.0f) {
            pz->time_left    = 0.0f;
            pz->termine      = 1;
            pz->succes       = 0;
            pz->coeurs_gagnes = 0;
            pz->result_start = SDL_GetTicks();
        }
    }

    /* Animation alpha du resultat */
    if (pz->termine) {
        t = (SDL_GetTicks() - pz->result_start) / 1000.0f;
        pz->anim_alpha = (t > 1.0f) ? 1.0f : t;

        /* Apres 2.5s : fermer le puzzle et appliquer les coeurs */
        if (t > 2.5f) {
            pz->actif = 0;
            if (pz->coeurs_gagnes > 0) {
                /* Restaurer les coeurs gagnes et relancer le combat */
                j->coeurs = pz->coeurs_gagnes;
                if (j->coeurs > j->coeurs_max)
                    j->coeurs = j->coeurs_max;
                j->etat        = ETAT_VIVANT;
                j->blesseTimer = 0;
                /* Repositionner le joueur */
                j->x       = 80.0f;
                j->y       = (float)(GROUND_Y - JOUEUR_H);
                j->groundY = j->y;
                j->vy      = 0;
                j->up      = 0;
                j->jumping = 0;
                playMusic(musL2);
            } else {
                /* 0 coeurs : game over */
                j->coeurs = 0;
                j->etat   = ETAT_MORT;
                playMusic(musEchec);
            }
        }
    }

    (void)dtMs;
}

/*─────────────────────────────────────────────────────────────
 *  RENDER
 *─────────────────────────────────────────────────────────────*/
void renderPuzzle(SDL_Renderer *ren, PuzzleMini *pz,
                  TTF_Font *font, TTF_Font *fontSm)
{
    SDL_Rect fond, img_dst, hole_rect, piece_rect, border, timerbar;
    int i;
    char buf[64];
    float ratio;
    SDL_Color blanc, jaune, vert, rouge, gris;

    if (pz->actif == 0) return;

    blanc.r=255; blanc.g=255; blanc.b=255; blanc.a=255;
    jaune.r=255; jaune.g=210; jaune.b=50;  jaune.a=255;
    vert.r =60;  vert.g =220; vert.b =80;  vert.a =255;
    rouge.r=220; rouge.g=50;  rouge.b=50;  rouge.a=255;
    gris.r =140; gris.g =140; gris.b =140; gris.a =255;

    /* ── Fond semi-transparent sur tout l ecran ── */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 10, 210);
    fond.x=0; fond.y=0; fond.w=SCREEN_W; fond.h=SCREEN_H;
    SDL_RenderFillRect(ren, &fond);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    /* ── Titre ── */
    drawText(ren, font, "=== PUZZLE : PLACE LA BONNE PIECE ===",
             SCREEN_W/2 - 280, 14, jaune);

    /* ── Image puzzle ── */
    img_dst.x = PZ_IMG_X; img_dst.y = PZ_IMG_Y;
    img_dst.w = PZ_IMG_W; img_dst.h = PZ_IMG_H;
    if (pz->puzzle_tex)
        SDL_RenderCopy(ren, pz->puzzle_tex, NULL, &img_dst);

    /* ── Bordure image ── */
    SDL_SetRenderDrawColor(ren, 180, 120, 255, 255);
    border.x = PZ_IMG_X - 2; border.y = PZ_IMG_Y - 2;
    border.w = PZ_IMG_W + 4; border.h = PZ_IMG_H + 4;
    SDL_RenderDrawRect(ren, &border);

    /* ── Trou (cache la region manquante) ── */
    i = 0;
    while (i < PZ_NB_PIECES) {
        if (pz->pieces[i].placed && pz->pieces[i].correct) break;
        i++;
    }
    if (i >= PZ_NB_PIECES) {
        /* Le trou n est pas encore rempli correctement */
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 180 + (int)(40 * sinf(SDL_GetTicks() / 400.0f)));
        hole_rect = pz->hole_dst;
        SDL_RenderFillRect(ren, &hole_rect);
        SDL_SetRenderDrawColor(ren, 200, 180, 255, 180);
        SDL_RenderDrawRect(ren, &hole_rect);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
        drawText(ren, fontSm, "?",
                 pz->hole_dst.x + PZ_PIECE_W/2 - 6,
                 pz->hole_dst.y + PZ_PIECE_H/2 - 10, blanc);
    }

    /* ── Pieces a drag ── */
    i = 0;
    while (i < PZ_NB_PIECES) {
        if (!pz->pieces[i].placed) {
            piece_rect = pz->pieces[i].dst;

            /* Bordure de piece */
            if (pz->pieces[i].dragging) {
                SDL_SetRenderDrawColor(ren, 255, 220, 60, 255);
            } else {
                SDL_SetRenderDrawColor(ren, 140, 100, 220, 255);
            }
            border.x = piece_rect.x - 2; border.y = piece_rect.y - 2;
            border.w = PZ_PIECE_W + 4;   border.h = PZ_PIECE_H + 4;
            SDL_RenderDrawRect(ren, &border);

            if (pz->pieces[i].tex)
                SDL_RenderCopy(ren, pz->pieces[i].tex, NULL, &piece_rect);

            /* Numero */
            snprintf(buf, sizeof(buf), "[%d]", i + 1);
            drawText(ren, fontSm, buf,
                     piece_rect.x + 4, piece_rect.y + 4, jaune);
        }
        i++;
    }

    /* ── Instruction ── */
    drawText(ren, fontSm, "Glisse la piece correcte dans le trou !",
             SCREEN_W/2 - 200, PZ_IMG_Y + PZ_IMG_H + 10, gris);

    /* ── Timer bar ── */
    ratio = pz->time_left / PZ_TIMER_TOTAL;
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;

    timerbar.x = PZ_IMG_X; timerbar.y = PZ_IMG_Y + PZ_IMG_H + 30;
    timerbar.w = PZ_IMG_W; timerbar.h = 16;
    SDL_SetRenderDrawColor(ren, 40, 40, 60, 255);
    SDL_RenderFillRect(ren, &timerbar);

    timerbar.w = (int)(PZ_IMG_W * ratio);
    SDL_SetRenderDrawColor(ren,
                           (int)(255 * (1.0f - ratio)),
                           (int)(255 * ratio), 80, 255);
    SDL_RenderFillRect(ren, &timerbar);

    snprintf(buf, sizeof(buf), "%.0fs", pz->time_left);
    drawText(ren, fontSm, buf,
             PZ_IMG_X + PZ_IMG_W + 8,
             PZ_IMG_Y + PZ_IMG_H + 28,
             pz->time_left < 6.0f ? rouge : blanc);

    /* ── Indicateur coeurs disponibles ── */
    drawText(ren, fontSm, "1 bonne reponse = 1 coeur regagne",
             SCREEN_W/2 - 180,
             PZ_IMG_Y + PZ_IMG_H + 52, gris);

    /* ── Ecran resultat ── */
    if (pz->termine) {
        SDL_Rect res;
        Uint8 alpha;

        alpha = (Uint8)(pz->anim_alpha * 220.0f);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        res.x = SCREEN_W/2 - 280; res.y = SCREEN_H/2 - 80;
        res.w = 560; res.h = 160;
        if (pz->succes)
            SDL_SetRenderDrawColor(ren, 0, 120, 0, alpha);
        else
            SDL_SetRenderDrawColor(ren, 160, 0, 0, alpha);
        SDL_RenderFillRect(ren, &res);
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

        if (pz->succes) {
            snprintf(buf, sizeof(buf), "BRAVO ! +%d COEUR(S) REGAGNE(S) !",
                     pz->coeurs_gagnes);
            drawText(ren, font, buf,
                     SCREEN_W/2 - 240, SCREEN_H/2 - 40, vert);
            drawText(ren, fontSm, "Reprends le combat !",
                     SCREEN_W/2 - 110, SCREEN_H/2 + 15, blanc);
        } else {
            drawText(ren, font, "MAUVAISE PIECE !",
                     SCREEN_W/2 - 160, SCREEN_H/2 - 40, rouge);
            drawText(ren, fontSm, "0 coeur regagne -> GAME OVER",
                     SCREEN_W/2 - 160, SCREEN_H/2 + 15, gris);
        }
    }
}
