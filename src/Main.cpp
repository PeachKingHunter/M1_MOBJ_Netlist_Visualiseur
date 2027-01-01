// -*- explicit-buffer-name: "Main.cpp<M1-MOBJ/4-5>" -*-

#include <iostream>
#include <QApplication>
#include <string>

#include "Cell.h"
#include "Instance.h"
#include "Net.h"
#include "Term.h"

#include "CellViewer.h"

using namespace std;
using namespace Netlist;

int main(int argc, char *argv[]) {
  // TME 4-5
  /*
  cout << endl;
  cout << "---------------------" << endl;
  cout << "------ TME 4-5 ------" << endl;
  cout << "---------------------" << endl;
  cout << endl;
  cout << "\nConstruction du modele <and2>." << endl;
  Cell* and2 = new Cell ( "and2" );
  new Term( and2, "i0", Term::In );
  new Term( and2, "i1", Term::In );
  new Term( and2, "q", Term::Out );
  and2->toXml( cout );

  cout << "\nConstruction du modele <or2>." << endl;
  Cell* or2 = new Cell ( "or2" );
  new Term( or2, "i0", Term::In );
  new Term( or2, "i1", Term::In );
  new Term( or2, "q", Term::Out );
  or2->toXml( cout );

  cout << "\nConstruction du modele <xor2>." << endl;
  Cell* xor2 = new Cell ( "xor2" );
  new Term( xor2, "i0", Term::In );
  new Term( xor2, "i1", Term::In );
  new Term( xor2, "q", Term::Out );
  xor2->toXml( cout );

  cout << "\nConstruction du modele <halfadder>." << endl;
  Cell* halfadder = new Cell ( "halfadder" );
  new Term( halfadder, "a" , Term::In );
  new Term( halfadder, "b" , Term::In );
  new Term( halfadder, "sout", Term::Out );
  new Term( halfadder, "cout", Term::Out );
  Net* ha_a = new Net ( halfadder, "a" , Term::External );
  Net* ha_b = new Net ( halfadder, "b" , Term::External );
  Net* ha_sout = new Net ( halfadder, "sout", Term::External );
  Net* ha_cout = new Net ( halfadder, "cout", Term::External );
  Instance* ha_xor2 = new Instance ( halfadder, Cell::find("xor2"), "xor2_1" );
  Instance* ha_and2 = new Instance ( halfadder, Cell::find("and2"), "and2_1" );
  halfadder->connect( "a" , ha_a );
  halfadder->connect( "b" , ha_b );
  halfadder->connect( "sout", ha_sout );
  halfadder->connect( "cout", ha_cout );
  ha_xor2->connect( "i0", ha_a );
  ha_xor2->connect( "i1", ha_b );
  ha_xor2->connect( "q", ha_sout );
  ha_and2->connect( "i0", ha_a );
  ha_and2->connect( "i1", ha_b );
  ha_and2->connect( "q", ha_cout );
  halfadder->toXml( cout );

  cout << "\nConstruction du modele <fulladder>." << endl;
  Cell* fulladder = new Cell ( "fulladder" );
  new Term( fulladder, "a" , Term::In );
  new Term( fulladder, "b" , Term::In );
  new Term( fulladder, "cin" , Term::In );
  new Term( fulladder, "sout", Term::Out );
  new Term( fulladder, "cout", Term::Out );
  Net* fa_a = new Net ( fulladder, "a" , Term::External );
  Net* fa_b = new Net ( fulladder, "b" , Term::External );
  Net* cin = new Net ( fulladder, "cin" , Term::External );
  Net* sout_1 = new Net ( fulladder, "sout_1", Term::External );
  Net* fa_sout = new Net ( fulladder, "sout", Term::External );
  Net* fa_carry_1 = new Net ( fulladder, "fa_carry_1", Term::External );
  Net* fa_carry_2 = new Net ( fulladder, "fa_carry_2", Term::External );
  Net* or_cout = new Net ( fulladder, "cout", Term::External );
  Instance* halfadder1 = new Instance ( halfadder, Cell::find("halfadder"),
  "halfadder1"); Instance* halfadder2 = new Instance ( halfadder,
  Cell::find("halfadder"), "halfadder2");

  fulladder->connect("cin", cin);
  halfadder2->connect("a", cin);

  fulladder->connect( "a" , fa_a );
  halfadder1->connect("a" , fa_a );

  fulladder->connect( "b" , fa_b );
  halfadder1->connect( "b" , fa_b );

  halfadder1->connect("sout" , sout_1);
  halfadder2->connect("b" , sout_1);

  or2->connect("i0", fa_carry_2);
  halfadder2->connect("cout", fa_carry_2);
  or2->connect( "i1" , fa_carry_1 );
  halfadder1->connect( "cout" , fa_carry_1 );
  or2->connect("q" , or_cout);
  fulladder->connect("cout" , or_cout);

  halfadder2->connect("sout", fa_sout);
  fulladder->connect("sout", fa_sout);

  halfadder->toXml ( cout );
  */

  // TME 7
  cout << endl;
  cout << "-------------------" << endl;
  cout << "------ TME 7 ------" << endl;
  cout << "-------------------" << endl;
  cout << endl;

  cout << "Chargement des modeles..." << endl;
  Cell::load("vdd");
  Cell::load("gnd");
  Cell::load("TransistorN");
  Cell::load("TransistorP");
  Cell::load("and2");
  Cell::load("or2");
  Cell *xor2 = Cell::load("xor2");
  Cell *halfadder = Cell::load("halfadder");

  cout << "\nContenu du <xor2>:" << endl;
  xor2->toXml(cout);

  cout << "\nContenu du <halfadder>:" << endl;
  halfadder->toXml(cout);

  // TME 8-10
  cout << endl;
  cout << "----------------------" << endl;
  cout << "------ TME 8-10 ------" << endl;
  cout << "----------------------" << endl;
  cout << endl;

  QApplication app(argc, argv);

  CellViewer cellViwer;
  cellViwer.show();

  return app.exec();
}
