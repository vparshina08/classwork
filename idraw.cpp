#include "idraw.hpp"
template< class T >
T* extend(const T* a, size_t sz, size_t d) {
  T* r = new T[sz + d];
  for (size_t i = 0; i < sz; ++i) {
    try {
      r[i] = a[i];
    } catch (...) {
      delete [] r;
      throw;
    }
  }
  return r;
}

void kas::clear(IDraw ** shps, size_t size) {
  for (size_t i = 0; i < size; ++i) {
    delete shps[i];
  }
}
static void points(const kas::IDraw& shp, kas::p_t** pts, size_t& sz, size_t& cap)
{
  using kas::p_t;
  if (!(*pts)) {
    *pts = new p_t[1];
    sz = 0;
    cap = 1;
  }

  p_t first = shp.begin(), start = first;
  bool first_point = true;
  const char glyph = shp.glyph();
  const int color = shp.color();
  while (first_point || first != start) {
    first_point = false;
    if (sz == cap) {
      size_t extra = cap;
      if (extra == 0) {
        extra = 1;
      }
      p_t* tmp = extend(*pts, sz, extra);
      delete [] *pts;
      *pts = tmp;
      cap += extra;
    }
    (*pts)[sz] = first;
    (*pts)[sz].glyph = glyph;
    (*pts)[sz].color = color;
    ++sz;
    first = shp.next(first);
  }
}

void kas::points(const IDraw* const* shps, size_t sz_shps, p_t** pts, size_t& sz) {
  size_t cap = sz;
  for (size_t i = 0; i < sz_shps; ++i) {
    ::points(*(shps[i]), pts, sz, cap);
  }
}
