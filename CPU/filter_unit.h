#ifndef FILTER_UNIT_H
#define FILTER_UNIT_H

/* Executes the memory-connected hardware filter unit.
   base_addr: Starting address of the data block in Data Memory (RS)
   bit_width: Memory bus/buffer configuration in bits: 32, 64, or 128 (RT) */
void execute_custom_filter(mem_addr base_addr, reg_word bit_width);

#endif