#!/usr/bin/env python3
import time
import os

print("====== OOM Test Start ======")
print("To stop: touch /tmp/oom_test_stop")

MEM_BLOCK = 50 * 1024 * 1024  # 50MB
STOP_FILE = "/tmp/oom_test_stop"

def allocate_mem():
    data = bytearray(MEM_BLOCK)
    while not os.path.exists(STOP_FILE):
        time.sleep(1)

processes = []

try:
    while not os.path.exists(STOP_FILE):
        pid = os.fork()
        if pid == 0:
            allocate_mem()
            exit(0)
        else:
            processes.append(pid)
            print(f"Started worker PID={pid} (alloc {MEM_BLOCK // (1024*1024)}MB)")
            time.sleep(0.5)
except KeyboardInterrupt:
    print("\n====== Stopping... ======")

for pid in processes:
    try:
        os.kill(pid, 9)
    except:
        pass

if os.path.exists(STOP_FILE):
    os.remove(STOP_FILE)

print("====== OOM Test Stopped ======")
