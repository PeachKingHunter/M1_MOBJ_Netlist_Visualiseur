#include "BoxShape.h"

#include "../Symbol.h"

namespace Netlist {

BoxShape::BoxShape(Symbol *s, const Box &b) 
  : Shape(s)
  , box_(&b) 
{
}

BoxShape::~BoxShape() {}

Box BoxShape::getBoundingBox() const { return *box_; }

void BoxShape::toXml ( std::ostream& stream ) const {
  std::cout << "<box x1=" << box_->getX1() << " y1=" << box_->getY1() <<" x2=" <<  box_->getX2() << " y2=" << box_->getY2()  << "/>" << std::endl;
}

} // namespace Netlist
