#ifndef PLANTS_H_
#define PLANTS_H_

#include "GroundTiler.hpp"
#include "Object.hpp"
#include <vector>

class Plants : public Object {
public:
  Plants(const Shader &shader, GroundTiler &ground, const Texture &texTree,
         const Camera &camera);

  int randInRange(int min, int max);

  bool checkValidTreePlacement(const Vector3 &oldPos, const Vector3 &newPos,
                               const float MIN_DIST);

  void initTreeLocations(std::vector<std::pair<Vector3, float>> &positions,
                         GroundTiler &ground, float treeDensity, int xMax,
                         int zMax, const int MAX_TREES);

  float getDistance(float x1, float z1, float x2, float z2) const;

  void
  drawTreeLocations(const Texture &texTree,
                    const std::vector<std::pair<Vector3, float>> &positions,
                    const Camera &camera, const Shader &treeShader) const;
  virtual void draw() const override;

private:
  GroundTiler &ground;
  std::vector<std::pair<Vector3, float>> positions;
  const float xMax;
  const float zMax;
  const int MAX_TREES;
  const int TREE_DENSITY;
  const Texture &texTree;
  const Camera &camera;
};

#endif
