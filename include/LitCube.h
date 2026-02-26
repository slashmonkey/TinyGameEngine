#pragma once

#include "Mesh.h"

class LitCube {
public:
  LitCube();
  void draw() const;

private:
  Mesh mesh;
};
