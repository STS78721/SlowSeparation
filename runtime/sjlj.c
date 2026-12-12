// Guest setjmp/longjmp across lifted code.
#ifdef _WIN32
#define __USE_MINGW_SETJMP_NON_SEH
#endif
#include <setjmp.h>

#include "cpu.h"
#include "dispatch.h"
#include "host.h"

typedef struct SjSlot {
    struct SjSlot *up;
    uint64_t lo, hi;
    int depth;
    jmp_buf jb;
} SjSlot;

void rt_sj_owner(Cpu *c, GuestFn body, uint64_t lo, uint64_t hi) {
    SjSlot s = {.up = c->sj, .lo = lo, .hi = hi, .depth = c->thread ? *kern_host_depth(c->thread) : 0};
    c->sj = &s;
    setjmp(s.jb);
    body(c);
    c->sj = s.up;
}

void rt_sj_resume(Cpu *c) {
    for (SjSlot *s = c->sj; s; s = s->up) {
        if (c->pc <= s->lo || c->pc >= s->hi) continue;
        static int logged;
        if (!__atomic_exchange_n(&logged, 1, __ATOMIC_RELAXED)) {
            char at[64], owner[64];
            rt_log("sjlj: longjmp to %s resumes setjmp owner %s", rt_guest_name(c->pc, at, sizeof at),
                   rt_guest_name(s->lo, owner, sizeof owner));
        }
        c->sj = s;
        if (c->thread) *kern_host_depth(c->thread) = s->depth;
        longjmp(s->jb, 1);
    }
}
