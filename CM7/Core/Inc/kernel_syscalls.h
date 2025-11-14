#ifndef KERNEL_SYSCALLS_H
#define KERNEL_SYSCALLS_H

#include <stdint.h>
#include <sys/types.h>
#include "process.h"

int sys_millisleep(uint32_t req);
int sys_kill(pid_t pid, int sig);

#endif
