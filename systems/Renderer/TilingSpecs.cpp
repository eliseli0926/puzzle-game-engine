//
// Created by Elise Li on 2026/8/15.
//

#include "Tiling.h"

void Tiling::LoadTiling(Game *game)
{
    std::vector<int> brickComplete = Cells({
            CellRange(3365, 3372),
            CellRange(3254, 3266),
            CellRange(3153, 3166),
            {3271, 3272, 3171, 3172, 3053, 3054, 2953, 2954},
            CellRange(3065, 3072),
            CellRange(2966, 2972),
            CellRange(2852, 2871),
            CellRange(2751, 2770),
            CellRange(2650, 2669),
            CellRange(2548, 2568),
            CellRange(2445, 2468),
            CellRange(2345, 2368),
            CellRange(2245, 2267),
            CellRange(2145, 2167),
            CellRange(2045, 2066),
            CellRange(1945, 1963),
            CellRange(1845, 1862),
            CellRange(1745, 1762),
            CellRange(1645, 1661),
            CellRange(1545, 1561),
            CellRange(1445, 1461),
            CellRange(1345, 1361),
        });
    std::vector<int> brickRight1 = { 3373, 3073, 2569, 2067, 1462 };
    std::vector<int> brickRight2 = { 3273, 2771, 2469, 1662, 1362 };
    std::vector<int> brickRight3 = { 3173, 2369, 1863, 1562 };
    std::vector<int> brickLeft1 = { 1444, 1844, 2044, 2444 };
    std::vector<int> brickLeft2 = { 1544, 1744, 2144, 2344 };
    std::vector<int> brickLeft3 = { 1644, 1944, 2244, 2750 };
    std::vector<int> brickTop1 = { 3472, 2546, 2545 };
    std::vector<int> brickTop2 = { 3471, 2547, 2649 };
    std::vector<int> brickTop3 = { 2648, 2851 };
    std::vector<int> brickBottom1 = { 2268, 1965, 1246, 1250, 1252, 1254, 1259 };
    std::vector<int> brickBottom2 = { 1964, 1247, 1249, 1253, 1256, 1258, 1260 };
    std::vector<int> brickBottom3 = { 2670, 1966, 1261, 1248, 1251, 1255, 1257 };
    std::vector<int> brickTopRight = { 3473 };
    std::vector<int> brickTopLeft = { 2850, 2544 };
    std::vector<int> brickBottomLeft = { 1245, 1344 };
    std::vector<int> brickBottomRight = { 2973, 2872, 2671, 2269, 1763, 1967, 1262 };

    DrawGround(game, brickComplete, game->brickRoadCompleteSpriteId);
    DrawGround(game, brickRight1, game->brickRoadRight1SpriteId);
    DrawGround(game, brickRight2, game->brickRoadRight2SpriteId);
    DrawGround(game, brickRight3, game->brickRoadRight3SpriteId);
    DrawGround(game, brickLeft1, game->brickRoadLeft1SpriteId);
    DrawGround(game, brickLeft2, game->brickRoadLeft2SpriteId);
    DrawGround(game, brickLeft3, game->brickRoadLeft3SpriteId);
    DrawGround(game, brickTop1, game->brickRoadTop1SpriteId);
    DrawGround(game, brickTop2, game->brickRoadTop2SpriteId);
    DrawGround(game, brickTop3, game->brickRoadTop3SpriteId);
    DrawGround(game, brickBottom1, game->brickRoadBottom1SpriteId);
    DrawGround(game, brickBottom2, game->brickRoadBottom2SpriteId);
    DrawGround(game, brickBottom3, game->brickRoadBottom3SpriteId);
    DrawGround(game, brickTopRight, game->brickRoadTopRightSpriteId);
    DrawGround(game, brickTopLeft, game->brickRoadTopLeftSpriteId);
    DrawGround(game, brickBottomLeft, game->brickRoadBottomLeftSpriteId);
    DrawGround(game, brickBottomRight, game->brickRoadBottomRightSpriteId);

    DrawGroundFillRemaining(game,
        Cells({
            brickComplete, brickBottomRight, brickBottomLeft, brickTopRight, brickTopLeft,
            brickRight1,  brickRight2,  brickRight3,
            brickTop1,  brickTop2,  brickTop3,
            brickBottom1, brickBottom2, brickBottom3,
            brickLeft1,  brickLeft2,  brickLeft3,
        }),
        game->asphaltRoadSpriteId);

    DrawSidewalk(game);
}