#ifndef MOD_UNIT_H
#define MOD_UNIT_H

// Function prototype for the dedicated modulo functional unit.
// It takes two inputs (SRC1 and SRC2) just like the real hardware.
void execute_custom_mod(unsigned int src1_val, unsigned int src2_val);

#endif // MOD_UNIT_H