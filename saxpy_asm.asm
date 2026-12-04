.code
PUBLIC saxpy_asm

saxpy_asm PROC
    mov r10, [rsp+40]   
    xor rax, rax        

loop_start:
    cmp rax, rcx        
    jge loop_end

    movss xmm2, dword ptr [r8 + rax*4]  
    mulss xmm2, xmm1                    
    movss xmm3, dword ptr [r9 + rax*4]  
    addss xmm2, xmm3                    
    movss dword ptr [r10 + rax*4], xmm2 

    inc rax
    jmp loop_start

loop_end:
    ret
saxpy_asm ENDP
END