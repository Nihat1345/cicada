#ifndef CICADA_PROCESS_HPP
#define CICADA_PROCESS_HPP

#include <iostream>
#include <wait.h>
#include <unordered_map>
#include <vector>
#include <unistd.h>
#include <string>
#include <sys/ptrace.h>
#include <signal.h>
#include <cstdint>
#include <sys/user.h>

class process {
public:
  void attach(std::vector<std::string>);
  void resume(std::vector<std::string>);
  void interrupt(int);
  void wait(void);
  process(){
    regs_arg = {
    &regs.rax,&regs.rbx,&regs.rcx,&regs.rdx,
    &regs.rsi,&regs.rdi,&regs.rbp,&regs.rsp,
    &regs.r8,&regs.r9,&regs.r10,&regs.r11,
    &regs.r12,&regs.r13,&regs.r14,&regs.r15,
    &regs.rip,&regs.eflags
  };

  }

  struct user_regs_struct read_all_registers(std::vector<std::string>);
  struct user_regs_struct read_one_register(std::vector<std::string>);
  void read_memory(std::vector<std::string>);
  void write_memory(std::vector<std::string>);
  void write_register(std::vector<std::string>);
  void update_registers();
  void breakpoint(std::vector<std::string>);
  void handle_breakpoint(uintptr_t address);
  void enable(std::vector<std::string>);
  void disable(std::vector<std::string>);
  void step(std::vector<std::string>);
  static process* instance;
  static void signal_handler(int);
private:
  pid_t pid_ = 0;
  struct user_regs_struct regs;
  std::unordered_map<uintptr_t,long> breakpoint_;

  std::vector<unsigned long long* > regs_arg;
  std::vector<std::string> names = {
      "RAX","RBX","RCX","RDX","RSI","RDI","RBP","RSP",
      "R8","R9","R10","R11","R12","R13","R14","R15",
      "RIP","EFLAGS"
  };
};

#endif // !CICADA_PROCESS_HPP

