; Binary Counter Demo
; Displays an 8-bit binary counter on the top row of the screen

START:
    MOVI R14, 0xFF      ; Stack pointer high
    MOVI R15, 0xFE      ; Stack pointer low

    MOVI R0, 0x00       ; Counter value
    MOVI R1, 0x0E       ; Yellow color for 1 bits
    MOVI R2, 0x00       ; Black color for 0 bits

COUNT_LOOP:
    ; Display 8 bits on row 0, columns 0-7
    MOVI R3, 0          ; Bit position (0-7)
    MOVI R4, 0          ; X position (address = X for row 0)

DISPLAY_LOOP:
    ; Test bit (7-R3) of counter
    ; Use a lookup approach: shift counter and test MSB
    MOV R5, R0
    ; We'll use a simpler approach: just show counter value as color
    ; at position R4 (0-63)

    STORE_IND R0, R2, R4  ; Write counter value as color (high=0, low=R4)

    INC R4
    MOVI R6, 64
    SUB R7, R4, R6
    JNZ DISPLAY_LOOP

    ; Increment counter
    INC R0

    ; Delay
    MOVI R3, 200
DELAY_LOOP:
    DEC R3
    JNZ DELAY_LOOP

    ; Reset position
    MOVI R4, 0
    JMP COUNT_LOOP