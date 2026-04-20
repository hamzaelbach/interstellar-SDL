#include "header.h"
#include "PuzzleSDL/bridge.h"

/*──────────────────────────────────────────────────────────────
 *  CHARGEMENT RESSOURCES
 *──────────────────────────────────────────────────────────────*/
void loadAllResources(GameState *gs, SDL_Renderer *ren)
{
    /* Sprites joueur / ennemis */
    gs->texJoueur    = loadTexture(ren, PATH_IMG_JOUEUR);
    gs->texJoueurRunL = loadTexture(ren, PATH_IMG_JOUEUR_RUNL);
    gs->texJoueurJump = loadTexture(ren, PATH_IMG_JOUEUR_JUMP);
    gs->texJoueurJumpL = loadTexture(ren, PATH_IMG_JOUEUR_JUMPL);
    gs->texEnnemiR   = loadTexture(ren, PATH_IMG_ENNEMI_R);
    gs->texEnnemiL   = loadTexture(ren, PATH_IMG_ENNEMI_L);
    gs->texEnnemilL1 = loadTexture(ren, PATH_IMG_ENNEMI_L1);

    /* HUD */
    gs->texCoeur = loadTexture(ren, PATH_IMG_COEUR);
    gs->texPiece = loadTexture(ren, PATH_IMG_PIECE);

    /* Obstacles L1 anciens */
    gs->texObsFixe = loadTexture(ren, PATH_IMG_OBS_FIXE);
    gs->texObsMob  = loadTexture(ren, PATH_IMG_OBS_MOB);
    gs->texObs2    = loadTexture(ren, PATH_IMG_OBS2);

    /* Plateformes style Mario */
    gs->texPlatformF = loadTexture(ren, PATH_IMG_PLATFORM_F);
    gs->texPlatformM = loadTexture(ren, PATH_IMG_PLATFORM_M);
    gs->texPlatformB = loadTexture(ren, PATH_IMG_PLATFORM_B);

    /* Backgrounds */
    gs->texBG1 = loadTexture(ren, PATH_IMG_BG1);
    gs->texBG2 = loadTexture(ren, PATH_IMG_BG2);

    /* Trou noir sprite sheet */
    gs->texTrouNoir = loadTexture(ren, PATH_IMG_TROU_NOIR);

    /* Polices */
    gs->font   = TTF_OpenFont(PATH_FONT, 30);
    gs->fontSm = TTF_OpenFont(PATH_FONT, 16);
    if (!gs->font)   gs->font   = TTF_OpenFont(PATH_FONT_SYS, 30);
    if (!gs->fontSm) gs->fontSm = TTF_OpenFont(PATH_FONT_SYS_SM, 16);

    /* Audio */
    gs->musL1    = Mix_LoadMUS(PATH_MUS_L1);
    gs->musL2    = Mix_LoadMUS(PATH_MUS_L2);
    gs->musVic   = Mix_LoadMUS(PATH_MUS_VIC);
    gs->musEchec = Mix_LoadMUS(PATH_MUS_ECHEC);
    gs->sndSaut  = Mix_LoadWAV(PATH_SND_SAUT);
    gs->sndBlesse = Mix_LoadWAV(PATH_SND_BLESSE);
    gs->sndTir   = Mix_LoadWAV(PATH_SND_TIR);
    gs->sndMort  = Mix_LoadWAV(PATH_SND_MORT);
    gs->sndPiece = Mix_LoadWAV(PATH_SND_PIECE);
    gs->sndTrou  = Mix_LoadWAV(PATH_SND_TROU);
    gs->sndEcrase = Mix_LoadWAV(PATH_SND_ECRASE);
}

/*──────────────────────────────────────────────────────────────
 *  LIBERATION RESSOURCES
 *──────────────────────────────────────────────────────────────*/
