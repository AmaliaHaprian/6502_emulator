#include "pch.h"
#include "C:\Users\Amalia\source\repos\6502_emulator\6502_emulator\impl.cpp"

class M6502Test :public testing::Test {
public:
	Memory mem;
	CPU cpu;
	virtual void SetUp() {
		cpu.reset(0xFFFC, mem);
	}
	virtual void TearDown() {

	}
};

TEST_F(M6502Test, LDAImm) {
	mem[0xFFFC] = CPU::LDA_IMM;
	mem[0xFFFD] = 0x84;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x84);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, LDAZP) {
	mem[0xFFFC] = CPU::LDA_ZP;
	mem[0xFFFD] = 0x42;
	mem[0x0042] = 0x20;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0x20);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LDAZPX) {
	cpu.X = 0x0010;
	mem[0xFFFC] = CPU::LDA_ZPX;
	mem[0xFFFD] = 0x42;
	mem[0x0052] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x20);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LDAAbs) {
	mem[0xFFFC] = CPU::LDA_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x44;  //0x4480
	mem[0x4480] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAAbsX) {
	mem[0xFFFC] = CPU::LDA_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.X = 1;
	mem[0x4481] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAAbsXPageCross) {
	mem[0xFFFC] = CPU::LDA_ABSX;
	mem[0xFFFD] = 0x02;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.X = 0xFF;
	mem[0x4501] = 0x20;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAAbsY) {
	mem[0xFFFC] = CPU::LDA_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.Y = 1;
	mem[0x4481] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAAbsYPageCross) {
	mem[0xFFFC] = CPU::LDA_ABSY;
	mem[0xFFFD] = 0x02;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.Y = 0xFF;
	mem[0x4501] = 0x20;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAIndX) {
	cpu.X = 0x04;
	mem[0xFFFC] = CPU::LDA_INDX;
	mem[0xFFFD] = 0x02;
	mem[0x0006] = 0x00;
	mem[0x0007] = 0x80;
	mem[0x8000] = 0x20;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAIndY) {
	cpu.Y = 0x04;
	mem[0xFFFC] = CPU::LDA_INDY;
	mem[0xFFFD] = 0x02;
	mem[0x0002] = 0x00;
	mem[0x0003] = 0x80;
	mem[0x8004] = 0x20;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x20);
}

TEST_F(M6502Test, LDAIndYPageCross) {
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::LDA_INDY;
	mem[0xFFFD] = 0x02;
	mem[0x0002] = 0x02;
	mem[0x0003] = 0x80;
	mem[0x8101] = 0x20;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x20);
}
TEST_F(M6502Test, LDXImm) {
	mem[0xFFFC] = CPU::LDX_IMM;
	mem[0xFFFD] = 0x35;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x35);
}

TEST_F(M6502Test, LDXZP) {
	mem[0xFFFC] = CPU::LDX_ZP;
	mem[0xFFFD] = 0x40;
	mem[0x40] = 0x20;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.X, 0x20);
}

TEST_F(M6502Test, LDXZPY) {
	cpu.Y = 0x10;
	mem[0xFFFC] = CPU::LDX_ZPY;
	mem[0xFFFD] = 0x40;
	mem[0x50] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.X, 0x20);
}
TEST_F(M6502Test, LDXAbs) {
	mem[0xFFFC] = CPU::LDX_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.X, 0x20);
}

TEST_F(M6502Test, LDXAbsY) {
	cpu.Y = 1;
	mem[0xFFFC] = CPU::LDX_ABSY;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.X, 0x20);
}

TEST_F(M6502Test, LDXAbsYPageCross) {
	mem[0xFFFC] = CPU::LDX_ABSY;
	mem[0xFFFD] = 0x02;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.Y = 0xFF;
	mem[0x4501] = 0x20;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.X, 0x20);
}

TEST_F(M6502Test, LDYImm) {
	mem[0xFFFC] = CPU::LDY_IMM;
	mem[0xFFFD] = 0x35;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Y, 0x35);
}

TEST_F(M6502Test, LDYZP) {
	mem[0xFFFC] = CPU::LDY_ZP;
	mem[0xFFFD] = 0x40;
	mem[0x40] = 0x20;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.Y, 0x20);
}

TEST_F(M6502Test, LDYZPX) {
	cpu.X = 0x10;
	mem[0xFFFC] = CPU::LDY_ZPX;
	mem[0xFFFD] = 0x40;
	mem[0x50] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.Y, 0x20);
}
TEST_F(M6502Test, LDYAbs) {
	mem[0xFFFC] = CPU::LDY_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.Y, 0x20);
}

