; Multi-core Demo
; Core 1 draws top half, Core 2 draws bottom half
; Core 3 draws left half, Core 4 draws right half

START:
    ; Core 1 (efficiency) starts here
    ; Set up other cores
    SET_C2 CORE2_START  ; Core 2 starts at CORE2_START
    SET_C3 CORE3_START  ; Core 3 starts at CORE3_START
    SET_C4 CORE4_START  ; Core 4 starts at CORE4_START
    TOGGLE_C2           ; Enable Core 2
    TOGGLE_C3           ; Enable Core 3
    TOGGLE_C4           ; Enable Core 4

    ; Core 1: Draw top half (rows 0-31) in red (color 9)
    MOVI R0, 0x09       ; Red color
    MOVI R1, 0          ; Row counter (0-31)

CORE1_ROW_LOOP:
    MOVI R2, 0          ; Column counter (0-63)
    ; Row address = row * 64
    MOV R3, R1
    LSHIFT R3, R3, 6

CORE1_COL_LOOP:
    ADD R4, R3, R2      ; Address = row*64 + col
    MOVI R5, 0x00       ; High byte
    STORE_IND R0, R5, R4

    INC R2
    MOVI R6, 64
    SUB R7, R2, R6
    JNZ CORE1_COL_LOOP

    INC R1
    MOVI R6, 32
    SUB R7, R1, R6
    JNZ CORE1_ROW_LOOP

    HALT

; Core 2: Draw bottom half (rows 32-63) in green (color 18)
CORE2_START:
    MOVI R0, 0x12       ; Green color
    MOVI R1, 32         ; Row counter (32-63)

CORE2_ROW_LOOP:
    MOVI R2, 0          ; Column counter
    MOV R3, R1
    LSHIFT R3, R3, 6

CORE2_COL_LOOP:
    ADD R4, R3, R2
    MOVI R5, 0x00
    STORE_IND R0, R5, R4

    INC R2
    MOVI R6, 64
    SUB R7, R2, R6
    JNZ CORE2_COL_LOOP

    INC R1
    MOVI R6, 64
    SUB R7, R1, R6
    JNZ CORE2_ROW_LOOP

    HALT

; Core 3: Draw left half (cols 0-31) in blue (color 12)
CORE3_START:
    MOVI R0, 0x0C       ; Blue color
    MOVI R1, 0          ; Row counter (0-63)

CORE3_ROW_LOOP:
    MOVI R2, 0          ; Column counter (0-31)
    MOV R3, R1
    LSHIFT R3, R3, 6

CORE3_COL_LOOP:
    ADD R4, R3, R2
    MOVI R5, 0x00
    STORE_IND R0, R5, R4

    INC R2
    MOVI R6, 32
    SUB R7, R2, R6
    JNZ CORE3_COL_LOOP

    INC R1
    MOVI R6, 64
    SUB R7, R1, R6
    JNZ CORE3_ROW_LOOP

    HALT

; Core 4: Draw right half (cols 32-63) in yellow (color 17)
CORE4_START:
    MOVI R0, 0x11       ; Yellow color
    MOVI R1, 0          ; Row counter

CORE4_ROW_LOOP:
    MOVI R2, 32         ; Column counter (32-63)
    MOV R3, R1
    LSHIFT R3, R3, 6

CORE4_COL_LOOP:
    ADD R4, R3, R2
    MOVI R5, 0x00
    STORE_IND R0, R5, R4

    INC R2
    MOVI R6, 64
    SUB R7, R2, R6
    JNZ CORE4_COL_LOOP

    INC R1
    MOVI R6, 64
    SUB R7, R1, R6
    JNZ CORE4_ROW_LOOP

    HALT