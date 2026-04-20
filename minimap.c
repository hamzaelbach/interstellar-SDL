/*=============================================================
 *  minimap.c  – Minimap + collision pixel parfaite
 *  Conforme au guide prof Atelier Minimap
 *=============================================================*/
#include "header.h"

/*──────────────────────────────────────────────────────────────
 *  INIT MINIMAP
 *  Champs utilises (guide prof) :
 *    backgroundTexture : image miniature du fond
 *    minimapPosition   : position/taille de la minimap a l'ecran
 *    playerTexture     : image du joueur (ou point rouge)
 *    playerPosition    : position du joueur sur la minimap
 *──────────────────────────────────────────────────────────────*/
void initMinimap(Minimap *m, SDL_Renderer *renderer)
{
    m->backgroundTexture = IMG_LoadTexture(renderer, PATH_IMG_MINI_BG);
    m->playerTexture     = IMG_LoadTexture(renderer, PATH_IMG_MINI_J);
    m->map_mask          = IMG_Load(PATH_IMG_MAP_MASK);

    if (!m->backgroundTexture || !m->playerTexture || !m->map_mask)
        printf("Avertissement : images minimap introuvables\n");

    /* Position et taille de la minimap a l'ecran */
    m->minimapPosition.x = SCREEN_W - 260;
    m->minimapPosition.y = 20;
    m->minimapPosition.w = 240;
    m->minimapPosition.h = 140;

    /* Taille du joueur miniature */
    m->playerPosition.w = 18;
    m->playerPosition.h = 18;
}

/*──────────────────────────────────────────────────────────────
 *  MAJMinimap : calcul position joueur sur la minimap
 *  Version avec scrollX entier (utilisee dans main.c)
 *──────────────────────────────────────────────────────────────*/
void MAJMinimap(Minimap *m, SDL_Rect posJ, int scrollX)
{
    int worldX = posJ.x + scrollX;
    int worldW = 2500;   /* largeur totale du monde */

    int xm = (worldX * m->minimapPosition.w) / worldW;
    int ym = (posJ.y  * m->minimapPosition.h) / SCREEN_H;

    m->playerPosition.x = m->minimapPosition.x + xm;
    m->playerPosition.y = m->minimapPosition.y + ym;
}

/*──────────────────────────────────────────────────────────────
 *  MAJMinimapCamera : version exacte du guide prof Minimap
 *
 *  void MAJMinimap(SDL_Rect posJoueur, Minimap* m,
 *                  SDL_Rect camera, int redimensionnement)
 *
 *  posJoueurABS.x = posJoueur.x + camera.x
 *  posJoueurABS.y = posJoueur.y + camera.y
 *  playerPosition.x = minimapPosition.x
 *                   + posJoueurABS.x * redimensionnement / 100
 *  playerPosition.y = minimapPosition.y
 *                   + posJoueurABS.y * redimensionnement / 100
 *──────────────────────────────────────────────────────────────*/
void MAJMinimapCamera(SDL_Rect posJoueur, Minimap *m,
                      SDL_Rect camera, int redimensionnement)
{
    SDL_Rect posJoueurABS;

    /* Calcul de la position absolue du joueur par rapport au background */
    posJoueurABS.x = posJoueur.x + camera.x;
    posJoueurABS.y = posJoueur.y + camera.y;

    /* Projection sur la minimap avec le facteur de redimensionnement */
    m->playerPosition.x = m->minimapPosition.x
                        + (posJoueurABS.x * redimensionnement) / 100;
    m->playerPosition.y = m->minimapPosition.y
                        + (posJoueurABS.y * redimensionnement) / 100;
}

/*──────────────────────────────────────────────────────────────
 *  afficher (guide prof Minimap section 4)
 *  SDL_RenderCopy(renderer, m.backgroundTexture, NULL, &m.minimapPosition)
 *  SDL_RenderCopy(renderer, m.playerTexture,     NULL, &m.playerPosition)
 *──────────────────────────────────────────────────────────────*/
void afficherMinimap(Minimap m, SDL_Renderer *ren,
                     SDL_RendererFlip flip_j)
{
    /* Fond semi-transparent */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 130);
    SDL_RenderFillRect(ren, &m.minimapPosition);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

    /* Affichage du fond miniature (backgroundTexture) */
    if (m.backgroundTexture)
        SDL_RenderCopy(ren, m.backgroundTexture, NULL, &m.minimapPosition);

    /* Cadre */
    SDL_SetRenderDrawColor(ren, 180, 180, 180, 255);
    SDL_RenderDrawRect(ren, &m.minimapPosition);

    /* Affichage du joueur miniature (playerTexture) */
    if (m.playerTexture)
        SDL_RenderCopyEx(ren, m.playerTexture, NULL,
                         &m.playerPosition, 0, NULL, flip_j);
    else {
        /* Fallback : point cyan */
        SDL_SetRenderDrawColor(ren, 0, 220, 255, 255);
        SDL_RenderFillRect(ren, &m.playerPosition);
    }
}

/*──────────────────────────────────────────────────────────────
 *  getPixel + CollisionParfaite (guide CollisionParfaite)
 *──────────────────────────────────────────────────────────────*/
SDL_Color getPixel(SDL_Surface *surface, int x, int y)
{
    SDL_Color color = {255, 255, 255, 255};
    if (!surface) return color;
    if (x < 0 || x >= surface->w || y < 0 || y >= surface->h)
        return color;

    Uint8 *p = (Uint8*)surface->pixels
             + y * surface->pitch
             + x * surface->format->BytesPerPixel;
    Uint32 pv = 0;
    memcpy(&pv, p, surface->format->BytesPerPixel);
    SDL_GetRGB(pv, surface->format, &color.r, &color.g, &color.b);
    return color;
}

int CollisionParfaite(SDL_Surface *mask, SDL_Rect posJ)
{
    if (!mask) return 0;
    int X[8], Y[8];
    X[0]=posJ.x;            Y[0]=posJ.y;
    X[1]=posJ.x+posJ.w/2;   Y[1]=posJ.y;
    X[2]=posJ.x+posJ.w;     Y[2]=posJ.y;
    X[3]=posJ.x;             Y[3]=posJ.y+posJ.h/2;
    X[4]=posJ.x;             Y[4]=posJ.y+posJ.h;
    X[5]=posJ.x+posJ.w/2;   Y[5]=posJ.y+posJ.h;
    X[6]=posJ.x+posJ.w;     Y[6]=posJ.y+posJ.h;
    X[7]=posJ.x+posJ.w;     Y[7]=posJ.y+posJ.h/2;

    for (int i = 0; i < 8; i++) {
        SDL_Color c = getPixel(mask, X[i], Y[i]);
        if (c.r < 50 && c.g < 50 && c.b < 50) return 1;
    }
    return 0;
}

/*──────────────────────────────────────────────────────────────
 *  Liberer (guide prof Minimap section 5)
 *──────────────────────────────────────────────────────────────*/
void libererMinimap(Minimap *m)
{
    if (m->backgroundTexture) {
        SDL_DestroyTexture(m->backgroundTexture);
        m->backgroundTexture = NULL;
    }
    if (m->playerTexture) {
        SDL_DestroyTexture(m->playerTexture);
        m->playerTexture = NULL;
    }
    if (m->map_mask) {
        SDL_FreeSurface(m->map_mask);
        m->map_mask = NULL;
    }
}
