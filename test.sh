#!/bin/bash
gcc -o programa programa.c
./programa < input.txt > output.txt
diff <(tr -d '\r' < output.txt) <(tr -d '\r' < expected.txt)
if [ $? -eq 0 ]; then
    echo "CORRECTO ✅"
else
    echo "INCORRECTO ❌"
fi