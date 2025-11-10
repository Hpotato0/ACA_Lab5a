valgrind --tool=lackey --trace-mem=yes ./smm 2>&1 | python valgrind_to_trace.py | gzip > smm_trace.gz
