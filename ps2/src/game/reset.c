/* reset.c - what every screen does on its way out: stop drawing, stop loading, free it all
 * From kofxi-atomiswave's src/game/reset.c, the same game on another board. */

extern char D_009BD9A8;
extern char D_009BD3A8;            /* the loader's step */
extern int g_texture_queue_at;
extern int g_texture_request;

void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void nuLoadTextureReqStop(void);
void tasks_clear(void);
void texture_queue_mark(void);
void texture_queue_clear(void);
void texture_reads_clear(void);
void texture_users_clear(void);
void sounds_cut_all(void);
void music_stop(void);
void file_slots_close(void);
void palette_uploads_clear(void);

/* between two screens of the same mode */
void screen_reset(void)
{
    njSetBackColor(0, 0, 0);
    tasks_clear();
    music_stop();
    sounds_cut_all();
    file_slots_close();
    nuLoadTextureReqStop();
    D_009BD9A8 = 0;
    D_009BD3A8 = 0;
    g_texture_queue_at = -1;
    g_texture_request = -1;
    texture_queue_mark();
}

/* and leaving the mode: the characters' and the stage's memory too */
void mode_reset(void)
{
    njSetBackColor(0, 0, 0);
    tasks_clear();
    music_stop();
    sounds_cut_all();
    file_slots_close();
    nuLoadTextureReqStop();
    D_009BD9A8 = 0;
    D_009BD3A8 = 0;
    g_texture_queue_at = -1;
    g_texture_request = -1;
    texture_queue_mark();
    texture_queue_clear();
    texture_reads_clear();
    palette_uploads_clear();
    texture_users_clear();
}
