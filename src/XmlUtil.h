// -*- explicit-buffer-name: "XmlUtil.h<M1-MOBJ/6>" -*-

#ifndef NETLIST_XMLUTIL_H
#define NETLIST_XMLUTIL_H

#include <libxml/xmlreader.h> // pkg-config --cflags libxml-2.0 -> Obtenir la position de la lib (j'avais un bug et donc je dois modif met include du system)
#include <string>

namespace Netlist {

  std::string  xmlCharToString    ( xmlChar* );
  bool         xmlGetIntAttribute ( xmlTextReaderPtr, const std::string& attribute, int& value );


}  // Netlist namespace.

#endif  // NETLIST_XMLUTIL_H

