#include <cassert>
#include <cstddef>

namespace paint {

struct p_t {
  int x;
  int y;
};

bool operator==(p_t lhs, p_t rhs)
{
  return lhs.x == rhs.x && lhs.y == rhs.y;
}

bool operator!=(p_t lhs, p_t rhs)
{
  return !(lhs == rhs);
}

struct IDraw {
  virtual p_t begin() const = 0;
  virtual p_t next(p_t curr) const = 0;
  virtual ~IDraw() = default;
};

template< class T >
T* extend(const T* source, size_t source_size, size_t extra_size)
{
  T* result = new T[source_size + extra_size];
  try {
    for (size_t i = 0; i < source_size; ++i) {
      result[i] = source[i];
    }
  } catch (...) {
    delete [] result;
    throw;
  }
  return result;
}

void points(const IDraw& shape, p_t** result_points, size_t& point_count)
{
  assert(result_points != nullptr);
  *result_points = nullptr;
  point_count = 0;

  p_t first_point = shape.begin();
  size_t capacity = 1;
  p_t* result = new p_t[capacity];

  try {
    p_t current_point = first_point;

    result[point_count] = current_point;
    ++point_count;

    current_point = shape.next(current_point);

    while (current_point != first_point) {
      if (point_count == capacity) {
        p_t* extended_result = extend(result, point_count, capacity);
        delete [] result;
        result = extended_result;
        capacity *= 2;
      }

      result[point_count] = current_point;
      ++point_count;

      current_point = shape.next(current_point);
    }
  } catch (...) {
    delete [] result;
    point_count = 0;
    throw;
  }

  *result_points = result;
}

class Pt : public IDraw {
public:
  explicit Pt(p_t point);
  p_t begin() const override;
  p_t next(p_t) const override;

private:
  p_t point_;
};

class Rectangle : public IDraw {
public:
  Rectangle(p_t first_corner, p_t opposite_corner);
  p_t begin() const override;
  p_t next(p_t current_point) const override;

private:
  p_t vertices_[4];
};

Pt::Pt(p_t point):
  point_(point)
{}

p_t Pt::begin() const
{
  return point_;
}

p_t Pt::next(p_t) const
{
  return point_;
}

Rectangle::Rectangle(p_t first_corner, p_t opposite_corner):
  vertices_{
    first_corner,
    {opposite_corner.x, first_corner.y},
    opposite_corner,
    {first_corner.x, opposite_corner.y}
  }
{}

p_t Rectangle::begin() const
{
  return vertices_[0];
}

p_t Rectangle::next(p_t current_point) const
{
  if (current_point == vertices_[0]) {
    return vertices_[1];
  }
  if (current_point == vertices_[1]) {
    return vertices_[2];
  }
  if (current_point == vertices_[2]) {
    return vertices_[3];
  }
  return vertices_[0];
}

} 

int main()
{
  paint::IDraw* shape = new paint::Pt(paint::p_t{1, 2});
  paint::p_t* dots = nullptr;
  size_t point_count = 0;

  try {
    paint::points(*shape, &dots, point_count);
  } catch (...) {
    delete shape;
    return 1;
  }

  assert(point_count == 1 && "bad points extraction");
  assert((dots[0] == paint::p_t{1, 2}) && "bad point inside");
  delete [] dots;
  delete shape;

  paint::IDraw* rectangle = new paint::Rectangle(
    paint::p_t{0, 0},
    paint::p_t{4, 3}
  );
  dots = nullptr;
  point_count = 0;

  try {
    paint::points(*rectangle, &dots, point_count);
  } catch (...) {
    delete rectangle;
    return 1;
  }

  assert(point_count == 4 && "bad rectangle points extraction");
  assert((dots[0] == paint::p_t{0, 0}) && "bad first rectangle point");
  assert((dots[1] == paint::p_t{4, 0}) && "bad second rectangle point");
  assert((dots[2] == paint::p_t{4, 3}) && "bad third rectangle point");
  assert((dots[3] == paint::p_t{0, 3}) && "bad fourth rectangle point");

  delete [] dots;
  delete rectangle;
}
