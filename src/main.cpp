#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // LDA #$05
    bus.write(0x0000, 0xA9);
    bus.write(0x0001, 0x05);

    // BEQ +2
    bus.write(0x0002, 0xF0);
    bus.write(0x0003, 0x02);

    cpu.pc = 0x0000;

    cpu.step(); // LDA
    cpu.step(); // BEQ

    assert(!cpu.get_flag(CPU::Flag::Zero));
    assert(cpu.pc == 0x0004);
}