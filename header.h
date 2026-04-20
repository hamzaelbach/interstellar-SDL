/*=============================================================
 *  header.h  - Header unifie
 *  Level 1 : style Mario  – plateformes + pieces + coeurs
 *             ennemis L1 (sauter dessus) + trou noir
 *  Level 2 : combat joueur vs 3 ennemis + obstacle mur mobile
 *=============================================================*/
#ifndef HEADER_H
#define HEADER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

/*─────────────────────────────────────────────────────────────
 *  ECRAN
 *─────────────────────────────────────────────────────────────*/
#define SCREEN_W        1100
#define SCREEN_H        650
#define GROUND_Y        540
#define FPS_CAP         16

/*─────────────────────────────────────────────────────────────
 *  JEU
 *─────────────────────────────────────────────────────────────*/
#define NB_ENNEMIS          3
#define MAX_BULLETS         20
#define MAX_PIECES          10
#define MAX_OBS_L1          6
#define GRAVITY_VAL         0.55f
#define JUMP_FORCE_VAL      (-15.0f)
#define AI_DELAY_MS         3000
#define PIECE_VITESSE_BONUS 0.8f
#define INVINCIBLE_MS       1500

/*─────────────────────────────────────────────────────────────
 *  TROU NOIR
 *─────────────────────────────────────────────────────────────*/
#define TROU_X          1040
#define TROU_Y          320
#define TROU_R          52
#define TROU_ASPIRE_MS  1200
#define TROU_TRANS_MS   800
/* Sprite sheet : 8 frames en ligne de 128x128 */
#define TROU_FRAME_W    128
#define TROU_FRAME_H    128
#define TROU_NB_FRAMES  8
#define TROU_ANIM_DELAY 80
/* Etats */
#define TROU_INACTIF  0
#define TROU_VISIBLE  1
#define TROU_ASPIRE   2
#define TROU_TRANS    3
#define TROU_PUZZLE   4
#define TROU_DONE     5

/*─────────────────────────────────────────────────────────────
 *  TAILLES
 *─────────────────────────────────────────────────────────────*/
#define JOUEUR_W    256
#define JOUEUR_H    256
#define ENNEMI_W    256
#define ENNEMI_H    256
#define COEUR_W     28
#define COEUR_H     28
#define BULLET_W    16
#define BULLET_H    9
#define PIECE_W     28
#define PIECE_H     28
#define OBS_FIXE_W  60
#define OBS_FIXE_H  60
#define OBS_MOB_W   80
#define OBS_MOB_H   40
#define OBS2_W      28

/*─────────────────────────────────────────────────────────────
 *  SPRITE SHEET ENNEMI L2  (2 lignes x 4 colonnes)
 *─────────────────────────────────────────────────────────────*/
#define E_FRAME_W      768
#define E_FRAME_H      448
#define E_ROW_MORT     0
#define E_NB_MORT      4
#define E_ROW_MARCHE   0
#define E_NB_MARCHE    4
#define E_ROW_TIR      1
#define E_NB_TIR       4

/*─────────────────────────────────────────────────────────────
 *  SPRITE SHEET ENNEMI L1  (2 lignes x 4 cols)
 *─────────────────────────────────────────────────────────────*/
#define EL1_FRAME_W     768
#define EL1_FRAME_H     448
#define EL1_ROW_MORT    0
#define EL1_NB_MORT     4
#define EL1_ROW_MARCHE  1
#define EL1_NB_MARCHE   4
#define EL1_ROW_SAUT    1
#define EL1_NB_SAUT     4
#define EL1_ROW_ATTAQUE 1
#define EL1_NB_ATTAQUE  4
#define EL1_W           256
#define EL1_H           256
#define MAX_ENNEMIS_L1  2

/*─────────────────────────────────────────────────────────────
 *  PLATEFORMES
 *─────────────────────────────────────────────────────────────*/
#define PLATFORM_FIXE    0
#define PLATFORM_MOBILE  1
#define PLATFORM_BREAK   2
#define MAX_PLATFORMS    10

/*─────────────────────────────────────────────────────────────
 *  COEURS ITEMS (wave)
 *─────────────────────────────────────────────────────────────*/
