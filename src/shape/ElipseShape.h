#include "Shape.h"

namespace Netlist {

class ElipseShape : public Shape {
public:
  ElipseShape(Symbol *, const Box &);
  ~ElipseShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;

private:
  const Box *box_;
};

} // namespace Netlist
