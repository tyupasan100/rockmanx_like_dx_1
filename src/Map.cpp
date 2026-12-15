#include "Common.h"
#include <fstream>
#include <sstream>
#include <string>

Map::Map()
{
    for (int y = 0; y < MAP_H; ++y)
        for (int x = 0; x < MAP_W; ++x)
            tiles[y][x] = TileType::Air;

    if (!LoadMap("data/maps/stage01.csv"))
    {
        // 読み込み失敗時の処理
        OutputDebugStringA("Map Load Error\n");
    }
}

bool Map::LoadMap(const char* fileName)
{
    std::ifstream file(fileName);

    if (!file.is_open())
    {
        return false;
    }

    // 一時的なマップデータ
    TileType tempTiles[MAP_H][MAP_W];

    std::string line;

    for (int y = 0; y < MAP_H; ++y)
    {
        // 行が不足している場合
        if (!std::getline(file, line))
        {
            return false;
        }

        std::stringstream ss(line);
        std::string value;

        for (int x = 0; x < MAP_W; ++x)
        {
            // 列が不足している場合
            if (!std::getline(ss, value, ','))
            {
                return false;
            }

            // 数値変換
            std::stringstream valueStream(value);

            int tile;
            char extra;

            if (!(valueStream >> tile))
            {
                return false;
            }

            // 数値以外の余計な文字がないか確認
            if (valueStream >> extra)
            {
                return false;
            }

            // TileTypeの範囲確認
            if (tile < 0 || tile > 3)
            {
                return false;
            }

            tempTiles[y][x] = static_cast<TileType>(tile);
        }

        // 列が多すぎないか確認
        if (std::getline(ss, value, ','))
        {
            return false;
        }
    }

    // 余分な行がないか確認
    if (std::getline(file, line))
    {
        return false;
    }

    // ここまで成功した場合のみ本来のマップに反映
    for (int y = 0; y < MAP_H; ++y)
    {
        for (int x = 0; x < MAP_W; ++x)
        {
            tiles[y][x] = tempTiles[y][x];
        }
    }

    return true;
}

bool Map::IsInsideMap(int tx, int ty) const
{
    return tx >= 0 && tx < MAP_W &&
        ty >= 0 && ty < MAP_H;
}

bool Map::IsBlockAtPixel(int px, int py) const
{
	int tx = px / TILE_SIZE;
	int ty = py / TILE_SIZE;

	if (tx < 0 || tx >= MAP_W || ty < 0 || ty >= MAP_H)
		return false;

	return tiles[ty][tx] == TileType::Block;
}

int Map::GetGroundY(int px, int py) const
{
    if (px < 0 || py < 0)
    {
        return -1;
    }

    int tx = px / TILE_SIZE;
    int ty = py / TILE_SIZE;

    if (!IsInsideMap(tx, ty))
    {
        return -1;
    }

    TileType t = tiles[ty][tx];

    int localX = px % TILE_SIZE;

    switch (t)
    {
    case TileType::Block:
        return ty * TILE_SIZE;

    case TileType::SlopeUpRight:
        // 左=低い、右=高い
        return ty * TILE_SIZE + (TILE_SIZE - localX);

    case TileType::SlopeUpLeft:
        return ty * TILE_SIZE + localX +1;

    default:
        return -1;
    }
}

int Map::GetGroundX(int px, int py) const
{
    if (px < 0 || py < 0)
    {
        return -1;
    }

    int tx = px / TILE_SIZE;
    int ty = py / TILE_SIZE;

    if (!IsInsideMap(tx, ty))
    {
        return -1;
    }

    TileType t = tiles[ty][tx];

    int localY = py % TILE_SIZE;

    switch (t)
    {
    case TileType::Block:
        return tx * TILE_SIZE;

    case TileType::SlopeUpRight:
        // 左=低い、右=高い
        return tx * TILE_SIZE + (TILE_SIZE - localY - 1);

    case TileType::SlopeUpLeft:
        return tx * TILE_SIZE + localY;

    default:
        return -1;
    }
}

void Map::DrawMap(Camera& camera) const
{
    for (int y = 0; y < MAP_H; ++y)
    {
        for (int x = 0; x < MAP_W; ++x)
        {
            float Ex = camera.WorldToScreenX(x * TILE_SIZE);
            float Ey = camera.WorldToScreenY(y * TILE_SIZE);
            switch (tiles[y][x])
            {
            
            case TileType::Block:
                DrawBox(Ex, Ey, Ex + TILE_SIZE, Ey + TILE_SIZE, GetColor(100, 100, 100), TRUE);
                break;

            case TileType::SlopeUpRight:
                // 左=低い、右=高い
                DrawTriangle(Ex, Ey + TILE_SIZE, Ex + TILE_SIZE, Ey + TILE_SIZE, Ex + TILE_SIZE, Ey, GetColor(200, 100, 100), TRUE);
                break;

            case TileType::SlopeUpLeft:
                DrawTriangle(Ex, Ey, Ex + TILE_SIZE, Ey + TILE_SIZE, Ex, Ey + TILE_SIZE, GetColor(100, 100, 200), TRUE);
                break;

            default:
                break;
            }
        }
    }
}