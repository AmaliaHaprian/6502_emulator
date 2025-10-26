#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>

using BYTE = unsigned char;
using SBYTE = char;
using WORD = unsigned short;

struct Memory {
    static const unsigned int MAX_MEM = 1024 * 64;
    BYTE Data[MAX_MEM];

    void init() {
        for (unsigned int i = 0; i < MAX_MEM; ++i) {
            Data[i] = 0;
        }
    }
    BYTE& operator[](unsigned int addr) {
        if (addr >= MAX_MEM)
            throw std::runtime_error("Memory access out of bounds");
        return Data[addr];
     }
};
struct StatusFlags {
    BYTE C : 1;
    BYTE Z : 1;
    BYTE I : 1;
    BYTE D : 1;
    BYTE B : 1;
    BYTE Unused : 1;
    BYTE V : 1;
    BYTE N : 1;
};
/*
NB:
An original 6502 has does not correctly fetch the target address 
if the indirect vector falls on a page boundary (e.g. $xxFF where xx is any value from $00 to $FF). 
In this case fetches the LSB from $xxFF as expected but takes the MSB from $xx00. 
This is fixed in some later chips like the 65SC02 so for compatibility always 
ensure the indirect vector is not at the end of the page.*/

struct CPU {
    WORD PC;
    BYTE SP;
    BYTE A, X, Y;
    
    union {
        BYTE PS;
        StatusFlags Flags;
    };

    static const BYTE JSR = 0x20;
    static const BYTE RTS = 0x60;
    static const BYTE JMP_ABS = 0x4C;
    static const BYTE JMP_IND = 0x6C;
    static const BYTE LDA_IMM = 0xA9;
    static const BYTE LDA_ZP = 0xA5;
    static const BYTE LDA_ZPX = 0xB5;
    static const BYTE LDA_ABS = 0xAD;
    static const BYTE LDA_ABSX = 0xBD;
    static const BYTE LDA_ABSY = 0xB9;
    static const BYTE LDA_INDX = 0xA1;
    static const BYTE LDA_INDY = 0xB1;
    static const BYTE LDX_IMM = 0xA2;
    static const BYTE LDX_ZP = 0xA6;
    static const BYTE LDX_ZPY = 0xB6;
    static const BYTE LDX_ABS = 0xAE;
    static const BYTE LDX_ABSY = 0xBE;
    static const BYTE LDY_IMM = 0xA0;
    static const BYTE LDY_ZP = 0xA4;
    static const BYTE LDY_ZPX = 0xB4;
    static const BYTE LDY_ABS = 0xAC;
    static const BYTE LDY_ABSX = 0xBC;

    static const BYTE STA_ZP = 0x85;
    static const BYTE STA_ZPX = 0x95;
    static const BYTE STA_ABS = 0x8D;
    static const BYTE STA_ABSX = 0x9D;
    static const BYTE STA_ABSY = 0x99;
    static const BYTE STA_INDX = 0x81;
    static const BYTE STA_INDY = 0x91;

    static const BYTE STX_ZP = 0x86;
    static const BYTE STX_ZPY = 0x96;
    static const BYTE STX_ABS = 0x8E;
    static const BYTE STY_ZP = 0x84;
    static const BYTE STY_ZPX = 0x94;
    static const BYTE STY_ABS = 0x8C;

    static const BYTE TSX_IMP = 0xBA;
    static const BYTE TXS_IMP = 0x9A;
   
    static const BYTE PHA_IMP = 0x48;
    static const BYTE PHP_IMP = 0x08;
    static const BYTE PLA_IMP = 0x68;
    static const BYTE PLP_IMP = 0x28;

    static const BYTE TXA_IMP = 0x8A;
    static const BYTE TAX_IMP = 0xAA;
    static const BYTE TAY_IMP = 0xA8;
    static const BYTE TYA_IMP = 0x98;
    
    static const BYTE AND_IMM = 0x29;
    static const BYTE AND_ZP = 0x25;
    static const BYTE AND_ZPX = 0x35;
    static const BYTE AND_ABS = 0x2D;
    static const BYTE AND_ABSX = 0x3D;
    static const BYTE AND_ABSY = 0x39;
    static const BYTE AND_INDX = 0x21;
    static const BYTE AND_INDY = 0x31;

