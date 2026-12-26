	.text
	.globl _start
_start:
	movem.l %d2-%d7/%a2-%a6,-(%sp)
	jsr cstart
	movem.l (%sp)+,%d2-%d7/%a2-%a6
	rts
| LONG callonstack(struct StackSwapStruct *s, LONG (*f)(void))
	.globl callonstack
callonstack:
	movem.l %d2/%a2-%a3/%a6,-(%sp)
	move.l 20(%sp),%a3
	move.l 24(%sp),%a2
	move.l 4.w,%a6
	move.l %a3,%a0
	jsr -732(%a6)
	jsr (%a2)
	move.l %d0,%d2
	move.l 4.w,%a6
	move.l %a3,%a0
	jsr -732(%a6)
	move.l %d2,%d0
	movem.l (%sp)+,%d2/%a2-%a3/%a6
	rts
	.globl putch
putch:
	move.b %d0,(%a3)+
	rts
| cwpa(src,sx,sy,mod,rp,dx,dy,w,h,fmt)
	.globl cwpa
cwpa:
	movem.l %d2-%d7/%a2/%a6,-(%sp)
	move.l 36(%sp),%a0
	move.l 40(%sp),%d0
	move.l 44(%sp),%d1
	move.l 48(%sp),%d2
	move.l 52(%sp),%a1
	move.l 56(%sp),%d3
	move.l 60(%sp),%d4
	move.l 64(%sp),%d5
	move.l 68(%sp),%d6
	move.l 72(%sp),%d7
	move.l CyberGfxBase,%a6
	jsr -126(%a6)
	movem.l (%sp)+,%d2-%d7/%a2/%a6
	rts
| ---- modulo residente de un solo uso: en el siguiente arranque pone DF0: el primero de la lista y se quita ----
	.text
	.even
	.globl bootmod
	.globl bootend
	.globl bootres
bootmod:
bm_oldtag: .long 0
bm_oldmem: .long 0
bootres:
	.word 0x4afc
	.long 0			| rt_MatchTag, se rellena al copiar
	.long 0			| rt_EndSkip
	.byte 1			| RTF_COLDSTART
	.byte 1
	.byte 0
	.byte -55		| despues del menu de arranque y antes de strap
	.long 0			| rt_Name
	.long 0			| rt_IdString
	.long 0			| rt_Init
	.globl bootname
bootname: .asciz "DemoScout boot"
	.globl bootexp
bootexp: .asciz "expansion.library"
	.even
	.globl bootinit
bootinit:
	movem.l %d2-%d3/%a2-%a4/%a6,-(%sp)
	move.l bm_oldtag(%pc),550(%a6)
	move.l bm_oldmem(%pc),546(%a6)
	jsr -612(%a6)		| SumKickData
	move.l %d0,554(%a6)
	lea bootexp(%pc),%a1
	moveq #0,%d0
	jsr -552(%a6)		| OpenLibrary
	tst.l %d0
	beq.s 9f
	move.l %d0,%a3
	jsr -132(%a6)		| Forbid
	lea 74(%a3),%a4		| eb_MountList
	move.l (%a4),%a2
1:	tst.l (%a2)
	beq.s 8f
	move.l 16(%a2),%d0	| bn_DeviceNode
	beq.s 2f
	move.l %d0,%a0
	move.l 40(%a0),%d0	| dn_Name (BSTR)
	beq.s 2f
	lsl.l #2,%d0
	move.l %d0,%a0
	cmp.l #0x03444630,(%a0)	| 3,"DF0"
	bne.s 2f
	move.l %a2,%a1
	jsr -252(%a6)		| Remove
	move.b #127,9(%a2)
	move.l %a4,%a0
	move.l %a2,%a1
	jsr -240(%a6)		| AddHead
	bra.s 8f
2:	move.l (%a2),%a2
	bra.s 1b
8:	jsr -138(%a6)		| Permit
	move.l %a3,%a1
	jsr -414(%a6)		| CloseLibrary
9:	movem.l (%sp)+,%d2-%d3/%a2-%a4/%a6
	moveq #0,%d0
	rts
	.even
bootend:
