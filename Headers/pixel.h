#pragma once
#include "application.h"
#include "color.h"
#include "material.h"
#include "collision.h"
#include "gmath.h"

#include "imgui.h"

#include <cstdint>
#include <vector>
#include <memory>
#include <algorithm>
#include <random>

#include "layer.h"

class Pixel
{
public:
  Pixel();
  Pixel(int x, int y, Color col, Material mat);
  Pixel(const Pixel& pixel);
  
  Material material = DYNAMIC;
  Layer layer = DEFAULT;
  SDL_Rect position;
  Color color;

  bool moved = true;
  bool destroy = false;
  bool ignited = false;

  void save(std::ostream& out) const
  {
    out << static_cast<int>(material) << " "
        << position.x << " "
        << position.y << " "
        << position.w << " "
        << position.h << " "
        << color.red << " "
        << color.green << " "
        << color.blue << " "
        << color.alpha << " "
        << moved << "\n";
  }

  void load(std::istream& in)
  {
    int mat;
    in >> mat;
    material = static_cast<Material>(mat);

    in >> position.x
      >> position.y
      >> position.w
      >> position.h
      >> color.red
      >> color.green
      >> color.blue
      >> color.alpha
      >> moved;
  }

  /* 
    Change all this to take a 2D array
  */
  bool CheckCollision(std::vector<Pixel*>& nearby);
  bool CheckCollision(std::vector<Pixel*>& nearby, int xoffset, int yoffset);
  bool CheckCollision(std::vector<Pixel*>& nearby, int xoffset, int yoffset, Material materialLookup);

  void Update(std::vector<Pixel*>& nearby);
  void Draw(uint32_t* pixelBuffer, int bufferWidth);
private:
  int fuseTimer = 1;
  short lifetime;
  SDL_Point lastPosition;
  SDL_Point worldBorder;

  void Gravity(std::vector<Pixel*>& nearby);
  void Unstuck(std::vector<Pixel*>& nearby, int limit);
  void GasBehaviour(std::vector<Pixel*>& nearby);
  void Explode(std::vector<Pixel*>& nearby, int radius);
};
