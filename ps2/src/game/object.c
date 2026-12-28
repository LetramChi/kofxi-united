/* The object manager and the current task (0x1559E0-0x1563D0). Working names. */

#include "game/object.h"

extern char *strncpy(char *dst, const char *src, int n);
extern int strcmp(const char *a, const char *b);
extern void syMemCopy(void *dst, const void *src, int n);    /* memcpy */
extern void syMemSet(void *dst, int c, int n);              /* memset, bytes */
extern void syMemSet4(void *dst, int c, int n);              /* memset, words */
extern void *syCalloc(int n, int size);
extern void syFree(void *);
extern void halt(void);                                 /* stops */
extern unsigned char g_paused;       /* only the object called D_003DD248 runs */
extern char D_003DD248[];

/* 0x1559E0 */
Obj *task_parent(Obj *obj) {
    return obj->parent;
}

/* 0x1559F0: the memory of the parent */
void *task_parent_work(Obj *obj) {
    return task_parent(obj)->work;
}

/* 0x155A10: empties everything: objects, lists and heap */
void tasks_clear(void) {
    int i;
    Obj *obj;
    HeapBlock *heap;

    for (i = 0; i < OBJ_MAX; i++) {
        g_tasks[i].name[0] = 0;
        g_task_pool[i] = &g_tasks[i];
    }
    for (i = 0; i < OBJ_LISTS; i++) {
        g_task_lists[i].head = 0;
        g_task_lists[i].tail = 0;
    }
    syMemSet4(heap = D_0092F7C0, 0, 0x20202);
    heap->next = 0;
    heap->size = 0x80808;
    g_heap = heap;
    D_009B07D0 = 0;
}

/* 0x155B50: makes an object at the end of a list, with size bytes of its own; 0 if there is no room */
Obj *task_start(ObjFn fn, const char *name, int list, int size, Obj *parent) {
    Obj *obj;
    Obj *head;
    void *work;
    Obj *tail;

    if (list >= OBJ_LISTS) {
        return 0;
    }
    if ((obj = task_take_free()) == 0) {
        return 0;
    }
    if (size) {
        if ((work = heap_take(size)) == 0) {
            task_give_back(obj);
            return 0;
        }
        syMemSet(work, 0, size);
    } else {
        work = 0;
    }
    head = g_task_lists[list].head;
    tail = g_task_lists[list].tail;
    obj->unk00 = 0;
    obj->fn = fn;
    obj->next_fn = 0;
    obj->work = work;
    obj->parent = parent;
    obj->list = list;
    obj->frames = 0;
    strncpy(obj->name, name, 15);
    obj->name[15] = 0;
    if (head == 0) {
        obj->next = 0;
        head = obj;
        obj->prev = 0;
    } else {
        obj->next = 0;
        obj->prev = tail;
        tail->next = obj;
    }
    g_task_lists[list].head = head;
    g_task_lists[list].tail = obj;
    return obj;
}

/* 0x155CA0: deletes an object */
void task_end(Obj *obj) {
    Obj *head;
    Obj *tail;
    int list;

    if (obj->frames != -1) {
        list = obj->list;
        head = g_task_lists[list].head;
        tail = g_task_lists[list].tail;
        if (obj->work) {
            heap_give_back(obj->work);
        }
        if (head == tail) {
            head = 0;
            tail = 0;
        } else if (obj == head) {
            head = obj->next;
            head->prev = 0;
        } else if (obj == tail) {
            tail = obj->prev;
            tail->next = 0;
        } else {
            obj->prev->next = obj->next;
            obj->next->prev = obj->prev;
        }
        obj->frames = -1;
        g_task_lists[list].head = head;
        g_task_lists[list].tail = tail;
        task_give_back(obj);
    } else {
        halt();
    }
}

/* 0x155DA0: what the object runs from the next frame */
void object_set_function(ObjFn fn, Obj *obj) {
    if (obj) {
        obj->fn = fn;
    }
}

/* 0x155DC0 */
void task_rewind(Obj *obj) {
    obj->fn = obj->next_fn;
}

/* 0x155DD0: runs every object once, list by list. With g_paused set, only those called D_003DD248 */
void objects_run(void) {
    int i;
    Obj *obj;
    Obj *next;

    D_0092F770 = 0;
    for (i = 0; i < OBJ_LISTS; i++) {
        obj = g_task_lists[i].head;
        D_0092F370[i] = 0;
        while (obj) {
            next = obj->next;
            if (g_paused) {
                if (strcmp(obj->name, D_003DD248) != 0) {
                    if (obj->frames != -1 && next != obj->next) {
                        next = obj->next;
                    }
                    obj = next;
                    continue;
                }
                if (obj->frames != -1) {
                    obj->fn(obj);
                    if (obj->frames >= 0) {
                        obj->frames++;
                        if (obj->frames >= 100) {
                            obj->frames = 100;
                        }
                    }
                    D_0092F370[i]++;
                    D_0092F770++;
                }
                if (obj->frames != -1 && next != obj->next) {
                    next = obj->next;
                }
                obj = next;
            } else {
                if (obj->frames != -1) {
                    obj->fn(obj);
                    if (obj->frames >= 0) {
                        obj->frames++;
                        if (obj->frames >= 100) {
                            obj->frames = 100;
                        }
                    }
                    D_0092F370[i]++;
                    D_0092F770++;
                }
                if (obj->frames != -1 && next != obj->next) {
                    next = obj->next;
                }
                obj = next;
            }
        }
    }
    heap_free_blocks_join();
}

