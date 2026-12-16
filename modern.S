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

# Reuse native action IDs in the driver's controller ($s2). SetupA keeps
# the argument and native query type, including pressure vs edge tests.
.macro driving name,field,query
.global \name
\name:
    layout_b 1f
    .global key_\name
key_\name:
    lw $a1,\field($s2)
1:  original \query
.endm
# Refresh on both sides of vehicle transitions, including a mission
# starting in the driver's seat. t5 points to the local 8: label.
.macro prompt_context fallback
    # Remember only the active layout and interaction, never a game pointer.
    move $t6,$ra
    bal 8f
    nop
8:  move $t5,$ra
    move $ra,$t6
    .word 0xada00000 + (vehicle_layout_b-8b)
    layout_b \fallback
    addiu $t1,$zero,1
    .word 0xada90000 + (vehicle_layout_b-8b)
.endm
.global throttle
throttle:
    prompt_context 2f
    .word 0xada00000 + (marker_active-8b)
.global key_throttle
key_throttle:
    lw $a1,0xa4($s2)            # Cross (do_exit_stunt)
    original 0x088c7464
2:  .word 0xada00000 + (marker_active-8b)
    original 0x088c7464
driving decel,0x94,0x088c7464     # Square (headshot)
driving slide,0x10c,0x088c73b0    # Circle (leave_vehicle)
driving reload,0xac,0x088c73e4    # D-pad left (change_down)

.global previous_weapon
previous_weapon:
    layout_b 1f
    jr $ra
    move $v0,$zero
1:  original 0x088c73e4

# Route a fresh exit or stunt press to exactly one path according to held L.
# Preserve the stock stunt held test as well as its press test.
.global stunt_press
stunt_press:
    addiu $t3,$zero,1
    b vehicle_edge
    nop
.global normal_exit
normal_exit:
    move $t3,$zero
vehicle_edge:
    layout_b 2f
    addiu $sp,$sp,-32
    sw $ra,28($sp)
    sw $t3,24($sp)
    callgame 0x088c73b0
    lw $a1,0xa0($s2)
    lw $t3,24($sp)
    lw $ra,28($sp)
    addiu $sp,$sp,32
    bne $v0,$t3,3f
    lw $a0,0x1c($s2)
    beqz $t3,6f
    nop
.global stunt_key
stunt_key:
    lw $a1,0xb0($s2)
    b 2f
    nop
6:
.global key_exit
key_exit:
    lw $a1,0xb0($s2)
2:  original 0x088c73e4
3:  jr $ra
    move $v0,$zero

driving stunt_down,0xb0,0x088c73b0
driving to_stunt_down,0x98,0x088c73b0

# Preserve native fire except while L reserves R for a stunt.
.global to_fire
to_fire:
    layout_b 1f
    addiu $sp,$sp,-32
    sw $ra,28($sp)
    callgame 0x088c73b0
    lw $a1,0xa0($s2)
    lw $ra,28($sp)
    addiu $sp,$sp,32
.global fire_guard
fire_guard:
    bnez $v0,2f
    lw $a0,0x1c($s2)
.global key_fire
key_fire:
    lw $a1,0x98($s2)
1:  original 0x088c73b0
2:  jr $ra
    move $v0,$zero

# On foot $s3 holds the input controller. The interaction scan clears
# +0x140 at USA 08a44adc and sets it after HasUseVehicleCondition
# and the proximity check at 08a44c5c. Keep non-vehicle interactions.
.global vehicle_entry
vehicle_entry:
    prompt_context 2f
    # Bridge two missed scans. Never write back to the game's eligibility flag.
    lw $t0,0x140($s3)
    beq $t0,$t1,3f
    addiu $t2,$zero,3
    .word 0x8daa0000 + (marker_active-8b)
    beqz $t2,1f
    addiu $t2,$t2,-1
3:  .word 0xadaa0000 + (marker_active-8b)
    beqz $t2,1f
    nop
    lw $a1,0xbc($s3)
1:  original 0x088c73e4
2:  .word 0xada00000 + (marker_active-8b)
    original 0x088c73e4

.global vehicle_loco
vehicle_loco:
    layout_b 1f
    move $t6,$ra
    bal 8f
    nop
