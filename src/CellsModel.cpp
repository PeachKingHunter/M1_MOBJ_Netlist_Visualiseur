#include "CellsModel.h"
#include "Cell.h"

#include <QVariant>
#include <QtCore/qnamespace.h>

#include <vector>

CellsModel::CellsModel(QObject *parent) {}
CellsModel::~CellsModel() {}

// Combien de cellules en mémoire
int CellsModel::rowCount(const QModelIndex &parent) const {
  return Cell::getAllCells().size();
}

// Combien de colonne -> 1
int CellsModel::columnCount(const QModelIndex &parent) const { return 1; }

// Le text de chaque éléments
QVariant CellsModel::data(const QModelIndex &index, int role) const {
  if (role != Qt::DisplayRole)
    return QVariant();

  std::vector<Cell *> cells = Cell::getAllCells();

  if (cells.size() <= index.row())
    return QString("Vide");

  return cells[index.row()]->getName().c_str();
}

QVariant CellsModel::headerData(int section, Qt::Orientation orientation,
                                int role) const {
  if (role != Qt::DisplayRole)
    return QVariant();

  if (orientation == Qt::Horizontal)
    return QString("Les Cells en memoire");

  return QVariant();
}

void CellsModel::refresh() { reset(); }
