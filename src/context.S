/* src/context.S */
.global _ctx_switch
.align 2

/* * void ctx_switch(uint64_t** old_sp_ptr, uint64_t* new_sp);
 * x0 = old_sp_ptr
 * x1 = new_sp
 */
_ctx_switch:
    /* 1. Save Callee-Saved Registers (x19-x30) */
    stp x19, x20, [sp, #-16]!
    stp x21, x22, [sp, #-16]!
    stp x23, x24, [sp, #-16]!
    stp x25, x26, [sp, #-16]!
    stp x27, x28, [sp, #-16]!
    stp x29, x30, [sp, #-16]!  /* Save FP and LR (Return Address) */

    /* 2. Switch Stack Pointers */
    mov x9, sp          /* Copy current SP to x9 */
    str x9, [x0]        /* Store x9 into *old_sp_ptr */
    mov sp, x1          /* Load new SP from x1 */

    /* 3. Restore Registers */
    ldp x29, x30, [sp], #16    /* Restore FP and LR */
    ldp x27, x28, [sp], #16
    ldp x25, x26, [sp], #16
    ldp x23, x24, [sp], #16
    ldp x21, x22, [sp], #16
    ldp x19, x20, [sp], #16

    /* 4. Return to the restored address (in x30) */
    ret