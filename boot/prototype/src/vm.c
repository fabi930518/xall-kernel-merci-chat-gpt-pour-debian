#include "vm.h"

#define REG_COUNT 4u
#define NBYTES ((XALL_MAX_BITS + 7u) / 8u)
enum { LDI = 1, WIDTH, INC, ADD, JNC, JNZ, CMP, JNE, SYS, HALT };
struct reg { unsigned char byte[NBYTES]; };

static void load(struct reg *x, unsigned value, unsigned n, unsigned mask)
{
    for (unsigned i = 0; i < n; ++i) {
        x->byte[i] = (unsigned char)value;
        value >>= 8;
    }
    x->byte[n - 1] &= mask;
}

static unsigned add(struct reg *dst, const struct reg *src, unsigned small,
                    unsigned n, unsigned mask)
{
    unsigned carry = small;
    for (unsigned i = 0; i < n; ++i) {
        unsigned sum = dst->byte[i] + (src ? src->byte[i] : 0u) + carry;
        if (i + 1 == n) {
            dst->byte[i] = sum & mask;
            return sum > mask;
        }
        dst->byte[i] = sum & 255u;
        carry = sum >> 8;
    }
    return 0;
}

static unsigned equal(const struct reg *a, const struct reg *b, unsigned n)
{
    for (unsigned i = 0; i < n; ++i)
        if (a->byte[i] != (b ? b->byte[i] : 0u)) return 0;
    return 1;
}

int xall_run(const unsigned char *image, unsigned len, unsigned bits, xall_emit emit)
{
    if (!image || !emit || bits < 9u || bits > XALL_MAX_BITS || len < 6u ||
        image[0] != 'X' || image[1] != 'A' || image[2] != 'L' ||
        image[3] != 'L' || image[4] != 0 ||
        image[5] == 0 || len != 6u + 3u * image[5]) return -1;
    unsigned n = (bits + 7u) / 8u, mask = (1u << (1u + (bits - 1u) % 8u)) - 1u;
    unsigned pc = 0, carry = 0, eq = 0;
    struct reg r[REG_COUNT];
    for (unsigned i = 0; i < REG_COUNT; ++i) load(&r[i], 0, n, mask);
    for (unsigned budget = 8192; budget; --budget) {
        if (pc >= image[5]) return -2;
        const unsigned char *i = image + 6u + 3u * pc++;
        unsigned a = i[1], b = i[2];
        switch (i[0]) {
        case LDI: case WIDTH:
            if (a >= REG_COUNT) return -2;
            load(&r[a], i[0] == LDI ? b : bits, n, mask);
            break;
        case INC: case ADD:
            if (a >= REG_COUNT || (i[0] == ADD && b >= REG_COUNT)) return -2;
            carry = i[0] == ADD ? add(&r[a], &r[b], 0, n, mask)
                               : add(&r[a], 0, 1, n, mask);
            break;
        case JNC: case JNE:
            if (a >= image[5]) return -2;
            if ((i[0] == JNC && !carry) || (i[0] == JNE && !eq)) pc = a;
            break;
        case JNZ:
            if (a >= REG_COUNT || b >= image[5]) return -2;
            if (!equal(&r[a], 0, n)) pc = b;
            break;
        case CMP:
            if (a >= REG_COUNT || b >= REG_COUNT) return -2;
            eq = equal(&r[a], &r[b], n);
            break;
        case SYS:
            if (a != XALL_BOOT_OK) return -2;
            emit(bits, a);
            break;
        case HALT: return (int)a;
        default: return -2;
        }
    }
    return -3;
}