#define MAX_COEURS_ITEMS 3

/*─────────────────────────────────────────────────────────────
 *  MAP SCROLLABLE
 *─────────────────────────────────────────────────────────────*/
#define MAP_W           3000   /* largeur totale de la map L1 */

/*─────────────────────────────────────────────────────────────
 *  PUZZLE DRAG-AND-DROP (Level 2)
 *─────────────────────────────────────────────────────────────*/
#define PZ_NB_PIECES    3      /* 3 choix (1 correct) */
#define PZ_PIECE_W      150
#define PZ_PIECE_H      110
#define PZ_PIECE_GAP    30
#define PZ_IMG_W        500
#define PZ_IMG_H        340
#define PZ_IMG_X        ((SCREEN_W - PZ_IMG_W) / 2)
#define PZ_IMG_Y        60
#define PZ_HOLE_MARGIN  30
#define PZ_NB_IMAGES    3     /* puzzle1.jpg / puzzle2.jpg / puzzle3.jpg */
#define PZ_TIMER_TOTAL  25.0f /* secondes */

/*─────────────────────────────────────────────────────────────
 *  CHEMINS PUZZLE
 *─────────────────────────────────────────────────────────────*/
#define PATH_IMG_JOUEUR      "assets/joueur_run.png"
#define PATH_IMG_JOUEUR_RUNL "assets/joueur_runL.png"
#define PATH_IMG_JOUEUR_JUMP "assets/joueur_jump.png"
#define PATH_IMG_JOUEUR_JUMPL "assets/joueur_jumpL.png"
#define PATH_IMG_ENNEMI_R    "assets/enemi/enemi.png"
#define PATH_IMG_ENNEMI_L    "assets/enemi/enemiL.png"
#define PATH_IMG_ENNEMI_L1   "assets/enemi/enemi.png"
#define PATH_IMG_COEUR       "assets/coeur.png"
#define PATH_IMG_PIECE       "assets/piece.png"
#define PATH_IMG_OBS_FIXE    "assets/obstacle_fixe.png"
#define PATH_IMG_OBS_MOB     "assets/obstacle_mobile.png"
#define PATH_IMG_OBS2        "assets/obstacle2.png"
#define PATH_IMG_PLATFORM_F  "assets/platform_fixe.png"
#define PATH_IMG_PLATFORM_M  "assets/platform_mobile.png"
#define PATH_IMG_PLATFORM_B  "assets/platform_break.png"
#define PATH_IMG_BG1         "assets/bg1.png"
#define PATH_IMG_BG2         "assets/bg2.png"
#define PATH_IMG_TROU_NOIR   "assets/trou_noir.png"
#define PATH_IMG_MINI_BG     "assets/minimap_bg.png"
#define PATH_IMG_MINI_J      "assets/mini_joueur.png"
#define PATH_IMG_MAP_MASK    "assets/map_mask.png"
#define PATH_FONT            "assets/font.ttf"
#define PATH_FONT_SYS        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
#define PATH_FONT_SYS_SM     "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
#define PATH_MUS_L1          "audio/musique_l1.mp3"
#define PATH_MUS_L2          "audio/musique_l2.mp3"
#define PATH_MUS_VIC         "audio/victoire.mp3"
#define PATH_MUS_ECHEC       "audio/echec.mp3"
#define PATH_SND_SAUT        "audio/saut.wav"
#define PATH_SND_BLESSE      "audio/blesse.wav"
#define PATH_SND_TIR         "audio/tir.wav"
#define PATH_SND_MORT        "audio/mort.wav"
#define PATH_SND_PIECE       "audio/piece.wav"
#define PATH_SND_TROU        "audio/trou_noir.wav"
#define PATH_SND_ECRASE      "audio/ecrase.wav"
#define PATH_PZ_IMG1         "assets/puzzle1.jpg"
#define PATH_PZ_IMG2         "assets/puzzle2.jpg"
#define PATH_PZ_IMG3         "assets/puzzle3.jpg"
#define PATH_PUZZLESDL       "./PuzzleSDL/interstellar_puzzle"

/*─────────────────────────────────────────────────────────────
 *  CONSTANTES (pas d enum – contrainte profs)
 *─────────────────────────────────────────────────────────────*/
