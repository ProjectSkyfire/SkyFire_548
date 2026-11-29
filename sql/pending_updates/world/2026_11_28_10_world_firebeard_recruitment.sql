-- Restore the Firebeard recruitment camps, gryphon rescues, and aerial assault.
-- Creature GUIDs 1108600..1108799; existing event and rare pools are preserved.
-- Fallen Doyle riders and existing corpse states are retained. No locale changes.

INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(1108600,46850,0,1,0,0,35271,0,-3855.209961,-5733.100098,34.2981,5.69775,300,0.0,0,619920,0,0,0,0,0),
(1108601,46851,0,1,0,0,33346,0,-3780.899902,-5662.72998,36.699902,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108602,46851,0,1,0,0,33346,0,-3795.51001,-5716.410156,36.778801,2.42601,60,3.0,0,70946,0,1,0,0,0),
(1108603,46851,0,1,0,0,33346,0,-3819.629883,-5741.830078,28.076799,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108604,46851,0,1,0,0,33343,0,-3809.22998,-5756.709961,24.930201,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108605,46851,0,1,0,0,33435,0,-3805.469971,-5661.560059,41.0481,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108606,46851,0,1,0,0,33343,0,-3784.570068,-5649.540039,37.930401,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108607,46851,0,1,0,0,33343,0,-3856.820068,-5665.669922,48.145401,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108608,48002,0,1,0,0,35937,0,-3853.939941,-5663.490234,48.421799,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108609,48002,0,1,0,0,35937,0,-3840.070068,-5747.549805,28.4478,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108610,48004,0,1,0,0,35941,0,-3843.649902,-5662.720215,47.1152,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108611,48003,0,1,0,0,35939,0,-3808.969971,-5662.189941,41.565201,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108612,47312,0,1,0,0,35280,0,-3852.679932,-5730.299805,33.319901,0.0,300,0.0,0,85239,0,0,0,0,0),
(1108613,47312,0,1,0,0,35276,0,-3847.709961,-5738.209961,31.189899,0.0,300,0.0,0,85239,0,0,0,0,0),
(1108614,46808,0,1,0,0,35277,0,-3854.219971,-5735.319824,33.8134,0.0,300,0.0,0,85239,0,0,0,0,0),
(1108615,46851,0,1,0,0,33346,0,-3852.689941,-5736.109863,33.484798,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108616,46851,0,1,0,0,33435,0,-3783.449951,-5693.75,35.816101,3.21141,60,3.0,0,70946,0,1,0,0,0),
(1108617,48002,0,1,0,0,35938,0,-3815.820068,-5758.080078,24.8312,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108618,48002,0,1,0,0,35938,0,-3825.48999,-5669.060059,43.565399,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108619,48002,0,1,0,0,35938,0,-3798.909912,-5746.790039,26.1959,3.85718,300,3.0,0,70946,0,1,0,0,0),
(1108620,46851,0,1,0,0,33434,0,-3853.219971,-5661.490234,48.763599,4.50295,60,3.0,0,70946,0,1,0,0,0),
(1108621,47465,0,1,0,0,36080,0,-3841.77002,-5722.859863,34.013901,3.26377,300,0.0,0,70946,0,0,0,0,0),
(1108622,47465,0,1,0,0,36082,0,-3818.320068,-5717.689941,33.494202,1.39626,300,0.0,0,70946,0,0,0,0,0),
(1108623,48102,0,1,0,0,35975,0,-3815.26001,-5721.399902,51.852699,0.0,300,3.0,0,70946,0,1,0,0,0),
(1108624,46851,0,1,0,0,33434,0,-3819.98999,-5743.529785,27.764099,1.64061,60,3.0,0,70946,0,1,0,0,0),
(1108625,46851,0,1,0,0,33434,0,-3797.679932,-5720.330078,36.0228,2.37365,60,3.0,0,70946,0,1,0,0,0),
(1108626,46851,0,1,0,0,33434,0,-3796.120117,-5746.040039,26.219601,6.03884,60,3.0,0,70946,0,1,0,0,0),
(1108627,48053,0,1,0,0,35961,0,-3829.76001,-5765.680176,23.455099,4.2586,300,0.0,0,619920,0,0,0,0,0),
(1108628,48046,0,1,0,0,35958,0,-3863.97998,-5735.02002,34.361698,5.16617,300,0.0,0,619920,0,0,0,0,0),
(1108629,46806,0,1,0,0,35272,0,-3865.620117,-5736.890137,34.138199,5.63741,300,0.0,0,619920,0,0,0,0,0),
(1108630,46811,0,1,0,0,35283,0,-4274.080078,-5114.25,26.435699,5.13127,300,0.0,0,619920,0,0,0,0,0),
(1108631,46813,0,1,0,0,35284,0,-4273.580078,-5131.279785,26.7353,2.35619,30,0.0,0,85239,0,0,0,0,0),
(1108632,46977,0,1,0,0,17697,0,-4257.0,-5137.049805,27.065901,4.71239,300,3.0,0,85239,0,1,0,0,0),
(1108633,46812,0,1,0,0,35281,0,-4273.379883,-5116.180176,26.5208,1.90241,300,0.0,0,619920,0,0,0,0,0),
(1108634,46813,0,1,0,0,35285,0,-4259.430176,-5143.709961,26.9823,4.11898,30,0.0,0,85239,0,0,0,0,0),
(1108635,46813,0,1,0,0,35284,0,-4254.810059,-5149.200195,26.6752,1.72788,30,0.0,0,85239,0,0,0,0,0),
(1108636,46813,0,1,0,0,35286,0,-4260.100098,-5144.930176,26.809,1.11701,30,0.0,0,85239,0,0,0,0,0),
(1108637,46977,0,1,0,0,17697,0,-4292.629883,-5122.660156,33.026299,0.069813,300,3.0,0,85239,0,1,0,0,0),
(1108638,46977,0,1,0,0,35521,0,-4278.220215,-5139.740234,29.4716,1.06465,300,3.0,0,85239,0,1,0,0,0),
(1108639,46813,0,1,0,0,35282,0,-4274.509766,-5130.25,26.921801,5.35816,30,0.0,0,85239,0,0,0,0,0),
(1108640,46813,0,1,0,0,35284,0,-4254.899902,-5147.810059,26.6752,4.72984,30,0.0,0,85239,0,0,0,0,0),
(1108641,46977,0,1,0,0,35521,0,-4276.680176,-5115.569824,26.740601,5.42797,300,3.0,0,85239,0,1,0,0,0),
(1108642,46813,0,1,0,0,35284,0,-4251.080078,-5161.490234,24.5137,4.41568,30,0.0,0,85239,0,0,0,0,0),
(1108643,46813,0,1,0,0,35282,0,-4264.240234,-5082.870117,41.862202,6.24828,30,0.0,0,85239,0,0,0,0,0),
(1108644,46813,0,1,0,0,35285,0,-4262.77002,-5081.77002,41.873299,4.39823,30,0.0,0,85239,0,0,0,0,0),
(1108645,46813,0,1,0,0,35282,0,-4283.370117,-5106.049805,27.170799,0.314159,30,0.0,0,85239,0,0,0,0,0),
(1108646,46813,0,1,0,0,35286,0,-4268.439941,-5145.640137,27.1073,0.715585,30,0.0,0,85239,0,0,0,0,0),
(1108647,46813,0,1,0,0,35286,0,-4268.72998,-5157.600098,26.656,4.2586,30,0.0,0,85239,0,0,0,0,0),
(1108648,46939,0,1,0,0,35520,0,-4353.600098,-5506.02002,42.980701,1.13446,60,0.0,0,85239,0,0,0,0,0),
(1108649,46813,0,1,0,0,35285,0,-4258.089844,-5131.060059,26.559601,0.296706,30,0.0,0,85239,0,0,0,0,0),
(1108650,46939,0,1,0,0,17697,0,-4326.220215,-5712.25,31.863899,1.01229,60,0.0,0,85239,0,0,0,0,0),
(1108651,46813,0,1,0,0,35282,0,-4253.649902,-5162.569824,24.7393,5.95157,30,0.0,0,85239,0,0,0,0,0),
(1108652,46813,0,1,0,0,35284,0,-4253.589844,-5105.950195,19.9485,5.72468,30,0.0,0,85239,0,0,0,0,0),
(1108653,46813,0,1,0,0,35284,0,-4291.560059,-5124.470215,33.054901,0.15708,30,0.0,0,85239,0,0,0,0,0),
(1108654,46813,0,1,0,0,35284,0,-4275.740234,-5139.27002,29.272499,1.11701,30,0.0,0,85239,0,0,0,0,0),
(1108655,46968,0,1,0,0,17697,0,-4337.950195,-5590.649902,31.7768,2.19912,60,0.0,0,85239,0,0,0,0,0),
(1108656,46968,0,1,0,0,35521,0,-4365.290039,-5676.22998,44.563801,2.70526,60,0.0,0,85239,0,0,0,0,0),
(1108657,46810,0,1,0,0,35291,0,-4507.049805,-5659.330078,64.952301,4.93928,300,0,0,85239,0,0,0,0,0),
(1108658,47317,0,1,0,0,35288,0,-4525.819824,-5677.97998,64.285599,3.26377,300,0,0,85239,0,0,0,0,0),
(1108659,46809,0,1,0,0,35288,0,-4518.77002,-5704.419922,62.275398,5.84685,300,0,0,85239,0,0,0,0,0),
(1108660,47344,0,1,0,0,35548,0,-4538.450195,-5666.450195,66.679802,2.89725,300,0,0,85239,0,0,0,0,0),
(1108661,47344,0,1,0,0,35548,0,-4509.669922,-5658.560059,64.9505,1.72788,300,0,0,85239,0,0,0,0,0),
(1108662,47344,0,1,0,0,35548,0,-4521.560059,-5703.779785,62.335098,4.5204,300,0,0,85239,0,0,0,0,0),
(1108663,46810,0,1,0,0,35293,0,-4509.910156,-5690.080078,63.434799,5.42797,300,0,0,85239,0,0,0,0,0),
(1108664,46809,0,1,0,0,35289,0,-4516.430176,-5670.5,63.5023,0.279253,300,0,0,85239,0,0,0,0,0),
(1108665,46809,0,1,0,0,35289,0,-4520.740234,-5678.72998,63.644901,0.959931,300,0,0,85239,0,0,0,0,0),
(1108666,47344,0,1,0,0,35548,0,-4510.75,-5687.379883,63.509899,6.16101,300,0,0,85239,0,0,0,0,0),
(1108667,47344,0,1,0,0,17703,0,-4520.649902,-5681.029785,63.988499,0.488692,300,0,0,85239,0,0,0,0,0),
(1108668,46809,0,1,0,0,35290,0,-4529.259766,-5672.939941,64.975403,2.33874,300,0,0,85239,0,0,0,0,0),
(1108669,47344,0,1,0,0,35549,0,-4521.640137,-5670.779785,63.635601,0.593412,300,0,0,85239,0,0,0,0,0),
(1108670,47344,0,1,0,0,35548,0,-4527.580078,-5670.140137,64.628799,1.5708,300,0,0,85239,0,0,0,0,0),
(1108671,46810,0,1,0,0,35293,0,-4536.620117,-5664.049805,66.322304,2.18166,300,0,0,85239,0,0,0,0,0),
(1108672,47344,0,1,0,0,35549,0,-4526.589844,-5680.990234,64.534897,5.84685,300,0,0,85239,0,0,0,0,0),
(1108673,46984,0,1,0,0,34041,0,-4732.080078,-5297.890137,117.169998,0.785398,300,3.0,0,70946,8726,1,0,0,0),
(1108674,46969,0,1,0,0,17697,0,-4727.529785,-5294.310059,116.911003,3.4383,60,0.0,0,85239,0,0,0,0,0),
(1108675,46975,0,1,0,0,35365,0,-4724.529785,-5294.399902,116.636002,3.4383,60,0.0,0,42,0,0,0,0,0),
(1108676,46975,0,1,0,0,35365,0,-4729.169922,-5296.490234,116.82,3.4383,60,0.0,0,42,0,0,0,0,0),
(1108677,46975,0,1,0,0,35365,0,-4726.950195,-5292.149902,117.209999,3.4383,60,0.0,0,42,0,0,0,0,0),
(1108678,46975,0,1,0,0,35365,0,-4729.939941,-5293.580078,117.413002,3.4383,60,0.0,0,42,0,0,0,0,0),
(1108679,46984,0,1,0,0,2898,0,-4634.140137,-5461.330078,80.129501,5.32325,300,3.0,0,70946,8726,1,0,0,0),
(1108680,46969,0,1,0,0,35521,0,-4630.160156,-5467.419922,80.702003,1.06465,60,0.0,0,85239,0,0,0,0,0),
(1108681,46975,0,1,0,0,35365,0,-4632.410156,-5469.399902,80.507301,1.06465,60,0.0,0,42,0,0,0,0,0),
(1108682,46975,0,1,0,0,35365,0,-4630.450195,-5464.720215,80.479103,1.06465,60,0.0,0,42,0,0,0,0,0),
(1108683,46975,0,1,0,0,35365,0,-4629.109863,-5469.390137,80.716003,1.06465,60,0.0,0,42,0,0,0,0,0),
(1108684,46975,0,1,0,0,35365,0,-4627.899902,-5466.310059,80.694397,1.06465,60,0.0,0,42,0,0,0,0,0),
(1108685,46984,0,1,0,0,9349,0,-4616.589844,-5380.879883,83.991402,5.60251,300,3.0,0,70946,8726,1,0,0,0),
(1108686,46969,0,1,0,0,35521,0,-4610.850098,-5384.609863,83.367996,3.1765,60,0.0,0,85239,0,0,0,0,0),
(1108687,46975,0,1,0,0,35365,0,-4608.02002,-5385.660156,82.933998,3.1765,60,0.0,0,42,0,0,0,0,0),
(1108688,46975,0,1,0,0,35365,0,-4613.080078,-5386.140137,83.814201,3.1765,60,0.0,0,42,0,0,0,0,0),
(1108689,46975,0,1,0,0,35365,0,-4609.600098,-5382.75,83.083801,3.1765,60,0.0,0,42,0,0,0,0,0),
(1108690,46975,0,1,0,0,35365,0,-4612.890137,-5383.140137,83.611099,3.1765,60,0.0,0,42,0,0,0,0,0),
(1108691,46984,0,1,0,0,2898,0,-4458.25,-5513.790039,78.223999,-0.988222,300,3.0,0,70946,8726,1,0,0,0),
(1108692,47199,0,1,0,0,2892,0,-3899.310059,-5448.640137,87.9646,4.18879,60,0,0,56757,19024,0,0,0,0),
(1108693,47199,0,1,0,0,2890,0,-3905.800049,-5446.830078,88.056702,3.85718,60,0,0,56757,19024,0,0,0,0),
(1108694,50426,0,1,0,0,36787,0,-4054.300049,-5695.399902,111.419998,1.91148,300,0.0,0,77490,0,2,0,0,0),
(1108695,47241,0,1,0,0,35520,0,-4040.969971,-5612.129883,136.817993,1.91819,300,0.0,0,77490,0,2,0,0,0),
(1108696,47316,0,1,0,0,35535,0,-4106.52002,-5473.27002,104.239998,6.0094,300,0.0,0,77490,0,2,0,0,0),
(1108697,47316,0,1,0,0,17718,0,-4173.709961,-5592.890137,28.0534,2.09439,300,0.0,0,77490,0,0,1,0,0),
(1108698,50426,0,1,0,0,36788,0,-4213.120117,-5601.540039,23.9592,3.12414,300,0.0,0,77490,0,0,1,0,0),
(1108699,50426,0,1,0,0,36788,0,-4212.680176,-5604.850098,23.464199,3.01942,300,0.0,0,77490,0,0,1,0,0),
(1108700,47241,0,1,0,0,17697,0,-4199.709961,-5645.919922,29.8533,5.89921,300,0.0,0,77490,0,0,1,0,0),
(1108701,47241,0,1,0,0,35520,0,-4186.990234,-5633.009766,27.261,5.20108,300,0.0,0,77490,0,0,1,0,0),
(1108702,47316,0,1,0,0,35535,0,-4168.439941,-5594.160156,28.321301,2.25148,300,0.0,0,77490,0,0,1,0,0),
(1108703,47316,0,1,0,0,17718,0,-4165.859863,-5591.689941,28.888599,2.33874,300,0.0,0,77490,0,0,1,0,0),
(1108704,47241,0,1,0,0,35521,0,-4196.970215,-5643.27002,29.2421,5.77704,300,0.0,0,77490,0,0,1,0,0),
(1108705,47316,0,1,0,0,35534,0,-4163.029785,-5580.140137,29.9715,2.93215,300,0.0,0,77490,0,0,1,0,0),
(1108706,47316,0,1,0,0,35534,0,-4161.629883,-5583.859863,30.236,2.84489,300,0.0,0,77490,0,0,1,0,0),
(1108707,47241,0,1,0,0,35520,0,-4194.069824,-5641.27002,28.646299,5.79449,300,0.0,0,77490,0,0,1,0,0),
(1108708,50426,0,1,0,0,36788,0,-4209.669922,-5598.689941,24.186199,3.12414,300,0.0,0,77490,0,0,1,0,0),
(1108709,47241,0,1,0,0,35520,0,-4192.75,-5636.919922,27.851999,5.58505,300,0.0,0,77490,0,0,1,0,0),
(1108710,47199,0,1,0,0,2891,0,-3959.629883,-5712.859863,89.647003,1.8675,60,0,0,56757,19024,0,0,0,0),
(1108711,47199,0,1,0,0,2891,0,-3980.330078,-5516.080078,110.445999,2.02458,60,0,0,56757,19024,0,0,0,0),
(1108712,47199,0,1,0,0,2893,0,-3955.790039,-5706.02002,91.017899,1.5708,60,0,0,56757,19024,0,0,0,0),
(1108713,47199,0,1,0,0,2891,0,-3949.899902,-5468.52002,117.116997,5.42797,60,0,0,56757,19024,0,0,0,0),
(1108714,47199,0,1,0,0,2891,0,-4038.139893,-5490.970215,122.457001,1.91986,60,0,0,56757,19024,0,0,0,0),
(1108715,47199,0,1,0,0,2891,0,-4023.340088,-5514.629883,127.029999,5.44543,60,0,0,56757,19024,0,0,0,0),
(1108716,47199,0,1,0,0,2891,0,-3961.649902,-5473.419922,121.801003,3.97935,60,0,0,56757,19024,0,0,0,0),
(1108717,47199,0,1,0,0,2892,0,-4040.719971,-5516.330078,125.212997,4.69494,60,0,0,56757,19024,0,0,0,0),
(1108718,47199,0,1,0,0,2892,0,-3856.370117,-5597.970215,96.8311,2.93215,60,0,0,56757,19024,0,0,0,0),
(1108719,47199,0,1,0,0,2891,0,-3866.810059,-5601.049805,94.151497,2.84489,60,0,0,56757,19024,0,0,0,0),
(1108720,47199,0,1,0,0,2890,0,-4020.149902,-5507.029785,126.741997,0.034907,60,0,0,56757,19024,0,0,0,0),
(1108721,47199,0,1,0,0,2893,0,-4018.02002,-5625.5,113.722,4.66003,60,0,0,56757,19024,0,0,0,0),
(1108722,47199,0,1,0,0,2891,0,-3971.790039,-5512.52002,110.554001,1.13446,60,0,0,56757,19024,0,0,0,0),
(1108723,47199,0,1,0,0,2890,0,-4011.189941,-5607.009766,113.232002,1.23918,60,0,0,56757,19024,0,0,0,0),
(1108724,47199,0,1,0,0,2893,0,-4021.929932,-5490.390137,122.663002,0.907571,60,0,0,56757,19024,0,0,0,0),
(1108725,47199,0,1,0,0,2891,0,-4084.419922,-5484.080078,89.006897,3.9968,60,0,0,56757,19024,0,0,0,0),
(1108726,47199,0,1,0,0,2893,0,-4081.02002,-5470.149902,88.75,1.48353,60,0,0,56757,19024,0,0,0,0),
(1108727,47199,0,1,0,0,2890,0,-4073.320068,-5483.100098,90.5905,5.95157,60,0,0,56757,19024,0,0,0,0),
(1108728,47199,0,1,0,0,2890,0,-3958.560059,-5464.02002,120.850998,2.44346,60,0,0,56757,19024,0,0,0,0),
(1108729,47199,0,1,0,0,2892,0,-4060.169922,-5669.549805,87.373703,2.37365,60,0,0,56757,19024,0,0,0,0),
(1108730,47199,0,1,0,0,2891,0,-4048.360107,-5683.490234,86.752998,3.21141,60,0,0,56757,19024,0,0,0,0),
(1108731,47199,0,1,0,0,2892,0,-4047.290039,-5665.009766,85.909401,1.02974,60,0,0,56757,19024,0,0,0,0),
(1108732,47199,0,1,0,0,2891,0,-4026.090088,-5608.600098,114.727997,2.46091,60,0,0,56757,19024,0,0,0,0),
(1108733,46839,0,1,0,0,35316,0,-3974.320068,-5526.25,236.774002,1.79769,60,0,0,774900,89080,0,0,0,0),
(1108734,47199,0,1,0,0,2893,0,-3998.850098,-5683.680176,89.261803,2.54818,60,0,0,56757,19024,0,0,0,0),
(1108735,47199,0,1,0,0,2892,0,-3991.860107,-5680.149902,88.702202,1.67552,60,0,0,56757,19024,0,0,0,0)
ON DUPLICATE KEY UPDATE `id`=VALUES(`id`), `map`=VALUES(`map`), `spawnMask`=VALUES(`spawnMask`), `phaseId`=VALUES(`phaseId`), `phaseGroup`=VALUES(`phaseGroup`), `modelid`=VALUES(`modelid`), `equipment_id`=VALUES(`equipment_id`), `position_x`=VALUES(`position_x`), `position_y`=VALUES(`position_y`), `position_z`=VALUES(`position_z`), `orientation`=VALUES(`orientation`), `spawntimesecs`=VALUES(`spawntimesecs`), `spawndist`=VALUES(`spawndist`), `currentwaypoint`=VALUES(`currentwaypoint`), `curhealth`=VALUES(`curhealth`), `curmana`=VALUES(`curmana`), `MovementType`=VALUES(`MovementType`), `npcflag`=VALUES(`npcflag`), `unit_flags`=VALUES(`unit_flags`), `dynamicflags`=VALUES(`dynamicflags`);

