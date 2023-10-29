public RetrieveGsRegisterValue

.code
RetrieveGsRegisterValue proc
mov eax, gs
ret
RetrieveGsRegisterValue endp

DebugException proc
int 3
ret
DebugException endp

end