#ifndef D
#define VYT2_GEN_ENUM
#define D(m, e, op)  V_##m = e * 32 + op,
enum vyt2_opcode {
#endif

/* D(mnemonic,  e_bit, op) */

D(trap,      0, 0x00)
D(bl,        0, 0x01)


#ifdef VYT2_GEN_ENUM
#undef VYT2_GEN_ENUM
#undef D
};
#endif
