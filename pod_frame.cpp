#include "pod_frame.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

kas::frame_t kas::frame(const p_t* pts, size_t sz)
{
  assert(sz > 0 && "sz should be atleast 1");
  int minx = pts[0].x, maxx = minx;
  int miny = pts[0].y, maxy = miny;
  for (size_t i = 1; i < sz; ++i) {
    const int x = pts[i].x;
    const int y = pts[i].y;
    minx = std::min(minx, x);
    maxx = std::max(maxx, x);
    miny = std::min(miny, y);
    maxy = std::max(maxy, y);
  }
  const p_t aa{minx, miny};
  const p_t bb{maxx, maxy};
  return {aa, bb};
}
size_t kas::cols(frame_t fr)
{
  return fr.bb.x - fr.aa.x + 1;
}
size_t kas::rows(frame_t fr)
{
  return fr.bb.y - fr.aa.y + 1;
}
kas::cell_t* kas::canvas(frame_t fr)
{
  return new cell_t[cols(fr) * rows(fr)];
}
void kas::out(std::ostream& os, frame_t fr, const cell_t* chs)
{
  for (size_t i = 0; i < rows(fr); ++i) {
    for (size_t j = 0; j < cols(fr); ++j) {
      const cell_t& cell = chs[i * cols(fr) + j];
      if (cell.occupied) {
        os << "\033[" << cell.color << "m" << cell.glyph << "\033[0m";
      } else {
        os << cell.glyph;
      }
    }
    os << "\n";
  }
}

void kas::draw(frame_t fr, cell_t* cnv,
 const p_t* pts, size_t size)
{
  size_t r = rows(fr);
  size_t c = cols(fr);
  for (size_t i = 0; i < r * c; ++i) {
    cnv[i] = {'.', 0, false};
  }
  for (size_t i = 0; i < size; ++i) {
    int x = pts[i].x;
    int y = pts[i].y;
    assert(fr.aa.x <= x && "fr.aa.x is minx");
    size_t dx = x - fr.aa.x;
    assert(y <= fr.bb.y && "fr.bb.y is maxy");
    size_t dy = fr.bb.y - y;
    cell_t& cell = cnv[dy * c + dx];
    if (cell.occupied) {
      cell.glyph = '@';
    } else {
      cell.glyph = pts[i].glyph;
    }
    cell.color = pts[i].color;
    cell.occupied = true;
  }
}
