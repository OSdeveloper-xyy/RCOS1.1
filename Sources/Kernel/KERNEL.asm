bits 32
org 0x8000
section .text
    global _ready
_ready:
    mov ax,0x10
    mov es,ax
    mov edi,0x3FFF0000
    mov eax,0x00000000
    mov ecx,0x10000
    cld
    rep stosb
    mov edi,0x00000000
    mov eax,0x00000000
    mov ecx,0x4000
    rep stosb
    mov edi,0x3FFE0000
    mov eax,0x00000000
    mov ecx,0x10000
    rep stosb

    mov ax,0x10
    mov ds,ax
    mov ax,0x20
    mov es,ax
    mov ax,0x18
    mov ss,ax
    mov esp,0x0000FFF0
    
    mov word [0x80],0x0000   ;backtss
    mov word [0x82],0x0000
    mov dword [0x84],0x000FFF0 ;esp0
    mov word [0x88],0x0018 ;ss0
    mov word [0x8A],0x0000 
    mov dword [0x8C],0x00000000 ;esp1
    mov word [0x90],0x0000    ;ss1
    mov word [0x92],0x0000
    mov dword [0x94],0x00000000 ;esp2
    mov word [0x98],0x0000   ;ss2
    mov word [0x9A],0x0000
    mov dword [0x9C],0x00000000 ;cr3
    mov eax,_kernel_main
    mov dword [0xA0],eax  ;eip
    mov dword [0xA4],0x00000202 ;eflags
    mov dword [0xA8],0x00000000 ;eax
    mov dword [0xAC],0x00000000 ;ecx
    mov dword [0xB0],0x00000000 ;edx
    mov dword [0xB4],0x00000000 ;ebx
    mov dword [0xB8],0x0000FFF0 ;esp
    mov dword [0xBC],0x00000000 ;ebp
    mov dword [0xC0],0x00000000 ;esi
    mov dword [0xC4],0x00000000 ;edi
    mov word [0xC8],0x0020 ;es
    mov word [0xCA],0x0000
    mov word [0xCC],0x0008 ;cs
    mov word [0xCE],0x0000
    mov word [0xD0],0x0018 ;ss
    mov word [0xD2],0x0000
    mov word [0xD4],0x0010 ;ds
    mov word [0xD6],0x0000
    mov word [0xD8],0x0000 ;fs
    mov word [0xDA],0x0000
    mov word [0xDC],0x0000 ;gs
    mov word [0xDE],0x0000
    mov word [0xE0],0x0000 ;ldt
    mov word [0xE2],0x0000
    mov word [0xE4],0x0000
    mov word [0xE6],0x0068 ;i/o_addr

    mov dword [0x6038],0x00800067
    mov dword [0x603C],0x00008900

    call _pit_tss
    call _ldt_init

    ;RTC
    mov al,0x0C
    out 0x70,al
    in al,0x71

    mov al,0x0B
    out 0x70,al
    mov al,0x12
    out 0x71,al

    mov al,0x0A
    out 0x70,al
    in al,0x71
    and al,0xF0
    mov ah,al
    mov al,0x0A
    out 0x70,al
    mov al,ah
    out 0x71,al

    mov al,0x0C
    out 0x70,al
    in  al,0x71 

    ;PIT
    mov al,0x34
    out 0x43,al
    mov al,0xA9
    out 0x40,al
    mov al,0x04
    out 0x40,al

    ;8259A
    mov al,0xF8
    out 0x21,al
    mov al,0xFE
    out 0xA1,al

    ;SSE
    fninit
    mov eax,cr0 
    and eax,0xFFFFFFF3
    or  eax,0x02
    mov cr0,eax
    mov eax,cr4
    or  eax,0x00000600
    mov cr4,eax

    mov dword [0x2028],0x00010000
    mov bh,0x01
    mov eax,0x00012000 ;application base
    mov esi,0x00004000 ;code limit
    mov edi,0x00008000 ;data limit
    int 0x31

    jmp 0x38:0


;=====kernel=====


_kernel_main:
    mov ax,0x0070
    mov esi,msg1
    mov edi,0x0000
    mov ecx,37
    int 0x30
    mov ax,0x0007
    mov esi,line
    mov edi,0x1700
    mov ecx,80
    int 0x30
    sti
_kernel_main_loop:
    mov dword [0x604C],0x00008900
    call 0x48:0    ;task command
    jmp _kernel_main_loop
;================
_pit_tss:
    mov word [0x100],0x0038   ;backtss
    mov word [0x102],0x0000
    mov dword [0x104],0x0000FFF0 ;esp0
    mov word [0x108],0x0018 ;ss0
    mov word [0x10A],0x0000
    mov dword [0x10C],0x00000000
    mov word [0x110],0x0000
    mov word [0x112],0x0000
    mov dword [0x114],0x00000000
    mov word [0x118],0x0000
    mov word [0x11A],0x0000
    mov dword [0x11C],0x00000000 ;cr3
    mov eax,_PIT_INT
    mov dword [0x120],eax  ;eip
    mov dword [0x124],0x00004002 ;eflags
    mov dword [0x128],0x00000000 ;eax
    mov dword [0x12C],0x00000000 ;ecx
    mov dword [0x130],0x00000000 ;edx
    mov dword [0x134],0x00000000 ;ebx
    mov dword [0x138],0x0000FFF0 ;esp
    mov dword [0x13C],0x00000000 ;ebp
    mov dword [0x140],0x00000000 ;esi
    mov dword [0x144],0x00000000 ;edi
    mov word [0x148],0x0020 ;es
    mov word [0x14A],0x0000
    mov word [0x14C],0x0008 ;cs
    mov word [0x14E],0x0000
    mov word [0x150],0x0018 ;ss
    mov word [0x152],0x0000
    mov word [0x154],0x0010 ;ds
    mov word [0x156],0x0000
    mov word [0x158],0x0000 ;fs
    mov word [0x15A],0x0000
    mov word [0x15C],0x0000 ;gs
    mov word [0x15E],0x0000
    mov word [0x160],0x0000 ;ldt
    mov word [0x162],0x0000
    mov word [0x164],0x0000
    mov word [0x166],0x0068 ;i/o_addr

    mov dword [0x6040],0x01000067
    mov dword [0x6044],0x00008900

    mov word [0x2000],0x6048
    mov word [0x2002],0x0180
    ret
_PIT_INT:
    mov word [0x100],0x0038 ;kernel
    mov al,0x20
    out 0x20,al
    iret
    jmp _PIT_INT
_ldt_init:
    mov dword [0x1C00],0x00000000
    mov dword [0x1C04],0x00000000
    mov word [0x2010],0x1C08
    ret
msg1 db '**Welcome to OpenFerain 26.0 system**'
msg2 db 'If you can see this,pit ok'
line db '________________________________________________________________________________'
times 4096 - ($ - $$) db 0