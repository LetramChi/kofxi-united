/* SNK's object manager (0x1559E0-0x1563D0): 256 lists of objects run once a frame, and the current task, which is an
 * object of its own. Working names. */
#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

typedef struct Obj Obj;
typedef void (*ObjFn)(Obj *);

struct Obj {
    int unk00;
    int list;               /* +0x04 the list it is in: 0-0xFF, run in that order */
    ObjFn fn;               /* +0x08 what runs each frame */
    ObjFn next_fn;          /* +0x0C what 0x155DC0 puts in its place */
    void *work;             /* +0x10 its own memory */
    Obj *next;              /* +0x14 */
    Obj *prev;              /* +0x18 */
    Obj *parent;            /* +0x1C */
    short frames;           /* +0x20 frames run, up to 100; -1: deleted */
    char name[16];          /* +0x22 */
    char unk32[2];
};                          /* 0x34 bytes */

typedef struct {
    Obj *head;
    Obj *tail;
} ObjList;

/* a block of the objects' heap; its memory follows */
typedef struct HeapBlock {
    struct HeapBlock *next;
    int size;               /* with this header; negative: in use */
} HeapBlock;

#define OBJ_LISTS 0x100
#define OBJ_MAX 0x100

extern int D_0092F370[OBJ_LISTS];      /* objects run this frame, by list */
extern int D_0092F770;                 /* objects run this frame */
extern Obj D_0092F780;                 /* the current task: +8 is current_task, +0xC is next_task */
extern HeapBlock *g_heap;          /* the heap's first block */
extern HeapBlock D_0092F7C0[];         /* the heap, 0x80808 bytes */
extern ObjList g_task_lists[OBJ_LISTS];
extern unsigned short D_009B07D0;      /* objects in use: the next free one in g_task_pool */
extern Obj *g_task_pool[OBJ_MAX];       /* the free objects, as a stack */
extern Obj g_tasks[OBJ_MAX];

extern Obj *task_take_free(void);
extern void task_give_back(Obj *);
extern void *heap_take(int size);
extern void heap_give_back(HeapBlock *);
extern void heap_free_blocks_join(void);
extern int task_set(ObjFn);

#endif
