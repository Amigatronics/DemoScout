	.text
	.globl _start
_start:
	movem.l %d2-%d7/%a2-%a6,-(%sp)
	jsr cstart
	movem.l (%sp)+,%d2-%d7/%a2-%a6
	rts
| int catchexit(void(*f)(void)): 0, o el valor de jumpout
	.globl catchexit
catchexit:
	move.l 4(%sp),%a0
	movem.l %d2-%d7/%a2-%a6,-(%sp)
	move.l %sp,savesp
	jsr (%a0)
	moveq #0,%d0
	bra.s 1f
	.globl jumpout
jumpout:
	move.l 4(%sp),%d0
	move.l savesp,%sp
1:	movem.l (%sp)+,%d2-%d7/%a2-%a6
	rts
| void ustime(long*t): GetSysTime
	.globl ustime
ustime:
	move.l %a6,-(%sp)
	move.l 8(%sp),%a0
	move.l TimerBase,%a6
	jsr -66(%a6)
	move.l (%sp)+,%a6
	rts
	.bss
	.even
savesp:	.long 0
