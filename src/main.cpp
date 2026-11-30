#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);


    // LSR $0400
    bus.write(0x0000, 0x4E);
    bus.write(0x0001, 0x00);
    bus.write(0x0002, 0x04);

    // Initial memory value
    bus.write(0x0400, 0x03);

    cpu.pc = 0x0000;
    cpu.set_flag(CPU::Flag::Carry, false);

    cpu.step();

    assert(bus.read(0x0400) == 0x01);
    assert(cpu.get_flag(CPU::Flag::Carry));
    assert(!cpu.get_flag(CPU::Flag::Zero));
    assert(!cpu.get_flag(CPU::Flag::Negative));
}