#!/usr/bin/bash
for N in {0..100}
do
  PASSWD=$(cat stuff.txt | shuf -n 6 | tr -d '\n')
  echo "test${N}: ${PASSWD}"
  ./brute ${PASSWD} >> t.txt
done
