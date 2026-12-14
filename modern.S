# Allegrex user code. No reference to PRX globals or kernel pointers.
# Absolute J/JAL words encode the reference PC, relocated once by modern.h.
.set noreorder
.set noat
.text
.macro layout_b fallback
    lw $t0,0x48($a0)
    beqz $t0,\fallback
    nop
    .irp pair,0x0053,0x0165,0x0274,0x0375,0x0470,0x0542,0x0600
        lbu $t1,(\pair >> 8)($t0)
        addiu $t2,$zero,(\pair & 255)
        bne $t1,$t2,\fallback
        nop
    .endr
.endm
.macro original pc
    .word (0x08000000 | (\pc >> 2))
    nop
.endm
.macro callgame pc
    .word (0x0c000000 | (\pc >> 2))
.endm

# a0=ControlSetup, a1=action. Keep the original argument on Layout A.
# On foot only, ask for the native L look-trigger action instead of Square.
.global aim_down
aim_down:
    layout_b 1f
    lw $a1,0xc8($s3)
1:  original 0x088c73b0

.global aim_release
aim_release:
    layout_b 1f
    lw $a1,0xc8($s3)
1:  original 0x088c7424

.global manual_look
manual_look:
    layout_b 1f
    jr $ra
    move $v0,$zero
1:  original 0x088c73b0

.global aim_press
aim_press:
    layout_b 2f
    addiu $sp,$sp,-32
    sw $ra,28($sp)
    # Query the original Square edge even while quick-select is active.
    callgame 0x088c73e4
    nop
    beqz $v0,1f
    lw $t0,0x12c($s3)
    bnez $t0,1f
    lw $a0,0x1c($s3)
    callgame 0x088c73b0
    lw $a1,0xcc($s3)
    bnez $v0,1f
    lw $a1,0x28($s3)
    beqz $a1,1f
    nop
    lw $a0,4($a1)
    beqz $a0,1f
    addiu $a2,$zero,-43
    # Native weapon controller command from the game's reload handler.
    callgame 0x08870fcc
    move $a3,$zero
1:  lw $ra,28($sp)
    lw $a0,0x1c($s3)
    lw $a1,0xc8($s3)
    addiu $sp,$sp,32
2:  original 0x088c73e4
