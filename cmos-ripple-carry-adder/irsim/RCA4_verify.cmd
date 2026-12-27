| EE457 Project 2 - 4-bit signed 2's complement Ripple Carry Adder (IRSIM logic mode)
| Verification #1 (0-250 ns):   4 + (-6) = -2   ->  0100 + 1010 = 1110
| Verification #2 (250-500 ns): 7 + (-5) = +2   ->  0111 + 1011 = 0010  (carry-out C4=1 is discarded)
| The pattern repeats from 500-1000 ns (500 ns period, 50% duty).
vector A A3 A2 A1 A0
vector B B3 B2 B1 B0
vector S S3 S2 S1 S0
ana A B S Cout Cin
stepsize 250
l Cin
set A 0100
set B 1010
s
assert S 1110
assert Cout 0
set A 0111
set B 1011
s
assert S 0010
assert Cout 1
set A 0100
set B 1010
s
assert S 1110
set A 0111
set B 1011
s
assert S 0010
