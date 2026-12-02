#include <cstddef>
#include <cassert>

namespace topit {
  struct p_t {
    int x, y;
  };

  bool operator!=(p_t a, p_t b);
  bool operator==(p_t a, p_t b);

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  namespace detail {
    template< class T >
    T* extend(const T* a, size_t sz, size_t d)
    {
      T* r = new T[sz + d];
      for (size_t i = 0; i < sz; ++i) {
        try {
          r[i] = a[i];
        } catch (...) {
          delete[] r;
          throw;
        }
      }
      return r;
    }
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz);

  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a_;
  };

  struct HLine: IDraw {
    HLine(p_t start, size_t len);
    p_t begin() const override;
    p_t next(p_t curr) const override;
   private:
    p_t start_;
    size_t len_;
  };
}

bool topit::operator==(p_t a, p_t b)
{
  return (a.x == b.x) && (a.y == b.y);
}

bool topit::operator!=(p_t a, p_t b)
{
  return !(a == b);
}

void topit::points(const IDraw& shp, p_t** pts, size_t& sz)
{
  p_t curr = shp.begin();
  size_t cap_res = 1;
  size_t sz_res = 0;
  p_t* res = new p_t[cap_res];
  res[sz_res++] = curr;

  while (shp.next(curr) != shp.begin()) {
    curr = shp.next(curr);
    if (sz_res == cap_res) {
      try {
        p_t* tmp = detail::extend(res, sz_res, sz_res);
        delete[] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        delete[] res;
        throw;
      }
    }
    res[sz_res++] = curr;
  }
  sz = sz_res;
  *pts = res;
}

topit::Pt::Pt(p_t t):
  a_{t}
{}

topit::p_t topit::Pt::begin() const
{
  return a_;
}

topit::p_t topit::Pt::next(p_t) const
{
  return a_;
}

topit::HLine::HLine(p_t start, size_t len):
  start_{start},
  len_{len}
{}

topit::p_t topit::HLine::begin() const
{
  return start_;
}

topit::p_t topit::HLine::next(p_t curr) const
{
  if (len_ <= 1) {
    return start_;
  }
  const int end_x = start_.x + static_cast< int >(len_) - 1;
  if (curr.x < end_x) {
    return p_t{curr.x + 1, curr.y};
  }
  return start_;
}

int main()
{
  using namespace topit;

  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots = nullptr;
  size_t sz = 0;
  try {
    points(*shp, &dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0] == p_t{1, 2}) && "bad point inside");
  delete[] dots;
  delete shp;

  IDraw* line = new HLine(p_t{0, 0}, 3);
  p_t* line_dots = nullptr;
  size_t line_sz = 0;
  try {
    points(*line, &line_dots, line_sz);
  } catch (...) {
    delete line;
    return 1;
  }
  assert(line_sz == 3 && "bad line points extraction");
  assert((line_dots[0] == p_t{0, 0}) && "bad line point 0");
  assert((line_dots[1] == p_t{1, 0}) && "bad line point 1");
  assert((line_dots[2] == p_t{2, 0}) && "bad line point 2");
  delete[] line_dots;
  delete line;

  return 0;
}
