#include "InstancesWidget.h"
#include "CellViewer.h"

#include <QHeaderView>
#include <QVBoxLayout>
#include <qboxlayout.h>

InstancesWidget::InstancesWidget(QWidget *parent)
    : QWidget(parent), cellViewer_(NULL), baseModel_(new InstancesModel(this)),
      view_(new QTableView(this)), load_(new QPushButton(this)) {

  // Paramètres de la fenêtre
  setAttribute(Qt::WA_QuitOnClose, false);
  setAttribute(Qt::WA_DeleteOnClose, false);
  setContextMenuPolicy(Qt::ActionsContextMenu);

  // Paramètre le view_
  view_->setShowGrid(false);
  view_->setAlternatingRowColors(true);
  view_->setSelectionBehavior(QAbstractItemView::SelectRows);
  view_->setSelectionMode(QAbstractItemView::SingleSelection);
  view_->setSortingEnabled(true);
  view_->setModel(baseModel_); // On associe le modele .

  QHeaderView *horizontalHeader = view_->horizontalHeader();
  horizontalHeader->setDefaultAlignment(Qt::AlignHCenter);
  horizontalHeader->setMinimumSectionSize(100);
  horizontalHeader->setStretchLastSection(true);

  QHeaderView *verticalHeader = view_->verticalHeader();
  verticalHeader->setVisible(false);

  // Creation du layout vertical pour tableau et bouton load + ajout des
  // éléments dedans
  QVBoxLayout *vLayout = new QVBoxLayout(this);
  setLayout(vLayout);

  vLayout->addWidget(view_);
  vLayout->addStretch();
  vLayout->addWidget(load_);

  load_->setText(" Load ");
  connect(load_, SIGNAL(clicked()), this, SLOT(load()));
}

int InstancesWidget::getSelectedRow() const {
  QModelIndexList selecteds = view_->selectionModel()->selection().indexes();
  if (selecteds.empty())
    return -1;
  return selecteds.first().row();
}

void InstancesWidget::load() {
  int selectedRow = getSelectedRow();
  if (selectedRow < 0)
    return;

  Cell *cell = baseModel_->getModel(selectedRow);
  if (!cell)
    return;

  std::cout << "Cell name: " << cell->getName() << std::endl;
  cellViewer_->setCell(cell);
  std::cout << "Cell loaded" << std::endl << std::endl;
}

void InstancesWidget::setCellViewer(CellViewer *cellViewer) {
  cellViewer_ = cellViewer;
}
