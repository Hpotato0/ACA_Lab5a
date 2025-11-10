"""
Converts valgrind lackey memory trace to binary format for core.cpp simulator.

Usage: valgrind --tool=lackey --trace-mem=yes ./program 2>&1 | python valgrind_to_trace.py | gzip > trace.gz
"""

import sys
import struct
import re

INST_TYPE_OTHER = 0 # includes both ALU and OTHER
INST_TYPE_LOAD = 1
INST_TYPE_STORE = 2

def parse_valgrind_line(line):
    """
    Parse a valgrind trace line.
    Format: TYPE ADDRESS,SIZE
    where TYPE is 'I', 'L', 'S', or 'M'
    """
    line = line.strip()
    if not line:
        return None
    
    match = re.match(r'\s*([ILSM])\s+([0-9a-fA-F]+),(\d+)', line)
    if not match:
        return None
    
    access_type = match.group(1)
    address = int(match.group(2), 16)
    size = int(match.group(3))
    
    return (access_type, address, size)

def convert_trace():
    """
    convert valgrind trace into lab4 format
    """
    
    for line in sys.stdin:
        parsed = parse_valgrind_line(line)
        if parsed is None:
            continue
        
        access_type, address, size = parsed
        
        # ignore instruction fetches and read-modify-writes
        # just put 0 for all instruction addresses
        # using the lower 32bits for address should be okay, or we have to change addr type to uint64_t in lab4
            
        if access_type == 'L':
            # load
            ldst_addr = address & 0xFFFFFFFF
            sys.stdout.buffer.write(struct.pack('<IBI', 0, INST_TYPE_LOAD, ldst_addr))
            
        elif access_type == 'S':
            # store
            ldst_addr = address & 0xFFFFFFFF
            sys.stdout.buffer.write(struct.pack('<IBI', 0, INST_TYPE_STORE, ldst_addr))

    sys.stdout.buffer.flush()

if __name__ == '__main__':
    try:
        convert_trace()
    except KeyboardInterrupt:
        sys.exit(0)
    except BrokenPipeError:
        # pipe closed
        sys.exit(0)

