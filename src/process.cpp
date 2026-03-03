#include <process.hpp>

void process::wait(){
  int status;
  if(waitpid(pid_,&status,WUNTRACED) <0){
    std::perror("waitpid is failed\n");
    exit(-1);
  }
  if(ptrace(PTRACE_GETREGS,pid_,nullptr,&regs)<0){
    std::perror("reading registers is failed\n");
    exit(-1);

  }
  if(WIFSTOPPED(status)&& WSTOPSIG(status)== SIGTRAP){
    uintptr_t rip=regs.rip-1;
    if(breakpoint_.count(rip)) process::handle_breakpoint(rip);
    else std::cout<<"Child is stopped.\n";

  }
  else if(WIFEXITED(status)){
    std::cerr<<"\nChild is exited unexpectedly\n";
    std::exit(-1);
  }
  else if(WIFSIGNALED(status)){
    std::cerr<<"\nChild is terminated by a signal\n";
    std::exit(-1);
  }
}

void process::breakpoint(std::vector<std::string> commands){
  if(commands.size() != 2){
    std::cerr<<"breakpoint takes 1 argument\n";
    std::exit(-1);
  }
  uintptr_t address = static_cast<uintptr_t>(std::stoull(commands[1],nullptr,0));

  long data = ptrace(PTRACE_PEEKDATA,pid_,(void*)address, nullptr);
  long new_data = (data & ~0xff)| 0xcc;
  breakpoint_[address] = data;
  if(ptrace(PTRACE_POKEDATA,pid_,(void*)address,new_data)<0){
    std::perror("writing memory is failed\n");
    std::exit(-1);
  }
  else std::cout<<std::hex<<"Breakpoint is set to address "<< address<<'\n';
}

void process::handle_breakpoint(uintptr_t address){
  if(ptrace(PTRACE_GETREGS,pid_,nullptr,&regs)<0){
    std::perror("getting registers if failed\n");
    std::exit(-1);
  }
  regs.rip--;
  if(ptrace(PTRACE_SETREGS,pid_,nullptr,&regs)){
    std::perror("setting registers is failed\n");
    std::exit(-1);
  }
  long original_data = breakpoint_[address];
  if(ptrace(PTRACE_POKEDATA,pid_, (void*)address,original_data)<0){
    std::perror("writing memory is failed\n");
    std::exit(-1);
  }
  if(ptrace(PTRACE_SINGLESTEP,pid_,nullptr,nullptr)<0){
    std::perror("single step is failed\n");
    std::exit(-1);
  }
  process::wait();
  long new_data = (address & ~0xff)|0xcc;
  if(ptrace(PTRACE_POKEDATA,pid_,(void*)address,new_data)<0){
    std::perror("re-insert breakpoint is failed\n");
    std::exit(-1);
  }
  else std::cout<<"breakpoint at 0x"<<std::hex<<address<<'\n'; 
  
}

struct user_regs_struct process::read_all_registers(std::vector<std::string> commands){
  if(commands.size() > 2){
    std::cerr<<"registers take no arguments\n";
    std::exit(-1);
  }

  if(ptrace(PTRACE_GETREGS,pid_,nullptr,&regs)<0){
    std::perror("Couldn't read registers\n");
    std::exit(-1);
  }

  for(int i = 0; i<18; i++){
    std::cout<<names[i]<<" = "<<std::hex<<*regs_arg[i]<<'\n';
  }
  return regs;
}

struct user_regs_struct process::read_one_register(std::vector<std::string> commands){
  if(commands.size() > 3){
    std::cerr<<"registers take one arguments\n";
    std::exit(-1);
  }

  if(ptrace(PTRACE_GETREGS,pid_,nullptr,&regs)<0){
    std::perror("Couldn't read one registers\n");
    std::exit(-1);
  }
  std::string arg = commands[1];
  for(char &c: arg){
    c = std::toupper(c);
  }
  for(int i = 0; i<18; i++){
    if(names[i] == arg )std::cout<<names[i]<<" = "<<std::hex<<*regs_arg[i]<<'\n';
  }
  return regs;
}

void process::enable(std::vector<std::string> commands){
  if(commands.size() != 2){
    std::cerr<<"enable takes 1 argument\n";
    std::exit(-1);
  }
  uintptr_t address = static_cast<uintptr_t>(std::stoull(commands[1],nullptr,0));
  auto it = breakpoint_.find(address);
  if(it == breakpoint_.end()){
    std::cerr<<"No breakpoint at that location\n";
    std::exit(-1);
  }
  long data = it->second;
  long new_data = (data & ~0xff)|0xcc;
  if(ptrace(PTRACE_POKEDATA,pid_, (void*)address,new_data)<0){
    std::perror("writing data is failed\n");
    std::exit(-1);
  }
  std::cout<<"Breakpoint at 0x"<<std::hex<<address<<" enabled"<<'\n';
}
void process::disable(std::vector<std::string> commands){
  if(commands.size() != 2){
    std::cerr<<"disable takes 1 argument\n";
    std::exit(-1);
  }
  
  uintptr_t address = static_cast<uintptr_t>(std::stoull(commands[1],nullptr,0));
  auto it = breakpoint_.find(address);
  if(it == breakpoint_.end()){
    std::cerr<<"No breakpoint at that location\n";
    std::exit(-1);
  }
  long data = it->second;
  if(ptrace(PTRACE_POKEDATA,pid_, (void*)address,data)<0){
    std::perror("writing data is failed\n");
    std::exit(-1);
  }
  std::cout<<"Breakpoint at 0x"<<std::hex<<address<<" disabled"<<'\n';
}

