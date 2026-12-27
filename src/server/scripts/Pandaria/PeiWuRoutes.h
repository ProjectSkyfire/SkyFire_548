/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_PEI_WU_ROUTES_H
#define SKYFIRE_PEI_WU_ROUTES_H
#include "Object.h"
#include <cstddef>
namespace PeiWu
{
struct Leg { Position const* points; std::size_t count; unsigned duration; };
static Position const ForestJi0[] = {
    { 424.3680400f, 3642.6685000f, 93.2819500f },
    { 423.8680400f, 3648.1685000f, 91.7819500f },
    { 424.0191000f, 3676.2456000f, 78.6967900f },
};
static Position const ForestJi1[] = {
    { 426.2691000f, 3681.2192000f, 79.8176000f },
    { 427.2691000f, 3683.9692000f, 80.3176000f },
    { 428.7691000f, 3687.7192000f, 80.8176000f },
    { 429.7691000f, 3690.2192000f, 81.5676000f },
    { 434.5191000f, 3702.1926000f, 81.4383900f },
};
static Position const ForestJi2[] = {
    { 434.8758500f, 3702.4346000f, 81.7712800f },
    { 440.3758500f, 3711.6846000f, 82.2712800f },
    { 443.3758500f, 3716.6846000f, 82.7712800f },
    { 445.0902700f, 3719.4731000f, 82.6883900f },
};
static Position const ForestJi3[] = {
    { 440.5078400f, 3711.7407000f, 82.2440640f },
    { 443.7578400f, 3716.9907000f, 82.7440640f },
    { 445.2578400f, 3719.7407000f, 82.7440640f },
    { 454.0078400f, 3733.9907000f, 82.2440640f },
    { 456.6250000f, 3737.9983000f, 82.4645200f },
};
static Position const ForestJi4[] = {
    { 454.2846000f, 3734.0647000f, 82.4904600f },
    { 456.5346000f, 3738.3147000f, 82.7404600f },
    { 463.1128500f, 3759.8542000f, 82.6069800f },
};
static Position const ForestJi5[] = {
    { 463.4312700f, 3760.0789000f, 82.7453000f },
    { 464.1812700f, 3766.8289000f, 82.2453000f },
    { 466.5399500f, 3781.2031000f, 81.9448900f },
};
static Position const ForestJi6[] = {
    { 466.6092500f, 3781.5396000f, 82.1886100f },
    { 467.1092500f, 3792.2896000f, 81.4386100f },
    { 467.6163300f, 3801.4392000f, 80.8673500f },
};
static Position const ForestJi7[] = {
    { 467.1162000f, 3792.3835000f, 81.5928650f },
    { 467.6162000f, 3801.3835000f, 81.3428650f },
    { 467.6162000f, 3804.1335000f, 81.3428650f },
    { 467.6162000f, 3806.1335000f, 81.3428650f },
    { 467.1162000f, 3808.1335000f, 81.5928650f },
    { 467.3662000f, 3810.6335000f, 81.5928650f },
    { 467.3246500f, 3812.5852000f, 81.7188800f },
};
static Position const ForestJi8[] = {
    { 467.6423300f, 3801.7856000f, 81.2785950f },
    { 467.6423300f, 3804.5356000f, 81.2785950f },
    { 467.6423300f, 3806.5356000f, 81.5285950f },
    { 467.3923300f, 3808.2856000f, 81.5285950f },
    { 467.3923300f, 3810.7856000f, 81.5285950f },
    { 467.3923300f, 3812.5356000f, 82.0285950f },
    { 467.3923300f, 3814.0356000f, 82.5285950f },
    { 467.3923300f, 3816.2856000f, 84.2785950f },
    { 467.3923300f, 3818.5356000f, 85.5285950f },
    { 467.1927200f, 3820.5860000f, 85.6739040f },
};
static Position const ForestJi9[] = {
    { 467.2426000f, 3814.4788000f, 82.3882140f },
    { 467.2426000f, 3816.4788000f, 84.1382140f },
    { 467.2426000f, 3818.7288000f, 85.6382140f },
    { 467.2426000f, 3820.7288000f, 85.8882140f },
    { 466.9926000f, 3823.9788000f, 85.3882140f },
    { 466.9926000f, 3825.9788000f, 83.8882140f },
    { 466.9926000f, 3828.2288000f, 81.8882140f },
    { 466.6771000f, 3829.8733000f, 81.2516500f },
};
static Position const ForestJi10[] = {
    { 467.1983000f, 3820.9510000f, 85.8246300f },
    { 466.9483000f, 3824.2010000f, 85.3246300f },
    { 466.9483000f, 3826.4510000f, 84.0746300f },
    { 466.6983000f, 3828.4510000f, 82.3246300f },
    { 466.6983000f, 3830.2010000f, 81.5746300f },
    { 466.9483000f, 3831.4510000f, 81.3246300f },
    { 467.6983000f, 3834.4510000f, 80.8246300f },
    { 466.6983000f, 3834.4510000f, 80.8246300f },
    { 464.9483000f, 3837.4510000f, 80.8246300f },
    { 464.9483000f, 3841.7010000f, 80.5746300f },
    { 466.1753500f, 3848.0461000f, 80.2007700f },
};
static Position const ForestJi11[] = {
    { 464.7143600f, 3837.8735000f, 80.7408900f },
    { 464.7143600f, 3841.8735000f, 80.4908900f },
    { 466.4643600f, 3848.3735000f, 80.4908900f },
    { 468.2143600f, 3853.8735000f, 79.7408900f },
    { 469.4643600f, 3859.6235000f, 79.2408900f },
    { 471.7951400f, 3867.5730000f, 78.5310200f },
};
static Position const ForestJi12[] = {
    { 472.1380600f, 3867.7563000f, 78.7994500f },
    { 475.1380600f, 3872.7563000f, 79.2994500f },
    { 481.2777700f, 3882.9548000f, 78.7176700f },
};
static Position const ForestJi13[] = {
    { 475.1316000f, 3872.9072000f, 79.3115200f },
    { 481.6316000f, 3883.1572000f, 78.8115200f },
    { 484.6316000f, 3889.1572000f, 78.5615200f },
    { 491.1316000f, 3900.4072000f, 78.8115200f },
    { 493.1562500f, 3903.9940000f, 78.6675800f },
};
static Position const ForestJi14[] = {
    { 491.3466800f, 3900.5830000f, 78.8388000f },
    { 493.3466800f, 3904.3330000f, 78.8388000f },
    { 495.5966800f, 3910.5830000f, 78.3388000f },
    { 501.0694600f, 3926.3638000f, 78.3585000f },
};
static Position const ForestJi15[] = {
    { 501.0269200f, 3926.5796000f, 78.4330300f },
    { 504.0269200f, 3941.0796000f, 78.1830300f },
    { 505.5347300f, 3947.6685000f, 78.2654100f },
};
static Position const ForestJi16[] = {
    { 505.5642700f, 3947.8198000f, 78.4277650f },
    { 504.3142700f, 3952.8198000f, 79.1777650f },
    { 500.9375000f, 3965.8862000f, 78.4621900f },
};
static Position const ForestJi17[] = {
    { 501.1015000f, 3966.0652000f, 78.7527800f },
    { 500.6015000f, 3969.8152000f, 78.2527800f },
    { 499.1015000f, 3978.8152000f, 78.7527800f },
    { 498.6788300f, 3980.4644000f, 78.5462950f },
};
static Position const ForestJi18[] = {
    { 498.8345300f, 3978.9854000f, 78.5254750f },
    { 498.5845300f, 3980.7354000f, 78.7754750f },
    { 495.2291600f, 3992.6120000f, 78.9952700f },
};
static Position const ForestJi19[] = {
    { 495.4542200f, 3992.7683000f, 79.2215040f },
    { 494.9542200f, 3999.5183000f, 78.4715040f },
    { 494.4705000f, 4001.2024000f, 78.2352100f },
};
static Position const ForestJi20[] = {
    { 495.0610000f, 4007.9200000f, 78.3169900f },
};
static Leg const ForestJi[] = {
    { ForestJi0, sizeof(ForestJi0)/sizeof(Position), 3645 },
    { ForestJi1, sizeof(ForestJi1)/sizeof(Position), 3529 },
    { ForestJi2, sizeof(ForestJi2)/sizeof(Position), 3659 },
    { ForestJi3, sizeof(ForestJi3)/sizeof(Position), 3982 },
    { ForestJi4, sizeof(ForestJi4)/sizeof(Position), 4432 },
    { ForestJi5, sizeof(ForestJi5)/sizeof(Position), 3932 },
    { ForestJi6, sizeof(ForestJi6)/sizeof(Position), 4066 },
    { ForestJi7, sizeof(ForestJi7)/sizeof(Position), 3080 },
    { ForestJi8, sizeof(ForestJi8)/sizeof(Position), 2621 },
    { ForestJi9, sizeof(ForestJi9)/sizeof(Position), 2351 },
    { ForestJi10, sizeof(ForestJi10)/sizeof(Position), 4090 },
    { ForestJi11, sizeof(ForestJi11)/sizeof(Position), 4246 },
    { ForestJi12, sizeof(ForestJi12)/sizeof(Position), 3308 },
    { ForestJi13, sizeof(ForestJi13)/sizeof(Position), 4738 },
    { ForestJi14, sizeof(ForestJi14)/sizeof(Position), 4507 },
    { ForestJi15, sizeof(ForestJi15)/sizeof(Position), 4432 },
    { ForestJi16, sizeof(ForestJi16)/sizeof(Position), 3179 },
    { ForestJi17, sizeof(ForestJi17)/sizeof(Position), 3429 },
    { ForestJi18, sizeof(ForestJi18)/sizeof(Position), 2608 },
    { ForestJi19, sizeof(ForestJi19)/sizeof(Position), 2096 },
    { ForestJi20, sizeof(ForestJi20)/sizeof(Position), 844 },
};
}
#endif
