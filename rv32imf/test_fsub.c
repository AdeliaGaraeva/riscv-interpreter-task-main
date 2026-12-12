#include <stdint.h>
#include "../template.h"

CREATE_TEST( sub_f32f32, float, -, float, float)

CREATE_TEST( sub_f32s32, float, -, int32_t, float)
CREATE_TEST( sub_s32f32, int32_t, -, float, float)

int main( int argc, char* argv[])
{
    int res = 
        sub_f32f32( 5.81f, 2.7f, 3.11f)   +
        sub_f32f32( 4.0f, 2.5f, 1.5f)   +
        sub_f32f32( 0.0f, 0.0f, 0.0f)   +

        sub_f32s32( 13.13f, 10, 3.13f)   +
        sub_f32s32( 4.75f, 10, -5.25f)   +
        sub_f32s32( 4.0f, -3, 7.0f)   +

        sub_s32f32( 13, 3.14f, 9.86f)   +
        sub_s32f32( -15, -5.25f, -9.75f)   +
        sub_s32f32( 27, 7.0f, 20.0f);

    return res;
}
