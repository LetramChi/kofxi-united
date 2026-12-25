

/* the file's variables, in the order they have in RAM (8C369E9C-8C369EA0) */
/* sideflag.c - a byte of flags per side, set by its moves, and everybody's together
 * From kofxi-atomiswave's src/game/sideflag.c, the same game on another board. */
unsigned char D_01DC0378[4];

unsigned char func_0031F460(int side, unsigned char flags)
{
    D_01DC0378[side] = flags;
    return flags;
}

unsigned char func_0031F480(void)
{
    return D_01DC0378[0] | D_01DC0378[1] | D_01DC0378[2] | D_01DC0378[3];
}