#define LEVEL_1      1
#define LEVEL_2      2
typedef int GameLevel;

#define ETAT_VIVANT  0
#define ETAT_BLESSE  1
#define ETAT_MORT    2
typedef int Etat;

#define DIR_DROITE   1
#define DIR_GAUCHE   (-1)
typedef int Direction;

#define ANIM_COURSE   0
#define ANIM_ATTAQUE  1
#define ANIM_MORT     2
#define ANIM_SAUT     3
typedef int AnimMode;

#define EL1_ANIM_MARCHE  0
#define EL1_ANIM_SAUT    1
#define EL1_ANIM_ATTAQUE 2
#define EL1_ANIM_MORT    3
typedef int AnimModeL1;

/*─────────────────────────────────────────────────────────────
 *  STRUCTURES
 *─────────────────────────────────────────────────────────────*/

/* Animation sprite sheet (guide Animation) */
typedef struct {
    SDL_Texture *sprite;
    SDL_Rect     posSprite;  /* quelle frame du sprite sheet */
    SDL_Rect     posEcran;   /* ou afficher a l ecran        */
    AnimMode     mode;
    int          frame, timer, delay;
} Animation;

/* ── JOUEUR ── */
typedef struct {
    float     x, y;
    float     vitesse, vitesse_base;
    float     vy;
    int       up;       /* 0=sol 1=montee 2=descente */
    int       jumping;
    float     groundY;
    SDL_Rect  bb;
    Direction direction;
    int       coeurs, coeurs_max;
    Etat      etat;
    int       blesseTimer;
    Animation anim;
    SDL_Texture *texRunR;
    SDL_Texture *texRunL;
    SDL_Texture *texJumpR;
    SDL_Texture *texJumpL;
    int       runFrameW, runFrameH;
    int       jumpFrameW, jumpFrameH;
    int       tirTimer, tirDelay, attacking;
    int       nb_pieces;
} Joueur;

/* ── ENNEMI L2 ── */
typedef struct {
    float     x, y, vitesse;
    float     vy;
    int       up;
    int       jumping;
    float     groundY;
    SDL_Rect  bb;
    Direction direction;
    int       actif;
    int       coeurs, coeurs_max;
    Etat      etat;
    int       blesseTimer;
    int       score, type;
    int       followMode;
    Uint32    startTime;
    int       randTimer, randDuration;
    float     trajAngle;
    float     scaleX, scaleY;
    int       scaleDir;
    SDL_Texture *texDroite;
    SDL_Texture *texGauche;
    Animation anim;
    int       tirTimer, tirDelay;
} Ennemi;

/* ── PROJECTILE ── */
typedef struct {
    float    x, y, vx, vy;
    SDL_Rect bb;
    int      actif, owner;
} Projectile;

/* ── OBSTACLE L1 ── */
typedef struct {
    float    x, y;
    int      w, h;
    int      mobile;
    float    vitesse;
    int      dir;
    float    limG, limD;
    SDL_Rect bb;
    SDL_Texture *texture;
    int      actif;
} ObstacleL1;

/* ── OBSTACLE L2 ── */
typedef struct {
    float    x;
    float    vitesse;
    int      dir;
    float    limG, limD;
    SDL_Rect bb;
    SDL_Texture *texture;
} ObstacleL2;

/* ── PIECE ── */
typedef struct {
    float    x, y;
    SDL_Rect bb;
    int      actif;
    float    angle;
} Piece;

/* ── PLATEFORME L1 (style Mario) ── */
typedef struct {
    SDL_Rect rect;
    int      type;   /* PLATFORM_FIXE / MOBILE / BREAK */
    int      dir;
    int      min_x;
    int      max_x;
    int      active;
} Platform;

/* ── COEUR RAMASSABLE (wave) ── */
typedef struct {
    float    x, y;
    SDL_Rect bb;
    int      actif;
} CoeurItem;

/* ── ENNEMI LEVEL 1 (style Mario – on saute dessus) ── */
typedef struct {
    float      x, y;
    float      vitesse;
    int        dir;
    float      limG, limD;
    int        actif;
    Etat       etat;
    int        mortTimer;
    /* Sprite sheet 256x256, 4 lignes x 5 cols */
    SDL_Rect   posSprite;  /* guide Animation : posSprite.y = direction * posSprite.h */
    SDL_Rect   posEcran;
    AnimModeL1 mode;
    int        frame;
    int        animTimer;
    int        animDelay;
} EnnemilL1;