/* 0x155FE0: runs the current task */
void task_run_current(void) {
    D_0092F780.fn(&D_0092F780);
}

/* 0x156000: takes a free object */
Obj *task_take_free(void) {
    if (D_009B07D0 < OBJ_MAX) {
        return g_task_pool[D_009B07D0++];
    }
    return 0;
}

/* 0x156040: gives an object back */
void task_give_back(Obj *obj) {
    D_009B07D0--;
    g_task_pool[D_009B07D0] = obj;
}

/* 0x156070: takes memory from the heap: the first free block that is large enough, cut when at least 8 bytes are left */
void *heap_take(int size) {
    HeapBlock *block;
    HeapBlock *rest;
    HeapBlock *prev;
    int words;

    words = (size + 3) / 4;
    if (words == 0) {
        return 0;
    }
    size = words * 4 + sizeof(HeapBlock);
    prev = g_heap;
    block = prev;
    for (;;) {
        if (size <= block->size) {
            if (size == block->size) {
                block->size = -size;
                return block + 1;
            }
            if (size + sizeof(HeapBlock) <= block->size) {
                rest = (HeapBlock *)((char *)block + size);
                if (block->next == 0) {
                    rest->next = 0;
                } else {
                    rest->next = block->next;
                }
                if (block != prev) {
                    block->next = rest;
                }
                rest->size = block->size - size;
                block->next = rest;
                block->size = -size;
                return block + 1;
            }
        }
        if (block->next == 0) {
            return 0;
        }
        prev = block;
        block = block->next;
    }
}

/* 0x156140: gives memory back, joined with the free blocks before and after it */
void heap_give_back(HeapBlock *block) {
    HeapBlock *p;
    HeapBlock *prev;
    HeapBlock *next;

    if (block) {
        block--;
        prev = g_heap;
        p = prev;
        for (;;) {
            if (block == p) {
                break;
            }
            next = p->next;
            prev = p;
            p = next;
        }
        if (block->size < 0) {
            block->size = -block->size;
        }
        if ((HeapBlock *)((char *)prev + prev->size) == block) {
            if (prev->size > 0) {
                next = block->next;
                prev->next = next;
                prev->size += block->size;
                block = prev;
            }
        }
        if ((HeapBlock *)((char *)block + block->size) == block->next) {
            if (block->next->size > 0) {
                block->size += block->next->size;
                block->next = block->next->next;
            }
        }
    }
}

/* 0x156200: joins the heap's free blocks that are next to each other */
void heap_free_blocks_join(void) {
    HeapBlock *block;

    block = g_heap;
    while (block->next) {
        if (block->size >= 0) {
            if (block->next->size >= 0) {
                block->size += block->next->size;
                block->next = block->next->next;
            } else {
                block = block->next;
            }
        } else {
            block = block->next;
        }
        if (block->next == 0) {
            break;
        }
    }
}

/* 0x156280: sets the current task up, with memory of its own (copied from init when given) */
int task_setup_current(ObjFn fn, int unused, int size, const void *init, Obj *parent) {
    Obj *task = &D_0092F780;
    void *work;

    if (size) {
        work = syCalloc(1, (size + 0x1F) & ~0x1F);
        if (work == 0) {
            syFree(task);
            return 0;
        }
    } else {
        work = 0;
    }
    task->fn = fn;
    task->parent = parent;
    task->work = work;
    task->next_fn = 0;
    if (init) {
        if (work) {
            syMemCopy(work, init, size);
        }
    }
    return 1;
}

/* 0x156340: the task after the current one */
int task_after_current_set(ObjFn fn) {
    D_0092F780.next_fn = fn;
    return 1;
}

/* 0x156350 */
int task_set_with_next(ObjFn fn, ObjFn next) {
    task_set(fn);
    return task_after_current_set(next);
}

/* 0x156380 */
int task_set(ObjFn fn) {
    D_0092F780.fn = fn;
    return 1;
}

/* 0x156390: the current task's name */
int scene_set_name(const char *name) {
    strncpy(D_0092F780.name, name, 15);
    D_0092F780.name[15] = 0;
    return 1;
}
