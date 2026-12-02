; Hello World - Draws a simple pattern on screen
; Framebuffer starts at 0x0000 (64x64 = 4096 bytes)

START:
    MOVI R14, 0xFF      ; Stack pointer high
    MOVI R15, 0xFE      ; Stack pointer low

    ; Clear first 256 pixels to black (color 0)
    MOVI R0, 0x00       ; Black color
    MOVI R1, 0x00       ; Address low byte
    MOVI R2, 0x00       ; Address high byte

CLEAR_LOOP:
    STORE_IND R0, R2, R1
    INC R1
    JNZ CLEAR_LOOP      ; Loop 256 times (wraps at 256)

    ; Draw diagonal line in white (color 1) - row 0, cols 0-63
    MOVI R0, 0x01       ; White
    MOVI R1, 0x00       ; Address low (row 0 = addr 0-63)
    MOVI R2, 0x00       ; Address high

DIAG_LOOP:
    STORE_IND R0, R2, R1
    INC R1
    MOVI R3, 64
    SUB R4, R1, R3
    JZ DRAW_BOX
    JMP DIAG_LOOP

DRAW_BOX:
    ; Draw box at row 10, cols 20-43 in orange (color 2)
    ; Row 10, col 20 = 10*64 + 20 = 660 = 0x0294
    MOVI R0, 0x02       ; Orange
    MOVI R1, 0x94       ; Address low
    MOVI R2, 0x02       ; Address high

BOX_ROW_LOOP:
    MOVI R3, 24         ; Width
BOX_COL_LOOP:
    STORE_IND R0, R2, R1
    INC R1
    DEC R3
    JNZ BOX_COL_LOOP

    ; Next row: add 40 (64-24) to address
    MOVI R3, 40
    ADD R1, R1, R3
    JNC BOX_NEXT_ROW
    INC R2
BOX_NEXT_ROW:
    ; Check if done 24 rows (row 10 to 33)
    ; Row 34 = 34*64 = 2176 = 0x0880
    MOVI R3, 0x08
    SUB R4, R2, R3
    JN BOX_ROW_LOOP

    ; Vertical line at col 30, rows 40-50 in blue (color 12)
    ; Row 40, col 30 = 40*64 + 30 = 2590 = 0x0A1E
    MOVI R0, 0x0C       ; Blue
    MOVI R1, 0x1E       ; Address low
    MOVI R2, 0x0A       ; Address high

VLINE_LOOP:
    STORE_IND R0, R2, R1
    MOVI R3, 64
    ADD R1, R1, R3
    JNC VLINE_LOOP
    INC R2
    ; Row 51 = 51*64 = 3264 = 0x0CC0
    MOVI R3, 0x0C
    SUB R4, R2, R3
    JN VLINE_LOOP

HALT_LOOP:
    HALT