void process::step(std::vector<std::string> commands){
  if(commands.size() != 1){
    std::cerr<<"step takes no argument\n";
    std::exit(-1);
  }
  ptrace(PTRACE_GETREGS, pid_, nullptr, &regs);
  std::cout << "RIP before step: 0x" << std::hex << regs.rip << "\n";
  if(ptrace(PTRACE_SINGLESTEP,pid_,nullptr,nullptr)<0){
    std::perror("single step is failed\n");
    std::exit(-1);
  }
  process::wait();
}
void process::write_register(std::vector<std::string> commands){
  if(commands.size() >3){
    std::cerr<<"Write takes two arguments\n";
    std::exit(-1);
  }
  uint64_t arg = std::stoull(commands[2]);

  if(ptrace(PTRACE_GETREGS,pid_,nullptr,&regs)<0){
    std::perror("Couldn't read the registers\n");
    exit(-1);
  }
  std::string reg = commands[1];
  for(char &c: reg){
    c = toupper(c);
  }
  for(int i = 0; i<18; i++){
    if(reg == names[i]){
      *regs_arg[i] = arg;
      std::cout << "Setting is successful " << names[i] << "<<" << arg << '\n';
    }

  }
  if(ptrace(PTRACE_SETREGS,pid_,nullptr,&regs)<0){
    std::perror("Setting is failed\n");
    exit(-1);
  }
}

void process::attach(std::vector<std::string> commands){
  if(commands.size() < 2){
    std::cerr<<"Not enough arguments\n";
    std::exit(-1);
  }
  else if(commands.size() > 3){
    std::cerr<<"Attach is expected 1 or 2 arguments but given more\n";
    std::exit(-1);
  }
  else if(commands.size() == 2){
    pid_ = fork();
    if((pid_ < 0)){
      std::cerr<<"Fork failed\n";
      std::exit(-1);
    }
    if(pid_ == 0){
      if(ptrace(PTRACE_TRACEME, 0, nullptr,nullptr)<0){
        std::perror("Tracing is failed\n");
        std::exit(-1);
      }
      std::string program_path = commands[1];
      if(execl(program_path.c_str(),program_path.c_str(),nullptr)<0){
        std::perror("Exec failed\n");
        std::exit(-1);
      }
    }
    else{
      std::cout<<"Cicada is attached\n";
      process::wait();
    }
  }
}

void process::interrupt(int sig){
  if(pid_ <= 0){
    std::cerr<<"No child interrupt\n";
    return;
  }
  if(ptrace(PTRACE_INTERRUPT,pid_, nullptr,nullptr)){
    std::perror("Interuppt is failed\n");
    return;
  }
  wait();
  std::cout<<"Child interrupted, ready for inspection\n";
  std::cout<<sig<<"\n";

}

void process::read_memory(std::vector<std::string> commands){
  if(commands.size() > 2){
    std::cerr<<"Read take one argument\n";
    std::exit(-1);
  }
  uintptr_t address = static_cast<uintptr_t>(std::stoull(commands[1],nullptr,0));
  long data;
  if((data = ptrace(PTRACE_PEEKDATA,pid_,(void*)address,nullptr))<0){
    std::perror("reading memory is failed\n");
    std::exit(-1);
  }
  else std::cout<<std::hex<<data<<'\n';
}

void process::write_memory(std::vector<std::string> commands){
  if(commands.size() !=  3){
    std::cerr<<"Set takes 3 arguments";
    std::exit(-1);
  }
  uintptr_t address = static_cast<uintptr_t>(std::stoull(commands[1],nullptr,0));
  long value = static_cast<long>(std::stoull(commands[2],nullptr,0));
  errno = 0;
  ptrace(PTRACE_POKEDATA,pid_,(void*)address,value);
  if(errno != 0){
    std::perror("writing memory is failed\n");
    std::exit(-1);
  }
}

process* process::instance = nullptr;

void process::signal_handler(int sig){
  if(instance) instance->interrupt(sig);
}

void process::resume(std::vector<std::string> command){
  if(command.size() > 1){
    std::cerr<<"Continue takes no argument \n";
    std::exit(-1);
  }
  if(ptrace(PTRACE_CONT,pid_,nullptr,nullptr)<0){
    std::perror("Couldn't continue\n");
    std::exit(-1);
  }
  process::wait();
}
