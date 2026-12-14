#include "Symbol.h"

namespace Netlist {

class Shape {
public:
  Shape(Symbol *);
  ~Shape();
  virtual Box getBoundinBox() const = 0; // Pas d'implémentation
                                         // -> Fonctin abstraite = virtuel pure
  // => La classe est abstraite (non instanciable)
private:
  Symbol *owner_;
};



} // namespace Netlist
