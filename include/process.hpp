#ifndef CICADA_PROCESS_HPP
#define CICADA_PROCESS_HPP

#include <iostream>
#include <wait.h>
#include <vector>
#include <unistd.h>
#include <string>
#include <sys/ptrace.h>

class process {
public:
  void attach(std::vector<std::string>);
  void resume(std::vector<std::string>);
  void wait(void);
private:
  pid_t pid_ = 0;
};

#endif // !CICADA_PROCESS_HPP