TEST_F(M6502Test, LDYAbsX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::LDY_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0x20;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.Y, 0x20);
}

TEST_F(M6502Test, LDYAbsXPageCross) {
	mem[0xFFFC] = CPU::LDY_ABSX;
	mem[0xFFFD] = 0x02;
	mem[0xFFFE] = 0x44;  //0x4480
	cpu.X = 0xFF;
	mem[0x4501] = 0x20;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.Y, 0x20);
}

TEST_F(M6502Test, STAZP) {
	mem[0xFFFC] = CPU::STA_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x0020] = 0x00;
	cpu.A = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(mem[0x20], cpu.A);
}

TEST_F(M6502Test, STAZPX) {
	cpu.A = 0x10;
	cpu.X = 1;
	mem[0xFFFC] = CPU::STA_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x0021] = 0x00;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x21], cpu.A);
}

TEST_F(M6502Test, STAAbs) {
	mem[0xFFFC] = CPU::STA_ABS;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0020] = 0x00;
	cpu.A = 0x10;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x0020], cpu.A);
}

TEST_F(M6502Test, STAAbsX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::STA_ABSX;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0021] = 0x00;
	cpu.A = 0x10;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x0021], cpu.A);
}

TEST_F(M6502Test, STAAbsY) {
	cpu.Y = 1;
	mem[0xFFFC] = CPU::STA_ABSY;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0021] = 0x00;
	cpu.A = 0x10;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x0021], cpu.A);
}

TEST_F(M6502Test, STAIndX) {
	cpu.A = 0x10;
	cpu.X = 0x04;
	mem[0xFFFC] = CPU::STA_INDX;
	mem[0xFFFD] = 0x02;
	mem[0x0006] = 0x00;
	mem[0x0007] = 0x80;
	mem[0x8000] = 0x00;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8000], cpu.A);
}

TEST_F(M6502Test, STAIndY) {
	cpu.A = 0x10;
	cpu.Y = 0x04;
	mem[0xFFFC] = CPU::STA_INDY;
	mem[0xFFFD] = 0x06;
	mem[0x0006] = 0x00;
	mem[0x0007] = 0x80;
	mem[0x8004] = 0x00;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8004], cpu.A);
}

TEST_F(M6502Test, STXZP) {
	mem[0xFFFC] = CPU::STX_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x0020] = 0x00;
	cpu.X = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(mem[0x20], cpu.X);
}

TEST_F(M6502Test, STXZPY) {
	cpu.X = 0x10;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::STX_ZPY;
	mem[0xFFFD] = 0x20;
	mem[0x0021] = 0x00;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x21], cpu.X);
}

TEST_F(M6502Test, STXAbs) {
	mem[0xFFFC] = CPU::STX_ABS;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0020] = 0x00;
	cpu.X = 0x10;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x0020], cpu.X);
}

TEST_F(M6502Test, STYZP) {
	mem[0xFFFC] = CPU::STY_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x0020] = 0x00;
	cpu.Y = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(mem[0x20], cpu.Y);
}

TEST_F(M6502Test, STYZPX) {
	cpu.Y = 0x10;
	cpu.X = 1;
	mem[0xFFFC] = CPU::STY_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x0021] = 0x00;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x21], cpu.Y);
}

TEST_F(M6502Test, STYAbs) {
	mem[0xFFFC] = CPU::STY_ABS;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0020] = 0x00;
	cpu.Y = 0x10;
	cpu.execute(mem, 4);
	EXPECT_EQ(mem[0x0020], cpu.Y);
}

TEST_F(M6502Test, JSR_RTS) {
	cpu.reset(0xFF00, mem);
	mem[0xFF00] = CPU::JSR;
	mem[0xFF01] = 0x00;
	mem[0xFF02] = 0x80;
	mem[0x8000] = CPU::RTS;
	mem[0xFF03] = CPU::LDA_IMM;
	mem[0xFF04] = 0x42;
	CPU copyCPU = cpu;

	cpu.execute(mem, 14);
	EXPECT_EQ(cpu.A, 0x42);
	EXPECT_EQ(cpu.PS, copyCPU.PS);
}

TEST_F(M6502Test, JMPAbs) {
	mem[0xFFFC] = CPU::JMP_ABS;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0x0020);
}

TEST_F(M6502Test, JMPInd) {
	mem[0xFFFC] = CPU::JMP_IND;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;

	mem[0x0020] = 0x00;
	mem[0x0021] = 0x80;

	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.PC, 0x8000);
}

