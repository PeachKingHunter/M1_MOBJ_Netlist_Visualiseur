#include "Shape.h"

namespace Netlist {

class ArcShape : public Shape {
public:
  ArcShape(Symbol *, const Box &, int start, int span);
  ~ArcShape();
  Box getBoundingBox() const;
  inline int getStart() const { return start_; };
  inline int getSpan() const { return span_; };
  void toXml ( std::ostream& stream ) const;

private:
  const Box *box_;
  int start_;
  int span_;
};

} // namespace Netlist
