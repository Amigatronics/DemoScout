| DemoScout: rom de la placa de disco duro virtual. Se ejecuta en la propia placa (desplazamiento 0x2000). Todo relativo al PC.
| Los datos (dispositivo, nodo de arranque y paquete para MakeDosNode) los rellena hdboot.c, que sabe donde ha quedado la placa.
	.text
rom:	bra.w init		| 0x2000, a3 = ConfigDev
	bra.w boot		| 0x2004
	bra.w open		| 0x2008
	bra.w close		| 0x200c
	bra.w nada		| 0x2010
	bra.w beginio		| 0x2014
init:	movem.l %d0-%d7/%a0-%a6,-(%sp)
	move.l 4.w,%a6
	lea rom+0x424(%pc),%a1	| dispositivo
	jsr -432(%a6)		| AddDevice
	lea rom+0x480(%pc),%a2	| BootNode
	move.l %a3,10(%a2)
	move.l %a5,%a6		| a5 = ExpansionBase (en 1.3 aun no se puede abrir por su nombre)
	lea rom+0x500(%pc),%a0
	jsr -144(%a6)		| MakeDosNode
	tst.l %d0
	beq.s 1f
	move.l %d0,16(%a2)
	lea 74(%a6),%a0		| eb_MountList
	move.l %a2,%a1
	move.l 4.w,%a6
	jsr -270(%a6)		| Enqueue
1:	movem.l (%sp)+,%d0-%d7/%a0-%a6
	moveq #1,%d0
	rts
boot:	lea dosn(%pc),%a1
	jsr -96(%a6)		| FindResident
	tst.l %d0
	beq.s 2f
	move.l %d0,%a0
	move.l 22(%a0),%a0
	jsr (%a0)
2:	rts
open:	addq.w #1,32(%a6)
	move.l %a6,24(%a1)	| io_Unit: cualquier cosa que no sea cero
	clr.b 31(%a1)
	move.b #7,8(%a1)
	moveq #0,%d0
	rts
close:	subq.w #1,32(%a6)
nada:	moveq #0,%d0
	rts
beginio: move.b #5,8(%a1)
	move.l %a0,-(%sp)
	lea rom+0x7000(%pc),%a0	| escribir aqui la direccion hace la operacion entera
	move.l %a1,(%a0)
	move.l (%sp)+,%a0
	btst #0,30(%a1)
	bne.s 3f
	move.l %a6,-(%sp)
	move.l 4.w,%a6
	jsr -378(%a6)		| ReplyMsg
	move.l (%sp)+,%a6
3:	rts
dosn:	.asciz "dos.library"
	.even
