#include <stdio.h>
#include <fros/asm.h>
uint8_t color = 0x07;
uint8_t line[] = "________________________________________________________________________________";
uint32_t video_memory_point = 0x00000000;
uint32_t Base_address = 0x00000000;
static __attribute__((optimize("O0","no-inline"))) void pit_int(){
    __asm__ __volatile__ (
        "movl $0x00000100,%%ebx\n\t"
        "movw $0x0038,(%%ebx)\n\t"
        "movb $0x20,%%al\n\t"
        "outb %%al,$0x20\n\t"
        "iret\n\t"
        "jmp %[pit]"
        : 
        : [pit]"r"(pit_int)
        : "eax","ebx","memory"
    );
}
static __attribute__((optimize("O0","no-inline"))) void kernel_main(){
    __asm__ __volatile__ (
        "movl $0x00002028,%%ebx\n\t"
        "movl $0x00010000,(%%ebx)"
        : 
        : 
        : "ebx","memory"
    );
    creat_task(0x12000,0x4000,0x8000);
    __asm__ __volatile__ ("sti");
    for(;;){
        gototask(0x48);
    }
}
static __attribute__((optimize("O0","no-inline"))) void setup(){
    creat_ring0_tss(0x80,kernel_main);
    creat_ring0_tss(0x100,pit_int);
    __asm__ __volatile__ (
        "movl $0x6038,%%eax\n\t"
        "movl $0x00800067,(%%eax)\n\t"
        "movl $0x603C,%%eax\n\t"
        "movl $0x00008900,(%%eax)\n\t"
        "movl $0x6040,%%eax\n\t"
        "movl $0x01000067,(%%eax)\n\t"
        "movl $0x6044,%%eax\n\t"
        "movl $0x00008900,(%%eax)\n\t"

        "movl $0x2000,%%eax\n\t"
        "movw $0x6048,(%%eax)\n\t"
        "movl $0x2002,%%eax\n\t"
        "movw $0x0180,(%%eax)\n\t"

        "movl $0x1C00, %%eax\n\t"
        "movl $0x00000000, (%%eax)\n\t"
        "movl $0x1C04, %%eax\n\t"
        "movl $0x00000000, (%%eax)\n\t"
        "movl $0x2010, %%eax\n\t"
        "movw $0x1C08, (%%eax)"
        : 
        : 
        : "eax","memory"
    );
    
    uint8_t operand;
    //RTC
    outpb(0x70,0x0C);
    inpb(0x71);
    outpb(0x70,0x0B);
    outpb(0x71,0x12);
    outpb(0x70,0x0A);
    operand = inpb(0x71);
    operand = operand & 0xF0;
    outpb(0x70,0x0A);
    outpb(0x71,operand); 
    outpb(0x70,0x0C);
    inpb(0x71);
    //PIT
    outpb(0x43,0x34);
    outpb(0x40,0xA9);
    outpb(0x40,0x04);
    //8259A
    outpb(0x21,0xF8);
    outpb(0xA1,0xFE);
    //SSE
    __asm__ __volatile__(
        "fninit\n"
        "mov %%cr0, %%eax\n"
        "and $0xFFFFFFF3, %%eax\n"
        "or $0x02, %%eax\n"
        "mov %%eax, %%cr0\n"
        "mov %%cr4, %%eax\n"
        "or $0x00000600, %%eax\n"
        "mov %%eax, %%cr4\n"
        : 
        : 
        : "eax", "memory"
    );
    return;
}
__attribute__((section(".entry"),naked)) void kernel_setup(){
    __asm__ __volatile__ (
        "movw $0x10, %%ax\n\t"
        "movw %%ax, %%es\n\t"
        "movl $0x3FFF0000, %%edi\n\t"
        "movl $0x00000000, %%eax\n\t"
        "movl $0x10000, %%ecx\n\t"
        "cld\n\t"
        "rep stosb\n\t"
        "movl $0x00000000, %%edi\n\t"
        "movl $0x00000000, %%eax\n\t"
        "movl $0x4000, %%ecx\n\t"
        "rep stosb\n\t"
        "movl $0x3FFE0000, %%edi\n\t"
        "movl $0x00000000, %%eax\n\t"
        "movl $0x10000, %%ecx\n\t"
        "rep stosb\n\t"
        "movw $0x10, %%ax\n\t"
        "movw %%ax, %%ds\n\t"
        "movw $0x20, %%ax\n\t"
        "movw %%ax, %%es\n\t"
        "movw $0x18, %%ax\n\t"
        "movw %%ax, %%ss\n\t"
        "movl $0x0000FFF0, %%esp\n\t"
        : 
        : 
        : "eax", "ecx", "edi", "memory"
    );
    setup();
    video_memory_point -= 0x00000100;
    color = 0x70;
    printf("**Welcome to OpenFerain 26.0 system**");
    color = 0x07;
    video_memory_point = 0x00001700;
    uint32_t *s = (uint32_t *)line; 
    __asm__ __volatile__ (
        "movb $0x00,%%ah\n"
        "movl $80,%%ecx\n"
        "int $0x30\n"
        "movb $0x80,%%ah\n"
        "int $0x30"
        :
        : "S"(s),"D"(video_memory_point),"a"(color)
        : "ebx","edx","memory"
    );
    gototask(0x38);
    return;
}