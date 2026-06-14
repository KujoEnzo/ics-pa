#include "monitor/watchpoint.h"
#include "monitor/expr.h"

#define NR_WP 32

static WP wp_pool[NR_WP];
static WP *head, *free_;

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = &wp_pool[i + 1];
  }
  wp_pool[NR_WP - 1].next = NULL;

  head = NULL;
  free_ = wp_pool;
}
WP* new_wp() {
  if (free_ == NULL) {
    return NULL;
  }
  WP *wp = free_;
  free_ = free_->next;
  wp->next = head;
  head = wp;
  return wp;
}
void free_wp(WP *wp) {
  if (wp == NULL) {
    return;
  }
  WP *prev = NULL, *curr = head;
  while (curr != NULL) {
    if (curr == wp) {
      if (prev == NULL) {
        head = curr->next;
      } else {
        prev->next = curr->next;
      }
      curr->next = free_;
      free_ = curr;
      return;
    }
    prev = curr;
    curr = curr->next;
  }
}
int delete_wp(int no) {
  WP *prev = NULL, *curr = head;
  while (curr != NULL) {
    if (curr->NO == no) {
      if (prev == NULL) {
        head = curr->next;
      } else {
        prev->next = curr->next;
      }
      curr->next = free_;
      free_ = curr;
      return 0;
    }
    prev = curr;
    curr = curr->next;
  }
  return -1;
}
void wp_display(){
  WP *wp = head;
  while (wp != NULL) {
    printf("Watchpoint %d: %s = 0x%08x\n", wp->NO, wp->expr, wp->value);
    wp = wp->next;
  }
}
bool check_wp() {
  WP *wp = head; // 假设你的链表头指针叫 head
  bool changed = false;

  while (wp != NULL) {
    bool success;
    // 重新计算表达式当前的值
    uint32_t new_value = expr(wp->expr, &success); 
    
    if (!success) {
      printf("Error: Old expression '%s' evaluation failed.\n", wp->expr);
    }
    // 如果新值和旧值不相等，说明触发了监视点！
    else if (new_value != wp->value) {
      printf("Hit Watchpoint %d: %s\n", wp->NO, wp->expr);
      printf("Old value: 0x%08x\n", wp->value);
      printf("New value: 0x%08x\n", new_value);
      
      wp->value = new_value; // 更新为最新值
      changed = true;        // 标记有监视点被触发
    }
    wp = wp->next;
  }

  return changed; // 如果返回 true，主循环 cpu_exec 就会暂停
}
/* TODO: Implement the functionality of watchpoint */


