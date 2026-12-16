#include "ElipseShape.h"

#include "../Symbol.h"

namespace Netlist {

ElipseShape::ElipseShape(Symbol *s, const Box &b) 
  : Shape(s)
  , box_(&b) 
{
}

ElipseShape::~ElipseShape() {}

Box ElipseShape::getBoundingBox() const { return *box_; }

void ElipseShape::toXml ( std::ostream& stream ) const {
  std::cout << "<ellipse x1=" << box_->getX1() << " y1=" << box_->getY1() <<" x2=" <<  box_->getX2() << " y2=" << box_->getY2()  << "/>" << std::endl;
}

} // namespace Netlist
