/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "SpellScript.h"
#include "deadmines.h"
#include "boss_vanessa_vancleef_rules.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "MoveSplineInit.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include <vector>
#include <set>
#include "GameObject.h"
#include "Map.h"

enum ScriptedTexts
{
    SAY_AGGRO   = 0,
    SAY_DEATH   = 1,
    SAY_KILL    = 2,
    SAY_ADDS    = 3,
    SAY_BOMB_1  = 4,
    SAY_BOMB_2  = 5,
    SAY_INTRO_1 = 8,
    SAY_INTRO_2 = 9,
    SAY_INTRO_3 = 10,
    SAY_INTRO_4 = 11,
    SAY_INTRO_5 = 12,
};

enum Spells
{
    SPELL_DEADLY_BLADES         = 92622,
    SPELL_BACKSLASH_TARGETING   = 92620,
    SPELL_BACKSLASH             = 92619,
    SPELL_DEFLECTION            = 92614,
    SPELL_VENGEANCE_OF_VANCLEEF = 95542,
    SPELL_POWDER_EXPLOSION      = 96283,
    SPELL_SITTING               = 89279,
    SPELL_NOXIOUS_CONCOCTION    = 92100,
    SPELL_VANESSA_ACHIEVEMENT   = 95654,
    SPELL_SUMMON_ENFORCER       = 92616,
    SPELL_SUMMON_SHADOWGUARD    = 92618,
    SPELL_SUMMON_BLOOD_WIZARD   = 92617,
};

enum Adds
{
    NPC_DEFIAS_ENFORCER             = 49850,
    NPC_DEFIAS_SHADOWGUARD          = 49852,
    NPC_DEFIAS_BLOOD_WIZARD         = 49854,
};

enum Events
{
    EVENT_INTRO_1       = 1,
    EVENT_INTRO_2       = 2,
    EVENT_INTRO_3       = 3,
    EVENT_INTRO_4       = 4,
    EVENT_INTRO_5       = 5,
    EVENT_INTRO_6       = 6,
    EVENT_INTRO_7       = 7,
    EVENT_ADDS_1        = 8,
    EVENT_ADDS_2        = 9,
    EVENT_ADDS_3        = 10,
    EVENT_BACKSLASH     = 11,
    EVENT_DEFLECTION    = 12,
    EVENT_CONTINUE      = 13,
};

#define ACHIEVEMENT_EVENT 27527

const Position addsPos[3] =
{
    {-67.115807f, -829.708740f, 40.959011f, 1.344201f},
    {-69.161903f, -814.125977f, 40.722912f, 1.611237f},
    {-57.057121f, -816.067200f, 41.852272f, 5.565719f}
};

