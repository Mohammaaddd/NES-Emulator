#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    cpu.pc = 0x0000;

    // SEC
    bus.write(0x0000, 0x38);
    cpu.step();

    assert(cpu.get_flag(CPU::Flag::Carry) == true);

    // CLC
    bus.write(0x0001, 0x18);
    cpu.pc = 0x0001;
    cpu.step();

    assert(cpu.get_flag(CPU::Flag::Carry) == false);

    // SEI
    bus.write(0x0002, 0x78);
    cpu.pc = 0x0002;
    cpu.step();

    assert(cpu.get_flag(CPU::Flag::InterruptDisable) == true);
}