void freeAllResources(GameState *gs, Minimap *m, SDL_Window *w, SDL_Renderer *r)
{
    int i;

    Mix_HaltMusic();
    if (gs->musL1)    Mix_FreeMusic(gs->musL1);
    if (gs->musL2)    Mix_FreeMusic(gs->musL2);
    if (gs->musVic)   Mix_FreeMusic(gs->musVic);
    if (gs->musEchec) Mix_FreeMusic(gs->musEchec);
    if (gs->sndSaut)  Mix_FreeChunk(gs->sndSaut);
    if (gs->sndBlesse) Mix_FreeChunk(gs->sndBlesse);
    if (gs->sndTir)   Mix_FreeChunk(gs->sndTir);
    if (gs->sndMort)  Mix_FreeChunk(gs->sndMort);
    if (gs->sndPiece) Mix_FreeChunk(gs->sndPiece);
    if (gs->sndTrou)  Mix_FreeChunk(gs->sndTrou);
    if (gs->sndEcrase) Mix_FreeChunk(gs->sndEcrase);
    Mix_CloseAudio();

    if (gs->texJoueur)    SDL_DestroyTexture(gs->texJoueur);
    if (gs->texJoueurRunL) SDL_DestroyTexture(gs->texJoueurRunL);
    if (gs->texJoueurJump) SDL_DestroyTexture(gs->texJoueurJump);
    if (gs->texJoueurJumpL) SDL_DestroyTexture(gs->texJoueurJumpL);
    if (gs->texEnnemiR)   SDL_DestroyTexture(gs->texEnnemiR);
    if (gs->texEnnemiL)   SDL_DestroyTexture(gs->texEnnemiL);
    if (gs->texEnnemilL1) SDL_DestroyTexture(gs->texEnnemilL1);
    if (gs->texCoeur)     SDL_DestroyTexture(gs->texCoeur);
    if (gs->texPiece)     SDL_DestroyTexture(gs->texPiece);
    if (gs->texObsFixe)   SDL_DestroyTexture(gs->texObsFixe);
    if (gs->texObsMob)    SDL_DestroyTexture(gs->texObsMob);
    if (gs->texObs2)      SDL_DestroyTexture(gs->texObs2);
    if (gs->texPlatformF) SDL_DestroyTexture(gs->texPlatformF);
    if (gs->texPlatformM) SDL_DestroyTexture(gs->texPlatformM);
    if (gs->texPlatformB) SDL_DestroyTexture(gs->texPlatformB);
    if (gs->texBG1)       SDL_DestroyTexture(gs->texBG1);
    if (gs->texBG2)       SDL_DestroyTexture(gs->texBG2);
    if (gs->texTrouNoir)  SDL_DestroyTexture(gs->texTrouNoir);

    if (gs->puzzle.puzzle_tex) {
        SDL_DestroyTexture(gs->puzzle.puzzle_tex);
        gs->puzzle.puzzle_tex = NULL;
    }
    i = 0;
    while (i < PZ_NB_PIECES) {
        if (gs->puzzle.pieces[i].tex) {
            SDL_DestroyTexture(gs->puzzle.pieces[i].tex);
            gs->puzzle.pieces[i].tex = NULL;
        }
        i++;
    }

    if (m && m->backgroundTexture) {
        SDL_DestroyTexture(m->backgroundTexture);
        m->backgroundTexture = NULL;
    }
    if (m && m->playerTexture) {
        SDL_DestroyTexture(m->playerTexture);
        m->playerTexture = NULL;
    }
    if (m && m->map_mask) {
        SDL_FreeSurface(m->map_mask);
        m->map_mask = NULL;
    }

    if (gs->font)   TTF_CloseFont(gs->font);
    if (gs->fontSm) TTF_CloseFont(gs->fontSm);

    TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(w);
    SDL_Quit();
}

/*──────────────────────────────────────────────────────────────
 *  RESET COMPLET
 *──────────────────────────────────────────────────────────────*/
void resetAll(GameState *gs, Joueur *j, Ennemi *ennemis,
              Projectile *bullets, SDL_Renderer *ren)
{
    int i;

    (void)ren;

    gs->puzzle.actif = 0;
    gs->puzzle.termine = 0;
    gs->puzzle.succes = 0;
    gs->puzzle.time_left = PZ_TIMER_TOTAL;
    gs->puzzle.result_start = 0;
    gs->puzzle.anim_alpha = 0.0f;
    gs->puzzle.coeurs_gagnes = 0;
    gs->puzzle.deja_utilise = 0;

    for (i = 0; i < PZ_NB_PIECES; i++) {
        gs->puzzle.pieces[i].dragging = 0;
        gs->puzzle.pieces[i].placed = 0;
        if (gs->puzzle.pieces[i].origin.w > 0 &&
            gs->puzzle.pieces[i].origin.h > 0) {
            gs->puzzle.pieces[i].dst = gs->puzzle.pieces[i].origin;
        }
    }

    memset(bullets, 0, MAX_BULLETS * sizeof(Projectile));
    memset(gs->hitTimerJ,  0, sizeof(gs->hitTimerJ));
    memset(gs->coeurAlpha, 0, sizeof(gs->coeurAlpha));
    memset(gs->coeurY,     0, sizeof(gs->coeurY));

    gs->gameOver  = 0;
    gs->gameWon   = 0;
    gs->startTime = SDL_GetTicks();

    initJoueur(j, gs->texJoueur);
    configJoueurSprites(j, gs->texJoueurRunL, gs->texJoueurJump, gs->texJoueurJumpL);
    initLevel1(gs, NULL);

    for (i = 0; i < NB_ENNEMIS; i++) ennemis[i].actif = 0;

    playMusic(gs->musL1);
}

