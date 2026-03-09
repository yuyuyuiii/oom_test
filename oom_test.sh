#!/bin/bash
echo "====== OOM Test Start ======"
echo "To stop: touch /tmp/oom_test_stop"

MEM_BLOCK=50
STOP_FILE="/tmp/oom_test_stop"

allocate_mem() {
    a=$(yes | tr -d '\n' | head -c ${MEM_BLOCK}M)
    while [ ! -f "$STOP_FILE" ]; do
        sleep 1
    done
}

while [ ! -f "$STOP_FILE" ]
do
    allocate_mem &
    PID=$!
    echo "Started worker PID=$PID (alloc ${MEM_BLOCK}MB)"
    sleep 0.5
done

echo "====== Stopping... ======"
kill $(jobs -p) 2>/dev/null
wait 2>/dev/null
rm -f "$STOP_FILE"
echo "====== OOM Test Stopped ======"