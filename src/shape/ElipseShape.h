#include "Shape.h"

namespace Netlist {

class ElipseShape : public Shape {
public:
  ElipseShape(Symbol *, const Box &);
  ElipseShape(Symbol *s, int x1, int y1, int x2, int y2);
  ~ElipseShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;
  static ElipseShape* fromXml ( Symbol* symbol, xmlTextReaderPtr reader );

private:
  const Box *box_;
};

} // namespace Netlist
