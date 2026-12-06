#include "Plants.hpp"
#include <algorithm>

Plants::Plants(const Shader &shader, GroundTiler &ground,
               const Texture &texture, const Camera &camera)
    : Object{shader}, ground{ground}, xMax{ground.getMaxX()},
      zMax{ground.getMaxZ()}, MAX_TREES{200}, TREE_DENSITY{100},
      texTree{texture}, camera{camera} {
  initTreeLocations(positions, ground, TREE_DENSITY, xMax, zMax, MAX_TREES);
}

int Plants::randInRange(int min, int max) {
  return min + (int)(rand() / (double)(RAND_MAX) * (max - min + 1));
}

bool Plants::checkValidTreePlacement(const Vector3 &oldPos,
                                     const Vector3 &newPos,
                                     const float MIN_DIST) {
  float dist = getDistance(oldPos.x, oldPos.z, newPos.x, newPos.z);
  return dist > MIN_DIST;
}

void Plants::initTreeLocations(
    std::vector<std::pair<Vector3, float>> &positions, GroundTiler &ground,
    float treeDensity, int xMax, int zMax, const int MAX_TREES) {

  const float heightOffset = 2.5f;
  const float fracBottom = 100.0f;
  treeDensity = std::max(0.0f, std::min(fracBottom, treeDensity));

  // generate a value in (0, 1)
  const float treeFactor = treeDensity / fracBottom;

  // O(n^2)...
  for (int i = 0; i < MAX_TREES;) {
    float randval = randInRange(0, 1);
    if (randval < treeFactor) {
      i++;
      float xPos = randInRange(-xMax / 2.0f, xMax / 2.0f);
      float zPos = randInRange(-zMax / 2.0f, zMax / 2.0f);
      float yPos = ground.getHeightAt(xPos, zPos) + heightOffset;

      Vector3 pos = (Vector3){xPos, yPos, zPos};

      bool flag = true;
      for (unsigned int j = 0; j < positions.size(); j++) {
        flag = checkValidTreePlacement(positions.at(j).first, pos, 20.0f);
      }

      /* std::cout << "flag is " << flag << std::endl; */
      if (flag) {
        positions.emplace_back(
            std::make_pair<Vector3, float>(std::move(pos), -1.0f));
      }
    }
  }
}

float Plants::getDistance(float x1, float z1, float x2, float z2) const {
  return std::sqrt((x1 - x2) * (x1 - x2) + (z1 - z2) * (z1 - z2));
}

void Plants::drawTreeLocations(
    const Texture &texTree,
    const std::vector<std::pair<Vector3, float>> &positions,
    const Camera &camera, const Shader &treeShader) const {

  int len = positions.size();
  /* for (int i = 0; i < len; i++) { */
  /*   positions.at(i).second = */
  /*       getDistance(camera.position.x, camera.position.z, */
  /*                   positions.at(i).first.x, positions.at(i).first.z); */
  /* } */

  /* auto cmp = [](const std::pair<Vector3, float> &a, */
  /*               const std::pair<Vector3, float> &b) { */
  /*   if (fabs(a.second - b.second) < 0.1) { */
  /*     return a.first.y > b.first.y; */
  /*   } */
  /*   return a.second > b.second; */
  /* }; */

  /* std::sort(positions.begin(), positions.end(), cmp); */

  BeginShaderMode(treeShader);
  for (int i = 0; i < len; i++) {
    float size = 10.0f; //(float)randInRange(MIN_TREE_SIZE, MAX_TREE_SIZE);
    DrawBillboard(camera, texTree, positions.at(i).first, size, WHITE);
  }
  EndShaderMode();
}

void Plants::draw() const {
  drawTreeLocations(texTree, positions, camera, shader);
}
