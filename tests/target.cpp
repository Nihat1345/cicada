#include <iostream>
#include <unistd.h>

int main () {
  int i = 0;

  while(i < 5){
    std::cout<<i<<'\n';
    i++;
    sleep(1);
  }
  exit(1);
  return 0;
}
