#include "ShaderWrapper.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <rlgl.h>

ShaderWrapper::ShaderWrapper(const char *vs, const char *fs) {
  shader = nullptr;

  if (vs != NULL) {
    vsName = (char *)malloc(sizeof(char) * BUF_SIZE);
    strlcpy(vsName, vs, BUF_SIZE);
  } else {
    vsName = NULL;
  }

  if (fs != NULL) {
    fsName = (char *)malloc(sizeof(char) * BUF_SIZE);
    strlcpy(fsName, fs, BUF_SIZE);
  } else {
    fsName = NULL;
  }

  shader = std::make_unique<Shader>(LoadShader(vsName, fsName));
}

ShaderWrapper::~ShaderWrapper() {
  if (vsName != NULL) {
    free(vsName);
    vsName = NULL;
  }
  if (fsName != NULL) {
    free(fsName);
    fsName = NULL;
  }
}

void ShaderWrapper::unloadShader() {
  if (shader != nullptr && IsShaderValid(*shader)) {
    std::cout << "unloading shader with id " << shader->id << std::endl;
    UnloadShader(*shader);
    shader = nullptr;
  }
}

ShaderWrapper::ShaderWrapper(const ShaderWrapper &other)
    : ShaderWrapper{other.vsName, other.fsName} {}

ShaderWrapper &ShaderWrapper::operator=(const ShaderWrapper &other) {
  if (this != &other) {
    unloadShader();

    if (other.vsName != NULL) {
      if (vsName == NULL) {
        vsName = (char *)malloc(sizeof(char) * BUF_SIZE);
      }
      strlcpy(vsName, other.vsName, BUF_SIZE);
    } else {
      if (vsName != NULL) {
        free(vsName);
      }
      vsName = NULL;
    }

    if (other.fsName != NULL) {
      if (fsName == NULL) {
        fsName = (char *)malloc(sizeof(char) * BUF_SIZE);
      }
      strlcpy(fsName, other.fsName, BUF_SIZE);
    } else {
      if (fsName != NULL) {
        free(fsName);
      }
      fsName = NULL;
    }

    shader = std::make_unique<Shader>(LoadShader(vsName, fsName));
  }

  return *this;
}

ShaderWrapper::ShaderWrapper(ShaderWrapper &&other) noexcept {
  vsName = fsName = NULL;

  if (other.vsName != NULL) {
    if (vsName == NULL) {
      vsName = (char *)malloc(sizeof(char) * BUF_SIZE);
    }
    strlcpy(vsName, other.vsName, BUF_SIZE);
  } else {
    vsName = NULL;
  }

  if (other.fsName != NULL) {
    if (fsName == NULL) {
      fsName = (char *)malloc(sizeof(char) * BUF_SIZE);
    }
    strlcpy(fsName, other.fsName, BUF_SIZE);
  } else {
    fsName = NULL;
  }

  if (other.vsName != NULL) {
    free(other.vsName);
    other.vsName = NULL;
  }
  if (other.fsName != NULL) {
    free(other.fsName);
    other.fsName = NULL;
  }

  shader = std::move(other.shader);
}

ShaderWrapper &ShaderWrapper::operator=(ShaderWrapper &&other) noexcept {
  if (this != &other) {
    unloadShader();

    if (other.vsName != NULL) {
      if (vsName == NULL) {
        vsName = (char *)malloc(sizeof(char) * BUF_SIZE);
      }
      strlcpy(vsName, other.vsName, BUF_SIZE);
    } else {
      if (vsName != NULL) {
        free(vsName);
      }
      vsName = NULL;
    }

    if (other.fsName != NULL) {
      if (fsName == NULL) {
        fsName = (char *)malloc(sizeof(char) * BUF_SIZE);
      }
      strlcpy(fsName, other.fsName, BUF_SIZE);
    } else {
      if (fsName != NULL) {
        free(fsName);
      }
      fsName = NULL;
    }

    if (other.vsName != NULL) {
      free(other.vsName);
      other.vsName = NULL;
    }
    if (other.fsName != NULL) {
      free(other.fsName);
      other.fsName = NULL;
    }

    shader = std::move(other.shader);
  }

  return *this;
}

const Shader &ShaderWrapper::get() const {
  assert(shader != nullptr && IsShaderValid(*shader));
  return *shader;
}
