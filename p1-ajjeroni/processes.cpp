#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

static void spawn_children(int curr_level, int max_level) {
    if (curr_level == max_level) {
        return;
    }

    pid_t left_child = fork();
    if (left_child < 0) {
        perror("child (left)");
        exit(1);
    } else if (left_child == 0) {
        std::cout << "[L] level=" << (curr_level + 1)
                  << " pid=" << getpid()
                  << " ppid=" << getppid() << "\n";
        spawn_children(curr_level + 1, max_level);
        exit(0);
    }

    pid_t right_child = fork();
    if (right_child < 0) {
        perror("child (right)");
        exit(1);
    } else if (right_child == 0) {
        std::cout << "[R] level=" << (curr_level + 1)
                  << " pid=" << getpid()
                  << " ppid=" << getppid() << "\n";
        spawn_children(curr_level + 1, max_level);
        exit(0);
    }

    int status;
    waitpid(left_child, &status, 0);
    waitpid(right_child, &status, 0);


}

int main() {

    int curr_level = 0;
    std::cout << "[P] level=" << curr_level 
              << " pid=" << getpid()
              << "\n";

    pid_t first = fork();

    if (first < 0) {
        std::cerr << "Error: creating child process" << std::endl;
        exit(EXIT_FAILURE);

    } else if (first == 0) {
        int max_level = 3;
        std::cout << "[C] level=" << (curr_level + 1)
                  << " pid=" << getpid()
                  << " ppid=" << getppid() << "\n";
        spawn_children(curr_level + 1, max_level);
        exit(0);
    } else {
        int status;
        waitpid(first, &status, 0);
        std::cout << "Original parent done.\n";
        return 0;
    }
}