TEST_F(M6502Test, TSXImp) {
	mem[0xFFFC] = CPU::TSX_IMP;
	cpu.SP = 0x20;
	cpu.X = 0x34;
	cpu.execute(mem, 2);

	EXPECT_EQ(cpu.X, cpu.SP);
	EXPECT_EQ(cpu.X, 0x20);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, TXSImp) {
	mem[0xFFFC] = CPU::TXS_IMP;
	cpu.X = 0x80;
	cpu.SP = 0;
	cpu.execute(mem, 2);

	EXPECT_EQ(0x80, cpu.SP);
}

TEST_F(M6502Test, PHA) {
	mem[0xFFFC] = CPU::PHA_IMP;
	cpu.A = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(mem[cpu.SPToAddress() + 1], cpu.A);
}

TEST_F(M6502Test, PHP) {
	mem[0xFFFC] = CPU::PHP_IMP;
	cpu.PS = 0xDF;
	cpu.execute(mem, 3);
	EXPECT_EQ(mem[cpu.SPToAddress() + 1], 0xDF);
	EXPECT_EQ(cpu.SP, 0xFE);
}

TEST_F(M6502Test, PLA) {
	cpu.reset(0xFF00, mem);
	mem[0xFF00] = CPU::PLA_IMP;
	cpu.A = 0x00;
	cpu.SP = 0xFE;
	mem[0x01FF] = 0x80;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, PLP) {
	mem[0xFFFC] = CPU::PLP_IMP;
	cpu.SP = 0xFE;
	cpu.PS = 0;
	mem[0x01FF] = 0xFF;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PS, 0xFF);
	EXPECT_EQ(cpu.Flags.C, true);
}

