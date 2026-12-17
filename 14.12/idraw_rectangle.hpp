#ifndef IDRAW_RECTANGLE_HPP
#define IDRAW_RECTANGLE_HPP
#include "idraw.hpp"
namespace kas {
  struct Rectangle: IDraw {
    Rectangle(p_t first_corner, p_t opposite_corner, char glyph = '#', int color = 34);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;
    int color() const override;
   private:
    p_t lower_left_;
    p_t upper_right_;
    char glyph_;
    int color_;
  };
}
#endif