INSERT INTO `creature_addon` (`guid`,`path_id`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
(1108600,0,0,0,1,0,NULL),
(1108601,0,0,0,1,0,'29266'),
(1108602,0,0,0,1,0,'29266'),
(1108603,0,0,0,1,0,'29266'),
(1108604,0,0,0,1,0,'29266'),
(1108605,0,0,0,1,0,'29266'),
(1108606,0,0,0,1,0,'29266'),
(1108607,0,0,0,1,0,'29266'),
(1108608,0,0,0,1,0,'29266'),
(1108609,0,0,0,1,0,'29266'),
(1108610,0,0,0,1,0,'29266'),
(1108611,0,0,0,1,0,'29266'),
(1108612,0,0,0,1,0,NULL),
(1108613,0,0,0,1,0,NULL),
(1108614,0,0,0,1,0,NULL),
(1108615,0,0,0,1,0,'29266'),
(1108616,0,0,0,1,0,'29266'),
(1108617,0,0,0,1,0,'29266'),
(1108618,0,0,0,1,0,'29266'),
(1108619,0,0,0,1,0,'29266'),
(1108620,0,0,1,1,0,NULL),
(1108621,0,0,0,1,0,'57626'),
(1108622,0,0,0,1,0,'57626'),
(1108623,0,0,0,1,0,NULL),
(1108624,0,0,8,1,0,NULL),
(1108625,0,0,1,1,0,NULL),
(1108626,0,0,0,1,0,NULL),
(1108627,0,0,65536,1,0,NULL),
(1108628,0,0,0,1,233,NULL),
(1108629,0,0,0,1,233,NULL),
(1108630,0,0,0,1,0,NULL),
(1108631,0,0,0,1,0,NULL),
(1108632,0,0,0,1,0,NULL),
(1108633,0,0,0,1,0,NULL),
(1108634,0,0,0,1,0,NULL),
(1108635,0,0,0,1,0,NULL),
(1108636,0,0,0,1,0,NULL),
(1108637,0,0,0,1,0,NULL),
(1108638,0,0,0,1,0,NULL),
(1108639,0,0,0,1,0,NULL),
(1108640,0,0,0,1,0,NULL),
(1108641,0,0,0,1,0,NULL),
(1108642,0,0,0,1,333,NULL),
(1108643,0,0,0,1,333,NULL),
(1108644,0,0,0,1,333,NULL),
(1108645,0,0,0,1,0,NULL),
(1108646,0,0,0,1,0,NULL),
(1108647,0,0,0,1,333,NULL),
(1108648,0,0,7,1,0,NULL),
(1108649,0,0,0,1,0,NULL),
(1108650,0,0,7,1,0,NULL),
(1108651,0,0,0,1,333,NULL),
(1108652,0,0,0,1,0,NULL),
(1108653,0,0,0,1,0,NULL),
(1108654,0,0,0,1,0,NULL),
(1108655,0,0,0,1,0,NULL),
(1108656,0,0,0,1,0,NULL),
(1108657,0,0,0,1,0,'29266'),
(1108658,0,0,0,1,0,'29266'),
(1108659,0,0,0,1,0,'29266'),
(1108660,0,0,0,1,0,'29266'),
(1108661,0,0,0,1,0,'29266'),
(1108662,0,0,0,1,0,'29266'),
(1108663,0,0,0,1,0,'29266'),
(1108664,0,0,0,1,0,'29266'),
(1108665,0,0,0,1,0,'29266'),
(1108666,0,0,0,1,0,'29266'),
(1108667,0,0,0,1,0,'29266'),
(1108668,0,0,0,1,0,'29266'),
(1108669,0,0,0,1,0,'29266'),
(1108670,0,0,0,1,0,'29266'),
(1108671,0,0,0,1,0,'29266'),
(1108672,0,0,0,1,0,'29266'),
(1108673,0,0,0,1,333,NULL),
(1108674,0,0,0,1,0,NULL),
(1108675,0,0,0,1,0,NULL),
(1108676,0,0,0,1,0,NULL),
(1108677,0,0,0,1,0,NULL),
(1108678,0,0,0,1,0,NULL),
(1108679,0,0,0,1,333,NULL),
(1108680,0,0,0,1,0,NULL),
(1108681,0,0,0,1,0,NULL),
(1108682,0,0,0,1,0,NULL),
(1108683,0,0,0,1,0,NULL),
(1108684,0,0,0,1,0,NULL),
(1108685,0,0,0,1,333,NULL),
(1108686,0,0,0,1,0,NULL),
(1108687,0,0,0,1,0,NULL),
(1108688,0,0,0,1,0,NULL),
(1108689,0,0,0,1,0,NULL),
(1108690,0,0,0,1,0,NULL),
(1108691,0,0,0,1,0,NULL),
(1108692,0,0,0,1,0,'88113'),
(1108693,0,0,0,1,0,'88113'),
(1108694,11086940,0,0,0,0,NULL),
(1108695,11086950,0,0,0,0,NULL),
(1108696,11086960,0,50331648,1,0,NULL),
(1108697,0,0,0,1,0,NULL),
(1108698,0,0,0,1,0,NULL),
(1108699,0,0,0,1,0,NULL),
(1108700,0,0,0,1,0,NULL),
(1108701,0,0,0,1,0,NULL),
(1108702,0,0,0,1,0,NULL),
(1108703,0,0,0,1,0,NULL),
(1108704,0,0,0,1,0,NULL),
(1108705,0,0,0,1,0,NULL),
(1108706,0,0,0,1,0,NULL),
(1108707,0,0,0,1,0,NULL),
(1108708,0,0,0,1,0,NULL),
(1108709,0,0,0,1,0,NULL),
(1108710,0,0,0,1,0,'88113'),
(1108711,0,0,0,1,0,'88113'),
(1108712,0,0,0,1,0,'88113'),
(1108713,0,0,0,1,0,'88113'),
(1108714,0,0,0,1,0,'88113'),
(1108715,0,0,0,1,0,'88113'),
(1108716,0,0,0,1,0,'88113'),
(1108717,0,0,0,1,0,'88113'),
(1108718,0,0,0,1,0,'88113'),
(1108719,0,0,0,1,0,'88113'),
(1108720,0,0,0,1,0,'88113'),
(1108721,0,0,0,1,0,'88113'),
(1108722,0,0,0,1,0,'88113'),
(1108723,0,0,0,1,0,'88113'),
(1108724,0,0,0,1,0,'88113'),
(1108725,0,0,0,1,0,'88113'),
(1108726,0,0,0,1,0,'88113'),
(1108727,0,0,0,1,0,'88113'),
(1108728,0,0,0,1,0,'88113'),
(1108729,0,0,0,1,0,'88113'),
(1108730,0,0,0,1,0,'88113'),
(1108731,0,0,0,1,0,'88113'),
(1108732,0,0,0,1,0,'88113'),
(1108733,0,0,0,1,0,NULL),
(1108734,0,0,0,1,0,NULL),
(1108735,0,0,0,1,0,NULL)
ON DUPLICATE KEY UPDATE `path_id`=VALUES(`path_id`), `mount`=VALUES(`mount`), `bytes1`=VALUES(`bytes1`), `bytes2`=VALUES(`bytes2`), `emote`=VALUES(`emote`), `auras`=VALUES(`auras`);

INSERT INTO `waypoint_data` (`id`,`point`,`position_x`,`position_y`,`position_z`,`orientation`,`delay`,`move_flag`,`action`,`action_chance`,`wpguid`) VALUES
(11086940,1,-3981.199951,-5442.370117,133.421005,0.0,0,0,0,100,0),
(11086940,2,-3951.51001,-5452.299805,133.313995,0.0,0,0,0,100,0),
(11086940,3,-3918.969971,-5468.100098,137.830994,0.0,0,0,0,100,0),
(11086940,4,-3909.830078,-5527.370117,143.723999,0.0,0,0,0,100,0),
(11086940,5,-3940.889893,-5579.430176,147.636002,0.0,0,0,0,100,0),
(11086940,6,-3949.790039,-5640.47998,140.375,0.0,0,0,0,100,0),
(11086940,7,-3945.449951,-5714.580078,118.192001,0.0,0,0,0,100,0),
(11086940,8,-4006.860107,-5739.919922,115.335999,0.0,0,0,0,100,0),
(11086940,9,-4055.090088,-5693.080078,111.716003,0.0,0,0,0,100,0),
(11086940,10,-4065.75,-5559.600098,139.751007,0.0,0,0,0,100,0),
(11086940,11,-4061.610107,-5486.200195,141.600998,0.0,0,0,0,100,0),
(11086940,12,-4040.820068,-5444.049805,135.264999,0.0,0,0,0,100,0),
(11086940,13,-4014.070068,-5434.259766,133.266998,0.0,0,0,0,100,0),
(11086940,14,-3981.199951,-5442.370117,133.421005,0.0,0,0,0,100,0),
(11086940,15,-3951.51001,-5452.299805,133.313995,0.0,0,0,0,100,0),
(11086940,16,-3918.969971,-5468.100098,137.830994,0.0,0,0,0,100,0),
(11086950,1,-3994.800049,-5462.799805,133.949005,0.0,0,0,0,100,0),
(11086950,2,-3972.530029,-5459.859863,132.608002,0.0,0,0,0,100,0),
(11086950,3,-3929.73999,-5469.180176,130.705994,0.0,0,0,0,100,0),
(11086950,4,-3896.179932,-5485.209961,127.526001,0.0,0,0,0,100,0),
(11086950,5,-3854.649902,-5531.72998,121.364998,0.0,0,0,0,100,0),
(11086950,6,-3850.610107,-5607.879883,114.117996,0.0,0,0,0,100,0),
(11086950,7,-3916.199951,-5650.439941,121.144997,0.0,0,0,0,100,0),
(11086950,8,-4006.429932,-5650.52002,135.630005,0.0,0,0,0,100,0),
(11086950,9,-4045.030029,-5597.819824,136.886993,0.0,0,0,0,100,0),
(11086950,10,-4038.449951,-5501.77002,138.623993,0.0,0,0,0,100,0),
(11086950,11,-3994.800049,-5462.799805,133.949005,0.0,0,0,0,100,0),
(11086950,12,-3972.530029,-5459.859863,132.608002,0.0,0,0,0,100,0),
(11086950,13,-3929.73999,-5469.180176,130.705994,0.0,0,0,0,100,0),
(11086960,1,-4059.409912,-5470.22998,107.029999,0.0,0,0,0,100,0),
(11086960,2,-4022.179932,-5472.959961,108.514,0.0,0,0,0,100,0),
(11086960,3,-3987.699951,-5499.52002,115.486,0.0,0,0,0,100,0),
(11086960,4,-3956.090088,-5530.310059,128.113998,0.0,0,0,0,100,0),
(11086960,5,-3940.179932,-5561.509766,137.440994,0.0,0,0,0,100,0),
(11086960,6,-3936.860107,-5609.740234,141.875,0.0,0,0,0,100,0),
(11086960,7,-3960.129883,-5651.75,126.414001,0.0,0,0,0,100,0),
(11086960,8,-3998.23999,-5685.290039,104.972,0.0,0,0,0,100,0),
(11086960,9,-4051.5,-5698.75,97.741898,0.0,0,0,0,100,0),
(11086960,10,-4093.77002,-5713.310059,97.730698,0.0,0,0,0,100,0),
(11086960,11,-4110.060059,-5735.27002,97.581802,0.0,0,0,0,100,0),
(11086960,12,-4084.97998,-5760.950195,97.600403,0.0,0,0,0,100,0),
(11086960,13,-4057.070068,-5742.220215,100.466003,0.0,0,0,0,100,0),
(11086960,14,-4038.590088,-5697.47998,111.396004,0.0,0,0,0,100,0),
(11086960,15,-4018.959961,-5627.75,124.528999,0.0,0,0,0,100,0),
(11086960,16,-4012.379883,-5570.930176,136.026993,0.0,0,0,0,100,0),
(11086960,17,-4017.429932,-5511.72998,141.692993,0.0,0,0,0,100,0),
(11086960,18,-4024.73999,-5462.040039,141.264008,0.0,0,0,0,100,0),
(11086960,19,-4050.610107,-5413.470215,132.942993,0.0,0,0,0,100,0),
(11086960,20,-4102.700195,-5407.339844,120.681,0.0,0,0,0,100,0),
(11086960,21,-4130.169922,-5443.040039,111.561996,0.0,0,0,0,100,0),
(11086960,22,-4108.109863,-5472.75,104.319,0.0,0,0,0,100,0),
(11086960,23,-4059.409912,-5470.22998,107.029999,0.0,0,0,0,100,0),
(11086960,24,-4022.179932,-5472.959961,108.514,0.0,0,0,0,100,0),
(11086960,25,-3987.699951,-5499.52002,115.486,0.0,0,0,0,100,0)
ON DUPLICATE KEY UPDATE `point`=VALUES(`point`), `position_x`=VALUES(`position_x`), `position_y`=VALUES(`position_y`), `position_z`=VALUES(`position_z`), `orientation`=VALUES(`orientation`), `delay`=VALUES(`delay`), `move_flag`=VALUES(`move_flag`), `action`=VALUES(`action`), `action_chance`=VALUES(`action_chance`), `wpguid`=VALUES(`wpguid`);

DELETE FROM `creature_queststarter` WHERE quest BETWEEN 27807 AND 27817 OR quest IN(27999,28233,28234);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(46805,27807),
(46805,27808),
(46805,27809),
(46811,27810),
(46812,27811),
(46811,27812),
(46850,27813),
(46806,27814),
(46850,27815),
(46805,27816),
(46804,27817),
(47317,27999),
(48046,28233),
(48053,28234)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);

