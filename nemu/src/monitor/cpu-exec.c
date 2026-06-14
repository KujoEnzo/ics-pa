#include "nemu.h"
#include "monitor/monitor.h"
#include "monitor/watchpoint.h"
/* The assembly code of instructions executed is only output to the screen
 * when the number of instructions executed is less than this value.
 * This is useful when you use the `si' command.
 * You can modify this value as you want.
 */
#define MAX_INSTR_TO_PRINT 10

int nemu_state = NEMU_STOP;

void exec_wrapper(bool);
void raise_intr(uint8_t NO, vaddr_t ret_addr);
/* Simulate how the CPU works. */
void cpu_exec(uint64_t n) {
  if (nemu_state == NEMU_END) {
    printf("Program execution has ended. To restart the program, exit NEMU and run again.\n");
    return;
  }
  nemu_state = NEMU_RUNNING;

  bool print_flag = n < MAX_INSTR_TO_PRINT;

  for (; n > 0; n --) {
    /* Execute one instruction, including instruction fetch,
     * instruction decode, and the actual execution. */
    exec_wrapper(print_flag);

#ifdef DEBUG
    /* TODO: check watchpoints here. */
    if(check_wp()){
      nemu_state = NEMU_STOP;
    }

#endif

#ifdef HAS_IOE
    extern void device_update();
    device_update();
#endif
    if (cpu.INTR && (cpu.eflags & 0x200)) {
      cpu.INTR = false;             // 1. 核心清除动作：立刻关掉门铃，防止重复触发！
      raise_intr(0x20, cpu.eip);    // 2. 触发 0x20 号时钟中断，传入当前正确的返回地址
    }
    if (nemu_state != NEMU_RUNNING) { return; }
  }

  if (nemu_state == NEMU_RUNNING) { nemu_state = NEMU_STOP; }
}