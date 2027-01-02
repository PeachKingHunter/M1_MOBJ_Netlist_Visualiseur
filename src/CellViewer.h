#include "Cell.h"
#include "InstancesWidget.h"
#include "OpenCellDialog.h"

#include "QMainWindow"
#include "QStackedWidget"

#include "SaveCellDialog.h"
// #include "CellLibs.h"
#include "CellWidget.h"
// #include "InstancesWidget.h"

class CellsLib;

using namespace Netlist;

class CellViewer : public QMainWindow {
  Q_OBJECT;

public:
  CellViewer(QWidget *parent = NULL);
  virtual ~CellViewer();
  Cell *getCell() const;
  // inline  CellsLib* getCellsLib         ();  // TME9+.
public slots:
  void setCell(Cell *);

  // Fonctions appelé sur l'appuie d'un bouton
  void saveCell();
  void openCell();

  void showInstancesWidget(); // TME9+.
  void showCellsLib();        // TME9+.

private:
  Cell *cell_;
  CellWidget *cellWidget_;
  CellsLib *cellsLib_;               // TME9+.
  InstancesWidget *instancesWidget_; // TME9+.
  SaveCellDialog *saveCellDialog_;
  OpenCellDialog *OpenCellDialog_;
  QStackedWidget *pages_;
};
