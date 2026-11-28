#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // LDA #$81
    bus.write(0x0000, 0xA9);
    bus.write(0x0001, 0x81);

    // ASL A
    bus.write(0x0002, 0x0A);

    cpu.step();
    cpu.step();

    assert(cpu.a == 0x02);
    assert(cpu.get_flag(CPU::Flag::Carry));
    assert(!cpu.get_flag(CPU::Flag::Zero));
    assert(!cpu.get_flag(CPU::Flag::Negative));
}