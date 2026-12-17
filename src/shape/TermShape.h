#include "Shape.h"

#include "../Term.h"

namespace Netlist {

class TermShape : public Shape {

  enum NameAlign { TopLeft=1, TopRight, BottomLeft, BottomRight };

public:
  TermShape(Symbol *s, int x1, int y1, Term *term, NameAlign align);
  ~TermShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;
  Term *getTerm();
  NameAlign getAlign();

private:
  int x1_;
  int y1_;
  Term *term_;
  NameAlign align_;
};

} // namespace Netlist
