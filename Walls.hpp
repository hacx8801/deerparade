#ifndef WALLS_H_
#define WALLS_H_

#include "ShaderWrapper.hpp"
#include <raylib.h>
#include <rlgl.h>
#include <vector>

void initWallList(std::vector<std::vector<Vector3>> &wallList, float width,
                  float length, float height);

void drawWallList(std::vector<std::vector<Vector3>> wallList,
                  const ShaderWrapper &shader, Texture &texBrick, float width,
                  float length, float height);

void drawWall(const std::vector<Vector3> &points, const ShaderWrapper &shader,
              Texture &texBrick, float width, float length, float height);

#endif
