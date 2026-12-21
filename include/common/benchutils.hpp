#pragma once

#include <chrono>
#include <cstdint>
#include <unistd.h>
#include <sys/syscall.h>
#include <linux/perf_event.h>
#include <iostream>

static __inline__ unsigned long long rdtsc(void) {
  unsigned hi, lo;
  __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
  return ( (unsigned long long)lo)|( ((unsigned long long)hi)<<32 );
}

struct perfcounter {
    int fd = -1;
    explicit perfcounter(uint64_t config) {
        struct perf_event_attr a = {};
        a.size = sizeof(a);
        a.type = PERF_TYPE_HARDWARE;
        a.config = config;            // PERF_COUNT_HW_CPU_CYCLES, _REF_CPU_CYCLES, _INSTRUCTIONS, ...
        a.disabled = 0;
        a.exclude_kernel = 1;         // userspace only; drop if you want kernel time too
        a.exclude_hv = 1;
        fd = syscall(__NR_perf_event_open, &a, /*pid=*/0 /*self*/, /*cpu=*/-1, -1, 0);
    }
    ~perfcounter() {
        close(fd);
    }
    uint64_t read() { uint64_t v = 0; if (fd >= 0) ::read(fd, &v, sizeof v); return v; }
};

struct bench_clock {
private:
    perfcounter real;

public: 
    explicit bench_clock() : real{PERF_COUNT_HW_CPU_CYCLES} {}
    uint64_t get_cycles() { return real.read(); }
};