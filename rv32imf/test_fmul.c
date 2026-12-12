#include <stdint.h>
#include "../template.h"

CREATE_TEST( mul_f32f32, float, *, float, float)

CREATE_TEST( mul_f32s32, float, *, int32_t, float)
CREATE_TEST( mul_s32f32, int32_t, *, float, float)

int main( int argc, char* argv[])
{
    int res = 
        mul_f32f32( 3.14f, 2.71f, 8.5094f)   +
        mul_f32f32( 1.5f, 2.5f, 3.75f)   +
        mul_f32f32( 0.0f, 10.0f, 0.0f)   +

        mul_f32s32( 3.17f, 10, 31.7f)   +
        mul_f32s32( -5.25f, 10, -52.5f)   +
        mul_f32s32( 7.0f, -3, -21.0f)   +

        mul_s32f32( 15, 3.12f, 46.8f)   +
        mul_s32f32( -10, -5.25f, 52.5f)   +
        mul_s32f32( 20, 7.0f, 140.0f);

    return res;
}
