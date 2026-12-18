#pragma once

#include "../Symbol.h"

namespace Netlist {

class Shape {
public:
  Shape(Symbol *);
  ~Shape();
  virtual Box getBoundingBox() const = 0; // Pas d'implémentation
                                         // -> Fonctin abstraite = virtuel pure
  virtual void toXml ( std::ostream& stream ) const = 0;
  // => La classe est abstraite (non instanciable)
  static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );
private:
  Symbol *owner_;
};

} // namespace Netlist