/*──────────────────────────────────────────────────────────────
 *  TRANSITION VERS LEVEL 2
 *──────────────────────────────────────────────────────────────*/
void passerLevel2(GameState *gs, Joueur *j,
                  Ennemi *ennemis, Projectile *bullets)
{
    memset(bullets, 0, MAX_BULLETS * sizeof(Projectile));
    memset(gs->hitTimerJ,  0, sizeof(gs->hitTimerJ));
    memset(gs->coeurAlpha, 0, sizeof(gs->coeurAlpha));
    memset(gs->coeurY,     0, sizeof(gs->coeurY));

    j->x       = 80.0f;
    j->y       = (float)(GROUND_Y - JOUEUR_H);
    j->groundY = (float)(GROUND_Y - JOUEUR_H);
    j->vitesse = j->vitesse_base;
    j->up      = 0; j->jumping = 0; j->vy = 0;
    j->attacking = 0; j->tirTimer = 0;
    j->blesseTimer = 0;
    j->etat = ETAT_VIVANT;
    j->anim.posEcran = (SDL_Rect){(int)j->x, (int)j->y, JOUEUR_W, JOUEUR_H};

    /* Reset puzzle logique uniquement (pas de free ici) */
    gs->puzzle.actif = 0;
    gs->puzzle.termine = 0;
    gs->puzzle.succes = 0;
    gs->puzzle.time_left = PZ_TIMER_TOTAL;
    gs->puzzle.result_start = 0;
    gs->puzzle.anim_alpha = 0.0f;
    gs->puzzle.coeurs_gagnes = 0;
    gs->puzzle.deja_utilise = 0;

    initLevel2(gs, NULL, ennemis, gs->texEnnemiR, gs->texEnnemiL);
    gs->startTime = SDL_GetTicks();
    playMusic(gs->musL2);
}

/*──────────────────────────────────────────────────────────────
 *  MAIN
 *──────────────────────────────────────────────────────────────*/
