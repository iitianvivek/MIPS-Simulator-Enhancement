.data
# 16-byte (128-bit) memory block:
# Bytes 0-8 (9 bytes): 3x3 pixel neighborhood: 10, 20, 30, 40, 50, 60, 70, 80, 90
# (Sum = 450, Average = 450 / 9 = 50)
# Byte 9 (10th byte): Initialized to 0 -> Hardware unit will write 50 here!
# Bytes 10-15: Remaining 6 padding bytes of the 16-byte block
img_block: .byte 10, 20, 30, 40, 50, 60, 70, 80, 90, 0, 0, 0, 0, 0, 0, 0

.text
.globl main
main:
    la   $t1, img_block    # $t1 = Base address of image block in Data Memory
    li   $t2, 128          # $t2 = 128-bit (16-byte) bus mode

    filt $t1, $t2          # Execute hardware filter on Data Memory

    lbu  $a0, 9($t1)       # Load the 10th byte (offset 9) into $a0 to verify
    li   $v0, 1            # Syscall 1: print_int (should print 50)
    syscall

    li   $v0, 10           # Exit
    syscall