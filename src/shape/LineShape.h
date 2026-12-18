#include "Shape.h"

namespace Netlist {

class Line;

class LineShape : public Shape {
public:
  LineShape(Symbol *s, int x1, int x2, int y1, int y2);
  ~LineShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;
  static LineShape* fromXml ( Symbol* symbol, xmlTextReaderPtr reader ) ;

private:
  int x1_;
  int x2_;
  int y1_;
  int y2_;
};

} // namespace Netlist