DELETE FROM `creature_questender` WHERE quest BETWEEN 27807 AND 27817 OR quest IN(27999,28233,28234);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES
(46811,27807),
(47317,27808),
(46850,27809),
(46811,27810),
(46812,27811),
(46805,27812),
(46850,27813),
(46806,27814),
(46805,27815),
(46804,27816),
(46804,27817),
(46805,27999),
(48053,28233),
(48053,28234)
ON DUPLICATE KEY UPDATE `quest`=VALUES(`quest`);

DELETE FROM `creature_queststarter` WHERE `id`=46805 AND `quest`=27806;
UPDATE `quest_template` SET `PrevQuestId`=27806,`NextQuestId`=27810,`OfferRewardText`='Iain sent ya? You don''t look like a Firebeard to me. Why exactly should I be listenin'' to anything you say? ',`Details`='If we''re going to pull a full gryphon wing back together, we''re going to need to move fast to gather the survivors before they leave or get picked off. I''ve got a bead on a few groups of riders that stuck together. I''m leavin'' to find the Thundermar riders and the Moore riders shortly.$B$BThe Mullans were heading up west to the Crucible of Carnage last I saw. Go see if you can convince Duglas Mullan to join up with Keegan - he should owe him a favor or three.',`Objectives`='Speak to Duglas Mullan at the Crucible of Carnage.' WHERE `Id`=27807;

