#ifndef OBJECT_H_
#define OBJECT_H_

#include <raylib.h>
#include <rlgl.h>

class Object {
public:
  // pure virtual function
  Object(const Shader &shader) { this->shader = shader; };
  ~Object() = default;
  virtual void draw() const = 0;
  virtual void setShader(const Shader &shader);
  virtual const Shader getShader() const;
  virtual void setPosition(Vector3 position);
  virtual Vector3 getPosition() const;

protected:
  Shader shader;

private:
  Vector3 position;
};

#endif
