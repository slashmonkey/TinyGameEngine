#pragma once

#include "Mesh.h"

class Cube {
public:
  Cube();
  void draw() const;

private:
  Mesh mesh;
};
