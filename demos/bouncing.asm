; Bouncing Ball Demo
; Animates a ball bouncing around the screen

START:
    MOVI R14, 0xFF      ; Stack pointer high
    MOVI R15, 0xFE      ; Stack pointer low

    ; Ball state
    MOVI R0, 32         ; Ball X (0-63)
    MOVI R1, 32         ; Ball Y (0-63)
    MOVI R2, 1          ; Velocity X
    MOVI R3, 1          ; Velocity Y
    MOVI R4, 0x03       ; Ball color (blue)
    MOVI R5, 0x00       ; Black color for clearing

MAIN_LOOP:
    ; Compute current address: Y * 64 + X
    MOV R6, R1
    LSHIFT R6, R6, 6    ; Y * 64
    ADD R6, R6, R0      ; + X = address low byte
    MOVI R7, 0x00       ; Address high byte (framebuffer < 4096)

    ; Draw ball
    STORE_IND R4, R7, R6

    ; Update position
    ADD R0, R0, R2      ; X += velX
    ADD R1, R1, R3      ; Y += velY

    ; Check X bounds
    MOVI R8, 0
    SUB R9, R0, R8
    JN REVERSE_X        ; If X < 0 (underflow)
    MOVI R8, 63
    SUB R9, R0, R8
    JZ REVERSE_X        ; If X == 63
    JMP CHECK_Y

REVERSE_X:
    ; Reverse X velocity: velX = -velX
    NOT R2, R2
    INC R2              ; Two's complement
    ; Correct position
    ADD R0, R0, R2
    ADD R0, R0, R2

CHECK_Y:
    MOVI R8, 0
    SUB R9, R1, R8
    JN REVERSE_Y
    MOVI R8, 63
    SUB R9, R1, R8
    JZ REVERSE_Y
    JMP DELAY

REVERSE_Y:
    NOT R3, R3
    INC R3
    ADD R1, R1, R3
    ADD R1, R1, R3

DELAY:
    ; Simple delay
    MOVI R8, 100
DELAY_LOOP:
    DEC R8
    JNZ DELAY_LOOP

    ; Clear previous position by drawing black
    ; (In a real implementation, we'd track previous position)
    ; For now, just continue - trail effect

    JMP MAIN_LOOP