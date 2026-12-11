ENTRY(_start)
PHDRS { code PT_LOAD FLAGS(5); data PT_LOAD FLAGS(6); }
SECTIONS {
  . = 0x40380000;
  .text : { *(.literal .literal.*) *(.text.start) *(.text .text.*) *(.rodata .rodata.*) } :code
  . = 0x3fca0000;
  .receipt : { KEEP(*(.receipt)) } :data
  .data : { *(.data .data.*) } :data
  .bss (NOLOAD) : { *(.bss .bss.* COMMON) } :data
}
