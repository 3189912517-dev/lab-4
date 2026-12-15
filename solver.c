/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    cache_flush();
    cache_store(0);
    int allocate = cache_load(0);

    /* At shift 9 all blocks share a set. Halve the stride until
       E+1 blocks fit, which happens as soon as two sets are used. */
    unsigned step = 1u << (b + 9);
    int E = 1;
    for (; E <= 16; ++E) {
        cache_flush();
        for (int i = 0; i <= E; ++i)
            cache_load(i * step);
        int i = 0;
        while (i <= E && cache_load(i * step))
            ++i;
        if (i <= E) break;
    }
    int s = 1;
    for (; s < 9; ++s) {
        cache_flush();
        for (int i = 0; i <= E; ++i)
            cache_load(i << (b + s));
        int i = 0;
        while (i <= E && cache_load(i << (b + s)))
            ++i;
        if (i <= E) break;
    }

    /* Refresh block zero. FIFO evicts zero, LRU evicts one.
       Check both to detect random victims elsewhere in the set. */
    int policy = POLICY_LRU;
    if (E > 1) {
        for (int t = 0; t < 64; ++t) {
            unsigned base = t * 32u * step;
            cache_flush();
            for (int i = 0; i < E; ++i)
                cache_load(base + i * step);
            cache_load(base);
            cache_load(base + E * step);
            int observed = !cache_load(base) ? POLICY_FIFO :
                           cache_load(base + step) ? POLICY_RANDOM : POLICY_LRU;
            if (t && policy != observed) observed = POLICY_RANDOM;
            policy = observed;
            if (policy == POLICY_RANDOM) break;
        }
    }
    report(b, s, E, policy, allocate);
}
