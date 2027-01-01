#include "ElipseShape.h"

#include "../Symbol.h"
#include "../XmlUtil.h"

namespace Netlist {

ElipseShape::ElipseShape(Symbol *s, const Box &b) 
  : Shape(s)
  , box_(new Box(b)) 
{
}

ElipseShape::ElipseShape(Symbol *s, int x1, int y1, int x2, int y2) 
  : Shape(s)
  , box_() 
{
  box_ = new Box(x1, y1, x2, y2);
}

ElipseShape::~ElipseShape() {
  delete box_;
}

Box ElipseShape::getBoundingBox() const { return *box_; }

void ElipseShape::toXml ( std::ostream& stream ) const {
  stream << "<ellipse x1=\"" << box_->getX1() << "\" y1=\"" << box_->getY1() <<"\" x2=\"" <<  box_->getX2() << "\" y2=\"" << box_->getY2()  << "\"/>" << std::endl;
}

ElipseShape* ElipseShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader )
{
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;

  xmlGetIntAttribute( reader, "x1", x1 );
  xmlGetIntAttribute( reader, "y1", y1 );
  xmlGetIntAttribute( reader, "x2", x2 );
  xmlGetIntAttribute( reader, "y2", y2 );

  return new ElipseShape ( symbol, x1, y1, x2, y2 );
}

} // namespace Netlist