int main(int argc, char *argv[])
{
    SDL_Window   *window   = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event     event;

    Joueur     joueur;
    Ennemi     ennemis[NB_ENNEMIS];
    Projectile bullets[MAX_BULLETS];
    Minimap    minimap;
    GameState  gs;

    Uint32 prevTick = 0;
    int    dtMs     = 0;
    int    allDead;
    int    i;
    int    exitCode = 0;
    PuzzleSDLBridge *pzs = NULL;
    int    pzsResult = 0;
    Uint32 pzsResultTick = 0;

    (void)argc; (void)argv;

    memset(&gs, 0, sizeof(gs));
    memset(&minimap, 0, sizeof(minimap));

    srand((unsigned int)time(NULL));

    /*── Init SDL ──*/
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1;
    }
    if (!(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & IMG_INIT_PNG)) {
        fprintf(stderr, "IMG_Init: %s\n", IMG_GetError());
        exitCode = 1;
        goto cleanup;
    }
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
        exitCode = 1;
        goto cleanup;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0) {
        fprintf(stderr, "Mix_OpenAudio: %s\n", Mix_GetError());
        exitCode = 1;
        goto cleanup;
    }

    window = SDL_CreateWindow("Jeu SDL2 - Level 1 & 2",
                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                SCREEN_W, SCREEN_H, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        exitCode = 1;
        goto cleanup;
    }
    renderer = SDL_CreateRenderer(window, -1,
                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        exitCode = 1;
        goto cleanup;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    /*── Chargement + init ──*/
    loadAllResources(&gs, renderer);
    gs.running = 1;
    resetAll(&gs, &joueur, ennemis, bullets, renderer);
    initMinimap(&minimap, renderer);

    prevTick = SDL_GetTicks();

    /*── Boucle principale ──*/
    while (gs.running) {

        Uint32 now = SDL_GetTicks();
        dtMs = (int)(now - prevTick);
        prevTick = now;
        if (dtMs > 50) dtMs = 50;

        /*── Evenements ──*/
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                gs.running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                SDL_Keycode k = event.key.keysym.sym;

                if (k == SDLK_ESCAPE) { gs.running = 0; break; }

                /* Saut uniquement si puzzle inactif */
                if (!gs.puzzle.actif &&
                    !(gs.level == LEVEL_1 && pzs != NULL) &&
                    (k == SDLK_SPACE || k == SDLK_w || k == SDLK_UP)
                    && !gs.gameOver && !gs.gameWon)
                    sautJoueur(&joueur, gs.sndSaut);

                if (k == SDLK_r && (gs.gameOver || gs.gameWon)) {
                    if (pzs) {
                        pzs_destroy(pzs);
                        pzs = NULL;
                        pzsResult = 0;
                        pzsResultTick = 0;
                    }
                    resetAll(&gs, &joueur, ennemis, bullets, renderer);
                }
            }

            /* PuzzleSDL (Level 1, meme fenetre) */
            if (gs.level == LEVEL_1 && pzs && !gs.gameOver && !gs.gameWon)
                pzs_handle_event(pzs, &event);
            /* Drag-and-drop du puzzle classique (Level 2) */
            if (gs.level == LEVEL_2 && gs.puzzle.actif && !gs.gameOver && !gs.gameWon)
                handleEventsPuzzle(&gs.puzzle, &event);
        }

        if (!gs.running) break;

        /*── Update ──*/
        {
            const Uint8 *keys = SDL_GetKeyboardState(NULL);

            if (!gs.gameOver && !gs.gameWon) {

                if (gs.level == LEVEL_1) {
                    if (gs.trouNoir.etat == TROU_PUZZLE) {
                        if (!pzs) {
                            pzs = pzs_create(window, renderer);
                            pzsResult = 0;
                            pzsResultTick = 0;
                            if (!pzs) {
                                gs.gameOver = 1;
                                playMusic(gs.musEchec);
                            }
                        }

                        if (pzs) {
                            pzs_update(pzs);

                            if (pzs_state(pzs) != PZB_STATE_PLAYING) {
                                if (pzsResult == 0) {
                                    pzsResult = pzs_state(pzs);
                                    pzsResultTick = SDL_GetTicks();
                                }

                                if (SDL_GetTicks() - pzsResultTick > 2500) {
                                    if (pzsResult == PZB_STATE_SUCCESS) {
                                        pzs_destroy(pzs);
                                        pzs = NULL;
                                        pzsResult = 0;
                                        pzsResultTick = 0;
                                        gs.trouNoir.etat = TROU_DONE;
                                        passerLevel2(&gs, &joueur, ennemis, bullets);
                                    } else {
                                        pzs_destroy(pzs);
                                        pzs = NULL;
                                        pzsResult = 0;
                                        pzsResultTick = 0;

                                        initLevel1(&gs, renderer);
                                        joueur.x       = 80.0f;
                                        joueur.y       = (float)(GROUND_Y - JOUEUR_H);
                                        joueur.groundY = joueur.y;
                                        joueur.vy      = 0.0f;
                                        joueur.up      = 0;
                                        joueur.jumping = 0;
                                        joueur.etat    = ETAT_VIVANT;
                                        joueur.coeurs  = 3;
                                        if (joueur.coeurs > joueur.coeurs_max)
                                            joueur.coeurs = joueur.coeurs_max;
                                        joueur.blesseTimer = 0;
                                        joueur.nb_pieces = 0;
                                        joueur.vitesse = joueur.vitesse_base;
                                        joueur.anim.posEcran.x = (int)joueur.x;
                                        joueur.anim.posEcran.y = (int)joueur.y;
                                        joueur.bb.x = (int)joueur.x + 10;
                                        joueur.bb.y = (int)joueur.y + 10;
                                    }
                                }
                            }
                        }
                    } else {
                        if (pzs) {
                            pzs_destroy(pzs);
                            pzs = NULL;
                            pzsResult = 0;
                            pzsResultTick = 0;
                        }
                        updateJoueurL1(&joueur, dtMs, keys, &gs);
                        updateLevel1(&gs, &joueur, dtMs);
                        updateCollisionsL1(&joueur, &gs);
                    }

                    MAJMinimap(&minimap, joueur.bb, gs.scrollX);

                } else {

                    /* ── LEVEL 2 ── */

                    if (gs.puzzle.actif) {
                        /*
                         * Puzzle en cours : bloque le jeu
                         * updatePuzzle gere le timer, le resultat,
                         * et applique les coeurs / mort apres 2.5s
                         */
                        updatePuzzle(&gs.puzzle, dtMs, &joueur,
                                     gs.musL2, gs.musEchec);

                        /* Apres fermeture du puzzle */
                        if (gs.puzzle.actif == 0) {
                            if (joueur.etat == ETAT_MORT) {
                                /* 0 coeurs -> game over */
                                gs.gameOver = 1;
                            }
                            /* sinon : joueur a des coeurs, reprend le combat */
                        }

                    } else {
                        /* Combat normal */
                        updateJoueurL2(&joueur, dtMs, keys, bullets, &gs, ennemis);
                        updateLevel2(&gs, dtMs);

                        for (i = 0; i < NB_ENNEMIS; i++)
                            updateEnnemi(&ennemis[i], i, dtMs,
                                         &joueur, &gs.obsL2, ennemis, bullets,
                                         gs.coeurAlpha, gs.coeurY,
                                         gs.sndTir, gs.sndBlesse, gs.sndMort);

                        updateCollisionsL2(&joueur, ennemis, bullets,
                                           &gs, gs.hitTimerJ);

                        MAJMinimap(&minimap, joueur.bb, 0);

                        /* Victoire : tous les ennemis morts */
                        allDead = 1;
                        for (i = 0; i < NB_ENNEMIS; i++)
                            if (ennemis[i].etat != ETAT_MORT) { allDead = 0; break; }
                        if (allDead) {
                            gs.gameWon = 1;
                            playMusic(gs.musVic);
                        }

                        /*
                         * Joueur perd tous ses coeurs en Level 2 :
                         *   - Si puzzle pas encore utilise -> lancer le puzzle
                         *   - Si deja utilise -> game over definitif
                         */
                        if (joueur.etat == ETAT_MORT && !gs.gameOver) {
                            if (gs.puzzle.deja_utilise == 0) {
                                /* Premiere mort : lancer le puzzle */
                                gs.puzzle.deja_utilise = 1;
                                joueur.etat        = ETAT_BLESSE;
                                joueur.blesseTimer = 0;
                                joueur.coeurs      = 0;
                                initPuzzleL2(&gs.puzzle, renderer);
                            } else {
                                /* Puzzle deja utilise : game over */
                                gs.gameOver = 1;
                                playMusic(gs.musEchec);
                            }
                        }
                    }

                    /* Game over Level 2 hors puzzle */
                    if (!gs.puzzle.actif &&
                        joueur.etat == ETAT_MORT && !gs.gameOver) {
                        gs.gameOver = 1;
                        playMusic(gs.musEchec);
                    }
                }

                /* Game over Level 1 */
                if (gs.level == LEVEL_1 &&
                    joueur.etat == ETAT_MORT && !gs.gameOver) {
                    gs.gameOver = 1;
                    playMusic(gs.musEchec);
                }
            }
        }

        /*── Rendu ──*/
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (gs.level == LEVEL_1)
            renderLevel1(renderer, &gs, &joueur);
        else
            renderLevel2(renderer, &gs, &joueur, ennemis, bullets);

        renderHUD(renderer, &joueur, ennemis, &gs);

        {
            SDL_RendererFlip flipJ =
                (joueur.direction == DIR_GAUCHE)
                ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
            afficherMinimap(minimap, renderer, flipJ);
        }

        /* PuzzleSDL overlay (Level 1, meme fenetre) */
        if (gs.level == LEVEL_1 && pzs) {
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
            SDL_RenderFillRect(renderer, NULL);
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
            pzs_render(pzs);
        }

        /* Puzzle classique par-dessus tout (Level 2 uniquement) */
        if (gs.level == LEVEL_2 && gs.puzzle.actif)
            renderPuzzle(renderer, &gs.puzzle, gs.font, gs.fontSm);

        if (gs.gameOver) renderGameOver(renderer, gs.font, gs.fontSm);
        if (gs.gameWon)  renderWin(renderer, gs.font, gs.fontSm);

        SDL_RenderPresent(renderer);

        {
            Uint32 elapsed = SDL_GetTicks() - now;
            if (elapsed < (Uint32)FPS_CAP)
                SDL_Delay(FPS_CAP - elapsed);
        }
    }

cleanup:
    if (pzs) {
        pzs_destroy(pzs);
        pzs = NULL;
    }
    freeAllResources(&gs, &minimap, window, renderer);
    return exitCode;
}