8:  .word 0x8fe80000 + (marker_active-8b)
    beqz $t0,1f
    move $ra,$t6
    jr $ra
    move $v0,$zero
1:  original 0x088c73e4

# Inline jump at the forward-drive threshold, not a function call.
# The original delay slot loads f16. Keep the steering vector intact.
.global forward_gate
forward_gate:
    addiu $sp,$sp,-16
    sw $a0,0($sp)
    sw $t0,4($sp)
    sw $t1,8($sp)
    sw $t2,12($sp)
    lw $a0,0x1c($s2)
    lwc1 $f17,0x2c($s3)   # original combined magnitude
    layout_b 1f
    lwc1 $f17,0x18($s3)   # Cross pressure only
1:  lw $a0,0($sp)
    lw $t0,4($sp)
    lw $t1,8($sp)
    lw $t2,12($sp)
    addiu $sp,$sp,16
    original 0x08b74478

# At 08b74914 the native X component is already normalized against
# throttle/reverse. Replace only this component with right minus left.
# The original delay slot still loads v0 from the unmodified stack.
.global steering
steering:
    addiu $sp,$sp,-32
    sw $a0,0($sp)
    sw $t0,4($sp)
    sw $t1,8($sp)
    sw $t2,12($sp)
    lw $a0,0x1c($s2)
    layout_b 1f
    swc1 $f0,16($sp)
    swc1 $f2,20($sp)
    lwc1 $f0,0x14($s3)
    lwc1 $f2,0x10($s3)
    sub.s $f0,$f0,$f2
    swc1 $f0,0x30($s3)
    lwc1 $f0,16($sp)
    lwc1 $f2,20($sp)
    b 2f
    nop
1:  lw $a0,0($sp)
    sw $a0,0x30($s3)
2:  lw $a0,0($sp)
    lw $t0,4($sp)
    lw $t1,8($sp)
    lw $t2,12($sp)
    addiu $sp,$sp,32
    original 0x08b7491c

# Driver-only path after the vehicle reference check. The original delay
# slot reads the game's stack. f18 = timestep, f17 = 1, f16 = decay.
# Inputs come from user-callable functions on PPSSPP or syscall stubs on Vita.
.global drive_camera
drive_camera:
    addiu $sp,$sp,-48
    sw $ra,44($sp)
    swc1 $f17,40($sp)
    swc1 $f18,36($sp)
.global read_yaw
read_yaw:
    nop                         # patched JAL
    nop
    swc1 $f0,32($sp)
.global read_pitch
read_pitch:
    nop                         # patched JAL
    nop
pitch_return:
    move $t1,$ra                # position-independent timer data base
    lwc1 $f2,32($sp)
    lwc1 $f18,36($sp)
    lwc1 $f17,40($sp)
    lw $ra,44($sp)
    addiu $sp,$sp,48
    mtc1 $zero,$f16
    c.eq.s $f0,$f16
    nop
    bc1f 1f
    nop
    c.eq.s $f2,$f16
    nop
    bc1f 1f
    nop
.global center_mode
center_mode:
    b 4f                        # patched to nop for automatic centering
    nop
    .word 0xc5240000 + (remaining-pitch_return)  # lwc1 $f4, remaining relative to $t1
    c.le.s $f4,$f16
    nop
    bc1t 5f
    nop
    sub.s $f4,$f4,$f18
    .word 0xe5240000 + (remaining-pitch_return)  # swc1 $f4, remaining relative to $t1
    c.lt.s $f16,$f4
    nop
    bc1t 4f
    nop
5:  add.s $f16,$f18,$f18
    original 0x08b73c88
1:  .word 0xc5240000 + (center_seconds-pitch_return)  # lwc1 $f4, center_seconds relative to $t1
    .word 0xe5240000 + (remaining-pitch_return)  # swc1 $f4, remaining relative to $t1
    # Preserve the native vector, integrate just pitch and yaw. Clamp
    # pitch to -0.25..0.375 and yaw to +/-1.125 radians.
    lwc1 $f4,0x120($s2)
    lwc1 $f6,0x124($s2)
    mul.s $f0,$f0,$f18
    mul.s $f2,$f2,$f18
    add.s $f4,$f4,$f0
    add.s $f6,$f6,$f2