// Encounter coordinates from the Cataclysm Preservation Project / TrinityCore.
// Distributed under GPL-2.0-or-later; see https://github.com/The-Cataclysm-Preservation-Project/TrinityCore.
namespace VanessaStage
{
Position const vanessaVanCleefNightmareSpawnPos[] =
{
    { -230.717f, -563.0139f, 51.31293f, 1.047198f },
    { -172.809f, -576.9114f, 19.39756f, 4.817109f },
    { -159.3924f, -580.5174f, 19.39817f, 6.195919f },
    { -98.5816f, -662.6632f, 7.498006f,  3.490659f }
};

Position const EnragedWorgenEmmeSpawnPos[] =
{
    {-97.79166f, -717.8542f, 8.668088f, 4.520403f },
    { -94.40278f, -719.7274f, 8.598646f,  3.560472f },
    { -101.9167f, -718.7552f, 8.726379f,  5.51524f },
};

Position const EnragedWorgenErikSpawnPos[] =
{
    { 3.326038f, -760.3063f, 9.713999f, 5.31516f },
    { 8.798013f, -762.2252f, 9.625132f, 3.379143f },
    { 4.232807f, -766.6125f, 9.804724f, 1.292649f }
};

Position const glubtokNightmareFireBunnyPos[] =
{
    { -192.2031f,   -595.9636f, 36.37407f,  2.80998f },
    { -220.625f,    -577.9618f, 21.06016f,  2.513274f },
    { -205.3056f,   -563.6285f, 21.06016f,  5.253441f },
    { -214.8958f,   -546.7136f, 19.3898f,   4.712389f },
    { -207.8004f,   -570.6441f, 21.06016f,  1.762783f },
    { -221.4653f,   -549.9358f, 19.3898f,   3.211406f },
    { -229.9635f,   -559.2552f, 19.3898f,   0.0f },
    { -216.8438f,   -568.9011f, 21.06016f,  3.909538f },
    { -235.9045f,   -563.3906f, 19.3898f,   0.0f },
    { -226.6736f,   -580.8316f, 20.43056f,  2.775074f },
    { -227.5226f,   -595.1979f, 20.42358f,  4.206244f },
    { -215.0399f,   -576.3941f, 21.06016f,  3.735005f },
    { -210.592f,    -583.4739f, 21.06016f,  0.0f },
    { -228.592f,    -553.1684f, 19.3898f,   5.550147f },
    { -220.4879f,   -596.382f,  21.95116f,  0.0f },
    { -190.4774f,   -552.2778f, 51.31293f,  5.305801f },
    { -195.6267f,   -550.4393f, 51.31293f,  3.752458f },
    { -209.7257f,   -557.1042f, 51.31293f,  3.525565f },
    { -187.9531f,   -567.0469f, 51.31293f,  5.305801f },
    { -185.2083f,   -562.4844f, 19.3898f,   0.9599311f },
    { -183.4236f,   -577.2674f, 46.87183f,  3.944444f },
    { -184.6528f,   -572.3663f, 49.27317f,  3.159046f },
    { -191.2205f,   -581.4965f, 21.06015f,  2.007129f },
    { -201.224f,    -570.6788f, 21.06016f,  3.577925f },
    { -198.4653f,   -580.757f,  21.06015f,  0.8901179f },
    { -196.8767f,   -574.9688f, 21.06016f,  4.29351f },
    { -194.1302f,   -548.3055f, 19.3898f,   4.153883f },
    { -187.3333f,   -550.8143f, 19.3898f,   3.385939f },
    { -186.9792f,   -556.8472f, 19.3898f,   4.153883f },
    { -196.5504f,   -587.7031f, 21.06015f,  1.27409f },
    { -241.5938f,   -578.6858f, 19.3898f,   2.775074f },
    { -226.1615f,   -573.8021f, 20.40991f,  5.218534f }
};

Position const nightmareSkitterlingPos[] =
{
    { -184.9618f, -552.9132f, 19.3898f },
    { -199.1406f, -573.6893f, 21.06016f },
    { -194.5851f, -578.3386f, 21.06015f },
    { -193.3264f, -569.809f, 21.06016f },
    { -185.7622f, -566.6059f, 19.3898f },
    { -181.401f, -561.684f, 19.3898f },
    { -221.2569f, -549.3316f, 19.3898f },
    { -215.125f, -546.0486f, 19.3898f },
    { -210.3854f, -550.6736f, 19.3898f },
    { -206.8715f, -545.3837f, 19.3898f },
    { -208.3247f, -556.5833f, 19.3898f },
    { -203.1233f, -550.8281f, 19.3898f },
    { -198.2465f, -546.9288f, 19.3898f },
    { -178.6389f, -564.4479f, 19.39f },
    { -193.3698f, -581.8663f, 21.06015f },
    { -188.1788f, -578.3715f, 21.06015f },
    { -185.3385f, -562.592f, 19.3898f },
    { -179.6458f, -557.9063f, 19.3898f },
    { -226.5208f, -587.257f, 19.53274f },
    { -199.3351f, -586.7952f, 21.06015f },
    { -207.6545f, -594.809f, 21.06015f },
    { -201.2587f, -593.309f, 21.06016f },
    { -224.2743f, -592.7917f, 20.29579f },
    { -211.9844f, -569.5417f, 21.06016f },
    { -208.9288f, -563.6094f, 21.06016f },
    { -200.8715f, -557.2518f, 19.3898f },
    { -196.2396f, -553.6927f, 19.3898f },
    { -192.1163f, -550.1024f, 19.3898f },
    { -202.4063f, -563.1337f, 21.06016f },
    { -195.9635f, -560.8889f, 20.58139f },
    { -190.1094f, -557.4722f, 19.3898f },
    { -199.3229f, -550.3785f, 19.3898f },
    { -195.2552f, -557.0087f, 19.3898f },
    { -190.1372f, -553.0625f, 19.3898f },
    { -185.2118f, -557.6406f, 19.3898f },
    { -190.6406f, -561.441f, 19.3898f },
    { -197.7413f, -564.3021f, 21.06016f },
    { -215.5365f, -549.8021f, 19.3898f },
    { -212.1719f, -555.0226f, 19.3898f },
    { -213.2344f, -561.8577f, 21.06016f },
    { -208.5451f, -568.1146f, 21.06016f },
    { -202.7257f, -572.5174f, 21.06016f },
    { -205.6354f, -559.1563f, 21.06016f },
    { -206.1615f, -553.3507f, 19.3898f },
    { -202.5451f, -546.118f, 19.3898f },
    { -204.1024f, -596.7518f, 21.06016f },
    { -204.0087f, -590.8386f, 21.06016f },
    { -198.8316f, -591.7239f, 21.06015f },
    { -195.4375f, -586.2934f, 21.06015f },
    { -197.6493f, -582.4653f, 21.06015f },
    { -219.1337f, -559.7899f, 19.3898f },
    { -221.4063f, -553.1406f, 19.3898f },
    { -216.1215f, -564.882f, 21.06016f },
    { -199.3125f, -578.1996f, 21.06016f },
    { -204.684f, -569.3542f, 21.06016f },
    { -197.8576f, -569.3489f, 21.06016f },
    { -191.7656f, -565.8559f, 21.06016f },
    { -213.4635f, -591.625f, 21.06015f },
    { -206.0781f, -588.0712f, 21.06016f },
    { -213.1997f, -585.125f, 21.06015f },
    { -220.5174f, -581.8143f, 21.06016f },
    { -182.8004f, -569.368f, 19.39167f },
    { -189.0191f, -571.2674f, 21.06016f },
    { -193.7674f, -574.7014f, 21.06016f },
    { -226.1285f, -581.059f, 20.79114f },
    { -218.6076f, -581.0746f, 21.06016f },
    { -216.1094f, -576.8264f, 21.06016f },
    { -222.1545f, -555.1077f, 19.3898f },
    { -212.6059f, -567.2239f, 21.06016f },
    { -203.9184f, -551.0608f, 19.3898f },
    { -202.8663f, -590.1371f, 21.06016f },
    { -196.4757f, -573.0833f, 21.06016f },
    { -185.9288f, -558.125f, 19.3898f },
    { -213.8767f, -559.3125f, 20.02806f },
    { -221.8142f, -556.3976f, 19.3898f },
    { -216.5017f, -553.9722f, 19.3898f },
    { -223.7483f, -574.9896f, 21.06015f },
    { -226.1215f, -563.0382f, 19.3898f },
    { -213.8559f, -574.6094f, 21.06016f },
    { -208.3854f, -571.8004f, 21.06016f },
    { -224.5625f, -568.1476f, 19.92673f },
    { -219.7083f, -588.6094f, 21.06015f },
    { -218.8872f, -570.5643f, 21.06016f },
    { -221.8264f, -562.2795f, 19.3898f },
    { -227.9063f, -559.566f, 19.3898f },
    { -230.4948f, -566.0191f, 19.3898f },
    { -227.0243f, -552.6736f, 19.3898f },
    { -231.566f, -572.1979f, 19.3898f },
    { -231.8802f, -578.5677f, 19.3898f },
    { -232.4462f, -562.8837f, 19.3898f },
    { -232.4514f, -586.2518f, 19.3898f },
    { -230.3767f, -592.8577f, 19.3898f },
    { -232.8004f, -591.1805f, 19.3898f },
    { -234.5208f, -559.4809f, 19.3898f },
    { -236.5712f, -565.5573f, 19.3898f },
    { -237.5799f, -571.5903f, 19.3898f },
    { -238.9063f, -578.1528f, 19.3898f },
    { -234.0608f, -598.0f,    19.95063f },
    { -236.5122f, -591.9913f, 19.3898f },
    { -238.8021f, -584.8594f, 19.3898f },
};

Position const DarkwebDevourerPos[] =
{
    { -215.7064f, -553.3212f, 51.29544f, 0.7243207f },
    { -229.285f, -568.6863f, 51.31313f, 0.8218399f },
    { -231.3453f, -584.1043f, 51.31514f, 1.05134f }
};

Position const LightningPlatterPos[] =
{
    { -120.9898f, -638.3776f, 12.34728f, 0.03183358f },
    { -135.3954f, -623.0512f, 14.44327f, 0.03133297f },
    { -120.1581f, -617.6207f, 14.24549f, 6.252115f   },
    { -136.7385f, -604.6659f, 15.53128f, 0.03079747f },
    { -130.4809f, -586.5009f, 18.57832f, 0.03022512f },
    { -143.004f, -574.9209f, 19.1443f,   6.253215f   }
};

Position const VanessaEntranceFirePos[] =
{
    { -38.11458f, -795.2952f, 39.45137f, 3.926991f },
    { -64.02257f, -797.4323f, 39.12309f, 3.926991f },
    { -46.48438f, -791.8073f, 39.12098f, 3.926991f },
    { -75.50694f, -787.1597f, 39.16325f, 3.926991f },
    { -66.18229f, -789.2778f, 39.78834f, 3.926991f },
    { -70.9809f, -795.5f, 39.14447f, 3.926991f }
};

Position const RopePos[] =
{
    { -62.17014f, -839.8438f, 41.48514f, 5.044002f },
    { -64.97049f, -840.0087f, 41.22668f, 4.834562f },
    { -67.79166f, -840.1736f, 40.96664f, 4.712389f },
    { -70.62153f, -840.0104f, 40.71846f, 4.537856f },
    { -73.42361f, -839.8646f, 40.47259f, 4.34587f  }
};

Position const RopeAnchorPos[] =
{
    { -63.6059f, -862.7864f, 202.7301f, 4.607669f },
    { -64.21702f, -866.1823f, 195.3946f, 4.607669f },
    { -69.15452f, -868.9636f, 195.2482f, 4.607669f },
    { -71.11459f, -868.4636f, 200.7708f, 4.607669f },
    { -74.29688f, -877.1007f, 195.0443f, 4.607669f }
};

Position const RopePath1[] =
{
    { -59.18403f, -877.3125f, 35.78355f },
    { -58.08333f, -923.9757f, 50.83706f },
    { -52.68403f, -922.8768f, 50.83706f },
    { -58.59201f, -877.1684f, 38.01407f },
    { -62.86285f, -836.3472f, 46.62854f }
};

Position const RopePath2[] =
{
    { -62.23438f, -877.2969f, 35.78355f },
    { -66.63021f, -924.0417f, 50.83706f },
    { -60.85938f, -924.0399f, 50.83706f },
    { -62.03472f, -877.4514f, 38.01407f },
    { -64.96875f, -836.7847f, 46.62854f }
};

Position const RopePath3[] =
{
    { -67.98264f, -877.3785f, 35.78355f },
    { -75.66493f, -924.3958f, 50.83706f },
    { -69.01215f, -923.9114f, 50.83706f },
    { -67.80903f, -877.0972f, 38.01407f },
    { -68.02778f, -836.6268f, 46.62854f }
};

Position const RopePath4[] =
{
    { -74.47049f, -878.3611f, 35.78355f },
    { -82.86111f, -922.4688f, 50.83706f },
    { -77.72396f, -924.1285f, 50.83706f },
    { -71.76563f, -877.132f, 38.01407f },
    { -70.55209f, -836.6754f, 46.62854f }
};

Position const RopePath5[] =
{
    { -77.625f, -877.75f, 35.78355f },
    { -85.46528f, -922.4965f, 50.83706f },
    { -91.52431f, -921.3768f, 50.83706f },
    { -78.06944f, -875.9445f, 38.01407f },
    { -73.34549f, -836.3733f, 46.62854f }
};

Position const VanessaNightmareFirePos[] =
{
    { -85.18403f, -822.6042f, 39.48589f, 3.926991f },
    { -62.18924f, -834.6563f, 41.49004f, 3.193953f },
    { -76.88889f, -806.1927f, 40.12347f, 3.926991f },
    { -60.28472f, -806.1979f, 41.61631f, 2.75762f },
    { -41.65799f, -834.1059f, 34.51352f, 3.926991f },
    { -79.61111f, -794.7726f, 38.50275f, 3.926991f },
    { -54.19097f, -789.9566f, 38.85344f, 3.926991f },
    { -59.27778f, -787.6597f, 39.37201f, 3.926991f },
    { -44.94792f, -801.1077f, 40.703f, 3.926991f },
    { -75.33681f, -833.434f, 40.29444f, 3.193953f },
    { -62.4375f, -825.9114f, 41.42738f, 3.193953f },
    { -70.38889f, -824.9722f, 40.70635f, 3.193953f },
    { -66.54514f, -815.118f, 41.0335f, 3.193953f },
    { -57.90972f, -816.8611f, 41.85588f, 2.75762f },
    { -54.5382f, -833.9739f, 42.20368f, 2.75762f },
    { -81.48264f, -832.3143f, 39.79344f, 2.75762f },
    { -76.38541f, -821.6371f, 40.15092f, 2.75762f },
    { -84.03125f, -817.4323f, 39.54358f, 2.75762f },
    { -34.31597f, -825.7864f, 35.14482f, 3.926991f },
    { -101.6024f, -822.2257f, 38.22025f, 3.926991f },
    { -110.0f, -821.908f, 30.27846f, 3.926991f },
    { -54.32118f, -840.3108f, 33.4867f, 3.926991f },
    { -92.3125f, -835.5712f, 31.01794f, 3.926991f },
    { -95.20313f, -826.7986f, 38.69661f, 3.926991f },
    { -81.6875f, -791.7795f, 25.86889f, 3.926991f },
    { -75.52952f, -788.3438f, 26.0653f, 3.926991f },
    { -104.3299f, -806.0121f, 30.58083f, 3.926991f },
    { -87.6875f, -830.8108f, 39.29154f, 2.75762f },
    { -46.73611f, -821.1771f, 52.5815f, 3.193953f },
    { -69.06944f, -834.368f, 40.86119f, 3.193953f },
    { -68.94444f, -805.1528f, 40.82362f, 3.926991f },
    { -38.67708f, -816.1389f, 43.68202f, 3.926991f },
    { -46.09722f, -830.2518f, 43.00029f, 2.75762f },
    { -46.44965f, -809.7448f, 42.93429f, 3.926991f },
    { -54.49479f, -826.5833f, 42.19642f, 3.926991f },
    { -37.77257f, -824.493f, 43.78171f, 3.926991f },
    { -106.7882f, -827.8351f, 30.3655f, 3.926991f },
    { -85.05209f, -808.5243f, 39.47224f, 3.926991f },
    { -108.5208f, -840.7136f, 17.11709f, 3.926991f },
    { -74.0f, -813.632f, 40.37197f, 3.926991f },
    { -101.724f, -815.1875f, 38.20302f, 3.926991f },
    { -109.6736f, -832.7049f, 20.99191f, 3.926991f },
    { -93.49653f, -809.6979f, 38.80095f, 3.926991f },
    { -92.09202f, -843.8507f, 21.32712f, 3.926991f },
    { -82.74479f, -853.8368f, 17.44633f, 3.926991f },
    { -83.51563f, -847.0851f, 18.62521f, 3.926991f },
    { -77.3316f, -848.7101f, 16.88625f, 3.926991f },
    { -47.97917f, -851.7882f, 18.46356f, 3.926991f },
    { -54.41667f, -846.2222f, 22.62641f, 3.926991f },
    { -46.15799f, -843.5104f, 23.03055f, 3.926991f },
    { -32.24479f, -844.8195f, 19.15213f, 3.926991f },
    { -28.87847f, -840.0226f, 19.30344f, 3.926991f },
    { -31.54861f, -830.5191f, 23.84564f, 3.926991f },
    { -53.39583f, -808.4184f, 42.27031f, 2.75762f },
    { -59.65799f, -786.8472f, 18.00813f, 3.926991f },
    { -51.8559f, -788.4774f, 18.27221f, 3.926991f },
    { -115.3142f, -827.2327f, 20.94427f, 3.926991f },
    { -116.1042f, -835.6597f, 17.07181f, 3.926991f },
    { -17.43924f, -821.8785f, 19.89213f, 3.926991f },
    { -22.3125f, -807.7292f, 19.61356f, 3.926991f },
    { -17.77431f, -814.7327f, 19.87694f, 3.926991f },
    { -116.9809f, -803.1337f, 17.05497f, 3.926991f },
    { -122.8872f, -816.658f, 17.01834f, 3.926991f },
    { -65.53993f, -768.6545f, 28.01228f, 3.926991f },
    { -123.3351f, -807.2153f, 16.98381f, 3.926991f }
};
}

