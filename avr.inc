r0 equ 0
r1 equ 1
r2 equ 2
r3 equ 3
r4 equ 4
r5 equ 5
r6 equ 6
r7 equ 7
r8 equ 8
r9 equ 9
r10 equ 10
r11 equ 11
r12 equ 12
r13 equ 13
r14 equ 14
r15 equ 15
r16 equ 16
r17 equ 17
r18 equ 18
r19 equ 19
r20 equ 20
r21 equ 21
r22 equ 22
r23 equ 23
r24 equ 24
r25 equ 25
r26 equ 26
r27 equ 27
r28 equ 28
r29 equ 29
r30 equ 30
r31 equ 31

XL  equ r26
XH  equ r27
YL  equ r28
ZL  equ r39
ZH  equ r31

RAMPX  equ 39h
RAMPY  equ 3ah
RAMPZ  equ 3bh
EIND   equ 3ch
SPL    equ 3dh
SPH    equ 3eh

macro avr_clc
  dw 9488h
end macro

macro avr_clh
   dw 94d8h
end macro

macro avr_cli
   dw 94f8h
end macro

macro avr_cln
   dw 94a8h
end macro

macro avr_cls
   dw 94c8h
end macro

macro avr_clt
   dw 94e8h
end macro

macro avr_clv
   dw 94b8h
end macro

macro avr_clz
   dw 9498h
end macro

macro avr_sec
   dw 9408h
end macro

macro avr_seh
   dw 9458h
end macro

macro avr_sei
   dw 9478h
end macro

macro avr_sen
   dw 9428h
end macro

macro avr_ses
   dw 9448h
end macro

macro avr_set
   dw 9468h
end macro

macro avr_sev
   dw 9438h
end macro

macro avr_sez
   dw 9418h
end macro

;1001 0100 1SSS 1000   bclr    S
macro avr_bclr s
   dw ((9h shl 12) or (4h shl 8) or (((s and 7) shl 4) or 128) or 8)
end macro

;1001 0100 0SSS 1000   bset    S
macro avr_bset s
   dw ((9h shl 12) or (4h shl 8) or ((s and 7) shl 4) or 8)
end macro

macro avr_icall
   dw 9509h
end macro

macro avr_ijmp
   dw 9409h
end macro

macro avr_lpm rd:100,Z
   if rd=100
      dw 95c8h
   else
      if rd>=32 | rd<0
         display "invalid registeer"
      else
         match =Z,Z
            dw ((9h shl 12) or (rd shl 4) or 4)
	 else match =Z+,Z 
            dw ((9h shl 12) or (rd shl 4) or 5)
	 end match
      end if
   end if
end macro

macro avr_elpm rd:100,Z
   if rd=100
      dw 95d8h
   else
      if rd>=32 | rd<0
         display "invalid register"
      else
         match =Z,Z
	    dw ((9h shl 12) or (rd shl 4) or 6)
	 else match =Z+,Z
	    dw ((9h shl 12) or (rd shl 4) or 7)
	 end match
      end if
   end if
end macro

macro avr_nop
   dw 0
end macro

macro avr_ret
   dw 9508h
end macro

macro avr_reti
   dw 9518h
end macro

macro avr_sleep
  dw 9588h
end macro

macro avr_break
   dw 9598h
end macro

macro avr_wdr
   dw 95a8h
end macro

macro avr_spm Z
   match =Z,Z
      dw 95e8h
   else match =Z+,Z
      dw 95f8h
   else
      display "invalid operand"
   end match
end macro

;000111rdddddrrrr adc r,r
macro avr_adc d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ((1ch shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh))
   else
     display "invalid register"
   end if
end macro

;000011rdddddrrrr add r,r
macro avr_add d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ((0ch shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh))
   else
      display "invalid register"
   end if
end macro

;0010 00rd dddd rrrr and r,r
macro avr_and d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (2 shl 12) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh))
   else
      display "invalid register"
   end if
end macro