UPDATE `quest_template` SET `PrevQuestId`=27806,`NextQuestId`=27999,`OfferRewardText`='It seems the Doyles suffered the worst of the attacking Twilight drakes. It''s clear that they fought to the end: not a single rider''s footprint more than a few yards from his gryphon. It''s doubtful there were any survivors. ',`Details`='The Doyle riders were last spotted convergin'' in the trees to the south, on the border of the Obsidian Forest. They''re a stubborn bunch and are likely to take some convincin'' if they''re going to join up with us.$B$BYour best bet with Keeland Doyle is to tell''m Cailin Longfellow''s taken up shelter with us back at the town. Keeland''s got a good soft spot for her and she just might be enough to convince him to drag all his boys along.',`Objectives`='Speak to Keeland Doyle in the Highland Forest.' WHERE `Id`=27808;

UPDATE `quest_template` SET `PrevQuestId`=27806,`NextQuestId`=27813,`OfferRewardText`='Bout that time, eh? Help us wrap things up then. ',`Details`='I also need ya to seek out Mackay and his men on the other side of the Devouring Breach, at the Gorshak War Camp.$B$BThe Dragonmaw didn''t survive the initial onslaught, and Mackay''s lookin'' to ransack what he can of their camp to supply our fight. There shouldn''t be much convincin'' necessary, but they''ll likely want a hand wrappin'' things up there before they make their way back to Keegan.$B$BGive''m a boot in the arse from ol'' Iain if ya have to.',`Objectives`='Speak to Mackay Firebeard at the Gorshak War Camp.' WHERE `Id`=27809;

