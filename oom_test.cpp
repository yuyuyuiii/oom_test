#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include <iostream>
#include <vector>

const size_t MEM_BLOCK = 500 * 1024 * 1024;
const char* STOP_FILE = "/tmp/oom_test_stop";

void allocate_mem() {
  std::vector<char> data(MEM_BLOCK);
  while (access(STOP_FILE, F_OK) != 0) {
    sleep(1);
  }
}

int main() {
  std::cout << "====== OOM Test Start ======" << std::endl;
  std::cout << "To stop: touch " << STOP_FILE << std::endl;

  std::vector<pid_t> children;

  while (access(STOP_FILE, F_OK) != 0) {
    pid_t pid = fork();
    if (pid == 0) {
      allocate_mem();
      exit(0);
    } else {
      children.push_back(pid);
      std::cout << "Started worker PID=" << pid << " (alloc " << (MEM_BLOCK / (1024 * 1024)) << "MB)" << std::endl;
      usleep(500000);
    }
  }

  std::cout << "====== Stopping... ======" << std::endl;
  for (pid_t pid : children) {
    kill(pid, SIGKILL);
    waitpid(pid, nullptr, 0);
  }

  remove(STOP_FILE);
  std::cout << "====== OOM Test Stopped ======" << std::endl;

  return 0;
}
