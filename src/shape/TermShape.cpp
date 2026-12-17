#include "TermShape.h"

#include "../Symbol.h"

namespace Netlist {

TermShape::TermShape(Symbol *s, int x1, int y1, Term *term, NameAlign align) 
  : Shape(s)
  , x1_(x1)
  , y1_(y1)
  , term_(term)
  , align_(align)
{
}

TermShape::~TermShape() {}

Box TermShape::getBoundingBox() const { return Box(); }

void TermShape::toXml ( std::ostream& stream ) const {
  std::cout << "<box  name=" << term_->getName() <<" x1=" << x1_ << " y1=" << y1_ << " align="<< align_ << "/>" << std::endl;
}

  Term *TermShape::getTerm() {return term_;}
  TermShape::NameAlign TermShape::getAlign() {return align_;}

} // namespace Netlist

