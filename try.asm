include "avr.inc"

avr_clc
avr_clh
avr_cli
avr_bclr 0
avr_bset 0
avr_lpm r1,Z
avr_elpm r18,Z+
avr_elpm r19,Z
avr_spm Z
avr_spm Z+
avr_eor r1,r1
avr_ldi r17,20
avr_add r1,r2
avr_out 10h,r17
avr_bclr 7
avr_movw r10,r2
avr_lat Z,r2
avr_lat Z,r1
avr_asr r2
avr_call 10h
avr_com r1
avr_mulsu r16,r17
avr_fmul  r16,r23
avr_eijmp
avr_swap r2
avr_brid 10
avr_brge 20
avr_push r2
avr_andi r16,10
avr_cbr r16,10
avr_rol r16
avr_lsl r2
avr_clr r17
avr_sub r2,r16
avr_sbc r2,r16
avr_or  r2,r16
avr_bclr 2
avr_bset 2
avr_mulsu r16,r23
avr_fmuls r16,r23
avr_sts 23,r17
