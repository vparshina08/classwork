#include "idraw_rectangle.hpp"
#include <algorithm>

kas::Rectangle::Rectangle(p_t first_corner, p_t opposite_corner, char glyph, int color):
  lower_left_{std::min(first_corner.x, opposite_corner.x), std::min(first_corner.y, opposite_corner.y)},
  upper_right_{std::max(first_corner.x, opposite_corner.x), std::max(first_corner.y, opposite_corner.y)},
  glyph_{glyph},
  color_{color}
{}
kas::p_t kas::Rectangle::begin() const
{
  return lower_left_;
}
kas::p_t kas::Rectangle::next(p_t curr) const
{
  if (curr.y == lower_left_.y && curr.x < upper_right_.x) {
    return {curr.x + 1, curr.y};
  }
  if (curr.x == upper_right_.x && curr.y < upper_right_.y) {
    return {curr.x, curr.y + 1};
  }
  if (curr.y == upper_right_.y && curr.x > lower_left_.x && lower_left_.y != upper_right_.y) {
    return {curr.x - 1, curr.y};
  }
  if (curr.x == lower_left_.x && curr.y > lower_left_.y && lower_left_.x != upper_right_.x) {
    return {curr.x, curr.y - 1};
  }
  return lower_left_;
}
char kas::Rectangle::glyph() const
{
  return glyph_;
}
int kas::Rectangle::color() const
{
  return color_;
}
