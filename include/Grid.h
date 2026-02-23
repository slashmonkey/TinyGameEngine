#pragma once

#include "Mesh.h"

class Grid {
public:
  Grid(int halfSize = 10, float step = 1.0f);
  void draw() const;

private:
  Mesh mesh;
  int vertCount;
};
