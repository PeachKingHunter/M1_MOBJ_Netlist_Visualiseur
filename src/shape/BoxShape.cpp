#include "BoxShape.h"

#include "../Symbol.h"
#include "../XmlUtil.h"

namespace Netlist {

BoxShape::BoxShape(Symbol *s, const Box &b) 
  : Shape(s)
  , box_() 
{
  box_ = new Box(b);
}

BoxShape::BoxShape(Symbol *s, int x1, int y1, int x2, int y2) 
  : Shape(s)
  , box_() 
{
  box_ = new Box(x1, y1, x2, y2);
}

BoxShape::~BoxShape() {
  delete box_;
}

Box BoxShape::getBoundingBox() const { return *box_; }

void BoxShape::toXml ( std::ostream& stream ) const {
  stream << "<box x1=\"" << box_->getX1() << "\" y1=\"" << box_->getY1() <<"\" x2=\"" <<  box_->getX2() << "\" y2=\"" << box_->getY2()  << "\"/>" << std::endl;
}

BoxShape* BoxShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader ) 
{
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;

  xmlGetIntAttribute( reader, "x1", x1 );
  xmlGetIntAttribute( reader, "y1", y1 );
  xmlGetIntAttribute( reader, "x2", x2 );
  xmlGetIntAttribute( reader, "y2", y2 );

  return new BoxShape ( symbol, x1, y1, x2, y2 );
}



} // namespace Netlist
