// A pipe reader can wait for a prompt before sending the next line.
// Checking output after the program exits would hide a missing flush.
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>

#include "assert.h"
#include "jccbas.h"

#ifndef _WIN32
#include <poll.h>
#include <sys/wait.h>
#include <unistd.h>

enum operation { LINE_INPUT, INKEY, SLEEP };

static void check_prompt(enum operation op) {
  int input[2], output[2];
  if (pipe(input) == -1 || pipe(output) == -1) {
    perror("pipe");
    exit(1);
  }

  fflush(stdout);
  pid_t child = fork();
  if (child == -1) {
    perror("fork");
    exit(1);
  }

  if (child == 0) {
    close(input[1]);
    close(output[0]);
    if (dup2(input[0], STDIN_FILENO) == -1 || dup2(output[1], STDOUT_FILENO) == -1) {
      _exit(1);
    }
    close(input[0]);
    close(output[1]);
    alarm(5);

    putchar('>');
    switch (op) {
      case LINE_INPUT:
        free(bas_read_line());
        break;
      case INKEY:
        free(bas_inkey());
        break;
      case SLEEP:
        bas_sleep_f64(0.001);
        break;
    }
    // An ordinary exit would flush the prompt and mask a missing flush.
    _exit(0);
  }

  close(input[0]);
  close(output[1]);
  struct pollfd fd = {output[0], POLLIN, 0};
  char prompt;
  bool received = poll(&fd, 1, 2000) == 1 && read(output[0], &prompt, 1) == 1;
  if (op == LINE_INPUT) {
    close(input[1]);  // Only send EOF once we have checked for the prompt.
  }

  int status;
  bool exited = waitpid(child, &status, 0) == child;
  // Don't let INKEY$ or SLEEP mistake EOF on the pipe for a keypress.
  if (op != LINE_INPUT) {
    close(input[1]);
  }
  close(output[0]);
  assert_true_bool(exited && WIFEXITED(status) && WEXITSTATUS(status) == 0);
  assert_true_bool(received && prompt == '>');
}
#endif

int main(void) {
#ifdef _WIN32
  puts("Skipping pipe tests (requires fork)");
#else
  puts("LINE INPUT");
  check_prompt(LINE_INPUT);
  puts("INKEY$");
  check_prompt(INKEY);
  puts("SLEEP");
  check_prompt(SLEEP);
#endif
  return 0;
}
