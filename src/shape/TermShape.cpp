#include "TermShape.h"

#include "../Symbol.h"
#include "../XmlUtil.h"

#include "../Cell.h"

using namespace std;

namespace Netlist {

TermShape::TermShape(Symbol *s, int x1, int y1, Term *term, NameAlign align) 
  : Shape(s)
  , x1_(x1)
  , y1_(y1)
  , term_(term)
  , align_(align)
{
}

TermShape::TermShape(Symbol *s, string termName,int x1, int y1, NameAlign align)
  : Shape(s)
  , x1_(x1)
  , y1_(y1)
  , term_(s->getCell()->getTerm(termName))
  , align_(align)
{
}

TermShape::~TermShape() {}

Box TermShape::getBoundingBox() const { return Box(); }

void TermShape::toXml ( std::ostream& stream ) const {
  stream << "<term  name=\"" << term_->getName() <<"\" x1=\"" << x1_ << "\" y1=\"" << y1_ << "\" align=\""<< align_ << "\"/>" << std::endl;
}

  Term *TermShape::getTerm() {return term_;}
  TermShape::NameAlign TermShape::getAlign() {return align_;}

  TermShape* TermShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader ) 
  {
    int x1 = 0;
    int y1 = 0;

    string termName  = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name"  ) );
    string termAlign = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"align" ) );

    if (termName.empty()) {
      cerr << "[ERROR] \"name\" attribute missing in <Term> tag (line:"
           << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
      return NULL;
    }

    NameAlign align = TopLeft;
    if      (termAlign == "top_left"    ) align = TopLeft;
    else if (termAlign == "top_right"   ) align = TopRight;
    else if (termAlign == "bottom_right") align = BottomRight;
    else if (termAlign == "bottom_left" ) align = BottomLeft;

    xmlGetIntAttribute( reader, "x1", x1 );
    xmlGetIntAttribute( reader, "y1", y1 );

    return new TermShape ( owner, termName, x1, y1, align );
  }


  std::ostream& operator<< ( std::ostream& stream, TermShape::NameAlign align )
  {
    switch ( align ) {
      case TermShape::TopLeft:     stream << "top_left"; break;
      case TermShape::TopRight:    stream << "top_right"; break;
      case TermShape::BottomLeft:  stream << "bottom_left"; break;
      case TermShape::BottomRight: stream << "bottom_right"; break;
    }
    return stream;
  }

} // namespace Netlist

