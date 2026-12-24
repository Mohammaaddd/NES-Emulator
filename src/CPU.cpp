 #include "CPU.hpp"

 #include <stdexcept>

 //public
 CPU::CPU(Bus& bus) : bus_(bus)
 {
 }

 void CPU::step()
 {

     if (nmi_requested)
     {
         nmi_requested = false;
         service_interrupt(0xFFFA);
         return;
     }
     
     if (irq_requested && !get_flag(Flag::InterruptDisable))
     {
         irq_requested = false;
         service_interrupt(0xFFFE);
         return;
     }

    std::uint8_t opcode = fetch_byte();

    switch(opcode)
    {
        case 0xA9: //load insturction
        {
            std::uint8_t value = fetch_byte();

            a = value;
    
            set_flag(Flag::Zero, a == 0);
            set_flag(Flag::Negative, (a & 0x80) != 0);

            cycles += 2;
    
            break;
    
        }

        case 0xA5: //zero page LDA
        {
            std::uint8_t address = fetch_byte();

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0xAD: //absolute LDA
        {
            std::uint16_t address = fetch_absolute_address();

            a = bus_.read(address);

            update_zero_and_negative_flags(a);
            break;
        }

        case 0x85: //STA zero page (write)
        {
            std::uint8_t address = fetch_byte();

            bus_.write(address, a);

            break;
        }

        case 0x8D: //STA(store accumulator) absolute (write)
        {
            std::uint16_t address = fetch_absolute_address();

            bus_.write(address, a);
            
            break;
        }

        case 0xA2: //LDX
        {
            x = fetch_byte();

            update_zero_and_negative_flags(x);
            break;
        }

        case 0xA0: //LDY
        {
            y = fetch_byte();

            update_zero_and_negative_flags(y);
            break;
        }

        case 0xA6: //LDX zero page
        {
            std::uint8_t address = fetch_zero_page_address();

            x = bus_.read(address);

            update_zero_and_negative_flags(x);
            break;
        }

        case 0xAE: //LDX absolute
        {
            std::uint16_t address = fetch_absolute_address();

            x = bus_.read(address);

            update_zero_and_negative_flags(x);
            break;
        }

        case 0xA4: //LDY zero page
        {
            std::uint8_t address = fetch_zero_page_address();

            y = bus_.read(address);

            update_zero_and_negative_flags(y);
            break;
        }

        case 0xAC: //LDY absolute
        {
            std::uint16_t address = fetch_absolute_address();

            y = bus_.read(address);

            update_zero_and_negative_flags(y);

            break;
        }

        case 0x86: //STX zero page
        {
            std::uint8_t address = fetch_zero_page_address();

            bus_.write(address, x);
            break;
        }

        case 0x84: //STY zero page
        {
            std::uint8_t address = fetch_zero_page_address();

            bus_.write(address, y);
            break;
        }

        case 0xB5: //LDA zero page, X
        {
            std::uint8_t base_address = fetch_zero_page_address();

            std::uint8_t address = base_address + x;

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0xB9: //LDA absolute,Y
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + y;

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x95: //STA zero page, X
        {
            std::uint8_t base_address = fetch_zero_page_address();

            std::uint8_t address = base_address + x;

            bus_.write(address, a);

            break;
        }

        case 0xBD: // LDA absolute,X
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + x;

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0xBE: //LDX absolute, Y
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + y;

            x = bus_.read(address);

            update_zero_and_negative_flags(x);

            break;
        }

        case 0xBC: //LDY absolute, X
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + x;

            y = bus_.read(address);

            update_zero_and_negative_flags(y);

            break;
        }

        case 0x9E: //STX absolute,  Y
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + y;

            bus_.write(address, x);

            break;
        }

        case 0x9C: //STY absolute, X
        {
            std::uint16_t base_address = fetch_absolute_address();

            std::uint16_t address = base_address + x;

            bus_.write(address, y);

            break;
        }

        case 0xB6: //LDX zero page, Y
        {
            std::uint8_t base_address = fetch_zero_page_address();

            std::uint8_t address = base_address + y;

            x = bus_.read(address);

            update_zero_and_negative_flags(x);

            break;
        }

        case 0xB4: //LDY zero page, X
        {
            std::uint8_t base_address = fetch_zero_page_address();

            std::uint8_t address = base_address + x;

            y = bus_.read(address);

            update_zero_and_negative_flags(y);

            break;
        }

        case 0x69: //ADC immediate
        {
            const std::uint8_t value = fetch_byte();

            const std::uint8_t old_a = a;

            const std::uint16_t sum = static_cast<std::uint16_t>(a) + value + (get_flag(Flag::Carry) ? 1 : 0);

            a = static_cast<std::uint8_t>(sum);

            set_flag(Flag::Carry, sum > 0xFF);

            set_flag(Flag::Overflow, (~(old_a ^ value) & (old_a ^ a) & 0x80) != 0);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0xE9: //SBC immediate
        {
            const std::uint8_t value = fetch_byte();

            const std::uint8_t old_a = a;

            const std::uint16_t sum = static_cast<std::uint16_t>(a) + static_cast<std::uint8_t>(~value) + (get_flag(Flag::Carry) ? 1 : 0);

            a = static_cast<std::uint8_t>(sum);

            set_flag(Flag::Carry, sum > 0xFF);

            set_flag(Flag::Overflow, ((old_a^ a)& (old_a^ value) & 0x80) != 0);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0xC9: //CMP immediate
        {
            const std::uint8_t value = fetch_byte();

            const std::uint16_t result = static_cast<std::uint16_t>(a) - value;

            set_flag(Flag::Carry, a >= value);

            set_flag(Flag::Zero, a == value);

            set_flag(Flag::Negative, (result & 0x80) != 0);

            break;
        }

        case 0xE0: //CPX immediate
        {
            const std::uint8_t value = fetch_byte();

            const std::uint16_t result = static_cast<std::uint16_t>(x) - value;

            set_flag(Flag::Carry, x >= value);

            set_flag(Flag::Zero, x >= value);

            set_flag(Flag::Negative, (result & 0x80) != 0);

            break;
        }

        case 0xC0: //CPX immediate
        {
            const std::uint8_t value = fetch_byte();

            const std::uint16_t result = static_cast<std::uint16_t>(y) - value;

            set_flag(Flag::Carry, y >= value);

            set_flag(Flag::Zero, y >= value);

            set_flag(Flag::Negative, (result & 0x80) != 0);

            break;
        }

        case 0x29: //AND immediate
        {
            const std::uint8_t value = fetch_byte();

            a &= value;

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x09: //ORA immediate
        {
            const std::uint8_t value = fetch_byte();

            a |= value;

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x49: //EOR immediate
        {
            const std::uint8_t value = fetch_byte();

            a ^= value;

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x0A: //ASL accumulator
        {
            set_flag(Flag::Carry, (a & 0x80) != 0);

            a = static_cast<std::uint8_t>(a << 1);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x4A: //LSR accumulator
        {
            set_flag(Flag::Carry, (a & 0x01) != 0);

            a = static_cast<std::uint8_t>(a >> 1);

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x2A: //ROL accumulator 
        {
            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (a & 0x80) != 0);

            a = static_cast<std::uint8_t>((a << 1) | (old_carry ? 1 : 0));

            break;
        }

        case 0x6A: //ROR accumulator
        {
            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (a & 0x01) != 0);

            a = static_cast<std::uint8_t>((a >> 1) | (old_carry ? 0x80 : 0));

            update_zero_and_negative_flags(a);

            break;
        }

        case 0x06: //ASL zero page
        {
            const std::uint8_t address = fetch_byte();

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value << 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x46: //LSR zero page
        {
            const std::uint8_t address = fetch_byte();

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value >> 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x26: //ROL zero page
        {
            const std::uint8_t address = fetch_byte();

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value << 1) | (old_carry ? 1 : 0));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x66: //ROR zero page
        {
            const std::uint8_t address = fetch_byte();

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value >> 1) | (old_carry ? 0x80 : 0));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x0E: //ASL absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value << 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x16: //ASL zero page, X
        {
            std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value << 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x1E: //ASL absolute, X
        {
            const std::uint16_t base_address = fetch_absolute_address();

            const std::uint16_t address = base_address + x;

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result =
                static_cast<std::uint8_t>(value << 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x4E: //LSR absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result =static_cast<std::uint8_t>(value >> 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x2E://ROL absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value << 1) | (old_carry ? 0x01 : 0x00));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x6E: //ROR absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value >> 1) | (old_carry ? 0x80 : 0x00));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x56: //LSR zero page, X
        {
            const std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value >> 1);
            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x5E: //LSR absolute, X
        {
            const std::uint16_t base_address = fetch_absolute_address();

            const std::uint16_t address = static_cast<std::uint16_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>(value >> 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x36: //ROL zero page, X
        {
            const std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x80) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value << 1) | (old_carry ? 0x01 : 0x00));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0x76: //ROR zero page, X
        {
            const std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const bool old_carry = get_flag(Flag::Carry);

            set_flag(Flag::Carry, (value & 0x01) != 0);

            const std::uint8_t result = static_cast<std::uint8_t>((value >> 1) | (old_carry ? 0x80 : 0x00));

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xE6: //INC zero page
        {
            const std::uint8_t address = fetch_zero_page_address();

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value + 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xC6: //DEC zeero page
        {
            const std::uint8_t address = fetch_zero_page_address();

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value - 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xF6: //INC zero page, X
        {
            const std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value + 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xD6: //DEC zero page, X
        {
            const std::uint8_t base_address = fetch_zero_page_address();

            const std::uint8_t address = static_cast<std::uint8_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value - 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xEE: //INC absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value + 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xCE: //DEC absolute
        {
            const std::uint16_t address = fetch_absolute_address();

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value - 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xFE: //INC absolute, X
        {
            const std::uint16_t base_address = fetch_absolute_address();

            const std::uint16_t address = static_cast<std::uint16_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value + 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xDE: //DEC absolute, X
        {
            const std::uint16_t base_address = fetch_absolute_address();

            const std::uint16_t address = static_cast<std::uint16_t>(base_address + x);

            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = static_cast<std::uint8_t>(value - 1);

            bus_.write(address, result);

            update_zero_and_negative_flags(result);

            break;
        }

        case 0xF0: //BEQ Branch if equal
        {
            branch_if(get_flag(Flag::Zero));
            break;
        }

        case 0xD0: //BNE Branch if not equal
        {
            branch_if(!get_flag(Flag::Zero));
            break;
        }

        case 0x90: //BCC Branch if carry is clear
        {
            branch_if(!get_flag(Flag::Carry));
            break;
        }

        case 0xB0: //BCS Branch if carry is set
        {
            branch_if(get_flag(Flag::Carry));
            break;
        }

        case 0x30: //BMI Branch if negative is set
        {
            branch_if(get_flag(Flag::Negative));
            break;
        }

        case 0x10: //BPL Branch if negative is clear
        {
            branch_if(!get_flag(Flag::Negative));
            break;
        }

        case 0x70: //BVS Branch if overflow is set
        {
            branch_if(get_flag(Flag::Overflow));
            break;
        }

        case 0x50: //BVC Branch if overflow is clear
        {
            branch_if(!get_flag(Flag::Overflow));
            break;
        }

        case 0x4C: //JMP absolute
        {
            const std::uint16_t address = fetch_absolute_address();
            pc = address;
            break;
        }

        case 0x6C: //JMP indirect
        {
            // Fetch the pointer address from the instruction
            const std::uint16_t pointer = fetch_absolute_address();

            // Read the low byte of the destination address
            const std::uint8_t low_byte = bus_.read(pointer);

            // Calculate where to read the high byte This reproduces the original 6502 page-boundary bug
            const std::uint16_t high_address = (pointer & 0xFF00) | ((pointer + 1) & 0x00FF);

            // Read the high byte of the destination address.
            const std::uint8_t high_byte = bus_.read(high_address);

            // Combine both bytes into a 16-bit destination address.
            const std::uint16_t destination = (static_cast<std::uint16_t>(high_byte) << 8) | low_byte;

            //jump to the destination
            pc = destination;

            break;
        }

        case 0x20: //JSR absolute
        {
            const std::uint8_t target_address = fetch_absolute_address();

            const std::uint16_t return_address = static_cast<std::uint16_t>(pc - 1);

            push(static_cast<std::uint8_t>(return_address >> 8));
            push(static_cast<std::uint8_t>(return_address & 0x00FF));

            pc = target_address;

            break;
        }

        case 0x60: //RTS
        {
            const std::uint8_t low_byte = pop();
            const std::uint8_t high_byte = pop();

            pc = static_cast<std::uint16_t>((static_cast<std::uint16_t>(high_byte) << 8) | low_byte);

            ++pc;

            break;
        }

        case 0x48: //PHA 
        {
            push(a);
            break;
        }

        case 0x68: //PLA
        {
            a = pop();
            update_zero_and_negative_flags(a);
            break;
        }

        case 0x08: //PHP
        {
            push(static_cast<std::uint8_t>(status_ | 0x30));
            break;
        }

        case 0x28: //PLP
        {
            status_ = static_cast<std::uint8_t>(pop() & 0xCF | 0x20);
            break;
        }

        case 0xAA: //TAX transfer A to X
        {
            x = a;
            update_zero_and_negative_flags(x);
            break;
        }

        case 0xA8: //TAY transfer A to Y
        {
            y = a;
            update_zero_and_negative_flags(y);
            break;
        }

        case 0x8A: //TXA transfer X to A
        {
            a = x;
            update_zero_and_negative_flags(a);
            break;
        }

        case 0x98: //TYA transfer Y to A
        {
            a = y;
            update_zero_and_negative_flags(a);
            break;
        }
        
        case 0xBA: //TSX transfer stack pointer to X
        {
            x = sp;
            update_zero_and_negative_flags(x);
            break;
        }

        case 0x9A: //TXS transfer X to stack pointer
        {
            sp = x;
            break;
        }

        case 0xE8: //INX increment X
        {
            ++x;
            update_zero_and_negative_flags(x);
            break;
        }

        case 0xCA: //DEX decrement x
        {
            --x;
            update_zero_and_negative_flags(x);
            break;
        }

        case 0xC8: //INY increment y
        {
            ++y;
            update_zero_and_negative_flags(y);
            break;
        }

        case 0x88: //DEY decrement y
        {
            --y;
            update_zero_and_negative_flags(y);
            break;
        }

        case 0x24: //BIT zero page
        {
            const std::uint8_t address = fetch_zero_page_address();
            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = a & value;

            set_flag(Flag::Zero, result == 0);
            set_flag(Flag::Negative, (value & 0x80) != 0);
            set_flag(Flag::Overflow, (value & 0x40) != 0);

            break;
        }

        case 0x2C: //BIT absolute
        {
            const std::uint16_t address = fetch_absolute_address();
            const std::uint8_t value = bus_.read(address);

            const std::uint8_t result = value & a;

            set_flag(Flag::Zero, result == 0);
            set_flag(Flag::Negative, (value & 0x80) != 0);
            set_flag(Flag::Overflow, (value & 0x40) != 0);

            break;
        }

        case 0x18: //CLC clear carry
        {
            set_flag(Flag::Carry, false);
            break;
        }

        case 0x38: //SEC set carry
        {
            set_flag(Flag::Carry, true);
            break;
        }

        case 0x58: //CLI clear interrupt disabled
        {
            set_flag(Flag::InterruptDisable, false);
            break;
        }

        case 0x78: //SEI set interrupt disabled
        {
            set_flag(Flag::InterruptDisable, true);
            break;
        }

        case 0xB8: //CLV clear overflow
        {
            set_flag(Flag::Overflow, false);
            break;
        }

        case 0xD8: //CLD clear decimal
        {
            set_flag(Flag::Decimal, false);
            break;
        }

        case 0xF8: //SED set decimal
        {
            set_flag(Flag::Decimal, true);
            break;
        }

        case 0xEA: //NOP
        {
            cycles += 2;
            break;
        }

        case 0x00: //BRK
        {
            ++pc;

            push(static_cast<std::uint8_t>((pc >> 8) & 0xFF));
            push(static_cast<std::uint8_t>(pc & 0xFF));

            push(static_cast<std::uint8_t>(status_ | 0x30));

            const std::uint8_t low = bus_.read(0xFFFE);
            const std::uint8_t high = bus_.read(0xFFFF);

            pc = static_cast<std::uint16_t>((static_cast<std::uint16_t>(high) << 8) | low);

            cycles += 7;
            break;
        }

        case 0x40: //RTI
        {
            status_ = static_cast<std::uint8_t>((pop() & 0xCF) | 0x20);

            const std::uint8_t low = pop();
            const std::uint8_t high = pop();

            pc = static_cast<std::uint16_t>(static_cast<std::uint16_t>(high << 8) | low);

            cycles += 6;

            break;
        }

        case 0x1A: //LDA (Indirect,X)
        {
            const std::uint8_t zero_page_addess = static_cast<std::uint8_t>(fetch_zero_page_address() + x);

            const std::uint8_t low = bus_.read(zero_page_addess);

            const std::uint8_t high = bus_.read(zero_page_addess + 1);

            const std::uint16_t address = (static_cast<std::uint16_t>(high) << 8) | low;

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            cycles += 6;

            break;
        }

        case 0xB1: //LDA (Indirect),Y
        {
            const std::uint8_t zero_page_address = fetch_byte();

            const std::uint8_t low = bus_.read(zero_page_address);

            const std::uint8_t high = bus_.read(static_cast<std::uint8_t>(zero_page_address + 1));

            const std::uint16_t base_address = (static_cast<std::uint16_t>(high) << 8) | low;

            const std::uint16_t address = static_cast<std::uint16_t>(base_address + y);

            a = bus_.read(address);

            update_zero_and_negative_flags(a);

            cycles += 5;

            //if adding Y crosses a page boundary then 1 more cycle
            if ((base_address & 0xFF00) != (address & 0xFF00))
            {
                cycles += 1;
            }

            break;
        }

        case 0x01: //ORA (indirect, X)
        {
            const std::uint8_t zero_page_address = static_cast<std::uint8_t>(fetch_zero_page_address() + x);

            const std::uint8_t low = bus_.read(zero_page_address);

            const std::uint8_t high = bus_.read(static_cast<std::uint8_t>(zero_page_address + 1));

            const std::uint16_t address = (static_cast<std::uint16_t>(high) << 8) | low;

            a |= bus_.read(address);

            update_zero_and_negative_flags(a);

            cycles += 6;
            break;
        }

        case 0x11: //ORA (indirect), Y
        {
            const std::uint8_t zero_page_address = fetch_zero_page_address();

            const std::uint8_t low = bus_.read(zero_page_address);

            const std::uint8_t high = bus_.read(static_cast<std::uint8_t>(zero_page_address + 1));

            const std::uint16_t base_address = (static_cast<std::uint16_t>(high) << 8) | low;

            const std::uint16_t address = static_cast<std::uint16_t>(base_address + y);

            a |= bus_.read(address);

            update_zero_and_negative_flags(a);

            cycles += 5;

            if ((base_address & 0xFF00) != (address & 0xFF00))
            {
                cycles += 1;
            }

            break;
        }

        default:
        throw std::runtime_error("Unknown CPU opcode");

    }
 }

 void CPU::set_flag(Flag flag, bool value)
 {
    //convert the flag into its numaric bit mark
    const std::uint8_t mask = static_cast<std::uint8_t>(flag);

    if(value)
    {
        //turn the selected bit on
        status_ = static_cast<std::uint8_t>(status_ | mask);
    }
    else
    {
        //tuen the selected bit off
        status_ = static_cast<std::uint8_t>(status_ & static_cast<std::uint8_t>(~mask));
    }
 }

 bool CPU::get_flag(Flag flag) const
 {
    //convert the flag into its numaric bit mask
    const std::uint8_t mask = static_cast<std::uint8_t>(flag);

    //check whether the selected bit is on
    return (status_ & mask) != 0;
 }



 //private
 std::uint8_t CPU::fetch_byte()
 {
    std::uint8_t value = bus_.read(pc);
    pc++;

    return value;
 }

 std::uint8_t CPU::fetch_zero_page_address()
 {
    return fetch_byte();
 }

 std::uint16_t CPU::fetch_absolute_address()
 {
    std::uint8_t low = fetch_byte();
    std::uint8_t high = fetch_byte();

    return static_cast<std::uint16_t>(low) | (static_cast<std::uint16_t>(high) << 8);
 }

 std::uint8_t CPU::pop() {
     ++sp;
     return bus_.read(0x0100 + sp);
 }

 void CPU::update_zero_and_negative_flags(std::uint8_t value)
 {
    set_flag(Flag::Zero, value == 0);
    set_flag(Flag::Negative, (value & 0x80) != 0);
 }

 void CPU::branch_if(bool condition)
 {
     const std::uint8_t offset = static_cast<std::int8_t>(fetch_byte());

     if (condition)
     {
         pc = static_cast<std::uint16_t>(pc + offset);
     }
 }

 void CPU::push(std::uint8_t value) {
     bus_.write(0x0100 + sp, value);
     --sp;
 }

 void CPU::service_interrupt(std::uint16_t vector) {
     push(static_cast<std::uint8_t>((pc >> 8) & 0xFF));
     push(static_cast<std::uint8_t>(pc & 0xFF));

     push(static_cast<std::uint8_t>((status_ & ~0x10) | 0x20));

     set_flag(Flag::InterruptDisable, true);

     const std::uint8_t low = bus_.read(vector);
     const std::uint8_t high = bus_.read(vector + 1);

     pc = static_cast<std::uint16_t>((static_cast<std::uint16_t>(high) << 8) | low);

     cycles += 7;
 }

 void CPU::reset() {
     //disable IRQ interrupts
     set_flag(Flag::InterruptDisable, true);

     //simulate the flag pointer adjustment during reset
     sp = static_cast<std::uint8_t>(sp - 3);

     //read the reset vector
     const std::uint8_t low = bus_.read(0xFFFC);
     const std::uint8_t high = bus_.read(0xFFFD);

     //combine the bytes to obtain the starting address
     pc = static_cast<std::uint16_t>((static_cast<std::uint16_t>(high) << 8) | low);

     //reset pending interrupt requests
     irq_requested = false;
     nmi_requested = false;

     //the reset consumes 7 cpu cycles
     cycles += 7;
 }


 //- (Indirect, X) is useful when X selects an entry in a table of pointers.
//- (Indirect), Y is useful when a pointer identifies the beginning of a data structure or array, and Y selects an element within it.