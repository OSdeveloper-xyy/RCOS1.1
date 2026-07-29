ENTRY(kernel_setup)
SECTIONS 
{
    . = 0x8000;
    .entry : {
        KEEP(*(.entry))
    }
    .text : {
        *(.text*)
    }
    .rodata : {
        *(.rodata*)
    }
    .data : {
        *(.data*)
    }
    .bss (NOLOAD) : {
        *(.bss*)
        *(COMMON)
    }
    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
    }
    .pad : {
        FILL(0x00);
        BYTE(0);
        . = ALIGN(4096);
    }
}