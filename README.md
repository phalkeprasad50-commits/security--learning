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

Watching it in GDB - 
	About the memory dump - I ran x/32sb $rsp and saw the raw stack contents after the payload
	was loaded.The first 24 bytes were all 0x41 - Thats all ASCII code for 'A'.Then at offset
	24,bytes 76 11 40 00 00 00 00 00 appeared - thats the address of 'secret()' stored in 
	little-endian format (lowesr byte first).This is the moment you can see your exploit 
	physically sitting in memory, not just working in theory.

	About RBP holding 0x4141414141414141 - After continuning execution,the registers panel 
	showed RBP had become 0x4141414141414141.RBP is the base pointer register - the cpu loads
	it from the stack during function cleanup.Since you overwrote that part of the stack with 
	A's, the cpu loaded your A's into its won register.This shows the overflow didn't just 
	touch one value - it corrupted the entire stack frame.The CPU was carrying garbage data 
	inside itself

	About RSI showing '*secr':** - RSI register showed 0x72636573202a2a2a which GDB secoded 
	as the string *** secr - the beginning of *** secret function called! ***.This is the 
	proof that secret() actually executed.The function that hade zero calls  to it anywhere 
	in the source code ran becuase i redirected the CPU to it by overwriting one 8-byte 
	value on the stack 
	
	About the SIGILL crash - After secret() ran, the program crashed with SIGILL illegal 
	instruction.This happened because secret() tried to return, but it return address was 
	also garbage from my overflow.In a real exploit this would be fixed by carefully 
	controlling every value on the stack so  the program continues running cleanly after 
	my playload executes the crash here just means the exploit was dirty - but it already 
	succeeded before the crash happened

Modern Protections - why this exploit fails 

	1-The checksec compariosn table 










	2- Stack Canart - A canary is a random secret value the compiler places right before 
				the return address.When your function returns, it checks if that 
				value is still intact.Your payload's 24 A's overwrote the canary 
				along with the return address-but the program caught it before 
				trying to use the corrupted return address,and killed itself 
				with "Stack smashing detected." This means the same exploit that
				worked yesterday gets stopped one step either today- the canary
				check happens before the return 
	3- PIE/ASLR -  PIE makes the program load at a different base address every time it 
			    runs - you saw secret at completely different addresses across two 
			    runs (0x56ace8be81a9 vs 0x5b6bf35a11a9). But you noticed the last 3 
			    hex digits (1a9) stayed identical both times. That's because ASLR 
			    randomizes the base address, but the offset of each function from that 
			    base is fixed at compile time. This means if an attacker can leak even 
			    one address from a running program, they can calculate every other 
			    address by adding known offsets.	 
	4- NX- NX marks the stack as non executable meaning even if an attacker gets code 
		     onto the stack, the CPU refuses to run it as istructions - this is why modern 
	   expolits dont inject raw shellcode onto the stack, and insted reuse existing executable
	  code already in the program 