class boss_vanessa_vancleef : public CreatureScript
{
    public:
        boss_vanessa_vancleef() : CreatureScript("boss_vanessa_vancleef") { }

        struct boss_vanessa_vancleefAI : public BossAI
        {
            explicit boss_vanessa_vancleefAI(Creature* creature) : BossAI(creature, DATA_VANESSA)
            {
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
                for (uint32 mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_FEAR, MECHANIC_ROOT,
                    MECHANIC_FREEZE, MECHANIC_POLYMORPH, MECHANIC_HORROR, MECHANIC_SAPPED,
                    MECHANIC_CHARM, MECHANIC_DISORIENTED })
                    me->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_CONFUSE, true);
                me->setActive(true);
            }
            uint8 detonations = 0;
            uint8 phase = 0; // fight, detonation, last powder keg
            uint8 reinforcement = 0;
            uint32 wipeTimer = 1000;
            bool allowDeath = false;
            std::vector<uint64> flames;

            void Reset() OVERRIDE
            {
                _Reset();
                detonations = phase = reinforcement = 0;
                allowDeath = false;
                wipeTimer = 1000;
                flames.clear();
                me->SetReactState(REACT_DEFENSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveAurasDueToSpell(SPELL_VENGEANCE_OF_VANCLEEF);
                if (instance)
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                    me->SetVisible(instance->GetData(DATA_VANESSA_EVENT) == DONE);
                }
            }

            void ScheduleCombat()
            {
                events.ScheduleEvent(EVENT_BACKSLASH, 12000);
                events.ScheduleEvent(EVENT_DEFLECTION, 11000);
                if (!detonations)
                    events.ScheduleEvent(EVENT_ADDS_1, 14500);
            }

            void EnterCombat(Unit*) OVERRIDE
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                DoCastAOE(SPELL_VANESSA_ACHIEVEMENT, true);
                ScheduleCombat();
                DoZoneInCombat();
            }

            void KilledUnit(Unit* victim) OVERRIDE
            {
                if (victim->ToPlayer())
                    Talk(SAY_KILL);
            }

            void JustDied(Unit*) OVERRIDE
            {
                Talk(SAY_DEATH);
                _JustDied();
                summons.DespawnAll();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DamageTaken(Unit*, uint32& damage) OVERRIDE
            {
                auto hit = VanessaRules::ApplyHit(me->GetHealth(), me->GetMaxHealth(), damage,
                    detonations, phase != 0, allowDeath);
                damage = hit.damage;
                if (hit.transition == VanessaRules::Transition::None)
                    return;
                me->InterruptNonMeleeSpells(true);
                me->RemoveAurasDueToSpell(SPELL_DEADLY_BLADES);
                me->AttackStop();
                me->SetReactState(REACT_PASSIVE);
                events.Reset();
                if (detonations < 2)
                {
                    phase = 1;
                    ++detonations;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->GetMotionMaster()->MoveJump(-53.09028f, -819.5538f, 51.42455f, 15.0f, 18.0f);
                    Talk(detonations == 1 ? SAY_BOMB_1 : SAY_BOMB_2);
                    for (Position const& position : VanessaStage::RopePos)
                        if (Creature* rope = me->SummonCreature(49550, position, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 20000))
                            rope->CastSpell(rope, 95527, true);
                    events.ScheduleEvent(100, 5000);
                    events.ScheduleEvent(101, 12000);
                }
                else
                {
                    phase = 2;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, 96280, true);
                    events.ScheduleEvent(104, 10000);
                }
            }

            void JustSummoned(Creature* summon) OVERRIDE
            {
                // Ropes and fire are stage props, not combat reinforcements.
                if (summon->GetEntry() == 49550 || summon->GetEntry() == 51594)
                    summons.Summon(summon);
                else
                    BossAI::JustSummoned(summon);
            }

            void UpdateAI(uint32 diff) OVERRIDE
            {
                if (!me->IsInCombat())
                    return;
                if (wipeTimer <= diff)
                {
                    wipeTimer = 1000;
                    if (instance->IsWipe())
                    {
                        EnterEvadeMode();
                        return;
                    }
                }
                else
                    wipeTimer -= diff;
                // AttackStop intentionally clears the victim during detonations.
                // Continue advancing the stage even while Vanessa is passive.
                events.Update(diff);
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
                while (uint32 event = events.ExecuteEvent())
                {
                    switch (event)
                    {
                        case EVENT_BACKSLASH:
                            DoCast(me, SPELL_DEADLY_BLADES);
                            events.ScheduleEvent(EVENT_BACKSLASH, 25000);
                            break;
                        case EVENT_DEFLECTION:
                            if (me->GetHealthPct() > 25.0f)
                                DoCast(me, SPELL_DEFLECTION);
                            events.ScheduleEvent(EVENT_DEFLECTION, 30000);
                            break;
                        case EVENT_ADDS_1:
                            if (me->GetHealthPct() > 50.0f)
                            {
                                uint32 const entries[] = { 49850, 49852, 49854 };
                                me->SummonCreature(entries[reinforcement], addsPos[reinforcement]);
                                reinforcement = (reinforcement + 1) % 3;
                                events.ScheduleEvent(EVENT_ADDS_1, 10000);
                            }
                            break;
                        case 100:
                            for (Position const& position : VanessaStage::VanessaNightmareFirePos)
                                if (Creature* fire = me->SummonCreature(51594, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN))
                                {
                                    fire->RemoveAllAuras();
                                    fire->CastSpell(fire, 93484, true);
                                    flames.push_back(fire->GetGUID());
                                }
                            break;
                        case 101:
                            for (uint64 guid : flames)
                                if (Creature* fire = ObjectAccessor::GetCreature(*me, guid))
                                    fire->DespawnOrUnsummon();
                            flames.clear();
                            me->GetMotionMaster()->MoveJump(-66.64063f, -815.1962f, 40.94127f, 15.0f, 18.0f);
                            events.ScheduleEvent(102, 2000);
                            break;
                        case 102:
                            phase = 0;
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SetReactState(REACT_AGGRESSIVE);
                            if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO))
                            {
                                me->Attack(target, true);
                                me->GetMotionMaster()->MoveChase(target);
                            }
                            ScheduleCombat();
                            events.ScheduleEvent(103, 2400);
                            break;
                        case 103:
                            // The second detonation starts permanent stacking.
                            if (detonations == 2 || (!me->GetVictim() || !me->IsWithinMeleeRange(me->GetVictim())))
                                DoCast(me, SPELL_VENGEANCE_OF_VANCLEEF, true);
                            events.ScheduleEvent(103, 2400);
                            break;
                        case 104:
                            allowDeath = true;
                            DoCastAOE(SPELL_POWDER_EXPLOSION, true);
                            if (me->IsAlive())
                                me->Kill(me);
                            return;
                    }
                }
                if (!phase && UpdateVictim())
                    DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const OVERRIDE
        {
            return GetInstanceAI<boss_vanessa_vancleefAI>(creature);
        }
};

