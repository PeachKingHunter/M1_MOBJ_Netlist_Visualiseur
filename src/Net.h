#pragma once


#include <ostream>
#include "Term.h"
namespace Netlist {

  // Les *forward declarations* des autres objets de la
  // structure de données sont mis *à l'intérieur* du namespace.
  class Instance;
  //class Term;
  class Cell;

  class Net {
    private:
        Cell*               owner_;
        std::string         name_;
        unsigned int        id_;
        Term::Type          type_;
        std::vector<Node*>  nodes_;
    public:
        Net     ( Cell*, const std::string&, Term::Type );
        ~Net     ();
    public:
        Cell*                     getCell       () const;
        const std::string&        getName       () const;
        unsigned int              getId         () const;
        Term::Type                getType       () const;
        const std::vector<Node*>& getNodes      () const;
        size_t                    getFreeNodeId () const;
    public:
        void  add    ( Node* );
        bool  remove ( Node* );
        void toXml ( std::ostream& stream );
  };
}

