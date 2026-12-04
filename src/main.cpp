#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // LDX #$02
    bus.write(0x0000, 0xA2);
    bus.write(0x0001, 0x02);

    // LSR $10,X
    bus.write(0x0002, 0x56);
    bus.write(0x0003, 0x10);

    // Initial value at effective address 0x12
    bus.write(0x0012, 0x03);

    cpu.pc = 0x0000;
    cpu.set_flag(CPU::Flag::Carry, false);

    // Execute LDX
    cpu.step();

    // Execute LSR
    cpu.step();

    assert(bus.read(0x0012) == 0x01);
    assert(cpu.get_flag(CPU::Flag::Carry));
    assert(!cpu.get_flag(CPU::Flag::Zero));
    assert(!cpu.get_flag(CPU::Flag::Negative));
}