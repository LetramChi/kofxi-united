/* reset.c - what every screen does on its way out: stop drawing, stop loading, free it all
 * @base 8C0DB304 */

extern char g_8C12B0AC;
extern char g_8C12BF44;            /* the loader's step */
extern long g_texture_queue_at;
extern long g_texture_request;

void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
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
    g_8C12B0AC = 0;
    g_8C12BF44 = 0;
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
    g_8C12B0AC = 0;
    g_8C12BF44 = 0;
    g_texture_queue_at = -1;
    g_texture_request = -1;
    texture_queue_mark();
    texture_queue_clear();
    texture_reads_clear();
    palette_uploads_clear();
    texture_users_clear();
}
