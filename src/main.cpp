#include "Bus.hpp"
#include "CPU.hpp"

#include <cassert>
#include <iostream>

int main()
{
    Bus bus;
    CPU cpu(bus);


    // ASL $10
    bus.write(0x0000, 0x06);
    bus.write(0x0001, 0x10);

    // Initial memory value
    bus.write(0x0010, 0x81);
    
    cpu.step();

    assert(bus.read(0x0010) == 0x02);
    assert(cpu.get_flag(CPU::Flag::Carry));
    assert(!cpu.get_flag(CPU::Flag::Zero));
    assert(!cpu.get_flag(CPU::Flag::Negative));;
}