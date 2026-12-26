| Orden interna del disco virtual (S/ds-set). Sin argumentos activa los modos AGA, como SetPatch. Con "nombre=ruta" hace un Assign.
	move.l %a0,%a2
	move.l %d0,%d3
	move.l 4.w,%a6
	subq.l #1,%d3
	bgt.s asig
	lea gfx(%pc),%a1
	moveq #39,%d0
	jsr -552(%a6)
	tst.l %d0
	beq.s fin
	move.l %d0,%a6
	moveq #-1,%d0
	jsr -888(%a6)		| SetChipRev(SETCHIPREV_BEST)
	bra.s cierra
asig:	move.l %a2,%a0
1:	move.b (%a0)+,%d0
	beq.s fin
	cmp.b #61,%d0
	bne.s 1b
	clr.b -1(%a0)
	move.l %a0,%a3
2:	move.b (%a0)+,%d0
	beq.s 3f
	cmp.b #10,%d0
	bne.s 2b
3:	clr.b -1(%a0)
	lea dos(%pc),%a1
	moveq #36,%d0
	jsr -552(%a6)
	tst.l %d0
	beq.s fin
	move.l %d0,%a6
	move.l %a3,%d1
	moveq #-2,%d2
	jsr -84(%a6)		| Lock
	move.l %d0,%d2
	beq.s cierra
	move.l %a2,%d1
	jsr -612(%a6)		| AssignLock
cierra:	move.l %a6,%a1
	move.l 4.w,%a6
	jsr -414(%a6)
fin:	moveq #0,%d0
	rts
gfx:	.asciz "graphics.library"
dos:	.asciz "dos.library"
	.even
