#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // TAX
    cpu.a = 0x42;
    cpu.x = 0x10;

    bus.write(0x0000, 0xAA);

    cpu.pc = 0x0000;
    cpu.step();

    assert(cpu.x == 0x42);
    assert(cpu.a == 0x42);

    // TAY
    cpu.a = 0x80;
    cpu.y = 0x00;

    bus.write(0x0001, 0xA8);

    cpu.pc = 0x0001;
    cpu.step();

    assert(cpu.y == 0x80);
    assert(cpu.get_flag(CPU::Flag::Negative));

    // TXA
    cpu.x = 0x25;

    bus.write(0x0002, 0x8A);

    cpu.pc = 0x0002;
    cpu.step();

    assert(cpu.a == 0x25);

    // TYA
    cpu.y = 0x00;

    bus.write(0x0003, 0x98);

    cpu.pc = 0x0003;
    cpu.step();

    assert(cpu.a == 0x00);
    assert(cpu.get_flag(CPU::Flag::Zero));

    // TSX
    cpu.sp = 0xFD;

    bus.write(0x0004, 0xBA);

    cpu.pc = 0x0004;
    cpu.step();

    assert(cpu.x == 0xFD);

    // TXS
    cpu.x = 0xFA;

    bus.write(0x0005, 0x9A);

    cpu.pc = 0x0005;
    cpu.step();

    assert(cpu.sp == 0xFA);
}