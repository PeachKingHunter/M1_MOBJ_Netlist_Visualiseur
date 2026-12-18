#include "Shape.h"

namespace Netlist {

class BoxShape : public Shape {
public:
  BoxShape(Symbol *, const Box &);
  BoxShape(Symbol *s, int x1, int y1, int x2, int y2) ;
  ~BoxShape();
  Box getBoundingBox() const;
  void toXml ( std::ostream& stream ) const;
  static BoxShape* fromXml ( Symbol* symbol, xmlTextReaderPtr reader );

private:
  const Box *box_;
};

} // namespace Netlist
