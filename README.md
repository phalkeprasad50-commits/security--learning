what the program does -
	I wrote the two functions. secret() just prints a message -- it exists in the program but
	nothing ever calls it. vulnerable() creates a small box in memory called buf that can hold
	16 characters.It can reads up to 100 characters from your keyboard into that box.	
	That mismatch is the entire problem 

what the bug is -
	Imagine a shelf with 16 slots.You're allowed to place up to 100 books on it.Nobody stops 
	you. When you place book 17, it fails off the shelf and lands on whatever is sitting 
	next to it. In memory,what's sitting next to 'buf' is critical program data --including 
	the address that tells the cpu where to go when the function finishes.You can overwrite 
	that 

what the stack is - 
	Every time a function is called, the CPU sets aside a chunk of memory for it --local 
	variables,bookkeeping, and crucially, a return address (where to go when done).These
	chunks stack on top of each other. When you ran 'stack_demo', you saw this literally
	--main,outer,inner each had addresses 32 bytes apart,going downward.The return address 
	is what glues them together.Corrupt it,and you control  where the CPU goes next.

how you exploited it - 
	'buf' is 16 bytes.Above it sits 8 bytes of bookkeeping (save rbp).Above that is the 
	 return address.So 16+8=24bytes of padding gets you exactly to the return address.
	 You sent 24 A's fill the padding,then the exact memory address of 'secret()'
	 in little-endian byte order.When 'vulnerable()' finished and read the return address 
	 ,it read your address insted.CPU jumped to 'secret()' and printed the message. 

what surprised you -
	First when i wrote the program i got the idea what is exactly is happing in the 
	programm what surprised me is that i get know about the bytes that we add the 16 
	and 8 total 24 bytes with that we do the exploite the stack First, 
	when I wrote the program I already had an idea of what was happening.
	But what genuinely surprised me was the offset calculation — that you need
	exactly 16 bytes to fill the buffer plus 8 bytes of bookkeeping (saved rbp)
	to reach the return address. 24 bytes of precise padding, and then you control
	where the CPU goes next. The fact that one wrong byte crashes it but the right
	byte redirects execution completely — that was unexpected.
