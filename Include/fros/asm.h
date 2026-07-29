#ifndef      ASM_H
#define      ASM_H
#include <stdint.h>
static inline uint8_t inpb(uint16_t port){
    uint8_t portout;
    __asm__ __volatile__ (
        "inb %%dx,%%al"
        : "=a"(portout)
        : "d"(port)
        : "memory"
    );
    return portout;
}
static inline void outpb(uint16_t port,uint8_t operand){
    __asm__ __volatile__ (
        "outb %%al,%%dx"
        : 
        : "a"(operand),"d"(port)
        : "memory"
    );
    return;
}
static __attribute__((optimize("O0","no-inline"))) void creat_ring0_tss(uint32_t tss_base,void (*func)(void)){
    __asm__ __volatile__ (
        "movl %[base], %%ebx\n"
        "movw $0x0000, 0x00(%%ebx)\n"    // 0x80 → 0(ebx) backtss
        "movw $0x0000, 0x02(%%ebx)\n"    // 0x82 → 2(ebx)
        "movl $0x000FFF0, 0x04(%%ebx)\n" // 0x84 → 4(ebx) esp0
        "movw $0x0018, 0x08(%%ebx)\n"    // 0x88 → 8(ebx) ss0
        "movw $0x0000, 0x0A(%%ebx)\n"    // 0x8A → 10(ebx)
        "movl $0x00000000, 0x0C(%%ebx)\n"// 0x8C → 12(ebx) esp1
        "movw $0x0000, 0x10(%%ebx)\n"    // 0x90 → 16(ebx) ss1
        "movw $0x0000, 0x12(%%ebx)\n"    // 0x92 → 18(ebx)
        "movl $0x00000000, 0x14(%%ebx)\n"// 0x94 → 20(ebx) esp2
        "movw $0x0000, 0x18(%%ebx)\n"    // 0x98 → 24(ebx) ss2
        "movw $0x0000, 0x1A(%%ebx)\n"    // 0x9A → 26(ebx)
        "movl $0x00000000, 0x1C(%%ebx)\n"// 0x9C → 28(ebx) cr3

        "movl %[entry], %%eax\n"
        "movl %%eax, 0x20(%%ebx)\n"      // 0xA0 → 32(ebx) eip = kernel_main

        "movl $0x00000202, 0x24(%%ebx)\n"// 0xA4 → 36(ebx) eflags
        "movl $0x00000000, 0x28(%%ebx)\n"// 0xA8 → 40(ebx) eax
        "movl $0x00000000, 0x2C(%%ebx)\n"// 0xAC → 44(ebx) ecx
        "movl $0x00000000, 0x30(%%ebx)\n"// 0xB0 → 48(ebx) edx
        "movl $0x00000000, 0x34(%%ebx)\n"// 0xB4 → 52(ebx) ebx
        "movl $0x000FFF0, 0x38(%%ebx)\n" // 0xB8 → 56(ebx) esp
        "movl $0x00000000, 0x3C(%%ebx)\n"// 0xBC → 60(ebx) ebp
        "movl $0x00000000, 0x40(%%ebx)\n"// 0xC0 → 64(ebx) esi
        "movl $0x00000000, 0x44(%%ebx)\n"// 0xC4 → 68(ebx) edi

        "movw $0x0020, 0x48(%%ebx)\n"    // 0xC8 → 72(ebx) es
        "movw $0x0000, 0x4A(%%ebx)\n"    // 0xCA → 74(ebx)
        "movw $0x0008, 0x4C(%%ebx)\n"    // 0xCC → 76(ebx) cs
        "movw $0x0000, 0x4E(%%ebx)\n"    // 0xCE → 78(ebx)
        "movw $0x0018, 0x50(%%ebx)\n"    // 0xD0 → 80(ebx) ss
        "movw $0x0000, 0x52(%%ebx)\n"    // 0xD2 → 82(ebx)
        "movw $0x0010, 0x54(%%ebx)\n"    // 0xD4 → 84(ebx) ds
        "movw $0x0000, 0x56(%%ebx)\n"    // 0xD6 → 86(ebx)
        "movw $0x0000, 0x58(%%ebx)\n"    // 0xD8 → 88(ebx) fs
        "movw $0x0000, 0x5A(%%ebx)\n"    // 0xDA → 90(ebx)
        "movw $0x0000, 0x5C(%%ebx)\n"    // 0xDC → 92(ebx) gs
        "movw $0x0000, 0x5E(%%ebx)\n"    // 0xDE → 94(ebx)
        "movw $0x0000, 0x60(%%ebx)\n"    // 0xE0 → 96(ebx) ldt
        "movw $0x0000, 0x62(%%ebx)\n"    // 0xE2 → 98(ebx)
        "movw $0x0000, 0x64(%%ebx)\n"    // 0xE4 → 100(ebx)
        "movw $0x0068, 0x66(%%ebx)\n"    // 0xE6 → 102(ebx) IO bitmap
        : 
        : [base] "r"(tss_base),[entry] "r"(func)
        : "eax","ebx","memory"
    );
    return;
}
static __attribute__((optimize("O0","no-inline"))) void creat_task(uint32_t TaskBase,uint32_t TaskCSlimit,uint32_t TaskDSlimit){
    __asm__ __volatile__ (
        "movb $0x01,%%bh\n\t"
        "int $0x31"
        :
        : "a"(TaskBase),"S"(TaskCSlimit),"D"(TaskDSlimit)
        : "ecx","edx","ebx","memory"
    );
    return;
}
static __attribute__((optimize("O0","no-inline"))) void gototask(uint16_t tss_segment){
    uint32_t *gdt_tss_p = (uint32_t *)(tss_segment + 0x6004);
    __asm__ __volatile__ ("movl $0x00008900,(%%eax) ": : "a" (gdt_tss_p): "memory"); //Clear Busy
    static struct{
        uint32_t offset;
        uint16_t segment;
    }__attribute__((packed)) call_data;
    call_data.offset = 0;
    call_data.segment = tss_segment;
    __asm__ __volatile__ (
        "lcall (%%ebx)"
        :
        : "b"(&call_data)
        : "memory"
    );
    return;
}

#endif