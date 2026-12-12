#include <stdint.h>
#include "../template.h"

CREATE_TEST( xor_u8u8, uint8_t, ^, uint8_t, uint8_t)
CREATE_TEST( xor_u16u16, uint16_t, ^, uint16_t, uint16_t)
CREATE_TEST( xor_u32u32, uint32_t, ^, uint32_t, uint32_t)
CREATE_TEST( xor_u64u64, uint64_t, ^, uint64_t, uint64_t)

CREATE_TEST( xor_s8s8, int8_t, ^, int8_t, int8_t)
CREATE_TEST( xor_s16s16, int16_t, ^, int16_t, int16_t)
CREATE_TEST( xor_s32s32, int32_t, ^, int32_t, int32_t)
CREATE_TEST( xor_s64s64, int64_t, ^, int64_t, int64_t)

CREATE_TEST( xor_u8s8, uint8_t, ^, int8_t, uint8_t)
CREATE_TEST( xor_u16s16, uint16_t, ^, int16_t, uint16_t)
CREATE_TEST( xor_u32s32, uint32_t, ^, int32_t, uint32_t)
CREATE_TEST( xor_u64s64, uint64_t, ^, int64_t, uint64_t)

int main( int argc, char* argv[])
{
    int res = 
        xor_u8u8( 0xF0, 0x0F, 0xFF)   +
        xor_u16u16( 0xA5A5, 0x5A5A, 0xFFFF)   +
        xor_u32u32( 0x12345678, 0x87654321, 0x95511559)   +
        xor_u64u64( 0x1122334455667788, 0x8877665544332211, 0x9955551111555599)   +

        xor_s8s8( 0xA5, 0x5A, 0xFF)   +
        xor_s16s16( 0xBEEF, 0x1234, 0xACDB)   +
        xor_s32s32( 0xDEADBEEF, 0xABCDEF01, 0x756051EE)   +
        xor_s64s64( 0xFEDCBA9876543210, 0x0F1F2F3F4F5F6F7F, 0xF1C395A7390B5D6F)   +

        xor_u8s8( 0xA5, 0x1, 0xA4)   +
        xor_u16s16( 0xB1EF, 0x1234, 0xA3DB)   +
        xor_u32s32( 0xBEEFDEAD, 0xABCDEF01, 0x152231AC)   +
        xor_u64s64( 0x1122334455667788, 0x1122334455667788, 0x0000000000000000);

    return res;
}
