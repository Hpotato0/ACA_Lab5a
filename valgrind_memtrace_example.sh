#!/bin/bash
valgrind --tool=lackey --trace-mem=yes ./smm 2>&1 | head -n 1000 > valgrind_memtrace_example.log