TEST_F(M6502Test, TAX) {
	mem[0xFFFC] = CPU::TAX_IMP;
	cpu.X = 0x00;
	cpu.A = 0x80;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, TXA) {
	mem[0xFFFC] = CPU::TXA_IMP;
	cpu.A = 0x00;
	cpu.X = 0x80;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, TAY) {
	mem[0xFFFC] = CPU::TAY_IMP;
	cpu.Y = 0x00;
	cpu.A = 0x80;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Y, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, TYA) {
	mem[0xFFFC] = CPU::TYA_IMP;
	cpu.A = 0x00;
	cpu.Y = 0x80;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, ANDImm) {
	mem[0xFFFC] = CPU::AND_IMM;
	mem[0xFFFD] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDZP) {
	mem[0xFFFC] = CPU::AND_ZP;
	mem[0xFFFD] = 0x80;
	mem[0x80] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDZPX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::AND_ZPX;
	mem[0xFFFD] = 0x80;
	mem[0x81] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDAbs) {
	mem[0xFFFC] = CPU::AND_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDAbsX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::AND_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDAbsY) {
	cpu.Y = 1;
	mem[0xFFFC] = CPU::AND_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDAbsXPageCross) {
	cpu.X = 0xFF;
	mem[0xFFFC] = CPU::AND_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080+0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDAbsYPageCross) {
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::AND_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080+0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDIndX) {
	cpu.A = 0x23;
	cpu.X = 1;
	mem[0xFFFC] = CPU::AND_INDX;
	mem[0xFFFD] = 0x80;
	mem[0x0081] = 0x00;
	mem[0x0082] = 0x20;
	mem[0x2000] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDIndY) {
	cpu.A = 0x23;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::AND_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2001] = 0x32;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ANDIndYPageCross) {
	cpu.A = 0x23;
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::AND_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2000+0xFF] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x22);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORImm) {
	mem[0xFFFC] = CPU::EOR_IMM;
	mem[0xFFFD] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORZP) {
	mem[0xFFFC] = CPU::EOR_ZP;
	mem[0xFFFD] = 0x80;
	mem[0x80] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORZPX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::EOR_ZPX;
	mem[0xFFFD] = 0x80;
	mem[0x81] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORAbs) {
	mem[0xFFFC] = CPU::EOR_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORAbsX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::EOR_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORAbsY) {
	cpu.Y = 1;
	mem[0xFFFC] = CPU::EOR_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORAbsXPageCross) {
	cpu.X = 0xFF;
	mem[0xFFFC] = CPU::EOR_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080 + 0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORAbsYPageCross) {
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::EOR_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080 + 0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORIndX) {
	cpu.A = 0x23;
	cpu.X = 1;
	mem[0xFFFC] = CPU::EOR_INDX;
	mem[0xFFFD] = 0x80;
	mem[0x0081] = 0x00;
	mem[0x0082] = 0x20;
	mem[0x2000] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORIndY) {
	cpu.A = 0x23;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::EOR_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2001] = 0x32;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, EORIndYPageCross) {
	cpu.A = 0x23;
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::EOR_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2000 + 0xFF] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x11);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAImm) {
	mem[0xFFFC] = CPU::ORA_IMM;
	mem[0xFFFD] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAZP) {
	mem[0xFFFC] = CPU::ORA_ZP;
	mem[0xFFFD] = 0x80;
	mem[0x80] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAZPX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::ORA_ZPX;
	mem[0xFFFD] = 0x80;
	mem[0x81] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAAbs) {
	mem[0xFFFC] = CPU::ORA_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAAbsX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::ORA_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAAbsY) {
	cpu.Y = 1;
	mem[0xFFFC] = CPU::ORA_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0081] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAAbsXPageCross) {
	cpu.X = 0xFF;
	mem[0xFFFC] = CPU::ORA_ABSX;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080 + 0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAAbsYPageCross) {
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::ORA_ABSY;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080 + 0xFF] = 0x32;
	cpu.A = 0x23;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAIndX) {
	cpu.A = 0x23;
	cpu.X = 1;
	mem[0xFFFC] = CPU::ORA_INDX;
	mem[0xFFFD] = 0x80;
	mem[0x0081] = 0x00;
	mem[0x0082] = 0x20;
	mem[0x2000] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAIndY) {
	cpu.A = 0x23;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::ORA_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2001] = 0x32;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ORAIndYPageCross) {
	cpu.A = 0x23;
	cpu.Y = 0xFF;
	mem[0xFFFC] = CPU::ORA_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2000 + 0xFF] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, BITZP) {
	cpu.Flags.V = 0;
	cpu.Flags.N = 1;
	cpu.A = 0x49;
	mem[0xFFFC] = CPU::BIT_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0x47;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, BITAbs) {
	cpu.A = 0x49;
	mem[0xFFFC] = CPU::BIT_ABS;
	mem[0xFFFD] = 0x20;
	mem[0xFFFE] = 0x00;
	mem[0x0020] = 0x47;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ADCImmCarryFlagSet) {
	cpu.Flags.C = 0;
	cpu.A = 0xFF;
	mem[0xFFFC] = CPU::ADC_IMM;
	mem[0xFFFD] = 0x01;
	// 0xFF+0x01+C=1 0000 0000
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ADCImmOverflowFlagSet) {
	cpu.Flags.C = 0;
	cpu.A = 0xFF;
	mem[0xFFFC] = CPU::ADC_IMM;
	mem[0xFFFD] = 0x01;
	// 0xFF+0x01+C=1 0000 0000
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ADCZp) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.Flags.V = 1;
	cpu.A = 0xFF;
	mem[0xFFFC] = CPU::ADC_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0;

	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, ADCZpX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.Flags.V = 1;
	cpu.A = 0xFF;
	cpu.X = 1;
	mem[0xFFFC] = CPU::ADC_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0;

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, ADCAbsAddZeroWithZero) {
	cpu.Flags.C = 0;
	cpu.A = 0;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 0x00;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, ADCAbsGetCarry) {
	cpu.Flags.C = 0;
	cpu.A = 0xFF;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 0);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, ADCAbsGetNegativeFlag) {
	cpu.Flags.C = 0;
	cpu.A = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = BYTE(-1);
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, BYTE(-1));
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, ADCAbsGetOverflowFlag) {
	// A=1000 0000 -128
	// Op=1111 1111 -1
	// Ans=(C=1)0111 1111 127
	cpu.Flags.C = 0;
	cpu.A = BYTE(-128);
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = BYTE(-1);
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 127);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, ADCAbsXGetOverflowFlag) {
	// A=1000 0000 -128
	// Op=1111 1111 -1
	// Ans=(C=1)0111 1111 127
	cpu.Flags.C = 0;
	cpu.X = 1;
	cpu.A = BYTE(-128);
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = BYTE(-1);
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 127);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, ADCAbsYGetOverflowFlag) {
	// A=1000 0000 -128
	// Op=1111 1111 -1
	// Ans=(C=1)0111 1111 127
	cpu.Flags.C = 0;
	cpu.Y = 1;
	cpu.A = BYTE(-128);
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::ADC_ABSY;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = BYTE(-1);
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 127);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, ADCIndX) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.V = 1;
	cpu.Flags.N = 1;
	cpu.A = 0x23;
	cpu.X = 1;
	mem[0xFFFC] = CPU::ADC_INDX;
	mem[0xFFFD] = 0x80;
	mem[0x0081] = 0x00;
	mem[0x0082] = 0x20;
	mem[0x2000] = 0x32;
	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0x55);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ADCIndY) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.V = 1;
	cpu.Flags.N = 1;
	cpu.A = 0x23;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::ADC_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2001] = 0x32;
	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, 0x55);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}
