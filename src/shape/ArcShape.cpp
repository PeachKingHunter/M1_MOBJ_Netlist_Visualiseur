#include "ArcShape.h"

#include "../Symbol.h"
#include "../XmlUtil.h"

namespace Netlist {

ArcShape::ArcShape(Symbol *s, const Box &b, int start, int span) 
  : Shape(s)
  , box_() 
  , start_(start)
  , span_(span)
{
  box_ = new Box(b);
}

ArcShape::ArcShape(Symbol *s, int x1, int y1, int x2, int y2, int start, int span) 
  : Shape(s)
  , box_() 
  , start_(start)
  , span_(span)
{
  box_ = new Box(x1, y1, x2, y2);
}

ArcShape::~ArcShape() {
  delete box_;
}

Box ArcShape::getBoundingBox() const { return *box_; }

void ArcShape::toXml ( std::ostream& stream ) const {
  stream << "<Arc x1=\"" << box_->getX1() << "\" y1=\"" << box_->getY1() <<"\" x2=\"" <<  box_->getX2() << "\" y2=\"" << box_->getY2() << "\" start=\"" << start_ << "\" span=\"" << span_ << "\"/>" << std::endl;
}

ArcShape* ArcShape::fromXml ( Symbol* symbol, xmlTextReaderPtr reader )
  {
    int x1    = 0;
    int y1    = 0;
    int x2    = 0;
    int y2    = 0;
    int start = 0;
    int span  = 0;

    xmlGetIntAttribute( reader, "x1"   , x1 );
    xmlGetIntAttribute( reader, "y1"   , y1 );
    xmlGetIntAttribute( reader, "x2"   , x2 );
    xmlGetIntAttribute( reader, "y2"   , y2 );
    xmlGetIntAttribute( reader, "start", start );
    xmlGetIntAttribute( reader, "span" , span );

    return new ArcShape ( symbol, x1, y1, x2, y2, start, span );
  }


} // namespace Netlist