/* ── TROU NOIR (animation sprite sheet) ── */
typedef struct {
    float    x, y, rayon, rayon_vis;
    int      pulse_dir;
    int      etat;
    int      timer;
    /* Sprite sheet */
    SDL_Rect posSprite;
    int      frame;
    int      animTimer;
    float    jx_save, jy_save;
} TrouNoir;

/* ── PIECE PUZZLE DRAG-AND-DROP ── */
typedef struct {
    SDL_Texture *tex;
    SDL_Rect     origin;   /* position fixe (repos) */
    SDL_Rect     dst;      /* position courante */
    int          dragging;
    int          placed;
    int          correct;
    int          dx, dy;   /* offset souris */
} PuzzlePiece;

/* ── MINI-JEU PUZZLE LEVEL 2 ── */
typedef struct {
    int          actif;         /* 1 = puzzle en cours */
    int          deja_utilise;  /* 1 = plus jamais relancer */
    int          img_idx;       /* index image choisie */
    SDL_Texture *puzzle_tex;    /* texture image complete */
    PuzzlePiece  pieces[PZ_NB_PIECES];
    int          correct_idx;   /* index de la piece correcte */
    SDL_Rect     hole_src;      /* region manquante dans l image */
    SDL_Rect     hole_dst;      /* position du trou a l ecran */
    float        time_left;     /* compte a rebours */
    Uint32       start_ticks;
    int          termine;       /* 1 = resultat a afficher */
    int          succes;        /* 1 = correct, 0 = fail */
    Uint32       result_start;
    float        anim_alpha;
    int          coeurs_gagnes; /* = nbr pieces correctes posees */
} PuzzleMini;

/* ── ETAT GLOBAL ── */
typedef struct {
    GameLevel level;
    int       gameOver, gameWon, running;
    Uint32    startTime;
    int       hitTimerJ[NB_ENNEMIS];
    float     coeurAlpha[NB_ENNEMIS];
    float     coeurY[NB_ENNEMIS];

    /* Scrolling */
    int       scrollX;
    float     scrollVit;
    SDL_Rect  camera_pos;

    /* Obstacles L1 anciens (garde compatibilite) */
    ObstacleL1  obsL1[MAX_OBS_L1];

    /* Plateformes style Mario */
    Platform    platforms[MAX_PLATFORMS];
    int         nb_platforms;

    /* Pieces */
    Piece       pieces[MAX_PIECES];
    int         nb_pieces_ramassees;

    /* Coeurs items (wave) */
    CoeurItem   coeursItems[MAX_COEURS_ITEMS];

    /* Ennemis L1 */
    EnnemilL1   ennemisL1[MAX_ENNEMIS_L1];

    /* Trou noir */
    TrouNoir    trouNoir;

    /* Puzzle drag-and-drop Level 2 */
    PuzzleMini  puzzle;

    /* Level 2 */
    ObstacleL2  obsL2;

    /* Textures */
    SDL_Texture *texBG1, *texBG2;
    SDL_Texture *texObsFixe, *texObsMob, *texObs2;
    SDL_Texture *texPiece, *texCoeur;
    SDL_Texture *texJoueur;
    SDL_Texture *texJoueurRunL;
    SDL_Texture *texJoueurJump;
    SDL_Texture *texJoueurJumpL;
    SDL_Texture *texEnnemiR, *texEnnemiL;
    SDL_Texture *texEnnemilL1;
    SDL_Texture *texTrouNoir;
    SDL_Texture *texPlatformF, *texPlatformM, *texPlatformB;

    /* Polices */
    TTF_Font *font, *fontSm;

    /* Audio */
    Mix_Music *musL1, *musL2, *musVic, *musEchec;
    Mix_Chunk *sndSaut, *sndBlesse, *sndTir, *sndMort;
    Mix_Chunk *sndPiece, *sndTrou, *sndEcrase;
} GameState;

