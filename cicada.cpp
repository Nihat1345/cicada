#include <iostream>
#include <process.hpp>

enum class Command{
  Attach,
  Resume,
  Registers,
  Register,
  Write,
  Read,
  Set,
  BreakPoint,
  Enable,
  Disable,
  Step,
  Error
};

Command string_as_commmand(std::string str){
  if(str == "attach") return Command::Attach;
  if(str == "continue") return Command::Resume;
  if(str == "registers") return Command::Registers;
  if(str == "register") return Command::Register;
  if(str == "write") return Command::Write;
  if(str == "read") return Command::Read;
  if(str == "set") return Command::Set;
  if(str == "breakpoint") return Command::BreakPoint;
  if(str == "enable") return Command::Enable;
  if(str == "disable") return Command::Disable;
  if(str == "step") return Command::Step;
  else return Command::Error;
}

std::vector<std::string> split(std::string str , char delimeter){
  std::vector<std::string> ans ;
  std::string current;
  for(char c: str){
    if(c == delimeter){
      ans.push_back(current);
      current.clear();
    }
    else current +=c; 
  }
  ans.push_back(current);
  return ans;
}

  process proc;

void handle_command(std::string str){
  std::vector<std::string> commands  = split(str, ' ');
  switch(string_as_commmand(commands[0])){
    case Command::Attach :{proc.attach(commands);} break;
    case Command::Resume:{proc.resume(commands);} break;
    case Command::Registers:{proc.read_all_registers(commands);}break;
    case Command::Register: {proc.read_one_register(commands);} break;
    case Command::Write: {proc.write_register(commands);} break;
    case Command::Read:{proc.read_memory(commands);}break;
    case Command::Set:{proc.write_memory(commands);} break;
    case Command::BreakPoint:{proc.breakpoint(commands);} break;
    case Command::Enable:{proc.enable(commands);} break;
    case Command::Disable:{proc.disable(commands);} break;
    case Command::Step:{proc.step(commands);} break;
    case Command::Error: break;
    default: break;
  }
}

int main(){
  struct sigaction sa{};
  sa.sa_handler = process::signal_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGINT,&sa,nullptr);
  std::string command;
  while(command != "quit"){
    std::cout<<"cicada> ";
    if(!std::getline(std::cin, command)){
      std::cout<<"\nEOF reached, exiting.\n";
      break;
    }
    handle_command(command);
  }
  return 0;
}
