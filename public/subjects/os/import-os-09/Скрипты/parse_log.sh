#!/bin/bash
log="$1"
if [ -z "$log" ]
then
    log="training.log"
fi

if [ ! -f "$log" ]
then
    echo "Log file not found"
    exit 1
fi

echo "All lines:"
wc -l "$log"

echo "First and last lines:"
head -n 2 "$log"
tail -n 2 "$log"

echo "Errors (grep):"
grep ' ERROR ' "$log"

echo "Errors by service (grep, cut, sort, uniq):"
grep ' ERROR ' "$log" | cut -d ' ' -f 4 | sort | uniq -c | sort -nr

echo "Log levels (cut, sort, uniq):"
cut -d ' ' -f 3 "$log" | sort | uniq -c

echo "Level replacement (sed):"
sed 's/ERROR/FAIL/g' "$log"

echo "Time and message (awk):"
awk '{print $2, $5}' "$log"

echo "Error total (awk):"
awk '$3 == "ERROR" {n++} END {print n+0}' "$log"
