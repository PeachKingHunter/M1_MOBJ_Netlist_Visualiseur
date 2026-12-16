#include "ArcShape.h"

#include "../Symbol.h"

namespace Netlist {

ArcShape::ArcShape(Symbol *s, const Box &b, int start, int span) 
  : Shape(s)
  , box_(&b) 
  , span_(span)
  , start_(start)
{
}

ArcShape::~ArcShape() {}

Box ArcShape::getBoundingBox() const { return *box_; }

void ArcShape::toXml ( std::ostream& stream ) const {
  std::cout << "<Arc x1=" << box_->getX1() << " y1=" << box_->getY1() <<" x2=" <<  box_->getX2() << " y2=" << box_->getY2() << " start=" << start_ << " span=" << span_ << "/>" << std::endl;
}

} // namespace Netlist
