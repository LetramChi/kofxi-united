

/* the file's variables, in the order they have in RAM (8C369E9C-8C369EA0) */
/* sideflag.c - a byte of flags per side, set by its moves, and everybody's together
 * From kofxi-atomiswave's src/game/sideflag.c, the same game on another board. */
unsigned char g_side_marks[4];

unsigned char side_mark_set(int side, unsigned char flags)
{
    g_side_marks[side] = flags;
    return flags;
}

unsigned char side_marks_all(void)
{
    return g_side_marks[0] | g_side_marks[1] | g_side_marks[2] | g_side_marks[3];
}
