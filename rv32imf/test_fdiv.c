#include <stdint.h>
#include "../template.h"

CREATE_TEST( div_f32f32, float, /, float, float)

CREATE_TEST( div_f32s32, float, /, int32_t, float)
CREATE_TEST( div_s32f32, int32_t, /, float, int32_t)

int main( int argc, char* argv[])
{
    int res = 
        div_f32f32( 8.5094f, 3.14f, 2.71f)   +
        div_f32f32( 4.0f, 2.5f, 1.6f)   +
        div_f32f32( 10.0f, 5.0f, 2.0f)   +

        div_f32s32( 13.14f, 10, 1.314f)   +
        div_f32s32( -52.5f, 10, -5.25f)   +
        div_f32s32( 21.0f, -3, -7.0f)   +

        div_s32f32( 15, 3.0f, 5)   +
        div_s32f32( -10, -5.0f, 2)   +
        div_s32f32( 20, 4.0f, 5);

    return res;
}
