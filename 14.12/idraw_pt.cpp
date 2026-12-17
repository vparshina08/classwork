#include "idraw_pt.hpp"

kas::Pt::Pt(p_t t, char glyph, int color):
  a{t},
  glyph_{glyph},
  color_{color}
{}
kas::p_t kas::Pt::begin() const
{
  return a;
}
kas::p_t kas::Pt::next(p_t) const
{
  return a;
}
char kas::Pt::glyph() const
{
  return glyph_;
}
int kas::Pt::color() const
{
  return color_;
}
