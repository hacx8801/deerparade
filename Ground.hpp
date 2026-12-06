#ifndef GROUND_H_
#define GROUND_H_

#include "Object.hpp"
#include <cmath>
#include <memory>
#include <raymath.h>
#include <string>
#include <vector>

class Ground : public Object {
public:
  Ground(const Shader &shader, std::shared_ptr<Texture2D> &grass);
  Ground(const Shader &shader, int width, int length, int xIdx, int zIdx,
         Vector3 origin, std::shared_ptr<Texture2D> &grass);
  Ground(const Ground &other);
  Ground &operator=(Ground &&ground);
  void unloadResources();
  void draw() const override;
  Vector3 touchesGround(Vector3 objectPos) const;
  float getHeightAt(const float xPosition, const float zPosition) const;
  const Vector3 &getOrigin() const;

private:
  std::unique_ptr<Model> planeModel;
  std::unique_ptr<Mesh> planeMesh;
  std::unique_ptr<Image> perlinNoiseImage;
  std::vector<float> planeHeights;
  int meshWidth;
  int meshLength;
  Texture2D texture;
  Vector3 origin;
  std::shared_ptr<Texture2D> &grass;

  int leastGreaterTwo(int n);
  void drawPlaneHeights(int width, int height, int numSamples) const;
  void initModel(Image &perlinNoiseImage);
  void initPlaneHeights(const Image &perlinNoiseImage, const int numSamples);
};

#endif
