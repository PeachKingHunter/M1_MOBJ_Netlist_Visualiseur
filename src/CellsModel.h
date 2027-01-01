#include <QAbstractTableModel>
#include <QtCore/qobjectdefs.h>

#include "Cell.h"

using namespace Netlist;

class CellsModel : public QAbstractTableModel {
  Q_OBJECT

public:
  CellsModel(QObject *parent = nullptr);
  ~CellsModel();
public:
  int rowCount(const QModelIndex &parent = QModelIndex()) const;
  int columnCount(const QModelIndex &parent = QModelIndex()) const;

  QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
  QVariant headerData(int section, Qt::Orientation orientation,
                      int role = Qt::DisplayRole) const;

  void refresh();

  // void setCell(Cell *cell);
  // Cell *getModel(int row) const;

};