.macro clamp reg,low,high
    lui $t0,\low
    mtc1 $t0,$f8
    c.lt.s \reg,$f8
    nop
    bc1f 2f
    nop
    mov.s \reg,$f8
2:  lui $t0,\high
    mtc1 $t0,$f8
    c.lt.s $f8,\reg
    nop
    bc1f 3f
    nop
    mov.s \reg,$f8
3:
.endm
    clamp $f4,0xbe80,0x3ec0
    clamp $f6,0xbf90,0x3f90
    swc1 $f4,0x120($s2)
    swc1 $f6,0x124($s2)
4:  # Skip the small-vector reset so slow stick input can accumulate.
    addiu $s0,$s2,0x120
    move $fp,$zero
    original 0x08b73d28

# Private data in the writable user stub allocation. Never executed.
.global center_seconds
center_seconds:
    .word 0
remaining:
    .word 0

# HUD hooks consume only temporary arguments. All shared resources stay intact.
.global prompt_flags
prompt_flags:
    .word 0                     # bit 0 modern on foot, bit 1 modern driving
foot_layout_b:
    .word 0
vehicle_layout_b:
    .word 0
marker_active:
    .word 0
# Last texture selected for each of the two independently cached sprites.
marker_down:
    .word 0
marker_up:
    .word 0

.macro save_prompt
    addiu $sp,$sp,-32
    sw $t0,0($sp)
    sw $t1,4($sp)
    sw $t2,8($sp)
    sw $t3,12($sp)
    sw $t4,16($sp)
    sw $t5,20($sp)
    sw $t6,24($sp)
    sw $ra,28($sp)
.endm
.macro restore_prompt
    lw $t0,0($sp)
    lw $t1,4($sp)
    lw $t2,8($sp)
    lw $t3,12($sp)
    lw $t4,16($sp)
    lw $t5,20($sp)
    lw $t6,24($sp)
    lw $ra,28($sp)
    addiu $sp,$sp,32
.endm
# Check aligned node names, stopping at the first differing word.
.macro name_start node,fail
    lw $t0,0x48(\node)
    beqz $t0,\fail
    andi $t1,$t0,3
    bnez $t1,\fail
    nop
.endm
.macro name_word offset,value,fail
    lw $t1,\offset($t0)
    li $t2,\value
    bne $t1,$t2,\fail
    nop
.endm

# The game reuses the draw object at +0x90 until bit 3 requests a rebuild.
# The jump delay slot already loaded a2. Set its bit only for this draw,
# leaving resource pointers and the stored node flags under game control.
.global marker_cache
marker_cache:
    lw $a1,0x98($s1)
    save_prompt
    name_start $s1,cache_done
    name_word 0,0x736f7243,cache_done
    name_word 4,0x75425f73,cache_done
    name_word 8,0x6e6f7474,cache_done
    lbu $t4,13($t0)
    bal 8f
    nop
8:  .word 0x8feb0000 + ((marker_active-8b) & 0xffff)
    sltu $t3,$zero,$t3
    addiu $t5,$zero,85
    bne $t4,$t5,1f
    .word 0x8fec0000 + ((marker_down-8b) & 0xffff)
    .word 0x8fec0000 + ((marker_up-8b) & 0xffff)
1:  beq $t3,$t4,cache_done
    nop
    ori $a2,$a2,8
cache_done:
    restore_prompt
    original 0x088eb66c

# Only the mission Cross sprites share these names and sibling order.
# Read their matching Triangle texture for this draw, never replace the asset.
.global marker_draw
marker_draw:
    lw $a0,0x84($s1)
    save_prompt
    bal 8f
    nop
8:  .word 0x8feb0000 + ((marker_active-8b) & 0xffff)
    name_start $s1,marker_done
    name_word 0,0x736f7243,marker_done
    name_word 4,0x75425f73,marker_done
    name_word 8,0x6e6f7474,marker_done

    lbu $t4,13($t0)             # Up or Down
    addiu $t5,$zero,85
    sltu $t3,$zero,$t3
    bne $t4,$t5,1f
    nop
    .word 0xafeb0000 + ((marker_up-8b) & 0xffff)
    b 2f
    nop
