#pragma once


class Map 
{
public:
	Map();

	bool IsInsideMap(int tx, int ty) const;
	bool LoadMap(const char* filename);
	bool IsBlockAtPixel(int px, int py) const;
	int	 GetGroundY(int px, int py) const;
	int  GetGroundX(int px, int py) const;
	void DrawMap(Camera& camera) const;

private:
	TileType tiles[MAP_H][MAP_W];
};