class npc_vanessa_vancleef_a_note_from_vanessa : public CreatureScript
{
    public:
        npc_vanessa_vancleef_a_note_from_vanessa() : CreatureScript("npc_vanessa_vancleef_a_note_from_vanessa") { }

        bool OnGossipHello(Player* /*player*/, Creature* creature) OVERRIDE
        {
            InstanceScript* instance = creature->GetInstanceScript();
            if (!instance || !creature->GetMap()->IsHeroic())
                return true;

            if (instance->GetBossState(DATA_CAPTAIN) != DONE)
                return true;

            if (instance->GetData(DATA_VANESSA_EVENT) != NOT_STARTED)
                return true;

            if (!creature->SummonCreature(NPC_VANESSA_SITTING, vanessaPos))
                return true;
            instance->SetData(DATA_VANESSA_EVENT, IN_PROGRESS);

            creature->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            creature->DespawnOrUnsummon(1000);
            return true;
        }
};

// Helpers for Vanessa's heroic nightmare. All are owned by the introduction
// controller so a wipe can remove the entire stage, including moving hazards.
class npc_vanessa_magma_trap : public CreatureScript
{
public:
    npc_vanessa_magma_trap() : CreatureScript("npc_vanessa_magma_trap") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 timer = 6000;
        bool descending = false;
        void OnCharmed(bool) OVERRIDE { }
        void IsSummonedBy(Unit*) OVERRIDE
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetDisableGravity(true);
            me->SetCanFly(true);
        }
        void GetPassengerExitPosition(Unit*, int8, Position& position) OVERRIDE
        {
            position.Relocate(-230.717f, -563.014f, 51.313f, 1.047f);
        }
        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            if (Player* player = passenger->ToPlayer())
                player->SetClientControl(apply ? static_cast<Unit*>(me) : static_cast<Unit*>(player), apply ? 0 : 1);
        }
        void MovementInform(uint32 type, uint32) OVERRIDE
        {
            if (type == POINT_MOTION_TYPE && descending)
                DoCast(me, 92424, true);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (descending)
                return;
            if (timer > diff)
                timer -= diff;
            else
            {
                descending = true;
                me->SetSpeed(MOVE_RUN, 0.2f);
                me->GetMotionMaster()->MovePoint(0, -205.7569f, -579.0972f, 35.98623f, false);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return GetInstanceAI<AI>(creature); }
};