1:  .word 0xafeb0000 + ((marker_down-8b) & 0xffff)
2:  beqz $t3,marker_done
    nop
    lw $t3,0x3c($s1)
    beqz $t3,marker_done
    nop
    lw $t3,0x40($t3)
    beqz $t3,marker_done
    addiu $t5,$zero,85
    bne $t4,$t5,marker_check
    nop
    lw $t3,0x44($t3)
    beqz $t3,marker_done
    nop
marker_check:
    lw $t5,0($t3)
    lw $t6,0($s1)
    bne $t5,$t6,marker_done
    nop
    name_start $t3,marker_done
    name_word 0,0x61697254,marker_done
    name_word 4,0x656c676e,marker_done
    name_word 8,0x7475425f,marker_done
    name_word 12,0x5f6e6f74,marker_done

    lbu $t5,16($t0)
    bne $t4,$t5,marker_done
    nop
    lw $t5,0x84($t3)
    movn $a0,$t5,$t5
marker_done:
    restore_prompt
    original 0x088ec02c

# TextBox temporary UTF-16 output, after %N substitution and before wrapping.
.global help_text
help_text:
    save_prompt
    lw $t3,0xbc($s1)
    beqz $t3,help_done
    nop
    name_start $t3,help_done
    name_word 0,0x74786554,help_done
    name_word 4,0x746f6c53,help_done
    name_word 8,0x6c65485f,help_done
    name_word 12,0x78655470,help_done

    lhu $t1,16($t0)
    addiu $t2,$zero,116
    bne $t1,$t2,help_done
    nop
    bal 8f
    nop
8:  .word 0x8feb0000 + ((prompt_flags-8b) & 0xffff)
    lw $t4,0xe0($s1)
    ext $t4,$t4,16,11
    andi $t6,$t3,4
    beqz $t6,help_modern
    nop
    .word 0x8fed0000 + ((foot_layout_b-8b) & 0xffff)
    beqz $t5,help_vehicle
    addiu $t5,$t4,-5
    sltiu $t5,$t5,2
    bnez $t5,help_custom_aim
    addiu $t5,$t4,-7
    sltiu $t5,$t5,2
    bnez $t5,help_shoot
    addiu $t5,$t4,-9
    sltiu $t5,$t5,2
    bnez $t5,help_jump
    addiu $t5,$t4,-40
    beqz $t5,help_weapon
    addiu $t5,$t4,-11
    beqz $t5,help_dodge
    addiu $t5,$t4,-56
    sltiu $t5,$t5,2
    bnez $t5,help_dodge
    addiu $t5,$t4,-45
    sltiu $t5,$t5,2
    beqz $t5,help_vehicle
    addiu $t1,$zero,0xa3
.global glyph_loco
glyph_loco:
    addiu $t3,$zero,0xb3
    b help_single
    nop
help_shoot:
    addiu $t1,$zero,0xb1
.global glyph_shoot
glyph_shoot:
    addiu $t3,$zero,0xb1
    b help_single
    nop
help_jump:
    addiu $t1,$zero,0xa5
.global glyph_jump
glyph_jump:
    addiu $t3,$zero,0xa5
    b help_single
    nop
help_weapon:
    addiu $t1,$zero,0xb6
    addiu $t2,$zero,0xbc
.global glyph_previous
glyph_previous:
    addiu $t3,$zero,0xb6
.global glyph_next
glyph_next:
    addiu $t4,$zero,0xbc
    b help_scan
    nop
help_custom_aim:
    addiu $t1,$zero,0xa2
.global glyph_aim
glyph_aim:
    addiu $t3,$zero,0xa2
    b help_single
    nop
help_dodge:
    addiu $t1,$zero,0xa5
.global glyph_dodge
glyph_dodge:
    addiu $t3,$zero,0xaf
help_single:
    move $t2,$t1
    b help_scan
    move $t4,$t3
help_modern:
    addiu $t5,$t4,-5
    sltiu $t5,$t5,2
    beqz $t5,help_vehicle
    andi $t6,$t3,1
    beqz $t6,help_done
    addiu $t1,$zero,0xa2        # Only Layout B resolves headshot to Square.
    move $t2,$t1
    addiu $t3,$zero,0xaf
    b help_scan
    move $t4,$t3
