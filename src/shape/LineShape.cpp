#include "LineShape.h"

#include "../Symbol.h"

namespace Netlist {

LineShape::LineShape(Symbol *s, int x1, int x2, int y1, int y2) 
  : Shape(s)
  , x1_(x1) 
  , y1_(y1) 
  , x2_(x2) 
  , y2_(y2) 
{
}

LineShape::~LineShape() {}

Box LineShape::getBoundingBox() const { return Box(x1_, y1_, x2_, y2_); }

void LineShape::toXml ( std::ostream& stream ) const {
  std::cout << "<line x1=" << x1_ << " y1=" << y1_ <<" x2=" << x2_ << " y2=" << y2_  << "/>" << std::endl;
}

} // namespace Netlist
