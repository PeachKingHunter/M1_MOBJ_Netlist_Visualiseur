#include "Shape.h"

#include "BoxShape.h"
#include "ElipseShape.h"
#include "ArcShape.h"
#include "LineShape.h"
#include "TermShape.h"

namespace Netlist {

Shape::Shape(Symbol *s) : owner_(s) { owner_->add(this); }
Shape::~Shape() { owner_->remove(this); }

Shape* Shape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
// Factory-like method.
const xmlChar* boxTag     = xmlTextReaderConstString   ( reader, (const xmlChar*)"box"     );
const xmlChar* ellipseTag = xmlTextReaderConstString   ( reader, (const xmlChar*)"ellipse" );
const xmlChar* arcTag     = xmlTextReaderConstString   ( reader, (const xmlChar*)"arc"     );
const xmlChar* lineTag    = xmlTextReaderConstString   ( reader, (const xmlChar*)"line"    );
const xmlChar* termTag    = xmlTextReaderConstString   ( reader, (const xmlChar*)"term"    );
const xmlChar* nodeName   = xmlTextReaderConstLocalName( reader );
Shape*         shape      = NULL;

if (boxTag     == nodeName) shape =     BoxShape::fromXml( owner, reader );
if (ellipseTag == nodeName) shape = ElipseShape::fromXml( owner, reader );
if (arcTag     == nodeName) shape =     ArcShape::fromXml( owner, reader );
if (lineTag    == nodeName) shape =    LineShape::fromXml( owner, reader );
if (termTag    == nodeName) shape =    TermShape::fromXml( owner, reader );

if (shape == NULL)
std::cerr << "SHAPE: [ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
<< xmlTextReaderGetParserLineNumber(reader) << ")." << std::endl;

return shape;
}

} // namespace Netlist
