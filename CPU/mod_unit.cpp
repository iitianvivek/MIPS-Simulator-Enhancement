#include "spim.h"
#include "string-stream.h"
#include "spim-utils.h"
#include "inst.h"
#include "reg.h"
#include "mod_unit.h"

void execute_custom_mod(unsigned int src1_val, unsigned int src2_val) {
    // 1. Check for hardware exceptions (Division by Zero)
    if (src2_val == 0) {
        run_error("Divide by zero exception in custom Modulo Unit");
        return;
    }
    
    // 2. Perform the calculation 
    // In SPIM, HI and LO are global variables defined in reg.h
    HI = src1_val % src2_val; // Remainder goes to HI
    LO = src1_val / src2_val; // Quotient goes to LO
    
    // Notice: We do NOT write to R[RD(inst)] here. 
    // The main program will use the 'mfhi' instruction to get the result.
}