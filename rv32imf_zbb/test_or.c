#include <stdint.h>
#include "../template.h"

CREATE_TEST( or_u8u8, uint8_t, |, uint8_t, uint8_t)
CREATE_TEST( or_u16u16, uint16_t, |, uint16_t, uint16_t)
CREATE_TEST( or_u32u32, uint32_t, |, uint32_t, uint32_t)
CREATE_TEST( or_u64u64, uint64_t, |, uint64_t, uint64_t)

CREATE_TEST( or_s8s8, int8_t, |, int8_t, int8_t)
CREATE_TEST( or_s16s16, int16_t, |, int16_t, int16_t)
CREATE_TEST( or_s32s32, int32_t, |, int32_t, int32_t)
CREATE_TEST( or_s64s64, int64_t, |, int64_t, int64_t)

CREATE_TEST( or_u8s8, uint8_t, |, int8_t, uint8_t)
CREATE_TEST( or_u16s16, uint16_t, |, int16_t, uint16_t)
CREATE_TEST( or_u32s32, uint32_t, |, int32_t, uint32_t)
CREATE_TEST( or_u64s64, uint64_t, |, int64_t, uint64_t)

int main( int argc, char* argv[])
{
    int res = 
        or_u8u8( 0xF0, 0x0F, 0xFF)   +
        or_u16u16( 0xA5A5, 0x5A5A, 0xFFFF)   +
        or_u32u32( 0x12345678, 0x87654321, 0x97755779)   +
        or_u64u64( 0x1122334455667788, 0x8877665544332211, 0x9977775555777799)   +

        or_s8s8( 0xA5, 0x5A, 0xFF)   +
        or_s16s16( 0xBEEF, 0x1234, 0xBEFF)   +
        or_s32s32( 0xDEADBEEF, 0xABCDEF01, 0xFFEDFFEF)   +
        or_s64s64( 0xFEDCBA9876543210, 0x0F1F2F3F4F5F6F7F, 0xFFDFBFBF7F5F7F7F)   +

        or_u8s8( 0xA5, 0x1, 0xA5)   +
        or_u16s16( 0xBEEF, 0x1234, 0xBEFF)   +
        or_u32s32( 0xDEADBEEF, 0xABCDEF01, 0xFFEDFFEF)   +
        or_u64s64( 0x1122334455667788, 0x8877665544332211, 0x9977775555777799);

    return res;
}