UPDATE `quest_template` SET `PrevQuestId`=27807,`NextQuestId`=27812,`OfferRewardText`='That''s the stuff! Not half bad. You''ve got a bit of fight in ya after all. ',`Details`='Keegan wants the Mullans to take wing with''m eh? If there''s a dwarf I''d fly for, he''d be it. Still, I don''t get why he''d be sendin'' an outsider to be recruitin'' me - not right polite by my standards.$B$BI''m guessin'' ya don''t last 20 seconds with any of my boys, at the bar or in the battlefield. Prove me wrong. Take one of''m down in a fight and then I''ll think about flyin'' with ol'' Keegan.',`Objectives`='Challenge and defeat one of the Mullan Gryphon Riders.' WHERE `Id`=27810;

UPDATE `quest_template` SET `PrevQuestId`=27807,`NextQuestId`=0,`OfferRewardText`='Good on you. I always feel like a part of me is missing when my gryphon isn''t nearby. I can''t speak for Duglas or the rest of the clan, but I''ll be ready to ride at Firebeard''s call. ',`Details`='Don''t let Duglas fool you, the Mullans have been itchin'' to take wing again, and if there''s anyone we''d do it for, it''s Firebeard.$B$BWe left our gryphons in the Highland Forest to the south to hunt and to get away from the sounds of battle for a bit. They deserved a rest.$B$BIf you want us back in the air soon, you''d do well to help us bring our gryphons back in.$B$BTake this piece of charred highland birch. We use it during training - as soon as they smell it, they''ll come straight back to us.',`Objectives`='Find 8 Mullan Gryphons and dispatch them back to their gryphon riders.' WHERE `Id`=27811;

