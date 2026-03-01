#include <iostream>
#include <unistd.h>

int global = 12345;

int main () {
  int i = 0;
  std::cout<<&global<<"\n";

  while(i < 5){
    std::cout<<i<<'\n';
    i++;
    sleep(1);
  }
  exit(1);
  return 0;
}
