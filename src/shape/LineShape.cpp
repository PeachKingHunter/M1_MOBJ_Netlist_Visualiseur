#include "LineShape.h"

#include "../Symbol.h"
#include "../XmlUtil.h"

namespace Netlist {

LineShape::LineShape(Symbol *s, int x1, int x2, int y1, int y2) 
  : Shape(s)
  , x1_(x1) 
  , x2_(x2) 
  , y1_(y1) 
  , y2_(y2) 
{
}

LineShape::~LineShape() {}

Box LineShape::getBoundingBox() const { return Box(x1_, y1_, x2_, y2_); }

void LineShape::toXml ( std::ostream& stream ) const {
  stream << "<line x1=\"" << x1_ << "\" y1=\"" << y1_ <<"\" x2=\"" << x2_ << "\" y2=\"" << y2_  << "\"/>" << std::endl;
}

LineShape* LineShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader ) 
{
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;

  xmlGetIntAttribute( reader, "x1", x1 );
  xmlGetIntAttribute( reader, "y1", y1 );
  xmlGetIntAttribute( reader, "x2", x2 );
  xmlGetIntAttribute( reader, "y2", y2 );

  return new LineShape ( symbol, x1, y1, x2, y2 );
}



} // namespace Netlist
