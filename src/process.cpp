#include <process.hpp>

void process::wait(){
  int status;
  if(waitpid(pid_,&status,WUNTRACED) <0){
    std::perror("waitpid is failed\n");
    exit(-1);
  }
  if(WIFSTOPPED(status)){
    std::cout<<"Cicada is attached\n";
  }
  else if(WIFEXITED(status)){
    std::cerr<<"Child is exited unexpectedly\n";
    exit(-1);
  }
  else if(WIFSIGNALED(status)){
    std::cerr<<"Child is terminated by a signal\n";
    exit(-1);
  }
}

void process::attach(std::vector<std::string> commands){
  if(commands.size() < 2){
    std::cerr<<"Not enough arguments\n";
    exit(-1);
  }
  else if(commands.size() > 3){
    std::cerr<<"Attach is expected 1 or 2 arguments but given more\n";
    exit(-1);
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
      process::wait();
    }
  }
}


void process::resume(std::vector<std::string> command){
  if(command.size() > 1){
    std::cerr<<"Continue takes no argument \n";
    exit(-1);
  }
  if(ptrace(PTRACE_CONT,pid_,nullptr,nullptr)<0){
    std::perror("Couldn't continue\n");
    exit(-1);
  }
  process::wait();
}
