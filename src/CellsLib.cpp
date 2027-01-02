#include "CellsLib.h"

#include "CellViewer.h"
#include "CellsModel.h"

#include <QHeaderView>
#include <QVBoxLayout>
#include <QtCore/qobjectdefs.h>
#include <QtGui/qabstractitemview.h>
#include <iostream>
#include <qevent.h>
#include <qheaderview.h>
#include <qpushbutton.h>
#include <qtableview.h>

CellsLib::CellsLib(QWidget *parent) 
 : QWidget ( parent )
   , cellViewer_(nullptr)
   , baseModel_(new CellsModel(this))
   ,view_(new QTableView(this))
   , load_(new QPushButton("Load", this))
{
  // Load connect func
  connect(load_, SIGNAL(clicked()), this, SLOT(load()));


  setAttribute(Qt::WA_QuitOnClose, false);
  setAttribute(Qt::WA_DeleteOnClose, false);
  setContextMenuPolicy(Qt::ActionsContextMenu);

  // Paramètre view
  view_->setModel(baseModel_);
  view_->verticalHeader()->hide();
  view_->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
  view_->setSelectionMode(QAbstractItemView::SingleSelection);

  // Créer le layout vertical
  QVBoxLayout *vLayout = new QVBoxLayout(this);
  setLayout(vLayout);

  // Les composant du layout
  vLayout->addWidget(view_);
  vLayout->addStretch();
  vLayout->addWidget(load_);
}

void CellsLib::setCellViewer(CellViewer *cellViewer) {
  cellViewer_ = cellViewer;
}

// Renvoie -1 si aucune sinon la row selected
int CellsLib::getSelectedRow() const {
  auto ss = view_->selectionModel()->selectedRows();
  if (ss.isEmpty())
    return -1;

  return ss.takeAt(0).row();
}

void CellsLib::load() {
  std::cout << "-> Button appuyé: Load Cell" << std::endl;

  // Récupère la cell selectionné
  int selectedRow = getSelectedRow();
  std::cout << selectedRow << std::endl;
  if (selectedRow == -1)
    return;

  std::vector<Cell *> &cells = Cell::getAllCells();
  if (cells.size() <= selectedRow)
    return;

  Cell *cell = cells.at(selectedRow);
  if (!cell)
    return;

  std::cout << "Cell name: " << cell->getName() << std::endl;
  cellViewer_->setCell(cell);
  std::cout << "Cell loaded" << std::endl << std::endl;
}