class npc_vanessa_steam_valve : public CreatureScript
{
public:
    npc_vanessa_steam_valve() : CreatureScript("npc_vanessa_steam_valve") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        bool used = false;
        void OnSpellClick(Unit* clicker, bool& result) OVERRIDE
        {
            Creature* controller = me->ToTempSummon() ? me->ToTempSummon()->GetSummonerCreatureBase() : nullptr;
            if (used || !clicker->ToPlayer() || !controller || controller->AI()->GetData(0) != 1)
            {
                result = false;
                return;
            }
            used = true;
            me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->CastSpell(me, 92399, true);
            controller->AI()->DoAction(1);
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return GetInstanceAI<AI>(creature); }
};

class npc_vanessa_nightmare_actor : public CreatureScript
{
public:
    npc_vanessa_nightmare_actor() : CreatureScript("npc_vanessa_nightmare_actor") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 timer = 3600;
        uint32 pestilence = 10000;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;
            if (timer <= diff)
            {
                if (me->GetEntry() == 49670 || me->GetEntry() == 49674 || me->GetEntry() == 49681)
                    DoCastVictim(59304);
                timer = 3600;
            }
            else
                timer -= diff;
            if (me->GetEntry() == 49674)
            {
                if (pestilence <= diff)
                {
                    DoCastAOE(91939);
                    pestilence = 12000;
                }
                else
                    pestilence -= diff;
            }
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return GetInstanceAI<AI>(creature); }
};

