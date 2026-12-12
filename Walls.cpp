#include "Walls.hpp"
#include <cmath>

void initWallList(std::vector<std::vector<Vector3>> &wallList, float wallWidth,
                  float wallLength, float wallHeight) {

  const float minY = -2.0f;

  /* top bounding wall */
  wallList.emplace_back(
      std::vector<Vector3>{{-wallWidth / 2.0f, minY, wallLength / 2.0f},
                           {-wallWidth / 2.0f, wallHeight, wallLength / 2.0f},
                           {wallWidth / 2.0f, minY, wallLength / 2.0f},
                           {wallWidth / 2.0f, wallHeight, wallLength / 2.0f}});
  /* bottom bounding wall */
  wallList.emplace_back(std::vector<Vector3>{
      {wallWidth / 2.0f, minY, -wallLength / 2.0f},
      {wallWidth / 2.0f, wallHeight, -wallLength / 2.0f},
      {-wallWidth / 2.0f, minY, -wallLength / 2.0f},
      {-wallWidth / 2.0f, wallHeight, -wallLength / 2.0f}});

  /* left bounding wall */
  wallList.emplace_back(
      std::vector<Vector3>{{-wallWidth / 2.0f, minY, -wallLength / 2.0f},
                           {-wallWidth / 2.0f, wallHeight, -wallLength / 2.0f},
                           {-wallWidth / 2.0f, minY, wallLength / 2.0f},
                           {-wallWidth / 2.0f, wallHeight, wallLength / 2.0f}});

  /* right bounding wall */
  wallList.emplace_back(
      std::vector<Vector3>{{wallWidth / 2.0f, minY, wallLength / 2.0f},
                           {wallWidth / 2.0f, wallHeight, wallLength / 2.0f},
                           {wallWidth / 2.0f, minY, -wallLength / 2.0f},
                           {wallWidth / 2.0f, wallHeight, -wallLength / 2.0f}});
}

void drawWallList(std::vector<std::vector<Vector3>> wallList,
                  const ShaderWrapper &shader, Texture &texBrick, float width,
                  float length, float height) {
  int wallCount = wallList.size();

  for (int i = 0; i < wallCount; i++) {
    drawWall(wallList.at(i), shader, texBrick, width, length, height);
  }
}

void drawWall(const std::vector<Vector3> &points, const ShaderWrapper &shader,
              Texture &texBrick, float width, float length, float height) {

  BeginShaderMode(shader.get());
  rlActiveTextureSlot(0);
  rlEnableTexture(texBrick.id);

  int loc = GetShaderLocation(shader.get(), "brick");

  int pointCount = points.size();

  SetShaderValueTexture(shader.get(), loc, texBrick);

  if (pointCount < 3)
    return; // Security check

  rlBegin(RL_TRIANGLES);

  float wallLength = fabs(points.at(0).x - points.at(2).x);
  float wallWidth = fabs(points.at(0).z - points.at(2).z);
  const float TEX_WIDTH = 5.0f;
  const float endTexCoord = std::max(wallLength, wallWidth) / TEX_WIDTH;

  float wallHeight = fabs(points.at(0).y - points.at(1).y);
  const float TEX_HEIGHT = 5.0f;
  const float botTexCoord = wallHeight / TEX_HEIGHT;

  for (int i = 2; i < pointCount; i++) {
    if ((i % 2) == 0) {
      rlTexCoord2f(endTexCoord, botTexCoord);
      rlVertex3f(points[i].x, points[i].y, points[i].z);

      rlTexCoord2f(0, botTexCoord);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);

      rlTexCoord2f(0, 0);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
    } else {
      rlTexCoord2f(endTexCoord, 0);
      rlVertex3f(points[i].x, points[i].y, points[i].z);
      rlTexCoord2f(endTexCoord, botTexCoord);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
      rlTexCoord2f(0, 0);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);
    }
  }
  rlEnd();

  EndShaderMode();
}
