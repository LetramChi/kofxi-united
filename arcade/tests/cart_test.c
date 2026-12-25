/* cart_test.c - cart.c's inflate and cipher against Python's (tests/cart.py runs it) */
#define ROM_SIZE 0x40000
#include "../port/src/cart.c"

const char *port_data = "data";
int window_can_pick;
FILE *window_pick(int what) { return 0; }
void window_error(const char *text) {}
void options_progress(const char *what, int percent) {}

int main(int argc, char **argv)         /* inflate IN OUT SIZE | decrypt IN OUT */
{
    FILE *f = fopen(argv[2], "rb"), *o = fopen(argv[3], "wb");
    u32 size = argc > 4 ? strtoul(argv[4], 0, 0) : ROM_SIZE;
    u8 *out = malloc(size + 1);

    if (argv[1][0] == 'i') {
        BITS *b = calloc(1, sizeof *b);
        fseek(f, 0, SEEK_END);
        b->left = ftell(f);
        rewind(f);
        b->f = f;
        if (!inflate(b, out, size)) return 3;
    } else {
        if (fread(out, 1, size, f) != size) return 2;
        decrypt(out);
    }
    fwrite(out, 1, size, o);
    fclose(o);
    return 0;
}