    static const BYTE EOR_IMM = 0x49;
    static const BYTE EOR_ZP = 0x45;
    static const BYTE EOR_ZPX = 0x55;
    static const BYTE EOR_ABS = 0x4D;
    static const BYTE EOR_ABSX = 0x5D;
    static const BYTE EOR_ABSY = 0x59;
    static const BYTE EOR_INDX = 0x41;
    static const BYTE EOR_INDY = 0x51;

    static const BYTE ORA_IMM = 0x09;
    static const BYTE ORA_ZP = 0x05;
    static const BYTE ORA_ZPX = 0x15;
    static const BYTE ORA_ABS = 0x0D;
    static const BYTE ORA_ABSX = 0x1D;
    static const BYTE ORA_ABSY = 0x19;
    static const BYTE ORA_INDX = 0x01;
    static const BYTE ORA_INDY = 0x11;

    static const BYTE BIT_ZP = 0x24;
    static const BYTE BIT_ABS = 0x2C;

    static const BYTE ADC_IMM = 0x69;
    static const BYTE ADC_ZP = 0x65;
    static const BYTE ADC_ZPX = 0x75;
    static const BYTE ADC_ABS = 0x6D;
    static const BYTE ADC_ABSX = 0x7D;
    static const BYTE ADC_ABSY = 0x79;
    static const BYTE ADC_INDX = 0x61;
    static const BYTE ADC_INDY = 0x71;

    static const BYTE INC_ZP = 0xE6;
    static const BYTE INC_ZPX = 0xF6;
    static const BYTE INC_ABS = 0xEE;
    static const BYTE INC_ABSX = 0xFE;

    static const BYTE INX_IMP = 0xE8;
    static const BYTE INY_IMP = 0xC8;

    static const BYTE DEC_ZP = 0xC6;
    static const BYTE DEC_ZPX = 0xD6;
    static const BYTE DEC_ABS = 0xCE;
    static const BYTE DEC_ABSX = 0xDE;

    static const BYTE DEX_IMP = 0xCA;
    static const BYTE DEY_IMP = 0x88;

    static const BYTE SBC_IMM = 0xE9;
    static const BYTE SBC_ZP = 0xE5;
    static const BYTE SBC_ZPX = 0xF5;
    static const BYTE SBC_ABS = 0xED;
    static const BYTE SBC_ABSX = 0xFD;
    static const BYTE SBC_ABSY = 0xF9;
    static const BYTE SBC_INDX = 0xE1;
    static const BYTE SBC_INDY = 0xF1;

    static const BYTE CLC_IMP = 0x18;
    static const BYTE CLD_IMP = 0xD8;
    static const BYTE CLI_IMP = 0x58;
    static const BYTE CLV_IMP = 0xB8;
    static const BYTE SEC_IMP = 0x38;
    static const BYTE SED_IMP = 0xF8;
    static const BYTE SEI_IMP = 0x78;
    
    static const BYTE BEQ_REL = 0xF0;
    static const BYTE BCC_REL = 0x90;
    static const BYTE BCS_REL = 0xB0;

    static const BYTE BMI_REL = 0x30;
    static const BYTE BNE_REL = 0xD0;
    static const BYTE BPL_REL = 0x10;
    static const BYTE BVC_REL = 0x50;
    static const BYTE BVS_REL = 0x70;

    static const BYTE CMP_IMM = 0xC9;
    static const BYTE CMP_ZP = 0xC5;
    static const BYTE CMP_ZPX = 0xD5;
    static const BYTE CMP_ABS = 0xCD;
    static const BYTE CMP_ABSX = 0xDD;
    static const BYTE CMP_ABSY = 0xD9;
    static const BYTE CMP_INDX = 0xC1;
    static const BYTE CMP_INDY = 0xD1;

    static const BYTE CPX_IMM = 0xE0;
    static const BYTE CPX_ZP = 0xE4;
    static const BYTE CPX_ABS = 0xEC;

    static const BYTE CPY_IMM = 0xC0;
    static const BYTE CPY_ZP = 0xC4;
    static const BYTE CPY_ABS = 0xCC;
    
    static const BYTE ASL_ACC = 0x0A;
    static const BYTE ASL_ZP = 0x06;
    static const BYTE ASL_ZPX = 0x16;
    static const BYTE ASL_ABS = 0x0E;
    static const BYTE ASL_ABSX = 0x1E;

