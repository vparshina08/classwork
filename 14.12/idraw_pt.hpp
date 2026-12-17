#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP
#include "pod_point.hpp"
#include "idraw.hpp"
namespace kas {
  struct Pt: IDraw {
    explicit Pt(p_t t, char glyph = '*', int color = 31);
    p_t begin() const override;
    p_t next(p_t) const override;
    char glyph() const override;
    int color() const override;
   private:
    p_t a;
    char glyph_;
    int color_;
  };
}
#endif
