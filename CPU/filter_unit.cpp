#include "spim.h"
#include "string-stream.h"
#include "spim-utils.h"
#include "inst.h"
#include "reg.h"
#include "mem.h"
#include "filter_unit.h"

void execute_custom_filter(mem_addr base_addr, reg_word bit_width) {
  int num_bytes = 0;

  /* 1. Validate the requested Data Memory bus/buffer bit-width */
  if (bit_width == 32) {
    num_bytes = 4;   /* 32-bit = 4 Bytes */
  } else if (bit_width == 64) {
    num_bytes = 8;   /* 64-bit = 8 Bytes */
  } else if (bit_width == 128) {
    num_bytes = 16;  /* 128-bit = 16 Bytes */
  } else {
    run_error("Filter Unit Error: Unsupported bit-width (%d). Use 32, 64, or 128.\n",
              bit_width);
    return;
  }

  /* 2. Internal 128-bit (16-byte) hardware buffer inside the accelerator */
  unsigned char buffer[16] = {0};

  /* Fetch data block directly from Data Memory (DM) into hardware buffer.
     Mask with 0xff so pixel values (0-255) are treated as unsigned bytes. */
  for (int i = 0; i < num_bytes; i++) {
    buffer[i] = (unsigned char)(read_mem_byte(base_addr + i) & 0xff);
  }

  /* 3. Execute filter operation based on memory width mode */
  if (bit_width == 128) {
    /* 128-bit (16-Byte) Mode:
       Bytes 0..8 hold the 3x3 image patch (9 pixels).
       10th byte (index 9) stores the filtered output pixel. */
    int sum = 0;
    for (int i = 0; i < 9; i++) {
      sum += buffer[i];
    }

    reg_word blurred_pixel = sum / 9;

    /* Write the result directly to the 10th byte in Data Memory */
    set_mem_byte(base_addr + 9, blurred_pixel);

  } else if (bit_width == 64) {
    /* 64-bit (8-Byte) Mode:
       Averages the first 7 bytes (0..6) and stores result in the 8th byte (index 7) */
    int sum = 0;
    for (int i = 0; i < 7; i++) {
      sum += buffer[i];
    }
    set_mem_byte(base_addr + 7, sum / 7);

  } else if (bit_width == 32) {
    /* 32-bit (4-Byte) Mode:
       Averages the first 3 bytes (0..2) and stores result in the 4th byte (index 3) */
    int sum = 0;
    for (int i = 0; i < 3; i++) {
      sum += buffer[i];
    }
    set_mem_byte(base_addr + 3, sum / 3);
  }
}