/* ── MINIMAP (guide prof) ── */
typedef struct {
    SDL_Texture *backgroundTexture;
    SDL_Rect     minimapPosition;
    SDL_Texture *playerTexture;
    SDL_Rect     playerPosition;
    SDL_Surface *map_mask;
} Minimap;

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — ennemi.c
 *─────────────────────────────────────────────────────────────*/
int          randRange(int a, int b);
void         playMusic(Mix_Music *m);
int          aabb(SDL_Rect a, SDL_Rect b);
int          cercleRect(float cx, float cy, float r, SDL_Rect rect);
SDL_Texture *loadTexture(SDL_Renderer *ren, const char *path);
void         drawText(SDL_Renderer *ren, TTF_Font *f,
                      const char *txt, int x, int y, SDL_Color col);
void         drawRect(SDL_Renderer *ren, int x, int y, int w, int h, SDL_Color c);
void         drawCoeur(SDL_Renderer *ren, SDL_Texture *texC, int x, int y, SDL_Color tint);
void         drawCircle(SDL_Renderer *ren, int cx, int cy, int r, SDL_Color c);
void initEnnemi(Ennemi *e, int idx, SDL_Texture *texER, SDL_Texture *texEL);
void suivreJoueur(Ennemi *e, Joueur *j);
void deplacerAleatoire(Ennemi *e, int dtMs, ObstacleL2 *obs);
void updateAnimFrameEnnemi(Ennemi *e, int dtMs);
void setAnimMode(Ennemi *e, AnimMode mode);
void updateSautEnnemi(Ennemi *e);
int  ajouterBullet(Projectile *b, float x, float y, float vx, int owner);
void tirEnnemi(Ennemi *e, Projectile *bullets, Mix_Chunk *sndT);
void hitEnnemi(int idx, Ennemi *ennemis, float *ca, float *cy,
               Mix_Chunk *sndB, Mix_Chunk *sndM);
void updateEnnemi(Ennemi *e, int idx, int dtMs, Joueur *j,
                  ObstacleL2 *obs, Ennemi *ennemis, Projectile *bullets,
                  float *ca, float *cy, Mix_Chunk *sndT,
                  Mix_Chunk *sndB, Mix_Chunk *sndM);
void renderEnnemi(SDL_Renderer *ren, Ennemi *e, float *ca, float *cy,
                  SDL_Texture *texC, TTF_Font *fs);
void renderInfoCadre(SDL_Renderer *ren, Ennemi *e, int idx,
                     TTF_Font *fs, SDL_Texture *texC);
void renderBullets(SDL_Renderer *ren, Projectile *bullets);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — ennemilev1.c
 *─────────────────────────────────────────────────────────────*/
void initEnnemisL1(GameState *gs);
void updateEnnemilL1(EnnemilL1 *e, int dtMs);
void updateAllEnnemisL1(GameState *gs, int dtMs);
int  joueurSauteEnnemiL1(GameState *gs, Joueur *j);
int  ennemiL1ToucheJoueur(GameState *gs, SDL_Rect joueur_bb);
void renderEnnemisL1(SDL_Renderer *ren, GameState *gs);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — joueur.c
 *─────────────────────────────────────────────────────────────*/
void initJoueur(Joueur *j, SDL_Texture *texJ);
void configJoueurSprites(Joueur *j, SDL_Texture *runL, SDL_Texture *jumpR, SDL_Texture *jumpL);
int loadTextureReplace(SDL_Renderer* renderer, const char* path, SDL_Texture** target);
int loadRunSprite(Joueur* j, SDL_Renderer* renderer, const char* path);
int loadRunSpriteL(Joueur* j, SDL_Renderer* renderer, const char* path);
int loadJumpSprite(Joueur* j, SDL_Renderer* renderer, const char* path);
int loadJumpSpriteL(Joueur* j, SDL_Renderer* renderer, const char* path);
void animateJoueur(Joueur* j);
void updateJoueur(Joueur* j);
void startJump(Joueur* j);
void drawJoueur(Joueur* j, SDL_Renderer* renderer);
void destroyJoueur(Joueur* j);
void sautJoueur(Joueur *j, Mix_Chunk *sndS);
void updateSautJoueur(Joueur *j);
void tirJoueur(Joueur *j, Projectile *bullets, Mix_Chunk *sndT);
void hitJoueur(Joueur *j, int *gameOver, Mix_Music *musEc, Mix_Chunk *sndB);
void updateAnimFrameJoueur(Joueur *j, int dtMs);
void updateJoueurL1(Joueur *j, int dtMs, const Uint8 *keys, GameState *gs);
void updateJoueurL2(Joueur *j, int dtMs, const Uint8 *keys,
                    Projectile *bullets, GameState *gs, Ennemi *ennemis);
