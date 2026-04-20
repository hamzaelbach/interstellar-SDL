/*=============================================================
 *  ennemilev1.c  – Ennemis Level 1 style Mario
 *
 *  Principe :
 *    - L ennemi patrouille sur une plateforme (limG / limD)
 *    - Le joueur saute DESSUS (par le haut, vy > 0) -> tue l ennemi
 *      -> joueur rebondit + gagne un coeur
 *    - Le joueur touche l ennemi par le cote -> perd un coeur
 *
 *  Animation sprite sheet 256x256, 4 lignes x 5 colonnes :
 *    Ligne 0 : mort / blesse / neutralise  (3 frames)
 *    Ligne 1 : deplacement                 (5 frames)
 *    Ligne 2 : saut                        (4 frames)
 *    Ligne 3 : attaque                     (4 frames)
 *
 *  guide Animation :
 *    posSprite.y = direction * posSprite.h   (ligne selon direction)
 *    posSprite.x avance frame par frame
 *
 *  Contraintes profs :
 *    - Pas de static, enum, bool, variables globales
 *=============================================================*/
#include "header.h"

/*─────────────────────────────────────────────────────────────
 *  INIT
 *─────────────────────────────────────────────────────────────*/
void initEnnemisL1(GameState *gs)
{
    int i;
    EnnemilL1 *e;

    /* Ennemi 0 : patrouille plateforme basse gauche */
    e            = &gs->ennemisL1[0];
    e->x         = 160.0f;
    e->y         = (float)(GROUND_Y - EL1_H - 5);
    e->vitesse   = 1.8f;
    e->dir       = DIR_DROITE;
    e->limG      = 80.0f;
    e->limD      = 340.0f;
    e->actif     = 1;
    e->etat      = ETAT_VIVANT;
    e->mortTimer = 0;
    e->mode      = EL1_ANIM_MARCHE;
    e->frame     = 0;
    e->animTimer = 0;
    e->animDelay = 120;
    /* posSprite : guide Animation posSprite.y = direction * posSprite.h
     * direction DR = 1 -> ligne 1 (deplacement) * EL1_FRAME_H           */
    e->posSprite.x = 0;
    e->posSprite.y = EL1_ROW_MARCHE * EL1_FRAME_H;
    e->posSprite.w = EL1_FRAME_W;
    e->posSprite.h = EL1_FRAME_H;
    e->posEcran    = (SDL_Rect){(int)e->x, (int)e->y, EL1_W, EL1_H};

    /* Ennemi 1 : patrouille zone milieu */
    e            = &gs->ennemisL1[1];
    e->x         = 560.0f;
    e->y         = (float)(GROUND_Y - EL1_H - 5);
    e->vitesse   = 2.2f;
    e->dir       = DIR_GAUCHE;
    e->limG      = 450.0f;
    e->limD      = 720.0f;
    e->actif     = 1;
    e->etat      = ETAT_VIVANT;
    e->mortTimer = 0;
    e->mode      = EL1_ANIM_MARCHE;
    e->frame     = 0;
    e->animTimer = 0;
    e->animDelay = 100;
    e->posSprite.x = 0;
    e->posSprite.y = EL1_ROW_MARCHE * EL1_FRAME_H;
    e->posSprite.w = EL1_FRAME_W;
    e->posSprite.h = EL1_FRAME_H;
    e->posEcran    = (SDL_Rect){(int)e->x, (int)e->y, EL1_W, EL1_H};

    for (i = 0; i < MAX_ENNEMIS_L1; i++)
        gs->ennemisL1[i].posEcran = (SDL_Rect){
            (int)gs->ennemisL1[i].x,
            (int)gs->ennemisL1[i].y,
            EL1_W, EL1_H
        };
}

/*─────────────────────────────────────────────────────────────
 *  UPDATE UN ENNEMI L1
 *─────────────────────────────────────────────────────────────*/
void updateEnnemilL1(EnnemilL1 *e, int dtMs)
{
    int nb, row;

    if (e->actif == 0) return;

    /* Mort : timer avant disparition */
    if (e->etat == ETAT_MORT) {
        e->mortTimer -= dtMs;
        if (e->mortTimer <= 0) e->actif = 0;
        /* Reste sur animation mort */
        e->posSprite.y = EL1_ROW_MORT * EL1_FRAME_H;
        e->posSprite.w = EL1_FRAME_W;
        e->posSprite.h = EL1_FRAME_H;
        return;
    }

    /* Deplacement aleatoire (guide Deplacement aléatoire) :
     * si x > PosMax -> direction gauche
     * si x < PosMin -> direction droite                        */
    if (e->x > e->limD) e->dir = DIR_GAUCHE;
    if (e->x < e->limG) e->dir = DIR_DROITE;
    e->x += e->dir * e->vitesse;

    /* Choix ligne et nb frames selon mode */
    if (e->mode == EL1_ANIM_MORT) {
        nb  = EL1_NB_MORT;
        row = EL1_ROW_MORT;
    } else if (e->mode == EL1_ANIM_SAUT) {
        nb  = EL1_NB_SAUT;
        row = EL1_ROW_SAUT;
    } else if (e->mode == EL1_ANIM_ATTAQUE) {
        nb  = EL1_NB_ATTAQUE;
        row = EL1_ROW_ATTAQUE;
    } else {
        nb  = EL1_NB_MARCHE;
        row = EL1_ROW_MARCHE;
    }

    /* Avance la frame selon le timer */
    e->animTimer += dtMs;
    if (e->animTimer >= e->animDelay) {
        e->animTimer = 0;
        e->frame     = (e->frame + 1) % nb;
    }

    /* guide Animation :
     * posSprite.x = frame * posSprite.w  (colonne)
     * posSprite.y = row * posSprite.h    (ligne selon mode/direction) */
    e->posSprite.x = e->frame * EL1_FRAME_W;
    e->posSprite.y = row * EL1_FRAME_H;
    e->posSprite.w = EL1_FRAME_W;
    e->posSprite.h = EL1_FRAME_H;

    /* Mise a jour posEcran */
    e->posEcran.x = (int)e->x;
    e->posEcran.y = (int)e->y;
    e->posEcran.w = EL1_W;
    e->posEcran.h = EL1_H;
}

