;-----------------------------------------------------------------------		
;
; MAX2OLD switch OLD to NEW
; (c) 2026 GienekP
;
;-----------------------------------------------------------------------
RESETCD = $E477

		OPT h-f+
		ORG $BFE6
			
INIT	ldx #(CONTIN-STANDR-1)
@		lda STANDR,X
		sta $0100,x
		dex
		bpl @-
		jmp $0100
STANDR  sta $D500
		jmp RESETCD
CONTIN	dta <INIT, >INIT, $00, $04, <INIT, >INIT
;-----------------------------------------------------------------------		
