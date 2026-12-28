#include "Symbol.h"

#include "Cell.h"
#include "shape/Shape.h"
#include "shape/TermShape.h"

namespace Netlist {

Symbol::Symbol(Cell *owner) 
  : owner_(owner)
  , shapes_() 
{}

Symbol::~Symbol() {}

// Les getters
Cell *Symbol::getCell() const { return owner_; }

Box Symbol::getBoundingBox() const {
  Box resBox;

  // Agrandi notre resBox avec celles des sous shapes
  for (Shape *shape : shapes_) {
    Box shapeBox = shape->getBoundingBox();
    if (shapeBox.isEmpty())
      continue;

    resBox.merge(shapeBox);
  }

  return resBox;
}

Point Symbol::getTermPosition(Term *term) const {
  TermShape *termShape = getTermShape(term);

  if (!termShape)
    return Point();

  return Point(termShape->getX(), termShape->getY());
}

// Récupère le termShape du terminal du symbol
TermShape *Symbol::getTermShape(Term *term) const {
  // Vérif entrer
  if (!term)
    return nullptr;

  for (Shape *shape : shapes_) {
    // Récupère le term de chaque shape
    TermShape *termShape = dynamic_cast<TermShape *>(shape);
    if (termShape == nullptr)
      continue;

    Term *tmpTerm = termShape->getTerm();
    if (tmpTerm == term)
      return termShape;
  }

  return nullptr;
}

void Symbol::add(Shape *shape) {
  if (!shape)
    return;

  // Verif non existe
  for (size_t i = 0; i < shapes_.size(); i++) {
    if (shapes_[i] == shape) return;
  }

  shapes_.push_back(shape);
}

void Symbol::remove(Shape *shape) {
  for (auto tmpShape = shapes_.begin(); tmpShape != shapes_.end(); tmpShape++) {
    if (*tmpShape == shape) {
      shapes_.erase(tmpShape);
    }
  }
}

void Symbol::toXml(std::ostream &stream) const {
  stream << "  <symbol>" << std::endl;
  for (auto shape = shapes_.begin(); shape != shapes_.end(); shape++) {
    (*shape)->toXml(stream);
  }
  stream << "  </symbol>" << std::endl;
}

Symbol *Symbol::fromXml(Cell *cell, xmlTextReaderPtr reader) {
  const xmlChar *symbolTag =
      xmlTextReaderConstString(reader, (const xmlChar *)"symbol");
  const xmlChar *nodeName = xmlTextReaderConstLocalName(reader);

  if (symbolTag == nodeName) {
    Symbol *symbol =
        cell->getSymbol(); // pas de new : le Symbol appartient à la Cell

    if (xmlTextReaderIsEmptyElement(reader) == 1)
      return symbol;

    while (xmlTextReaderRead(reader) == 1) {
      nodeName = xmlTextReaderConstLocalName(reader);
      int type = xmlTextReaderNodeType(reader);

      if (type == XML_READER_TYPE_END_ELEMENT and nodeName == symbolTag)
        return symbol;
      if (type != XML_READER_TYPE_ELEMENT)
        continue; // blancs, commentaires

      Shape *shape = Shape::fromXml(symbol, reader);
      if (not shape)
        return NULL;
      symbol->add(shape);
    }

    std::cerr << "[ERROR] Missing </symbol> closing tag." << std::endl;
    return NULL;
  }

  std::cerr << "[ERROR] Unknown or misplaced tag <" << nodeName
            << "> (line:" << xmlTextReaderGetParserLineNumber(reader) << ")."
            << std::endl;
  return NULL;
}

} // namespace Netlist
