//-------------------------------------------------------------------------
/*
This file is part of Duke3D Chosen (EDuke32 with the NotBlood Chosen features).
GPL 2, see package/common/gpl-2.0.txt.
*/
//-------------------------------------------------------------------------

// Duke3D Chosen: co-op saves for network games (dukecoop.cpp)

#pragma once

#include "compat.h"

extern int32_t gDukeCoopContinue;   // the host's game options: 1 continue the co-op save

bool dukeCoopCanSave(void);           // the host, in a co-op network game
void dukeCoopSave(void);              // SAVE GAME there
const char *dukeCoopSaveText(void);   // the save's level and players; NULL: none
bool dukeCoopContinue(void);          // the host starts a game: the save's level, gear to give
void dukeCoopFrame(void);             // every tic on the host