/*─────────────────────────────────────────────────────────────
 *  UPDATE TOUS LES ENNEMIS L1
 *─────────────────────────────────────────────────────────────*/
void updateAllEnnemisL1(GameState *gs, int dtMs)
{
    int i;
    for (i = 0; i < MAX_ENNEMIS_L1; i++)
        updateEnnemilL1(&gs->ennemisL1[i], dtMs);
}

/*─────────────────────────────────────────────────────────────
 *  JOUEUR SAUTE SUR ENNEMI L1 (style Mario)
 *  Condition : joueur vient d en haut (vy > 0)
 *              bas joueur <= haut ennemi + marge
 *  Retour : 1 si ennemi tue (joueur doit gagner un coeur)
 *─────────────────────────────────────────────────────────────*/
int joueurSauteEnnemiL1(GameState *gs, Joueur *j)
{
    int i;
    SDL_Rect ebb;
    EnnemilL1 *e;

    for (i = 0; i < MAX_ENNEMIS_L1; i++) {
        e = &gs->ennemisL1[i];
        if (e->actif == 0 || e->etat == ETAT_MORT) continue;

        ebb.x = (int)e->x;
        ebb.y = (int)e->y;
        ebb.w = EL1_W;
        ebb.h = EL1_H;

        if (aabb(j->bb, ebb) && j->vy > 0) {
            /* Joueur vient d en haut : bas joueur dans la moitie haute ennemi */
            if (j->bb.y + j->bb.h <= ebb.y + ebb.h / 2 + 12) {
                /* Tue l ennemi */
                e->etat      = ETAT_MORT;
                e->mortTimer = 700;
                e->mode      = EL1_ANIM_MORT;
                e->frame     = 0;
                e->animTimer = 0;
                e->posSprite.y = EL1_ROW_MORT * EL1_FRAME_H;
                e->posSprite.x = 0;
                /* Rebond joueur */
                j->vy  = JUMP_FORCE_VAL * 0.6f;
                j->up  = 1;
                j->jumping = 1;
                return 1;  /* joueur gagne un coeur */
            }
        }
    }
    return 0;
}

/*─────────────────────────────────────────────────────────────
 *  ENNEMI L1 TOUCHE JOUEUR (par le cote)
 *  Retour : 1 si collision laterale (joueur perd coeur)
 *─────────────────────────────────────────────────────────────*/
int ennemiL1ToucheJoueur(GameState *gs, SDL_Rect joueur_bb)
{
    int i;
    SDL_Rect ebb;
    EnnemilL1 *e;

    for (i = 0; i < MAX_ENNEMIS_L1; i++) {
        e = &gs->ennemisL1[i];
        if (e->actif == 0 || e->etat == ETAT_MORT) continue;

        ebb.x = (int)e->x;
        ebb.y = (int)e->y;
        ebb.w = EL1_W;
        ebb.h = EL1_H;

        if (aabb(joueur_bb, ebb)) {
            /* Collision laterale : bas joueur n est PAS dans la moitie haute */
            if (joueur_bb.y + joueur_bb.h > ebb.y + ebb.h / 2 + 12)
                return 1;
        }
    }
    return 0;
}

/*─────────────────────────────────────────────────────────────
 *  RENDU ENNEMIS L1
 *─────────────────────────────────────────────────────────────*/
void renderEnnemisL1(SDL_Renderer *ren, GameState *gs)
{
    int i;
    EnnemilL1 *e;
    SDL_RendererFlip flip;

    for (i = 0; i < MAX_ENNEMIS_L1; i++) {
        e = &gs->ennemisL1[i];
        if (e->actif == 0) continue;

        /* Flip horizontal selon direction */
        flip = (e->dir == DIR_DROITE) ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;

        if (gs->texEnnemilL1 != NULL) {
            /* Teinte grise si mort */
            if (e->etat == ETAT_MORT)
                SDL_SetTextureColorMod(gs->texEnnemilL1, 80, 80, 80);
            else
                SDL_SetTextureColorMod(gs->texEnnemilL1, 255, 255, 255);

            SDL_RenderCopyEx(ren, gs->texEnnemilL1,
                             &e->posSprite, &e->posEcran,
                             0, NULL, flip);
        } else {
            /* Fallback : carre rouge/gris */
            if (e->etat == ETAT_MORT)
                drawRect(ren, e->posEcran.x, e->posEcran.y,
                         EL1_W, EL1_H, (SDL_Color){80,80,80,255});
            else
                drawRect(ren, e->posEcran.x, e->posEcran.y,
                         EL1_W, EL1_H, (SDL_Color){200,50,50,255});
        }
    }
}