class npc_vanessa_lightning_platter : public CreatureScript
{
public:
    npc_vanessa_lightning_platter() : CreatureScript("npc_vanessa_lightning_platter") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 timer = 0;
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (timer > diff)
                timer -= diff;
            else
            {
                // The eight native vehicle accessories carry Electrical Charge.
                me->GetMotionMaster()->MoveRotate(9000, ROTATE_DIRECTION_LEFT);
                timer = 9000;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return GetInstanceAI<AI>(creature); }
};


class npc_vanessa_vancleef_vanessa_sitting : public CreatureScript
{
    public:
        npc_vanessa_vancleef_vanessa_sitting() : CreatureScript("npc_vanessa_vancleef_vanessa_sitting") { }

        struct npc_vanessa_vancleef_vanessa_sittingAI : public ScriptedAI
        {
            explicit npc_vanessa_vancleef_vanessa_sittingAI(Creature* creature) : ScriptedAI(creature), summons(me), instance(me->GetInstanceScript())
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }
            SummonList summons;
            InstanceScript* instance;
            EventMap events;
            std::set<uint64> enemies;
            std::vector<uint64> participants;
            uint64 trap = 0;
            uint64 civilian = 0;
            uint32 elapsed = 0;
            uint32 checkTimer = 1000;
            uint32 hazardTimer = 2400;
            uint32 transition = 0;
            uint32 boardTimer = 1000;
            bool boardedTrap = false;
            uint8 stage = 0;
            uint8 valves = 0;
            bool stopped = false;
            bool clearing = false;

            void IsSummonedBy(Unit*) OVERRIDE
            {
                if (!IsHeroic() || !instance || instance->GetBossState(DATA_CAPTAIN) != DONE)
                {
                    me->DespawnOrUnsummon(100);
                    stopped = true;
                    return;
                }
                events.ScheduleEvent(EVENT_INTRO_1, 1000);
            }