UPDATE `quest_template` SET `PrevQuestId`=27810,`NextQuestId`=27816,`OfferRewardText`='Ya got the Mullans. Good news! They''re worth more than their weight in a fight, and they ain''t exactly skinny. ',`Details`='Your point''s made. Keegan can count on us. We''ll meet''m back at town as soon as all the boys are rallied up.$B$BYou''re tough for not bein'' a Wildhammer. Guess they breed''m good where you come from too.$B$BStill, haven''t seen ya drink yet. That''ll be the real test.',`Objectives`='Return the news on Clan Mullan to Iain Firebeard at the Firebeard Cemetery.' WHERE `Id`=27812;

UPDATE `quest_template` SET `PrevQuestId`=27809,`NextQuestId`=27815,`OfferRewardText`='That''s more like it. Let''s finish gatherin'' up supplies and get back to Keegan. ',`Details`='The Twilight sacked this town, killin'' most of the Dragonmaw that lived in it. A few survived though, and they''re not right keen on us takin'' liberties with their supplies.$B$BNot that that matters much.$B$BWell, I''m not right keen on them attackin'' my boys. Kill''m off, chase''m out - I don''t care, just get''m gone.',`Objectives`='Defeat 6 Dragonmaw Stragglers.' WHERE `Id`=27813;

UPDATE `quest_template` SET `PrevQuestId`=27809,`NextQuestId`=0,`OfferRewardText`='Yer a good lad.  Have me thanks and a little gold for yer troubles. ',`Details`='Stay back and forge more weapons?  Pah!  A Forgehammer has ne''er been afraid of battle!  Who needs the safety of home to make weapons?  Besides - there is oodles of raw material out here.  Those Dragonmaw weapons are worthless, but they can be smelted down to make actual weapons.  Bring me 8 Dragonmaw weapons so me daughter and I can forge real weapons out of them.',`Objectives`='Bring 8 Dragonmaw weapons to Brom Forgehammer at Gorshak War Camp.' WHERE `Id`=27814;

UPDATE `quest_template` SET `PrevQuestId`=27813,`NextQuestId`=27816,`OfferRewardText`='Hah! Looks like their raid went mighty well then. I''ll have to buy ol'' Forgehammer a round once we finish with this mess. ',`Details`='Cleaned up the camp and ran errands for Forgehammer?  Not bad for a wee $C.  Take these to Iain at Firebeard Cemetery, and he should reward you for a job well done.',`Objectives`='Bring Forgehammer''s weapons to Iain Firebeard at the Firebeard Cemetery.' WHERE `Id`=27815;

