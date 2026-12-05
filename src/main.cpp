#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

//    // INC $40
//    bus.write(0x0000, 0xE6);
//    bus.write(0x0001, 0x40);
//
//    // Initial value
//    bus.write(0x0040, 0x05);
//
//    cpu.pc = 0x0000;
//    cpu.step();
//
//    assert(bus.read(0x0040) == 0x06);
// 
//     // DEC $40
    bus.write(0x0000, 0xC6);
    bus.write(0x0001, 0x40);

    // Initial value
    bus.write(0x0040, 0x05);

    cpu.pc = 0x0000;
    cpu.step();

    assert(bus.read(0x0040) == 0x04);
}