#include <stdint.h>
#include "../template.h"

CREATE_TEST( andn_u8u8, uint8_t, &~, uint8_t, uint8_t)
CREATE_TEST( andn_u16u16, uint16_t, &~, uint16_t, uint16_t)
CREATE_TEST( andn_u32u32, uint32_t, &~, uint32_t, uint32_t)
CREATE_TEST( andn_u64u64, uint64_t, &~, uint64_t, uint64_t)

CREATE_TEST( andn_s8s8, int8_t, &~, int8_t, int8_t)
CREATE_TEST( andn_s16s16, int16_t, &~, int16_t, int16_t)
CREATE_TEST( andn_s32s32, int32_t, &~, int32_t, int32_t)
CREATE_TEST( andn_s64s64, int64_t, &~, int64_t, int64_t)

CREATE_TEST( andn_u8s8, uint8_t, &~, int8_t, uint8_t)
CREATE_TEST( andn_u16s16, uint16_t, &~, int16_t, uint16_t)
CREATE_TEST( andn_u32s32, uint32_t, &~, int32_t, uint32_t)
CREATE_TEST( andn_u64s64, uint64_t, &~, int64_t, uint64_t)

CREATE_TEST( andn_s8u8, int8_t, &~, uint8_t, int8_t)
CREATE_TEST( andn_s16u16, int16_t, &~, uint16_t, int16_t)
CREATE_TEST( andn_s32u32, int32_t, &~, uint32_t, int32_t)
CREATE_TEST( andn_s64u64, int64_t, &~, uint64_t, int64_t)

int main( int argc, char* argv[])
{
    int res = 
        andn_u8u8( 0xF0, 0x0F, 0xF0)   +
        andn_u16u16( 0xA5A5, 0x5A5A, 0xA5A5)   +
        andn_u32u32( 0x12345678, 0x87654321, 0x10101458)   +
        andn_u64u64( 0x1122334455667788, 0x8877665544332211, 0x1100110011445588)   +

        andn_s8s8( 0xA5, 0x5A, 0xA5)   +
        andn_s16s16( 0xBEEF, 0x1234, 0xACCB)   +
        andn_s32s32( 0xDEADBEEF, 0xABCDEF01, 0x542010EE)   +
        andn_s64s64( 0xFEDCBA9876543210, 0x0F1F2F3F4F5F6F7F, 0xF0C0908030001000)   +

        andn_u8s8( 0xA5, -0x1, 0x00)   +
        andn_u16s16( 0xBEEF, -0x1234, 0x1223)   +
        andn_u32s32( 0xDEADBEEF, -0xABCDEF01, 0x8A8DAE00)   +
        andn_u64s64( 0x1122334455667788, -0x8877665544332211, 0x0022224444222200)   +

        andn_s8u8( 0xA5, 0x1, 0xA4)   +
        andn_s16u16( 0xBEEF, 0x1234, 0xACCB)   +
        andn_s32u32( -0xDEADBEEF, 0xABCDEF01, 0x00120010)   +
        andn_s64u64( 0xFEDCBA9876543210, 0xF1F2F3F4F5F6F7F8, 0x0E0C080802000000);

    return res;
}
