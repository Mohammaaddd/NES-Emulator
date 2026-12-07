#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);

    // JMP $0010
    //bus.write(0x0000, 0x4C);
    //bus.write(0x0001, 0x10);
    //bus.write(0x0002, 0x00);

    //cpu.step();

    //assert(cpu.pc == 0x0010);

    //// JMP ($0020)
    //bus.write(0x0000, 0x6C);
    //bus.write(0x0001, 0x20);
    //bus.write(0x0002, 0x00);

    //// Destination stored at $0020 and $0021
    //bus.write(0x0020, 0x34);
    //bus.write(0x0021, 0x12);

    //cpu.step();

    //assert(cpu.pc == 0x1234);

    // JMP ($02FF)
    bus.write(0x0000, 0x6C);
    bus.write(0x0001, 0xFF);
    bus.write(0x0002, 0x02);

    // Low byte comes from $02FF
    bus.write(0x02FF, 0x34);

    // High byte must come from $0200, not $0300
    bus.write(0x0200, 0x12);
    bus.write(0x0300, 0x56);

    cpu.step();

    assert(cpu.pc == 0x1234);
}