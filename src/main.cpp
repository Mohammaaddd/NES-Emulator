#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // Set a known initial stack pointer.
    cpu.sp = 0xFD;

    // JSR $0010
    bus.write(0x0000, 0x20);
    bus.write(0x0001, 0x10);
    bus.write(0x0002, 0x00);

    // Subroutine: RTS
    bus.write(0x0010, 0x60);

    // Execute JSR
    cpu.step();

    assert(cpu.pc == 0x0010);
    assert(cpu.sp == 0xFB);

    // Check the return address stored on the stack.
    assert(bus.read(0x01FD) == 0x00); // High byte
    assert(bus.read(0x01FC) == 0x02); // Low byte

    // Execute RTS
    cpu.step();

    assert(cpu.pc == 0x0003);
    assert(cpu.sp == 0xFD);
}