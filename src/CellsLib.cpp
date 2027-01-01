#include "CellsLib.h"

#include "CellViewer.h"
#include <QVBoxLayout>
#include <qpushbutton.h>

CellsLib::CellsLib(QWidget *parent) {
  load_ = new QPushButton("Load", this);

  QVBoxLayout *vLayout = new QVBoxLayout(this);
  setLayout(vLayout);

  // Les composant du layout
  vLayout->addStretch();
  vLayout->addWidget(load_);
}

void CellsLib::setCellViewer(CellViewer *cellViewer) {
  cellViewer_ = cellViewer;
}

int CellsLib::getSelectedRow() const {}
void CellsLib::load() {}
