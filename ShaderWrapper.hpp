#ifndef SHADER_WRAPPER_H_
#define SHADER_WRAPPER_H_

#include <memory>
#include <raylib.h>

class ShaderWrapper {
public:
  ShaderWrapper(const char *vsName, const char *fsName);
  ~ShaderWrapper();
  ShaderWrapper(const ShaderWrapper &other);
  void unloadShader();
  ShaderWrapper &operator=(const ShaderWrapper &other);
  ShaderWrapper(ShaderWrapper &&other) noexcept;
  ShaderWrapper &operator=(ShaderWrapper &&other) noexcept;
  const Shader &get() const;

private:
  static const int BUF_SIZE = 50;
  std::unique_ptr<Shader> shader;
  char *vsName;
  char *fsName;
};

#endif