TEST_F(M6502Test, INCZP) {
	mem[0xFFFC] = CPU::INC_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0x34;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0x35);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, INCZPX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::INC_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0x34;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0x35);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, INCABS) {
	cpu.reset(0xFFFC, mem);
	mem[0xFFFC] = CPU::INC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 0x34;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x2000], 0x35);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, INCABSX) {
	cpu.X = 1;
	mem[0xFFFC] = CPU::INC_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = 0x34;
	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x2001], 0x35);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, INX) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 2);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, INY) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Y = 0x80;
	mem[0xFFFC] = CPU::INY_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Y, 0x81);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, DECZP) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::DEC_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0x34;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, DECZPX) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::DEC_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0x34;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, DECABS) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.reset(0xFFFC, mem);
	mem[0xFFFC] = CPU::DEC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 0x34;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x2000], 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, DECABSX) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::DEC_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = 0x34;
	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x2001], 0x33);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, DEX) {
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::DEX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, DEY) {
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Y = 0x81;
	mem[0xFFFC] = CPU::DEY_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Y, 0x80);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, SBCImmSubtractPositiveFromNegative) {
	cpu.Flags.C = 0;
	cpu.A = 0xFF;
	mem[0xFFFC] = CPU::SBC_IMM;
	mem[0xFFFD] = 0x1;

	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0xFD);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCImmGetCarry) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	//cpu.Flags.V = 1;
	cpu.A = 0;
	mem[0xFFFC] = CPU::SBC_IMM;
	mem[0xFFFD] = 0x1;

	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0xFE);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	//EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCImmGetSignedOVerflow) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 0;
	cpu.A = 0x6A;
	mem[0xFFFC] = CPU::SBC_IMM;
	mem[0xFFFD] = 0x83;

	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0xE7);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, SBCZPGetCarry) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 0;
	cpu.A = 0;
	mem[0xFFFC] = CPU::SBC_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 1;

	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.A, 0xFF);
	EXPECT_EQ(cpu.Flags.C, 1); 
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCZPX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 0;
	cpu.A = 0;
	cpu.X = 1;
	mem[0xFFFC] = CPU::SBC_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 1;

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, BYTE(-1));
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCAbsSubtractTwoNegativeNumbersAndGetOverflow) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.Flags.V = 0;
	cpu.A = BYTE(-128);
	mem[0xFFFC] = CPU::SBC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 0x1;

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 127);
	EXPECT_EQ(cpu.Flags.C, 0); //1????
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, SBCAbsSubtractOneFromZeroWithCarryAndGetMinusTwo) {
	cpu.Flags.C = false;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.Flags.V = 0;
	cpu.A = 0;
	mem[0xFFFC] = CPU::SBC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = 0x1;

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, BYTE(-2));
	EXPECT_EQ(cpu.Flags.C, 0); //1????
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCAbsSubtractAPositiveAndNegativeNumber) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.Flags.V = 0;
	cpu.A = 127;
	mem[0xFFFC] = CPU::SBC_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2000] = BYTE(-1);

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 128);
	EXPECT_EQ(cpu.Flags.C, 0); //correct
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 1);
}

TEST_F(M6502Test, SBCAbsXGetOverflow) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 0;
	cpu.A = 127;
	cpu.X = 1;
	mem[0xFFFC] = CPU::SBC_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = BYTE(-1);

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, 128);
	EXPECT_EQ(cpu.Flags.C, 1); //1???? 0???
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 1);
}
//TO DO: finish SBC tests and implementations