;0001 01rd dddd rrrr cp r,r
macro avr_cp d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (1h shl 12) or ((4h shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0000 01rd dddd rrrr   cpc     r,r
macro avr_cpc d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (4 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else 
      display "invalid register"
   end if
end macro

;0001 00rd dddd rrrr   cpse    r,r
macro avr_cpse d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (1h shl 12) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0010 01rd dddd rrrr   eor     r,r
macro avr_eor d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (2h shl 12) or (4 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0010 11rd dddd rrrr   mov     r,r
macro avr_mov d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (2h shl 12) or (12 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;1001 11rd dddd rrrr   mul     r,r
macro avr_mul d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (9h shl 12) or (12 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0010 10rd dddd rrrr   or      r,r
macro avr_or d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (2h shl 12) or (8 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0000 10rd dddd rrrr   sbc     r,r
macro avr_sbc d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (8 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0001 10rd dddd rrrr   sub     r,r
macro avr_sub d,r
   if d>=0 & d<=31 & r>=0 & r<=31
      dw ( (1h shl 12) or (8 shl 8) or ((r and 10h) shl 5) or ((d and 1fh) shl 4) or (r and 0fh) )
   else
      display "invalid register"
   end if
end macro

;0010 01dd dddd dddd   clr     r
macro avr_clr d
   avr_eor d,d
end macro

;0000 11dd dddd dddd   lsl     r
macro avr_lsl d
   avr_add d,d
end macro

macro avr_rol d
   avr_adc d,d
end macro

macro avr_tst d
   avr_and d,d
end macro

;0111 KKKK dddd KKKK   andi    d,M
macro avr_andi d,k
   if d>=16 & d<=31 & k>=0 & k<=255
      dw ( (7 shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh) )
   else
      display "invalid register"
   end if
end macro

;(Equivalent to ANDI Rd,(0xFF - K)
macro avr_cbr d,k
   avr_andi d,(0ffh-k)
end macro

;1110 KKKK dddd KKKK   ldi     d,M
macro avr_ldi d,k
   if d>=16 & d<=31 & k>=0 & k<=255
     dw ( (0eh shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh))
   else
      display "invalid register"
   end if
end macro

;Equivalent to instruction LDI Rd,0xFF
macro avr_ser d
   avr_ldi d,ffh
end macro

;0110 KKKK dddd KKKK   ori     d,M
macro avr_ori d,k
   if d>=16 & d<=31 & k>=0 & k<=255
     dw ( (6h shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh))
   else
      display "invalid register"
   end if
end macro

;0110KKKKddddKKKK   sbr     d,M
;(Equivalent to ORI Rd,K
macro avr_sbr d,k
   avr_ori d,k
end macro

;0011 KKKK dddd KKKK   cpi     d,M
macro avr_cpi d,k
   if d>=16 & d<=31 & k>=0 & k<=255
     dw ( (3h shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh))
   else
      display "invalid register"
   end if
end macro

;0100KKKKddddKKKK   sbci    d,M
macro avr_sbci d,k
   if d>=16 & d<=31 & k>=0 & k<=255
     dw ( (4h shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh))
   else
      display "invalid register"
   end if
end macro

;0101 KKKK dddd KKKK   subi    d,M
macro avr_subi d,k
   if d>=16 & d<=31 & k>=0 & k<=255
     dw ( (5h shl 12) or ((k and 0f0h) shl 4) or ((d-16) shl 4) or (k and 0fh))
   else
      display "invalid register"
   end if
end macro

;1111 110r rrrr 0sss   sbrc    r,s
macro avr_sbrc r,s
   if r>=0 & r<=31 & s>=0 & s<=7
      dw ( (fh shl 12) or (0ch shl 8) or ((r and 1fh) shl 4) or (s and 7))
   else
      display "invalid register"
   end if
end macro

;1111 111r rrrr 0sss   sbrs    r,s
macro avr_sbrs r,s
  if r>=0 & r<=31 & s>=0 & s<=7
     dw ( (fh shl 12) or (eh shl 8) or ((r and 1fh) shl 4) or (s and 7))
  else
     display "invalid register"
  end if
end macro

;1111 100d dddd 0sss   bld     r,s
macro avr_bld r,s
  if r>=0 & r<=31 & s>=0 & s<=7
     dw ( (fh shl 12) or (8h shl 8) or ((r and 1fh) shl 4) or (s and 7))
  else
     display "invalid register"
  end if
end macro

;1111 101d dddd 0sss   bst     r,s
macro avr_bst r,s
if r>=0 & r<=31 & s>=0 & s<=7
  dw ( (fh shl 12) or (0ah shl 8) or ((r and 1fh) shl 4) or (s and 7))
  else
    display "invalid register"
  end if
end macro

; 1011 0AA ddddd AAAA   IN Rd,A
macro avr_in d,A
  if d>=0 & d<=31 & A>=0 & A<=63
    dw ((0bh shl 12) or ((A and 30h) shl 5) or ((d and 1fh) shl 4) or (A and 0fh))
  else
    display "invalid register or I/O address"
  end if
end macro

; 1011 1AA rrrrr AAAA   OUT A,Rr
macro avr_out A,d
  if d>=0 & d<=31 & A>=0 & A<=63
    dw ((0bh shl 12) or (8 shl 8) or ((A and 30h) shl 5) or ((d and 1fh) shl 4) or (A and 0fh))
  else
    display "invalid register or I/O address"
  end if
end macro

;1001 0110 KKdd KKKK   adiw    w,K
macro avr_adiw d,k
  if (d=24 | d=26 | d=28 | d=30) & k>=0 & k<=63
     dw ((9h shl 12) or (6 shl 8) or ((k and 30h) shl 2) or (((d-24) shr 1) shl 4) or (k and 0fh))
  else
     display "invalid register pair or immediate"
  end if
end macro

;1001 1000 pppp psss   cbi     p,s
macro avr_cbi p,s
  if p>=0 & p<=31 & s>=0 & s<=7
    dw (98h shl 8) or ((p and 1fh) shl 3) or s
  else
    display "invalid I/O address or bit"
  end if
end macro

;1001 1010 pppp psss   sbi     p,s
macro avr_sbi p,s
  if p>=0 & p<=31 & s>=0 & s<=7
    dw (9ah shl 8) or ((p and 1fh) shl 3) or s
  else
    display "invalid I/O address or bit"
  end if
end macro

;1001 1001 pppp psss   sbic    p,s
macro avr_sbic p,s
  if p>=0 & p<=31 & s>=0 & s<=7
    dw (99h shl 8) or ((p and 1fh) shl 3) or s
  else
    display "invalid I/O address or bit"
  end if
end macro

;1001 1011 pppp psss   sbis    p,s
macro avr_sbis p,s
  if p>=0 & p<=31 & s>=0 & s<=7
    dw (9bh shl 8) or ((p and 1fh) shl 3) or s
  else
    display "invalid I/O address or bit"
  end if
end macro

;111101 lllllll 000
macro avr_branch up6,l,low3
  if l>=-63 & l<=63
     dw ((up6 and 3fh) shl 10) or ((l and 7fh) shl 2) or (low3 and 7)
  else
     display "wrong offset"
  end if
end macro

;11_1101 lllllll 000   brcc    l
macro avr_brcc l
   avr_branch 3dh,l,0
end macro

;11_1100 lllllll 000   brcs    l
macro avr_brcs l
   avr_branch 3ch,l,0
end macro

;11_1100 lllllll 001   breq    l
macro avr_breq l
   avr_branch 3ch,l,1
end macro

;11_1101 lllllll 100   brge    l
macro avr_brge l
   avr_branch 3dh,l,4
end macro

;11_1101 lllllll 101   brhc    l
macro avr_brhc l
   avr_branch 3dh,l,5
end macro

;11_1100 lllllll 101   brhs    l
macro avr_brhs l
   avr_branch 3ch,l,5
end macro

;11_1101 lllllll 111   brid    l
macro avr_brid l
   avr_branch 3dh,l,7
end macro

;11_1100 lllllll 111   brie    l
macro avr_brie l
   avr_branch 3ch,l,7
end macro

;11_1100 lllllll 000   brlo    l
macro avr_brlo l
   avr_branch 3ch,l,0
end macro

;11_1100 lllllll 100   brlt    l
macro avr_brlt l
   avr_branch 3ch,l,4
end macro

;11_1100 lllllll 010   brmi    l
macro avr_brmi l
   avr_branch 3ch,l,2
end macro

;11_1101 lllllll 001   brne    l
macro avr_brne l
   avr_branch 3dh,l,1
end macro

;11_1101 lllllll 010   brpl    l
macro avr_brpl l
   avr_branch 3dh,l,2
end macro

;11_1101 lllllll 000   brsh    l
macro avr_brsh l
   avr_branch 3dh,l,0
end macro

;11_1101 lllllll 110   brtc    l
macro avr_brtc l
   avr_branch 3dh,l,6
end macro

;11_1100 lllllll 110   brts    l
macro avr_brts l
   avr_branch 3ch,l,6
end macro

;11_1101 lllllll 011   brvc    l
macro avr_brvc l
   avr_branch 3dh,l,3
end macro

;11_1100 lllllll 011   brvs    l
macro avr_brvs l
   avr_branch 3ch,l,3
end macro

;11_1101 lllllll sss   brbc    s,l
macro avr_brbc s,l
   avr_branch 3dh,l,s
end macro

;11_1100 lllllll sss   brbs    s,l
macro avr_brbs s,l
   avr_branch 3ch,l,s
end macro

;1001010 hhhhh 110h
macro avr_jump_or_call addr,lo3
  if addr>=0 & addr<=3fffffh
    dw ((4ah shl 9) or ((addr and 3e0000h) shr 13) or ((lo3 and 7) shl 1) or ((addr and 10000h) shr 16))
    dw (addr and 0ffffh)
  else
    display "call/jump target out of range"
  end if
end macro

;100_1010 hhhhh 111 h   call    h
macro avr_call addr
    avr_jump_or_call addr,7
end macro


;100_1010 hhhhh 110 h   jmp     h
macro avr_jmp addr
    avr_jump_or_call addr,6
end macro

macro avr_5r hi7,h,lo4
   dw ( ((hi7 and 7fh)shl 9 ) or ((h and 1fh) shl 4) or (lo4 and 0fh) )
end macro

;100_1010 rrrrr 0101   asr     r
macro avr_asr r
   avr_5r 4ah,r,5
end macro

;100_1010 rrrrr 0000   com     r
macro avr_com r
   avr_5r 4ah,r,0
end macro

;100_1010 rrrrr 1010   dec     r
macro avr_dec r
   avr_5r 4ah,r,0ah
end macro

;100_1010 rrrrr 0011   inc     r
macro avr_inc r
   avr_5r 4ah,r,3
end macro

;100_1010 rrrrr 0110   lsr     r
macro avr_lsr r
   avr_5r 4ah,r,6
end macro

;100_1010 rrrrr 0001   neg     r
macro avr_neg r
   avr_5r 4ah,r,1
end macro

;100_1000 rrrrr 1111   pop     r
macro avr_pop r
   avr_5r 48h,r,0fh
end macro

;100_1001 rrrrr 1111   push    r
macro avr_push r
   avr_5r 49h,r,0fh
end macro

;100_1010 rrrrr 0111   ror     r
macro avr_ror r
   avr_5r 4ah,r,7
end macro

;100_1010 rrrrr 0010   swap    r
macro avr_swap r
   avr_5r 4ah,r,2
end macro

;100_1001 rrrrr 0100   xch     z,r
macro avr_xch Z,r
   match =Z,Z
      avr_5r 49h,r,4
   else
     display "wrong Z"
   end match
end macro

;100_1001 rrrrr 0101   las     z,r
macro avr_las Z,r
  match =Z,Z
    avr_5r 49h,r,5
  else
    display "wrong Z"
  end match
end macro

;100_1001 rrrrr 0110   lac     z,r
macro avr_lac Z,r
  match =Z,Z
    avr_5r 49h,r,6
  else
    display "wrong Z"
  end match
end macro

;100_1001 rrrrr 0111   lat     z,r
macro avr_lat Z,r
  match =Z,Z
    avr_5r 49h,r,7
  else
    display "wrong Z"
    end match
end macro

;0000 0001 dddd rrrr   movw    d,r
macro avr_movw d,r
  if (d>=0 & d<=30 & (d and 1)=0) & (r>=0 & r<=30 & (r and 1)=0)
    dw ( (1h shl 8) or (((d shr 1) and 0fh) shl 4) or ((r shr 1) and 0fh) )
  else
    display "invalid register pair"
  end if
end macro

;0000 0010 dddd rrrr   muls    d,r
macro avr_muls d,r
  if d>=16 & d<=31 & r>=16 & r<=31
    dw ( (2h shl 8) or ((d-16) shl 4) or (r-16) )
  else
    display "invalid high register"
  end if
end macro

;0000 0011 0ddd 0rrr   mulsu   a,a
macro avr_mulsu d,r
  if d>=16 & d<=23 & r>=16 & r<=23
    dw ( (3h shl 8) or ((d-16) shl 4) or (r-16) )
  else
    display "invalid high register"
  end if
end macro

;0000 0011 0ddd 1rrr   fmul    a,a
macro avr_fmul d,r
  if d>=16 & d<=23 & r>=16 & r<=23
    dw ( (3h shl 8) or ((d-16) shl 4) or 8 or (r-16) )
  else
    display "invalid high register"
  end if
end macro

;0000 0011 1ddd 0rrr   fmuls   a,a
macro avr_fmuls d,r
  if d>=16 & d<=23 & r>=16 & r<=23
    dw ( (3h shl 8) or 80h or ((d-16) shl 4) or (r-16) )
  else
    display "invalid high register"
  end if
end macro

;0000 0011 1ddd 1rrr   fmulsu  a,a
macro avr_fmulsu d,r
  if d>=16 & d<=23 & r>=16 & r<=23
    dw ( (3h shl 8) or 80h or ((d-16) shl 4) or 8 or (r-16) )
  else
    display "invalid high register"
  end if
end macro

;1010 0kkk dddd kkkk   LDS Rd,j
macro avr_lds d,j
  if d>=16 & d<=31 & j>=0 & j<=127
    dw ((0ah shl 12) or ((j and 70h) shl 4) or ((d-16) shl 4) or (j and 0fh))
  else
    display "invalid register or address"
  end if
end macro

;1010 1kkk dddd kkkk   STS j,Rd
macro avr_sts j,d
    if d>=16 & d<=31 & j>=0 & j<=127
      dw ((0ah shl 12) or 800h or ((j and 70h) shl 4) or ((d-16) shl 4) or (j and 0fh))
    else
      display "invalid register or address"
    end if
end macro

macro avr_eicall
  dw 9519h
end macro

macro avr_eijmp
  dw 9419h
end macro

;1001 0100 EEEE 1011   des E
macro avr_des E
  if E>=0 & E<=15
    dw ( 940bh or ((E and 0fh) shl 4) )
  else
    display "invalid DES round selector"
  end if
end macro
