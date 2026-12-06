// replay_local.h - replays kept on the player's own PC (Documents/Twelve Weeks/replays): the contract between the UI that shows them
// (clan13.c CLAN > RAIDS rows + WATCH REPLAY, the replay loading screen in t2r-ext.c ls_fill) and the code that records and plays them
// (replay.c). The UI only calls the functions below.
//
// replay.c defines RPL_LOCAL_IMPL before this header is first included and implements them. Without it the stubs below answer
// "no replay on this PC", so the UI builds and runs (no film icons, WATCH REPLAY greyed out) before the player side lands.
#ifndef REPLAY_LOCAL_H
#define REPLAY_LOCAL_H

#define RPL_MAXP 8

typedef struct {
    char name[24];
    int team;                       // 0 WLF, 1 SERAPHITES
    int slot;                       // match slot 0..7 (1-8 on the keyboard follows it)
    int is_me;                      // the player who recorded the file
} rpl_player_t;

typedef struct {
    char path[260];                 // the file on this PC (UTF-8)
    char mlid[40];                  // match log id the ext prints at match start ("match log id:")
    int clan_day;                   // the recording player's clan day the raid counts for (1..84; 0 = no clan): the RAIDS row key
    char map[32];                   // map name as the clan raid record has it (e.g. "Shipyard")
    char mode[32];                  // "SUPPLY RAID", "SURVIVORS", "INTERROGATION", ...
    int result;                     // from the recording player's side: 1 won, 0 lost, -1 left early / unknown
    int len_s;                      // match length in seconds
    long long bytes;                // file size on disk
    int kept;                       // KEEP: outside the last-20 rotation
    int np;
    rpl_player_t p[RPL_MAXP];
} rpl_info_t;

#ifdef RPL_LOCAL_IMPL
int rpl_local_find(int clan_day, const char *map, rpl_info_t *out);  // 1 = this PC holds that raid's replay (called per visible row: cached index)
int rpl_local_count(void);                                             // replays on this PC
int rpl_local_watch(const rpl_info_t *r);                              // start the replay (local hub + map load, no daemon); 1 = started
int rpl_local_keep(const rpl_info_t *r, int keep);                     // pin / unpin; 1 = done
const rpl_info_t *rpl_local_loading(float *progress);                  // non-NULL while a replay's map loads; progress 0..1
#else
#ifndef T2R_RELEASE
// dev builds: t2r-rpl-fake.txt next to the exe = every other raid "has" a replay (the RAIDS rows, the hero and WATCH REPLAY can be checked before replay.c lands;
// WATCH REPLAY then says the replay could not be started)
static inline int rpl_local_find(int clan_day, const char *map, rpl_info_t *out) {
    if (clan_day % 2 || GetFileAttributesA("t2r-rpl-fake.txt") == INVALID_FILE_ATTRIBUTES) return 0;
    memset(out, 0, sizeof *out);
    snprintf(out->map, sizeof out->map, "%s", map ? map : "");
    snprintf(out->mode, sizeof out->mode, "SUPPLY RAID");
    snprintf(out->mlid, sizeof out->mlid, "fake-%d", clan_day);
    out->clan_day = clan_day; out->result = -1; out->len_s = 872; out->bytes = 41LL << 20; out->np = 8;
    return 1;
}
#else
static inline int rpl_local_find(int clan_day, const char *map, rpl_info_t *out) { (void)clan_day; (void)map; (void)out; return 0; }
#endif
static inline int rpl_local_count(void) { return 0; }
static inline int rpl_local_watch(const rpl_info_t *r) { (void)r; return 0; }
static inline int rpl_local_keep(const rpl_info_t *r, int keep) { (void)r; (void)keep; return 0; }
static inline const rpl_info_t *rpl_local_loading(float *progress) { if (progress) *progress = 0.0f; return 0; }
#endif

#endif
