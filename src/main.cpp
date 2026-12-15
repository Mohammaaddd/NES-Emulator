#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    cpu.a = 0x0F;
    cpu.pc = 0x0000;

    // BIT $20
    bus.write(0x0000, 0x24);
    bus.write(0x0001, 0x20);

    // Memory value
    bus.write(0x0020, 0xC0);

    cpu.step();

    assert(cpu.a == 0x0F);
    assert(cpu.get_flag(CPU::Flag::Zero) == true);
    assert(cpu.get_flag(CPU::Flag::Negative) == true);
    assert(cpu.get_flag(CPU::Flag::Overflow) == true);
}