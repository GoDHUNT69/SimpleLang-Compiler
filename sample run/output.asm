.text
start:
ldi A 10
push A
pop A
mov M A 128
ldi A 20
push A
pop A
mov M A 129
mov A M 128
push A
mov A M 129
push A
pop B
pop A
add
push A
pop A
mov M A 130
mov A M 129
push A
mov A M 128
push A
pop B
pop A
sub
push A
pop A
mov M A 131
mov A M 130
ldi B 30
cmp
jnz %L0
mov A M 129
push A
pop A
mov M A 128
L0:
hlt
.data
a = 0
b = 0
c = 0
d = 0
