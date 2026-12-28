/* checks.c - the ten checks record.c asks for by number, all of them "yes"
 * @base 8C0DB51C */

long check_always(void *o);

long (*g_8C131A70[10])(void *o) = {
    check_always, check_always, check_always, check_always, check_always,
    check_always, check_always, check_always, check_always, check_always,
};

long check_always(void *o)
{
    return 1;
}
