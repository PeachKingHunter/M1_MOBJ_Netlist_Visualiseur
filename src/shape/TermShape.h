#include "Shape.h"

#include "../Term.h"

namespace Netlist {

class TermShape : public Shape {

  enum NameAlign { TopLeft=1, TopRight, BottomLeft, BottomRight };

public:
  TermShape(Symbol *s, int x1, int y1, Term *term, NameAlign align);
  TermShape(Symbol *s, std::string termName,int x1, int y1, NameAlign align);
  ~TermShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;
  Term *getTerm();
  NameAlign getAlign();
  inline int getX() {return x1_;}
  inline int getY() {return x1_;}
  static TermShape* fromXml ( Symbol* owner, xmlTextReaderPtr reader ) ;
  friend std::ostream& operator<< ( std::ostream& stream, TermShape::NameAlign align );

private:
  int x1_;
  int y1_;
  Term *term_;
  NameAlign align_;
};

} // namespace Netlist
