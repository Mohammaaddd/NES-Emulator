#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // INX
    cpu.x = 0x05;
    cpu.pc = 0x0000;
    bus.write(0x0000, 0xE8);

    cpu.step();

    assert(cpu.x == 0x06);

    // DEX
    cpu.x = 0x00;
    cpu.pc = 0x0001;
    bus.write(0x0001, 0xCA);

    cpu.step();

    assert(cpu.x == 0xFF);
    assert(cpu.get_flag(CPU::Flag::Negative));

    // INY
    cpu.y = 0xFF;
    cpu.pc = 0x0002;
    bus.write(0x0002, 0xC8);

    cpu.step();

    assert(cpu.y == 0x00);
    assert(cpu.get_flag(CPU::Flag::Zero));

    // DEY
    cpu.y = 0x01;
    cpu.pc = 0x0003;
    bus.write(0x0003, 0x88);

    cpu.step();

    assert(cpu.y == 0x00);
    assert(cpu.get_flag(CPU::Flag::Zero));
}