UPDATE `quest_template` SET `PrevQuestId`=27812,`NextQuestId`=27817,`OfferRewardText`='It seems you had some luck bringin'' riders back. Well timed too - we just pushed the elementals back, so we should have the arm room to lead an attack right away. Thank you, $n. You''re a good $r. ',`Details`='Shame about the Doyles. It''s a fair miracle that as many of us made it out as is though, so can''t count it as much of a surprise.$B$BThose louts at Thundermar are cowards. Even after tellin'' them it was Keegan askin'', they won''t set foot outside of their town. I did rope in the Moores though, so that''s at least three clans'' worth.$B$BKeegan wanted to hear from ya personally when you returned. Go find''m in town.',`Objectives`='Speak to Keegan Firebeard at Firebeard''s Patrol.' WHERE `Id`=27816;

UPDATE `quest_template` SET `PrevQuestId`=27816,`NextQuestId`=0,`OfferRewardText`='Now that''s how it''s done, lad! With a real gryphon wing back together, we can take the fight to the rest of the Twilight. You''re welcome to fly with us anytime. ',`Details`='Thanks to you and Iain, we''ve got enough riders together that we can take the fight back to the Twilight.$B$BWe''re trained to fight while ridin'', but a second rider to handle the Stormhammer tends to be more efficient. I thought you might enjoy the honor.$B$BPick your gryphon and join the fight. Best be quick about it though - we''re aimin'' to clear every last one of those Twilight off of those floatin'' rocks before the hour''s out.',`Objectives`='Kill 12 Twilight Stormbenders and Servias Windterror using one of the gryphons at Firebeard''s Patrol.' WHERE `Id`=27817;

UPDATE `quest_template` SET `PrevQuestId`=27808,`NextQuestId`=0,`OfferRewardText`='That''s a right shame. Stubborn as they were to speak to, they were just as stubborn in a fight. Would have been good to have ''em. Once this is done, we''ll have to send some boys out to bring them back for a proper send off. ',`Details`='It seems the Doyles already joined their last fight. Iain will want to know of their fate.',`Objectives`='Return the news of Clan Doyle to Iain Firebeard at the Firebeard Cemetery.' WHERE `Id`=27999;

UPDATE `quest_template` SET `PrevQuestId`=27809,`NextQuestId`=28234,`OfferRewardText`='Don''t be looking!  I''m not wearin'' me pants! ',`Details`='Me brother Bahrum has gone missing!$b$bHe was one of the first scouts in the area.  All the others have returned safely, but there be no sign of him.  Da says he''s just dawdlin'' somewhere, but he''s me only brother, and I promised me mum that I would keep him safe.  Will you please find him?',`Objectives`='Find Bahrum Forgehammer.' WHERE `Id`=28233;

UPDATE `quest_template` SET `PrevQuestId`=28233,`NextQuestId`=0,`OfferRewardText`='Thank you!  Now turn around so I can put''em on. ',`Details`='Why I be standing in the grain crate?  Long story short, there were hornets and some Dragonmaw that showed up at a bad time.  I got away safely, but the bastards took off with me legguards!$B$BMy sister made those for me from scratch, even engraved my name on...  I would die of shame if she found out I lost ''em.$B$BPlease find ''em for me - I saw the pant thief going into that fortress over there.  I''m going to stay here for *ahem* cover.$B$BAnd don''t be asking what a Wildhammer wears under his kilt!',`Objectives`='Find Bahrum''s legguards.' WHERE `Id`=28234;

UPDATE `quest_template` SET `SourceItemId`=62592,`RequiredSourceItemId1`=62592,`RequiredSourceItemCount1`=1 WHERE `Id`=27811;