TEST_F(M6502Test, SBCAbsYSubtractOneFromZero) {
	cpu.reset(0xFFFC, mem);
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	cpu.A = 0;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::SBC_ABSY;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x20;
	mem[0x2001] = 1;

	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.A, BYTE(-1));
	EXPECT_EQ(cpu.Flags.C, 1); //should actually be 0???
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCIndXSubtractZeroFromZeroAndGetZero) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.Flags.V = 1;
	cpu.A = 0;
	cpu.X = 1;
	mem[0xFFFC] = CPU::SBC_INDX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0x80;
	mem[0x80] = 0x00;
	mem[0x81] = 0x20;
	mem[0x2000] = 0;

	cpu.execute(mem, 6);
	EXPECT_EQ(cpu.A, 0);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SBCIndYSubtractCarryFromZero) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Flags.V = 1;
	cpu.A = 0;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::SBC_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x00;
	mem[0x0081] = 0x20;
	mem[0x2001] = 0;

	cpu.execute(mem, 5);
	EXPECT_EQ(cpu.A, BYTE(-1));
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, CLC) {
	cpu.Flags.C = 1;
	mem[0xFFFC] = CPU::CLC_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CLD) {
	cpu.Flags.D = 1;
	mem[0xFFFC] = CPU::CLD_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.D, 0);
}

TEST_F(M6502Test, CLI) {
	cpu.Flags.I = 1;
	mem[0xFFFC] = CPU::CLI_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.I, 0);
}

TEST_F(M6502Test, CLV) {
	cpu.Flags.V = 1;
	mem[0xFFFC] = CPU::CLV_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.V, 0);
}

TEST_F(M6502Test, SEC) {
	cpu.Flags.C = 0;
	mem[0xFFFC] = CPU::SEC_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 1);
}

TEST_F(M6502Test, SED) {
	cpu.Flags.D = 0;
	mem[0xFFFC] = CPU::SED_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.D, 1);
}

TEST_F(M6502Test, SEI) {
	cpu.Flags.I = 0;
	mem[0xFFFC] = CPU::SEI_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.I, 1);
}

TEST_F(M6502Test, NoOperation) {
	mem[0xFFFC] = CPU::NOP_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFFFD);
}

TEST_F(M6502Test, BEQBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.Z = 0;
	mem[0xFF00] = CPU::BEQ_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BEQBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.Z = 1;
	mem[0xFF00] = CPU::BEQ_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);
	cpu.Flags.C = 1;
	mem[0xFF02 + 0x10] = CPU::CLC_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, BEQBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.Z = 1;
	mem[0xFFE0] = CPU::BEQ_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);
	cpu.Flags.C = 1;
	mem[0xFFE0] = CPU::CLC_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, BEQBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.Z = 1;
	mem[0xFEFD] = CPU::BEQ_REL;
	mem[0xFEFE] = 0x1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);
	cpu.Flags.C = 1;
	mem[0xFF00] = CPU::CLC_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, BCCBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.C = 1;
	mem[0xFF00] = CPU::BCC_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BCCBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.C = 0;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BCC_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BCCBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.C = 0;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BCC_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BCCBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.C = 0;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BCC_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);
	
	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BCSBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.C = 0;
	mem[0xFF00] = CPU::BCS_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BCSBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.C = 1;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BCS_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BCSBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.C = 1;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BCS_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BCSBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.C = 1;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BCS_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BMIBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.N = 0;
	mem[0xFF00] = CPU::BMI_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BMIBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.N = 1;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BMI_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BMIBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.N = 1;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BMI_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BMIBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.N = 1;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BMI_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BNEBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.Z = 1;
	mem[0xFF00] = CPU::BNE_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BNEBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.Z = 0;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BNE_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BNEBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.Z = 0;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BNE_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BNEBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.Z = 0;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BNE_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BPLBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.N = 1;
	mem[0xFF00] = CPU::BPL_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BPLBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.N = 0;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BPL_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BPLBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.N = 0;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BPL_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BPLBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.N = 0;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BPL_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVCBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.V = 1;
	mem[0xFF00] = CPU::BVC_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BVCBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.V = 0;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BVC_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVCBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.V = 0;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BVC_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVCBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.V = 0;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BVC_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVSBranchDoesNotSucceed) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.V = 0;
	mem[0xFF00] = CPU::BVS_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.PC, 0xFF02);
}

TEST_F(M6502Test, BVSBranchSucceeds) {
	cpu.reset(0xFF00, mem);
	cpu.Flags.V = 1;
	cpu.X = 0x8;
	mem[0xFF00] = CPU::BVS_REL;
	mem[0xFF01] = 0x10;
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFF02 + 0x10);

	mem[0xFF02 + 0x10] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVSBranchSucceedsToANewPage) {
	cpu.reset(0xFEFD, mem);
	cpu.Flags.V = 1;
	cpu.X = 0x8;
	mem[0xFEFD] = CPU::BVS_REL;
	mem[0xFEFE] = 1;
	cpu.execute(mem, 4);
	EXPECT_EQ(cpu.PC, 0xFF00);

	mem[0xFF00] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, BVSBranchSucceedsAndBrachesBackwards) {
	cpu.reset(0xFFE0, mem);
	cpu.Flags.V = 1;
	cpu.X = 0x8;
	mem[0xFFE0] = CPU::BVS_REL;
	mem[0xFFE1] = BYTE(-0x2);
	cpu.execute(mem, 3);
	EXPECT_EQ(cpu.PC, 0xFFE0);

	mem[0xFFE0] = CPU::INX_IMP;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.X, 0x9);
}

