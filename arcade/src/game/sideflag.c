

/* the file's variables, in the order they have in RAM (8C369E9C-8C369EA0) */
/* sideflag.c - a byte of flags per side, set by its moves, and everybody's together
 * @base 8C0DB530 */
unsigned char g_8C369E9C[4];

void f_8C0DB530(long side, unsigned char flags)
{
    g_8C369E9C[side] = flags;
    return;
}

unsigned char f_8C0DB550(void)
{
    return g_8C369E9C[0] | g_8C369E9C[1] | g_8C369E9C[2] | g_8C369E9C[3];
}
