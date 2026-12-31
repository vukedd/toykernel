# Docs
- This document contains a brief description of every feature I've implemented as a part of this project as well as a short summary of what I learned along the way.

# Framebuffer

# Transferring bytes via UART
Since we want to print out some information provided by the kernel (running inside of a QEMU process) to the Host OS terminal, we have to make a communication channel between the two using a serial port. A string is already just raw bytes in memory, so the kernel goes through it and sends one byte at a time to COM1, the first serial port, which is located at port `0x3F8`. This is done with the `out` assembly instruction:

```asm
mov dx, 0x3F8    ; which port (COM1)
mov al, 'H'      ; which byte
out dx, al       ; send it
```

On the other side of that port is the UART (Universal Asynchronous Receiver/Transmitter) chip, which takes the byte and sends it over the wire bit by bit. Bits are just voltage, so the wire is either on or off. While nothing is being sent the wire rests at 1, so the UART first sends a start bit (0) to let the other device know that a byte is coming, then the 8 bits of data (lowest bit first), and then a stop bit (1). This happens for every single byte, so sending the letter `H` looks like this:

```
idle | start | 0 0 0 1 0 0 1 0 | stop | idle
  1  |   0   |    'H' (0x48)   |  1   |  1
```

But if the wire stays at 0 for a while, how do we know if that's a single 0 or four of them? That's what the baud rate is for. It's the number of bits sent per second, which tells us how long a single bit is held on the wire. Both devices have to use the same baud rate, otherwise the receiver would read the wire at the wrong moments and get garbage. The UART on the other device collects the 8 bits, turns them back into a byte, and then its kernel can do something with it, like show it in a terminal. Since the CPU is much faster than the UART, we also have to check if the UART is ready before sending the next byte. For that we use the `in` instruction, which reads a byte from a device instead of sending one. We read the status port (`0x3FD`) and wait until bit 5 is 1, which means that the UART can take another byte. The same instruction is used on `0x3F8` to receive data. In our case there is no actual chip or wire, since QEMU emulates the UART. It takes the byte our kernel sent and, when started with `-serial stdio`, passes it to the terminal on the Host OS. The kernel code stays the same in both cases:

```
real hardware:  kernel --byte--> UART ==bits==> UART --byte--> other kernel
QEMU:           kernel --byte--> emulated UART --byte--> Host OS terminal
```