TEST_F(M6502Test, CMPImmSetZeroFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.A = 0x20;
	mem[0xFFFC] = CPU::CMP_IMM;
	mem[0xFFFD] = 0x20;
	cpu.execute(mem, 2);

	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.C, 1);
}

TEST_F(M6502Test, CMPZPSetCarryFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.A = 0x21;
	mem[0xFFFC] = CPU::CMP_ZP;
	mem[0xFFFD] = 0x80;
	mem[0x80] = 0x20;
	cpu.execute(mem, 3);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.C, 1);
}

TEST_F(M6502Test, CMPZPXDoesNotSetCarryFlag) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	cpu.X = 1;
	mem[0xFFFC] = CPU::CMP_ZPX;
	mem[0xFFFD] = 0x80;
	mem[0x81] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CMPAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	mem[0xFFFC] = CPU::CMP_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CMPAbsX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	cpu.X = 1;
	mem[0xFFFC] = CPU::CMP_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CMPAbsY) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::CMP_ABSY;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CMPIndX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	cpu.X = 1;
	mem[0xFFFC] = CPU::CMP_INDX;
	mem[0xFFFD] = 0x80;
	mem[0x0081] = 0x32;
	mem[0x0082] = 0x00;
	mem[0x0032] = 0x20;
	cpu.execute(mem, 6);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CMPIndY) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.A = 0x19;
	cpu.Y = 1;
	mem[0xFFFC] = CPU::CMP_INDY;
	mem[0xFFFD] = 0x80;
	mem[0x0080] = 0x40;
	mem[0x0081] = 0x00;
	mem[0x0041] = 0x20;
	cpu.execute(mem, 5);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPXImm) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.X = 0x19;
	mem[0xFFFC] = CPU::CPX_IMM;
	mem[0xFFFD] = 0x20;
	cpu.execute(mem, 2);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPXZP) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.X = 0x19;
	mem[0xFFFC] = CPU::CPX_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x0020] = 0x80;
	cpu.execute(mem, 3);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPXAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.X = 0x19;
	mem[0xFFFC] = CPU::CPX_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPYImm) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Y = 0x19;
	mem[0xFFFC] = CPU::CPY_IMM;
	mem[0xFFFD] = 0x20;
	cpu.execute(mem, 2);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPYZP) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Y = 0x19;
	mem[0xFFFC] = CPU::CPY_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x0020] = 0x80;
	cpu.execute(mem, 3);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, CPYAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.Y = 0x19;
	mem[0xFFFC] = CPU::CPY_ABS;
	mem[0xFFFD] = 0x80;
	mem[0xFFFE] = 0x00;
	mem[0x0080] = 0x20;
	cpu.execute(mem, 4);

	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.C, 0);
}

TEST_F(M6502Test, ASLAccSetCarryFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::ASL_ACC;
	cpu.A = 0b10001100;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0b00011000);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ASLZPSetNegativeFlag) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	mem[0xFFFC] = CPU::ASL_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0b01001000;

	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0b10010000);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, ASLZPXSetZeroFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::ASL_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0b10000000;

	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0b00000000);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ASLAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	mem[0xFFFC] = CPU::ASL_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0b01001000;

	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8000], 0b10010000);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

TEST_F(M6502Test, ASLAbsX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 0;
	cpu.X = 1;
	mem[0xFFFC] = CPU::ASL_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0b01001000;

	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x8001], 0b10010000);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
}

//-----------
TEST_F(M6502Test, LSRAccSetCarryFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::LSR_ACC;
	cpu.A = 0b10001101;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0b01000110);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LSRZP) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::LSR_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0b01001000;

	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0b00100100);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LSRZPXSetZeroFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 0;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::LSR_ZPX;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0b00000001;

	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0b00000000);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LSRAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::LSR_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0b01001000;

	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8000], 0b00100100);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, LSRAbsX) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	cpu.X = 1;
	mem[0xFFFC] = CPU::LSR_ABSX;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0b01001000;

	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x8001], 0b00100100);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ROLAccSetBit0AndSetCarryFlag) {
	cpu.Flags.C = 1;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::ROL_ACC;
	cpu.A = 0b10001000;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0b00010001);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, ROLZPSetNegativeFlagAndSetBit0) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROL_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0b01000100;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0b10001001);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

