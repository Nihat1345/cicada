#include <iostream>
#include <process.hpp>

enum class Command{
  Attach,
  Resume,
  Error
};

Command string_as_commmand(std::string str){
  if(str == "attach") return Command::Attach;
  if(str == "continue") return Command::Resume;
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

void handle_command(std::string str){
  std::vector<std::string> commands  = split(str, ' ');
  process proc;
  switch(string_as_commmand(commands[0])){
    case Command::Attach :{proc.attach(commands);} break;
    case Command::Resume:{proc.resume(commands);} break;
    case Command::Error: break;
    default: break;
  }
}

int main(){
  std::string command;
  while(command != "quit"){
    std::cout<<"cicada> ";
    std::getline(std::cin, command);
    handle_command(command);
  }
  return 0;
}
