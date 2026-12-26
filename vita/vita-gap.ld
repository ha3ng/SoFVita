/* vita-elf-create appends SCE metadata to the text segment. Reserve room
   before the default script aligns the next writable segment. */
SECTIONS { . = . + 0x2000; } INSERT AFTER .eh_frame;