help_vehicle:
    andi $t6,$t3,8
    andi $t3,$t3,2
    beqz $t3,help_done
    nop
    .word 0x8feb0000 + ((vehicle_layout_b-8b) & 0xffff)
    beqz $t3,help_done
    addiu $t4,$t4,-19
    sltiu $t5,$t4,5
    beqz $t5,help_done
    addiu $t5,$zero,2
    beq $t4,$t5,help_drive
    addiu $t1,$zero,0xa5
    sltiu $t5,$t4,2
    movn $t6,$zero,$t5
    subu $t2,$t1,$t5            # 19/20 Cross and Circle, 22/23 Cross only
    addiu $t3,$zero,0xa3
.global glyph_stunt
glyph_stunt:
    addiu $t5,$zero,0xb1
    movn $t3,$t5,$t6
    move $t4,$t3
.global glyph_exit
glyph_exit:
    addiu $t6,$zero,0xa3
    sltiu $t5,$t2,0xa5
    b help_scan
    movn $t4,$t6,$t5
help_drive:
    addiu $t1,$zero,0xb8
    addiu $t2,$zero,0xba
.global glyph_throttle
glyph_throttle:
    addiu $t3,$zero,0xa5
.global glyph_brake
glyph_brake:
    addiu $t4,$zero,0xa2
help_scan:
    move $t0,$a0
    addiu $t6,$zero,1024
help_next:
    lhu $t5,0($t0)
    beqz $t5,help_done
    nop
    beql $t5,$t1,help_advance
    sh $t3,0($t0)
    beql $t5,$t2,help_advance
    sh $t4,0($t0)
help_advance:
    addiu $t6,$t6,-1
    bnez $t6,help_next
    addiu $t0,$t0,2
help_done:
    restore_prompt
    original 0x0884dfe0

# Read the native L action in place of shootdodge, preserving all edges.
.macro to_query name,field,query
.global \name
\name:
    layout_b 1f
    .global key_\name
key_\name:
    lw $a1,\field($s3)
1:  original \query
.endm
to_query to_dodge_down,0xc8,0x088c73b0
to_query to_dodge_press,0xc8,0x088c73e4
to_query to_dodge_release,0xc8,0x088c7424
to_query to_power,0xfc,0x088c7464

# Triangle requests the weapon controller's existing reload command.
# D-pad up (operate_up) supplies both the Loco edge and its pressure.
.global to_loco
to_loco:
    move $t6,$ra
    bal 8f
    nop
8:  move $t5,$ra
    move $ra,$t6
    .word 0xada00000 + ((foot_layout_b-8b) & 0xffff)
    layout_b 2f
    addiu $t1,$zero,1
    .word 0xada90000 + ((foot_layout_b-8b) & 0xffff)
.global entry_guard
entry_guard:
    .word 0x8da80000 + ((marker_active-8b) & 0xffff)
    bnez $t0,3f
    lw $t0,0x12c($s3)
    bnez $t0,3f
    nop
    addiu $sp,$sp,-32
    sw $ra,28($sp)
    callgame 0x088c73e4
.global key_reload_foot
key_reload_foot:
    lw $a1,0xbc($s3)
    beqz $v0,1f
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
    callgame 0x08870fcc
    move $a3,$zero
1:  lw $ra,28($sp)
    addiu $sp,$sp,32
3:  lw $a0,0x1c($s3)
    move $t6,$ra
    bal 8f
    nop
8:  .word 0x8feb0000 + ((marker_active-8b) & 0xffff)
    move $ra,$t6
.global loco_guard
loco_guard:
    move $t0,$zero
    bnez $t0,4f
    nop
.global key_loco
key_loco:
    lw $a1,0xfc($s3)
2:  original 0x088c73e4
4:  jr $ra
    move $v0,$zero

# Independent Custom queries. Leave native interaction and quick-select alone.
to_query custom_jump,0x84,0x088c73e4
to_query custom_prev,0xac,0x088c73e4
to_query custom_next,0xa8,0x088c73e4
to_query custom_aim,0x94,0x088c73b0
to_query custom_aim_press,0x94,0x088c73e4
to_query custom_aim_release,0x94,0x088c7424
to_query custom_shoot,0x98,0x088c73b0
to_query custom_release,0x98,0x088c7424
driving custom_cycle,0xa8,0x088c73e4
driving custom_car_release,0x98,0x088c7424