            uint32 GetData(uint32) const OVERRIDE { return stage; }
            void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); summon->setActive(true); }

            Player* Participant(uint64 guid) { return ObjectAccessor::GetPlayer(*me, guid); }

            void RemoveNightmares(Player* player)
            {
                for (uint32 spell : { 92100u, 92113u, 92120u, 92559u, 92563u, 92565u, 92566u, 92567u, 92568u, 92604u })
                    player->RemoveAurasDueToSpell(spell);
            }

            void ClearStage()
            {
                clearing = true;
                enemies.clear();
                civilian = 0;
                summons.DespawnAll();
                trap = 0;
                clearing = false;
            }

            void Door(bool open)
            {
                if (GameObject* door = me->GetMap()->GetGameObject(instance->GetData64(GO_IRONCLAD_DOOR)))
                    door->SetGoState(open ? GOState::GO_STATE_ACTIVE_ALTERNATIVE : GOState::GO_STATE_READY);
            }

            void Abort()
            {
                if (stopped)
                    return;
                stopped = true;
                events.Reset();
                for (uint64 guid : participants)
                    if (Player* player = Participant(guid))
                    {
                        RemoveNightmares(player);
                        if (Creature* vehicle = player->GetVehicleCreatureBase())
                            if (vehicle->GetEntry() == 49454)
                                player->ExitVehicle();
                        player->SetClientControl(player, 1);
                    }
                ClearStage();
                Door(true);
                instance->SetData(DATA_VANESSA_EVENT, NOT_STARTED);
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEVEMENT_EVENT);
                me->GetMap()->SetWorldState(WORLDSTATE_VANCLEEF_VINDICATION, 0);
                me->SummonCreature(NPC_NOTE_FROM_VANESSA, notePos, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
                me->DespawnOrUnsummon(100);
            }

            Creature* Spawn(uint32 entry, Position const& position, bool enemy = false)
            {
                if (stopped)
                    return nullptr;
                Creature* actor = me->SummonCreature(entry, position, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
                if (!actor)
                {
                    Abort();
                    return nullptr;
                }
                if (entry == 49682)
                {
                    actor->setFaction(35);
                    actor->SetReactState(REACT_PASSIVE);
                    actor->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                }
                if (entry == 49534 || entry == 49535 || entry == 49536)
                {
                    actor->setFaction(35);
                    actor->SetReactState(REACT_PASSIVE);
                    actor->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                }
                if (enemy)
                {
                    actor->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC |
                        UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_STUNNED | UNIT_FLAG_DISABLE_MOVE);
                    actor->setFaction(14);
                    actor->SetReactState(REACT_AGGRESSIVE);
                }
                return actor;
            }

            void Required(uint32 entry, Position const& position, Creature* victim = nullptr)
            {
                if (Creature* enemy = Spawn(entry, position, true))
                {
                    enemies.insert(enemy->GetGUID());
                    if (victim)
                        enemy->AI()->AttackStart(victim);
                }
            }

            void SummonedCreatureDies(Creature* summon, Unit*) OVERRIDE
            {
                if (clearing || stopped)
                    return;
                if (summon->GetGUID() == civilian)
                {
                    Abort();
                    return;
                }
                if (enemies.erase(summon->GetGUID()) && enemies.empty())
                    transition = 1000;
            }

            void SummonedCreatureDespawn(Creature* summon) OVERRIDE
            {
                if (!clearing && !stopped && (enemies.count(summon->GetGUID()) || summon->GetGUID() == civilian))
                    Abort();
            }

            void Announce(uint8 text)
            {
                for (uint64 guid : participants)
                    if (Player* player = Participant(guid))
                        Talk(text, player);
            }

            void ChangeAura(uint32 spell)
            {
                for (uint64 guid : participants)
                    if (Player* player = Participant(guid))
                    {
                        RemoveNightmares(player);
                        player->CastSpell(player, 92113, true);
                        player->CastSpell(player, spell, true);
                    }
            }

            void BeginNightmare()
            {
                stage = 1;
                elapsed = 0;
                me->GetMap()->SetWorldState(WORLDSTATE_VANCLEEF_VINDICATION, 1);
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEVEMENT_EVENT);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEVEMENT_EVENT);
                Map::PlayerList const& players = me->GetMap()->GetPlayers();
                for (auto const& ref : players)
                    if (Player* player = ref.GetSource())
                        if (player->IsAlive())
                            participants.push_back(player->GetGUID());
                ChangeAura(92563);
                Creature* vehicle = Spawn(49454, { -205.7569f, -579.0972f, 42.98623f, 0.0f });
                if (!vehicle)
                    return;
                trap = vehicle->GetGUID();
                for (uint64 guid : participants)
                    if (Player* player = Participant(guid))
                    {
                        if (player->GetVehicleBase())
                            player->ExitVehicle();
                        player->NearTeleportTo(-205.7569f, -579.0972f, 42.98623f, 0.0f);
                    }
                Position const positions[] =
                {
                    { -199.1944f, -583.1545f, 37.33158f, 2.600541f },
                    { -201.809f, -572.6215f, 37.33158f, 4.171337f },
                    { -209.6823f, -585.8924f, 37.33158f, 0.9599311f },
                    { -212.3524f, -575.3976f, 37.33158f, 5.707227f }
                };
                for (Position const& position : positions)
                    Spawn(49457, position);
                Announce(20);
                Door(false);
            }

            void DoAction(int32 action) OVERRIDE
            {
                if (stage != 1 || action != 1 || stopped || ++valves != 4)
                    return;
                for (uint64 guid : participants)
                    if (Player* player = Participant(guid))
                    {
                        if (player->GetVehicleBase())
                            player->ExitVehicle();
                        player->SetClientControl(player, 1);
                        player->NearTeleportTo(-230.717f, -563.014f, 51.313f, 1.047f);
                    }
                transition = 1000;
            }

            void Advance()
            {
                ClearStage();
                ++stage;
                switch (stage)
                {
                    case 2:
                        ChangeAura(92565);
                        Announce(21);
                        for (Position const& position : VanessaStage::glubtokNightmareFireBunnyPos)
                            Spawn(51594, position);
                        Required(49670, { -174.8212f, -579.7552f, 19.39602f, 3.193953f });
                        break;
                    case 3:
                        ChangeAura(92566);
                        Announce(22);
                        Required(49674, { -172.6858f, -580.0469f, 19.39752f, 3.176499f });
                        for (Position const& position : VanessaStage::nightmareSkitterlingPos)
                            Spawn(49493, position, true);
                        for (Position const& position : VanessaStage::DarkwebDevourerPos)
                            Spawn(49494, position, true);
                        Spawn(49495, { -233.625f, -570.5868f, 19.3898f, 0.0f }, true);
                        break;
                    case 4:
                        ChangeAura(92567);
                        Announce(23);
                        for (Position const& position : VanessaStage::LightningPlatterPos)
                            Spawn(49520, position);
                        Required(49681, { -101.4549f, -663.6493f, 7.505813f, 1.850049f });
                        break;
                    case 5:
                    {
                        ChangeAura(92568);
                        Announce(24);
                        Door(true);
                        Spawn(49682, { -101.2135f, -663.4531f, 7.504823f, 1.867502f });
                        if (Creature* family = Spawn(49534, { -98.63194f, -721.6268f, 8.547067f, 1.53589f }))
                        {
                            civilian = family->GetGUID();
                            for (Position const& position : VanessaStage::EnragedWorgenEmmeSpawnPos)
                                Required(49532, position, family);
                        }
                        break;
                    }
                    case 6:
                        Announce(25);
                        if (Creature* family = Spawn(49535, { 5.239583f, -763.0868f, 9.800426f, 2.007129f }))
                        {
                            civilian = family->GetGUID();
                            for (Position const& position : VanessaStage::EnragedWorgenErikSpawnPos)
                                Required(49532, position, family);
                        }
                        break;
                    case 7:
                        Announce(26);
                        if (Creature* family = Spawn(49536, { -83.86406f, -775.2837f, 28.37906f, 1.710423f }))
                        {
                            civilian = family->GetGUID();
                            Required(49539, { -83.16319f, -774.9636f, 26.90351f, 1.710423f }, family);
                        }
                        break;
                    default:
                        Announce(27);
                        for (uint64 guid : participants)
                            if (Player* player = Participant(guid))
                                RemoveNightmares(player);
                        instance->SetData(DATA_VANESSA_EVENT, DONE);
                        if (Creature* boss = me->FindNearestCreature(NPC_VANESSA_VANCLEEF, 60.0f))
                            boss->SetVisible(true);
                        stopped = true;
                        me->DespawnOrUnsummon(1000);
                        break;
                }
            }

            void UpdateAI(uint32 diff) OVERRIDE
            {
                if (stopped)
                    return;
                if (stage)
                {
                    elapsed += diff;
                    if (elapsed > 300000)
                        me->GetMap()->SetWorldState(WORLDSTATE_VANCLEEF_VINDICATION, 0);
                    if (checkTimer <= diff)
                    {
                        checkTimer = 1000;
                        bool alive = false;
                        for (uint64 guid : participants)
                            if (Player* player = Participant(guid))
                                alive |= player->IsAlive();
                        if (!alive)
                        {
                            Abort();
                            return;
                        }
                    }
                    else
                        checkTimer -= diff;
                    if (stage == 1 && !boardedTrap)
                    {
                        if (boardTimer > diff)
                            boardTimer -= diff;
                        else
                        {
                            Creature* vehicle = ObjectAccessor::GetCreature(*me, trap);
                            bool ready = vehicle != nullptr;
                            for (uint64 guid : participants)
                                if (Player* player = Participant(guid))
                                    ready &= !player->IsBeingTeleported();
                            if (ready)
                            {
                                int8 seat = 0;
                                for (uint64 guid : participants)
                                    if (Player* player = Participant(guid))
                                        if (player->IsAlive())
                                            player->EnterVehicle(vehicle, seat++);
                                boardedTrap = true;
                            }
                            else if (elapsed > 15000)
                            {
                                Abort();
                                return;
                            }
                        }
                    }
                    if (transition)
                    {
                        if (transition <= diff)
                        {
                            transition = 0;
                            Advance();
                            return;
                        }
                        transition -= diff;
                    }
                    if (stage == 2)
                    {
                        if (hazardTimer <= diff)
                        {
                            std::vector<Player*> targets;
                            for (uint64 guid : participants)
                                if (Player* player = Participant(guid))
                                    if (player->IsAlive())
                                        targets.push_back(player);
                            if (!targets.empty())
                                me->CastSpell(targets[urand(0, uint32(targets.size() - 1))], 92189, true);
                            hazardTimer = 2400;
                        }
                        else
                            hazardTimer -= diff;
                    }
                    return;
                }
                events.Update(diff);
                while (uint32 event = events.ExecuteEvent())
                    switch (event)
                    {
                        case EVENT_INTRO_1: Talk(SAY_INTRO_1); events.ScheduleEvent(EVENT_INTRO_2, 5000); break;
                        case EVENT_INTRO_2: Talk(SAY_INTRO_2); events.ScheduleEvent(EVENT_INTRO_3, 8000); break;
                        case EVENT_INTRO_3: Talk(SAY_INTRO_3); events.ScheduleEvent(EVENT_INTRO_4, 8000); break;
                        case EVENT_INTRO_4: Talk(SAY_INTRO_4); events.ScheduleEvent(EVENT_INTRO_5, 5000); break;
                        case EVENT_INTRO_5:
                            Talk(SAY_INTRO_5);
                            DoCastAOE(SPELL_NOXIOUS_CONCOCTION);
                            events.ScheduleEvent(EVENT_INTRO_6, 5000);
                            break;
                        case EVENT_INTRO_6:
                            me->RemoveAurasDueToSpell(SPELL_SITTING);
                            me->GetMotionMaster()->MoveJump(centershipPos, 5.0f, 10.0f);
                            events.ScheduleEvent(EVENT_INTRO_7, 5000);
                            break;
                        case EVENT_INTRO_7: BeginNightmare(); break;
                    }
            }
        };

        CreatureAI* GetAI(Creature* creature) const OVERRIDE
        {
            return GetInstanceAI<npc_vanessa_vancleef_vanessa_sittingAI>(creature);
        }
};

