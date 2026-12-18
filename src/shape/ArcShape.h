#include "Shape.h"

namespace Netlist {

class ArcShape : public Shape {
public:
  ArcShape(Symbol *, const Box &, int start, int span);
  ArcShape(Symbol *s, int x1, int y1, int x2, int y2, int start, int span) ;
  ~ArcShape();
  Box getBoundingBox() const;
  inline int getStart() const { return start_; };
  inline int getSpan() const { return span_; };
  void toXml ( std::ostream& stream ) const;
  static ArcShape* fromXml ( Symbol* symbol, xmlTextReaderPtr reader );

private:
  const Box *box_;
  int start_;
  int span_;
};

} // namespace Netlist
