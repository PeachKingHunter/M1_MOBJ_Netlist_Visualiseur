#include "Shape.h"

namespace Netlist {

class BoxShape : public Shape {
public:
  BoxShape(Symbol *, const Box &);
  ~BoxShape();
  Box getBoundingBox() const;

private:
  const Box *box_;
};

} // namespace Netlist