    static const BYTE LSR_ACC = 0x4A;
    static const BYTE LSR_ZP = 0x46;
    static const BYTE LSR_ZPX = 0x56;
    static const BYTE LSR_ABS = 0x4E;
    static const BYTE LSR_ABSX = 0x5E;

    static const BYTE ROL_ACC = 0x2A;
    static const BYTE ROL_ZP = 0x26;
    static const BYTE ROL_ZPX = 0x36;
    static const BYTE ROL_ABS = 0x2E;
    static const BYTE ROL_ABSX = 0x3E;

    static const BYTE ROR_ACC = 0x6A;
    static const BYTE ROR_ZP = 0x66;
    static const BYTE ROR_ZPX = 0x76;
    static const BYTE ROR_ABS = 0x6E;
    static const BYTE ROR_ABSX = 0x7E;

    static const BYTE BRK_IMP = 0x00;
    static const BYTE NOP_IMP = 0xEA;
    static const BYTE RTI_IMP = 0x40;

    void reset(WORD ResetAddr, Memory& mem) {
        PC = ResetAddr;
        SP = 0xFF;
        A = X = Y = 0;
        Flags.C = Flags.Z = Flags.I = Flags.D = Flags.B = Flags.V = Flags.N = 0;
        mem.init();
    }
    BYTE FetchByte(Memory& mem, unsigned int& cycles) {
        BYTE data = mem[PC];
        PC++;
        cycles--;
        return data;
    }
  
WORD FetchWord(Memory & mem, unsigned int& cycles) {
    //WORD data
    BYTE LowByte= mem[PC];
    PC++;
    cycles--;

    //data = (mem[PC] << 8) | data;
    BYTE HighByte = mem[PC];
    PC++;
    cycles--;
    return (HighByte << 8) | LowByte;
}
BYTE ReadByte(Memory & mem, BYTE addr, unsigned int& cycles) {
    BYTE data = mem[addr];
    cycles--;
    return data;
}
WORD ReadWord(Memory & mem, WORD addr, unsigned int& cycles) {
    BYTE lowByte = ReadByteFrom16Bit(mem, addr, cycles);
    BYTE highByte = ReadByteFrom16Bit(mem, addr + 1, cycles);
    return (highByte << 8) | lowByte;
}
BYTE ReadByteFrom16Bit(Memory & mem, WORD addr, unsigned int& cycles) {
    BYTE data = mem[addr];
    cycles--;
    return data;
}
void writeByte(BYTE value, WORD addr, unsigned int& cycles, Memory & mem) {
    mem[addr] = value;
    cycles--;
}
void writeWord(WORD value, WORD addr, unsigned int& cycles, Memory & mem) {
    mem[addr] = value;
    mem[addr + 1] = (value >> 8);
    cycles -= 2;
}
void pushPCToStack(unsigned int& cycles, Memory & mem) {
    writeWord(PC , SPToAddress()-1, cycles, mem);
    SP -= 2;
}
void pushPCMinusOneToStack(unsigned int& cycles, Memory& mem) {
    writeWord(PC - 1, SPToAddress() - 1, cycles, mem);
    SP -= 2;
}
WORD popWordFromStack(unsigned int& cycles, Memory & mem) {
    WORD value = ReadWord(mem, SPToAddress()+1, cycles);
    SP += 2;
    cycles--;
    return value;
}
void pushAToStack(unsigned int& cycles, Memory& mem) {
    //writeByte(A, SP, cycles, mem);
    mem[SPToAddress()] = A;
    SP -= 1;
    cycles--;
    cycles--;
}
BYTE popByteFromStack(unsigned int& cycles, Memory& mem) {
    SP++;
    BYTE value = mem[SPToAddress()];
    cycles--;
    cycles--;
    return value;
}
void pushByteToStack(BYTE value, unsigned int& cycles, Memory& mem){
    mem[SPToAddress()] = value;
    SP -= 1;
    cycles -= 2;
    }
WORD SPToAddress() {
    return 0x100 | SP;
}
void execute(Memory & mem, unsigned int cycles) {
    while (cycles) {
        BYTE opcode = FetchByte(mem, cycles);
        switch (opcode) {
        case JSR: {
            WORD subroutineAddr = FetchWord(mem, cycles);
            pushPCMinusOneToStack(cycles, mem);
            PC = subroutineAddr;
            cycles--;
            break;
        }
        case RTS: {
            WORD addr = popWordFromStack(cycles, mem);
            PC = addr+1;
            cycles -= 2;
            break;
        }
        case JMP_ABS: {
            WORD absAddr = FetchWord(mem, cycles);
            PC = absAddr;
            break;
        }
        case JMP_IND: {
            WORD addr = FetchWord(mem, cycles);
            BYTE leastByte = ReadByteFrom16Bit(mem, addr, cycles);
            BYTE mostByte = ReadByteFrom16Bit(mem, addr + 1, cycles);
            PC = (mostByte << 8) | leastByte;
            break;
        }
        case LDA_IMM: {
            BYTE value = FetchByte(mem, cycles);
            A = value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            A = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            A = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_ABS: {
            WORD absAddr = FetchWord(mem, cycles);
            A = ReadByteFrom16Bit(mem, absAddr, cycles);
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_ABSX: {
            WORD absAddr = FetchWord(mem, cycles);
            WORD absAddrX = absAddr + X;
            A = ReadByteFrom16Bit(mem, absAddrX, cycles);
            if ( absAddrX-absAddr>=0xFF) { // absAddrX-absAddr >=0xFF
                cycles--;
            }
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_ABSY: {
            WORD absAddr = FetchWord(mem, cycles);
            WORD absAddrY = absAddr + Y;
            A = ReadByteFrom16Bit(mem, absAddrY, cycles);
            if (absAddrY-absAddr>=0xFF) { //>=0xFF
                cycles--;
            }
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            A = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case LDA_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            WORD effectiveAddrY = effectiveAddr + Y;
            A = ReadByteFrom16Bit(mem, effectiveAddrY, cycles);
            if (effectiveAddrY - effectiveAddr >= 0xFF)
            {
                cycles--;
            }
            break;
        }
        case LDX_IMM: {
            X = FetchByte(mem, cycles);
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            break;
        }
        case LDX_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            X = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            break;
        }
        case LDX_ZPY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += Y;
            cycles--;
            X = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            break;
        }
        case LDX_ABS: {
            WORD ABSAddr = FetchWord(mem, cycles);
            X = ReadByteFrom16Bit(mem, ABSAddr, cycles);
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            break;
        }
        case LDX_ABSY: {
            WORD ABSAddr = FetchWord(mem, cycles);
            WORD ABSAddrY = ABSAddr + Y;
            if (ABSAddrY - ABSAddr >= 0xFF)
                cycles--;
            X = ReadByteFrom16Bit(mem, ABSAddrY, cycles);
            break;
        }

        case LDY_IMM: {
            Y = FetchByte(mem, cycles);
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            break;
        }
        case LDY_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            Y = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            break;
        }
        case LDY_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            Y = ReadByte(mem, ZPAddr, cycles);
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            break;
        }
        case LDY_ABS: {
            WORD ABSAddr = FetchWord(mem, cycles);
            Y = ReadByteFrom16Bit(mem, ABSAddr, cycles);
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            break;
        }
        case LDY_ABSX: {
            WORD ABSAddr = FetchWord(mem, cycles);
            WORD ABSAddrX = ABSAddr + X;
            if (ABSAddrX - ABSAddr >= 0xFF)
                cycles--;
            Y = ReadByteFrom16Bit(mem, ABSAddrX, cycles);
            break;
        }
        case STA_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            writeByte(A, ZPAddr, cycles, mem);
            break;
        }
        case STA_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            writeByte(A, ZPAddr, cycles, mem);
            break;
        }
        case STA_ABS: {
            WORD ABSAddr = FetchWord(mem, cycles);
            writeByte(A, ABSAddr, cycles, mem);
            break;
        }
        case STA_ABSX: {
            WORD ABSAddr = FetchWord(mem, cycles);
            ABSAddr += X;
            cycles--;
            writeByte(A, ABSAddr, cycles, mem);
            break;
        }
        case STA_ABSY: {
            WORD ABSAddr = FetchWord(mem, cycles);
            ABSAddr += Y;
            cycles--;
            writeByte(A, ABSAddr, cycles, mem);
            break;
        }
        case STA_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            writeByte(A, effectiveAddr, cycles, mem);
            break;
        }
        case STA_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            effectiveAddr += Y;
            cycles--;
            writeByte(A, effectiveAddr, cycles, mem);
            break;
        }
        case STX_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            writeByte(X, ZPAddr, cycles, mem);
            break;
        }
        case STX_ZPY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += Y;
            cycles--;
            writeByte(X, ZPAddr, cycles, mem);
            break;
        }
        case STX_ABS: {
            WORD ABSAddr = FetchWord(mem, cycles);
            writeByte(X, ABSAddr, cycles, mem);
            break;
        }
        case STY_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            writeByte(Y, ZPAddr, cycles, mem);
            break;
        }
        case STY_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            writeByte(Y, ZPAddr, cycles, mem);
            break;
        }
        case STY_ABS: {
            WORD ABSAddr = FetchWord(mem, cycles);
            writeByte(Y, ABSAddr, cycles, mem);
            break;
        }
        case TSX_IMP: {
            X = SP;
            cycles--;
            Flags.Z = (X == 0); // 1 is true
            Flags.N = (X & 0b10000000) != 0;
            break;
        }
        case TXS_IMP: {
            SP = X;
            cycles--;
            break;
        }
        case PHA_IMP: {
            pushAToStack(cycles, mem);
            break;
        }
        case PHP_IMP: {
            pushByteToStack(PS, cycles, mem);
            break;
        }
        case PLA_IMP: {
            A = popByteFromStack(cycles, mem);
            cycles--;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case PLP_IMP: {
            PS = popByteFromStack(cycles, mem);
            cycles--;
            break;
        }
        case TXA_IMP: {
            A = X;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            cycles--;
            break;
        }
        case TAX_IMP: {
            X = A;
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            cycles--;
            break;
        }
        case TYA_IMP: {
            A = Y;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            cycles--;
            break;
        }
        case TAY_IMP: {
            Y = A;
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            cycles--;
            break;
        }
        case AND_IMM: {
            BYTE value = FetchByte(mem, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE finalAddr = ZPAddr + X;
            cycles--;
            BYTE value = ReadByte(mem, finalAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + X;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + Y;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case AND_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            WORD finalAddrY = finalAddr + Y;
            if (finalAddrY - finalAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddrY, cycles);
            A = A & value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_IMM: {
            BYTE value = FetchByte(mem, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE finalAddr = ZPAddr + X;
            cycles--;
            BYTE value = ReadByte(mem, finalAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + X;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + Y;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A ^ value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case EOR_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            WORD finalAddrY = finalAddr + Y;
            if (finalAddrY - finalAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddrY, cycles);
            A = A ^  value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_IMM: {
            BYTE value = FetchByte(mem, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE finalAddr = ZPAddr + X;
            cycles--;
            BYTE value = ReadByte(mem, finalAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + X;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD finalAddr = AbsAddr + Y;
            if (finalAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case ORA_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            WORD finalAddrY = finalAddr + Y;
            if (finalAddrY - finalAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddrY, cycles);
            A = A | value;
            Flags.Z = (A == 0);
            Flags.N = (A & 0b10000000) != 0;
            break;
        }
        case BIT_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE bitValue = A & value;
            Flags.Z = (bitValue == 0);
            Flags.V = (value & 0b01000000) == 0b01000000;
            Flags.N = (value & 0b10000000) == 0b10000000;
            break;
        }
        case BIT_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE bitValue = A & value;
            Flags.Z = (bitValue == 0);
            Flags.V = (value & 0b01000000) == 0b01000000;
            Flags.N = (value & 0b10000000) == 0b10000000;
            break;
        }
        case ADC_IMM: {
            BYTE value = FetchByte(mem, cycles);
            BYTE oldAvalue = A;
            A = A + value + Flags.C;
            Flags.Z = (A == 0);
            if (A <= oldAvalue || A <= value) Flags.C = 1;
            break;
        }
        case ADC_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = A;
            WORD sum = A + value + Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((oldValue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (oldValue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = A;
            WORD sum = A + value + Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((oldValue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (oldValue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += value;
            sum += Flags.C;
            A = (sum& 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((OldAvalue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (OldAvalue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD AbsAddrX = AbsAddr + X;
            if (AbsAddrX - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddrX, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((OldAvalue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (OldAvalue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD AbsAddrY = AbsAddr + Y;
            if (AbsAddrY - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddrY, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((OldAvalue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (OldAvalue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((OldAvalue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (OldAvalue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case ADC_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            WORD effectiveAddrY=effectiveAddr + Y;
            //cycles--;
            if (effectiveAddrY - effectiveAddr >= 0xFF)
            {
                cycles--;
            }
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddrY, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.Z = (A == 0);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.N = (A & 0x80) > 0;
            Flags.V = 0;
            if (((OldAvalue & 0x80) ^ (value & 0x80)) == 0)
            {
                if ((A & 0x80) != (OldAvalue & 0x80))
                    Flags.V = 1;
            }
            break;
        }
        case INC_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE newValue = ++value;
            writeByte(newValue, ZPAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) !=0;
            cycles--;
            break;
        }
        case INC_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE newValue = ++value;
            cycles--;
            writeByte(newValue, ZPAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case INC_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE newValue = ++value;
            writeByte(newValue, AbsAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case INC_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE newValue = ++value;
            cycles--;
            writeByte(newValue, AbsAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case INX_IMP: {
            X++;
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000)!= 0;
            cycles--;
            break;
        }
        case INY_IMP: {
            Y++;
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEC_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE newValue = --value;
            writeByte(newValue, ZPAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEC_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE newValue = --value;
            cycles--;
            writeByte(newValue, ZPAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEC_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE newValue = --value;
            writeByte(newValue, AbsAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEC_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE newValue = --value;
            cycles--;
            writeByte(newValue, AbsAddr, cycles, mem);
            Flags.Z = (newValue == 0);
            Flags.N = (newValue & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEX_IMP: {
            X--;
            Flags.Z = (X == 0);
            Flags.N = (X & 0b10000000) != 0;
            cycles--;
            break;
        }
        case DEY_IMP: {
            Y--;
            Flags.Z = (Y == 0);
            Flags.N = (Y & 0b10000000) != 0;
            cycles--;
            break;
        }
        case SBC_IMM: {
            BYTE value = FetchByte(mem, cycles);
            BYTE oldValue = A;
            WORD diff = A;
            diff += ~value;
            diff += Flags.C;
            A = (diff & 0xFF);
            Flags.C = (diff & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((oldValue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((oldValue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
               // Flags.C = 0;
            }
            break;
        }
        case SBC_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = A;
            WORD diff = A;
            diff += ~value;
            diff += Flags.C;
            A = (diff & 0xFF);
            Flags.C = (diff & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((oldValue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((oldValue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
              //  Flags.C = 0;
            }
            break;
        }
        case SBC_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = A;
            WORD diff = A;
            diff += ~value;
            diff += Flags.C;
            A = (diff & 0xFF);
            Flags.C = (diff & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((oldValue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((oldValue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                //Flags.C = 0;
            }
            break;
        }
        case SBC_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += ~value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((OldAvalue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((OldAvalue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                Flags.C = 0;
            }
            break;
        }
        case SBC_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD effectiveAddr = AbsAddr + X;
            if (effectiveAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += ~value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((OldAvalue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((OldAvalue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                // Flags.C = 0;
            }
            break;
        }
        case SBC_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD effectiveAddr = AbsAddr + Y;
            if (effectiveAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += ~value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((OldAvalue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((OldAvalue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                 Flags.C = 0;
            }
            else { Flags.V = 0; }
            break;
        }
        case SBC_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            
            BYTE newAddr = ReadByte(mem, ZPAddr, cycles);
            WORD effectiveAddr = ReadWord(mem, newAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += ~value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((OldAvalue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((OldAvalue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                // Flags.C = 0;
            }
            else Flags.V = 0;
            break;
        }
        case SBC_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD effectiveAddr = ReadWord(mem, ZPAddr, cycles);
            WORD effectiveAddrY = effectiveAddr + Y;
            if (effectiveAddrY - effectiveAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddrY, cycles);
            BYTE OldAvalue = A;
            WORD sum = A;
            sum += ~value;
            sum += Flags.C;
            A = (sum & 0xFF);
            Flags.C = (sum & 0xFF00) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) != 0;
            if (((OldAvalue & 0x80) == 0 && (value & 0x80) != 0 && (A & 0x80) != 0) ||
                ((OldAvalue & 0x80) != 0 && (value & 0x80) == 0 && (A & 0x80) == 0))
            {
                Flags.V = 1;
                // Flags.C = 0;
            }
            else Flags.V = 0;
            break;
        }
        case CLC_IMP: {
            Flags.C = 0;
            cycles--;
            break;
        }
        case CLD_IMP: {
            Flags.D = 0;
            cycles--;
            break;
        }
        case CLI_IMP: {
            Flags.I = 0;
            cycles--;
            break;
        }
        case CLV_IMP: {
            Flags.V = 0;
            cycles--;
            break;
        }
        case SEC_IMP: {
            Flags.C = 1;
            cycles--;
            break;
        }
        case SED_IMP: {
            Flags.D = 1;
            cycles--;
            break;
        }
        case SEI_IMP: {
            Flags.I = 1;
            cycles--;
            break;
        }
        case NOP_IMP: {
            cycles--;
            break;
        }
        case BEQ_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.Z) {
                WORD newPC = PC + (SBYTE) displacement;
                if((newPC>>8)!=(PC>>8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BCC_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.C==0) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BCS_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.C == 1) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BMI_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.N == 1) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BNE_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.Z ==0 ) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BPL_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.N == 0) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BVC_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.V == 0) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case BVS_REL: {
            BYTE displacement = FetchByte(mem, cycles);
            if (Flags.V == 1) {
                WORD newPC = PC + (SBYTE)displacement;
                if ((newPC >> 8) != (PC >> 8))
                    cycles--;
                PC = newPC;
                cycles--;
            }
            break;
        }
        case CMP_IMM: {
            BYTE value = FetchByte(mem, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (diff & 0xFF) == 0;
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD effectiveAddr = AbsAddr + X;
            if (effectiveAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_ABSY: {
            WORD AbsAddr = FetchWord(mem, cycles);
            WORD effectiveAddr = AbsAddr + Y;
            if (effectiveAddr - AbsAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, effectiveAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_INDX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            BYTE value = ReadByteFrom16Bit(mem, finalAddr, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CMP_INDY: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            WORD finalAddr = ReadWord(mem, ZPAddr, cycles);
            WORD finalAddrY = finalAddr + Y;
            if (finalAddrY - finalAddr >= 0xFF)
                cycles--;
            BYTE value = ReadByteFrom16Bit(mem, finalAddrY, cycles);
            WORD diff = A;
            diff -= value;
            Flags.Z = (A == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (A >= value);
            break;
        }
        case CPX_IMM: {
            BYTE value = FetchByte(mem, cycles);
            WORD diff = X;
            diff -= value;
            Flags.Z = (X == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (X >= value);
            break;
        }
        case CPX_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            WORD diff = X;
            diff -= value;
            Flags.Z = (X == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (X >= value);
            break;
        }
        case CPX_ABS: {
            WORD absAddr  = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, absAddr, cycles);
            WORD diff = X;
            diff -= value;
            Flags.Z = (X == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (X >= value);
            break;
        }
        case CPY_IMM: {
            BYTE value = FetchByte(mem, cycles);
            WORD diff = Y;
            diff -= value;
            Flags.Z = (Y == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (Y >= value);
            break;
        }
        case CPY_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            WORD diff = Y;
            diff -= value;
            Flags.Z = (Y == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (Y >= value);
            break;
        }
        case CPY_ABS: {
            WORD absAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, absAddr, cycles);
            WORD diff = Y;
            diff -= value;
            Flags.Z = (Y == value);
            Flags.N = (diff & 0x80) > 0;
            Flags.C = (Y >= value);
            break;
        }
        case ASL_ACC: {
            Flags.C = (A & 0x80) > 0;
            A = A * 2;
            cycles--;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) > 0;
            break;
        }
        case ASL_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            Flags.C = (value & 0x80) > 0;
            value *= 2;
            writeByte(value, ZPAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ASL_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            Flags.C = (value & 0x80) > 0;
            value *= 2;
            writeByte(value, ZPAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ASL_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            Flags.C = (value & 0x80) > 0;
            value *= 2;
            writeByte(value, AbsAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ASL_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            Flags.C = (value & 0x80) > 0;
            value *= 2;
            writeByte(value, AbsAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case LSR_ACC: {
            Flags.C = (A & 0x01) > 0;
            A = A / 2;
            cycles--;
            Flags.Z = (A == 0);
            Flags.N = 0;
            break;
        }
        case LSR_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            Flags.C = (value & 0x01) > 0;
            value = value / 2;
            writeByte(value, ZPAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = 0;
            break;
        }
        case LSR_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            Flags.C = (value & 0x01) > 0;
            value = value / 2;
            writeByte(value, ZPAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = 0;
            break;
        }
        case LSR_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            Flags.C = (value & 0x01) > 0;
            value = value / 2;
            writeByte(value, AbsAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = 0;
            break;
        }
        case LSR_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            Flags.C = (value & 0x01) > 0;
            value = value / 2;
            writeByte(value, AbsAddr, cycles, mem);
            cycles--;
            Flags.Z = (value == 0);
            Flags.N = 0;
            break;
        }
        case ROL_ACC: {
            BYTE oldValue = A;
            // BYTE Bit0=Flags.C ? 0b00000001 : 0;
            A *= 2;
            cycles--;
            A = (A | Flags.C);
            Flags.C = (oldValue & 0x80)>0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) > 0;
            break;
        }
        case ROL_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = value;
            value *= 2;
            cycles--;
            value = (value | Flags.C);
            writeByte(value, ZPAddr, cycles, mem);
            Flags.C = (oldValue & 0x80) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROL_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = value;
            value *= 2;
            cycles--;
            value = (value | Flags.C);
            writeByte(value, ZPAddr, cycles, mem);
            Flags.C = (oldValue & 0x80) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROL_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE oldValue = value;
            value *= 2;
            cycles--;
            value = (value | Flags.C);
            writeByte(value, AbsAddr, cycles, mem);
            Flags.C = (oldValue & 0x80) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROL_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE oldValue = value;
            value *= 2;
            cycles--;
            value = (value | Flags.C);
            writeByte(value, AbsAddr, cycles, mem);
            Flags.C = (oldValue & 0x80) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROR_ACC: {
            BYTE oldValue = A;
            A = A / 2;
            cycles--;
            // if(Flags.C)
            //  A|=0b10000000;
            A = (A | (Flags.C << 7));
            Flags.C = (oldValue & 0x01) > 0;
            Flags.Z = (A == 0);
            Flags.N = (A & 0x80) > 0;
            break;
        }
        case ROR_ZP: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = value;
            value = value / 2;
            cycles--;
            value = (value | (Flags.C << 7));
            writeByte(value, ZPAddr, cycles, mem);
            Flags.C = (oldValue & 0x01) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROR_ZPX: {
            BYTE ZPAddr = FetchByte(mem, cycles);
            ZPAddr += X;
            cycles--;
            BYTE value = ReadByte(mem, ZPAddr, cycles);
            BYTE oldValue = value;
            value = value / 2;
            cycles--;
            value = (value | (Flags.C << 7));
            writeByte(value, ZPAddr, cycles, mem);
            Flags.C = (oldValue & 0x01) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROR_ABS: {
            WORD AbsAddr = FetchWord(mem, cycles);
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE oldValue = value;
            value = value / 2;
            cycles--;
            value = (value | (Flags.C << 7));
            writeByte(value, AbsAddr, cycles, mem);
            Flags.C = (oldValue & 0x01) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case ROR_ABSX: {
            WORD AbsAddr = FetchWord(mem, cycles);
            AbsAddr += X;
            cycles--;
            BYTE value = ReadByteFrom16Bit(mem, AbsAddr, cycles);
            BYTE oldValue = value;
            value = value / 2;
            cycles--;
            value = (value | (Flags.C << 7 ));
            writeByte(value, AbsAddr, cycles, mem);
            Flags.C = (oldValue & 0x01) > 0;
            Flags.Z = (value == 0);
            Flags.N = (value & 0x80) > 0;
            break;
        }
        case BRK_IMP: {
            pushPCToStack(cycles, mem);
            pushByteToStack(PS, cycles, mem);
            Flags.B = 1;
           // cycles--;

            WORD InterruptVector = 0xFFFE;
            PC = ReadWord(mem, InterruptVector, cycles);
           
        } break;
        case RTI_IMP: {
            PS = popByteFromStack(cycles, mem);
            PC = popWordFromStack(cycles, mem);
            Flags.B = 0;

        } break;
        default: {
            throw std::runtime_error("Unknown instruction");
            break;
        }
        }
    }
}
};