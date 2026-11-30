.text
    .globl main
main:
    # 1. Load test values into source registers
    li $t1, 22          # Dividend (SRC1)
    li $t2, 7           # Divisor (SRC2)

    mod $t1, $t2        

    mfhi $t0            
    mflo $t3            

    li $v0, 10
    syscall