UPDATE `quest_template` SET `SourceItemId`=66939 WHERE `Id`=27815;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN(19,20) AND (`SourceEntry` BETWEEN 27807 AND 27817 OR `SourceEntry` IN(27999,28233,28234));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19,0,27807,0,0,8,0,27806,0,0,0,0,'','Quest 27807 requires rewarded quest 27806'),
(20,0,27807,0,0,8,0,27806,0,0,0,0,'','Quest 27807 requires rewarded quest 27806'),
(19,0,27808,0,0,8,0,27806,0,0,0,0,'','Quest 27808 requires rewarded quest 27806'),
(20,0,27808,0,0,8,0,27806,0,0,0,0,'','Quest 27808 requires rewarded quest 27806'),
(19,0,27809,0,0,8,0,27806,0,0,0,0,'','Quest 27809 requires rewarded quest 27806'),
(20,0,27809,0,0,8,0,27806,0,0,0,0,'','Quest 27809 requires rewarded quest 27806'),
(19,0,27810,0,0,8,0,27807,0,0,0,0,'','Quest 27810 requires rewarded quest 27807'),
(20,0,27810,0,0,8,0,27807,0,0,0,0,'','Quest 27810 requires rewarded quest 27807'),
(19,0,27811,0,0,8,0,27807,0,0,0,0,'','Quest 27811 requires rewarded quest 27807'),
(20,0,27811,0,0,8,0,27807,0,0,0,0,'','Quest 27811 requires rewarded quest 27807'),
(19,0,27812,0,0,8,0,27810,0,0,0,0,'','Quest 27812 requires rewarded quest 27810'),
(19,0,27812,0,0,8,0,27811,0,0,0,0,'','Quest 27812 requires rewarded quest 27811'),
(20,0,27812,0,0,8,0,27810,0,0,0,0,'','Quest 27812 requires rewarded quest 27810'),
(20,0,27812,0,0,8,0,27811,0,0,0,0,'','Quest 27812 requires rewarded quest 27811'),
(19,0,27813,0,0,8,0,27809,0,0,0,0,'','Quest 27813 requires rewarded quest 27809'),
(20,0,27813,0,0,8,0,27809,0,0,0,0,'','Quest 27813 requires rewarded quest 27809'),
(19,0,27814,0,0,8,0,27809,0,0,0,0,'','Quest 27814 requires rewarded quest 27809'),
(20,0,27814,0,0,8,0,27809,0,0,0,0,'','Quest 27814 requires rewarded quest 27809'),
(19,0,27815,0,0,8,0,27813,0,0,0,0,'','Quest 27815 requires rewarded quest 27813'),
(19,0,27815,0,0,8,0,28234,0,0,0,0,'','Quest 27815 requires rewarded quest 28234'),
(20,0,27815,0,0,8,0,27813,0,0,0,0,'','Quest 27815 requires rewarded quest 27813'),
(20,0,27815,0,0,8,0,28234,0,0,0,0,'','Quest 27815 requires rewarded quest 28234'),
(19,0,27816,0,0,8,0,27812,0,0,0,0,'','Quest 27816 requires rewarded quest 27812'),
(19,0,27816,0,0,8,0,27815,0,0,0,0,'','Quest 27816 requires rewarded quest 27815'),
(20,0,27816,0,0,8,0,27812,0,0,0,0,'','Quest 27816 requires rewarded quest 27812'),
(20,0,27816,0,0,8,0,27815,0,0,0,0,'','Quest 27816 requires rewarded quest 27815'),
(19,0,27817,0,0,8,0,27816,0,0,0,0,'','Quest 27817 requires rewarded quest 27816'),
(20,0,27817,0,0,8,0,27816,0,0,0,0,'','Quest 27817 requires rewarded quest 27816'),
(19,0,27999,0,0,8,0,27808,0,0,0,0,'','Quest 27999 requires rewarded quest 27808'),
(20,0,27999,0,0,8,0,27808,0,0,0,0,'','Quest 27999 requires rewarded quest 27808'),
(19,0,28233,0,0,8,0,27809,0,0,0,0,'','Quest 28233 requires rewarded quest 27809'),
(20,0,28233,0,0,8,0,27809,0,0,0,0,'','Quest 28233 requires rewarded quest 27809'),
(19,0,28234,0,0,8,0,28233,0,0,0,0,'','Quest 28234 requires rewarded quest 28233'),
(20,0,28234,0,0,8,0,28233,0,0,0,0,'','Quest 28234 requires rewarded quest 28233')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`), `SourceEntry`=VALUES(`SourceEntry`), `SourceId`=VALUES(`SourceId`), `ElseGroup`=VALUES(`ElseGroup`), `ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`), `ConditionTarget`=VALUES(`ConditionTarget`), `ConditionValue1`=VALUES(`ConditionValue1`), `ConditionValue2`=VALUES(`ConditionValue2`), `ConditionValue3`=VALUES(`ConditionValue3`), `NegativeCondition`=VALUES(`NegativeCondition`), `ErrorTextId`=VALUES(`ErrorTextId`), `ScriptName`=VALUES(`ScriptName`), `Comment`=VALUES(`Comment`);

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mullan_challenger' WHERE `entry`=46813;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mullan_rescue_gryphon' WHERE `entry`=46939;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mullan_rescue_gryphon' WHERE `entry`=46968;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mullan_rescue_gryphon' WHERE `entry`=46969;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_mullan_trapper_binding' WHERE `entry`=46975;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_injured_straggler' WHERE `entry`=47465;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_launcher' WHERE `entry`=47241;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_launcher' WHERE `entry`=47316;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_launcher' WHERE `entry`=50426;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_mount' WHERE `entry`=47225;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_mount' WHERE `entry`=47315;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_mount' WHERE `entry`=50425;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_enemy' WHERE `entry`=46839;

UPDATE `creature_template` SET `AIName`='',`ScriptName`='npc_firebeard_assault_enemy' WHERE `entry`=47199;

UPDATE `creature_template` SET `AIName`='CombatAI' WHERE `entry` IN(46851,46984,48102);

UPDATE `creature_template` SET `npcflag`=1 WHERE `entry` IN(46813,46939,46968,46969,47465,47241,47316,50426);

UPDATE `creature_template` SET `InhabitType`=7 WHERE `entry` IN(47241,47316,50426,46839,47199);

UPDATE `creature_template` SET `unit_flags`=`unit_flags` & ~768 WHERE `entry`=46813;

UPDATE `creature_template` SET `RegenHealth`=0 WHERE `entry` IN(46939,46975);

UPDATE `creature_template` SET `VehicleId`=1255,`faction_A`=35,`faction_H`=35,`spell1`=87997,`spell2`=88027,`Health_mod`=10,`InhabitType`=7 WHERE `entry`=47225;

UPDATE `creature_template` SET `VehicleId`=1261,`faction_A`=35,`faction_H`=35,`spell1`=87997,`spell2`=88027,`Health_mod`=10,`InhabitType`=7 WHERE `entry`=47315;

UPDATE `creature_template` SET `VehicleId`=1419,`faction_A`=35,`faction_H`=35,`spell1`=87997,`spell2`=88027,`Health_mod`=10,`InhabitType`=7 WHERE `entry`=50425;

INSERT INTO `vehicle_template_accessory` (`entry`,`accessory_entry`,`seat_id`,`minion`,`description`,`summontype`,`summontimer`) VALUES
(47241,47229,0,1,'Gryphon pilot',6,0),
(47316,47313,0,1,'Gryphon pilot',6,0),
(50426,50427,0,1,'Gryphon pilot',6,0),
(47225,47229,0,1,'Gryphon pilot',6,0),
(47315,47313,0,1,'Gryphon pilot',6,0),
(50425,50427,0,1,'Gryphon pilot',6,0)
ON DUPLICATE KEY UPDATE `accessory_entry`=VALUES(`accessory_entry`), `seat_id`=VALUES(`seat_id`), `minion`=VALUES(`minion`), `description`=VALUES(`description`), `summontype`=VALUES(`summontype`), `summontimer`=VALUES(`summontimer`);

INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(87997,'spell_firebeard_storm_hammer'),
(88027,'spell_firebeard_storm_shield')
ON DUPLICATE KEY UPDATE `ScriptName`=VALUES(`ScriptName`);

UPDATE `creature_template` SET `lootid`=46851 WHERE `entry`=46851;

INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(46851,62511,-35,1,0,1,1)
ON DUPLICATE KEY UPDATE `item`=VALUES(`item`), `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`), `lootmode`=VALUES(`lootmode`), `groupid`=VALUES(`groupid`), `mincountOrRef`=VALUES(`mincountOrRef`), `maxcount`=VALUES(`maxcount`);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=46851 AND `SourceEntry`=62511;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(1,46851,62511,0,0,9,0,27814,0,0,0,0,'','Dragonmaw weapons require Anything We Can Get')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`), `SourceEntry`=VALUES(`SourceEntry`), `SourceId`=VALUES(`SourceId`), `ElseGroup`=VALUES(`ElseGroup`), `ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`), `ConditionTarget`=VALUES(`ConditionTarget`), `ConditionValue1`=VALUES(`ConditionValue1`), `ConditionValue2`=VALUES(`ConditionValue2`), `ConditionValue3`=VALUES(`ConditionValue3`), `NegativeCondition`=VALUES(`NegativeCondition`), `ErrorTextId`=VALUES(`ErrorTextId`), `ScriptName`=VALUES(`ScriptName`), `Comment`=VALUES(`Comment`);

UPDATE `creature_template` SET `lootid`=48102 WHERE `entry`=48102;

INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`,`mincountOrRef`,`maxcount`) VALUES
(48102,63374,-100,1,0,1,1)
ON DUPLICATE KEY UPDATE `item`=VALUES(`item`), `ChanceOrQuestChance`=VALUES(`ChanceOrQuestChance`), `lootmode`=VALUES(`lootmode`), `groupid`=VALUES(`groupid`), `mincountOrRef`=VALUES(`mincountOrRef`), `maxcount`=VALUES(`maxcount`);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=1 AND `SourceGroup`=48102 AND `SourceEntry`=63374;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(1,48102,63374,0,0,9,0,28234,0,0,0,0,'','Bahrum legguards require They Took Me Pants')
ON DUPLICATE KEY UPDATE `SourceGroup`=VALUES(`SourceGroup`), `SourceEntry`=VALUES(`SourceEntry`), `SourceId`=VALUES(`SourceId`), `ElseGroup`=VALUES(`ElseGroup`), `ConditionTypeOrReference`=VALUES(`ConditionTypeOrReference`), `ConditionTarget`=VALUES(`ConditionTarget`), `ConditionValue1`=VALUES(`ConditionValue1`), `ConditionValue2`=VALUES(`ConditionValue2`), `ConditionValue3`=VALUES(`ConditionValue3`), `NegativeCondition`=VALUES(`NegativeCondition`), `ErrorTextId`=VALUES(`ErrorTextId`), `ScriptName`=VALUES(`ScriptName`), `Comment`=VALUES(`Comment`);
