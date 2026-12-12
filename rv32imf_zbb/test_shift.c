#include <stdint.h>
#include "../template.h"

CREATE_TEST( shl_u8, uint8_t, <<, uint8_t, uint8_t)
CREATE_TEST( shr_u8, uint8_t, >>, uint8_t, uint8_t)
CREATE_TEST( shl_u16, uint16_t, <<, uint16_t, uint16_t)
CREATE_TEST( shr_u16, uint16_t, >>, uint16_t, uint16_t)
CREATE_TEST( shl_u32, uint32_t, <<, uint32_t, uint32_t)
CREATE_TEST( shr_u32, uint32_t, >>, uint32_t, uint32_t)
CREATE_TEST( shl_u64, uint64_t, <<, uint64_t, uint64_t)
CREATE_TEST( shr_u64, uint64_t, >>, uint64_t, uint64_t)

CREATE_TEST( shl_s8, int8_t, <<, int8_t, int8_t)
CREATE_TEST( shr_s8, int8_t, >>, int8_t, int8_t)
CREATE_TEST( shl_s16, int16_t, <<, int16_t, uint16_t)
CREATE_TEST( shr_s16, int16_t, >>, int16_t, int16_t)
CREATE_TEST( shl_s32, int32_t, <<, int32_t, int32_t)
CREATE_TEST( shr_s32, int32_t, >>, int32_t, int32_t)
CREATE_TEST( shl_s64, int64_t, <<, int64_t, int64_t)
CREATE_TEST( shr_s64, int64_t, >>, int64_t, int64_t)

int main( int argc, char* argv[])
{
    int res = 
        shl_u8( 0x1F, 2, 0x7C)   +
        shr_u8( 0x7C, 2, 0x1F)   +
        shl_u16( 0x1234, 3, 0x91A0)   +
        shr_u16( 0x91A0, 3, 0x1234)   +
        shl_u32( 0x12345678, 4, 0x23456780)   +
        shr_u32( 0x23456780, 4, 0x02345678)   +
        shl_u64( 0x1234567890ABCDEF, 8, 0x34567890ABCDEF00)   +
        shr_u64( 0x34567890ABCDEF00, 8, 0x0034567890ABCDEF)   +

        shl_s8( -0x1F, 2, -0x7C)   +
        shr_s8( -0x7C, 2, -0x1F)   +
        shl_s16( 0x1234, 3, 0x91A0)   +
        shr_s16( 0x91A0, 3, 0xF234)   +
        shl_s32( -0x12345678, 4, -0x23456780)   +
        shr_s32( 0x23456780, 4, 0x02345678)   +
        shl_s64( 0x1234567890ABCDEF, 8, 0x34567890ABCDEF00)   +
        shr_s64( 0x23456789A0BCDEF0, 8, 0x0023456789A0BCDE);

    return res;
}