TEST_F(M6502Test, ROLZPXSetZeroFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.N = 1;
	cpu.Flags.Z = 0;
	mem[0xFFFC] = CPU::ROL_ZPX;
	cpu.X = 1;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0b10000000;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0x00);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.Z, 1);
}

TEST_F(M6502Test, ROLAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROL_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0b01000100;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8000], 0b10001001);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

TEST_F(M6502Test, ROLAbsX) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROL_ABSX;
	cpu.X = 1;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0b01000100;
	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x8001], 0b10001001);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

//--------
TEST_F(M6502Test, RORAccSetCarryFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.Z = 1;
	cpu.Flags.N = 1;
	mem[0xFFFC] = CPU::ROR_ACC;
	cpu.A = 0b10000001;
	cpu.execute(mem, 2);
	EXPECT_EQ(cpu.A, 0b01000000);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
	EXPECT_EQ(cpu.Flags.N, 0);
}

TEST_F(M6502Test, RORZPSetBit7) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROR_ZP;
	mem[0xFFFD] = 0x20;
	mem[0x20] = 0b01000100;
	cpu.execute(mem, 5);
	EXPECT_EQ(mem[0x20], 0b10100010);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

TEST_F(M6502Test, RORZPXSetZeroFlag) {
	cpu.Flags.C = 0;
	cpu.Flags.N = 1;
	cpu.Flags.Z = 0;
	mem[0xFFFC] = CPU::ROR_ZPX;
	cpu.X = 1;
	mem[0xFFFD] = 0x20;
	mem[0x21] = 0b00000001;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x21], 0x00);
	EXPECT_EQ(cpu.Flags.C, 1);
	EXPECT_EQ(cpu.Flags.N, 0);
	EXPECT_EQ(cpu.Flags.Z, 1);
}

TEST_F(M6502Test, RORAbs) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROR_ABS;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8000] = 0b01000100;
	cpu.execute(mem, 6);
	EXPECT_EQ(mem[0x8000], 0b10100010);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

TEST_F(M6502Test, RORAbsX) {
	cpu.Flags.C = 1;
	cpu.Flags.N = 0;
	cpu.Flags.Z = 1;
	mem[0xFFFC] = CPU::ROR_ABSX;
	cpu.X = 1;
	mem[0xFFFD] = 0x00;
	mem[0xFFFE] = 0x80;
	mem[0x8001] = 0b01000100;
	cpu.execute(mem, 7);
	EXPECT_EQ(mem[0x8001], 0b10100010);
	EXPECT_EQ(cpu.Flags.C, 0);
	EXPECT_EQ(cpu.Flags.N, 1);
	EXPECT_EQ(cpu.Flags.Z, 0);
}

TEST_F(M6502Test, BRK) {
	cpu.Flags.B = 0;
	mem[0xFFFC] = CPU::BRK_IMP;
	mem[0xFFFE] = 0x00;
	mem[0xFFFF] = 0x50;
	CPU copyCPU = cpu;

	cpu.execute(mem, 7);
	EXPECT_EQ(cpu.PC, 0x5000);
	EXPECT_EQ(cpu.Flags.B, 1);
	EXPECT_EQ(cpu.SP, copyCPU.SP - 3);
	EXPECT_EQ(mem[(0x100|copyCPU.SP)-0], 0xFF);
	EXPECT_EQ(mem[(0x100|copyCPU.SP)-1], 0xFD);
	EXPECT_EQ(mem[(0x100|copyCPU.SP)-2], copyCPU.PS);
}

TEST_F(M6502Test, RTI) {
	cpu.Flags.B = 1;
	cpu.reset(0xFF00, mem);
	mem[0xFF00] = CPU::BRK_IMP;
	mem[0xFFFE] = 0x00;
	mem[0xFFFF] = 0x80;
	mem[0x8000] = CPU::RTI_IMP;

	CPU copyCPU = cpu;
	cpu.execute(mem, 7+6);
	EXPECT_EQ(cpu.PS, copyCPU.PS);
	EXPECT_EQ(cpu.SP, copyCPU.SP);
	EXPECT_EQ(cpu.PC, 0xFF01); //??????
}