void renderJoueur(SDL_Renderer *ren, Joueur *j);
void renderHUD(SDL_Renderer *ren, Joueur *j, Ennemi *ennemis, GameState *gs);
void renderGameOver(SDL_Renderer *ren, TTF_Font *f, TTF_Font *fs);
void renderWin(SDL_Renderer *ren, TTF_Font *f, TTF_Font *fs);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — background.c
 *─────────────────────────────────────────────────────────────*/
void initLevel1(GameState *gs, SDL_Renderer *ren);
void initLevel2(GameState *gs, SDL_Renderer *ren,
                Ennemi *ennemis, SDL_Texture *texER, SDL_Texture *texEL);
void updateLevel1(GameState *gs, Joueur *j, int dtMs);
void updateLevel2(GameState *gs, int dtMs);
void renderLevel1(SDL_Renderer *ren, GameState *gs, Joueur *j);
void renderLevel2(SDL_Renderer *ren, GameState *gs,
                  Joueur *j, Ennemi *ennemis, Projectile *bullets);
void updateCollisionsL1(Joueur *j, GameState *gs);
void updateCollisionsL2(Joueur *j, Ennemi *ennemis,
                        Projectile *bullets, GameState *gs, int *htj);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — minimap.c
 *─────────────────────────────────────────────────────────────*/
void      initMinimap(Minimap *m, SDL_Renderer *renderer);
void      MAJMinimap(Minimap *m, SDL_Rect posJ, int scrollX);
void      MAJMinimapCamera(SDL_Rect posJoueur, Minimap *m,
                            SDL_Rect camera, int redimensionnement);
void      afficherMinimap(Minimap m, SDL_Renderer *ren, SDL_RendererFlip flip);
SDL_Color getPixel(SDL_Surface *s, int x, int y);
int       CollisionParfaite(SDL_Surface *mask, SDL_Rect posJ);
void      libererMinimap(Minimap *m);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — puzzle.c
 *─────────────────────────────────────────────────────────────*/
void initPuzzleL2(PuzzleMini *pz, SDL_Renderer *ren);
void freePuzzleL2(PuzzleMini *pz);
void handleEventsPuzzle(PuzzleMini *pz, SDL_Event *e);
void updatePuzzle(PuzzleMini *pz, int dtMs, Joueur *j,
                  Mix_Music *musL2, Mix_Music *musEchec);
void renderPuzzle(SDL_Renderer *ren, PuzzleMini *pz, TTF_Font *font, TTF_Font *fontSm);

/*─────────────────────────────────────────────────────────────
 *  PROTOTYPES — main
 *─────────────────────────────────────────────────────────────*/
void loadAllResources(GameState *gs, SDL_Renderer *ren);
void freeAllResources(GameState *gs, Minimap *m, SDL_Window *w, SDL_Renderer *r);
void resetAll(GameState *gs, Joueur *j, Ennemi *ennemis,
              Projectile *bullets, SDL_Renderer *ren);
void passerLevel2(GameState *gs, Joueur *j,
                  Ennemi *ennemis, Projectile *bullets);

#endif
/*─────────────────────────────────────────────────────────────
 *  SPRITE SHEET JOUEUR  (256x256 / frame, 4 lignes x 5 cols)
 *─────────────────────────────────────────────────────────────*/
#define J_FRAME_W      256
#define J_FRAME_H      256
#define J_ROW_MORT     0
#define J_NB_MORT      3
#define J_ROW_COURSE   1
#define J_NB_COURSE    5
#define J_ROW_SAUT     2
#define J_NB_SAUT      4
#define J_ROW_ATTAQUE  3
#define J_NB_ATTAQUE   4
