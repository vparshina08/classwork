#include <iostream>
#include <cstddef>
#include <cassert>
#include "paint.hpp"
int main() {
  int ret = 0;
  using kas::IDraw;
  using kas::Pt;
  using kas::Rectangle;
  using kas::p_t;
  using kas::frame_t;
  using kas::cell_t;
  constexpr size_t SIZE = 5;
  IDraw* shps[SIZE] = {};
  p_t* dots[1] = {};
  cell_t* cnv = nullptr;
  try {
    shps[0] = new Pt(p_t{1, 2});
    shps[1] = new Pt(p_t{6, 7});
    shps[2] = new Pt(p_t{-2, -4});
    shps[3] = new Rectangle(p_t{-1, -2}, p_t{4, 3});
    shps[4] = new Pt(p_t{4, 1});
    size_t sz = 0;
    points(shps, SIZE, dots, sz);
    assert(sz == 24 && "bad points extraction");
    assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
    assert(dots[0][0].glyph == '*' && "bad point glyph");
    assert(dots[0][3].glyph == '#' && "bad rectangle glyph");
    assert(dots[0][0].color == 31 && "bad point color");
    assert(dots[0][3].color == 34 && "bad rectangle color");
    frame_t fr = frame(dots[0], sz);
    cnv = canvas(fr);
    draw(fr, cnv, dots[0], sz);
    size_t overlap = (fr.bb.y - 1) * cols(fr) + (4 - fr.aa.x);
    assert(cnv[overlap].glyph == '@' && "bad overlap glyph");
    out(std::cout, fr, cnv);
  } catch (...) {
    ret = 1;
  }
  delete [] dots[0];
  clear(shps, SIZE);
  delete [] cnv;
  return ret;
}