// Backslash Targeting 92620
class spell_vanessa_vancleef_backslash_targeting : public SpellScriptLoader
{
    public:
        spell_vanessa_vancleef_backslash_targeting() : SpellScriptLoader("spell_vanessa_vancleef_backslash_targeting") { }

        class spell_vanessa_vancleef_backslash_targeting_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_vanessa_vancleef_backslash_targeting_SpellScript);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (!GetCaster() || !GetHitUnit())
                    return;

                GetCaster()->CastSpell(GetHitUnit(), SPELL_BACKSLASH, true);
            }

            void Register() OVERRIDE
            {
                OnEffectHitTarget += SpellEffectFn(spell_vanessa_vancleef_backslash_targeting_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const OVERRIDE
        {
            return new spell_vanessa_vancleef_backslash_targeting_SpellScript();
        }
};

class npc_vanessa_rope : public CreatureScript
{
public:
    npc_vanessa_rope() : CreatureScript("npc_vanessa_rope") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        uint64 rider = 0;
        uint32 timer = 0;
        uint32 age = 0;
        uint8 step = 0;
        Position landing;
        void OnCharmed(bool) OVERRIDE { }
        void GetPassengerExitPosition(Unit*, int8, Position& position) OVERRIDE { position.Relocate(landing); }
        void IsSummonedBy(Unit*) OVERRIDE
        {
            landing = *me;
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }
        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            if (!passenger->ToPlayer())
                return;
            if (apply)
            {
                rider = passenger->GetGUID();
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->RemoveAurasDueToSpell(95527);
                timer = 800;
            }
            else
            {
                passenger->ToPlayer()->SetClientControl(passenger, 1);
                me->DespawnOrUnsummon(100);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            age += diff;
            if (!rider)
            {
                if (age >= 12000)
                {
                    me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    me->DespawnOrUnsummon(100);
                }
                return;
            }
            Player* player = ObjectAccessor::GetPlayer(*me, rider);
            if (!player || player->GetVehicleBase() != me)
            {
                me->DespawnOrUnsummon(100);
                return;
            }
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            if (!step++)
            {
                player->SetClientControl(me, 0);
                me->SetDisplayId(11686);
                uint32 index = 0;
                for (uint32 i = 1; i < 5; ++i)
                    if (me->GetDistance(VanessaStage::RopePos[i]) < me->GetDistance(VanessaStage::RopePos[index]))
                        index = i;
                Position const* paths[] = { VanessaStage::RopePath1, VanessaStage::RopePath2,
                    VanessaStage::RopePath3, VanessaStage::RopePath4, VanessaStage::RopePath5 };
                Movement::PointsArray path;
                path.push_back(G3D::Vector3(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ()));
                for (uint32 i = 0; i < 5; ++i)
                    path.push_back(G3D::Vector3(paths[index][i].GetPositionX(), paths[index][i].GetPositionY(), paths[index][i].GetPositionZ()));
                Movement::MoveSplineInit swing(me);
                swing.MovebyPath(path);
                swing.SetFly();
                swing.SetSmooth();
                swing.SetVelocity(30.0f);
                // All five swings return after the deck fire has gone out,
                // even when a player grabs a rope immediately after it spawns.
                swing.SetDuration(age < 13000 ? std::max<uint32>(1000, 13000 - age) : 1000);
                timer = std::max<int32>(1000, swing.Launch()) + 100;
            }
            else
            {
                player->ExitVehicle();
                player->SetClientControl(player, 1);
                player->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(), landing.GetOrientation());
                me->DespawnOrUnsummon(100);
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return GetInstanceAI<AI>(creature); }
};


class player_deadmines_nightmare : public PlayerScript
{
public:
    player_deadmines_nightmare() : PlayerScript("player_deadmines_nightmare") { }
    static void Clear(Player* player)
    {
        for (uint32 spell : { 92100u, 92113u, 92120u, 92559u, 92563u, 92565u, 92566u, 92567u, 92568u, 92604u })
            player->RemoveAurasDueToSpell(spell);
    }
    void OnLogout(Player* player) OVERRIDE
    {
        if (Creature* vehicle = player->GetVehicleCreatureBase())
            if (vehicle->GetEntry() == 49454 || vehicle->GetEntry() == 49550)
            {
                Position landing;
                vehicle->GetPosition(&landing);
                vehicle->AI()->GetPassengerExitPosition(player, 0, landing);
                player->ExitVehicle();
                player->SetClientControl(player, 1);
                player->NearTeleportTo(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(), landing.GetOrientation());
            }
        if (player->HasAura(92113))
            Clear(player);
    }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        if (player->HasAura(92113))
        {
            Clear(player);
            if (player->GetMapId() == 36)
                player->NearTeleportTo(-16.0f, -383.0f, 61.0f, 3.1f);
        }
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId() != 36 && player->HasAura(92113))
            Clear(player);
    }
};


void AddSC_boss_vanessa_vancleef()
{
    new boss_vanessa_vancleef();
    new npc_vanessa_rope();
    new player_deadmines_nightmare();
    new npc_vanessa_magma_trap();
    new npc_vanessa_steam_valve();
    new npc_vanessa_nightmare_actor();
    new npc_vanessa_lightning_platter();
    new npc_vanessa_vancleef_a_note_from_vanessa();
    new npc_vanessa_vancleef_vanessa_sitting();
    new spell_vanessa_vancleef_backslash_targeting();
}
