#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    //cpu.sp = 0xFD;
    //cpu.pc = 0x0000;

    //// PHA
    //bus.write(0x0000, 0x48);

    //// PLA
    //bus.write(0x0001, 0x68);

    //// Set accumulator
    //cpu.a = 0x42;

    //// Execute PHA
    //cpu.step();

    //assert(cpu.sp == 0xFC);
    //assert(bus.read(0x01FD) == 0x42);

    //// Change accumulator
    //cpu.a = 0x00;

    //// Execute PLA
    //cpu.step();

    //assert(cpu.a == 0x42);
    //assert(cpu.sp == 0xFD);

    cpu.sp = 0xFD;
    cpu.pc = 0x0000;

    // PHP
    bus.write(0x0000, 0x08);

    // PLP
    bus.write(0x0001, 0x28);

    // Set original flags
    cpu.set_flag(CPU::Flag::Carry, true);
    cpu.set_flag(CPU::Flag::Zero, false);
    cpu.set_flag(CPU::Flag::Negative, true);
    cpu.set_flag(CPU::Flag::Overflow, true);

    // Execute PHP
    cpu.step();

    assert(cpu.sp == 0xFC);

    // Change flags
    cpu.set_flag(CPU::Flag::Carry, false);
    cpu.set_flag(CPU::Flag::Zero, true);
    cpu.set_flag(CPU::Flag::Negative, false);
    cpu.set_flag(CPU::Flag::Overflow, false);

    // Execute PLP
    cpu.step();

    // Verify restoration
    assert(cpu.get_flag(CPU::Flag::Carry) == true);
    assert(cpu.get_flag(CPU::Flag::Zero) == false);
    assert(cpu.get_flag(CPU::Flag::Negative) == true);
    assert(cpu.get_flag(CPU::Flag::Overflow) == true);

    assert(cpu.sp == 0xFD);
}