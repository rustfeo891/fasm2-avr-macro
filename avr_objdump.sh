#1/bin/bash

fasm2 try.asm
avr-objdump -D -b binary -m avr5 try.bin

