#include "routines.h"

void install_routines(void)
{
	for (unsigned i = 0x0000; i <= 0x0005; ++i)
		native[i] = j_0000;
	for (unsigned i = 0x0008; i <= 0x000A; ++i)
		native[i] = j_0008;
	for (unsigned i = 0x000C; i <= 0x000C; ++i)
		native[i] = j_000c;
	for (unsigned i = 0x000D; i <= 0x000D; ++i)
		native[i] = j_000d;
	for (unsigned i = 0x0010; i <= 0x0017; ++i)
		native[i] = j_0010;
	for (unsigned i = 0x0018; i <= 0x001F; ++i)
		native[i] = j_0018;
	for (unsigned i = 0x0020; i <= 0x0027; ++i)
		native[i] = j_0020;
	for (unsigned i = 0x0028; i <= 0x002E; ++i)
		native[i] = j_0028;
	for (unsigned i = 0x0030; i <= 0x0035; ++i)
		native[i] = j_0030;
	for (unsigned i = 0x0038; i <= 0x003F; ++i)
		native[i] = j_0038;
	for (unsigned i = 0x0042; i <= 0x0050; ++i)
		native[i] = j_0042;
	for (unsigned i = 0x0051; i <= 0x0064; ++i)
		native[i] = j_0051;
	for (unsigned i = 0x0065; i <= 0x0065; ++i)
		native[i] = j_0065;
	for (unsigned i = 0x008D; i <= 0x01DB; ++i)
		native[i] = j_008d;
	for (unsigned i = 0x01DC; i <= 0x0218; ++i)
		native[i] = j_01dc;
	for (unsigned i = 0x0221; i <= 0x0228; ++i)
		native[i] = j_0221;
	for (unsigned i = 0x022A; i <= 0x0246; ++i)
		native[i] = j_022a;
	for (unsigned i = 0x025B; i <= 0x025C; ++i)
		native[i] = j_025b;
	for (unsigned i = 0x025D; i <= 0x0262; ++i)
		native[i] = j_025d;
	for (unsigned i = 0x0263; i <= 0x0266; ++i)
		native[i] = j_0263;
	for (unsigned i = 0x0267; i <= 0x02AC; ++i)
		native[i] = j_0267;
	for (unsigned i = 0x02AD; i <= 0x02DE; ++i)
		native[i] = j_02ad;
	for (unsigned i = 0x02DF; i <= 0x02FC; ++i)
		native[i] = j_02df;
	for (unsigned i = 0x02FD; i <= 0x0368; ++i)
		native[i] = j_02fd;
	for (unsigned i = 0x0369; i <= 0x0375; ++i)
		native[i] = j_0369;
	for (unsigned i = 0x0376; i <= 0x0382; ++i)
		native[i] = j_0376;
	for (unsigned i = 0x0383; i <= 0x038F; ++i)
		native[i] = j_0383;
	for (unsigned i = 0x0390; i <= 0x039C; ++i)
		native[i] = j_0390;
	for (unsigned i = 0x039D; i <= 0x03C7; ++i)
		native[i] = j_039d;
	for (unsigned i = 0x03C8; i <= 0x03CB; ++i)
		native[i] = j_03c8;
	for (unsigned i = 0x03D4; i <= 0x03D7; ++i)
		native[i] = j_03d4;
	for (unsigned i = 0x03DC; i <= 0x03FD; ++i)
		native[i] = j_03dc;
	for (unsigned i = 0x03FE; i <= 0x0412; ++i)
		native[i] = j_03fe;
	for (unsigned i = 0x0413; i <= 0x0416; ++i)
		native[i] = j_0413;
	for (unsigned i = 0x045F; i <= 0x0470; ++i)
		native[i] = j_045f;
	for (unsigned i = 0x0471; i <= 0x047E; ++i)
		native[i] = j_0471;
	for (unsigned i = 0x047F; i <= 0x0484; ++i)
		native[i] = j_047f;
	for (unsigned i = 0x0485; i <= 0x048A; ++i)
		native[i] = j_0485;
	for (unsigned i = 0x048B; i <= 0x0498; ++i)
		native[i] = j_048b;
	for (unsigned i = 0x0499; i <= 0x049E; ++i)
		native[i] = j_0499;
	for (unsigned i = 0x049F; i <= 0x04A4; ++i)
		native[i] = j_049f;
	for (unsigned i = 0x04A5; i <= 0x04B2; ++i)
		native[i] = j_04a5;
	for (unsigned i = 0x04B3; i <= 0x04B8; ++i)
		native[i] = j_04b3;
	for (unsigned i = 0x04B9; i <= 0x04BE; ++i)
		native[i] = j_04b9;
	for (unsigned i = 0x04BF; i <= 0x04CC; ++i)
		native[i] = j_04bf;
	for (unsigned i = 0x04CD; i <= 0x04D2; ++i)
		native[i] = j_04cd;
	for (unsigned i = 0x04D3; i <= 0x04D5; ++i)
		native[i] = j_04d3;
	for (unsigned i = 0x04D8; i <= 0x04DD; ++i)
		native[i] = j_04d8;
	for (unsigned i = 0x04E0; i <= 0x0504; ++i)
		native[i] = j_04e0;
	for (unsigned i = 0x0506; i <= 0x051B; ++i)
		native[i] = j_0506;
	for (unsigned i = 0x051C; i <= 0x0521; ++i)
		native[i] = j_051c;
	for (unsigned i = 0x0524; i <= 0x0529; ++i)
		native[i] = j_0524;
	for (unsigned i = 0x052C; i <= 0x054A; ++i)
		native[i] = j_052c;
	for (unsigned i = 0x054B; i <= 0x0553; ++i)
		native[i] = j_054b;
	for (unsigned i = 0x0556; i <= 0x055E; ++i)
		native[i] = j_0556;
	for (unsigned i = 0x0561; i <= 0x0569; ++i)
		native[i] = j_0561;
	for (unsigned i = 0x056C; i <= 0x0579; ++i)
		native[i] = j_056c;
	for (unsigned i = 0x057C; i <= 0x057F; ++i)
		native[i] = j_057c;
	for (unsigned i = 0x0580; i <= 0x0584; ++i)
		native[i] = j_0580;
	for (unsigned i = 0x0585; i <= 0x058A; ++i)
		native[i] = j_0585;
	for (unsigned i = 0x058E; i <= 0x0592; ++i)
		native[i] = j_058e;
	for (unsigned i = 0x0593; i <= 0x05A4; ++i)
		native[i] = j_0593;
	for (unsigned i = 0x05A5; i <= 0x05BE; ++i)
		native[i] = j_05a5;
	for (unsigned i = 0x05BF; i <= 0x05E4; ++i)
		native[i] = j_05bf;
	for (unsigned i = 0x05E5; i <= 0x05E8; ++i)
		native[i] = j_05e5;
	for (unsigned i = 0x05F3; i <= 0x061A; ++i)
		native[i] = j_05f3;
	for (unsigned i = 0x061B; i <= 0x0673; ++i)
		native[i] = j_061b;
	for (unsigned i = 0x0674; i <= 0x069F; ++i)
		native[i] = j_0674;
	for (unsigned i = 0x06A3; i <= 0x06A7; ++i)
		native[i] = j_06a3;
	for (unsigned i = 0x06A8; i <= 0x06BD; ++i)
		native[i] = j_06a8;
	for (unsigned i = 0x06BE; i <= 0x06C1; ++i)
		native[i] = j_06be;
	for (unsigned i = 0x070E; i <= 0x0795; ++i)
		native[i] = j_070e;
	for (unsigned i = 0x0814; i <= 0x0839; ++i)
		native[i] = j_0814;
	for (unsigned i = 0x083A; i <= 0x0842; ++i)
		native[i] = j_083a;
	for (unsigned i = 0x0879; i <= 0x0892; ++i)
		native[i] = j_0879;
	for (unsigned i = 0x0894; i <= 0x0898; ++i)
		native[i] = j_0894;
	for (unsigned i = 0x0899; i <= 0x08CA; ++i)
		native[i] = j_0899;
	for (unsigned i = 0x08CD; i <= 0x08EA; ++i)
		native[i] = j_08cd;
	for (unsigned i = 0x08EB; i <= 0x090C; ++i)
		native[i] = j_08eb;
	for (unsigned i = 0x090D; i <= 0x093F; ++i)
		native[i] = j_090d;
	for (unsigned i = 0x0940; i <= 0x0971; ++i)
		native[i] = j_0940;
	for (unsigned i = 0x0972; i <= 0x0987; ++i)
		native[i] = j_0972;
	for (unsigned i = 0x0988; i <= 0x09CF; ++i)
		native[i] = j_0988;
	for (unsigned i = 0x09D2; i <= 0x09D7; ++i)
		native[i] = j_09d2;
	for (unsigned i = 0x09D8; i <= 0x09E7; ++i)
		native[i] = j_09d8;
	for (unsigned i = 0x09E8; i <= 0x09E8; ++i)
		native[i] = j_09e8;
	for (unsigned i = 0x09EA; i <= 0x09FD; ++i)
		native[i] = j_09ea;
	for (unsigned i = 0x09FE; i <= 0x0A00; ++i)
		native[i] = j_09fe;
	for (unsigned i = 0x0A02; i <= 0x0A02; ++i)
		native[i] = j_0a02;
	for (unsigned i = 0x0A04; i <= 0x0A04; ++i)
		native[i] = j_0a04;
	for (unsigned i = 0x0A06; i <= 0x0A06; ++i)
		native[i] = j_0a06;
	for (unsigned i = 0x0A08; i <= 0x0A08; ++i)
		native[i] = j_0a08;
	for (unsigned i = 0x0A0A; i <= 0x0A0A; ++i)
		native[i] = j_0a0a;
	for (unsigned i = 0x0A0C; i <= 0x0A0C; ++i)
		native[i] = j_0a0c;
	for (unsigned i = 0x0A0E; i <= 0x0A2B; ++i)
		native[i] = j_0a0e;
	for (unsigned i = 0x0A2C; i <= 0x0A42; ++i)
		native[i] = j_0a2c;
	for (unsigned i = 0x0A44; i <= 0x0A44; ++i)
		native[i] = j_0a44;
	for (unsigned i = 0x0A6F; i <= 0x0A7B; ++i)
		native[i] = j_0a6f;
	for (unsigned i = 0x0A7C; i <= 0x0A9F; ++i)
		native[i] = j_0a7c;
	for (unsigned i = 0x0AA0; i <= 0x0AA0; ++i)
		native[i] = j_0aa0;
	for (unsigned i = 0x0AA3; i <= 0x0AA3; ++i)
		native[i] = j_0aa3;
	for (unsigned i = 0x0AA6; i <= 0x0AC2; ++i)
		native[i] = j_0aa6;
	for (unsigned i = 0x0AC3; i <= 0x0BD5; ++i)
		native[i] = j_0ac3;
	for (unsigned i = 0x0BD6; i <= 0x0C0C; ++i)
		native[i] = j_0bd6;
	for (unsigned i = 0x0C0D; i <= 0x0C41; ++i)
		native[i] = j_0c0d;
	for (unsigned i = 0x0C42; i <= 0x0E22; ++i)
		native[i] = j_0c42;
	for (unsigned i = 0x0E23; i <= 0x0E35; ++i)
		native[i] = j_0e23;
	for (unsigned i = 0x0E36; i <= 0x0E6B; ++i)
		native[i] = j_0e36;
	for (unsigned i = 0x0E6C; i <= 0x0EAC; ++i)
		native[i] = j_0e6c;
	for (unsigned i = 0x0EAD; i <= 0x0EFC; ++i)
		native[i] = j_0ead;
	for (unsigned i = 0x1000; i <= 0x1001; ++i)
		native[i] = j_1000;
	for (unsigned i = 0x1004; i <= 0x100A; ++i)
		native[i] = j_1004;
	for (unsigned i = 0x100B; i <= 0x1016; ++i)
		native[i] = j_100b;
	for (unsigned i = 0x1017; i <= 0x1065; ++i)
		native[i] = j_1017;
	for (unsigned i = 0x1066; i <= 0x1093; ++i)
		native[i] = j_1066;
	for (unsigned i = 0x1094; i <= 0x1097; ++i)
		native[i] = j_1094;
	for (unsigned i = 0x109E; i <= 0x10A1; ++i)
		native[i] = j_109e;
	for (unsigned i = 0x10A8; i <= 0x10AB; ++i)
		native[i] = j_10a8;
	for (unsigned i = 0x10B4; i <= 0x10B7; ++i)
		native[i] = j_10b4;
	for (unsigned i = 0x10C0; i <= 0x10D1; ++i)
		native[i] = j_10c0;
	for (unsigned i = 0x10D2; i <= 0x10FE; ++i)
		native[i] = j_10d2;
	for (unsigned i = 0x1101; i <= 0x1117; ++i)
		native[i] = j_1101;
	for (unsigned i = 0x1118; i <= 0x1129; ++i)
		native[i] = j_1118;
	for (unsigned i = 0x112A; i <= 0x1159; ++i)
		native[i] = j_112a;
	for (unsigned i = 0x115C; i <= 0x116D; ++i)
		native[i] = j_115c;
	for (unsigned i = 0x116E; i <= 0x118E; ++i)
		native[i] = j_116e;
	for (unsigned i = 0x118F; i <= 0x11C6; ++i)
		native[i] = j_118f;
	for (unsigned i = 0x11C9; i <= 0x11DA; ++i)
		native[i] = j_11c9;
	for (unsigned i = 0x11DB; i <= 0x11FB; ++i)
		native[i] = j_11db;
	for (unsigned i = 0x11FC; i <= 0x1232; ++i)
		native[i] = j_11fc;
	for (unsigned i = 0x1235; i <= 0x1238; ++i)
		native[i] = j_1235;
	for (unsigned i = 0x123F; i <= 0x126E; ++i)
		native[i] = j_123f;
	for (unsigned i = 0x1272; i <= 0x1276; ++i)
		native[i] = j_1272;
	for (unsigned i = 0x1277; i <= 0x1290; ++i)
		native[i] = j_1277;
	for (unsigned i = 0x1291; i <= 0x1294; ++i)
		native[i] = j_1291;
	for (unsigned i = 0x12B7; i <= 0x12CA; ++i)
		native[i] = j_12b7;
	for (unsigned i = 0x12CB; i <= 0x12D3; ++i)
		native[i] = j_12cb;
	for (unsigned i = 0x12D6; i <= 0x12F8; ++i)
		native[i] = j_12d6;
	for (unsigned i = 0x12F9; i <= 0x1303; ++i)
		native[i] = j_12f9;
	for (unsigned i = 0x1306; i <= 0x130B; ++i)
		native[i] = j_1306;
	for (unsigned i = 0x130E; i <= 0x1313; ++i)
		native[i] = j_130e;
	for (unsigned i = 0x1316; i <= 0x131B; ++i)
		native[i] = j_1316;
	for (unsigned i = 0x131E; i <= 0x1323; ++i)
		native[i] = j_131e;
	for (unsigned i = 0x1326; i <= 0x132B; ++i)
		native[i] = j_1326;
	for (unsigned i = 0x132E; i <= 0x1333; ++i)
		native[i] = j_132e;
	for (unsigned i = 0x1336; i <= 0x133B; ++i)
		native[i] = j_1336;
	for (unsigned i = 0x133E; i <= 0x1343; ++i)
		native[i] = j_133e;
	for (unsigned i = 0x1346; i <= 0x1350; ++i)
		native[i] = j_1346;
	for (unsigned i = 0x1353; i <= 0x1375; ++i)
		native[i] = j_1353;
	for (unsigned i = 0x1376; i <= 0x13DC; ++i)
		native[i] = j_1376;
	for (unsigned i = 0x13DD; i <= 0x141E; ++i)
		native[i] = j_13dd;
	for (unsigned i = 0x141F; i <= 0x148D; ++i)
		native[i] = j_141f;
	for (unsigned i = 0x1490; i <= 0x14FB; ++i)
		native[i] = j_1490;
	for (unsigned i = 0x14FE; i <= 0x1513; ++i)
		native[i] = j_14fe;
	for (unsigned i = 0x151C; i <= 0x1548; ++i)
		native[i] = j_151c;
	for (unsigned i = 0x154B; i <= 0x15B1; ++i)
		native[i] = j_154b;
	for (unsigned i = 0x15B4; i <= 0x15E5; ++i)
		native[i] = j_15b4;
	for (unsigned i = 0x15E6; i <= 0x162C; ++i)
		native[i] = j_15e6;
	for (unsigned i = 0x162D; i <= 0x1651; ++i)
		native[i] = j_162d;
	for (unsigned i = 0x1652; i <= 0x168B; ++i)
		native[i] = j_1652;
	for (unsigned i = 0x168C; i <= 0x16B0; ++i)
		native[i] = j_168c;
	for (unsigned i = 0x16B1; i <= 0x16D5; ++i)
		native[i] = j_16b1;
	for (unsigned i = 0x16D6; i <= 0x16F5; ++i)
		native[i] = j_16d6;
	for (unsigned i = 0x16F7; i <= 0x171B; ++i)
		native[i] = j_16f7;
	for (unsigned i = 0x171D; i <= 0x1762; ++i)
		native[i] = j_171d;
	for (unsigned i = 0x1763; i <= 0x1788; ++i)
		native[i] = j_1763;
	for (unsigned i = 0x1789; i <= 0x1803; ++i)
		native[i] = j_1789;
	for (unsigned i = 0x1806; i <= 0x18E2; ++i)
		native[i] = j_1806;
	for (unsigned i = 0x18E4; i <= 0x194D; ++i)
		native[i] = j_18e4;
	for (unsigned i = 0x1950; i <= 0x1984; ++i)
		native[i] = j_1950;
	for (unsigned i = 0x1985; i <= 0x1A18; ++i)
		native[i] = j_1985;
	for (unsigned i = 0x1A19; i <= 0x1A67; ++i)
		native[i] = j_1a19;
	for (unsigned i = 0x1A6A; i <= 0x1A6F; ++i)
		native[i] = j_1a6a;
	for (unsigned i = 0x1A70; i <= 0x1AC8; ++i)
		native[i] = j_1a70;
	for (unsigned i = 0x1AC9; i <= 0x1AD6; ++i)
		native[i] = j_1ac9;
	for (unsigned i = 0x1AD9; i <= 0x1AE5; ++i)
		native[i] = j_1ad9;
	for (unsigned i = 0x1AE8; i <= 0x1AF5; ++i)
		native[i] = j_1ae8;
	for (unsigned i = 0x1AF8; i <= 0x1B05; ++i)
		native[i] = j_1af8;
	for (unsigned i = 0x1B08; i <= 0x1B35; ++i)
		native[i] = j_1b08;
	for (unsigned i = 0x1B36; i <= 0x1BD7; ++i)
		native[i] = j_1b36;
	for (unsigned i = 0x1BD8; i <= 0x1C4A; ++i)
		native[i] = j_1bd8;
	for (unsigned i = 0x1C4B; i <= 0x1CAE; ++i)
		native[i] = j_1c4b;
	for (unsigned i = 0x1CAF; i <= 0x1D21; ++i)
		native[i] = j_1caf;
	for (unsigned i = 0x1D22; i <= 0x1D85; ++i)
		native[i] = j_1d22;
	for (unsigned i = 0x1D86; i <= 0x1DF8; ++i)
		native[i] = j_1d86;
	for (unsigned i = 0x1DF9; i <= 0x1E5C; ++i)
		native[i] = j_1df9;
	for (unsigned i = 0x1E5D; i <= 0x1ECF; ++i)
		native[i] = j_1e5d;
	for (unsigned i = 0x1ED0; i <= 0x1EFD; ++i)
		native[i] = j_1ed0;
	for (unsigned i = 0x1EFE; i <= 0x1F24; ++i)
		native[i] = j_1efe;
	for (unsigned i = 0x1F25; i <= 0x1F2B; ++i)
		native[i] = j_1f25;
	for (unsigned i = 0x1F2E; i <= 0x1F4B; ++i)
		native[i] = j_1f2e;
	for (unsigned i = 0x1F4C; i <= 0x1F52; ++i)
		native[i] = j_1f4c;
	for (unsigned i = 0x1F55; i <= 0x1F72; ++i)
		native[i] = j_1f55;
	for (unsigned i = 0x1F73; i <= 0x1F79; ++i)
		native[i] = j_1f73;
	for (unsigned i = 0x1F7C; i <= 0x1F99; ++i)
		native[i] = j_1f7c;
	for (unsigned i = 0x2000; i <= 0x200E; ++i)
		native[i] = j_2000;
	for (unsigned i = 0x200F; i <= 0x2017; ++i)
		native[i] = j_200f;
	for (unsigned i = 0x2018; i <= 0x202C; ++i)
		native[i] = j_2018;
	for (unsigned i = 0x202D; i <= 0x2051; ++i)
		native[i] = j_202d;
	for (unsigned i = 0x2052; i <= 0x2059; ++i)
		native[i] = j_2052;
	for (unsigned i = 0x205A; i <= 0x2068; ++i)
		native[i] = j_205a;
	for (unsigned i = 0x2069; i <= 0x2085; ++i)
		native[i] = j_2069;
	for (unsigned i = 0x2086; i <= 0x208B; ++i)
		native[i] = j_2086;
	for (unsigned i = 0x208C; i <= 0x20A8; ++i)
		native[i] = j_208c;
	for (unsigned i = 0x20A9; i <= 0x20AE; ++i)
		native[i] = j_20a9;
	for (unsigned i = 0x20AF; i <= 0x20D0; ++i)
		native[i] = j_20af;
	for (unsigned i = 0x20D1; i <= 0x20D6; ++i)
		native[i] = j_20d1;
	for (unsigned i = 0x20D7; i <= 0x2107; ++i)
		native[i] = j_20d7;
	for (unsigned i = 0x2108; i <= 0x210B; ++i)
		native[i] = j_2108;
	for (unsigned i = 0x211A; i <= 0x2128; ++i)
		native[i] = j_211a;
	for (unsigned i = 0x212B; i <= 0x212F; ++i)
		native[i] = j_212b;
	for (unsigned i = 0x2130; i <= 0x2133; ++i)
		native[i] = j_2130;
	for (unsigned i = 0x2136; i <= 0x213F; ++i)
		native[i] = j_2136;
	for (unsigned i = 0x2140; i <= 0x2148; ++i)
		native[i] = j_2140;
	for (unsigned i = 0x214B; i <= 0x216D; ++i)
		native[i] = j_214b;
	for (unsigned i = 0x2170; i <= 0x2178; ++i)
		native[i] = j_2170;
	for (unsigned i = 0x217B; i <= 0x2183; ++i)
		native[i] = j_217b;
	for (unsigned i = 0x2186; i <= 0x219D; ++i)
		native[i] = j_2186;
	for (unsigned i = 0x219E; i <= 0x21A5; ++i)
		native[i] = j_219e;
	for (unsigned i = 0x21C2; i <= 0x21DF; ++i)
		native[i] = j_21c2;
	for (unsigned i = 0x21E1; i <= 0x21ED; ++i)
		native[i] = j_21e1;
	for (unsigned i = 0x21F0; i <= 0x21F4; ++i)
		native[i] = j_21f0;
	for (unsigned i = 0x21F5; i <= 0x220A; ++i)
		native[i] = j_21f5;
	for (unsigned i = 0x220C; i <= 0x221C; ++i)
		native[i] = j_220c;
	for (unsigned i = 0x221E; i <= 0x2235; ++i)
		native[i] = j_221e;
	for (unsigned i = 0x2237; i <= 0x2243; ++i)
		native[i] = j_2237;
	for (unsigned i = 0x2244; i <= 0x225B; ++i)
		native[i] = j_2244;
	for (unsigned i = 0x225D; i <= 0x2268; ++i)
		native[i] = j_225d;
	for (unsigned i = 0x226A; i <= 0x2283; ++i)
		native[i] = j_226a;
	for (unsigned i = 0x2286; i <= 0x228A; ++i)
		native[i] = j_2286;
	for (unsigned i = 0x228D; i <= 0x2296; ++i)
		native[i] = j_228d;
	for (unsigned i = 0x2297; i <= 0x229A; ++i)
		native[i] = j_2297;
	for (unsigned i = 0x22A7; i <= 0x22B6; ++i)
		native[i] = j_22a7;
	for (unsigned i = 0x22B9; i <= 0x22BD; ++i)
		native[i] = j_22b9;
	for (unsigned i = 0x22BE; i <= 0x22DB; ++i)
		native[i] = j_22be;
	for (unsigned i = 0x22DD; i <= 0x22E2; ++i)
		native[i] = j_22dd;
	for (unsigned i = 0x22E4; i <= 0x22F2; ++i)
		native[i] = j_22e4;
	for (unsigned i = 0x22F5; i <= 0x22FC; ++i)
		native[i] = j_22f5;
	for (unsigned i = 0x22FE; i <= 0x230A; ++i)
		native[i] = j_22fe;
	for (unsigned i = 0x230B; i <= 0x234A; ++i)
		native[i] = j_230b;
	for (unsigned i = 0x234B; i <= 0x238C; ++i)
		native[i] = j_234b;
	for (unsigned i = 0x238D; i <= 0x23A7; ++i)
		native[i] = j_238d;
	for (unsigned i = 0x23E8; i <= 0x23EC; ++i)
		native[i] = j_23e8;
	for (unsigned i = 0x23ED; i <= 0x23EE; ++i)
		native[i] = j_23ed;
	for (unsigned i = 0x23F3; i <= 0x23FF; ++i)
		native[i] = j_23f3;
	for (unsigned i = 0x2400; i <= 0x240C; ++i)
		native[i] = j_2400;
	for (unsigned i = 0x240D; i <= 0x2418; ++i)
		native[i] = j_240d;
	for (unsigned i = 0x2419; i <= 0x2445; ++i)
		native[i] = j_2419;
	for (unsigned i = 0x2448; i <= 0x2486; ++i)
		native[i] = j_2448;
	for (unsigned i = 0x2487; i <= 0x24C8; ++i)
		native[i] = j_2487;
	for (unsigned i = 0x24C9; i <= 0x24D6; ++i)
		native[i] = j_24c9;
	for (unsigned i = 0x24D7; i <= 0x253C; ++i)
		native[i] = j_24d7;
	for (unsigned i = 0x253D; i <= 0x2674; ++i)
		native[i] = j_253d;
	for (unsigned i = 0x2675; i <= 0x267B; ++i)
		native[i] = j_2675;
	for (unsigned i = 0x267E; i <= 0x268A; ++i)
		native[i] = j_267e;
	for (unsigned i = 0x268B; i <= 0x2697; ++i)
		native[i] = j_268b;
	for (unsigned i = 0x2698; i <= 0x26A1; ++i)
		native[i] = j_2698;
	for (unsigned i = 0x26A2; i <= 0x26B1; ++i)
		native[i] = j_26a2;
	for (unsigned i = 0x26B2; i <= 0x26CF; ++i)
		native[i] = j_26b2;
	for (unsigned i = 0x26D0; i <= 0x2727; ++i)
		native[i] = j_26d0;
	for (unsigned i = 0x2730; i <= 0x276B; ++i)
		native[i] = j_2730;
	for (unsigned i = 0x276C; i <= 0x27A8; ++i)
		native[i] = j_276c;
	for (unsigned i = 0x27A9; i <= 0x27F0; ++i)
		native[i] = j_27a9;
	for (unsigned i = 0x27F1; i <= 0x283A; ++i)
		native[i] = j_27f1;
	for (unsigned i = 0x283B; i <= 0x2864; ++i)
		native[i] = j_283b;
	for (unsigned i = 0x2865; i <= 0x288E; ++i)
		native[i] = j_2865;
	for (unsigned i = 0x288F; i <= 0x28B8; ++i)
		native[i] = j_288f;
	for (unsigned i = 0x28B9; i <= 0x28E2; ++i)
		native[i] = j_28b9;
	for (unsigned i = 0x28E3; i <= 0x291D; ++i)
		native[i] = j_28e3;
	for (unsigned i = 0x291E; i <= 0x2963; ++i)
		native[i] = j_291e;
	for (unsigned i = 0x2966; i <= 0x29E9; ++i)
		native[i] = j_2966;
	for (unsigned i = 0x29EA; i <= 0x2A11; ++i)
		native[i] = j_29ea;
	for (unsigned i = 0x2A12; i <= 0x2A22; ++i)
		native[i] = j_2a12;
	for (unsigned i = 0x2A23; i <= 0x2A34; ++i)
		native[i] = j_2a23;
	for (unsigned i = 0x2A35; i <= 0x2A57; ++i)
		native[i] = j_2a35;
	for (unsigned i = 0x2A5A; i <= 0x2AAD; ++i)
		native[i] = j_2a5a;
	for (unsigned i = 0x2AAF; i <= 0x2ABB; ++i)
		native[i] = j_2aaf;
	for (unsigned i = 0x2ABE; i <= 0x2ACD; ++i)
		native[i] = j_2abe;
	for (unsigned i = 0x2ACE; i <= 0x2ADF; ++i)
		native[i] = j_2ace;
	for (unsigned i = 0x2AE0; i <= 0x2B09; ++i)
		native[i] = j_2ae0;
	for (unsigned i = 0x2B0B; i <= 0x2B16; ++i)
		native[i] = j_2b0b;
	for (unsigned i = 0x2B33; i <= 0x2B49; ++i)
		native[i] = j_2b33;
	for (unsigned i = 0x2B4A; i <= 0x2B68; ++i)
		native[i] = j_2b4a;
	for (unsigned i = 0x2B6A; i <= 0x2B7C; ++i)
		native[i] = j_2b6a;
	for (unsigned i = 0x2B7E; i <= 0x2B7E; ++i)
		native[i] = j_2b7e;
	for (unsigned i = 0x2B80; i <= 0x2B8E; ++i)
		native[i] = j_2b80;
	for (unsigned i = 0x2B8F; i <= 0x2BA0; ++i)
		native[i] = j_2b8f;
	for (unsigned i = 0x2BA1; i <= 0x2BCC; ++i)
		native[i] = j_2ba1;
	for (unsigned i = 0x2BCD; i <= 0x2BE9; ++i)
		native[i] = j_2bcd;
	for (unsigned i = 0x2BEA; i <= 0x2BFC; ++i)
		native[i] = j_2bea;
	for (unsigned i = 0x2BFD; i <= 0x2C2C; ++i)
		native[i] = j_2bfd;
	for (unsigned i = 0x2C2E; i <= 0x2C41; ++i)
		native[i] = j_2c2e;
	for (unsigned i = 0x2C44; i <= 0x2C5D; ++i)
		native[i] = j_2c44;
	for (unsigned i = 0x2C5E; i <= 0x2CBF; ++i)
		native[i] = j_2c5e;
	for (unsigned i = 0x2CC1; i <= 0x2D0B; ++i)
		native[i] = j_2cc1;
	for (unsigned i = 0x2D0C; i <= 0x2D43; ++i)
		native[i] = j_2d0c;
	for (unsigned i = 0x2D44; i <= 0x2D69; ++i)
		native[i] = j_2d44;
	for (unsigned i = 0x2D6C; i <= 0x2D6F; ++i)
		native[i] = j_2d6c;
	for (unsigned i = 0x2D72; i <= 0x2D84; ++i)
		native[i] = j_2d72;
	for (unsigned i = 0x2DA5; i <= 0x2DD4; ++i)
		native[i] = j_2da5;
	for (unsigned i = 0x2DD7; i <= 0x2DEB; ++i)
		native[i] = j_2dd7;
	for (unsigned i = 0x2DEE; i <= 0x2DF2; ++i)
		native[i] = j_2dee;
	for (unsigned i = 0x2DF4; i <= 0x2E1A; ++i)
		native[i] = j_2df4;
	for (unsigned i = 0x2E1B; i <= 0x2EE3; ++i)
		native[i] = j_2e1b;
	for (unsigned i = 0x2EE4; i <= 0x2EE6; ++i)
		native[i] = j_2ee4;
	for (unsigned i = 0x2EE8; i <= 0x2F01; ++i)
		native[i] = j_2ee8;
	for (unsigned i = 0x2F22; i <= 0x2F25; ++i)
		native[i] = j_2f22;
	for (unsigned i = 0x2F26; i <= 0x2F29; ++i)
		native[i] = j_2f26;
	for (unsigned i = 0x2F2B; i <= 0x2F2E; ++i)
		native[i] = j_2f2b;
	for (unsigned i = 0x2F30; i <= 0x2F33; ++i)
		native[i] = j_2f30;
	for (unsigned i = 0x2F34; i <= 0x2F3B; ++i)
		native[i] = j_2f34;
	for (unsigned i = 0x2F3C; i <= 0x2F41; ++i)
		native[i] = j_2f3c;
	for (unsigned i = 0x2F43; i <= 0x2F48; ++i)
		native[i] = j_2f43;
	for (unsigned i = 0x2F4A; i <= 0x2F4A; ++i)
		native[i] = j_2f4a;
	for (unsigned i = 0x2F4B; i <= 0x2F4B; ++i)
		native[i] = j_2f4b;
	for (unsigned i = 0x2F4C; i <= 0x2F4C; ++i)
		native[i] = j_2f4c;
	for (unsigned i = 0x2F4D; i <= 0x2F4D; ++i)
		native[i] = j_2f4d;
	for (unsigned i = 0x2F4E; i <= 0x2F4E; ++i)
		native[i] = j_2f4e;
	for (unsigned i = 0x2F4F; i <= 0x2F4F; ++i)
		native[i] = j_2f4f;
	for (unsigned i = 0x2F50; i <= 0x2F50; ++i)
		native[i] = j_2f50;
	for (unsigned i = 0x2F51; i <= 0x2F51; ++i)
		native[i] = j_2f51;
	for (unsigned i = 0x2F52; i <= 0x2F52; ++i)
		native[i] = j_2f52;
	for (unsigned i = 0x2F53; i <= 0x2F53; ++i)
		native[i] = j_2f53;
	for (unsigned i = 0x2F54; i <= 0x2F54; ++i)
		native[i] = j_2f54;
	for (unsigned i = 0x2F55; i <= 0x2F64; ++i)
		native[i] = j_2f55;
	for (unsigned i = 0x2F65; i <= 0x2F76; ++i)
		native[i] = j_2f65;
	for (unsigned i = 0x2F77; i <= 0x2F88; ++i)
		native[i] = j_2f77;
	for (unsigned i = 0x2F89; i <= 0x2F9A; ++i)
		native[i] = j_2f89;
	for (unsigned i = 0x2F9B; i <= 0x2FAC; ++i)
		native[i] = j_2f9b;
	for (unsigned i = 0x2FAD; i <= 0x2FB7; ++i)
		native[i] = j_2fad;
	for (unsigned i = 0x3000; i <= 0x303F; ++i)
		native[i] = j_3000;
	for (unsigned i = 0x3042; i <= 0x30BB; ++i)
		native[i] = j_3042;
	for (unsigned i = 0x30BD; i <= 0x3151; ++i)
		native[i] = j_30bd;
	for (unsigned i = 0x3174; i <= 0x3185; ++i)
		native[i] = j_3174;
	for (unsigned i = 0x3188; i <= 0x3247; ++i)
		native[i] = j_3188;
	for (unsigned i = 0x324A; i <= 0x32EA; ++i)
		native[i] = j_324a;
	for (unsigned i = 0x32ED; i <= 0x32F8; ++i)
		native[i] = j_32ed;
	for (unsigned i = 0x3AF4; i <= 0x3B06; ++i)
		native[i] = j_3af4;
}
