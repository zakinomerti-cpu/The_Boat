

section .text
global _sinf
global _cosf
global _sincosf
global _sqrtf
_sinf:	
	FLD dword [esp+4]
	FSIN
	ret
_cosf:
	FLD dword [esp+4]
	FCOS
	ret
_sincosf:
	FLD dword [esp+4]
	FSINCOS
	mov eax, [esp+12]
	fstp dword [eax]
	mov eax, [esp+8]
	fstp dword [eax]
	ret
_sqrtf:
	FLD dword [esp+4]
	FSQRT
	ret