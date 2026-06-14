#include "cpu/exec.h"
#include "memory/mmu.h"

void raise_intr(uint8_t NO, vaddr_t ret_addr) {
  rtl_push(&cpu.eflags);
  rtl_push(&cpu.cs);
  rtl_push(&ret_addr);

  vaddr_t Gate_addr = cpu.idtr.base + NO * 8;
  int32_t Gate_lo = vaddr_read(Gate_addr, 4) & 0xffff;  
  int32_t Gate_hi = vaddr_read(Gate_addr + 4, 4) & 0xffff0000; 

  // 直接更新 EIP
  cpu.eip = Gate_hi | Gate_lo;
  
  // 精准关中断
  cpu.eflags &= ~0x00000200u;
}

void dev_raise_intr() {
  cpu.INTR = true;
}
