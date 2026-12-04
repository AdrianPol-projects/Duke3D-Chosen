//-------------------------------------------------------------------------
/*
This file is part of Duke3D Chosen (EDuke32 with the NotBlood Chosen features).
GPL 2, see package/common/gpl-2.0.txt.
*/
//-------------------------------------------------------------------------

// Duke3D Chosen: co-op saves for network games (after NotBlood Chosen's carry-over saves).
//
// In a co-op network game the host's SAVE GAME saves the level, the skill and every player's weapons,
// ammo, inventory and health, by player name, in coopsave.txt (the host runs the game, so its copy is
// the one that counts). Continue co-op in the host's game options starts that level again, and every
// player who was in the save gets the saved gear back as soon as they are in the game - also players
// who join later. The level starts over: the network game can't load a running level for clients.

#include "duke3d.h"
#include "dukecoop.h"

int32_t gDukeCoopContinue;   // the host's game options: 1 continue the co-op save

namespace {

char const kFile[] = "coopsave.txt";

struct LOADOUT
{
    char name[32];
    int32_t weapons, curWeapon, health;
    int32_t ammo[MAX_WEAPONS];
    int32_t inv[GET_MAX];
    bool bGiven;
};

LOADOUT saved[MAXPLAYERS];
int nSaved;
bool bPending;      // a continued game: gear still to give
int nVolume = -1, nLevel = -1, nSkill;

bool CoopNetGame(void)
{
    return g_netServer && (g_gametypeFlags[ud.coop] & GAMETYPE_COOP);
}

bool ReadSave(void)
{
    FILE *fp = fopen(kFile, "r");
    if (!fp)
        return false;
    char line[256];
    nSaved = 0;
    bool ok = fgets(line, sizeof(line), fp) && !strncmp(line, "DUKECOOP 1", 10) && fgets(line, sizeof(line), fp)
              && sscanf(line, "%d %d %d", &nVolume, &nLevel, &nSkill) == 3;
    while (ok && nSaved < MAXPLAYERS && fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, "player ", 7))
            continue;
        LOADOUT &l = saved[nSaved];
        memset(&l, 0, sizeof(l));
        Bstrncpyz(l.name, line + 7, sizeof(l.name));
        l.name[strcspn(l.name, "\r\n")] = 0;
        if (!fgets(line, sizeof(line), fp) || sscanf(line, "%d %d %d", &l.weapons, &l.curWeapon, &l.health) != 3)
            break;
        char *p = fgets(line, sizeof(line), fp) ? line : NULL;
        for (int i = 0; p && i < MAX_WEAPONS; i++)
            l.ammo[i] = strtol(p, &p, 10);
        p = fgets(line, sizeof(line), fp) ? line : NULL;
        for (int i = 0; p && i < GET_MAX; i++)
            l.inv[i] = strtol(p, &p, 10);
        nSaved++;
    }
    fclose(fp);
    return ok;
}

} // namespace

bool dukeCoopCanSave(void)
{
    return CoopNetGame() && (g_player[myconnectindex].ps->gm & MODE_GAME);
}

// the host's SAVE GAME in a co-op network game
void dukeCoopSave(void)
{
    if (!CoopNetGame())
        return;
    FILE *fp = fopen(kFile, "w");
    if (!fp)
        return;
    fprintf(fp, "DUKECOOP 1\n%d %d %d\n", ud.volume_number, ud.level_number, ud.player_skill);
    for (int TRAVERSE_CONNECT(p))
    {
        auto *ps = g_player[p].ps;
        if (!ps || ps->i < 0)
            continue;
        fprintf(fp, "player %s\n%d %d %d\n", g_player[p].user_name, ps->gotweapon, ps->curr_weapon,
                max<int>(sprite[ps->i].extra, 1));
        for (int i = 0; i < MAX_WEAPONS; i++)
            fprintf(fp, "%d ", ps->ammo_amount[i]);
        fprintf(fp, "\n");
        for (int i = 0; i < GET_MAX; i++)
            fprintf(fp, "%d ", ps->inv_amount[i]);
        fprintf(fp, "\n");
    }
    fclose(fp);
    char const *pzText = "Co-op game saved by the host (Continue co-op in its game options)";
    G_AddUserQuote(pzText);
    Net_BroadcastQuote(pzText);
}

// the host's game options: what Continue co-op would continue (NULL: there is no co-op save)
const char *dukeCoopSaveText(void)
{
    static char text[64];
    if (!ReadSave() || nVolume < 0 || nLevel < 0)
        return NULL;
    char const *pzName = g_mapInfo[nVolume * MAXLEVELS + nLevel].name;
    Bsnprintf(text, sizeof(text), "%s (%d players)", pzName ? pzName : "?", nSaved);
    return text;
}

// the host starts a network game: with Continue co-op, the save's level and skill (false: a new game)
bool dukeCoopContinue(void)
{
    bPending = false;
    if (!gDukeCoopContinue || !ReadSave() || nVolume < 0 || nLevel < 0)
        return false;
    ud.m_volume_number = ud.volume_number = nVolume;
    ud.m_level_number = ud.level_number = nLevel;
    ud.m_player_skill = ud.player_skill = nSkill;
    for (int i = 0; i < nSaved; i++)
        saved[i].bGiven = false;
    bPending = true;
    LOG_F(INFO, "Co-op: continuing E%dL%d with the gear of %d players", nVolume + 1, nLevel + 1, nSaved);
    return true;
}

// every tic on the host: players of the save who are in the game get their gear (once)
void dukeCoopFrame(void)
{
    if (!bPending || !g_netServer)
        return;
    if (ud.volume_number != nVolume || ud.level_number != nLevel)
    {
        bPending = false;  // the next level: co-op carries the gear by itself
        return;
    }
    bool bLeft = false;
    for (int i = 0; i < nSaved; i++)
    {
        LOADOUT &l = saved[i];
        if (l.bGiven)
            continue;
        bLeft = true;
        for (int TRAVERSE_CONNECT(p))
        {
            auto *ps = g_player[p].ps;
            if (!ps || ps->i < 0 || sprite[ps->i].extra <= 0 || Bstrcasecmp(g_player[p].user_name, l.name))
                continue;
            ps->gotweapon = l.weapons | (1 << KNEE_WEAPON);
            for (int w = 0; w < MAX_WEAPONS; w++)
                ps->ammo_amount[w] = min<int>(l.ammo[w], ps->max_ammo_amount[w] > 0 ? ps->max_ammo_amount[w] : l.ammo[w]);
            for (int k = 0; k < GET_MAX; k++)
                ps->inv_amount[k] = l.inv[k];
            sprite[ps->i].extra = clamp(l.health, 1, ps->max_player_health * 2);
            if ((unsigned)l.curWeapon < MAX_WEAPONS && (ps->gotweapon & (1 << l.curWeapon)))
                P_AddWeapon(ps, l.curWeapon, 1);
            l.bGiven = true;
            char buffer[96];
            Bsnprintf(buffer, sizeof(buffer), "%s has the saved gear back", g_player[p].user_name);
            G_AddUserQuote(buffer);
            Net_BroadcastQuote(buffer);
            break;
        }
    }
    if (!bLeft)
        bPending = false;
}
