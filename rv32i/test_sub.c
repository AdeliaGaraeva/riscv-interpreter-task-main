#include <stdint.h>
#include "../template.h"

CREATE_TEST( sub_u8u8, uint8_t, -, uint8_t, uint8_t)
CREATE_TEST( sub_u16u16, uint16_t, -, uint16_t, uint16_t)
CREATE_TEST( sub_u32u32, uint32_t, -, uint32_t, uint32_t)
CREATE_TEST( sub_u64u64, uint64_t, -, uint64_t, uint64_t)

CREATE_TEST( sub_s8s8, int8_t, -, int8_t, int8_t)
CREATE_TEST( sub_s16s16, int16_t, -, int16_t, int16_t)
CREATE_TEST( sub_s32s32, int32_t, -, int32_t, int32_t)
CREATE_TEST( sub_s64s64, int64_t, -, int64_t, int64_t)

CREATE_TEST( sub_u8s8, uint8_t, -, int8_t, uint8_t)
CREATE_TEST( sub_u16s16, uint16_t, -, int16_t, uint16_t)
CREATE_TEST( sub_u32s32, uint32_t, -, int32_t, uint32_t)
CREATE_TEST( sub_u64s64, uint64_t, -, int64_t, uint64_t)

CREATE_TEST( sub_s8u8, int8_t, -, uint8_t, int8_t)
CREATE_TEST( sub_s16u16, int16_t, -, uint16_t, int16_t)
CREATE_TEST( sub_s32u32, int32_t, -, uint32_t, int32_t)
CREATE_TEST( sub_s64u64, int64_t, -, uint64_t, int64_t)

int main( int argc, char* argv[])
{
    int res = 
        sub_u8u8( 85, 43, 42)   +
        sub_u16u16( 672, 318, 354)   +
        sub_u32u32( 8765, 2345, 6420)   +
        sub_u64u64( 987654, 123456, 864198)   +

        sub_s8s8( 22, -15, 37)   +
        sub_s16s16( -567, 1234, -1801)   +
        sub_s32s32( 12345, -3456, 15801)   +
        sub_s64s64( -1234567, 2345678, -3580245)   +

        sub_u8s8( 15, -12, 27)   +
        sub_u16s16( 1200, -650, 1850)   +
        sub_u32s32( 4321, -1234, 5555)   +
        sub_u64s64( 9876543, -1234567, 11111110)   +

        sub_s8u8( 15, 78, -63)   +
        sub_s16u16( 2500, 1000, 1500)   +
        sub_s32u32( 400000, -200000, 600000)   +
        sub_s64u64( 3456789, 1234567, 2222222);

    return res;
}
